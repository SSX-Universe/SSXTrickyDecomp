#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/sballoc", SNDBANKI_alloc__Fv);
#ifdef SKIP_ASM
// The first free entry of the bank list.
int SNDBANKI_alloc(void)
{
    int i;
    for (i = 0; i < sndgs.sso.set.maxbanks; i++) {
        if (sndgs.banklist[i].phdr == 0) {
            return i;
        }
    }
    return SNDERR_NONEFREE;
}
#endif

INCLUDE_ASM("snd/cmn/sballoc", SNDBANKI_getppatch__FP8BANKVER5i);
#ifdef SKIP_ASM
// A bank's patch, or 0 when it has none with that number. The bank has the offset of each patch from the offset itself.
void* SNDBANKI_getppatch(BANKVER5* header, int patch)
{
    if (patch >= header->numpatches) {
        return 0;
    }
    if (header->patch[patch] == 0) {
        return 0;
    }
    return reinterpret_cast<char*>(&header->patch[patch]) + header->patch[patch];
}
#endif
