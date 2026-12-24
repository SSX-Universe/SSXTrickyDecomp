# cmprows.py <before> <after>: compare per function; the class's rename is undone first
import sys,collections
def load(p):
    d=collections.defaultdict(list)
    for l in open(p):
        r=l.rstrip('\n').split('\t')
        d[(r[0],r[1].replace('13cAIUnknown730','5cGame').replace('cAIUnknown730','cGame'))].append(r[2:])
    return d
a,b=load(sys.argv[1]),load(sys.argv[2])
st=lambda r:r[0][1]
cnt=lambda d:collections.Counter(y[1] for x in d.values() for y in x)
print('before',dict(cnt(a)));print('after',dict(cnt(b)))
for k in a:
    if k not in b: print('GONE',k,a[k][0])
g=collections.Counter();out=[]
for k in b:
    x=a.get(k); y=b[k]
    if x is None: g['new row '+st(y)]+=1; out.append(('NEW',k,y[0])); continue
    if x[0]!=y[0]:
        kind=('tf ' if '__tf' in k[1] else 'other ')+st(x)+'->'+st(y)
        g[kind]+=1
        if '__tf' not in k[1]: out.append((kind,k,x[0],y[0]))
print(dict(g))
for o in out[:60]: print(o)
