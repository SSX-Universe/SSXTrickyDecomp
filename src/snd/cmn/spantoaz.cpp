#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/spantoaz", SNDI_pantoazimuth__Fi);
#ifdef SKIP_ASM
extern unsigned short D_00351998[];

int SNDI_pantoazimuth(int index)
{
    return D_00351998[index];
}
#endif
