#include "common.h"

INCLUDE_ASM("_Unknown/tu_0020D928", func_0020D928__Fii);
#ifdef SKIP_ASM
// A curve of four points, in rising order of input.
struct tSoundCurve {
    /* 0x0 */ short In[4];
    /* 0x8 */ short Out[4];
};

extern tSoundCurve D_00343098[];

// The curve's output for an input, interpolated between its points and held at the ends.
int func_0020D928(int curve, int input)
{
    tSoundCurve* points = &D_00343098[curve];
    for (int i = 1; i < 4; i++) {
        if (input >= points->In[i - 1] && input < points->In[i]) {
            int range = points->In[i] - points->In[i - 1];
            int height = points->Out[i] - points->Out[i - 1];
            return points->Out[i - 1] + (input - points->In[i - 1]) * height / range;
        }
    }
    if (input < points->In[0]) {
        return points->Out[0];
    }
    if (input > points->In[3]) {
        return points->Out[3];
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0020D928", func_0020D9F0__Fi);
#ifdef SKIP_ASM
int func_0020D9F0(int value)
{
    int control = 5;
    switch (value) {
    case 0:
        control = 3;
        break;
    case 1:
        control = 3;
        break;
    case 2:
        control = 1;
        break;
    case 3:
        control = 4;
        break;
    }
    return control;
}
#endif
