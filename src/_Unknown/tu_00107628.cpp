#include "common.h"
#ifdef SKIP_ASM
#include "ai/boarderhandler.h"
#include "bx/appman.h"
#endif

class cBoarder;
void func_00106DC0(cBoarder* rider); // empty (_Unknown/unk_00106DC0)

INCLUDE_ASM("_Unknown/tu_00107628", updateTurn__17cRailSlideControl);
#ifdef SKIP_ASM
void cRailSlideControl::updateTurn()
{
    switch (cRailSlideControlState::Unknown08) {
    case 0:
        break;
    case 3:
        RailslideMode = tUnknown1DC_1;
        RiderAnim.play(0x254, 0, 5);
        break;
    case 4:
        if (BoardKind == 2) {
            if (Entry->IsGoofy) {
                IsRidingFakie = 0;
            } else {
                IsRidingFakie = 1;
            }
        } else {
            IsRidingFakie = 1;
            RiderAnim.Unknown014 = 1;
        }
        RailslideMode = tUnknown1DC_2;
        RiderAnim.play(0x255, 0, 5);
        break;
    case 2:
        RailslideMode = tUnknown1DC_3;
        RiderAnim.play(0x256, 0, 5);
        break;
    case 1:
        RailslideMode = tUnknown1DC_4;
        RiderAnim.play(0x257, 0, 5);
        break;
    }
    func_00106DC0(this);
    cRailSlideControlState::Unknown08 = 0;
}
#endif

INCLUDE_RODATA("_Unknown/tu_00107628", D_00361A28);

