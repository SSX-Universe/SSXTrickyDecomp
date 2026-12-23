#include "common.h"
#include "ai/ai.h"
#include "sound/bxaudio.h"
#include "bx/appman.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#endif

extern int kTrickInputs[][3][15][4]; // the tweaks: for each character and board type 15 of them, four words each
void func_00235298(cBXAudio* audio, cBoarder* rider, float value);
void func_00235468(cBXAudio* audio, cBoarder* rider);

INCLUDE_ASM("_Unknown/tu_00127298", playJumpAnim__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::playJumpAnim()
{
    switch (Unknown1DC) {
    case 4:
        Unknown46C0.play(0x26F, 0, 5);
        break;
    case 3:
        Unknown46C0.play(0x26E, 0, 5);
        break;
    default:
        Unknown46C0.play(0x223, 0, 5);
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
        if (!(Unknown150.Vector.Z > 0.0f)) {
            return false;
        }
        Unknown1E8 = 0;
    }
    if (Unknown1E4 != 0x1A) {
        if (Unknown46C0.isCurrentAnimEventSet(2, 0)) {
            if (Unknown1EC == 0) {
                Unknown5820.evGrabHold(Unknown46C0.getCurrentAnimID(0));
            }
            Unknown1EC++;
            D_00343050->func_00218E20(this);
        }
        if (Unknown1E8 == 4 && Unknown46C0.getCurrentAnimCategory(0) == 0x10 && !Unknown46C0.isCurrentAnimEventSet(3, 0)) {
            if (Unknown46C0.isCurrentAnimEventJustSet(1, 0)) {
                float time = Unknown46C0.getCurrentAnimDuration(0);
                Unknown5820.evReleaseGrab(Unknown46C0.getCurrentAnimID(0), time);
            }
            return true;
        }
        if (start == (Unknown1E8 != 0) && Unknown1E4 == tweak) {
            return true;
        }
        if (Unknown1E4 != tweak || Unknown1E8 != 0) {
            D_00343050->func_00218E28(this);
            if (Unknown46C0.getCurrentAnimCategory(0) == 0xF) {
                Unknown46C0.stopKind(0xF);
            } else if (Unknown46C0.getCurrentAnimCategory(0) == 0xE) {
                if (!Unknown46C0.isCurrentAnimEventSet(2, 0)) {
                    if (!Unknown46C0.isCurrentAnimEventSet(1, 0)) {
                        Unknown46C0.play(0x223, 0, 5);
                    } else {
                        Unknown5820.evGrabHold(Unknown46C0.getCurrentAnimID(0));
                    }
                }
                Unknown46C0.stopKind(0xE);
            }
            Unknown1E8 = 0;
            Unknown1EC = 0;
            Unknown1E4 = 0x1A;
            Unknown46C0.func_0015F050();
        } else if (Unknown46C0.getCurrentAnimCategory(0) == 0xE && Unknown46C0.isCurrentAnimEventSet(2, 0)) {
            Unknown46C0.setFrameRateFactor(Unknown464->Unknown0E[6] * 0.805783391f * 0.003921569f + 0.782120347f);
            int(*row)[4] = kTrickInputs[Unknown464->Unknown5C][Unknown464->Unknown44];
            for (int i = 0; i < 15; i++) {
                if (row[i][1] == Unknown46C0.getCurrentAnimID(0)) {
                    if (Unknown24 > 0.0f && row[i][3] != 0x300) {
                        Unknown46C0.setFrameRateFactor(1.0f);
                        Unknown46C0.play(row[i][3], 0, 5);
                        Unknown5820.setGrabPower(row[i][3]);
                        Unknown1E8 = 4;
                    } else {
                        Unknown46C0.play(row[i][2], 0, 5);
                        Unknown5820.setGrabPower(row[i][2]);
                        Unknown1E8 = 1;
                        D_00343050->Tweak(this);
                    }
                    break;
                }
            }
            Unknown46C0.setFrameRateFactor(1.0f);
        }
    } else if (tweak != 0x1A) {
        int ready = 1;
        if (Unknown46C0.getCurrentAnimCategory(0) == 0xE || Unknown46C0.getCurrentAnimCategory(0) == 0xF) {
            ready = 0;
            if (Unknown46C0.isCurrentAnimEventSet(3, 0) || !Unknown46C0.isCurrentAnimEventSet(1, 0)) {
                ready = 1;
            }
        } else if (Unknown46C0.getCurrentAnimCategory(0) == 0x10) {
            ready = Unknown46C0.isCurrentAnimEventSet(3, 0);
        }
        if (ready) {
            Unknown46C0.setFrameRateFactor(Unknown464->Unknown0E[6] * 0.805783391f * 0.003921569f + 0.782120347f);
            Unknown46C0.func_0015F050();
            int(*row)[4] = kTrickInputs[Unknown464->Unknown5C][Unknown464->Unknown44];
            for (int i = 0; i < 15; i++) {
                if ((*row)[0] == tweak) {
                    Unknown46C0.play((*row)[1], 0, 5);
                    break;
                }
                row++;
            }
            Unknown46C0.setFrameRateFactor(1.0f);
            Unknown1E4 = tweak;
            Unknown1E8 = 0;
            Unknown1EC = 0;
            return true;
        }
    }
    if (Unknown46C0.getCurrentAnimCategory(0) == 0xE || Unknown46C0.getCurrentAnimCategory(0) == 0xF) {
        if (Unknown46C0.isCurrentAnimEventJustSet(2, 0)) {
            Unknown5820.evReleaseGrab(Unknown46C0.getCurrentAnimID(0), 0.0f);
        }
        return true;
    }
    if (Unknown46C0.getCurrentAnimCategory(0) == 0x10) {
        if (Unknown46C0.isCurrentAnimEventJustSet(1, 0)) {
            float time = Unknown46C0.getCurrentAnimDuration(0);
            Unknown5820.evReleaseGrab(Unknown46C0.getCurrentAnimID(0), time);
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
    if (Unknown46C0.getCurrentAnimCategory(1) == 0x15) {
        return;
    }
    int index = Unknown79C.Unknown3D3C[0];
    Unknown46C0.setGraftingMask(Unknown79C.getMask(index, 3) | Unknown79C.getMask(index, 4) | Unknown79C.getMask(index, 9) |
                                Unknown79C.getMask(index, 10) | Unknown79C.getMask(index, 11) | Unknown79C.getMask(index, 12) |
                                Unknown79C.getMask(index, 5) | Unknown79C.getMask(index, 6) | Unknown79C.getMask(index, 7) |
                                Unknown79C.getMask(index, 8) | Unknown79C.getMask(index, 1) | Unknown79C.getMask(index, 2));
    float angle = EA::Math::fATan2(x, y);
    Unknown1E0 = angle;
    float size = EA::Math::fAbs(angle);
    if (size < 0.52359879f) {
        Unknown46C0.play(0x207, 0, 5);
    } else if (size > 2.6179938f) {
        Unknown46C0.play(0x208, 0, 5);
    } else if (angle > 0.0f) {
        Unknown46C0.play(Unknown1B4 != 0 ? 0x205 : 0x206, 0, 5);
    } else {
        Unknown46C0.play(Unknown1B4 != 0 ? 0x206 : 0x205, 0, 5);
    }
    Unknown46C0.clearGraftingMask();
}
#endif

INCLUDE_ASM("_Unknown/tu_00127298", func_00127D08__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_00127D08()
{
    int index = Unknown79C.Unknown3D3C[0];
    unsigned int mask = Unknown79C.getMask(index, 10) | Unknown79C.getMask(index, 11) | Unknown79C.getMask(index, 12) |
                        Unknown79C.getMask(index, 6) | Unknown79C.getMask(index, 7) | Unknown79C.getMask(index, 8);
    if (Unknown46C0.getCurrentAnimCategory(1) == 8) {
        Unknown46C0.setGraftingMask(mask);
        Unknown46C0.play(0x216, 0, 5);
        Unknown46C0.clearGraftingMask();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00127298", playBadReaction__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::playBadReaction()
{
    if (Unknown30 >= 0) {
        if (Unknown46C0.getCurrentAnimCategory(1) == 8 &&
            (Unknown46C0.getCurrentAnimID(0) == 0x1FF || Unknown46C0.getCurrentAnimID(0) == 0x2EF)) {
            if (cAppMan::TheAppMan->Unknown730->Unknown1C->Tick - Unknown30 < 360) {
                int index = Unknown79C.Unknown3D3C[0];
                Unknown46C0.setGraftingMask(Unknown79C.getMask(index, 3) | Unknown79C.getMask(index, 4) | Unknown79C.getMask(index, 9) |
                                        Unknown79C.getMask(index, 10) | Unknown79C.getMask(index, 11) | Unknown79C.getMask(index, 12) |
                                        Unknown79C.getMask(index, 5) | Unknown79C.getMask(index, 6) | Unknown79C.getMask(index, 7) |
                                        Unknown79C.getMask(index, 8) | Unknown79C.getMask(index, 2));
                Unknown46C0.play(0x215, 0, 5);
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

INCLUDE_ASM("_Unknown/tu_00127298", playGoodReaction__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::playGoodReaction()
{
    if (Unknown2C >= 0) {
        if (Unknown46C0.getCurrentAnimCategory(1) == 8) {
            if (cAppMan::TheAppMan->Unknown730->Unknown1C->Tick - Unknown2C < 360) {
                int index = Unknown79C.Unknown3D3C[0];
                Unknown46C0.setGraftingMask(Unknown79C.getMask(index, 3) | Unknown79C.getMask(index, 4) | Unknown79C.getMask(index, 9) |
                                        Unknown79C.getMask(index, 10) | Unknown79C.getMask(index, 11) | Unknown79C.getMask(index, 12) |
                                        Unknown79C.getMask(index, 5) | Unknown79C.getMask(index, 6) | Unknown79C.getMask(index, 7) |
                                        Unknown79C.getMask(index, 8) | Unknown79C.getMask(index, 2));
                Unknown46C0.play(0x214, 0, 5);
                Unknown46C0.clearGraftingMask();
                func_00235298(D_00343050, this, Unknown34);
            }
            Unknown2C = -1;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00127298", _GLOBAL_$I$playJumpAnim__8cBoarder);
