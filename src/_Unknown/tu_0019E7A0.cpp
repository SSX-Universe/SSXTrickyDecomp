#include "common.h"
#include "render/bxps2tex.h"
#include "ui/hudoverlay.h"
#include "ui/uidef.h"

extern tScoreColour D_00338120[6];

INCLUDE_ASM("_Unknown/tu_0019E7A0", func_0019E7A0__FiP5tARGB);
#ifdef SKIP_ASM
// The colour for a score and its index: the last one whose points it reaches.
int func_0019E7A0(int points, tARGB* colour)
{
    int index = 0;
    if (colour != 0) {
        colour->A = D_00338120[0].Colour.A;
        colour->R = D_00338120[0].Colour.R;
        colour->G = D_00338120[0].Colour.G;
        colour->B = D_00338120[0].Colour.B;
    }
    for (int i = 5; i >= 0; i--) {
        if (points >= D_00338120[i].Points) {
            index = i;
            if (colour != 0) {
                colour->A = D_00338120[i].Colour.A;
                colour->R = D_00338120[i].Colour.R;
                colour->G = D_00338120[i].Colour.G;
                colour->B = D_00338120[i].Colour.B;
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
    colour->X = D_00338120[index].Colour.A;
    colour->Y = D_00338120[index].Colour.R;
    colour->Z = D_00338120[index].Colour.G;
    colour->W = D_00338120[index].Colour.B;
}
#endif
