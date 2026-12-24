#include "common.h"

#ifdef SKIP_ASM
#include "snd.h"
#include "snd2.h"
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/sbpatinf", SNDBANK_patchinfo);
#ifdef SKIP_ASM
// Reads a bank patch's sample format, attributes and description, then drops the attributes' timbre data copies that the
// read made. 0, or SNDERR_BADPARAM when the bank or patch isn't valid.
int SNDBANK_patchinfo(int bank, int patch, void* format, void* info, unsigned int* samples)
{
    SNDSAMPLEFORMAT* sampleformat = static_cast<SNDSAMPLEFORMAT*>(format);
    SNDSAMPLEATTR* attributes = static_cast<SNDSAMPLEATTR*>(info);
    void* ppatch;
    int i;

    if (SNDBANKI_valid(bank) < 0) {
        return SNDERR_BADPARAM;
    }
    ppatch = SNDBANKI_getppatch(sndgs.banklist[bank].phdr, patch);
    if (ppatch == 0) {
        return SNDERR_BADPARAM;
    }
    SNDSYS_entercritical();
    SNDI_patchtohdr(sndgs.banklist[bank].phdr, static_cast<TAGGEDPATCH*>(ppatch), sampleformat, attributes,
                    reinterpret_cast<SNDSAMPLEDESC*>(samples));
    for (i = 0; i < sampleformat->channels; i++) {
        if (attributes->ptsdata[i] != 0) {
            SNDMEMI_free(attributes->ptsdata[i]);
            attributes->ptsdata[i] = 0;
            attributes->tsdatasize[i] = 0;
        }
    }
    SNDSYS_leavecritical();
    return 0;
}
#endif
