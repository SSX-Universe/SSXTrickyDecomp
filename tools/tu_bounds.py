"""Find where source files begin and end in .text, and name them where the evidence allows.
usage: python3 tools/tu_bounds.py        (run from the repository root, after a build: needs out/SLUS_203.26.elf)

Writes doc/evidence/tu_bounds_ntsc.tsv, one row per bounded file, in address order.

How it works. GCC lays out .text and .rodata in the same object order, and every object's .rodata ends in the
orphaned type-name strings that doc/evidence/tu_markers_ntsc.tsv lists, so each marker chunk of .rodata belongs
to one object, or to a few neighbouring ones. A function is tied to a chunk by evidence:
  ref  it builds an address in that chunk (lui plus addiu/ori or a load/store); vtables and type-name strings
       are left out, since constructors and type-info functions reach into other files' .rodata
  jt   a jump table in that chunk points inside it
  ptr  a code pointer in that chunk (outside a vtable) points at it
  vt   a vtable in that chunk holds it and its class owns it (doc/evidence/virtual_owners_ntsc.tsv)
The heaviest chain of evidence whose chunk order follows address order is kept (ref and jt weigh 4, vt 1,
ptr 0.5); evidence against it is dropped. Functions tied to the same chunk form a group. A group spans only
from its first to its last tied function, so a file's real extent can reach further into the gaps between
groups, and a group can also take in a neighbouring file that has no RTTI and so no marker of its own.

Names. The classes whose vtables sit in a group's chunks are the classes that file defines. When all of those
with a known SSX 3 source file agree, the group takes that file name. When they name several files, the
methods each file's classes own are used to place the files inside the group, if their ranges are disjoint;
otherwise the group takes the file whose classes own the most methods there. A group with no name keeps an
address. Groups whose only evidence is a single vt or ptr link are dropped."""
import bisect, collections, csv, struct, subprocess

ELF = 'disc/SLUS_203.26'
BUILT = 'out/SLUS_203.26.elf'
OUT = 'doc/evidence/tu_bounds_ntsc.tsv'
WEIGHT = {'ref': 4, 'jt': 4, 'vt': 1, 'ptr': 0.5}
MIN_WEIGHT = 2

d = open(ELF, 'rb').read()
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

# ---- function starts: FUNC symbols of the matching build ----
funcs = {}
out = subprocess.run(['tools/binutils/mips-ps2-decompals-readelf', '-sW', BUILT], capture_output=True, text=True, check=True).stdout
for line in out.splitlines():
    p = line.split()
    if len(p) >= 8 and p[3] == 'FUNC':
        a = int(p[1], 16)
        if tva <= a < tva + tsize and not p[7].endswith('NON_MATCHING'):
            funcs.setdefault(a, p[7])
