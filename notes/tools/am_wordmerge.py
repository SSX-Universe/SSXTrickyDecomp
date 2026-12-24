# word-level three-way merge of every conflicted source file; stops at a real conflict
import re,subprocess,sys,tempfile,os
def git(*a): return subprocess.run(['git',*a],capture_output=True,text=True).stdout
T=re.compile(r'\w+|[ \t]+|\n|[^\w\s]')
enc=lambda s:''.join(repr(t)+'\n' for t in T.findall(s))
bad=0
for f in git('diff','--name-only','--diff-filter=U').split():
    d=tempfile.mkdtemp(); p=[os.path.join(d,str(i)) for i in (2,1,3)]
    src=[git('show',f':{i}:{f}') for i in (2,1,3)]
    for q,s in zip(p,src):
        assert ''.join(T.findall(s))==s,f
        open(q,'w').write(enc(s))
    r=subprocess.run(['git','merge-file','-p','--diff3',*p],capture_output=True,text=True)
    if r.returncode:
        bad+=1; print(f,'real conflicts:',r.returncode)
        for m in list(re.finditer(r'<<<<<<< .*?>>>>>>> [^\n]*\n',r.stdout,re.S))[:8]: print(m[0].replace('\n',' ')[:300])
        continue
    out=''.join(eval(l) for l in r.stdout.splitlines()); open(f,'w').write(out); print(f,'merged,',len(out.splitlines()),'lines')
sys.exit(bool(bad))
