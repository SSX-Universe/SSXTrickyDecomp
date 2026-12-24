"""acc.py <unit> <symbol> [max]: replace direct member reads/writes in one function by the REAL inline accessors
(those whose own copy is a symbol of retail) in every uniform combination, with 991111b."""
import sys,os,re,itertools,random,shutil
mx=int(sys.argv[3]) if len(sys.argv)>3 else 300
sys.argv=sys.argv[:3]; sys.path.insert(0,'.scratch')
import v
from concurrent.futures import ThreadPoolExecutor
SY=open('config/us/symbol_addrs.txt').read()+open('.scratch/target_syms').read()
SY=set(re.findall(r'[\w$]+__\d+\w+',SY))
D,r0=v.build('acc_base'+v.sym[:20]); 
if D is None: sys.exit('base: '+str(r0))
ii=open(D+'/a.ii').read(); shutil.rmtree(D,True)
G={}; Sg={}
for m in re.finditer(r'^(?:class|struct) (\w+)[^;{]*\{(.*?)^\};',ii,re.S|re.M):
    c,b=m[1],m[2]
    for a in re.finditer(r'\b(\w+)\(\)\s*(?:const)?\s*\{\s*return (&?)(\w+);\s*\}',b):
        if any(s.startswith('%s__%d%s'%(a[1],len(c),c)) for s in SY) or any(s.startswith('%s__C%d%s'%(a[1],len(c),c)) for s in SY): G.setdefault((a[2],a[3]),{})[a[1]]=c
    for a in re.finditer(r'void (\w+)\(([^,()]*?)(\w+)\)\s*\{\s*(\w+) = (\w+);\s*\}',b):
        if a[3]==a[5] and any(s.startswith('%s__%d%s'%(a[1],len(c),c)) for s in SY): Sg.setdefault(a[4],{})[a[1]]=c
t=open(v.src).read(); i=t.index(', %s);'%v.sym); s=t.index('\n',i)+1; e=t.find('\n#endif',s); e=len(t) if e<0 else e
F=t[s:e]; b0=F.index('\n{'); 
def body(f): return f[:b0],f[b0:]
IT=[]  # (label, regex, repl)
RCV=r'((?:\w+(?:\(\))?|\)|\])(?:->|\.))'
for (amp,mem),names in G.items():
    for n,c in names.items():
        for rc in sorted(set(re.findall(r'(\w+)(?:\(\)|\[\w+\])?(?:->|\.)%s\b'%mem,F[b0:]))):
            if amp: IT.append(('%s.&%s=%s'%(rc,mem,n),r'&((?:\w+(?:\(\))?(?:->|\.|::))*%s(?:\(\)|\[\w+\])?(?:->|\.))%s\b(?!\s*(?:->|\.|\[))'%(rc,mem),r'\g<1>%s()'%n))
            else: IT.append(('%s.%s=%s'%(rc,mem,n),r'(?<!&)(\b%s(?:\(\)|\[\w+\])?(?:->|\.))%s\b(?!\s*(?:[-+*/|&^]?=[^=]|\+\+|--))'%(rc,mem),r'\g<1>%s()'%n))
        if re.search(r'(?<![\w.>:"])%s\b'%mem,F[b0:]) and '::' in F[:b0] and not amp:
            IT.append(('this.%s=%s'%(mem,n),r'(?<![\w.>:&"])%s\b(?!\s*(?:[-+*/|&^]?=[^=]|\+\+|--|"))'%mem,'%s()'%n))
for mem,names in Sg.items():
    for n,c in names.items():
        for rc in sorted(set(re.findall(r'(\w+)(?:\(\)|\[\w+\])?(?:->|\.)%s = '%mem,F[b0:]))):
            IT.append(('%s.%s:=%s'%(rc,mem,n),r'(\b%s(?:\(\)|\[\w+\])?(?:->|\.))%s = ([^;]*);'%(rc,mem),r'\g<1>%s(\g<2>);'%n))
def app(c):
    h,f=body(F)
    for l,a,b in c: f=re.sub(a,b,f)
    return h+f
def run(cs):
    def one(c):
        x=app(c)
        if x==F: return c,None
        D,r=v.build('acc%x'%(hash(c)&0xffffffffff),subs=[(F,x)])
        if D: shutil.rmtree(D,True)
        else: return c,None if 'ERR' not in os.environ else print(c[0][0],r[:300])
        return c,r
    with ThreadPoolExecutor(4) as ex: return [(c,r) for c,r in ex.map(one,cs) if r]
R=run([(x,) for x in IT]); best=[(r0,())]+[(r,c) for c,r in R]
if 'SHOW' in os.environ:
    for r,c in [(r,c) for c,r in R]: print(r,c[0][0])
K=[c[0] for c,r in R if r[1]==r0[1] and r[0]<=r0[0]*2+8 or r<tuple(r0)]
L=[c for n in range(2,len(K)+1) for c in itertools.combinations(K,n) if len({x[0].split(':')[0].split('=')[0]+(':' if ':=' in x[0] else '') for x in c})==len(c)] if len(K)<=11 else None
random.seed(1)
if L is None:
    L=[tuple(K)]+list(itertools.combinations(K,2)); L+=[tuple(sorted(random.sample(K,random.randint(3,len(K))))) for _ in range(mx)]
if len(L)>mx: L=L[:mx//3]+random.sample(L,mx-mx//3)
best+=[(r,c) for c,r in run(L)]
best.sort(key=lambda x:(x[0][0],abs(x[0][1]),len(x[1])))
if best[0][0][0]: 
    import collections; print(sorted(collections.Counter(r for r,c in best).items())[:12])
print('%-55s base %s; %d accessors fit, %d kept, %d combos; best %s'%(v.sym[:55],r0,len(R),len(K),len(L),best[0][0]))
for r,c in best[:4]:
    if r[0]<r0[0]: print('     ',r,[x[0] for x in c])
sys.stdout.flush()
