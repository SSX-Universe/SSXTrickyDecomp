#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/srender", SNDI_validrendermode__FPiP15SNDIPATCHHEADER);
#ifdef SKIP_ASM
// Steps *index through the render modes of the sound options and returns the next one the patch can be played
// in (both halves of it have to agree with the patch's), 0 when there are no more.
int SNDI_validrendermode(int* index, SNDIPATCHHEADER* patch)
{
    int result = 0;

    for (; *index < sndgs.sso.set.numrendermodes; (*index)++) {
        int kind = sndgs.sso.set.rendermode[*index] & RENDERMODE_PLAYERS;
        if (patch->rendermode & RENDERMODE_PLAYERS) {
            result = patch->rendermode & kind;
            if (result == 0) {
                continue;
            }
        } else {
            result = kind;
        }
        int format = sndgs.sso.set.rendermode[*index] & RENDERMODE_SPEAKERS;
        if (patch->rendermode & RENDERMODE_SPEAKERS) {
            int match = patch->rendermode & format;
            result |= match;
            if (match == 0) {
                result = 0;
                continue;
            }
        } else {
            result |= format;
        }
        // Only a patch with one channel can be played with this speaker bit.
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
