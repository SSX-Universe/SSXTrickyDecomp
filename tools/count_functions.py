"""How many functions does SLUS_203.26 really have? Cross-check splat's function starts against call
targets and code pointers in data. Run from the repository root (needs asm/ from a splat run)."""
import bisect, os, re, struct
d = open('disc/SLUS_203.26', 'rb').read()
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
ins = re.compile(r'/\* [0-9A-F]+ ([0-9A-F]{8}) [0-9A-F]{8} \*/')
starts, sizes = [], {}
for dp, _, fn in os.walk('asm'):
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
                    starts.append(int(m.group(1), 16)); pend = False
starts = sorted(set(a for a in starts if tva <= a < tva + tsize))
S = set(starts)
words = struct.unpack_from('<%dI' % (tsize // 4), d, toff)
jal = set()
for i, w in enumerate(words):
    if w >> 26 == 3:
        jal.add((((tva + i * 4) & 0xF0000000) | ((w & 0x3FFFFFF) << 2)))
jal = {a for a in jal if tva <= a < tva + tsize}
ptr = set()
for name in ('.data', '.rodata', '.sdata'):
    va, off, size = sec[name]
    for w in struct.unpack_from('<%dI' % (size // 4), d, off):
        if tva <= w < tva + tsize and w % 4 == 0:
            ptr.add(w)
code = set(); reg = {}
for i, w0 in enumerate(words):
    op, rs, rt, imm = w0 >> 26, (w0 >> 21) & 31, (w0 >> 16) & 31, w0 & 0xFFFF
    if op == 0x0F:
        reg[rt] = (imm << 16, i)
    elif op == 0x09 and rs in reg and i - reg[rs][1] <= 24:
        a = (reg[rs][0] + (imm - 0x10000 if imm & 0x8000 else imm)) & 0xFFFFFFFF
        if a in S:
            code.add(a)
ptr |= code
print('function addresses built in code (callbacks):', len(code - jal))
called = S & jal
pointed = (S & ptr) - jal
neither = S - jal - ptr
print('splat function starts in .text: %d   (.text is %d bytes, %08X-%08X)' % (len(starts), tsize, tva, tva + tsize))
print('  called directly (jal target):      %d' % len(called))
print('  only reached through a pointer:    %d' % len(pointed))
print('  no call and no pointer found:      %d' % len(neither))
print('jal targets that splat does not start a function at: %d' % len(jal - S))
print('code pointers in data that are not a splat start:    %d' % len(ptr - S))
# what do the unreferenced ones look like
ends = starts[1:] + [tva + tsize]
size = {a: b - a for a, b in zip(starts, ends)}
def w(a): return words[(a - tva) // 4]
tiny = [a for a in neither if size[a] <= 8]
prolog = [a for a in neither if (w(a) >> 16) == 0x27BD and w(a) & 0x8000]
print('  of the unreferenced: %d are 8 bytes or less, %d start with a stack prologue' % (len(tiny), len(prolog)))
import collections
b = collections.Counter('<=8' if size[a] <= 8 else '<=32' if size[a] <= 32 else '<=128' if size[a] <= 128 else '<=512' if size[a] <= 512 else '>512' for a in starts)
print('size spread of all splat functions:', dict(b))
big = sorted(starts, key=lambda a: -size[a])[:5]
print('largest:', [(hex(a), size[a]) for a in big])
