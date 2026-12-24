"""Census of the not started functions. Reads .scratch/collect.json (census_collect.py) and retail's ELF; about 5 s."""
import json,sys,collections,re,struct; sys.path.insert(0,'tools')
import type_info as T
RET=T.Retail(); D=RET.data; SY=RET.syms
R=[tuple(r) for r in json.load(open('.scratch/collect.json'))]
U={u['name']:u for u in json.load(open('objdiff.json'))['units']}
def addr(n): return SY.get(n) or RET.address(n)   # symbol file first: an override can carry its base slot's address in its name
def raw(a,s): o=a-T.FILE_DELTA; return D[o:o+s]
AD={}                                   # address -> first name
for n,a in SY.items(): AD.setdefault(a,n)
def trim(b):                            # without the trailing alignment nops
    w=list(struct.unpack('<%dI'%(len(b)//4),b[:len(b)//4*4]))
    while len(w)>2 and w[-1]==0 and w[-2]!=0x03E00008 and w[-2]>>26 not in(2,): w.pop()
    return tuple(w)
F=[]
for u,n,dm,s,st,p in R: F.append(dict(u=u,n=n,dm=dm or n,s=s,st=st,p=p,a=addr(n),src='base_path' in U[u]))
for f in F: f['w']=trim(raw(f['a'],f['s'])) if f['a'] and f['s'] else ()
bodies=collections.defaultdict(list)
for f in F: bodies[f['w']].append(f)
def calls(f):
    o=[]
    for w in f['w']:
        if w>>26 in(2,3): t=(w&0x3FFFFFF)<<2; o.append((w>>26,t,AD.get(t,'func_%08X'%t)))
    return o
# the table of static initialisers
CT=set()
a=0x34869C
for i in range(300):
    v=RET.word(a+4*i)
    if not 0x100000<=v<0x310000: break
    CT.add(v)
DEL=SY.get('__builtin_delete')
def lib(u):
    return u.startswith(('sce/','libgcc/','lib/'))
def classify(f):
    w=f['w']; c=calls(f); names=[x[2] for x in c]
    if not f['s']: return 'zero','label without code'
    if f['a'] in RET.functions: return 'type info','type_info.py: '+str(RET.functions[f['a']])
    if lib(f['u']): return 'library',f['u']
    if f['n'].startswith('_GLOBAL_$') or f['a'] in CT: return 'static initialiser','name or initialiser table'
    if len(w)<=2 and w[0]>>26==2 and names[0].startswith('_$_'): return 'destructor copy','jumps to '+names[0]
    # deleting destructor of a class without members: vtable store and __builtin_delete
    if len(w)<=10 and any(x[1]==DEL for x in c) and any(x>>16&0xFC00==0x3000 or (x&0xFFFF)==1 and x>>26==0xC for x in w) and len(c)==1: return 'destructor copy','vtable and __builtin_delete only'
    same=[g for g in bodies[w] if g is not f]
    done=[g for g in same if g['st']!='Not started' and g['src']]
    if len(w)>4 and done: return 'inline copy','same bytes as %s (%s, 0x%08X, %s)'%(done[0]['n'],done[0]['u'],done[0]['a'],done[0]['st'])
    if len(w)<=4 and done: return 'tiny','same bytes as %d with a body'%len(done)
    if same: return 'copies, no body','same bytes as '+', '.join('%s (%s)'%(g['n'],g['u']) for g in same[:3])
    return 'rest',''
if __name__=='__main__':
    import pathlib
    bad=0
    for f in F:
        q=pathlib.Path('asm/nonmatchings')/f['u']/(f['n']+'.s')
        if f['s'] and q.exists():
            m=re.search(r'/\* [0-9A-F]+ ([0-9A-F]{8}) ',q.read_text())
            if m and int(m[1],16)!=f['a']: bad+=1; print('ADDRESS',f['n'],m[1],f['a'])
        elif f['st']=='Not started' and f['src'] and f['s']: print('NO ASM',f['u'],f['n'])
    print('address mismatches',bad)
    N=[f for f in F if f['st']=='Not started' and f['src']]
    for f in N: f['c'],f['why']=classify(f)
    C=collections.Counter(f['c'] for f in N); B=collections.Counter()
    for f in N: B[f['c']]+=f['s']
    print(len(CT),[(k,v,B[k]) for k,v in C.most_common()])
    for f in sorted(N,key=lambda f:f['a'] or 0):
        if f['c'] not in('type info','library','static initialiser') and (len(sys.argv)<2 or f['c'] in sys.argv[1:]): print('%08X %5d %-26s %-40s %s | %s'%(f['a'] or 0,f['s'],f['u'],f['n'][:60],f['c'],f['why'][:110]))
