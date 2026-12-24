#!/usr/bin/env python3
"""v.py <unit> <symbol> <variants.py> [-d name] [-j N] [-n]   try variants of a unit's source against retail's bytes
variants.py: V = {name: [(old,new),...]}  (applied to the .cpp, or to the preprocessed text when not found there; new None = whole)
-d name: print the diff; -n native 991111 compiler; -k keep; -a: dump RTL to .scratch/v/<name>"""
import sys,os,re,struct,subprocess,difflib,tempfile,shutil
from concurrent.futures import ThreadPoolExecutor
R=os.path.expanduser('~/tw/p1'); os.chdir(R)
A=sys.argv[1:]
def opt(f,d=None,val=True):
    if f in A:
        i=A.index(f); 
        if not val: A.pop(i); return True
        v=A[i+1]; del A[i:i+2]; return v
    return d
dname=opt('-d'); J=int(opt('-j',6)); native=opt('-n',False,False); dump=opt('-a',False,False); top=int(opt('-t',25))
unit,sym=A[:2]
W=R+'/.scratch/v'; os.makedirs(W,exist_ok=True)
CF="-O2 -G0 -fomit-frame-pointer -fno-exceptions -fno-rtti".split()
G='tools/cc/ee-991111'
def sh(c,**k): return subprocess.run(c,capture_output=True,text=True,**k)
nj=open('.scratch/bn').read()
m=re.search(r'^build (obj/current/\S+): (\S+) (src/%s\.c\w*).*\n((?:  .*\n)*)'%re.escape(unit),nj,re.M)
obj,rule,src,extra=m[1],m[2],m[3],m[4]
target=obj.replace('obj/current/','.scratch/target/')
cfl=re.search(r'cflags = (.*)',extra); cfl=cfl[1].split() if cfl else []
uf=re.search(r'unitflags = (.*)',extra); uf=uf[1].split() if uf else []
cmdline=re.search(r'rule %s\n(?:.*\n)*?  command = (.*)'%rule,nj)[1]
if __name__=='__main__' and '-v' in sys.argv: print(obj,rule,src,cfl,uf,cmdline)
def elf(path):
    b=open(path,'rb').read()
    sho,=struct.unpack_from('<I',b,32); n,sx=struct.unpack_from('<HH',b,48)
    S=[struct.unpack_from('<10I',b,sho+40*i) for i in range(n)]
    nm=lambda s,o:b[S[s][4]+o:b.index(0,S[s][4]+o)].decode('latin1')
    syms=[];
    for i,s in enumerate(S):
        if s[1]==2:
            for k in range(s[5]//16):
                a=struct.unpack_from('<IIIBBH',b,s[4]+16*k); syms.append((nm(s[6],a[0]),a[1],a[2],a[3],a[5]))
    return b,S,syms
def func(path,name):
    b,S,syms=elf(path)
    c=[s for s in syms if s[0]==name and 0<s[4]<0xff00]
    if not c: return None
    _,v,size,_,sec=c[0]
    off=S[sec][4]
    if not size:
        nxt=[s[1] for s in syms if s[4]==sec and s[1]>v and s[3]&15==2]; size=(min(nxt) if nxt else S[sec][5])-v
    w=list(struct.unpack_from('<%dI'%(size//4),b,off+v)); rel={}
    for s in S:
        if s[1]==9 and s[7]==sec:
            for k in range(s[5]//8):
                o,i=struct.unpack_from('<II',b,s[4]+8*k)
                if v<=o<v+size: rel[(o-v)//4]=(i&255,syms[i>>8][0])
    return w,rel,v
REG='zr at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 s0 s1 s2 s3 s4 s5 s6 s7 t8 t9 k0 k1 gp sp fp ra'.split()
def dis(path,name):
    w,rel,v=func(path,name)
    o=sh(['tools/binutils/mips-ps2-decompals-objdump','-d','-z','-M','no-aliases','-m','mips:5900','--start-address=%d'%v,'--stop-address=%d'%(v+4*len(w)),'-j','.text',path]).stdout
    L=[]
    for l in o.splitlines():
        m=re.match(r'\s*([0-9a-f]+):\s+[0-9a-f]{8}\s+(.*)',l)
        if m:
            i=(int(m[1],16)-v)//4; t=re.sub(r'\s+',' ',m[2]); t=re.sub(r'<.*>','',t).strip()
            if re.match(r'b\S* ',t):
                t=re.sub(r'([0-9a-f]+)$',lambda q:'%+d'%((int(q[1],16)-v)//4-i),t)
            if i in rel and rel[i][0]==4: t='jal '+rel[i][1]
            elif i in rel and rel[i][0] in(5,6): t+=' {'+rel[i][1]+'}'
            L.append((i,t))
    return L
def norm(w,rel,oth=None):
    r=[]
    for i,x in enumerate(w):
        op=x>>26
        if i in rel:
            x&=0xffff0000 if rel[i][0]!=4 else 0xfc000000
        r.append(x)
    return r
T=func(target,sym)
if T is None: sys.exit('no target '+target)
def key(F):
    w,rel,_=F; w=list(w)
    r=[]
    for i,x in enumerate(w):
        op=x>>26
        if op in (2,3): x&=0xfc000000
        elif i in rel: x&=0xffff0000
        r.append(x)
    return r
TK=key(T)
def compare(F):
    K=key(F)
    while len(K)>1 and len(K)>len(TK) and K[-1]==0: K.pop()
    TT=list(TK)
    while TT and TT[-1]==0 and len(TT)>len(K): TT.pop()
    # treat raw imm vs reloc
    trel,frel=T[1],F[1]
    if len(K)==len(TT):
        bad=0
        for i,(a,b) in enumerate(zip(TT,K)):
            if a!=b and not ((i in trel)!=(i in frel) and (a^b)&0xffff0000==0): bad+=1
        return bad,len(K)-len(TT)
    sm=difflib.SequenceMatcher(None,TT,K,autojunk=False); eq=sum(q.size for q in sm.get_matching_blocks())
    return max(len(K),len(TT))-eq, len(K)-len(TT)
def build(name,text_ii=None,subs=(),D=None):
    D=D or W+'/'+re.sub(r'\W','_',name)[:80]+'_%x'%(hash(name)&0xffffff); shutil.rmtree(D,True); os.makedirs(D)
    t=open(src).read(); late=[]
    for s in subs:
        o,n=s[0],s[1]
        if o in t: t=t.replace(o,n) if len(s)<3 else t.replace(o,n,s[2])
        else: late.append((o,n))
    open(D+'/a.cpp','w').write(t)
    if OTHER:
        if late: return None,'pattern not found '+late[0][0][:80]
        r=gen_build(D)
        if r.returncode: return None,(r.stdout+r.stderr)[-600:]
        F=func(D+'/a.o',sym); return (D,compare(F)) if F else (None,'symbol missing')
    inc=re.findall(r'-I\s*\S+|-isystem \S+',cmdline.split('&&')[0]); inc=' '.join(inc).split()
    pf=re.search(r'-include \S+',cmdline); pf=pf[0].split() if pf else []
    r=sh([G+'/bin/ee-gcc','-xc++','-E',*pf,'-I'+os.path.dirname(src),*inc,'-B'+G+'/lib/gcc-lib/ee/2.9-ee-991111/',*CF,*cfl,D+'/a.cpp','-o',D+'/a.ii'])
    if r.returncode: return None,r.stderr[:600]
    if late:
        t=open(D+'/a.ii').read()
        for o,n in late:
            if o not in t: return None,'pattern not found: '+o[:80]
            t=t.replace(o,n)
        open(D+'/a.ii','w').write(t)
    fl=[*CF,*[f for f in uf]]+(['-da'] if dump else [])
    if native: c=[os.environ.get('CC1P',G+'/lib/gcc-lib/ee/2.9-ee-991111/cc1plus'),D+'/a.ii','-quiet','-dumpbase',D+'/a.ii' if dump else src,*fl,'-o',D+'/a.s']
    else: c=['wine','tools/cc/ee-991111b/lib/gcc-lib/ee/2.9-ee-991111/cc1plus.exe',D[len(R)+1:]+'/a.ii','-quiet','-dumpbase',D[len(R)+1:]+'/a.ii' if dump else src,*fl,'-o',D[len(R)+1:]+'/a.s']
    env=dict(os.environ,WINEPREFIX=os.path.expanduser('~/.wine-pool/p1'),WINEDEBUG='-all'); env.pop('TMPDIR',None)
    for tr in range(3):
        r=subprocess.run(c,stdout=subprocess.DEVNULL,stderr=open(D+'/err','w'),stdin=subprocess.DEVNULL,env=env)
        if os.path.exists(D+'/a.s') and r.returncode==0: break
        e=open(D+'/err').read()
        if re.search(r'a?\.?\w+:\d+: (?!warning)',e): break
    e=[l for l in open(D+'/err').read().splitlines() if ': ' in l and 'warning' not in l and 'In ' not in l[-60:-40]]
    if r.returncode: return None,'\n'.join(e[:8])
    r=sh([G+'/bin/ee-gcc','-c','-xassembler','-B'+G+'/lib/gcc-lib/ee/2.9-ee-991111/',D+'/a.s','-o',D+'/a.o']) if False else sh([G+'/ee/bin/as' if os.path.exists(G+'/ee/bin/as') else G+'/bin/as',*ASF,'-o',D+'/a.o',D+'/a.s'])
    if r.returncode: return None,'as: '+r.stderr[:400]
    F=func(D+'/a.o',sym)
    if F is None: return None,'symbol missing'
    return D,compare(F)
def gen_build(D):
    c=cmdline.replace('${keep_cut}','').replace('${keep_merge}','').replace('$sti_step','true').replace('$unitflags',' '.join(uf)).replace('$cflags',' '.join(cfl)+' -I'+os.path.dirname(src))
    hf=re.search(r'hazardflags = (.*)',extra); c=c.replace('$hazardflags',hf[1] if hf else '').replace('$in',D+'/a.cpp').replace('$out',D+'/a.o').replace('$$','$')
    return subprocess.run(['bash','-c',c],capture_output=True,text=True,stdin=subprocess.DEVNULL)
OTHER='991111b' not in rule
gas=re.search(r'(\S*as) ([^&|]*?)-o \$out \$out\.s',cmdline)
ASF=gas[2].split() if gas else []
if gas: 
    AS=gas[1].replace("${keep_cut}","")
    _sh=sh
    def sh(c,**k):
        if c[0].endswith('/as'): c=[AS]+c[1:]
        return _sh(c,**k)
def show(D):
    a=dis(target,sym); b=dis(D+'/a.o',sym)
    n=lambda t:re.sub(r' \{.*\}','',t)
    X=[re.sub(r'^(b\S* .*?)[+-]\d+$',r'\1',n(t)) for _,t in a]; Y=[re.sub(r'^(b\S* .*?)[+-]\d+$',r'\1',n(t)) for _,t in b]
    # reg-only noise is wanted; print hunks
    for tag,i1,i2,j1,j2 in difflib.SequenceMatcher(None,X,Y,autojunk=False).get_opcodes():
        if tag=='equal': 
            k=i2-i1
            rng=range(k) if k<8 else [0,1,2,None,k-3,k-2,k-1]
            for q in rng:
                if q is None: print('      ...'); continue
                print('   %4X %-44s'%(4*(i1+q),a[i1+q][1]))
        else:
            for q in range(max(i2-i1,j2-j1)):
                l=a[i1+q][1] if i1+q<i2 else ''; r=b[j1+q][1] if j1+q<j2 else ''
                print('!! %4X %-44s | %s'%(4*(i1+q),l,r))
if __name__=='__main__':
    V={}
    if len(A)>2:
        g={}; exec(open(A[2]).read(),g); V=dict(g['V'])
    V={'base':[],**V}
    if dname:
        D,r=build(dname,subs=V[dname],D=W+'/show'); print(dname,r); 
        if D: show(D)
        sys.exit()
    def one(n):
        D,r=build(n,subs=V[n])
        if D and not dump: shutil.rmtree(D,True)
        return n,r
    res=list(ThreadPoolExecutor(J).map(one,V))
    good=[x for x in res if not isinstance(x[1],str)]; bad=[x for x in res if isinstance(x[1],str)]
    good.sort(key=lambda x:(x[1][0],abs(x[1][1])))
    b=dict(good).get('base')
    for n,r in good[:top]: print('%5d %+3d  %s%s'%(r[0],r[1],n,'   <=== MATCH' if r[0]==0 and r[1]==0 else ''))
    if len(good)>top: print('... base',b,'of',len(good))
    for n,r in bad[:4]: print('ERR',n,r)
    if len(bad)>4: print(len(bad),'errors')
