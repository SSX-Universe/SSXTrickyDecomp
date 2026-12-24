# drops locals: each `type name = expr;` replaced by its expression, one at a time and in pairs
import sys,re,itertools
g=[a for a in sys.argv if '/' in a and not a.endswith('.py')]
unit=[a for a in sys.argv[1:] if not a.startswith('-')][0]
import os
sig=os.environ['SIG']; t=open('src/%s.cpp'%unit).read()
a=t.index(sig); b=t.index('\n}\n',a)+3; S=t[a:b]
pat=re.compile(r'\n([ ]+)((?:const |static |unsigned )*[A-Za-z_]\w*(?: |[*&] ?| [*&]))(\w+) = ([^;{}]+);')
def block_end(x,i):
    d=0
    while i<len(x):
        if x[i]=='{': d+=1
        elif x[i]=='}':
            d-=1
            if d<0: return i
        i+=1
    return i
def drop(x,name,k):
    ms=[m for m in pat.finditer(x) if m[3]==name]
    if k>=len(ms): return None
    m=ms[k]; ty=m[2]
    if ty.strip() in('return','else'): return None
    e=block_end(x,m.end()); body=x[m.end():e]
    if re.search(r'\b%s\b\s*(?:[-+*/|&^]?=[^=]|\+\+|--)|(?:\+\+|--|&)\s*%s\b'%(name,name),body): return None
    n=len(re.findall(r'(?<![\w.>])%s\b'%name,body))
    if not n: return None
    ex=re.sub(r'\s*\n\s*',' ',m[4]); amp='&' in ty
    body=re.sub(r'(?<![\w.>])%s\b'%name,lambda q:'('+ex+')',body)
    return x[:m.start()]+body+x[e:]
c={}
names=[(m[3]) for m in pat.finditer(S)]
cnt={}; items=[]
for n in names: items.append((n,cnt.get(n,0))); cnt[n]=cnt.get(n,0)+1
V={}; ok=[]
for n,k in items:
    y=drop(S,n,k)
    if y: V['-%s%d'%(n,k)]=[(S,y)]; ok.append((n,k))
if os.environ.get('PAIRS','1')=='1':
    for (p,q) in itertools.combinations(ok,2):
        if p[0]==q[0]: continue
        y=drop(S,*p); y=y and drop(y,*q)
        if y: V['-%s%d -%s%d'%(p+q)]=[(S,y)]
print(len(ok),'locals:',' '.join(n for n,_ in ok))