# Every jal target is a function start too: splat labels a few called functions as landing pads (ehlabel),
# which are FUNC symbols only once their file uses INCLUDE_ASM, and the bounds must not depend on that.
for i, w in enumerate(struct.unpack_from('<%dI' % (tsize // 4), d, toff)):
    if w >> 26 == 3:
        a = ((tva + 4 * i) & 0xF0000000) | ((w & 0x3FFFFFF) << 2)
        if tva <= a < tva + tsize:
            funcs.setdefault(a, 'func_%08X' % a)
starts = sorted(funcs)


def func_of(pc):
    i = bisect.bisect_right(starts, pc) - 1
    return starts[i] if i >= 0 else None


def func_end(a):
    i = bisect.bisect_right(starts, a)
    return starts[i] if i < len(starts) else tva + tsize


# ---- evidence files ----
markers = list(csv.DictReader(open('doc/evidence/tu_markers_ntsc.tsv'), delimiter='\t'))
cs = [int(m['rodata_start'], 16) for m in markers]
ce = [int(m['rodata_end'], 16) for m in markers]


def chunk_of(a):
    k = bisect.bisect_right(cs, a) - 1
    return k if k >= 0 and a < ce[k] else None


classes = {r['class']: r for r in csv.DictReader(open('doc/evidence/rtti_classes_ntsc.tsv'), delimiter='\t')}
vt_slots = collections.defaultdict(int)
vt_class = {}
for r in csv.DictReader(open('doc/evidence/vtables_ntsc.tsv'), delimiter='\t'):
    v = int(r['vtable'], 16)
    vt_slots[v] = max(vt_slots[v], int(r['slot']))
    vt_class[v] = r['class']
vt_ranges = sorted((v, v + 8 * (n + 2)) for v, n in vt_slots.items())
vt_starts = [v for v, _ in vt_ranges]


def vtable_at(a):
    i = bisect.bisect_right(vt_starts, a) - 1
    return vt_ranges[i][0] if i >= 0 and a < vt_ranges[i][1] else None


owner = {}
owned = collections.defaultdict(list)
for r in csv.DictReader(open('doc/evidence/virtual_owners_ntsc.tsv'), delimiter='\t'):
    if r['owner']:
        owner[int(r['function'], 16)] = r['owner']
        owned[r['owner']].append(int(r['function'], 16))
for c, r in classes.items():
    if r['tf_func']:
        owned[c].append(int(r['tf_func'], 16))

# ---- evidence: function -> chunk -> kinds ----
ev = collections.defaultdict(lambda: collections.defaultdict(set))
LOADSTORE = set(range(0x20, 0x30)) | {0x1E, 0x1F, 0x31, 0x35, 0x37, 0x39, 0x3D, 0x3F}
STORES = {0x28, 0x29, 0x2B, 0x1F, 0x39, 0x3D, 0x3F}
BRANCHES = {0x01, 0x02, 0x03, 0x04, 0x05, 0x14, 0x15, 0x16, 0x17}
words = struct.unpack_from('<%dI' % (tsize // 4), d, toff)
hi, cur = {}, None
for i, w in enumerate(words):
    pc = tva + 4 * i
    f = func_of(pc)
    if f != cur:
        hi, cur = {}, f
    op, rs, rt, imm = w >> 26, (w >> 21) & 31, (w >> 16) & 31, w & 0xFFFF
    if op == 0x0F:
        hi[rt] = (imm << 16, i)
        continue
    if (op in (0x09, 0x0D) or op in LOADSTORE) and rs in hi and i - hi[rs][1] <= 32:
        a = (hi[rs][0] + (imm - 0x10000 if imm & 0x8000 and op != 0x0D else imm)) & 0xFFFFFFFF
        if rva <= a < rva + rsize and vtable_at(a) is None and not funcs[f].startswith('__tf'):
            k = chunk_of(a)
            if k is not None:
                ev[f][k].add('ref')
    if op not in STORES and op not in BRANCHES:
        hi.pop(rt, None)
for j in range(rsize // 4):
    a = rva + 4 * j
    w, = struct.unpack_from('<I', d, roff + 4 * j)
    if not (tva <= w < tva + tsize and w % 4 == 0):
        continue
    k, f = chunk_of(a), func_of(w)
    if k is None or f is None:
        continue
    v = vtable_at(a)
    if v is not None:
        if w == f and owner.get(f) == vt_class[v]:
            ev[f][k].add('vt')
    else:
        ev[f][k].add('ptr' if w == f else 'jt')

# ---- heaviest chain in which chunk order follows address order ----
pts = [(f, c, max(WEIGHT[k] for k in kinds)) for f in sorted(ev) for c, kinds in sorted(ev[f].items())]
best, prev = [p[2] for p in pts], [-1] * len(pts)
for i in range(len(pts)):
    for j in range(i):
        if pts[j][1] <= pts[i][1] and best[j] + pts[i][2] > best[i]:
            best[i], prev[i] = best[j] + pts[i][2], j
chain = []
i = max(range(len(pts)), key=best.__getitem__)
while i >= 0:
    chain.append(pts[i])
    i = prev[i]
chain.reverse()

groups = []  # [chunks, first, last, weight, kinds]
for f, c, w in chain:
    if groups and (c in groups[-1][0] or f <= groups[-1][2]):
        g = groups[-1]
        g[0].add(c)
        g[2] = max(g[2], f)
        g[3] += w
    else:
        groups.append([{c}, f, f, w])
groups = [g for g in groups if g[3] >= MIN_WEIGHT]

# ---- names ----
vt_chunk = collections.defaultdict(set)
for c, r in classes.items():
    for v in filter(None, r['vtables'].split(',')):
        k = chunk_of(int(v, 16))
        if k is not None:
            vt_chunk[k].add(c)

rows = []
for chunks, first, last, weight in groups:
    defined = sorted(set().union(*(vt_chunk[k] for k in chunks)))
    span = {}
    for c in defined:
        f = classes[c]['ssx3_file']
        fs = [a for a in owned[c] if first <= a <= last]
        if f and fs:
            lo, hi_, n = span.get(f, (fs[0], fs[0], 0))
            span[f] = (min(lo, min(fs)), max(hi_, max(fs)), n + len(fs))
    base = dict(classes=','.join(defined), chunks=','.join(map(str, sorted(chunks))), weight=weight)
    if len(span) <= 1:
        rows.append(dict(base, start=first, end=func_end(last), file=next(iter(span), ''), how='classes' if span else ''))
        continue
    order = sorted(span.items(), key=lambda x: x[1][0])
    if all(order[i][1][1] < order[i + 1][1][0] for i in range(len(order) - 1)):
        for i, (f, (lo, hi_, n)) in enumerate(order):
            lo = first if i == 0 else lo
            hi_ = last if i == len(order) - 1 else hi_
            rows.append(dict(base, start=lo, end=func_end(hi_), file=f, how='methods split the group'))
    else:
        f = max(span, key=lambda x: span[x][2])
        rows.append(dict(base, start=first, end=func_end(last), file=f, how='most methods (%s)' % ', '.join('%s %d' % (k, v[2]) for k, v in order)))

# A file name can only be used once: merge neighbours, otherwise keep the name on the heaviest.
seen = collections.defaultdict(list)
for i, r in enumerate(rows):
    if r['file']:
        seen[r['file']].append(i)
drop = set()
for f, idx in seen.items():
    if len(idx) > 1 and all(rows[j]['file'] in ('', f) for j in range(idx[0], idx[-1] + 1)):
        rows[idx[0]]['end'] = rows[idx[-1]]['end']
        rows[idx[0]]['how'] += '; merged %d groups' % len(idx)
        drop.update(range(idx[0] + 1, idx[-1] + 1))
    elif len(idx) > 1:
        keep = max(idx, key=lambda j: rows[j]['weight'])
        for j in idx:
            if j != keep:
                rows[j]['file'], rows[j]['how'] = '', 'name %s taken by a heavier group' % f
rows = [r for i, r in enumerate(rows) if i not in drop]

with open(OUT, 'w') as fo:
    fo.write('start\tend\tfunctions\tfile\tnamed_by\tweight\tchunks\tclasses\n')
    for r in rows:
        n = bisect.bisect_left(starts, r['end']) - bisect.bisect_left(starts, r['start'])
        fo.write('%08X\t%08X\t%d\t%s\t%s\t%g\t%s\t%s\n' % (r['start'], r['end'], n, r['file'], r['how'], r['weight'], r['chunks'], r['classes']))
inside = sum(bisect.bisect_left(starts, r['end']) - bisect.bisect_left(starts, r['start']) for r in rows)
print('evidence points %d, kept %d; files bounded %d (named %d), functions inside them %d of %d'
      % (len(pts), len(chain), len(rows), sum(1 for r in rows if r['file']), inside, len(starts)))
