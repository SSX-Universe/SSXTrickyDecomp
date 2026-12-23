#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/sgettag", SNDI_gettag__FP10SNDTAGINFO);
#ifdef SKIP_ASM
// 93.3%, see doc/problematic_functions.md
int SNDI_gettag(SNDTAGINFO* info)
{
    while (*info->ptag == 0xFC) {
        info->ptag++;
    }
    info->tagtype = *info->ptag;
    if (info->tagtype == 0xFF) {
        return 0;
    }
    info->ptag++;
    if (info->tagtype == 0xFD) {
        return 1;
    }
    if (info->tagtype == 0xFE) {
        return 1;
    }
    info->tagsize = *info->ptag;
    if (info->tagsize == 0xFF) {
        info->tagsize = SNDI_getb(info->ptag + 1, 4);
        info->ptag += 4;
    }
    info->ptag++;
    info->tagptr = info->ptag;
    if (info->tagsize <= 4) {
        info->tagval = SNDI_getb(info->ptag, info->tagsize);
    }
    info->ptag += info->tagsize;
    return 1;
}
#endif

// An empty stub on the PS2, as in SSX 3.
void SNDMIX_setmasterlowpass(float ratio)
{
}
