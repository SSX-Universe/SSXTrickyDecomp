#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/sballoc", SNDBANKI_alloc__Fv);
#ifdef SKIP_ASM
int SNDBANKI_alloc(void)
{
    int i;
    for (i = 0; i < D_00350FB8.sso.set.maxbanks; i++) {
        if (D_00350FB8.banklist[i].phdr == 0) {
            return i;
        }
    }
    return -9;
}
#endif

INCLUDE_ASM("snd/cmn/sballoc", SNDBANKI_getppatch__FP8BANKVER5i);
#ifdef SKIP_ASM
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
