#include "common.h"
#include "ai/ai.h"
#include "bx/appman.h"
#include "_Unknown/tu_00257DC0.h"
#include "intersect/worldboarder.h"
#include "main/gamedata.h"
#include "object/broadphasebox.h"
#include "object/objunknown346488.h"
#include "object/railmannode.h"
#include "object/scriptnode.h"
#include "sound/bxaudio.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#endif

unsigned int _AIrand(); // a random number
void SayRiderCollision(cBXAudio* audio, cBoarder* rider, cBoarder* opponent);
void func_00233CB8(cBXAudio* audio, cBoarder* rider);
void PlayBumpSpeech(cBXAudio* audio, cBoarder* rider, cBoarder* opponent, int hard, int quiet);
void func_00235398(cBXAudio* audio, cBoarder* rider, int which);

#ifdef SKIP_ASM
// Descriptive name: The spins of which a hard bump gives a rider one at random.
extern const float kBumpSpins[5];
// Descriptive name: the AI's frame counter (SSX 3's AITick).
static inline int getTick() { return cAppMan::TheAppMan->Game->AI->Tick; }

// Descriptive name: a value between two by a byte of the roster entry. Inlined in retail: written in place,
// checkOpponentCollisions drops from a match with 991111b to 98.2%.
static inline float lerpByte(float from, float to, unsigned char amount)
{
    return from + (to - from) * amount * (1.0f / 255.0f);
}

// Descriptive name: cWorldBoarder::func_00257C88, inlined in retail in checkTerrainCollision (written in place, the function
// drops from a match to 98.4%); intersect/worldboarder has the out-of-line copy as a body of its own.
static inline void setGround(cWorldBoarder& test, const t4Vector& normal)
{
    test.Unknown2D0 = 1;
    test.Unknown2E0 = normal;
}

// Descriptive name: the same for cWorldBoarder::func_00257C80, inlined in retail in checkObjectCollisions (written in place, the
// function drops from a match with 991111b to 99.8%).
static inline void setKind(cWorldBoarder& test, int value) { test.Unknown2F0 = value; }
#endif

