#include "common.h"

INCLUDE_ASM("snd/cmn/sbvalid", SNDBANKI_valid);
#ifdef SKIP_ASM
#include "snd_internal.h"

int SNDBANKI_valid(int bank)
{
    if (bank < 0 || bank >= sndgs.sso.set.maxbanks) {
        return -8;
    }
    if (sndgs.banklist[bank].phdr != 0) {
        return sndgs.banklist[bank].locked ? -18 : 0;
    }
    return -8;
}
#endif
