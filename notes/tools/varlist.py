# notes/variables/<owner>.txt: vague parameters and locals, unnamed globals, Unknown members, per owner
import re,subprocess,os,collections
sh=lambda *c:subprocess.run(c,capture_output=True,text=True,errors='replace').stdout
R='tricky-base'; out=os.path.expanduser('~/tricky-workers/notes/variables'); os.makedirs(out,exist_ok=True)
def owner(f):
    p=f.split('/'); d=p[1] if len(p)>2 else 'root'; n=p[-1]
    if f.startswith('include/'): return 'sp2'
    if 'lessonman' in n: return 'n2'
    if d=='ui': return 'n2' if 'hudoverlay' in n else 'w15' if re.match('overlayman|replayoverlay|pausemenu|saveoverlay|uilistops',n) else 'sp2'
    if d=='ai': return 'n2' if '/control/' in f and 'cruise' not in n and 'railslide' not in n else 'w08'
    return {'main':'n1','visualfx':'n1','replay':'n1','sound':'n2','bx':'n2','fe':'w15','object':'p1','path':'p1','intersect':'p1','input':'p1','math':'p1','video':'p1','gamesock':'p1','shape':'p1','animation':'p1','render':'p2','camera':'p2'}.get(d,'sp2')
T=r'(?:const )?(?:unsigned |signed )?(?:int|float|bool|char|short|long|void)\b ?[*&]?'
G=re.compile(r'\b'+T+r'\s?(value|val|flag|flags|arg|param|which|data|ptr|temp|tmp|num|x[0-9]|a[0-9])\s*(?=[,);=])')
rows=collections.defaultdict(list); cnt=collections.Counter()
for f in sh('git','ls-tree','-r','--name-only',R,'src','include').split('\n'):
    if not re.search(r'\.(cpp|c|h|inc)$',f): continue
    o=owner(f)
    for i,l in enumerate(sh('git','show',f'{R}:{f}').split('\n'),1):
        c=l.split('//')[0]
        if 'INCLUDE_' in c: continue
        k=[]
        k+=['vague '+m for m in G.findall(c)]
        k+=['global '+m for m in re.findall(r'\bD_00[0-9A-F]{6}',c)]
        if re.search(r'/\* 0x|^\s+[\w:<>*& ]+\bUnknown[0-9A-F]+(\[\w+\])*;',c): k+=['member '+m for m in re.findall(r'\bUnknown[0-9A-F]+\b',c)]
        for x in k: rows[o].append((x.split()[0],f,i,l.strip()[:120])); cnt[o,x.split()[0]]+=1
for o,r in rows.items():
    r.sort(); open(f'{out}/{o}.txt','w').write('\n'.join(f'{a}\t{f}:{i}\t{l}' for a,f,i,l in r)+'\n')
    print(o,{k:v for (p,k),v in cnt.items() if p==o})
