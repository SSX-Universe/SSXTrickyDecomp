#include "common.h"
#include "ai/ai.h"

float func_002510F8(float value); // the arc tangent

// Descriptive name: the direction of a vector in the ground plane.
static inline float getDirection(float x, float y)
{
    float angle;
    if (x == 0.0f) {
        if (y == 0.0f) {
            angle = y;
        } else if (y >= 0.0f) {
            angle = 1.5707964f;
        } else {
            angle = -1.5707964f;
        }
    } else {
        angle = func_002510F8(y / x);
        if (x < 0.0f) {
            if (y > 0.0f) {
                angle += 3.1415927f;
            } else {
                angle -= 3.1415927f;
            }
        }
    }
    return angle;
}

INCLUDE_ASM("_Unknown/tu_001055F0", func_001055F0__15cPrewindControl);
#ifdef SKIP_ASM
// 94.8%, see doc/problematic_functions.md
// Starts the animation for the direction of the prewind, one column for each value of Unknown1DC.
void cPrewindControl::func_001055F0()
{
    int animations[9][5] = {
        { 0x218, 0x218, 0x218, 0x261, 0x260 },
        { 0x220, 0x262, 0x262, 0x268, 0x26C },
        { 0x21C, 0x21C, 0x21C, 0x268, 0x26C },
        { 0x21A, 0x264, 0x264, 0x266, 0x26B },
        { 0x21B, 0x21B, 0x21B, 0x269, 0x26D },
        { 0x21E, 0x21E, 0x21E, 0x268, 0x26C },
        { 0x219, 0x265, 0x265, 0x267, 0x26A },
        { 0x21D, 0x21D, 0x21D, 0x269, 0x26D },
        { 0x21F, 0x263, 0x263, 0x269, 0x26D },
    };
    float angle;
    if (Unknown1B4) {
        angle = getDirection(-Unknown220.Vector.X, -Unknown22C.Vector.X);
    } else {
        angle = getDirection(Unknown220.Vector.X, Unknown22C.Vector.X);
    }
    if (Unknown22C.Vector.X == 0.0f && Unknown220.Vector.X == 0.0f) {
        Unknown46C0.func_0015FCF8(animations[0][Unknown1DC], 0, 5);
    } else if (fabsf(angle) > 2.7488935f) {
        Unknown46C0.func_0015FCF8(animations[1][Unknown1DC], 0, 5);
    } else if (angle > 1.9634954f) {
        Unknown46C0.func_0015FCF8(animations[2][Unknown1DC], 0, 5);
    } else if (angle > 1.1780972f) {
        Unknown46C0.func_0015FCF8(animations[3][Unknown1DC], 0, 5);
    } else if (angle > 0.3926991f) {
        Unknown46C0.func_0015FCF8(animations[4][Unknown1DC], 0, 5);
    } else if (angle < -1.9634954f) {
        Unknown46C0.func_0015FCF8(animations[5][Unknown1DC], 0, 5);
    } else if (angle < -1.1780972f) {
        Unknown46C0.func_0015FCF8(animations[6][Unknown1DC], 0, 5);
    } else if (angle < -0.3926991f) {
        Unknown46C0.func_0015FCF8(animations[7][Unknown1DC], 0, 5);
    } else {
        Unknown46C0.func_0015FCF8(animations[8][Unknown1DC], 0, 5);
    }
}
#endif
