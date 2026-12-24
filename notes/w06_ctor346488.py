import subprocess
def rd(p): return open(p).read()
def wr(p,s): open(p,'w').write(s)
def sub(p,a,b):
    s=rd(p); assert a in s,(p,a); wr(p,s.replace(a,b,1))
for a,n in(('0x0025ECE8','__17cObjUnknown346488'),('0x0025ED70','_$_17cObjUnknown346488'),
  ('0x00260E98','_GLOBAL_$D$D_00346488'),('0x00260EA8','_GLOBAL_$I$D_00346488')):
    r=subprocess.run(['python3','tools/rename_symbol.py',a,n],capture_output=True,text=True); print((r.stdout+r.stderr).strip()[-200:])
H='src/object/objunknown346488.h'
sub(H,'class cObjUnknown346488 {\npublic:\n','class cObjUnknown346488 {\npublic:\n    cObjUnknown346488();\n    ~cObjUnknown346488();\n')
s=rd(H); i=s.index('    /* 0x3C */ cUnknown25EC60 Unknown3C;'); j=s.index('\n',i)+1
wr(H,s[:j]+'    /* 0x2C8 */ int Unknown2C8[0x200]; // all -1 at first\n    /* 0xAC8 */ int UnknownAC8;\n'+s[j:])
A='src/ai/airefman.h'
sub(A,'    virtual void InitCopy_(); // slot 1','    // Descriptive names: they call the virtual functions through the vtable, as the constructor and destructor of\n    // D_00346488\'s class do.\n    void initCopy() { InitCopy_(); }\n    void initCopy2() { InitCopy2_(); }\n    virtual void InitCopy_(); // slot 1')
p='src/_Unknown/tu_0025EC60.cpp'; s=rd(p)
k='INCLUDE_ASM("_Unknown/tu_0025EC60", __17cObjUnknown346488);'; d='INCLUDE_ASM("_Unknown/tu_0025EC60", _$_17cObjUnknown346488);'
assert k in s and d in s
s=s.replace(k,k+'''
#ifdef SKIP_ASM
cObjUnknown346488::cObjUnknown346488()
{
    Scripts = 0;
    UnknownAC8 = 0;
    for (int i = 0; i < 0x200; i++) {
        Unknown2C8[i] = -1;
    }
    Resolver.initCopy();
}
#endif''').replace(d,d+'''
#ifdef SKIP_ASM
cObjUnknown346488::~cObjUnknown346488()
{
    Resolver.initCopy2();
}
#endif'''); wr(p,s)
p='src/_Unknown/tu_00260B18.cpp'; s=rd(p); print(s[:900])
a=s.index('#endif'); s=s[:a]+'#include "render/ps2graphicsman.h"\n\n// Descriptive names: colours of this file\'s static initialiser that nothing in the file reads.\nstatic tRGB Magenta = tRGB(1.0f, 0.0f, 1.0f);\nstatic tRGB Purple = tRGB(0.5f, 0.0f, 0.5f);\nstatic tRGB Blue = tRGB(0.0f, 0.0f, 1.0f);\nstatic tRGB DarkBlue = tRGB(0.0f, 0.0f, 0.5f);\n\n#include "ui/overlaycolours.h"\n\ncObjUnknown346488 D_00346488;\n'+s[a:]; wr(p,s)
