# rename_globals.py <map file> (run in the worktree root; w08): lines "D_XXXXXXXX name [c++ spelling]"; replaces tokens in src and labels in config (via rename_symbol)
import sys,re,os,subprocess
m={}
for l in open(sys.argv[1]):
    f=l.split()
    if f: m[f[0]]=(f[1],f[2] if len(f)>2 else f[1])
rx=re.compile(r"\b("+"|".join(m)+r")\b"); n=0
for d,_,fs in os.walk("src"):
    for f in fs:
        if not f.endswith((".cpp",".h",".c")): continue
        p=os.path.join(d,f); s=open(p,encoding="utf-8",errors="surrogateescape",newline="").read()
        t="".join(l if re.match(r"INCLUDE_",l) else rx.sub(lambda k:m[k.group(1)][1],l) for l in s.splitlines(True))
        if t!=s: open(p,"w",encoding="utf-8",errors="surrogateescape",newline="").write(t); n+=1
for a,(sym,_) in m.items():
    subprocess.check_call([sys.executable,"tools/rename_symbol.py","--data","0x"+a[2:],sym],stdout=subprocess.DEVNULL)
print(n,"files")
# The application pointer becomes a static member: its extern goes, and the class declares it
h="src/bx/appman.h"; t=open(h,encoding="utf-8").read()
if "extern cApplication* cAppMan::TheAppMan;\n" in t:
    t=t.replace("extern cApplication* cAppMan::TheAppMan;\n","").replace("    static cAppMan* getAppMan();\n","    static cAppMan* getAppMan();\n    // SSX 3 declares it cAppMan*; the game's code reads cApplication's members through it.\n    static class cApplication* TheAppMan;\n",1)
    open(h,"w",encoding="utf-8").write(t)
