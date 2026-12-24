import re,subprocess
for f in subprocess.run(["git","ls-files","src","include"],capture_output=True,text=True).stdout.split():
    if not f.endswith((".h",".cpp")): continue
    cls=None
    for l in open(f).read().split("\n"):
        m=re.match(r"(?:class|struct) (\w+)[^;]*$",l)
        if m: cls=m[1]
        m=re.search(r"\b(func_[0-9A-F]{8})\(([^)]*)\)( const)?\s*\{ (.*) \}",l)
        if m and not re.search(r"Unknown[0-9A-F]|unknown",m[4]): print(f[4:],cls,l.strip()[:150])
