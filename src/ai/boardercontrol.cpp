#include "common.h"
#ifdef SKIP_ASM
#include "ai/boarderhandler.h"
#include "sound/bxaudio.h"
#include "bx/appman.h"
#include "main/lessonman.h"
#include "ai/ai.h"
#include "main/riderstats.h"
#include "ui/overlaycolours.h"
#include "sound/ssxSpeech.h"
#endif

INCLUDE_ASM("ai/boardercontrol", setupLean__8cBoarderf);
#ifdef SKIP_ASM
// SSX 3's cRider::setupLean: leans towards value, less below full speed and slower in deep snow.
void cBoarder::setupLean(float value)
{
    if (BoostWarp == 0.0f) {
        value = bracket(-0.90518558f, value, 0.90518558f);
    }
    float fullSpeed = 1138.2727f;
    if (BoardKind != kBoard_Alpine) {
        fullSpeed = 1119.0095f;
        if (BoardKind == kBoard_BX) {
            fullSpeed = 1134.9739f;
        }
    }
    float speedScale = ~Velocity / fullSpeed;
    if (speedScale < 1.0f) {
        value *= speedScale;
    }
    float rate = bracket(0.1f, EA::Math::fAbs(value - Lean.X) * 7.0173593f, 8.0183487f);
    if (SurfaceType == eST_Snow_Powder || SurfaceType == eST_Snow_DeepPowder) {
        rate *= 0.59997261f;
    }
    Lean.RateSlide(value, rate);
}
#endif

INCLUDE_ASM("ai/boardercontrol", setupRailBalance__8cBoarderf);
#ifdef SKIP_ASM
// Like SSX 3's cRider::setupRailBalance.
void cBoarder::setupRailBalance(float value)
{
    Lean.RateSlide(value, bracket(0.1f, EA::Math::fAbs(value - Lean.X) * 7.0173593f, 8.0183487f));
}
#endif

INCLUDE_ASM("ai/boardercontrol", setupCrouchBrake__8cBoarderff);
#ifdef SKIP_ASM
// SSX 3's cRider::setupCrouchBrake: one of the two must be back at zero before the other moves.
void cBoarder::setupCrouchBrake(float first, float second)
{
    if (first > 0.0f && Brake.X != 0.0f) {
        Brake.RateSlide(0.0f, 5.0353317f);
    } else if (second != 0.0f && Crouch.X > 0.0f) {
        Crouch.RateSlide(0.0f, 5.0024881f);
    } else {
        moveCrouch(first);
        moveBrake(second);
    }
}
#endif

INCLUDE_ASM("ai/boardercontrol", moveCrouch__8cBoarderf);
#ifdef SKIP_ASM
void cBoarder::moveCrouch(float value)
{
    if (value > 0.0f && Brake.X != 0.0f) {
        value = 0.0f;
    }
    float distance = EA::Math::fAbs(value - Crouch.X);
    float rate = distance < 0.1f ? 0.1f : distance;
    Crouch.RateSlide(value, rate * 5.0024881f);
}
#endif

INCLUDE_ASM("ai/boardercontrol", moveBrake__8cBoarderf);
#ifdef SKIP_ASM
void cBoarder::moveBrake(float value)
{
    if (BoostWarp == 0.0f && ControlState != CS_FinishLine) {
        value = bracket(-1.0f, value, 1.0f);
    }
    float target = value;
    float lean = Lean.X;
    float leanTarget = Lean.Z;
    if (target != 0.0f && Crouch.X > 0.0f) {
        target = 0.0f;
    }
    if ((leanTarget < 0.0f && target > 0.0f) || (leanTarget > 0.0f && target < 0.0f)) {
        target = -value;
        if ((lean > 0.0f && leanTarget < 0.0f) || (lean < 0.0f && leanTarget > 0.0f)) {
            leanTarget = EA::Math::fAbs(Lean.Y * Brake.X / lean);
            Brake.RateSlide(target, leanTarget);
        }
    }
    float distance = EA::Math::fAbs(target - Brake.X);
    float rate = distance < 0.1f ? 0.1f : distance;
    if (target == 0.0f) {
        rate = 1.1f - rate;
    }
    Brake.RateSlide(target, rate * 5.0353317f);
}
#endif

