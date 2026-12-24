# ai.cpp and its headers: apply once n1's c141d479 is in this branch. Run with -n for a dry run.
import re,sys,glob
C={}
def rd(f):
    if f not in C: C[f]=open(f,encoding='utf-8').read()
    return C[f]
def sub(f,pat,new,least=1):
    t,n=re.subn(pat,new,rd(f)); C[f]=t
    if n<least: sys.exit('NOT FOUND %s %s'%(f,pat))
A='src/ai/ai.cpp'; M='src/ai/aimanager.h'; H='src/ai/aistatehandler.h'; S='src/ai/aistate.h'
if 'kEndRace_RivalScene' not in rd(H): sys.exit("n1's step names are not here yet")
# the handler of the end of the race: its own members, only inside its functions
t=rd(A); parts=re.split(r'(?m)(?=^INCLUDE_ASM\()',t); n=0
for i,p in enumerate(parts):
    if '15cEndRaceHandler' in p.split('\n')[0]:
        for a,b in (('Unknown04','Step'),('Unknown08','FirstScene'),('Unknown0C','SecondScene')):
            p,k=re.subn(r'(?<![\w.>])'+a+r'\b',b,p); n+=k
        parts[i]=p
C[A]=''.join(parts); print('handler members',n)
sub(H,r'tEndRaceStep Unknown04; // the step of the sequence','tEndRaceStep Step;')
sub(H,r'tRaceLoadModeId Unknown08; // .*','tRaceLoadModeId FirstScene; // with a rival, kRaceLoadMode_None if there was none')
sub(H,r'tRaceLoadModeId Unknown0C;','tRaceLoadModeId SecondScene; // of the winner or loser')
# the manager's members
for f in (A,M):
    for a,b in (('Unknown4F8','IsLoading'),('Unknown4FC','LoadingRider'),('Unknown500','LoadingSlot'),('Unknown124','BoarderLoad'),
                ('UnknownDC','IsRestart'),('UnknownE0','HasNewRiders'),('UnknownE4','IsEyesViewHeld'),('func_00111108','resetRace')):
        sub(f,r'\b'+a+r'\b',b)
for f in sorted(glob.glob('src/**/*.cpp',recursive=True)):
    t=rd(f)
    t=re.sub(r'(\bAI->|\bai->|\bai\.)Unknown4F8\b',r'\1IsLoading',t)
    t=re.sub(r'(\bAI->|\bai->|\bai\.)Unknown08\b',r'\1EventTimer',t)
    t=re.sub(r'\bAI->Unknown124\b','AI->BoarderLoad',t)
    C[f]=t
sub(A,r'(?m)^    Unknown08 = 0\.0f;','    EventTimer = 0.0f;')
sub(S,r'float Unknown08;','float EventTimer; // descriptive name: the seconds since the start, or in showoff those left; ticks in the countdown')
if '-n' in sys.argv: print('dry run ok'); sys.exit()
for f,t in C.items():
    if t!=open(f,encoding='utf-8').read(): open(f,'w',encoding='utf-8',newline='\n').write(t); print(f)
