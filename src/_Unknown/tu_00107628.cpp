#include "common.h"
#include "ai/ai.h"

void func_00106DC0(cBoarder* rider); // empty (_Unknown/unk_00106DC0)

INCLUDE_ASM("_Unknown/tu_00107628", func_00107628__17cRailSlideControl);
#ifdef SKIP_ASM
void cRailSlideControl::func_00107628()
{
    switch (cRailSlideControlState::Unknown08) {
    case 0:
        break;
    case 3:
        Unknown1DC = tUnknown1DC_1;
        Unknown46C0.func_0015FCF8(0x254, 0, 5);
        break;
    case 4:
        if (Unknown420 == 2) {
            if (Unknown464->Unknown40) {
                Unknown1B4 = 0;
            } else {
                Unknown1B4 = 1;
            }
        } else {
            Unknown1B4 = 1;
            Unknown46C0.Unknown014 = 1;
        }
        Unknown1DC = tUnknown1DC_2;
        Unknown46C0.func_0015FCF8(0x255, 0, 5);
        break;
    case 2:
        Unknown1DC = tUnknown1DC_3;
        Unknown46C0.func_0015FCF8(0x256, 0, 5);
        break;
    case 1:
        Unknown1DC = tUnknown1DC_4;
        Unknown46C0.func_0015FCF8(0x257, 0, 5);
        break;
    }
    func_00106DC0(this);
    cRailSlideControlState::Unknown08 = 0;
}
#endif

INCLUDE_RODATA("_Unknown/tu_00107628", D_00361A28);

