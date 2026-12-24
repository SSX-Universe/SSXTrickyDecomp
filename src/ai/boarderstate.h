#ifndef AI_BOARDERSTATE_H
#define AI_BOARDERSTATE_H

#include "intersect/intersect.h"
#include "replay/recordheader.h"
#include "math/eamath.h"
#include "math/matrix3.h"
#include "main/gamedata.h"
#include "math/quat.h"
#include "math/vector.h"

// Where a search along a path ended (cPath::intersectPath). Size 0x20.
struct tPathIntersectInfo {
    /* 0x00 */ t4vect Pos;
    /* 0x10 */ float Param;
    /* 0x14 */ int NodeID; // the segment, -1 to search the whole path
    /* 0x18 */ char Unknown18[8];
};

// How the rider slides on a rail: straight on, straight on backwards, or across it on the front or back side (SSX 3's names).
enum eRailslideMode { kRSM_None, kRSM_Riding, kRSM_Fakie, kRSM_FS, kRSM_BS };

// Who steers a rider (descriptive names): cComputer sets 0 and cPlayer sets 1. That it's an enum is inferred from
// cComputer::Init, whose stores come in another order with an int (96.3%).
enum tRiderDriver { kDriver_Computer, kDriver_Player };

// What a rider keeps about each of the others: how far away he is and in which direction, and the counts between the two.
// Size 0x20.
class tOpponentInfo {
public:
    /* 0x00 */ float XYDist; // the distance to the other rider in the ground plane (function 0x115A80)
    /* 0x04 */ float Theta; // the direction to him
    /* 0x08 */ int CollideTick;
    /* 0x0C */ int PunchTick;
    /* 0x10 */ signed char Unknown10;
    /* 0x11 */ signed char Unknown11;
    // Descriptive name: How much annoyance at the other rider starts the anger.
    /* 0x12 */ signed char AngerLimit;
    // Descriptive name: How much the other rider has annoyed him since the last anger, raised by each bump.
    /* 0x13 */ signed char Annoyance;
    /* 0x14 */ signed char Unknown14;
    // Descriptive name: The kind of relation he has with the other rider, as getRelation gives it.
    /* 0x15 */ unsigned char Relation;
    // Descriptive name: How often the other rider has bumped him.
    /* 0x16 */ unsigned short NumBumps;
    // Descriptive name: How often the other rider has bumped him hard.
    /* 0x18 */ unsigned short NumHardBumps;
    // Descriptive name: How often the other rider has knocked him down.
    /* 0x1A */ unsigned short NumKnockdowns;
    /* 0x1C */ int Unknown1C;
};

// What the rider keeps at 0x430 (0x18 bytes): three halfwords and the object the game finds from them
// (getGroupPatch, in the table gCourseData), which the replay reader looks up again when it restores the rider.
// Descriptive name: The cell of the course's grid a rider is in.
class tGridCell {
public:
    // Descriptive name. In line in function 0x116AB8, which stores through a pointer to this object.
    void clear()
    {
        Unknown00 = 0;
        Unknown04 = 0;
        Unknown06 = 0;
        Unknown08 = 0;
        Unknown14 = Unknown12 = Unknown10 = 0xFFFF;
        Unknown0C = 0;
    }

    /* 0x00 */ void* Unknown00;
    /* 0x04 */ short Unknown04;
    /* 0x06 */ short Unknown06;
    /* 0x08 */ int Unknown08;
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ unsigned short Unknown10;
    /* 0x12 */ unsigned short Unknown12;
    /* 0x14 */ unsigned short Unknown14;
    /* 0x16 */ char Unknown16[2];
};

// Each of these rider values starts with equal X and Z and a zero Y.
// descriptive name
// X goes towards Z by Y in a second.
// How angry he is (descriptive names; SSX 3 has five levels there): low never attacks, high always, medium until his anger
// has cooled once. An enum: retail reads ints past its stores.
enum tAngerLevel {
    kAnger_Low = 0,
    kAnger_Medium = 1,
    kAnger_High = 2
};

// Descriptive names: why the anger goes down: time ran out or he has a new target, or he got back at the other rider.
enum tAngerCooling { kAngerCooling_GaveUp, kAngerCooling_HardBump, kAngerCooling_Knockdown };

struct tBoarderValue {
    // Descriptive name. In line eleven times in update__8cBoarder.
    void update() { X = rateslide(X, Z, Y * (1.0f / 60.0f)); }
    tBoarderValue() { setValue(0.0f); }
    void clear()
    {
        Z = 0.0f;
        X = 0.0f;
        Y = 0.0f;
    }
    // Lets it go to target at rate (SSX 3's name).
    void RateSlide(float target, float rate)
    {
        Z = target;
        Y = rate;
    }
    // Descriptive name: lets it go to target in time.
    void TimeSlide(float target, float time)
    {
        Z = target;
        Y = fabsf(target - X) / time;
    }
    // Descriptive name: setValue in line, as in function 0x116AB8.
    void set(float value)
    {
        Z = value;
        X = value;
        Y = 0.0f;
    }

    // Descriptive name: puts the value at a number at once, without a speed.
    void setValue(float value)
    {
        Y = 0.0f;
        Z = value;
        X = value;
    }

    /* 0x0 */ float X;
    /* 0x4 */ float Y;
    /* 0x8 */ float Z;
};

// The rider's motion state (SSX 3's name for the type and its values; the numbers are those of cBoarderHandler's motion
// classes). Retail moves loads of it above stores to int members, which our compiler only does for an enum.
enum eMotionState {
    MS_None = 0, // descriptive name
    MS_Air = 1,
    MS_Ground = 2,
    MS_Railslide = 3,
    MS_Static = 4,
    MS_Wipeout = 5,
    MS_WipeoutRecover = 6, // descriptive name, from cWipeOutRecoverMotion
};

// The rider's control state: which of cBoarderHandler's control classes runs him. The type's name is SSX 3's
// (setControlState__6cRider13eControlState); its numbers are others there. The values are named after the classes that
// cBoarderHandler::updateControl calls for them. CS_Void, Bump, Cruise, FinishLine, NaturalAir, Prewind, Railslide, Spin and
// Wipeout are SSX 3's names too, the rest are descriptive.
enum eControlState {
    CS_None = 0, // descriptive name: no class
    CS_Void = 1,
    CS_Bump = 2,
    CS_Cruise = 3,
    CS_ChangeFakie = 4,
    CS_FakieCruise = 5,
    CS_FinishLine = 6,
    CS_Gate2Base = 7,
    CS_GateAnticipate = 8,
    CS_GateLaunch = 9,
    CS_Jump = 10,
    CS_LandHard = 11,
    CS_LandNormal = 12,
    CS_NaturalAir = 13,
    CS_Prewind = 14,
    CS_Railslide = 15,
    CS_Spin = 16,
    CS_SitAndWait = 17,
    CS_GetupFromSit = 18,
    CS_Wipeout = 19,
    CS_WipeoutRecover = 20,
    CS_LessonWait = 21,
    CS_ResetWait = 22,
};

#endif /* AI_BOARDERSTATE_H */
