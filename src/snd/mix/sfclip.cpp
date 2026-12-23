#include "common.h"

#ifdef SKIP_ASM
#include "sndmix.h"
#endif

INCLUDE_ASM("snd/mix/sfclip", SFILTER_clip);
#ifdef SKIP_ASM
// 93.1%, see doc/problematic_functions.md
// Clips samples and scales them: pulls the input from the node feeding it, if any, passing on a result of 0 or less;
// each sample is clamped to the node's range and multiplied by the gain >> 7, four at a time.
int SFILTER_clip(void* pstate, int frames, short* psrc, short* pdst, int requester)
{
    CLIPSTATE* clipper = (CLIPSTATE*)pstate;
    int i;
    short* sp;
    short* dp;
    int framesIn;

    if (clipper->sfn.pfnnext != 0) {
        framesIn = clipper->sfn.pfnnext->filterfn(clipper->sfn.pfnnext, frames, pdst, psrc, clipper->sfn.requester);
        if (framesIn <= 0) {
            return framesIn;
        }
    }
    sp = psrc;
    dp = pdst;
    for (i = 0; i < frames; i += 4) {
        int sample0, sample1, sample2, sample3;
        short clipped0, clipped1, clipped2, clipped3;
        sample0 = sp[0];
        if (sample0 > clipper->Max[0]) {
            clipped0 = clipper->Max[0];
        } else if (sample0 < clipper->Min[0]) {
            clipped0 = clipper->Min[0];
        } else {
            clipped0 = sample0;
        }
        sample1 = sp[1];
        if (sample1 > clipper->Max[0]) {
            clipped1 = clipper->Max[0];
        } else if (sample1 < clipper->Min[0]) {
            clipped1 = clipper->Min[0];
        } else {
            clipped1 = sample1;
        }
        sample2 = sp[2];
        if (sample2 > clipper->Max[0]) {
            clipped2 = clipper->Max[0];
        } else if (sample2 < clipper->Min[0]) {
            clipped2 = clipper->Min[0];
        } else {
            clipped2 = sample2;
        }
        sample3 = sp[3];
        if (sample3 > clipper->Max[0]) {
            clipped3 = clipper->Max[0];
        } else if (sample3 < clipper->Min[0]) {
            clipped3 = clipper->Min[0];
        } else {
            clipped3 = sample3;
        }
        dp[0] = clipped0 * clipper->Gain[0] >> 7;
        dp[1] = clipped1 * clipper->Gain[0] >> 7;
        dp[2] = clipped2 * clipper->Gain[0] >> 7;
        dp[3] = clipped3 * clipper->Gain[0] >> 7;
        sp += 4;
        dp += 4;
    }
    return frames;
}
#endif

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
    state->sfn.filterfn = SFILTER_clip;
}
#endif
