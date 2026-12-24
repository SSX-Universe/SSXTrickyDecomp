#!/usr/bin/env python3
"""tf_units.py [-v]: run in a worktree with obj/current built. For each class whose type info our objects write: the units that hold
it in retail (by address, tools/type_info.py) and the ones where we write it. Prints the classes where the two have no unit in common."""
import sys,re,json,os,bisect,collections
sys.path.insert(0,'tools')
import type_info as t
seg=[]
for l in open('config/us/ssxdvd.yaml'):
    m=re.match(r'\s*- \[(0x[0-9A-Fa-f]+),\s*(\w+)(?:,\s*([^\]\s]+))?',l)
    if m: seg.append((int(m[1],16)+0xFF000,m[3] or m[2]))
seg.sort(); starts=[a for a,_ in seg]
unit=lambda a: seg[bisect.bisect_right(starts,a)-1][1]
r=t.Retail()
R=collections.defaultdict(dict)
for a,c in sorted(r.functions.items()): R[c].setdefault(unit(a),a)
O=collections.defaultdict(list)
for u in json.load(open('objdiff.json'))['units']:
    p=u.get('base_path')
    if p and os.path.exists(p):
        for s in t.Object(p).symbols:
            if s[0].startswith('__tf') and s[3]==2 and s[2] and 0<s[4]<0xff00: O[s[0][4:]].append(u['name'])
wrong=collections.defaultdict(list); extra=collections.defaultdict(list); absent=[]
for c,us in sorted(O.items()):
    if c not in R: absent.append((c,us)); continue
    if not set(us)&set(R[c]): wrong[tuple(us),tuple(R[c])].append((min(R[c].values()),c))
    else:
        for u in set(us)-set(R[c]): extra[u].append(c)
name=lambda c:re.sub(r'^\d+','',c)
print(f'{len(O)} classes with type info in our objects, {len(R)} in retail')
print(f'{sum(map(len,wrong.values()))} classes that we write only in another unit than retail has them:')
for (us,rs),v in sorted(wrong.items(),key=lambda x:min(x[1])):
    print(f'\n== ours: {", ".join(us)} | retail: {", ".join(rs)} ({len(v)})')
    for a,c in sorted(v): print(f'  0x{a:08X} {name(c)}')
print(f'\n{sum(map(len,extra.values()))} further copies of ours in units where retail has none (the class is right somewhere else):')
for u,v in sorted(extra.items()): print(f'  {u}: {", ".join(map(name,v))}')
print(f'\n{len(absent)} classes with type info only in ours: '+', '.join(f'{name(c)} ({", ".join(u)})' for c,u in absent))
