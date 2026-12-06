"""Recover class names, type-info functions, base classes, vtables and translation-unit markers from the
GCC 2.9 RTTI left in a stripped SSX Tricky PS2 ELF.
usage (WSL): python3 rtti_extract.py <elf> <splat asm dir> <ssx3 functions.jsonl> <outdir> [label]

How it works. For every polymorphic class the compiler emits a type-info function __tf<Class> that lazily
builds the type_info from a name string ("10cErrorMenu" = cErrorMenu) and its base classes' __tf functions.
__tf functions are link-once, so the linker keeps one copy, but every object file that emitted one still
leaves its own copy of the name string in .rodata. Those orphaned strings sit in link order, clustered at
the end of each object file's .rodata, so they mark translation-unit boundaries and say which classes each
file instantiated. Vtables point at __tf in their first entry, which names the vtable and its virtuals."""
import bisect, json, os, re, struct, sys
from collections import Counter, defaultdict

elf, asmdir, ssx3_funcs, outdir = sys.argv[1:5]
label = sys.argv[5] if len(sys.argv) > 5 else 'ntsc'
d = open(elf, 'rb').read()
shoff, = struct.unpack_from('<I', d, 0x20)
shentsize, shnum, shstrndx = struct.unpack_from('<HHH', d, 0x2E)
raw = [struct.unpack_from('<IIIIII', d, shoff + i * shentsize) for i in range(shnum)]
so = raw[shstrndx][4]
sec = {}
for nm, typ, flg, addr, off, size in raw:
    name = d[so + nm:d.index(b'\0', so + nm)].decode('latin1')
    if addr and name not in sec:
        sec[name] = (addr, off, size)
tva, toff, tsize = sec['.text']
rva, roff, rsize = sec['.rodata']
dva, doff, dsize = sec['.data']


def gcc_typeinfo(s):
    t = s
    if t[:1] == 'Q' and t[1:2].isdigit():
        n, t = int(t[1]), t[2:]
    else:
        n = 1
    names = []
    for _ in range(n):
        m = re.match(r'(\d+)', t)
        if not m:
            return None
        k = int(m.group(1)); t = t[m.end():]
        if k == 0 or k > len(t) or not re.fullmatch(r'[A-Za-z_]\w*', t[:k]):
            return None
        names.append(t[:k]); t = t[k:]
    return '::'.join(names) if t == '' else None


# ---- type-name strings in .rodata (must be a whole NUL-terminated string) ----
ro = d[roff:roff + rsize]
names = {}        # va -> (mangled, class)
for m in re.finditer(rb'(?:(?<=\0)|^)([\x21-\x7e]{3,80})\0', ro):
    s = m.group(1).decode('latin1')
    c = gcc_typeinfo(s)
    if c and (len(s) > 4 or re.match(r'\d[a-zA-Z]', s)) and (m.start(1) % 4 == 0 or True):
        names[rva + m.start(1)] = (s, c)
name_vas = sorted(names)

# ---- function starts from the splat asm ----
ins = re.compile(r'/\* [0-9A-F]+ ([0-9A-F]{8}) [0-9A-F]{8} \*/')
starts = set()
for dp, _, fn in os.walk(asmdir):
    if os.sep + 'data' in dp:
        continue
    for f in fn:
        if not f.endswith('.s'):
            continue
        pend = False
        for line in open(os.path.join(dp, f), errors='replace'):
            s = line.strip()
            if s.startswith('glabel '):
                pend = True
            elif pend:
                m = ins.search(s)
                if m:
                    starts.add(int(m.group(1), 16)); pend = False
starts = sorted(a for a in starts if tva <= a < tva + tsize)


def func_of(pc):
    i = bisect.bisect_right(starts, pc) - 1
    return starts[i] if i >= 0 else None


