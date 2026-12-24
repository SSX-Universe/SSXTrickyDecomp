# usage: alt.py <compiler 114|136|old|c114...> <unit> [symbol]   scratch check with another compiler (read-only use of ~/ssx3 tools)
import sys,os,subprocess,json,glob
sys.path.insert(0,'tools'); import match_rules
H=os.path.expanduser('~')
cc,unit=sys.argv[1:3]; sym=sys.argv[3] if len(sys.argv)>3 else None
extra=os.environ.get('XF','').split()
u=[x for x in json.load(open('objdiff.json'))['units'] if x['name']==unit][0]
o='.scratch/alt/%s.%s.o'%(unit.replace('/','_'),cc); os.makedirs('.scratch/alt',exist_ok=True)
inc='-Iinclude -Isrc -isystem include/sdk/ee -isystem include/gcc -DSKIP_ASM -O2 -G0'.split()
lang=[] if cc.startswith('c') else ['-xc++','-fno-exceptions','-fno-rtti']
v=cc.lstrip('c')
if v=='old':
    D='tools/cc/ee-991111-01'; cmd=[D+'/bin/ee-gcc','-c']+lang+inc+['-B%s/lib/gcc-lib/ee/2.9-ee-991111-01/'%D,'-fomit-frame-pointer','-fno-edge-lcm']
else:
    D=H+'/ssx3/tools/cc/eegcc-2.95.3-V1.'+v[1:]
    exe=[e for e in glob.glob(D+'/bin/*.exe')][0]
    cmd=['wine',exe,'-c']+lang+inc+['-B%s/lib/gcc-lib/ee/2.95.3/'%D]
env=dict(os.environ,WINEPREFIX=os.path.abspath('.scratch/wine'),WINEDEBUG='-all',DISPLAY='')
AS=os.environ.get('AS')
def run(c):
    r=subprocess.run(c,env=env,capture_output=True,text=True)
    if r.returncode: sys.exit(' '.join(c)+'\n'+r.stdout+r.stderr)
if AS:
    cmd[cmd.index('-c')]='-S'
    run(cmd+extra+['src/%s.cpp'%unit,'-o',o+'.s'])
    L=H+'/ssx3/tools/cc/'
    if AS=='dec':
        sys.path.insert(0,'.scratch'); import fixs
        t=fixs.fix(open(o+'.s').read())
        open(o+'.s','w').write(t)
    A={'dec':['tools/binutils/mips-ps2-decompals-as','-no-pad-sections','-EL','-march=5900','-mabi=eabi','-Iinclude'],
       'as14':['wine',L+'eegcc-2.95.3-V1.14/lib/gcc-lib/ee/2.95.3/as.exe','-EL','-Iinclude','-G0'],
       'ps14':['wine',L+'eegcc-2.95.3-V1.14/lib/gcc-lib/ee/2.95.3/ps2eeas.exe','-Iinclude'],
       'as36':['wine',L+'eegcc-2.95.3-V1.36/ee/bin/as.exe','-EL','-Iinclude','-G0'],
       'ps36':['wine',L+'eegcc-2.95.3-V1.36/ee/bin/Ps2EeAs.exe','-Iinclude'],
       'eeas':['tools/cc/ee-991111-01/lib/gcc-lib/ee/2.9-ee-991111-01/as','-EL','-Iinclude','-G0']}[AS]
    run(A+[o+'.s','-o',o])
else: run(cmd+extra+['src/%s.cpp'%unit,'-o',o])
j='.scratch/alt/o.json'
r=subprocess.run(['tools/objdiff/objdiff-cli-linux-x86_64','diff','-1',u['target_path'],'-2',o,'-o',j,'--format','json']+([sym] if sym else []),capture_output=True,text=True)
if r.returncode: sys.exit(r.stdout+r.stderr)
d=json.load(open(j))
R={s['name']:s for s in d['right']['symbols'] if s.get('kind')=='SYMBOL_FUNCTION'}
n=t=0
for l in d['left']['symbols']:
    if l.get('kind')!='SYMBOL_FUNCTION' or l['name'] not in R or not R[l['name']].get('instructions'): continue
    if sym and l['name']!=sym: continue
    m,p,notes=match_rules.compare(l,R[l['name']]); t+=1; n+=m
    print('MATCH ' if m else '%5.1f%%'%p,l['name'],l.get('size'),R[l['name']].get('size'))
    if sym and not m:
        a,b=match_rules.rows(l),match_rules.rows(R[sym])
        for k in range(max(len(a),len(b))):
            x,kx=a[k] if k<len(a) else ('',''); y,ky=b[k] if k<len(b) else ('','')
            print('!!' if kx or ky else '  ','%4X  %-42s | %s'%(k*4,x,y))
print(n,'of',t)
