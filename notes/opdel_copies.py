import re,struct,subprocess,os,bisect
os.chdir('/home/glitcher/tricky-land')
import sys; sys.path.insert(0,'tools')
import check_strings,type_info
d=open(check_strings.ELF,'rb').read(); D=type_info.FILE_DELTA
print('head',subprocess.check_output(['git','rev-parse','--short','HEAD']).decode().strip())
y=open('config/us/ssxdvd.yaml').read()
units=[(int(a,16)+0xFF000 if 0 else int(a,16),n) for a,n in re.findall(r'- \[(0x[0-9a-fA-F]+), (?:cpp|c|asm|hasm), ([^\]]+)\]',y)]
sign=None
def off(v): return v-D if d[v-D:v-D+4] and 0<v-D<len(d) else v+D
# file offset of text from ELF headers
ph=struct.unpack_from('<I',d,28)[0]; n=struct.unpack_from('<H',d,44)[0]
seg=[struct.unpack_from('<8I',d,ph+32*i) for i in range(n)]
def fo(v):
    for t,o,va,_,fs,ms,_,_ in seg:
        if t==1 and va<=v<va+fs: return v-va+o
def ad(o):
    for t,oo,va,_,fs,ms,_,_ in seg:
        if t==1 and oo<=o<oo+fs: return o-oo+va
base=ad(units[0][0]); print('first unit',hex(units[0][0]),hex(base))
units=sorted((ad(o),n) for o,n in units if ad(o))
def unit(v):
    i=bisect.bisect_right(units,(v,'~'))-1; return units[i][1]
def body(v):
    o=fo(v); i=0
    while True:
        w=struct.unpack_from('<I',d,o+i)[0]; i+=4
        if w==0x03E00008 or w>>26==2: return d[o:o+i+4]
lo,hi=0x100000,0x2C6000

b=body(0x114F80); b2=body(0x14A040); print('sizes',len(b),len(b2),'same code',b==b2)
at=[]; p=d.find(b,fo(lo))
while 0<=p<fo(hi):
    if ad(p)%8==0: at.append(ad(p))
    p=d.find(b,p+4)
print('copies',len(at))
cu={}
for a in at: cu.setdefault(unit(a),[]).append(a)
calls={}
for o in range(fo(lo),fo(hi),4):
    w=struct.unpack_from('<I',d,o)[0]
    if w>>26 in(2,3) and ((w&0x3ffffff)<<2) in at: calls.setdefault(unit(ad(o)),[]).append((w&0x3ffffff)<<2)
print('called',sorted({hex(x) for c in calls.values() for x in c}))
f=lambda u:(calls.get(u,[]).count(0x114F80),calls.get(u,[]).count(0x14A040))
print('unit: copies; calls to delete, delete[]')
for u,a in sorted(cu.items()): print('  ',u,[hex(x) for x in a],f(u))
no=[u for u in calls if u not in cu]
print('call, no copy:',len(no),'of',len(calls)); print('  ',', '.join(f'{u} {f(u)}' for u in sorted(no)))
print('== units that call but have no copy: the next copies in the code after the unit')
allc=sorted((a,u) for u,v in cu.items() for a in v)
starts=[v for v,_ in units]
bad=0
for v,u in units:
    if u in no:
        e=starts[bisect.bisect_right(starts,v)] if bisect.bisect_right(starts,v)<len(starts) else hi
        nx=[(a,w) for a,w in allc if a>=e][:2]
        # does another calling unit lie between?
        a0,w0=nx[0] if nx else (0,'-')
        between=[w for s,w in units if e<=s<a0 and w in calls and w!=w0]
        print(f'  {u} 0x{v:X}-0x{e:X} {f(u)} -> 0x{a0:X} in {w0}; calling units between: {len(between)}')
