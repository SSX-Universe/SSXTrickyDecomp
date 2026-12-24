"""What is left once all ranges are in: python3 ~/tricky-workers/notes/left.py, in any worktree (reads git objects only).
Reads left_base.tsv and left_branches.txt beside it; writes left.tsv and left.md. A function is taken off when a branch has
a body for it, with no row in doc/problematic_functions.md and no percentage in the comment above the body."""
import subprocess,re,os,collections,sys
H=os.path.dirname(os.path.abspath(__file__))+'/'
INC=re.compile(r'^\s*INCLUDE_ASM\("([^"]+)",\s*([^)]+?)\)',re.M)
def git(*a,**k):
    r=subprocess.run(['git',*a],capture_output=True,text=True,**k)
    if r.returncode: sys.exit('git %s: %s'%(' '.join(a),r.stderr))
    return r.stdout
def read(h):
    """address -> (unit, name, body or None, percent or None, matches with 991111b by its row)"""
    sy={}
    for l in git('show',h+':config/us/symbol_addrs.txt').splitlines():
        m=re.match(r'\s*([^\s/]\S*)\s*=\s*0x([0-9A-Fa-f]+);',l)
        if m: sy.setdefault(m[1],int(m[2],16))
    rows={}
    for l in git('show',h+':doc/problematic_functions.md').splitlines():
        if l.startswith('| `'):
            c=l.split(' | '); p=re.search(r'(\d+(?:\.\d+)?)\s*%',c[2] if len(c)>2 else '')
            for n in re.findall(r'`([^`]+)`',c[0]): rows[n]=(float(p[1]) if p else 0.0,bool(re.search(r'[Mm]atch(es|ed)?( also)? with 991111b',l)))
    files=[f for f in git('ls-tree','-r','--name-only',h,'src').splitlines() if f.endswith(('.cpp','.c'))]
    p=subprocess.run(['git','cat-file','--batch'],input=''.join('%s:%s\n'%(h,f) for f in files).encode(),capture_output=True).stdout
    out={}; i=0; T=headers(h); inl=inlines(T); memo={}
    def reach(f):
        """the headers a file includes, directly or not"""
        if f not in memo:
            seen=set(); todo=[f]
            while todo:
                x=todo.pop()
                for q in re.findall(r'^\s*#\s*include\s*"([^"]+)"',T.get(x,''),re.M):
                    for y in ('src/'+q,'include/'+q,os.path.dirname(x)+'/'+q):
                        if y in T and y not in seen: seen.add(y); todo.append(y)
            memo[f]=seen
        return memo[f]
    for f in files:
        j=p.index(b'\n',i); n=int(p[i:j].split()[-1]); t=p[j+1:j+1+n].decode(errors='replace'); i=j+2+n
        ms=list(INC.finditer(t)); T[f]=t
        for k,m in enumerate(ms):
            rest=t[m.end():ms[k+1].start() if k+1<len(ms) else len(t)]
            r=re.match(r'\s*;?\s*(?://[^\n]*\n\s*)*#ifdef SKIP_ASM\n(.*?)\n#endif',rest,re.S)
            name=m[2]; a=sy.get(name)
            if a is None:
                q=re.search(r'(?:func_|D_)([0-9A-Fa-f]{8})',name); a=int(q[1],16) if q else None
            if a is None: noaddr.add((h,name)); continue
            body=r[1] if r else None; pct=None; ok=False
            if body is None:      # an inline member of a header the unit includes: the compiler writes the copy, no body in the .cpp
                g=re.match(r'(?:(_\$_)|(\w*?)__(?=C?\d))C?(\d+)(\w+)$',name)
                if g and not name.startswith('__tf') and len(g[4])>=int(g[3]):
                    c=g[4][:int(g[3])]; args=g[4][int(g[3]):]
                    for x in inl.get((c,'~'+c if g[1] else g[2] or c),()):
                        if x[0] in reach(f) and x[1]==(args in ('','v')): body='// inline function of a header'; break
            if body is not None:
                c=re.findall(r'^\s*//\s*(\d+(?:\.\d+)?)\s*%(?:[^\n]*see doc/|\s*$)',body,re.M)
                if name in rows: pct,ok=rows[name]
                elif c: pct=float(c[0])
            out[a]=(m[1],name,body,pct,ok)
    return out
noaddr=set()
def headers(h):
    """path -> text of every header"""
    fs=[f for f in git('ls-tree','-r','--name-only',h,'src','include').splitlines() if f.endswith('.h')]
    p=subprocess.run(['git','cat-file','--batch'],input=''.join('%s:%s\n'%(h,f) for f in fs).encode(),capture_output=True).stdout
    out={}; i=0
    for f in fs:
        j=p.index(b'\n',i); n=int(p[i:j].split()[-1]); out[f]=p[j+1:j+1+n].decode(errors='replace'); i=j+2+n
    return out
def close(t,i):
    d=0
    for m in re.compile(r'[{}]').finditer(t,i):
        d+=1 if m[0]=='{' else -1
        if d==0: return m.start()
    return len(t)