# ---- scan .text: lui/addiu address materialisation, and jal targets ----
refs = []                 # (pc, address) for addresses in .rodata/.data
jals = defaultdict(list)  # function -> [targets]
reg = {}
words = struct.unpack_from('<%dI' % (tsize // 4), d, toff)
for i, w in enumerate(words):
    pc = tva + i * 4
    op = w >> 26
    rs, rt, imm = (w >> 21) & 31, (w >> 16) & 31, w & 0xFFFF
    if op == 0x0F:
        reg[rt] = (imm << 16, i)
    elif op in (0x09, 0x0D) and rs in reg and i - reg[rs][1] <= 24:
        a = reg[rs][0] + (imm - 0x10000 if (imm & 0x8000 and op == 0x09) else imm)
        a &= 0xFFFFFFFF
        if rva <= a < rva + rsize or dva <= a < dva + dsize:
            refs.append((pc, a))
        if rt != rs:
            reg.pop(rt, None)
    elif op == 3:
        f = func_of(pc)
        jals[f].append(((pc & 0xF0000000) | ((w & 0x3FFFFFF) << 2)))

# ---- __tf functions: the function that references a type-name string ----
tf = {}          # class -> function start
tf_str = {}      # class -> the (kept) string va
for pc, a in refs:
    if a in names:
        f = func_of(pc)
        c = names[a][1]
        if c in tf and tf[c] != f:
            continue
        tf[c] = f; tf_str[c] = a
tf_by_addr = {f: c for c, f in tf.items()}
bases = {c: [tf_by_addr[t] for t in dict.fromkeys(jals.get(f, [])) if t in tf_by_addr and t != f] for c, f in tf.items()}
helpers = Counter(t for c, f in tf.items() for t in set(jals.get(f, [])) if t not in tf_by_addr)

# ---- vtables: a data word equal to a __tf function ----
vt = defaultdict(list)   # class -> [(vtable va, [virtual function vas])]
intext = lambda a: tva <= a < tva + tsize
for base_va, base_off, size in ((dva, doff, dsize), (rva, roff, rsize)):
    ws = struct.unpack_from('<%dI' % (size // 4), d, base_off)
    for i, w in enumerate(ws):
        if w in tf_by_addr and i >= 1 and ws[i - 1] == 0:
            # non-thunk layout: {short delta, short index, pfn} per entry, entry 0 = {0, 0, __tf}
            funcs, j = [], i + 1
            while j + 1 < len(ws) and (ws[j] >> 16 in (0, 0xFFFF) or ws[j] < 0x10000) and (intext(ws[j + 1]) or ws[j + 1] == 0) \
                    and ws[j + 1] not in tf_by_addr:
                funcs.append((ws[j + 1], struct.unpack('<h', struct.pack('<H', ws[j] & 0xFFFF))[0]))
                j += 2
            vt[tf_by_addr[w]].append((base_va + (i - 1) * 4, funcs))

# ---- SSX 3: which classes exist, and which source file each lives in ----
ssx3_unit = defaultdict(Counter)
ssx3_methods = Counter()
for line in open(ssx3_funcs, encoding='utf-8'):
    r = json.loads(line)
    if '::' in r['name']:
        c = r['name'].rsplit('::', 1)[0].split('::')[-1]
        ssx3_methods[c] += 1
        u = r.get('unit') or ''
        if u and not u.startswith('_Unknown'):
            ssx3_unit[c][u] += 1
unit_of = {c: u.most_common(1)[0][0] for c, u in ssx3_unit.items()}

os.makedirs(outdir, exist_ok=True)
classes = sorted(set(c for s, c in names.values()))
with open(os.path.join(outdir, 'rtti_classes_%s.tsv' % label), 'w') as f:
    f.write('class\tmangled\ttf_func\tbases\tvtables\tvirtual_slots\tname_string_copies\tin_ssx3\tssx3_file\tssx3_named_methods\n')
    for c in classes:
        mang = next(s for s, cc in names.values() if cc == c)
        vts = vt.get(c, [])
        f.write('%s\t%s\t%s\t%s\t%s\t%s\t%d\t%d\t%s\t%d\n' % (
            c, mang, ('%08X' % tf[c]) if c in tf else '', ','.join(bases.get(c, [])),
            ','.join('%08X' % a for a, _ in vts), ','.join(str(len(fs)) for _, fs in vts),
            sum(1 for s, cc in names.values() if cc == c), c in ssx3_methods, unit_of.get(c, ''), ssx3_methods.get(c, 0)))
with open(os.path.join(outdir, 'vtables_%s.tsv' % label), 'w') as f:
    f.write('class\tvtable\tslot\tdelta\tfunction\n')
    for c in classes:
        for a, fs in vt.get(c, []):
            for k, (fn, delta) in enumerate(fs):
                f.write('%s\t%08X\t%d\t%d\t%08X\n' % (c, a, k, delta, fn))

# ---- translation-unit markers: clusters of type-name strings in .rodata ----
clusters, cur = [], []
for a in name_vas:
    if cur and a - (cur[-1] + len(names[cur[-1]][0]) + 1) > 8:
        clusters.append(cur); cur = []
    cur.append(a)
if cur:
    clusters.append(cur)
# text range of each chunk: functions whose rodata references fall between the previous cluster end and this one
ends = [c[-1] + len(names[c[-1]][0]) + 1 for c in clusters]
chunk_funcs = defaultdict(list)
for pc, a in refs:
    if rva <= a < rva + rsize and a not in names:
        k = bisect.bisect_left(ends, a + 1)
        if k < len(clusters):
            chunk_funcs[k].append(func_of(pc))
with open(os.path.join(outdir, 'tu_markers_%s.tsv' % label), 'w') as f:
    f.write('index\trodata_start\trodata_end\ttext_first\ttext_last\tfuncs_referencing\tclasses\tssx3_files\n')
    prev = rva
    mono_ok = 0; last_hi = 0; ranged = 0; meds = []
    for k, c in enumerate(clusters):
        cls = [names[a][1] for a in c]
        fs = sorted(set(x for x in chunk_funcs.get(k, []) if x))
        lo, hi = (fs[0], fs[-1]) if fs else (0, 0)
        if fs:
            meds.append((k, fs[len(fs) // 2]))
            ranged += 1
            if lo >= last_hi:
                mono_ok += 1
            last_hi = max(last_hi, hi)
        files = Counter(unit_of[x] for x in cls if x in unit_of and x != 'cErrorMenu')
        f.write('%d\t%08X\t%08X\t%s\t%s\t%d\t%s\t%s\n' % (k, prev, ends[k], ('%08X' % lo) if fs else '', ('%08X' % hi) if fs else '',
                                                    len(fs), ','.join(cls), ','.join('%s:%d' % x for x in files.most_common(3))))
        prev = ends[k]

virt_funcs = set(fn for c in vt for a, fs in vt[c] for fn, _ in fs if fn)
shared = [c for c in classes if c in ssx3_methods]
print('type-name strings in .rodata: %d (%d distinct classes)' % (len(names), len(classes)))
print('__tf functions found: %d   classes with a vtable: %d   vtables: %d' % (len(tf), len(vt), sum(len(v) for v in vt.values())))
print('distinct virtual functions reachable from named vtables: %d of %d functions (%.1f%%)' % (len(virt_funcs), len(starts), 100.0 * len(virt_funcs) / len(starts)))
print('classes with at least one base recovered: %d' % sum(1 for c in bases if bases[c]))
print('rtti helper callees (address: uses):', ', '.join('%08X:%d' % x for x in helpers.most_common(4)))
print('translation-unit marker clusters: %d  (with a text range: %d, in ascending text order: %d)' % (len(clusters), ranged, mono_ok))
asc = sum(1 for i in range(1, len(meds)) if meds[i][1] >= meds[i - 1][1])
print('adjacent marker chunks whose median function address ascends: %d of %d' % (asc, max(1, len(meds) - 1)))
import statistics
print('rodata refs found: %d; first chunks (index, median func):' % len(refs), ', '.join('%d:%08X' % m for m in meds[:14]))
print('classes also in SSX 3: %d of %d;  SSX 3 named methods on them: %d;  with a known SSX 3 source file: %d' % (
    len(shared), len(classes), sum(ssx3_methods[c] for c in shared), sum(1 for c in shared if c in unit_of)))
print('sample:', ', '.join('%s<%s>' % (c, '+'.join(bases[c])) for c in classes[:400] if bases.get(c))[:900])
