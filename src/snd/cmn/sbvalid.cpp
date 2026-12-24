#include "common.h"

INCLUDE_ASM("snd/cmn/sbvalid", SNDBANKI_valid);
#ifdef SKIP_ASM
#include "snd_internal.h"

// 0 for a bank that can be used.
int SNDBANKI_valid(int bank)
{
    if (bank < 0 || bank >= sndgs.sso.set.maxbanks) {
        return SNDERR_BADPARAM;
    }
    if (sndgs.banklist[bank].phdr != 0) {
        return sndgs.banklist[bank].locked ? SNDERR_BANKLOCKED : 0;
    }
    return SNDERR_BADPARAM;
}
#endif
