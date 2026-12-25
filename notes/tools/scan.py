"""Faults of readability.md section 8 that a script can find. python3 .scratch/rd/scan.py [CLASS]   (run in a worktree)"""
import re,sys,os,glob,collections
sys.dont_write_bytecode=True; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from funcs import functions
F=functions('.'); O=collections.defaultdict(list)
H={p:open(p,errors='replace').read() for p in glob.glob('src/**/*.h',recursive=True)+glob.glob('src/**/*.c*',recursive=True)}
named=collections.defaultdict(set)                              # value -> names of float constants
for p,s in H.items():
    for m in re.finditer(r'(?:const float|#define)\s+(\w+)\s*(?:=)?\s*(-?\d+\.\d+f)\b\s*;?',s): named[float(m[2][:-1])].add(m[1])
members=collections.Counter(w for s in H.values() for w in re.findall(r'\bUnknown\w*',re.sub(r'//.*','',s)))
decl=collections.defaultdict(list)
for p,s in H.items():
    for l in s.split('\n'):
        m=re.search(r'\b(Unknown\w+)(?:\[[^;]*\])?;(.*)',l)
        if m and p.endswith('.h'): decl[m[1]].append((p,'//' in m[2]))
getters=collections.defaultdict(set)                            # name -> return types
for s in H.values():
    for m in re.finditer(r'^\s*(?:virtual |static |inline |const )*([\w:]+[ *&]+)(?:\w+::)?((?:get|is|has|count|find|Get|Is|Has|Count|Find)\w*)\(',s,re.M): getters[m[2]].add(m[1].strip())
for f in F:
    b=f['body']; code=[l.split('//')[0] for l in b]
    def hit(c,k,x=None): O[c].append((f['file'],f['line']+k,f['name'],(x or b[k]).strip()[:120]))
    for k,l in enumerate(code):
        if re.search(r'SetDrawLayer\((?:0x\w+|\d+)\)',l): hit('layer',k)
        if re.search(r'gBucketMan\.\w+\((?:0x\w+|\d+)\b|\bc\w+Node\(\d+,',l): hit('bucket',k)
        if re.search(r'CHCR = 0x',l) and '//' not in b[k]: hit('dma',k)
        if re.search(r'\((?:[\w.>-]*\w) \+ \w+\)->',l): hit('plusindex',k)
        if re.search(r'reinterpret_cast<cCourseRefMan\*>',l): hit('cast-refman',k)
        m=re.match(r'\s+(?:[\w\[\]]+(?:\([^()]*\))?(?:\.|->|::))*(\w+)\(.*\);\s*$',l)
        if m and '=' not in l and l.count('(')==l.count(')') and (not k or code[k-1].rstrip().endswith((';','{','}',':')) or not code[k-1].strip()) and m[1] in getters and 'void' not in getters[m[1]] and '//' not in b[k] and not re.match(r'\s*(return|delete)',l) and '//' not in (b[k-1] if k else ''): hit('unused-result',k)
        m=re.match(r'(\s+)([\w.>\[\]-]+) = ([^;]*);$',l)
        if m and k+1<len(b):
            q=re.match(r'(\s+)([\w.>\[\]-]+) = ([^;]*);$',code[k+1])
            if q and q[1]==m[1] and q[2]==m[2] and not re.search(r'(?<![\w.])'+re.escape(m[2])+r'(?!\w)',q[3]): hit('dead-store',k)
        for v in re.findall(r'(?<![\w.])\d+\.\d{4,}f',l):
            if float(v[:-1]) in named: hit('named-float',k,v+' = '+','.join(sorted(named[float(v[:-1])])))
        for u in re.findall(r'\bUnknown[0-9A-F]+\b',l): hit('unknown',k,u)
        if re.search(r'\bfunc_[0-9A-F]{8}\b',l) and k==0: hit('func-own',k)
        m=re.match(r'(\s+)case (?:\d+|0x\w+):',l)
        if m and '//' not in b[k]:                                # the cases of the same switch: same indent, up to its brace
            sib=[]
            for r in (range(k,-1,-1),range(k,len(code))):
                for q in r:
                    if code[q].strip() and len(code[q])-len(code[q].lstrip())<len(m[1]) or (q!=k and code[q].startswith(m[1]+'}')): break
                    if re.match(m[1]+r'case ',code[q]): sib.append(code[q])
            if any(re.search(r'case k?[A-Z]\w*[a-z_]\w*:',x) for x in sib): hit('half-named-switch',k)
    com=f['head']+[l for l in b if '//' in l]
    for x in com:
        if re.search(r'[Tt]he match\b|[Mm]atches only|lose the match|gives other code|rests on the match|works out the element',x): hit('matchcom',0,x)
        elif re.search(r'\d%, see|[Dd]oes(?:n.t| not) match yet|problematic_functions|handwritten_asm',x): hit('status-line(no fault)',0,x)
    M=[l.strip() for l in code if len(l.strip())>1]; W=8; seen={}
    for i in range(len(M)-W+1):
        w=tuple(M[i:i+W])
        if sum(len(x)>6 for x in w)<6: continue
        if w in seen and i-seen[w]>=W: hit('block8-twice',0,'8+ lines twice'); break
        seen.setdefault(w,i)
if len(sys.argv)>1:
    for x in O[sys.argv[1]]: print('%s:%d %s | %s'%x)
else:
    for c,x in sorted(O.items(),key=lambda q:-len(q[1])):
        d=collections.Counter(y[0].split('/')[0] for y in x); print('%-18s %4d places %4d functions %3d files  %s'%(c,len(x),len({y[:1]+y[2:3] for y in x}),len({y[0] for y in x}),dict(d.most_common(7))))
