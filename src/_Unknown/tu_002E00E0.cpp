#include "common.h"

INCLUDE_ASM("_Unknown/tu_002E00E0", func_002E00E0);

INCLUDE_ASM("_Unknown/tu_002E00E0", func_002E0100);

INCLUDE_ASM("_Unknown/tu_002E00E0", func_002E0348);

INCLUDE_ASM("_Unknown/tu_002E00E0", func_002E0538);

INCLUDE_ASM("_Unknown/tu_002E00E0", MIX_reset);
#ifdef SKIP_ASM
#include "sndmix.h"

void MIX_reset(void)
{
    D_00358CB8.mix = func_002E4AF8;
    D_00358CB8.outputframeincr = 0x400;
}
#endif

INCLUDE_ASM("_Unknown/tu_002E00E0", MIX_setresamplequality);
#ifdef SKIP_ASM
void MIX_setresamplequality(int quality)
{
    D_00358CB8.resamplequality = quality;
}
#endif

INCLUDE_ASM("_Unknown/tu_002E00E0", MIX_playinit);

INCLUDE_ASM("_Unknown/tu_002E00E0", func_002E0828);

INCLUDE_ASM("_Unknown/tu_002E00E0", func_002E08A8);

INCLUDE_ASM("_Unknown/tu_002E00E0", func_002E08E0);

INCLUDE_ASM("_Unknown/tu_002E00E0", func_002E0980);

INCLUDE_ASM("_Unknown/tu_002E00E0", func_002E09E8);

INCLUDE_ASM("_Unknown/tu_002E00E0", func_002E0C10);

INCLUDE_ASM("_Unknown/tu_002E00E0", func_002E0C40);

INCLUDE_ASM("_Unknown/tu_002E00E0", func_002E0C90);

INCLUDE_ASM("_Unknown/tu_002E00E0", func_002E0FF0);

INCLUDE_ASM("_Unknown/tu_002E00E0", func_002E1000);
