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
        colour->A = kScoreColours[0].A;
        colour->R = kScoreColours[0].R;
        colour->G = kScoreColours[0].G;
        colour->B = kScoreColours[0].B;
    }
    for (int i = 5; i >= 0; i--) {
        if (points >= kScoreColours[i].Points) {
            index = i;
            if (colour != 0) {
                colour->A = kScoreColours[i].A;
                colour->R = kScoreColours[i].R;
                colour->G = kScoreColours[i].G;
                colour->B = kScoreColours[i].B;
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
    colour->X = kScoreColours[index].A;
    colour->Y = kScoreColours[index].R;
    colour->Z = kScoreColours[index].G;
    colour->W = kScoreColours[index].B;
}
#endif
