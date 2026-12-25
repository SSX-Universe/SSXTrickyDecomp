"""functions(root): every function with a body in the .cpp/.c files: dict file,line,name,mangled,body(list of lines),head(comment lines above)"""
import re,glob,os
LIBS={'lib','snd','mem','shape','realcore','gamesock','sce','libc','libgcc'}
def functions(root,libs=False):
    out=[]
    for p in sorted(glob.glob(root+'/src/**/*.c*',recursive=True)):
        if not p.endswith(('.c','.cpp')): continue
        f=p[len(root)+5:]
        if (f.split('/')[0] in LIBS)!=libs: continue
        L=open(p,errors='replace').read().split('\n'); mang=None; i=0
        while i<len(L):
            m=re.match(r'INCLUDE_ASM\("[^"]*",\s*([^)]*)\)',L[i])
            if m: mang=m.group(1).strip()
            if L[i]=='{':
                e=i+1
                while e<len(L) and L[e] not in('}','};'): e+=1
                s=i-1
                while s>=0 and L[s].strip() and not L[s].startswith(('#','//','INCLUDE','}')): s-=1
                sig=' '.join(x.strip() for x in L[s+1:i])
                h=s
                while h>=0 and L[h].startswith('//'): h-=1
                if L[e:e+1]==['}'] and '(' in sig and not re.match(r'(struct|class|enum|union|typedef|static const \w+\[|extern "C")',sig) and '= {' not in sig:
                    nm=re.search(r'([\w:~]+(?:operator[^(]*)?)\s*\(',sig)
                    out.append(dict(file=f,line=s+2,end=e+1,name=nm.group(1) if nm else sig[:40],sig=sig,mangled=mang,head=L[h+1:s+1],body=L[s+1:e+1]))
                    mang=None
                i=e
            i+=1
    return out