MEM=re.compile(r'(~?\b[A-Za-z_]\w*)\s*\(([^;{}()]*(?:\([^;{}()]*\)[^;{}()]*)*)\)\s*(?:const\s*)?(?::[^;{}]*)?$')
def inlines(T):
    """(class, member) -> [(header, takes no arguments)] of the members with a body in a header"""
    out={}
    for f,t in T.items():
        t=re.sub(r'//[^\n]*|/\*.*?\*/','',t,flags=re.S)
        for m in re.finditer(r'\b(?:class|struct)\s+(\w+)\s*(?::[^;{}()]*)?\{',t):
            i=m.end(); e=close(t,m.end()-1); start=i
            while True:
                k=t.find('{',i,e)
                if k<0: break
                head=t[start:k]; head=head[max(head.rfind(';'),head.rfind('}'))+1:]; q=MEM.search(head)
                if q: out.setdefault((m[1],q[1]),[]).append((f,q[2].strip() in ('','void')))
                i=start=close(t,k)+1
        for m in re.finditer(r'\binline\b[^;{}]*?\b(\w+)::(~?\w+)\s*\(([^;{}]*?)\)\s*(?:const\s*)?(?::[^;{}:][^;{}]*)?\{',t):
            out.setdefault((m[1],m[2]),[]).append((f,m[3].strip() in ('','void')))
    return out
def norm(b): return re.sub(r'\s+',' ',re.sub(r'//[^\n]*','',b)) if b is not None else None
base=[l.rstrip('\n').split('\t') for l in open(H+'left_base.tsv')][1:]
SPLIT='b8406d35'
cache={}
def get(h):
    h=git('rev-parse','--short=8',h+'^{commit}').strip()
    if h not in cache: cache[h]=read(h)
    return h,cache[h]
fill={}    # the same for the older branches that only fill gaps
st={}      # address -> list of (kind, percent or None, who, branch)
heads=[]; bh={}
for l in open(H+'left_branches.txt'):
    if l.startswith('#') or not l.strip(): continue
    kind,b,who=l.split()[:3]
    h,B=get(b); bh[b]=h; mb,M=get(git('merge-base',SPLIT,h).strip())
    n=0
    for a,(u,name,body,pct,ok) in B.items():
        if body is None: continue
        o=M.get(a)
        same=o and norm(o[2])==norm(body) and o[3]==pct and o[4]==ok
        if same: continue
        n+=1; (fill if kind=='fill' else st).setdefault(a,[]).append((kind,None if pct is None or ok else pct,who,b))
    heads.append((kind,b,h,who,n))
byinline=[]; left=[]; off=collections.Counter(); offb=collections.Counter()
names={}; moved=collections.OrderedDict(); fills=[]
for h,B in cache.items():
    for a,v in B.items(): names.setdefault(a,v[1])
seen=set()
for a,s,name,unit,state,pct,kind in base:
    A=int(a,16); s=int(s); v=st.get(A,[]) if A else []; seen.add(A)
    if not v and state=='Not started' and A in fill:
        v=fill[A]; x=([y for y in v if y[1] is None] or v)[0]
        m=moved.setdefault(x[3],[x[2],0,0,0,A,A]); m[1 if x[1] is None else 2]+=1; m[3]+=s; m[4]=min(m[4],A); m[5]=max(m[5],A+s); fills.append(A)
    land=[x for x in v if x[0]=='land']; pick=land if any(x[1] is not None for x in land) and not any(x[1] is None for x in land) else v
    # the land batches' partials win over an older version that matched with a form that was sent back
    new=None
    if pick:
        good=[x for x in pick if x[1] is None]
        new=good[0] if good else max(pick,key=lambda x:x[1])
    if state=='Matching':
        # only a batch or a range on the split can make it a partial again
        w=[x for x in pick if x[0]!='old']
        if w and all(x[1] is not None for x in w): state2,p,who,b='partial',max(x[1] for x in w),w[0][2],w[0][3]
        else: continue
    elif new and new[1] is None:
        if state=='Not started' and any(cache[bh[x[3]]].get(A,(0,0,''))[2]=='// inline function of a header' for x in good): byinline.append((A,name,unit))
        off[state]+=1; offb[state]+=s; continue
    elif new: state2,p,who,b='partial',max(new[1],float(pct or 0)) if new[0]=='old' else new[1],new[2],new[3]
    elif state=='Partial': state2,p,who,b='partial',float(pct),'','b8406d35'
    else: state2,p,who,b='not started',None,'',''
    left.append((A,s,name,unit,state2,p,kind if state2=='not started' else '',who,b))
left.sort()
with open(H+'left.tsv','w') as o:
    o.write('address\tsize\tname\tunit\tstate\tpercent\tkind\tworker\tbranch\n')
    for A,s,n,u,t,p,k,w,b in left: o.write('%08X\t%d\t%s\t%s\t%s\t%s\t%s\t%s\t%s\n'%(A,s,n,u,t,'' if p is None else '%.1f'%p,k,w,b))
