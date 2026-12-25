import sys,re,subprocess,glob,collections,bisect
sys.path.insert(0,'tools'); import name_progress as np, inspect
src=inspect.getsource(np.variable_names).replace('return len(named)','globals()["OUT"]=(objects,names,sized,refs,elsewhere); return len(named)')
exec(src,np.__dict__); print('count',np.__dict__['variable_names']())
objects,names,sized,refs,elsewhere=np.OUT
P=np.PLACEHOLDER_DATA
un=sorted(a for a in objects if a not in names or P.match(names[a]))
sec=lambda a:next((n for n,(l,h) in zip(('.data','.sdata','.sbss','.bss'),np.DATA_SECTIONS) if l<=a<h),'.rodata')
print('unnamed',len(un),collections.Counter(map(sec,un)),'no entry at all',sum(a not in names for a in un))
elfs=[f for f in glob.glob('out/*')+glob.glob('build/*.elf') if open(f,'rb').read(4)==b'\x7fELF']; print(elfs)
best=collections.defaultdict(list)
for e in elfs:
    for l in subprocess.run(['readelf','-sW',e],capture_output=True,text=True,errors='replace').stdout.splitlines():
        p=l.split()
        if len(p)>=8 and re.match(r'\d+:$',p[0]) and p[3] in('OBJECT','NOTYPE'):
            a=int(p[1],16); s=int(p[2],0)
            if any(lo<=a<hi for lo,hi in np.DATA_SECTIONS): best[a].append((p[7],s,p[3]))
print('elf data symbols',sum(map(len,best.values())),'at',len(best))
ranges=sorted((a,a+s,n) for a,v in best.items() for n,s,t in v if s and not P.match(n))
A=B=C=0; ex=collections.defaultdict(list)
for a in un:
    here=[n for n,s,t in best.get(a,[]) if not P.match(n) and not n.startswith(('.','$'))]
    ins=[r for r in ranges if r[0]<a<r[1]]
    k='named in the built game' if here else 'inside a named object' if ins else 'no name anywhere'
    ex[k].append((hex(a),sec(a),here[:2] or [r[2] for r in ins][:1]))
for k,v in ex.items(): print(k,len(v),v[:8])
insz=[(lo,hi) for lo,hi in sized]
nodes=ex['no name anywhere']; gaps=[int(nodes[i+1][0],16)-int(nodes[i][0],16) for i in range(len(nodes)-1)]
print('unnamed close together: gap 4',sum(g==4 for g in gaps),'8',sum(g==8 for g in gaps),'<=16',sum(g<=16 for g in gaps))
json=__import__('json'); json.dump(ex,open('/tmp/varex.json','w'))
ln=[l for l in np.symbol_lines() if re.match(r'\s*D_[0-9A-Fa-f]{8}\s*=',l)]
print('placeholder lines in the symbol files',len(ln)); print('\n'.join(ln[:5]))
