#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/srender", SNDI_validrendermode__FPiP15SNDIPATCHHEADER);
#ifdef SKIP_ASM
// 77.4%, see doc/problematic_functions.md
// Steps *index through the render modes of the sound options and returns the next one the patch can be played
// in (its bits 0x71C and 0xE0 must agree with the patch's), 0 when there are no more.
int SNDI_validrendermode(int* index, SNDIPATCHHEADER* patch)
{
    int result = 0;

    for (; *index < D_00350FB8.sso.set.numrendermodes; (*index)++) {
        int kind = D_00350FB8.sso.set.rendermode[*index] & 0x71C;
        if (patch->rendermode & 0x71C) {
            result = patch->rendermode & kind;
            if (result == 0) {
                continue;
            }
        } else {
            result = kind;
        }
        int format = D_00350FB8.sso.set.rendermode[*index] & 0xE0;
        if (patch->rendermode & 0xE0) {
            int match = patch->rendermode & format;
            result |= match;
            if (match == 0) {
                result = 0;
                continue;
            }
        } else {
            result |= format;
        }
        if (patch->numchan != 1 && (result & 0x80)) {
            result = 0;
            continue;
        }
        if (result != 0) {
            (*index)++;
            break;
        }
    }
    return result;
}
#endif
