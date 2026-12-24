# Proofs for a border of .rodata: proof.py "A>B" ...
import re,struct,sys,bisect,subprocess,json
sys.path.insert(0,'.scratch')
d=open('disc/SLUS_203.26','rb').read();V=0xFF000
rows=[];texts=[];sec='text'
for l in open('config/us/ssxdvd.yaml'):
    m=re.search(r'^\s*- \[ *(0x[0-9A-Fa-f]+), *([\w.]+)(?:, *([^\s,\]]+))?',l) 
    if not m: continue
    a,t,n=int(m[1],16),m[2],m[3]
    if t in('.rodata','rodata'): rows.append((a,n))
    elif t in('cpp','c','asm','hasm') : texts.append((a,n or 'asm'))
rows.sort();texts.sort();TS=[x[0] for x in texts]
unit=lambda off:texts[bisect.bisect(TS,off)-1][1]
import os
def elf(p):
    b=open(p,'rb').read();sh=struct.unpack_from('<I',b,32)[0];n,x=struct.unpack_from('<HH',b,48)
    S=[struct.unpack_from('<10I',b,sh+40*i) for i in range(n)];st=b[S[x][4]:]
    nm=lambda i:st[S[i][0]:st.index(b'\0',S[i][0])].decode()
    ro=b'';mask=set();al=0
    for i in range(n):
        if nm(i)=='.rodata': ro=b[S[i][4]:S[i][4]+S[i][5]];al=S[i][8];k=i
    for i in range(n):
        if S[i][1]==9 and al and S[i][7]==k:
            for o in range(S[i][4],S[i][4]+S[i][5],8):
                r=struct.unpack_from('<I',b,o)[0];mask.update(range(r,r+4))
    return ro,mask,al
# every address the code forms with lui + addiu/load, and every word of data that points there
END=TS[-1]+0x4000
code_end=min(a for a,_ in rows);refs={}
def scan(lo,hi):
    out=[]
    hi_=None
    regs={}
    end=min(0x227000,len(d))
    for o in range(0x1000,scan.end,4):
        w=struct.unpack_from('<I',d,o)[0];op=w>>26;rs=w>>21&31;rt=w>>16&31;im=w&0xffff
        if op==15: regs[rt]=(im<<16,o);continue
        s=im-65536 if im&0x8000 else im
        if rs in regs and op in(9,8,0x20,0x21,0x23,0x24,0x25,0x31,0x37,0x1e,0x35,0x36):
            a=regs[rs][0]+s
            if lo<=a<hi: out.append((o,a))
        if w==0x03e00008: regs={} if False else regs
    return out
scan.end=min(a for a,t in [(int(m[1],16),0) for m in re.finditer(r'\[ *(0x[0-9A-Fa-f]+), *\.?(?:data|sdata|rodata)\b',open('config/us/ssxdvd.yaml').read())])
def words(lo,hi):
    return [o for o in range(scan.end,len(d)-3,4) if lo<=struct.unpack_from('<I',d,o)[0]<hi]
GAP={}
def main():
    for arg in sys.argv[1:]:
        A,B=arg.split('>')
        ib=next(i for i,r in enumerate(rows) if r[1] and r[1].endswith(B));ia=max(i for i in range(ib) if rows[i][1])
        E=rows[ib][0];plain=[hex(r[0]) for r in rows[ia+1:ib]]
        S0=rows[ia][0];nx=rows[ib+1][0]
        ro,mask,al=elf('obj/current/%s.o'%rows[ib][1].split('/')[-1])
        best=[]
        for s in range(max(S0,E-0x120),E+1,8):
            k=0;z=0;gap=''
            while k<len(ro) and s+k+z<nx:
                if ro[k]==d[s+k+z] or k in mask: k+=1;continue
                q=k
                while q%8: q-=1
                if not z and not any(d[s+q:s+q+16]) and k-q<8 and s+q+16<=nx and ro[q:q+8]==d[s+q+16:s+q+24] and any(ro[q:q+8]): z=16;gap=f'16 zero bytes at {s+q:#x} not in ours';k=q;continue
                break
            GAP[s]=gap
            real=sum(1 for j in range(k) if j not in mask and ro[j])
            best.append((real,k,s))
        best.sort(reverse=True);real,k,s=best[0]
        print(f'## {rows[ia][1]} > {rows[ib][1]}: border {E:#x}, plain rows {plain}; best start {s:#x} (moves {E-s:#x}), equal {k:#x} of {len(ro):#x} ({real} own bytes), align {al}; second {best[1][2]:#x} {best[1][1]:#x} {GAP[s]}')
        print('   bytes',re.sub(rb'\0+',b'|',d[s:E])[:110])
        g={}
        for o,a in scan(s+V,E+V): g.setdefault(unit(o),set()).add(hex(a-V))
        w=words(s+V,E+V)
        print('   code refs',{u:sorted(x) for u,x in g.items()} or 'none','; data words',[hex(x) for x in w][:6] or 'none')
        # what stands between the last type name of A and s
        print('   before start',re.sub(rb'\0+',b'|',d[s-0x20:s]))
if __name__=='__main__': main()
