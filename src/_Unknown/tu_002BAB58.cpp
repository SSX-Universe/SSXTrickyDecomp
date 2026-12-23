#include "common.h"
#ifdef SKIP_ASM
#include "video/videoplayer.h"
#include "realmem.h"
#endif

INCLUDE_ASM("_Unknown/tu_002BAB58", _$_12cVideoPlayer);
#ifdef SKIP_ASM
cVideoPlayer::~cVideoPlayer()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_002BAB58", __tf12cVideoPlayer);

INCLUDE_ASM("_Unknown/tu_002BAB58", func_002BABC0__FPv);
#ifdef SKIP_ASM
// Gives a block back to the game's pool when it lies inside it, otherwise to REAL (a copy of operator delete).
void func_002BABC0(void* block)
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

INCLUDE_ASM("_Unknown/tu_002BAB58", func_002BAC00);

INCLUDE_ASM("_Unknown/tu_002BAB58", func_002BAC40);

INCLUDE_RODATA("_Unknown/tu_002BAB58", _vt$12cVideoPlayer);

