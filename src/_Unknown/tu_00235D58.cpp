#include "common.h"
#include "_Unknown/tu_002307F0.h"
#include "bx/bxutil.h"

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

INCLUDE_ASM("_Unknown/tu_00235D58", func_00235DC8);

INCLUDE_ASM("_Unknown/tu_00235D58", func_00235E70);

INCLUDE_ASM("_Unknown/tu_00235D58", func_00235EC8);

INCLUDE_ASM("_Unknown/tu_00235D58", func_00235F08);
