#!/usr/bin/env python3
"""EA's source file and line for each function of the SSX On Tour PSP debug build (2005; SSX 3's code base).

    python3 -B psp_files.py cPathEditNode          functions whose name contains the text
    python3 -B psp_files.py --file path/pathedit   functions of the files whose name contains the text

How: .debug_srcinfo has one header per object (offset of its block in .line, offset of its names in .debug_sfnames,
start and end in .text, time), then pairs (offset in the .line block, offset of the file's name). A .line entry has
10 bytes (line, 2 bytes, address); the address needs its relocation from .rel.line. The function names are the map's.
The names are from 2005: they show how EA split the code then, not that Tricky had the same file.
"""
import bisect, re, struct, sys

D = "/home/glitcher/ssx3/disc_psp/USRDIR/old/ssxd_dvd"
d = open(D + ".prx", "rb").read()
sh, = struct.unpack_from("<I", d, 32)
size, count, names = struct.unpack_from("<HHH", d, 46)
R = [struct.unpack_from("<10I", d, sh + i * size) for i in range(count)]


def cstr(b, o):
    return b[o:b.index(b"\0", o)].decode()


S = {cstr(d, R[names][4] + r[0]): d[r[4]:r[4] + r[5]] for r in R}
src, sf, line, sym, rel = (S[n] for n in (".debug_srcinfo", ".debug_sfnames", ".line", ".symtab", ".rel.line"))
W = struct.unpack("<%dI" % (len(src) // 4), src)
H = [i for i, x in enumerate(W) if 0x43000000 < x < 0x43FFFFFF]  # each header's time (2005)
RL = {}
for p in range(0, len(rel), 8):
    o, i = struct.unpack_from("<II", rel, p)
    RL[o] = struct.unpack_from("<I", sym, (i >> 8) * 16 + 4)[0]
funcs = {}
for l in open(D + ".map", errors="replace"):
    m = re.match(r"([0-9a-f]{8}) [0-9a-f]{8}\s+0\s+(\S.*)", l)
    if m:
        funcs[int(m[1], 16)] = m[2].strip()

by_file = sys.argv[1] == "--file"
want = sys.argv[-1].lower()
for k, i in enumerate(H):
    lo, so, start, end = W[i - 4:i]
    last = H[k + 1] - 4 if k + 1 < len(H) else len(W)
    P = [(W[j], W[j + 1]) for j in range(i + 1, last - 1, 2)]
    if not P or start == end:
        continue
    first = [a for a, _ in P]
    n, = struct.unpack_from("<I", line, lo)
    at = {}
    for p in range(lo + 8, lo + n - 9, 10):
        l, _, x = struct.unpack_from("<IHI", line, p)
        j = bisect.bisect_right(first, p - lo) - 1
        if j >= 0 and P[j][1] != 0xFFFFFFFF and so + P[j][1] < len(sf):
            at.setdefault(x + RL.get(p + 6, 0), (cstr(sf, so + P[j][1]).split("source/")[-1], l))
    ks = sorted(at)
    for a in sorted(x for x in funcs if start <= x < end):
        j = bisect.bisect_left(ks, a)
        if j == len(ks) or ks[j] >= a + 0x20:
            continue
        f, l = at[ks[j]]
        if want in (f if by_file else funcs[a]).lower():
            print("%08x  %-44s %5d  %s" % (a, f, l, funcs[a]))
