#include "common.h"
#include "ai/ai.h"
#include "main/gamedata.h"
#include "object/broadphasebox.h"
#include "sound/bxaudio.h"

unsigned int func_0023D4D8(); // a random number
void func_00233858(cBXAudio* audio, cBoarder* rider, cBoarder* opponent);
void func_00233CB8(cBXAudio* audio, cBoarder* rider);
void PlayBumpSpeech(cBXAudio* audio, cBoarder* rider, cBoarder* opponent, int hard, int quiet);
extern tAIUnknownRoster D_0032DB6C;

#ifdef SKIP_ASM
// Descriptive name: the AI's frame counter (SSX 3's AITick).
static inline int getTick() { return cAppMan::TheAppMan->Unknown730->Unknown1C->Tick; }

// Descriptive name: a value between two by a byte of the roster entry. Inlined in retail: written in place,
// checkOpponentCollisions drops from a match with 991111b to 98.2%.
static inline float lerpByte(float from, float to, unsigned char amount)
{
    return from + (to - from) * amount * (1.0f / 255.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_00123FC8", checkOpponentCollisions__8cBoarder);
#ifdef SKIP_ASM
// The hits between the riders: those who overlap are pushed apart and get each other's impulse, and a punch hits the
// others in front of the rider (SSX 3's cRider::checkOpponentCollisions).
void cBoarder::checkOpponentCollisions()
{
    t4Vector direction;
    t4Vector position;
    t4Vector normal;
    cBoarder* other;
    tAIUnknownSlot* mine;
    tAIUnknownSlot* theirs;
    float mass;
    float otherMass;
    float impulse;
    cBroadPhasePair* pair = Unknown700.Pairs;
    while (pair) {
        int index = !pair->isSecond(&Unknown700);
        cBxSortObjNode* node = pair->Boxes[index]->Owner;
        if (node->ObjNodeType == 0x3EF) {
            other = static_cast<cBoarderHandler*>(node);
            theirs = &other->Slots[Unknown460];
            mine = &Slots[other->Unknown460];
            if (Unknown470.IsRiderCollision(other->Unknown470, direction, position)) {
                if (func_0011D998()) {
                    if (!other->func_0011D998()) {
                        other->moveFromCollision(direction);
                        other->Unknown140 += direction;
                    }
                } else if (other->func_0011D998()) {
                    moveFromCollision(-1.0f * direction);
                    Unknown140 -= direction;
                } else {
                    direction *= 0.55f;
                    moveFromCollision(-1.0f * direction);
                    Unknown140 -= direction;
                    other->moveFromCollision(direction);
                    other->Unknown140 += direction;
                }
                if (mine->Unknown08 <= getTick() - 3) {
                    mine->Unknown08 = getTick();
                    theirs->Unknown08 = getTick();
                    mass = getMass();
                    otherMass = other->getMass();
                    if (func_0011D998()) {
                        mass = 1e30f;
                    }
                    if (other->func_0011D998()) {
                        otherMass = 1e30f;
                    }
                    normal = !direction;
                    impulse = (other->Unknown150 * normal - Unknown150 * normal) / (mass + otherMass);
                    bool fell = doOpponentCollision(other, mine, normal, otherMass * impulse);
                    bool otherFell = other->doOpponentCollision(this, theirs, normal, -mass * impulse);
                    if (otherFell && !fell) {
                        mine->Unknown1A++;
                        if (Unknown424 != 5 && Unknown424 != 6) {
                            awardKnockdown();
                            other->func_0011E988();
                        }
                    } else if (fell && !otherFell) {
                        theirs->Unknown1A++;
                        if (other->Unknown424 != 5 && other->Unknown424 != 6) {
                            other->awardKnockdown();
                            func_0011E988();
                        }
                    } else if (otherFell && fell) {
                        other->flagEventBoostPowerUp(other->Unknown5820.evWipeout(0));
                        flagEventBoostPowerUp(Unknown5820.evWipeout(0));
                        func_0023D4D8();
                    }
                }
            }
        }
        pair = pair->Next[pair->isSecond(&Unknown700)];
    }

    int count = cAppMan::TheAppMan->Unknown730->Unknown1C->getNumRiders();
    for (int i = 0; i < count; i++) {
        if (i == Unknown460) {
            continue;
        }
        mine = &Slots[i];
        other = cAppMan::TheAppMan->Unknown730->getRider(i);
        theirs = &other->Slots[Unknown460];
        if (theirs->Unknown0C < getTick() - 3 && Unknown46C0.getCurrentAnimCategory(1) == 0x15 &&
            mine->Unknown0C <= getTick() - 3 && Unknown46C0.isCurrentAnimEventSet(1, 1) && !Unknown46C0.isCurrentAnimEventSet(2, 1)) {
            t4Vector toOther = other->Unknown4AA0.getOffset() - Unknown4AA0.getOffset();
            float height = toOther * Unknown4AA0.getZAxis();
            if (EA::Math::fAbs(height) > 150.0f) {
                continue;
            }
            if (~(toOther - height * Unknown4AA0.getZAxis()) > 180.0f) {
                continue;
            }
            float angle = -EA::Math::fATan2(toOther * Unknown4AA0.getXAxis(), toOther * Unknown4AA0.getYAxis());
            if (EA::Math::fAbs(minradian(angle - Unknown1E0)) < 0.9599311f) {
                impulse = 108.58082f;
                mass = getMass();
                otherMass = other->getMass();
                normal = !(other->Unknown140 - Unknown140);
                if (!D_0032DB6C.Unknown320) {
                    impulse = 250.59537f;
                }
                t4Vector push = 6.6016498f * normal;
                impulse += push * (other->Unknown150 - Unknown150) * mass / (mass + otherMass);
                if (impulse > 0.0f) {
                    float strength = lerpByte(0.54663557f, 1.2865676f, Unknown464->Unknown0E[4]);
                    if (other->doOpponentCollision(this, theirs, normal, impulse * strength)) {
                        awardKnockdown();
                        other->func_0011E988();
                    }
                    D_00343050->Punch(this, other);
                    func_00233CB8(D_00343050, other);
                    mine->Unknown1A++;
                    theirs->Unknown0C = getTick();
                    mine->Unknown0C = getTick();
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00123FC8", doOpponentCollision__8cBoarderP8cBoarderP14tAIUnknownSlotRC8t4Vectorf);
#ifdef SKIP_ASM
// Gives the rider an impulse from another one; returns whether it threw him (SSX 3's cRider::doOpponentCollision).
bool cBoarder::doOpponentCollision(cBoarder* other, tAIUnknownSlot* slot, const t4Vector& direction, float impulse)
{
    float angle = minradian(Unknown1B0 - slot->Unknown04);
    float hardness = EA::Math::fAbs(impulse);
    if (impulse < 0.0f) {
        impulse = -500.0f < impulse ? impulse : -500.0f;
    } else {
        impulse = impulse < 500.0f ? impulse : 500.0f;
    }
    float up = direction * Unknown2A0 * impulse;
    if (hardness > 1000.0f && Unknown424 == 2 && EA::Math::fAbs(angle) < 0.7853982f && up > 0.0f) {
        Unknown1C8 = 1.0f;
        applyJumpPop(0.0f);
        setMotionState(1);
        setControlState(13);
        return false;
    }

    t4Vector change;
    if (Unknown424 == 1) {
        change = impulse * direction;
    } else {
        change = impulse * !(direction - Unknown2A0 * (direction * Unknown2A0));
    }
    Unknown150 += change;
    rumble(impulse * 0.0012f);
    if (Unknown424 == 5 || Unknown424 == 6) {
        return false;
    }
    if (Unknown424 == 1 && up > 0.0f) {
        hardness = 0.0f;
    }
    float limit = 733.9661f;
    if (!D_0032DE8C) {
        limit = 530.50287f;
    }
    if (limit < hardness || Unknown424 == 3) {
        tAIUnknownWipeOut hit;
        hit.Unknown00 = Unknown140 + direction * slot->Unknown00;
        hit.Unknown10 = !Unknown150;
        hit.Velocity = direction;
        hit.Unknown30 = impulse;
        flagEventWipeout(hit);
        flagEventKnockdown(other);
        PlayBumpSpeech(D_00343050, other, this, other->Unknown46C0.getCurrentAnimCategory(1) != 0x15, 1);
        func_00233858(D_00343050, this, other);
        return true;
    }
    if (hardness > 167.31738f) {
        doBump(direction, 0);
        if (other->Unknown46C0.getCurrentAnimCategory(1) == 0x15) {
            flagEventHardBump(other);
            PlayBumpSpeech(D_00343050, other, this, 0, 0);
        } else {
            flagEventBump(other);
            PlayBumpSpeech(D_00343050, other, this, 1, 0);
        }
    }
    return false;
}
#endif
