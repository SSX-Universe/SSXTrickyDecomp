#include "common.h"
#include "_Unknown/tu_002307F0.h"
#include "bx/bxutil.h"
#ifdef SKIP_ASM
#include "realmem.h"
#include "sound/asyncsys.h"
#include "ui/overlaycolours.h"
#include "ui/overlaydefaults.h"
#endif

// The chance (of 1024) of each kind of line, for each of ten levels of talkativeness.
extern const int D_003A3528[][10];

INCLUDE_ASM("_Unknown/tu_00235D58", func_00235D58__FP8cBXAudioi);
#ifdef SKIP_ASM
int func_00235D58(cBXAudio* audio, int kind)
{
    int level = audio->Unknown383C;
    if (audio->Unknown6E68 < level) {
        level = audio->Unknown6E68;
    }
    return static_cast<int>(BXrand() & 0x3FF) < D_003A3528[kind][level];
}
#endif

INCLUDE_ASM("_Unknown/tu_00235D58", _GLOBAL_$I$func_00235D58__FP8cBXAudioi);

INCLUDE_ASM("_Unknown/tu_00235D58", func_00235E70__FP11cCircBufferi);
#ifdef SKIP_ASM
// The same code as cCircBuffer's destructor at 0x209B40.
void func_00235E70(cCircBuffer* buffer, int inCharge)
{
    if (buffer->Array) {
        delete[] buffer->Array;
    }
    if (inCharge & 1) {
        operator delete(buffer);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00235D58", func_00235EC8__FPv);
#ifdef SKIP_ASM
// The same code as operator delete.
void func_00235EC8(void* block)
{
    int offset = reinterpret_cast<int>(block) - D_00345E48.Start;
    int inPool = 0;
    if (offset > 0) {
        inPool = offset < D_00345E48.Size;
    }
    if (inPool) {
        func_0023D420(&D_00345E48, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00235D58", func_00235F08__FPv);
#ifdef SKIP_ASM
// The same code as operator delete.
void func_00235F08(void* block)
{
    int offset = reinterpret_cast<int>(block) - D_00345E48.Start;
    int inPool = 0;
    if (offset > 0) {
        inPool = offset < D_00345E48.Size;
    }
    if (inPool) {
        func_0023D420(&D_00345E48, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
