#include "common.h"
#include "render/bxps2tex.h"
#include "ui/hudoverlay.h"
#include "ui/uidef.h"

INCLUDE_ASM("_Unknown/tu_0019E7A0", func_0019E7A0__FiP5tARGB);
#ifdef SKIP_ASM
// The colour for a score and its index: the last one whose points it reaches.
int func_0019E7A0(int points, tARGB* colour)
{
    int index = 0;
    if (colour != 0) {
        colour->A = kScoreColours[0].Colour.A;
        colour->R = kScoreColours[0].Colour.R;
        colour->G = kScoreColours[0].Colour.G;
        colour->B = kScoreColours[0].Colour.B;
    }
    for (int i = 5; i >= 0; i--) {
        if (points >= kScoreColours[i].Points) {
            index = i;
            if (colour != 0) {
                colour->A = kScoreColours[i].Colour.A;
                colour->R = kScoreColours[i].Colour.R;
                colour->G = kScoreColours[i].Colour.G;
                colour->B = kScoreColours[i].Colour.B;
            }
            break;
        }
    }
    return index;
}
#endif

INCLUDE_ASM("_Unknown/tu_0019E7A0", func_0019E840__FiP6tVec4F);
#ifdef SKIP_ASM
// The colour at an index, its alpha first.
void func_0019E840(int index, tVec4F* colour)
{
    colour->X = kScoreColours[index].Colour.A;
    colour->Y = kScoreColours[index].Colour.R;
    colour->Z = kScoreColours[index].Colour.G;
    colour->W = kScoreColours[index].Colour.B;
}
#endif
