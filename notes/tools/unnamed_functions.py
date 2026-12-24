import re,subprocess,sys,collections
files=sys.argv[1:]
allsrc=subprocess.run(["git","grep","-n","-E",r"\bfunc_[0-9A-F]{8}\b","--","src","include"],capture_output=True,text=True).stdout.splitlines()
use=collections.defaultdict(list)
for l in allsrc:
    p,n,t=l.split(":",2)
    for f in set(re.findall(r"func_[0-9A-F]{8}",t)): use[f].append((p,n,t.strip()))
seen=set()
for p in files:
    try: t=open(p).read()
    except FileNotFoundError: print("no file",p); continue
    L=t.split("\n")
    for i,l in enumerate(L):
        m=re.match(r'INCLUDE_ASM\("[^"]*", (func_[0-9A-F]{8})(\S*)\);',l)
        if not m or m[1] in seen: continue
        seen.add(m[1]); f=m[1]
        print("##",p[4:],i+1,m[1]+m[2])
        if i+1<len(L) and L[i+1].startswith("#ifdef SKIP_ASM"):
            j=i+2; b=[]
            while j<len(L) and not re.match(r"#endif|INCLUDE_ASM",L[j]): b.append(L[j]); j+=1
            print("\n".join("  "+x[:140] for x in b[:26])); 
            if len(b)>26: print("  ... %d lines"%len(b))
        else: print("  (no body)")
        for q,n,x in use[f]:
            if "INCLUDE_ASM" in x or (q==p and i<int(n)<=i+8): continue
            print("    <",q[4:]+":"+n,x[:150])
