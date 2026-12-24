#include "common.h"

#ifdef SKIP_ASM
#include "snd.h"
#include "snd2.h"
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/sbplay", SNDBANK_play);
#ifdef SKIP_ASM
int SNDBANK_play(int bank, int patch, SNDPLAYOPTS* opts)
{
    if (SNDBANKI_valid(bank) < 0) {
        return SNDERR_BADPARAM;
    }
    BANKVER5* header = sndgs.banklist[bank].phdr;
    if (patch < 0 || patch >= header->numpatches) {
        return SNDERR_BADPARAM;
    }
    return SNDBANKI_playpatch(header, static_cast<TAGGEDPATCH*>(SNDBANKI_getppatch(header, patch)), bank, patch,
                              opts);
}
#endif
