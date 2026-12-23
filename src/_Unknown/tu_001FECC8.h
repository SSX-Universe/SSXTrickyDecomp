#ifndef UNKNOWN_TU_001FECC8_H
#define UNKNOWN_TU_001FECC8_H

#include "math/vector.h"
#include "render/graphicstypes.h"

// One number of the TV picture's format during a transition (descriptive name).
struct tTransitionValue {
    /* 0x0 */ float Target;
    /* 0x4 */ float Delta; // from the start to it
};

// The screen's transitions, which the application keeps at 0x72C: its allocation is tagged "Transition Man" (SSX 3 has a
// cTransitionMan, built differently). The members' names are descriptive. Size 0x7C.
class cAIUnknown72C {
public:
    cAIUnknown72C();
    void func_001FECE8(); // the step of a frame
    void func_001FF000(); // draws the fade
    void func_001FF4C8(float value); // starts the way back to the player's picture, which takes this long
    void func_001FF590();
    void func_001FF608();
    void func_001FF6A0(); // stops a fade

    /* 0x00 */ int Active;
    /* 0x04 */ int Type;  // 0 squeezes the picture, 1 restores it, 2 is a fade, 4 none
    /* 0x08 */ int Phase; // 0 in, 1 hold, 2 out, 3 done
    /* 0x0C */ float InTime;
    /* 0x10 */ float HoldTime;
    /* 0x14 */ float OutTime;
    /* 0x18 */ float Time;
    /* 0x1C */ tTVDisplayFormat OldFormat; // the player's
    /* 0x30 */ tTVDisplayFormat Format;    // the one that is set
    /* 0x44 */ tTransitionValue YOffset;
    /* 0x4C */ tTransitionValue YScale;
    /* 0x54 */ tTransitionValue XAspect;
    /* 0x5C */ tTransitionValue YAspect;
    /* 0x64 */ int Squeezed; // the picture isn't the player's
    /* 0x68 */ tRGB Colour;
    /* 0x74 */ float Alpha;
    /* 0x78 */ int Unknown78; // for the graphics manager's slot 59
};

// Squeezes the picture; it takes this long.
void func_001FF2B0(cAIUnknown72C* obj, float value);

#endif /* UNKNOWN_TU_001FECC8_H */
