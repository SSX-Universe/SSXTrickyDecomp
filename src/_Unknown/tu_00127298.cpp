#include "common.h"
#include "ai/ai.h"
#include "sound/bxaudio.h"
#include "bx/appman.h"
#include "_Unknown/tu_00169E38.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#endif

void SayGoodReaction(cBXAudio* audio, cBoarder* rider, float value);
void SayBadReaction(cBXAudio* audio, cBoarder* rider);

INCLUDE_ASM("_Unknown/tu_00127298", playJumpAnim__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::playJumpAnim()
{
    switch (RailslideMode) {
    case 4:
        RiderAnim.play(0x26F, 0, 5);
        break;
    case 3:
        RiderAnim.play(0x26E, 0, 5);
        break;
    default:
        RiderAnim.play(0x223, 0, 5);
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00127298", updateTweak__8cBoarderbi);
#ifdef SKIP_ASM
// Starts, holds or ends a tweak in the air; 0x1A is none. Returns whether the trick goes on.
bool cBoarder::updateTweak(bool start, int tweak)
{
    if (Unknown1E8 == 3) {
        if (!(Velocity.Vector.Z > 0.0f)) {
            return false;
        }
        Unknown1E8 = 0;
    }
    if (Unknown1E4 != 0x1A) {
        if (RiderAnim.isCurrentAnimEventSet(2, 0)) {
            if (Unknown1EC == 0) {
                RiderMetrix.evGrabHold(RiderAnim.getCurrentAnimID(0));
            }
            Unknown1EC++;
            gpBXAudio->func_00218E20(this);
        }
        if (Unknown1E8 == 4 && RiderAnim.getCurrentAnimCategory(0) == 0x10 && !RiderAnim.isCurrentAnimEventSet(3, 0)) {
            if (RiderAnim.isCurrentAnimEventJustSet(1, 0)) {
                float time = RiderAnim.getCurrentAnimDuration(0);
                RiderMetrix.evReleaseGrab(RiderAnim.getCurrentAnimID(0), time);
            }
            return true;
        }
        if (start == (Unknown1E8 != 0) && Unknown1E4 == tweak) {
            return true;
        }
        if (Unknown1E4 != tweak || Unknown1E8 != 0) {
            gpBXAudio->func_00218E28(this);
            if (RiderAnim.getCurrentAnimCategory(0) == 0xF) {
                RiderAnim.stopKind(0xF);
            } else if (RiderAnim.getCurrentAnimCategory(0) == 0xE) {
                if (!RiderAnim.isCurrentAnimEventSet(2, 0)) {
                    if (!RiderAnim.isCurrentAnimEventSet(1, 0)) {
                        RiderAnim.play(0x223, 0, 5);
                    } else {
                        RiderMetrix.evGrabHold(RiderAnim.getCurrentAnimID(0));
                    }
                }
                RiderAnim.stopKind(0xE);
            }
            Unknown1E8 = 0;
            Unknown1EC = 0;
            Unknown1E4 = 0x1A;
            RiderAnim.func_0015F050();
        } else if (RiderAnim.getCurrentAnimCategory(0) == 0xE && RiderAnim.isCurrentAnimEventSet(2, 0)) {
            RiderAnim.setFrameRateFactor(Entry->Stats[6] * 0.805783391f * 0.003921569f + 0.782120347f);
            int(*row)[4] = kTrickInputs[Entry->TrickSet][Entry->BoardKind];
            for (int i = 0; i < 15; i++) {
                if (row[i][1] == RiderAnim.getCurrentAnimID(0)) {
                    if (UberStateSec > 0.0f && row[i][3] != 0x300) {
                        RiderAnim.setFrameRateFactor(1.0f);
                        RiderAnim.play(row[i][3], 0, 5);
                        RiderMetrix.setGrabPower(row[i][3]);
                        Unknown1E8 = 4;
                    } else {
                        RiderAnim.play(row[i][2], 0, 5);
                        RiderMetrix.setGrabPower(row[i][2]);
                        Unknown1E8 = 1;
                        gpBXAudio->Tweak(this);
                    }
                    break;
                }
            }
            RiderAnim.setFrameRateFactor(1.0f);
        }
    } else if (tweak != 0x1A) {
        int ready = 1;
        if (RiderAnim.getCurrentAnimCategory(0) == 0xE || RiderAnim.getCurrentAnimCategory(0) == 0xF) {
            ready = 0;
            if (RiderAnim.isCurrentAnimEventSet(3, 0) || !RiderAnim.isCurrentAnimEventSet(1, 0)) {
                ready = 1;
            }
        } else if (RiderAnim.getCurrentAnimCategory(0) == 0x10) {
            ready = RiderAnim.isCurrentAnimEventSet(3, 0);
        }
        if (ready) {
            RiderAnim.setFrameRateFactor(Entry->Stats[6] * 0.805783391f * 0.003921569f + 0.782120347f);
            RiderAnim.func_0015F050();
            int(*row)[4] = kTrickInputs[Entry->TrickSet][Entry->BoardKind];
            for (int i = 0; i < 15; i++) {
                if ((*row)[0] == tweak) {
                    RiderAnim.play((*row)[1], 0, 5);
                    break;
                }
                row++;
            }
            RiderAnim.setFrameRateFactor(1.0f);
            Unknown1E4 = tweak;
            Unknown1E8 = 0;
            Unknown1EC = 0;
            return true;
        }
    }
    if (RiderAnim.getCurrentAnimCategory(0) == 0xE || RiderAnim.getCurrentAnimCategory(0) == 0xF) {
        if (RiderAnim.isCurrentAnimEventJustSet(2, 0)) {
            RiderMetrix.evReleaseGrab(RiderAnim.getCurrentAnimID(0), 0.0f);
        }
        return true;
    }
    if (RiderAnim.getCurrentAnimCategory(0) == 0x10) {
        if (RiderAnim.isCurrentAnimEventJustSet(1, 0)) {
            float time = RiderAnim.getCurrentAnimDuration(0);
            RiderMetrix.evReleaseGrab(RiderAnim.getCurrentAnimID(0), time);
        }
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("_Unknown/tu_00127298", func_00127918__8cBoarderff);
#ifdef SKIP_ASM
// Plays the animation that fits the direction (x, y).
void cBoarder::func_00127918(float x, float y)
{
    if (x == 0.0f && y == 0.0f) {
        return;
    }
    if (RiderAnim.getCurrentAnimCategory(1) == 0x15) {
        return;
    }
    int index = Model.PartSkeletons[0];
    RiderAnim.setGraftingMask(Model.getMask(index, 3) | Model.getMask(index, 4) | Model.getMask(index, 9) |
                                Model.getMask(index, 10) | Model.getMask(index, 11) | Model.getMask(index, 12) |
                                Model.getMask(index, 5) | Model.getMask(index, 6) | Model.getMask(index, 7) |
                                Model.getMask(index, 8) | Model.getMask(index, 1) | Model.getMask(index, 2));
    float angle = EA::Math::fATan2(x, y);
    Unknown1E0 = angle;
    float size = EA::Math::fAbs(angle);
    if (size < 0.52359879f) {
        RiderAnim.play(0x207, 0, 5);
    } else if (size > 2.6179938f) {
        RiderAnim.play(0x208, 0, 5);
    } else if (angle > 0.0f) {
        RiderAnim.play(IsRidingFakie != 0 ? 0x205 : 0x206, 0, 5);
    } else {
        RiderAnim.play(IsRidingFakie != 0 ? 0x206 : 0x205, 0, 5);
    }
    RiderAnim.clearGraftingMask();
}
#endif

INCLUDE_ASM("_Unknown/tu_00127298", func_00127D08__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_00127D08()
{
    int index = Model.PartSkeletons[0];
    unsigned int mask = Model.getMask(index, 10) | Model.getMask(index, 11) | Model.getMask(index, 12) |
                        Model.getMask(index, 6) | Model.getMask(index, 7) | Model.getMask(index, 8);
    if (RiderAnim.getCurrentAnimCategory(1) == 8) {
        RiderAnim.setGraftingMask(mask);
        RiderAnim.play(0x216, 0, 5);
        RiderAnim.clearGraftingMask();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00127298", playBadReaction__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::playBadReaction()
{
    if (BadReactionTick >= 0) {
        if (RiderAnim.getCurrentAnimCategory(1) == 8 &&
            (RiderAnim.getCurrentAnimID(0) == 0x1FF || RiderAnim.getCurrentAnimID(0) == 0x2EF)) {
            if (cAppMan::TheAppMan->Game->AI->Tick - BadReactionTick < 360) {
                int index = Model.PartSkeletons[0];
                RiderAnim.setGraftingMask(Model.getMask(index, 3) | Model.getMask(index, 4) | Model.getMask(index, 9) |
                                        Model.getMask(index, 10) | Model.getMask(index, 11) | Model.getMask(index, 12) |
                                        Model.getMask(index, 5) | Model.getMask(index, 6) | Model.getMask(index, 7) |
                                        Model.getMask(index, 8) | Model.getMask(index, 2));
                RiderAnim.play(0x215, 0, 5);
                RiderAnim.clearGraftingMask();
            }
            if (ControlState != CS_FinishLine) {
                SayBadReaction(gpBXAudio, this);
            }
            BadReactionTick = -1;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00127298", playGoodReaction__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::playGoodReaction()
{
    if (GoodReactionTick >= 0) {
        if (RiderAnim.getCurrentAnimCategory(1) == 8) {
            if (cAppMan::TheAppMan->Game->AI->Tick - GoodReactionTick < 360) {
                int index = Model.PartSkeletons[0];
                RiderAnim.setGraftingMask(Model.getMask(index, 3) | Model.getMask(index, 4) | Model.getMask(index, 9) |
                                        Model.getMask(index, 10) | Model.getMask(index, 11) | Model.getMask(index, 12) |
                                        Model.getMask(index, 5) | Model.getMask(index, 6) | Model.getMask(index, 7) |
                                        Model.getMask(index, 8) | Model.getMask(index, 2));
                RiderAnim.play(0x214, 0, 5);
                RiderAnim.clearGraftingMask();
                SayGoodReaction(gpBXAudio, this, Unknown34);
            }
            GoodReactionTick = -1;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00127298", _GLOBAL_$I$playJumpAnim__8cBoarder);
