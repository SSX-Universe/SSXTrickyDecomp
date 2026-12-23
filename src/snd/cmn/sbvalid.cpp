#include "common.h"

INCLUDE_ASM("snd/cmn/sbvalid", SNDBANKI_valid);
#ifdef SKIP_ASM
#include "snd_internal.h"

int SNDBANKI_valid(int bank)
{
    if (bank < 0 || bank >= D_00350FB8.sso.set.maxbanks) {
        return -8;
    }
    if (D_00350FB8.banklist[bank].phdr != 0) {
        return D_00350FB8.banklist[bank].locked ? -18 : 0;
    }
    return -8;
}
#endif
