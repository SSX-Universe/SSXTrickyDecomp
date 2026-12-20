#include "common.h"

#ifdef SKIP_ASM
#include "sndmix.h"
#endif

INCLUDE_ASM("snd/mix/sfclip", func_002E4300);

INCLUDE_ASM("snd/mix/sfclip", SFILTER_clipsetlevel);
#ifdef SKIP_ASM
void SFILTER_clipsetlevel(CLIPSTATE* state, int value)
{
    int scaled = value * 32000 >> 15;
    int rest = 0x7FFF - scaled;
    int i;
    state->Min[0] = scaled - 0x8000;
    state->Max[0] = rest;
    state->Gain[0] = 0x3FDE00 / (short)rest;
    for (i = 1; i < 8; i++) {
        state->Min[i] = state->Min[0];
        state->Max[i] = state->Max[0];
        state->Gain[i] = state->Gain[0];
    }
}
#endif

INCLUDE_ASM("snd/mix/sfclip", SFILTER_clipinit);
#ifdef SKIP_ASM
void SFILTER_clipinit(CLIPSTATE* state)
{
    state->filterfn = func_002E4300;
}
#endif
