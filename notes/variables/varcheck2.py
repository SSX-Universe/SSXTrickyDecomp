import json,re,collections
ex=json.load(open('/tmp/varex.json'))
c=collections.defaultdict(list)
def kind(ns):
    ns=[re.sub(r'\.NON_MATCHING$','',n) for n in ns]
    r=[n for n in ns if not re.match(r'^(D|jtbl|lit|literal)_[0-9A-Fa-f]{8}$',n)]
    if not r: return 'only D_ placeholder',ns[0]
    n=r[0]
    if re.match(r'^_\$tmp|^\$|^\.|^_\.tmp|^__tmp',n): return 'compiler temporary',n
    if re.search(r'[0-9A-Fa-f]{8}',n): return 'address in the name',n
    if 'nknown' in n: return 'Unknown name',n
    if re.match(r'^(_vt\$|__ti|__tf|_\$_)',n): return 'vtable/type info',n
    if n.endswith(('_bss','_data','_start','_end','_sbss','_sdata')) or n.startswith('main_'): return 'linker/splat label',n
    if re.search(r'\.\d+$',n): return 'static in a function',n
    return 'real name',n
for a,s,ns in ex['named in the built game']:
    k,n=kind(ns); c[k].append((a,s,n))
for k,v in sorted(c.items(),key=lambda x:-len(x[1])): print(f'{len(v):4} {k}',dict(collections.Counter(x[1] for x in v)),[(x[0],x[2]) for x in v[::max(1,len(v)//12)]][:14])
print('--- inside'); print(collections.Counter(x[2][0] for x in ex['inside a named object'])); print('--- none',ex['no name anywhere'])
json.dump(c,open('/tmp/varkind.json','w'))
