#include "common.h"

#ifdef SKIP_ASM
#include "sndmix.h"
#endif

INCLUDE_ASM("_Unknown/tu_002E39D0", SFILTER_ft16);
#ifdef SKIP_ASM
// 78.7%, see doc/problematic_functions.md
// Converts floats to 16-bit samples; pulls the frames from the input node first, passing on a result of 0 or less.
int SFILTER_ft16(void* pstate, int frames, short* psrc, short* pdst, int requester)
{
    FT16STATE* ps = (FT16STATE*)pstate;
    int framesIn;

    if (ps->sfn.pfnnext != 0) {
        framesIn = ps->sfn.pfnnext->filterfn(ps->sfn.pfnnext, frames, pdst, psrc, ps->sfn.requester);
        if (framesIn <= 0) {
            return framesIn;
        }
    }
    func_002E3A5C(frames, (float*)psrc, pdst);
    return frames;
}
#endif

INCLUDE_ASM("_Unknown/tu_002E39D0", SFILTER_ft16init__FP9FT16STATE);
#ifdef SKIP_ASM
void SFILTER_ft16init(FT16STATE* ps)
{
    ps->sfn.filterfn = SFILTER_ft16;
    ps->sfn.restorefn = 0;
}
#endif
