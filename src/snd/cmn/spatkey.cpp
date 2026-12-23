#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/spatkey", iSNDpatchkey__FiPi);
#ifdef SKIP_ASM
// 68.2%, see doc/problematic_functions.md
// Steps *key to the next playing channel with voice's patch key and returns 1, or returns 0 when there are no more.
// A voice with no patch key is its own only key: the first call (with *key negative) sets *key to voice.
int iSNDpatchkey(int voice, int* key)
{
    SoundChannel* chan = &D_00350FB8.chan[voice];
    int patchkey = chan->patchkey;

    if (patchkey != 0) {
        (*key)++;
        while (*key < D_00350FB8.voicestotal) {
            chan = &D_00350FB8.chan[*key];
            if (chan->patchkey == patchkey && chan->status == 1 && chan->handle >= 0) {
                return 1;
            }
            (*key)++;
        }
    } else if (*key < 0) {
        *key = voice;
        return 1;
    }
    return 0;
}
#endif