INCLUDE_ASM("ai/boardercollide", checkOpponentCollisions__8cBoarder);
#ifdef SKIP_ASM
// The hits between the riders: those who overlap are pushed apart and get each other's impulse, and a punch hits the
// others in front of the rider (SSX 3's cRider::checkOpponentCollisions).
void cBoarder::checkOpponentCollisions()
{
    t4Vector direction;
    t4Vector position;
    t4Vector normal;
    cBoarder* other;
    tOpponentInfo* mine;
    tOpponentInfo* theirs;
    float mass;
    float otherMass;
    float impulse;
    cBroadPhasePair* pair = BroadPhaseBox.Pairs;
    while (pair) {
        int index = pair->getOtherIndex(&BroadPhaseBox);
        cBxSortObjNode* node = pair->Boxes[index]->Owner;
        if (node->ObjNodeType == 0x3EF) {
            other = static_cast<cBoarderHandler*>(node);
            theirs = &other->Slots[AIIndex];
            mine = &Slots[other->AIIndex];
            if (Unknown470.IsRiderCollision(other->Unknown470, direction, position)) {
                if (func_0011D998()) {
                    if (!other->func_0011D998()) {
                        other->moveFromCollision(direction);
                        other->Position += direction;
                    }
                } else if (other->func_0011D998()) {
                    moveFromCollision(-1.0f * direction);
                    Position -= direction;
                } else {
                    direction *= 0.55f;
                    moveFromCollision(-1.0f * direction);
                    Position -= direction;
                    other->moveFromCollision(direction);
                    other->Position += direction;
                }
                if (mine->CollideTick <= getTick() - 3) {
                    mine->CollideTick = getTick();
                    theirs->CollideTick = getTick();
                    mass = getMass();
                    otherMass = other->getMass();
                    if (func_0011D998()) {
                        mass = 1e30f;
                    }
                    if (other->func_0011D998()) {
                        otherMass = 1e30f;
                    }
                    normal = !direction;
                    impulse = (other->Velocity * normal - Velocity * normal) / (mass + otherMass);
                    bool fell = doOpponentCollision(other, mine, normal, otherMass * impulse);
                    bool otherFell = other->doOpponentCollision(this, theirs, normal, -mass * impulse);
                    if (otherFell && !fell) {
                        mine->NumKnockdowns++;
                        if (MotionState != 5 && MotionState != 6) {
                            awardKnockdown();
                            other->recordWipeout();
                        }
                    } else if (fell && !otherFell) {
                        theirs->NumKnockdowns++;
                        if (other->MotionState != 5 && other->MotionState != 6) {
                            other->awardKnockdown();
                            recordWipeout();
                        }
                    } else if (otherFell && fell) {
                        other->flagEventBoostPowerUp(other->RiderMetrix.evWipeout(0));
                        flagEventBoostPowerUp(RiderMetrix.evWipeout(0));
                        _AIrand();
                    }
                }
            }
        }
        pair = pair->getNext(&BroadPhaseBox);
    }

    int count = cAppMan::TheAppMan->Game->AI->getNumRiders();
    for (int i = 0; i < count; i++) {
        if (i == AIIndex) {
            continue;
        }
        mine = &Slots[i];
        other = cAppMan::TheAppMan->Game->getRider(i);
        theirs = &other->Slots[AIIndex];
        if (theirs->PunchTick < getTick() - 3 && RiderAnim.getCurrentAnimCategory(1) == 0x15 &&
            mine->PunchTick <= getTick() - 3 && RiderAnim.isCurrentAnimEventSet(1, 1) &&
                !RiderAnim.isCurrentAnimEventSet(2, 1)) {
            t4Vector toOther = other->RiderMatrix.getOffset() - RiderMatrix.getOffset();
            float height = toOther * RiderMatrix.getZAxis();
            if (EA::Math::fAbs(height) > 150.0f) {
                continue;
            }
            if (~(toOther - height * RiderMatrix.getZAxis()) > 180.0f) {
                continue;
            }
            float angle = -EA::Math::fATan2(toOther * RiderMatrix.getXAxis(), toOther * RiderMatrix.getYAxis());
            if (EA::Math::fAbs(minradian(angle - Unknown1E0)) < 0.9599311f) {
                impulse = 108.58082f;
                mass = getMass();
                otherMass = other->getMass();
                normal = !(other->Position - Position);
                if (!gGameData.Roster.getMode()) {
                    impulse = 250.59537f;
                }
                t4Vector push = 6.6016498f * normal;
                impulse += push * (other->Velocity - Velocity) * mass / (mass + otherMass);
                if (impulse > 0.0f) {
                    float strength = lerpByte(0.54663557f, 1.2865676f, Entry->Stats[4]);
                    if (other->doOpponentCollision(this, theirs, normal, impulse * strength)) {
                        awardKnockdown();
                        other->recordWipeout();
                    }
                    gpBXAudio->Punch(this, other);
                    func_00233CB8(gpBXAudio, other);
                    mine->NumKnockdowns++;
                    theirs->PunchTick = getTick();
                    mine->PunchTick = getTick();
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("ai/boardercollide", doOpponentCollision__8cBoarderP8cBoarderP13tOpponentInfoRC8t4Vectorf);
#ifdef SKIP_ASM
// Gives the rider an impulse from another one; returns whether it threw him (SSX 3's cRider::doOpponentCollision).
bool cBoarder::doOpponentCollision(cBoarder* other, tOpponentInfo* slot, const t4Vector& direction, float impulse)
{
    float angle = minradian(Heading - slot->Theta);
    float hardness = EA::Math::fAbs(impulse);
    if (impulse < 0.0f) {
        impulse = -500.0f < impulse ? impulse : -500.0f;
    } else {
        impulse = impulse < 500.0f ? impulse : 500.0f;
    }
    float up = direction * GroundNormal * impulse;
    if (hardness > 1000.0f && MotionState == 2 && EA::Math::fAbs(angle) < 0.7853982f && up > 0.0f) {
        Unknown1C8 = 1.0f;
        applyJumpPop(0.0f);
        setMotionState(1);
        setControlState(CS_NaturalAir);
        return false;
    }

    t4Vector change;
    if (MotionState == 1) {
        change = impulse * direction;
    } else {
        change = impulse * !(direction - GroundNormal * (direction * GroundNormal));
    }
    Velocity += change;
    rumble(impulse * 0.0012f);
    if (MotionState == 5 || MotionState == 6) {
        return false;
    }
    if (MotionState == 1 && up > 0.0f) {
        hardness = 0.0f;
    }
    float limit = 733.9661f;
    if (!gGameData.Roster.Mode) {
        limit = 530.50287f;
    }
    if (limit < hardness || MotionState == 3) {
        tAIUnknownWipeOut hit;
        hit.Unknown00 = Position + direction * slot->XYDist;
        hit.Unknown10 = !Velocity;
        hit.Velocity = direction;
        hit.Unknown30 = impulse;
        flagEventWipeout(hit);
        flagEventKnockdown(other);
        PlayBumpSpeech(gpBXAudio, other, this, other->RiderAnim.getCurrentAnimCategory(1) != 0x15, 1);
        SayRiderCollision(gpBXAudio, this, other);
        return true;
    }
    if (hardness > 167.31738f) {
        doBump(direction, 0);
        if (other->RiderAnim.getCurrentAnimCategory(1) == 0x15) {
            flagEventHardBump(other);
            PlayBumpSpeech(gpBXAudio, other, this, 0, 0);
        } else {
            flagEventBump(other);
            PlayBumpSpeech(gpBXAudio, other, this, 1, 0);
        }
    }
    return false;
}
#endif

INCLUDE_ASM("ai/boardercollide", doBump__8cBoarderRC8t4Vectori);
#ifdef SKIP_ASM
// Shakes the rider when he touches something too softly to fall: the animation goes by the side the surface is on
// (SSX 3's cRider::doBump).
void cBoarder::doBump(const t4Vector& normal, int arg)
{
    if (ControlState != CS_Bump && !arg) {
        flagEventBoostPowerUp(-0.02001444f);
    }
    if (ControlState != CS_Cruise && ControlState != CS_Prewind) {
        return;
    }

    int spun = 0;
    float ahead = Forward * normal;
    if (ahead > 0.707107f) {
        RiderAnim.play(0x244, 0, 5);
    } else if (ahead < -0.707107f) {
        RiderAnim.play(0x245, 0, 5);
    } else {
        float speed = normal * Velocity;
        float side = Side * normal;
        if (speed < 1111.1111f && ~Velocity > 1388.8888f) {
            spun = 1;
        }
        if (IsRidingFakie) {
            side = -side;
        }
        if (side < 0.0f) {
            if (spun) {
                Unknown5AE0->setSpin(kBumpSpins[_AIrand() % 5], 0.0f);
                RiderAnim.play(0x249, 0, 5);
            } else {
                RiderAnim.play(0x247, 0, 5);
            }
        } else if (spun) {
            Unknown5AE0->setSpin(kBumpSpins[_AIrand() % 5], 0.0f);
            RiderAnim.play(0x248, 0, 5);
        } else {
            RiderAnim.play(0x246, 0, 5);
        }
    }
    func_00235398(gpBXAudio, this, spun);
    setControlState(CS_Bump);
}
#endif

INCLUDE_RODATA("ai/boardercollide", D_00368528);

INCLUDE_RODATA("ai/boardercollide", kBumpSpins);
#ifdef SKIP_ASM
const float kBumpSpins[5] = { 0.0f, 3.14159265f, -3.14159265f, 2.0f * 3.14159265f, -2.0f * 3.14159265f };
#endif

INCLUDE_ASM("ai/boardercollide", checkObjectCollisions__8cBoarder);
#ifdef SKIP_ASM
// Tests the rider against the instances and against the nodes his box overlaps, rollers included, and reacts to the
// hits (SSX 3's cRider::checkObjectCollisions).
void cBoarder::checkObjectCollisions()
{
    {
        tIntersectInfo info;
        cWorldBoarder test(&Unknown470, true);
        setKind(test, 1);
        float depth = staticObjectIntersect(&gCourseData, &test, &info);
        if (depth >= 0.0f) {
            if (MotionState == 2) {
                info.Inorm = !(info.Inorm - info.Inorm * GroundNormal * GroundNormal);
            }
            float speed = -1.0f * info.Inorm * Velocity;
            tInstanceRecord* inst = info.Inst;
            tAIUnknownWipeOut hit;
            hit.Unknown00 = info.Ipos;
            hit.Unknown10 = !Velocity;
            hit.Velocity = info.Inorm;
            hit.Unknown30 = speed;
            onInstanceCollide(inst, reinterpret_cast<tScriptRider*>(this), reinterpret_cast<const tScriptPose*>(&hit),
                          reinterpret_cast<const tScriptPose*>(&info));
            if (inst->m_iFlags & 0x80) {
                doObjectCollision(inst, hit, info, depth);
            }
            gpBXAudio->CollisionSound(this, inst);
        }
    }

    cBroadPhasePair* pair = BroadPhaseBox.Pairs;
    while (pair) {
        int index = pair->getOtherIndex(&BroadPhaseBox);
        cControllerNode* node = static_cast<cControllerNode*>(pair->Boxes[index]->Owner);
        tInstanceRecord* inst = reinterpret_cast<tInstanceRecord*>(node->func_0017DD98());
        switch (node->ObjNodeType) {
        case 0: {
            cRollerNode* roller = static_cast<cRollerNode*>(node);
            t4Vector overlap;
            t4Vector position;
            if (roller->Unknown150.IsRiderTreeCollision(&Unknown470, overlap, position)) {
                tAIUnknownWipeOut hit;
                hit.Unknown00 = position;
                hit.Unknown10 = !Velocity;
                hit.Velocity = !overlap;
                hit.Unknown30 = hit.Velocity * (Velocity - roller->pointVelocity(position));
                float speed = hit.Velocity * Velocity;
                if (speed > 0.0f) {
                    func_00126540(hit, hit.Velocity, speed);
                }
                if (hit.Unknown30 < 0.0f) {
                    float closing = hit.Unknown30 * 1.3f;
                    t4Vector r = position - roller->Pose.P;
                    float inverse = 1.0f;
                    float impulse = closing / (hit.Velocity * t4Vector(roller->InvMOI * t3Vector(asVector3(r % hit.Velocity)) % asVector3(r), 0.0f) + roller->getInvM() + inverse / getMass());
                    t4Vector force = impulse * hit.Velocity;
                    roller->applyImpulse(r, force);
                    roller->startRolling(this);
                }
            }
            break;
        }
        case 0x100:
        case 0x101:
        case 0x102:
        case 0x103:
            if (inst->UnknownEC->SurfaceType == -1) {
                tIntersectInfo info;
                cWorldBoarder test(&Unknown470, true);
                float depth = node->intersectInstance(&test, &info);
                if (depth > 0.0f) {
                    tAIUnknownWipeOut hit;
                    hit.Unknown00 = info.Ipos;
                    hit.Unknown10 = !Velocity;
                    hit.Velocity = info.Inorm;
                    hit.Unknown30 = hit.Velocity * Velocity;
                    onInstanceCollide(inst, reinterpret_cast<tScriptRider*>(this),
                                  reinterpret_cast<const tScriptPose*>(&hit),
                                  reinterpret_cast<const tScriptPose*>(&info));
                    if (inst->m_iFlags & 0x80) {
                        doObjectCollision(inst, hit, info, depth);
                        gpBXAudio->CollisionSound(this, inst);
                    }
                }
            }
            break;
        }
        pair = pair->getNext(&BroadPhaseBox);
    }
}
#endif

INCLUDE_ASM("ai/boardercollide", turnFromCollision__8cBoarderRC8t4Vector);
#ifdef SKIP_ASM
// Turns the rider away from the surface he hit, by at most 20 degrees (SSX 3's cRider::turnFromCollision).
void cBoarder::turnFromCollision(const t4Vector& normal)
{
    t4Vector side = !(Up % normal);
    t4Vector forward = Up % side;
    float x = Forward * forward;
    float y = Forward * side;
    float angle = EA::Math::fATan2(y, x);
    float turn;
    if (angle > 0.0f) {
        turn = bracket(0.0f, 1.9198622f - angle, 0.34906584f);
    } else {
        turn = bracket(-0.34906584f, -1.9198622f - angle, 0.0f);
    }
    if (turn != 0.0f) {
        rotateOrientation(Up, -turn);
    }
}
#endif

INCLUDE_ASM("ai/boardercollide", doObjectCollision__8cBoarderP15tInstanceRecordRC17tAIUnknownWipeOutRC14tIntersectInfof);
#ifdef SKIP_ASM
// Reacts to hitting an instance: pushes the rider out and works out how much speed the hit gives back from the
// instance's mass and elasticity (SSX 3's cRider::doObjectCollision).
void cBoarder::doObjectCollision(tInstanceRecord* inst, const tAIUnknownWipeOut& hit, const tIntersectInfo& info,
                             float depth)
{
    if (ControlState == CS_ResetWait) {
        return;
    }
    float mass = inst->UnknownEC->Unknown00;
    float elastic = inst->UnknownEC->Unknown04;
    if (mass == 0.0f) {
        doBump(info.Inorm, 1);
        return;
    }
    addNormalDivergence(info.Inorm);
    float impulse;
    float speed = -1.0f * info.Inorm * Velocity;
    if (!inst->m_pActiveNode || inst->m_pActiveNode->shouldRebound()) {
        t4Vector offset = depth * 1.1f * info.Inorm;
        Position += offset;
        moveFromCollision(offset);
        impulse = elastic * speed + speed;
        if (impulse < speed + 55.555553f) {
            impulse = speed + 55.555553f;
        }
        if (MotionState == 2) {
            turnFromCollision(info.Inorm);
        }
    } else {
        float share = 1.0f / (getMass() / mass + 1.0f);
        float scaled = speed * share;
        float left = scaled * scaled - (1.0f - elastic) * share;
        if (left < 0.0f) {
            left = 0.0f;
        }
        impulse = EA::Math::fSqrt(left) - scaled;
    }
    rumble(speed * 0.0012f);
    Velocity += impulse * info.Inorm;
    func_00126540(hit, info.Inorm, impulse);
}
#endif

INCLUDE_ASM("ai/boardercollide", addNormalDivergence__8cBoarderRC8t4Vector);
#ifdef SKIP_ASM
void cBoarder::addNormalDivergence(const t4Vector& vector)
{
    float change = vector * LastImpactNormal;
    float total = NormalDivergence;
    NormalDivergence = total + (change > 0.0f ? 1.0f - change : 1.0f);
    LastImpactNormal = vector;
}
#endif

INCLUDE_ASM("ai/boardercollide", checkRailBoardCollisions__8cBoarder);
#ifdef SKIP_ASM
// Descriptive names: the larger and the smaller of two, as in cGroundMotion::getBoostForce. In line in function 0x125CB8:
// with the comparisons written there it drops to 99.7%.
static inline float most(const float& a, const float& b)
{
    return a < b ? b : a;
}

static inline float least(const float& a, const float& b)
{
    return a < b ? a : b;
}

// Puts the rider on a rail when his board is near enough to one (SSX 3's cRider::checkRailBoardCollisions).
void cBoarder::checkRailBoardCollisions()
{
    tIntersectInfo info;
    t4Vector direction = !Velocity;
    const t4Vector& position = BoardMatrix.getOffset();
    const t4Vector& side = BoardMatrix.getXAxis();
    const t4Vector& front = BoardMatrix.getYAxis();
    const t4Vector& up = BoardMatrix.getZAxis();
    if (!splineIntersect(&gCourseData, position, direction, &info)) {
        return;
    }
    if (direction * info.Inorm < 0.0f) {
        info.Inorm *= -1.0f;
    }
    t4Vector offset = info.Ipos - position;
    offset += front * -30.0f;
    bool canLand = true;
    if (offset * direction < -0.2f) {
        canLand = false;
    } else if (RiderAnim.getCurrentAnimCategory(0) == 0xE || RiderAnim.getCurrentAnimCategory(0) == 0xF ||
               RiderAnim.getCurrentAnimCategory(0) == 0x10) {
        if (!RiderAnim.isCurrentAnimEventSet(4, 0)) {
            canLand = false;
        }
    }
    if (!canLand) {
        return;
    }
    float amount = Unknown284.X;
    float x = side * offset;
    float y = front * offset;
    float z = up * offset;
    float maxX = amount * 150.0f + (1.0f - amount) * 80.0f;
    float maxY = amount * 50.0f + (1.0f - amount) * 50.0f;
    float maxZ = amount * 50.0f + (1.0f - amount) * 30.0f;
    if (EA::Math::fAbs(x) < maxX * 0.9f && EA::Math::fAbs(y) < maxY * 0.9f && EA::Math::fAbs(z) < maxZ * 0.9f) {
        float along = Velocity * info.Inorm;
        float speed = most(555.55554f, along);
        speed = least(speed, ~Velocity);
        Velocity = speed * info.Inorm;
        Velocity.Vector.Z *= 0.1f;
        float across = side * info.Inorm;
        float height = up * info.Inorm;
        float angle = EA::Math::fATan2(height, across);
        if (EA::Math::fAbs(angle) > 2.6179938f) {
            RailslideMode = tUnknown1DC_2;
        } else if (angle < -0.5235988f) {
            RailslideMode = tUnknown1DC_4;
        } else if (angle > 0.5235988f) {
            RailslideMode = tUnknown1DC_3;
        } else {
            RailslideMode = tUnknown1DC_1;
        }
        gpBXAudio->Unknown6E40 = static_cast<tRailSurface>(info.Stype);
        SurfaceType = info.Stype;
        flagEventBoostPowerUp(RiderMetrix.evLand(RailslideMode, IsRidingFakie, 0));
        setMotionState(3);
        setControlState(CS_Railslide);
    }
}
#endif

INCLUDE_ASM("ai/boardercollide", checkTerrainCollision__8cBoarder);
#ifdef SKIP_ASM
// Tests the rider's collision spheres against the terrain and pushes him out of it: whether they hit it.
bool cBoarder::checkTerrainCollision()
{
    tIntersectInfo info;
    cWorldBoarder test(&Unknown470, true);
    setGround(test, GroundNormal);
    float depth = terrainIntersect(&gCourseData, &test, &info, 0);
    if (depth > 0.0f) {
        float along = GroundNormal * info.Inorm;
        if (along < 0.0f) {
            info.Inorm = !(info.Inorm - along * GroundNormal);
        }
        addNormalDivergence(info.Inorm);
        t4Vector offset = 1.1f * info.Inorm * depth;
        moveFromCollision(offset);
        Position += offset;
        float speed = -1.0f * info.Inorm * Velocity;
        if (!(speed < 0.0f)) {
            float bounce = speed * 0.5f;
            if (bounce < 55.555553f) {
                bounce = 55.555553f;
            }
            Velocity += (speed + bounce) * info.Inorm;
            if (MotionState == 2) {
                turnFromCollision(info.Inorm);
            }
            tAIUnknownWipeOut hit;
            hit.Unknown00 = info.Ipos;
            hit.Unknown10 = !Velocity;
            hit.Velocity = info.Inorm;
            hit.Unknown30 = speed;
            func_00126540(hit, info.Inorm, bounce);
            if (info.Inst) {
                gpBXAudio->CollisionSound(this, info.Inst);
            }
            gpBXAudio->WallCollision(this);
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("ai/boardercollide", func_00126540__8cBoarderRC17tAIUnknownWipeOutRC8t4Vectorf);
#ifdef SKIP_ASM
// Decides what a hit does to the rider: a fall, a bump or nothing (compare SSX 3's cRider::reactToCollision).
void cBoarder::func_00126540(const tAIUnknownWipeOut& hit, const t4Vector& normal, float speed)
{
    t4Vector up = getRow(RiderMatrix, 2);
    float facing = up * normal;
    float limit = facing * 833.3333f;
    if (MotionState == 1 && ~Velocity < 833.3333f) {
        AirBounceyFactor += (2.5f - facing) * (normal.Vector.Z < 0.2f ? 0.2f : normal.Vector.Z);
    }
    if (MotionState == 5) {
        return;
    }
    if (limit + 1944.4443f < speed) {
        flagEventWipeout(hit);
        flagEventBoostPowerUp(RiderMetrix.evWipeout(0));
    } else if (!(facing > 0.0f && MotionState == 1)) {
        if (limit < speed) {
            t4Vector flat = !(normal - (normal * up) * up);
            doBump(flat, 0);
        }
    }
}
#endif

INCLUDE_ASM("ai/boardercollide", updateCollideInfo__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::updateCollideInfo()
{
    Unknown470.Update();
    Unknown470.GetBoundBox(reinterpret_cast<tBoundBox&>(Unknown6E0));
    cAppMan::TheAppMan->Game->OverlapMan->updateBox(&BroadPhaseBox);
}
#endif

INCLUDE_ASM("ai/boardercollide", moveFromCollision__8cBoarderRC8t4Vector);
#ifdef SKIP_ASM
// Moves the rider's collision spheres and box (SSX 3's cRider::moveFromCollision).
void cBoarder::moveFromCollision(const t4Vector& offset)
{
    t4Vector move = offset; // retail works this out too and then moves by offset
    if (MotionState == 2) {
        float depth = offset * GroundNormal;
        if (depth < 0.0f) {
            move = offset + depth * GroundNormal;
        }
    }
    Unknown470.ApplyOffset(offset);
    static_cast<t4Vector&>(Unknown6E0[0]) += offset;
    static_cast<t4Vector&>(Unknown6E0[1]) += offset;
    cAppMan::TheAppMan->Game->OverlapMan->updateBox(&BroadPhaseBox);
}
#endif

INCLUDE_ASM("ai/boardercollide", _GLOBAL_$I$checkOpponentCollisions__8cBoarder);

INCLUDE_ASM("ai/boardercollide", func_00126908);

INCLUDE_ASM("ai/boardercollide", func_00126918);
