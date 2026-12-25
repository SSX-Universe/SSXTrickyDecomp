#include "common.h"

#ifdef SKIP_ASM
#include "sndmix.h"
#endif

INCLUDE_ASM("snd/mix/sfclip", SFILTER_clip);
#ifdef SKIP_ASM
// Descriptive name: sets clipped to sample, kept between min and max.
#define CLAMP_SAMPLE(clipped, sample, min, max) \
    if ((sample) > (max)) {                     \
        clipped = (max);                        \
    } else if ((sample) < (min)) {              \
        clipped = (min);                        \
    } else {                                    \
        clipped = (sample);                     \
    }

// The clip filter's process function: clamps the samples to the node's range and scales them, four at a time. The node that
// feeds it runs first; its result is passed on if it is 0 or less.
int SFILTER_clip(void* pstate, int frames, short* psrc, short* pdst, int requester)
{
    CLIPSTATE* clipper = static_cast<CLIPSTATE*>(pstate);
    int i;
    short* sp;
    short* dp;
    int result;

    if (clipper->sfn.pfnnext != 0) {
        result = clipper->sfn.pfnnext->filterfn(clipper->sfn.pfnnext, frames, pdst, psrc, clipper->sfn.requester);
        if (result <= 0) {
            return result;
        }
    }
    sp = psrc;
    dp = pdst;
    for (i = 0; i < frames; i += 4) {
        int sample0, sample1, sample2, sample3;
        short clipped0, clipped1, clipped2, clipped3;

        sample0 = sp[0];
        CLAMP_SAMPLE(clipped0, sample0, clipper->Min[0], clipper->Max[0]);
        sample1 = sp[1];
        CLAMP_SAMPLE(clipped1, sample1, clipper->Min[0], clipper->Max[0]);
        sample2 = sp[2];
        CLAMP_SAMPLE(clipped2, sample2, clipper->Min[0], clipper->Max[0]);
        sample3 = sp[3];
        CLAMP_SAMPLE(clipped3, sample3, clipper->Min[0], clipper->Max[0]);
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
// Sets how much of the range is cut off, 1.15 fixed point, and the gain that brings what is left back to full range: 32700
// is what the loudest sample becomes. The range and the gain are stored eight times, for a SIMD register.
void SFILTER_clipsetlevel(CLIPSTATE* state, int level)
{
    int cut = level * 32000 >> 15;
    int max = 32767 - cut;
    int i;

    state->Min[0] = cut - 32768;
    state->Max[0] = max;
    state->Gain[0] = (32700 << 7) / (short)max;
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
