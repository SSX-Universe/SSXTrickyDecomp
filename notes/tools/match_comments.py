"""Lists comments in src and include that talk about the match rather than the game."""
import re,subprocess,sys,collections
W=re.compile(r"\bmatch(es|ed|ing)?\b|\bretail\b|\d+(\.\d+)?\s?%|\bcompiler\b|\bgcc\b|\bregister|\binlined?\b|\bpartial\b|\bobjdiff\b|\bcodegen\b|\bschedul|\b0x00[12]\w{5}\b|doesn't match|\bpermut|\bdecomp",re.I)
fs=subprocess.run(['git','ls-files','src'],capture_output=True,text=True).stdout.split()
skip=re.compile(r'src/(snd|shape|mem|realcore|gamesock|lib|libgcc|libc|sce|decoder|refpack|huff)/')
out=[]
for f in fs:
    if skip.match(f) or not f.endswith(('.cpp','.h','.inc','.c')): continue
    L=open(f,errors='replace').read().split('\n'); i=0
    while i<len(L):
        s=L[i]; m=re.search(r'(?<![:"])//',s)
        if not m: i+=1; continue
        whole=s.lstrip().startswith('//'); j=i+1
        if whole:
            while j<len(L) and L[j].lstrip().startswith('//'): j+=1
        text='\n'.join(L[i:j]) if whole else s[m.start():]
        if W.search(text): out.append((f,i+1,j if whole else i+1,'\n'.join(L[i:j]) if whole else s.strip(),L[j].strip()[:90] if whole and j<len(L) else ''))
        i=j
c=collections.Counter(o[0].split('/')[1] for o in out); print(len(out),dict(c))
mode=sys.argv[1] if len(sys.argv)>1 else ''
for f,a,b,t,n in out:
    if re.match(mode,f): print('@%s:%d-%d  >> %s\n%s'%(f,a,b,n,t))
