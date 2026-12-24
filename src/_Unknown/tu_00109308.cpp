#include "common.h"
#include "ai/boarderhandler.h"
#include "ai/ai.h"
#include "math/eamath.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#endif

#ifdef SKIP_ASM
// As in ai/boarderrender.cpp: with the product written in place, playLandAnim keeps -1 in a saved register (96.1%).
static inline t4Vector operator-(const t4Vector& a) { return -1.0f * a; }
#endif

INCLUDE_ASM("_Unknown/tu_00109308", playLandAnim__10cAirMotionfff);
#ifdef SKIP_ASM
// Starts the landing: picks the animation by how far the rider is turned and leans, and how fast he falls.
void cAirMotion::playLandAnim(float turn, float lean, float fall)
{
    bool backwards = 1.5707964f < EA::Math::fAbs(turn);
    bool leaning = lean < -0.7853982f;
    bool hard = fall < -2777.1052f;
    setMotionState(2);
    if (Unknown46C0.getCurrentAnimCategory(0) == 0xE) {
        cBoarder* rider = this;
        rider->Unknown208.set(1.0f);
        rider->Brake.clear();
        rider->Lean.clear();
        rider->Unknown268.clear();
        rider->Unknown46C0.play(0x1FF, 0, 5);
        setControlState(CS_LandNormal);
    } else if (Unknown420 == 2) {
        if (backwards) {
            Unknown1B4 = !Unknown1B4;
            float direction = Unknown1B4 ? 3.1415927f : 0.0f;
            cAIUnknown46C0* animation = &Unknown46C0;
            animation->Unknown020 = minradian(direction);
            rotateOrientation(Unknown1A0, 3.1415927f);
            Unknown46C0.changeHeadingOffset(-3.1415927f);
            SlipDir = -SlipDir;
            DigDir = -DigDir;
            if (Unknown1B4 != Unknown464->Unknown40) {
                Unknown46C0.play(0x240, 0, 5);
            } else {
                Unknown46C0.play(0x1FF, 0, 5);
            }
            setControlState(CS_LandHard);
        } else if (Unknown1B4 != Unknown464->Unknown40) {
            Unknown46C0.play(0x240, 0, 5);
            setControlState(CS_LandHard);
        } else if (hard) {
            Unknown46C0.play(0x23E, 0, 5);
            setControlState(CS_LandHard);
        } else if (leaning) {
            Unknown46C0.play(0x242, 0, 5);
            setControlState(CS_LandHard);
        } else {
            Unknown46C0.play(0x1FF, 0, 5);
            setControlState(CS_LandNormal);
        }
    } else if (leaning || hard) {
        if (backwards) {
            if (leaning) {
                Unknown46C0.play(0x243, 0, 5);
            } else {
                Unknown46C0.play(0x23F, 0, 5);
            }
        } else if (leaning) {
            Unknown46C0.play(0x242, 0, 5);
        } else {
            Unknown46C0.play(0x23E, 0, 5);
        }
        setControlState(CS_LandHard);
    } else {
        Unknown46C0.play(0x1FF, 0, 5);
        setControlState(CS_LandNormal);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00109308", writeToReplayFrame__10cAirMotionP14cBxReplayFrame);
#ifdef SKIP_ASM
void cAirMotion::writeToReplayFrame(cBxReplayFrame* frame)
{
    cAirMotionState* state = this;
    state->StateSize = sizeof(cAirMotionState);
    state->StateMarker = 0xDEADBEF0;
    frame->write(reinterpret_cast<const char*>(state), sizeof(cAirMotionState));
}
#endif

INCLUDE_ASM("_Unknown/tu_00109308", readFromReplayFrame__10cAirMotionP14cBxReplayFrame);
#ifdef SKIP_ASM
void cAirMotion::readFromReplayFrame(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cAirMotionState*>(this)), sizeof(cAirMotionState));
}
#endif

INCLUDE_ASM("_Unknown/tu_00109308", _GLOBAL_$I$playLandAnim__10cAirMotionfff);

INCLUDE_ASM("_Unknown/tu_00109308", func_00109728);

INCLUDE_ASM("_Unknown/tu_00109308", func_001097F8);

INCLUDE_ASM("_Unknown/tu_00109308", func_00109828);
