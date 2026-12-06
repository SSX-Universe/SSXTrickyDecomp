"""Check every __tf address in doc/evidence/rtti_classes_ntsc.tsv against the ELF: the function must start
with a stack prologue and build the address of its own class-name string within its first 24 instructions.
Prints the failures; with --write, blanks tf_func for them in the TSV. Run from the repository root."""
import csv, re, struct, sys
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
rva, roff, rsize = sec['.rodata']
ro = d[roff:roff + rsize]
path = 'doc/evidence/rtti_classes_ntsc.tsv'
rows = list(csv.DictReader(open(path), delimiter='\t'))
bad = []
for r in rows:
    if not r['tf_func']:
        continue
    a = int(r['tf_func'], 16)
    want = {rva + m.start() + 1 for m in re.finditer(b'\0' + re.escape(r['mangled'].encode()) + b'\0', ro)}
    ws = struct.unpack_from('<24I', d, toff + a - tva)
    prologue = (ws[0] >> 16) == 0x27BD and (ws[0] & 0x8000)
    reg, hit = {}, False
    for w in ws:
        op, rs, rt, imm = w >> 26, (w >> 21) & 31, (w >> 16) & 31, w & 0xFFFF
        if op == 0x0F:
            reg[rt] = imm << 16
        elif op == 0x09 and rs in reg:
            if (reg[rs] + (imm - 0x10000 if imm & 0x8000 else imm)) & 0xFFFFFFFF in want:
                hit = True
    if not (prologue and hit):
        bad.append((r['class'], r['tf_func'], 'prologue' if not prologue else 'no name ref'))
        r['tf_func'] = ''
print('checked %d __tf addresses, failed %d:' % (sum(1 for r in rows if r['tf_func']) + len(bad), len(bad)), bad[:20])
if '--write' in sys.argv and bad:
    with open(path, 'w', newline='') as f:
        w = csv.DictWriter(f, fieldnames=list(rows[0].keys()), delimiter='\t', lineterminator='\n')
        w.writeheader(); w.writerows(rows)