P=[x for x in left if x[4]=='partial']; NS=[x for x in left if x[4]=='not started']
C=collections.Counter(x[6] for x in NS); CB=collections.Counter()
for x in NS: CB[x[6]]+=x[1]
R=[x for x in NS if x[6]=='real code']
out=['# What is left once all ranges are in (w07)','',
'Made by notes/left.py from the sources and rows of the branches in notes/left_branches.txt, on the split\'s '+SPLIT+' (notes/left_base.tsv). Nothing was built for the branches. Every function: notes/left.tsv.','',
'## Totals','','| | Functions | Bytes |','|---|---|---|']
for k,n in C.most_common(): out.append('| not started: %s | %d | %d |'%('**real code**' if k=='real code' else k,n,CB[k]))
out.append('| **not started, all** | %d | %d |'%(len(NS),sum(x[1] for x in NS)))
for lo,hi,t in((99,101,'99% and up'),(95,99,'95 to 99%'),(80,95,'80 to 95%'),(-1,80,'below 80%')):
    q=[x for x in P if lo<=x[5]<hi]; out.append('| partial, %s | %d | %d |'%(t,len(q),sum(x[1] for x in q)))
out.append('| **partial, all** | %d | %d |'%(len(P),sum(x[1] for x in P)))
out+=['','Taken off by a body in a branch: %d not started (%d bytes) and %d partials.'%(off['Not started'],offb['Not started'],off['Partial']),'']
out+=['## Bodies that no range on the split has yet','','These functions have a body only in an older branch. They count as done or partial above, but somebody has to move them to the split.','','| Branch | Worker | No percentage | Partial | Bytes | Between |','|---|---|---|---|---|---|']
for b,(w,m,q,n,lo,hi) in sorted(moved.items(),key=lambda i:-i[1][3]): out.append('| %s | %s | %d | %d | %d | %06X-%06X |'%(b,w,m,q,n,lo,hi))
out.append('')
# areas: neighbours in address order; a new area where the bytes reach about 1/16 or the gap is over 0x8000
tot=sum(x[1] for x in R); lim=max(tot/16,1); areas=[]; cur=[]
for x in R:
    if cur and (sum(y[1] for y in cur)+x[1]/2>lim or x[0]-cur[-1][0]>0x8000): areas.append(cur); cur=[]
    cur.append(x)
if cur: areas.append(cur)
out+=['## Areas with most real code left','','An area ends at about a sixteenth of all real code (%d bytes) or at a gap of 0x8000 without any.'%(tot//16),'','| Range | Functions | Bytes | Units (functions, bytes) |','|---|---|---|---|']
for q in sorted(areas,key=lambda q:-sum(x[1] for x in q)):
    U=collections.OrderedDict()
    for x in q: U.setdefault(x[3],[0,0]); U[x[3]][0]+=1; U[x[3]][1]+=x[1]
    top=sorted(U.items(),key=lambda i:-i[1][1])
    out.append('| %06X-%06X | %d | %d | %s%s |'%(q[0][0],q[-1][0]+q[-1][1],len(q),sum(x[1] for x in q),', '.join('%s (%d, %d)'%(u,n,b) for u,(n,b) in top[:6]),' and %d more units'%(len(top)-6) if len(top)>6 else ''))
U={}
for x in P: q=U.setdefault(x[3],[0,0,0,x[0]]); q[0]+=1; q[1]+=x[1]; q[2]+=x[5]<95; q[3]=min(q[3],x[0])
out+=['','## Partials by unit, the 25 with most bytes','','| Unit | From | Partials | Below 95% | Bytes |','|---|---|---|---|---|']
out+=['| %s | %06X | %d | %d | %d |'%(u,a,n,l,b) for u,(n,b,l,a) in sorted(U.items(),key=lambda i:-i[1][1])[:25]]
out+=['','## Largest functions of real code','','| Address | Size | Unit | Name |','|---|---|---|---|']+['| %08X | %d | %s | `%s` |'%(x[0],x[1],x[3],x[2]) for x in sorted(R,key=lambda x:-x[1])[:25]]
out+=['','## Branches read','','| Kind | Branch | Commit | Worker | Bodies or percentages of its own |','|---|---|---|---|---|']+['| %s | %s | %s | %s | %d |'%x for x in heads]
note=H+'left_notes.md'
if os.path.exists(note): out+=['',open(note).read().rstrip()]
open(H+'left.md','w').write('\n'.join(out)+'\n')
print(len(NS),'not started',dict(C)); print(len(P),'partial; off',dict(off)); print('no address:',len(noaddr),sorted(noaddr)[:8])
print('branch bodies at addresses not in the base:',[(hex(a),names.get(a),v[0][3]) for a,v in sorted(st.items()) if a not in seen][:30])
print('went from matching to partial:',[(hex(x[0]),x[2],x[8]) for x in P if x[0] in {int(b[0],16) for b in base if b[4]=='Matching'}])
open(H+'left_inline.tsv','w').write(''.join('%08X\t%s\t%s\n'%x for x in byinline)); print('taken off for an inline member of a header:',len(byinline))
