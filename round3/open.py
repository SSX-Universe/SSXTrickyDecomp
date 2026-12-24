import re,subprocess,collections,sys,os
os.chdir('/home/glitcher/SSXTrickyDecomp'); REF=sys.argv[1] if len(sys.argv)>1 else 'origin/main'
g=lambda p:subprocess.check_output(['git','show',f'{REF}:{p}']).decode()
m=g('MATCHING.md'); y=g('config/us/ssxdvd.yaml'); s=g('config/us/symbol_addrs.txt')
addr={n:int(a,16) for a,n in ((int(a,16) and a,n) for a,n in re.findall(r'^\s+- \[(0x[0-9a-fA-F]+), \w+, ([^\],]+)\]',y,re.M))}
# headings
print([l for l in m.splitlines() if l.startswith('#')][:12])
i=m.find('Not started'); 
unit=None; rows=[]; ns=[]
for l in m.splitlines():
    h=re.match(r'#+ .*`([^`]+)`',l)
    if h: unit=h.group(1)
    r=re.match(r'\| `(.+)` \| (Partial|Matching[^|]*) \| ([\d.]+)% \| (\d+) \|',l)
    if r and r.group(2)=='Partial': rows.append((unit,r.group(1),float(r.group(3)),int(r.group(4))))
print('partials',len(rows),'bytes',sum(r[3] for r in rows))
tab=re.findall(r'^\| `([^`]+)` \| ([^|]*) \| (\d+) \| (\d+) \| (\d+) \| (\d+) \|',m,re.M)
seen={}
for u,k,a,p,n,t in tab: seen[u]=(int(a),int(p),int(n),int(t))
print('units',len(seen),'notstarted',sum(v[2] for v in seen.values()))
for u,v in sorted(seen.items(),key=lambda x:-x[1][2])[:60]: print('NS',v[2],u,end='; ')
print()
b=collections.Counter()
for r in rows: b[('99+' if r[2]>=99 else '95+' if r[2]>=95 else '80+' if r[2]>=80 else '<80')]+=1
print(b)
cu=collections.defaultdict(lambda:[0,0])
for r in rows: cu[r[0]][0]+=1; cu[r[0]][1]+=r[3]
for u,(n,z) in sorted(cu.items(),key=lambda x:-x[1][1]): print(n,z,u,'|',' '.join(f"{r[2]:.0f}%/{r[3]}" for r in rows if r[0]==u)[:110])