INCLUDE_ASM("ai/boardercontrol", leavePrewind__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::leavePrewind()
{
    func_0012BEE0();
    switch (RiderAnim.getCurrentAnimID(0)) {
    case kAID_J_TAKEOFF:
        Unknown1F0.set(1.0f - Crouch.X);
        // fall through
    case kAID_RSJ_BSTAKEOFF:
    case kAID_RSJ_FSTAKEOFF: {
        playJumpAnim();
        cSpinControlState& spin = *Unknown5AE0;
        spin.Unknown76C = 0.0f;
        spin.Unknown770 = 0.0f;
        spin.Unknown58 = 0;
        setControlState(CS_Spin);
        break;
    }
    default: {
        float amount = (Entry->Stats[12] * 0.67417812f * (1.0f / 255.0f) + 0.54491389f) * 11.5171995f;
        float turn = amount * Unknown220.X;
        float flip = amount * (2.0f / 3.0f) * Unknown22C.X;
        if (BoardKind == kBoard_Alpine) {
            turn *= 2.0f / 3.0f;
        }
        if (IsRidingFakie != 0) {
            flip = -flip;
        }
        cSpinControlState& spin = *Unknown5AE0;
        spin.Unknown76C = turn;
        spin.Unknown770 = flip;
        spin.Unknown58 = 0;
        playPrewindAnim();
        setControlState(CS_Spin);
        break;
    }
    }
    Unknown220.clear();
    Unknown22C.clear();
}
#endif

INCLUDE_ASM("ai/boardercontrol", playPrewindAnim__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::playPrewindAnim()
{
    switch (RiderAnim.getCurrentAnimID(0)) {
    case kAID_J_TAKEOFFFLIPFWD:
        RiderAnim.play(kAID_A_INTOFLIPFWD, 0, 5);
        break;
    case kAID_J_TAKEOFFFLIPBWD:
        RiderAnim.play(kAID_A_INTOFLIPBWD, 0, 5);
        break;
    case kAID_J_TAKEOFFMISTYBS:
        RiderAnim.play(kAID_A_INTOMISTYBS, 0, 5);
        break;
    case kAID_J_TAKEOFFMISTYFS:
        RiderAnim.play(kAID_A_INTOMISTYFS, 0, 5);
        break;
    case kAID_J_TAKEOFFRODEOBS:
        RiderAnim.play(kAID_A_INTORODEOBS, 0, 5);
        break;
    case kAID_J_TAKEOFFRODEOFS:
        RiderAnim.play(kAID_A_INTORODEOFS, 0, 5);
        break;
    case kAID_J_TAKEOFFSPINBS:
        RiderAnim.play(kAID_A_INTOSPINBS, 0, 5);
        break;
    case kAID_J_TAKEOFFSPINFS:
        RiderAnim.play(kAID_A_INTOSPINFS, 0, 5);
        break;
    case kAID_RSJ_FS_TOFSROT:
        RiderAnim.play(kAID_RSA_FS_INTOFSROT, 0, 5);
        break;
    case kAID_RSJ_FS_TOBSROT:
        RiderAnim.play(kAID_RSA_FS_INTOBSROT, 0, 5);
        break;
    case kAID_RSJ_FS_TOFLIPFWD:
        RiderAnim.play(kAID_RSA_FS_INTOFLIPFWD, 0, 5);
        break;
    case kAID_RSJ_FS_TOFLIPBWD:
        RiderAnim.play(kAID_RSA_FS_INTOFLIPBWD, 0, 5);
        break;
    case kAID_RSJ_BS_TOFSROT:
        RiderAnim.play(kAID_RSA_BS_INTOFSROT, 0, 5);
        break;
    case kAID_RSJ_BS_TOBSROT:
        RiderAnim.play(kAID_RSA_BS_INTOBSROT, 0, 5);
        break;
    case kAID_RSJ_BS_TOFLIPFWD:
        RiderAnim.play(kAID_RSA_BS_INTOFLIPFWD, 0, 5);
        break;
    case kAID_RSJ_BS_TOFLIPBWD:
        RiderAnim.play(kAID_RSA_BS_INTOFLIPBWD, 0, 5);
        break;
    case kAID_RSJ_TOFSROT:
        RiderAnim.play(kAID_A_INTOSPINFS, 0, 5);
        break;
    case kAID_RSJ_TOBSROT:
        RiderAnim.play(kAID_A_INTOSPINBS, 0, 5);
        break;
    case kAID_RSJ_TOFLIPFWD:
        RiderAnim.play(kAID_A_INTOFLIPFWD, 0, 5);
        break;
    case kAID_RSJ_TOFLIPBWD:
        RiderAnim.play(kAID_A_INTOFLIPBWD, 0, 5);
        break;
    }
}
#endif

INCLUDE_ASM("ai/boardercontrol", playJumpAnim__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::playJumpAnim()
{
    switch (RailslideMode) {
    case 4:
        RiderAnim.play(kAID_RSA_INTOBSAIR, 0, 5);
        break;
    case 3:
        RiderAnim.play(kAID_RSA_INTOFSAIR, 0, 5);
        break;
    default:
        RiderAnim.play(kAID_J_AIRT2S, 0, 5);
        break;
    }
}
#endif

INCLUDE_ASM("ai/boardercontrol", updateTweak__8cBoarderbi);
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
            gpBXAudio->FadeRiderSound(this);
            if (RiderAnim.getCurrentAnimCategory(0) == 0xF) {
                RiderAnim.stopKind(0xF);
            } else if (RiderAnim.getCurrentAnimCategory(0) == 0xE) {
                if (!RiderAnim.isCurrentAnimEventSet(2, 0)) {
                    if (!RiderAnim.isCurrentAnimEventSet(1, 0)) {
                        RiderAnim.play(kAID_J_AIRT2S, 0, 5);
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

INCLUDE_ASM("ai/boardercontrol", func_00127918__8cBoarderff);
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
        RiderAnim.play(kAID_R_COMBATFWD, 0, 5);
    } else if (size > 2.6179938f) {
        RiderAnim.play(kAID_R_COMBATBWD, 0, 5);
    } else if (angle > 0.0f) {
        RiderAnim.play(IsRidingFakie != 0 ? 0x205 : 0x206, 0, 5);
    } else {
        RiderAnim.play(IsRidingFakie != 0 ? 0x206 : 0x205, 0, 5);
    }
    RiderAnim.clearGraftingMask();
}
#endif

INCLUDE_ASM("ai/boardercontrol", func_00127D08__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_00127D08()
{
    int index = Model.PartSkeletons[0];
    unsigned int mask = Model.getMask(index, 10) | Model.getMask(index, 11) | Model.getMask(index, 12) |
                        Model.getMask(index, 6) | Model.getMask(index, 7) | Model.getMask(index, 8);
    if (RiderAnim.getCurrentAnimCategory(1) == 8) {
        RiderAnim.setGraftingMask(mask);
        RiderAnim.play(kAID_A_LANDBOBBLE, 0, 5);
        RiderAnim.clearGraftingMask();
    }
}
#endif

INCLUDE_ASM("ai/boardercontrol", playBadReaction__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::playBadReaction()
{
    if (BadReactionTick >= 0) {
        if (RiderAnim.getCurrentAnimCategory(1) == 8 &&
            (RiderAnim.getCurrentAnimID(0) == kAID_RL_BASECYCLEFAST || RiderAnim.getCurrentAnimID(0) == kAID_FL_FINISHCYCLE)) {
            if (cAppMan::TheAppMan->Game->AI->Tick - BadReactionTick < 360) {
                int index = Model.PartSkeletons[0];
                RiderAnim.setGraftingMask(Model.getMask(index, 3) | Model.getMask(index, 4) | Model.getMask(index, 9) |
                                        Model.getMask(index, 10) | Model.getMask(index, 11) | Model.getMask(index, 12) |
                                        Model.getMask(index, 5) | Model.getMask(index, 6) | Model.getMask(index, 7) |
                                        Model.getMask(index, 8) | Model.getMask(index, 2));
                RiderAnim.play(kAID_RR_NEG, 0, 5);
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

INCLUDE_ASM("ai/boardercontrol", playGoodReaction__8cBoarder);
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
                RiderAnim.play(kAID_RR_POS, 0, 5);
                RiderAnim.clearGraftingMask();
                SayGoodReaction(gpBXAudio, this, Unknown34);
            }
            GoodReactionTick = -1;
        }
    }
}
#endif

INCLUDE_ASM("ai/boardercontrol", _GLOBAL_$I$setupLean__8cBoarderf);
