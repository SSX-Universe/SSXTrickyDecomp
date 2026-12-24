# Lists the float constants that are exactly deg2rad(d) or kph2cps(k): file, line, owner, constant, round value, which
# factor gives it (ours, SSX 3's, or both), the code. d in half degrees, k in whole km/h.
import math,os,re,struct,subprocess
f=lambda x: struct.unpack('f',struct.pack('f',x))[0]
PI=f(math.pi)
F={'deg2rad':(f(PI/180),f(f(3.141593)/180)),'kph2cps':(f(27.777777),f(100/f(3.6)))}
T={}
for kind,vals in (('deg2rad',[i/2 for i in range(1,1441)]),('kph2cps',range(1,301))):
    for v in vals:
        a,b=(f(v*x) for x in F[kind])
        for x in {a,b}: T.setdefault(x,[]).append((kind,v,'both' if a==b else 'ours' if x==a else 'ssx3'))
def owner(p):
    b=os.path.basename(p)
    if p.startswith(('src/ai/motion','src/ai/control/','src/world')): return 'p1'
    if p.startswith('src/ai/'): return 'n1' if re.match(r'(ai|player|computer|aimanager|boarderhandler|boardercontrol)\.',b) else 'w08' if b.startswith('board') else ''
    if p.startswith(('src/sound','src/main')): return 'n2'
    if p.startswith(('src/object','src/animation')) or b=='charmodel.h': return 'p2'
    if p.startswith(('src/fe','src/ui')): return 'w15'
    return ''
for p in subprocess.check_output(['git','ls-files','src','include'],text=True).split():
    if not re.search(r'\.(c|cpp|h)$',p) or re.match(r'(src/snd|src/lib|src/sce|src/libgcc|src/libc)',p): continue
    for n,l in enumerate(open(p,errors='replace'),1):
        if 'INCLUDE_' in l or 'inline float' in l or 'kPi = ' in l: continue
        for m in re.finditer(r'(?<![\w.])\d+\.\d{4,}f?\b(?!e)',l.split('//')[0]):
            for kind,v,which in T.get(f(float(m[0].rstrip('f'))),[]):
                print(p,n,owner(p),m[0],'%s(%g)'%(kind,v),which,l.strip()[:110],sep='\t')
