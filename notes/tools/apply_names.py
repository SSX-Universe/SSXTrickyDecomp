"""n_names.py <map.tsv> [--check]: gives placeholders their names in src, include and config, and marks the descriptive ones"""
import re,subprocess,sys
rows=[l.rstrip("\n").split("\t") for l in open(sys.argv[1]) if l.strip() and l[0]!="#"]
check="--check" in sys.argv
files=subprocess.run(["git","ls-files","src","include","config","doc/problematic_functions.md","doc/data_sections.md"],capture_output=True,text=True).stdout.split("\n")
files=[f for f in files if f.endswith((".cpp",".c",".h",".inc",".txt",".md",".yaml"))]
T={f:open(f,encoding="utf-8",errors="surrogateescape",newline="").read() for f in files}
O=dict(T); SY="config/us/symbol_addrs.txt"
def rx(n): return re.compile(r"(?<![A-Za-z0-9_])"+re.escape(n)+r"(?=__[A-Z0-9]|(?![A-Za-z0-9_]))")
bad=0
for r in rows:
    old,new=r[0],r[1]; R=rx(old); N=rx(new)
    hits=[f for f in T if R.search(T[f])]
    if not any(f[:3] in("src","inc") for f in hits): print("not used:",old,new); continue
    clash=[f for f in O if f[:3] in("src","inc") and N.search(O[f])]
    if clash: print("exists already:",old,new,clash[:5])
    # its rows in symbol_addrs
    if not re.search(r"(?m)^\S*?"+re.escape(old)+r"\S* = ",T[SY]) :
        m=re.search(r"_([0-9A-F]{8})$",old)
        if m:
            full={x for f in hits for x in re.findall(r'INCLUDE_ASM\("[^"]*", ('+re.escape(old)+r'\S*?)\);',T[f])} or {old}
            a=int(m[1],16)
            for x in full:
                L=T[SY].split("\n"); best=None
                for i,l in enumerate(L):
                    k=re.match(r"\S+ = 0x([0-9A-Fa-f]+);",l)
                    if k and int(k[1],16)<a and (best is None or int(k[1],16)>=best[0]): best=(int(k[1],16),i)
                fn=old.startswith("func_")
                L.insert(best[1]+1,"%s = 0x%08X; //%s"%(x,a,"type:func" if fn else "")); T[SY]="\n".join(L)
    if r[2]=="d":
        T[SY]=re.sub(r"(?m)^(\S*?(?<![A-Za-z0-9])"+re.escape(old)+r"(?=__| )[^\n]*?)\s*$",lambda m:m[1]+(" descriptive" if "descriptive" not in m[1] and "//" in m[1] and not m[1].endswith("//") else "" if "descriptive" in m[1] else " descriptive" if m[1].endswith("//") else " // descriptive"),T[SY])
    else: T[SY]=re.sub(r"(?m)^("+re.escape(old)+r" = 0x\w+;) //$",r"\1",T[SY])
    B={f:[l for l in T[f].split("\n") if R.search(l)] for f in T}
    for f in T:
        if B[f]: T[f]=R.sub(lambda m:new,T[f])
    if r[2]=="d" and r[3]!="-":
        # the mark: above the declaration in a header (each class that declares it), else above the first in the .cpp
        D=re.compile(r"(?m)^([ \t]*)((?:(?:extern|static|virtual|const|unsigned|volatile|inline)\s+)*(?!return\b|new\b|delete\b|else\b)[A-Za-z_][\w:<>]*[\s*&]+(?:\(\*)?(?:const )?"+re.escape(new)+r"(?=[\s;\[(=)])[^\n]*)$")
        fn=not old.startswith("D_")
        done=0
        order=[f for f in T if f.endswith(".h")]+[f for f in T if f.endswith((".cpp",".c",".inc"))]
        for f in order:
            if done and not f.endswith(".h"): break
            if not B[f]: continue
            ms=[m for m in D.finditer(T[f])]
            def ok(m):
                ln=T[f][:m.start()].count("\n"); prev=T[f][:m.start()].rstrip("\n").split("\n")[-1]
                return "Descriptive name" not in prev
            # overloads: only lines that held this old name
            want={R.sub(lambda m:new,l) for l in B[f]}
            ms=[m for m in ms if m[0] in want and ok(m)]
            if not ms: continue
            if not f.endswith(".h"): ms=ms[:1]
            for m in reversed(ms):
                line=m[0]
                if not fn or "pathxsnd" in f or "yncbig" in f: line=re.sub(r"[ \t]*// (?!slot|size)[^\n]*$","",line)
                T[f]=T[f][:m.start()]+m[1]+"// Descriptive name: "+r[3]+".\n"+line+T[f][m.end():]; done+=1
            if not f.endswith(".h"): break
        if not done: print("no mark placed:",new)
if not check:
    n=0
    for f in T:
        if T[f]!=O[f]: open(f,"w",encoding="utf-8",errors="surrogateescape",newline="").write(T[f]); n+=1
    print(n,"files")
    long=[(f,i+1) for f in T if T[f]!=O[f] and f[:3] in("src","inc") for i,l in enumerate(T[f].split("\n")) if len(l)>120 and l not in O[f]]
    print("too long:",long)
