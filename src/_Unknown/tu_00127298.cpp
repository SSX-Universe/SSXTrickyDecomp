#include "common.h"
#include "ai/ai.h"
#include "sound/bxaudio.h"
#include "bx/appman.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#endif

void func_00235298(cBXAudio* audio, cBoarder* rider, float value);
void func_00235468(cBXAudio* audio, cBoarder* rider);

INCLUDE_ASM("_Unknown/tu_00127298", func_00127298__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_00127298()
{
    switch (Unknown1DC) {
    case 4:
        Unknown46C0.func_0015FCF8(0x26F, 0, 5);
        break;
    case 3:
        Unknown46C0.func_0015FCF8(0x26E, 0, 5);
        break;
    default:
        Unknown46C0.func_0015FCF8(0x223, 0, 5);
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00127298", func_001272E8__8cBoarderbi);

INCLUDE_ASM("_Unknown/tu_00127298", func_00127918__8cBoarderff);
#ifdef SKIP_ASM
// Plays the animation that fits the direction (x, y).
// 98.4%, see doc/problematic_functions.md
void cBoarder::func_00127918(float x, float y)
{
    if (x == 0.0f && y == 0.0f) {
        return;
    }
    if (Unknown46C0.func_0015EEC0(1) == 0x15) {
        return;
    }
    int index = Unknown79C.Unknown3D3C;
    Unknown46C0.setGraftingMask(Unknown79C.getMask(index, 3) | Unknown79C.getMask(index, 4) | Unknown79C.getMask(index, 9) |
                                Unknown79C.getMask(index, 10) | Unknown79C.getMask(index, 11) | Unknown79C.getMask(index, 12) |
                                Unknown79C.getMask(index, 5) | Unknown79C.getMask(index, 6) | Unknown79C.getMask(index, 7) |
                                Unknown79C.getMask(index, 8) | Unknown79C.getMask(index, 1) | Unknown79C.getMask(index, 2));
    float angle = EA::Math::fATan2(x, y);
    Unknown1E0 = angle;
    float size = EA::Math::fAbs(angle);
    if (size < 0.52359879f) {
        Unknown46C0.func_0015FCF8(0x207, 0, 5);
    } else if (size > 2.6179938f) {
        Unknown46C0.func_0015FCF8(0x208, 0, 5);
    } else if (angle > 0.0f) {
        Unknown46C0.func_0015FCF8(Unknown1B4 != 0 ? 0x205 : 0x206, 0, 5);
    } else {
        Unknown46C0.func_0015FCF8(Unknown1B4 != 0 ? 0x206 : 0x205, 0, 5);
    }
    Unknown46C0.clearGraftingMask();
}
#endif

INCLUDE_ASM("_Unknown/tu_00127298", func_00127D08__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_00127D08()
{
    int index = Unknown79C.Unknown3D3C;
    unsigned int mask = Unknown79C.getMask(index, 10) | Unknown79C.getMask(index, 11) | Unknown79C.getMask(index, 12) |
                        Unknown79C.getMask(index, 6) | Unknown79C.getMask(index, 7) | Unknown79C.getMask(index, 8);
    if (Unknown46C0.func_0015EEC0(1) == 8) {
        Unknown46C0.setGraftingMask(mask);
        Unknown46C0.func_0015FCF8(0x216, 0, 5);
        Unknown46C0.clearGraftingMask();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00127298", func_00127E80__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_00127E80()
{
    if (Unknown30 >= 0) {
        if (Unknown46C0.func_0015EEC0(1) == 8 &&
            (Unknown46C0.func_0015FDD0(0) == 0x1FF || Unknown46C0.func_0015FDD0(0) == 0x2EF)) {
            if (D_00337C58->Unknown730->Unknown1C->Tick - Unknown30 < 360) {
                int index = Unknown79C.Unknown3D3C;
                Unknown46C0.setGraftingMask(Unknown79C.getMask(index, 3) | Unknown79C.getMask(index, 4) | Unknown79C.getMask(index, 9) |
                                        Unknown79C.getMask(index, 10) | Unknown79C.getMask(index, 11) | Unknown79C.getMask(index, 12) |
                                        Unknown79C.getMask(index, 5) | Unknown79C.getMask(index, 6) | Unknown79C.getMask(index, 7) |
                                        Unknown79C.getMask(index, 8) | Unknown79C.getMask(index, 2));
                Unknown46C0.func_0015FCF8(0x215, 0, 5);
                Unknown46C0.clearGraftingMask();
            }
            if (Unknown428 != 6) {
                func_00235468(D_00343050, this);
            }
            Unknown30 = -1;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00127298", func_00128150__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_00128150()
{
    if (Unknown2C >= 0) {
        if (Unknown46C0.func_0015EEC0(1) == 8) {
            if (D_00337C58->Unknown730->Unknown1C->Tick - Unknown2C < 360) {
                int index = Unknown79C.Unknown3D3C;
                Unknown46C0.setGraftingMask(Unknown79C.getMask(index, 3) | Unknown79C.getMask(index, 4) | Unknown79C.getMask(index, 9) |
                                        Unknown79C.getMask(index, 10) | Unknown79C.getMask(index, 11) | Unknown79C.getMask(index, 12) |
                                        Unknown79C.getMask(index, 5) | Unknown79C.getMask(index, 6) | Unknown79C.getMask(index, 7) |
                                        Unknown79C.getMask(index, 8) | Unknown79C.getMask(index, 2));
                Unknown46C0.func_0015FCF8(0x214, 0, 5);
                Unknown46C0.clearGraftingMask();
                func_00235298(D_00343050, this, Unknown34);
            }
            Unknown2C = -1;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00127298", _GLOBAL_$I$func_00127298__8cBoarder);
