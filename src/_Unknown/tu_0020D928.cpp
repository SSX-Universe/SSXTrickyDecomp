#include "common.h"

// A curve of four points, in rising order of input.
struct tSoundCurve {
    /* 0x0 */ short In[4];
    /* 0x8 */ short Out[4];
};
extern tSoundCurve D_00343098[];

INCLUDE_ASM("_Unknown/tu_0020D928", func_0020D928__Fii);

#ifdef SKIP_ASM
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

INCLUDE_ASM("_Unknown/tu_0020D928", GetVolumeControl__Fi);
#ifdef SKIP_ASM
// Descriptive name: Returns the volume control that a kind of stream uses.
int GetVolumeControl(int value)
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

// The unit's initialised data. It follows the functions: GCC names the static initialiser after the first global
// that a file defines, and retail's is named after a function.
tSoundCurve D_00343098[8] = {
    { { 100, 300, 800, 1200 }, { 22, 60, 100, 127 } },
    { { 100, 300, 800, 2000 }, { 11, 30, 60, 120 } },
    { { 200, 400, 550, 800 }, { 33, 70, 100, 127 } },
    { { 100, 1000, 2000, 4000 }, { 20, 70, 100, 127 } },
    { { 500, 1000, 1500, 2000 }, { 0, 10, 20, 40 } },
    { { 10, 60, 200, 300 }, { 0, 127, 100, 0 } },
    { { 10, 30, 500, 900 }, { 0, 30, 80, 127 } },
    { { 100, 800, 1200, 1600 }, { 80, 90, 105, 127 } }
};
