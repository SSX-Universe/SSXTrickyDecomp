"""Writes left_base.tsv: every function of the split's base commit with its state and, if not started, its kind.
Run it in a worktree that has that commit's object build (python3 configure.py -c --objects && ninja -j2), with w04's
left_census.py and left_census_collect.py (copies, beside this file): python3 <notes>/left_census_collect.py first, then this."""
import os,sys
sys.path[:0]=[os.path.dirname(os.path.abspath(__file__)),'tools']
from left_census import F,classify
K={'type info':'type info','library':'SDK','static initialiser':'static initialiser','destructor copy':'destructor copy',
   'inline copy':'inline copy','tiny':'tiny','zero':'label'}
def kind(f):
    if f['s'] and ((f['a'] or 0)>=0x2E5000 or f['u'].startswith(('sce/','libgcc/'))): return 'SDK'
    k=classify(f)[0]
    if k=='library': k=classify(dict(f,u='x'))[0]      # lib/ holds EA's speech library too
    return K.get(k,'real code')
n=0
with open(os.path.expanduser('~/tricky-workers/notes/left_base.tsv'),'w') as o:
    o.write('address\tsize\tname\tunit\tstate\tpercent\tkind\n')
    for f in sorted(F,key=lambda f:(f['a'] or 0,f['n'])):
        if not f['src']: continue
        n+=1; o.write('%08X\t%d\t%s\t%s\t%s\t%s\t%s\n'%(f['a'] or 0,f['s'],f['n'],f['u'],f['st'],'%.1f'%f['p'] if f['st']=='Partial' else '',kind(f) if f['st']=='Not started' else ''))
print(n,'functions')
