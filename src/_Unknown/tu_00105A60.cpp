#include "common.h"
#include "ai/boarderhandler.h"
#include "ai/ai.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("_Unknown/tu_00105A60", slidePrewind__15cPrewindControlfiP13tBoarderValuef);
#ifdef SKIP_ASM
void cPrewindControl::slidePrewind(float target, int flip, tBoarderValue* value, float rate)
{
    if (flip) {
        target = -target;
    }
    value->RateSlide(target, rate * EA::Math::fAbs(target - value->X) *
                                 (Unknown464->Unknown0E[10] * 0.32901537f * (1.0f / 255.0f) + 0.8124317f));
}
#endif

INCLUDE_ASM("_Unknown/tu_00105A60", writeToReplayFrame__15cPrewindControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cPrewindControl::writeToReplayFrame(cBxReplayFrame* frame)
{
    cPrewindControlState& state = *this;
    state.StateMarker = 0xDEADBF12;
    state.StateSize = sizeof(cPrewindControlState);
    frame->write(reinterpret_cast<const char*>(&state), sizeof(cPrewindControlState));
}
#endif

INCLUDE_ASM("_Unknown/tu_00105A60", readFromReplayFrame__15cPrewindControlP14cBxReplayFrame);
#ifdef SKIP_ASM
void cPrewindControl::readFromReplayFrame(cBxReplayFrame* frame)
{
    cPrewindControlState& state = *this;
    frame->read(reinterpret_cast<char*>(&state), sizeof(cPrewindControlState));
}
#endif

INCLUDE_ASM("_Unknown/tu_00105A60", _GLOBAL_$I$slidePrewind__15cPrewindControlfiP13tBoarderValuef);

INCLUDE_ASM("_Unknown/tu_00105A60", func_00105B90__FfRC8t4Vector);
#ifdef SKIP_ASM
// A second copy of __ml__FfRC8t4Vector, probably of the same inline function.
t4Vector func_00105B90(float scale, const t4Vector& a) { return a * scale; }
#endif
