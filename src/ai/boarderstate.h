#ifndef AI_BOARDERSTATE_H
#define AI_BOARDERSTATE_H

#include "_Unknown/tu_00257DC0.h"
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

// Who steers a rider: the computer (cComputer sets 0) or a player (cPlayer sets 1). That it's an enum is
// inferred from cComputer::Init, whose stores come in another order with an int (96.3%).
// Which way a rider is on a rail: 1 to 4 by the angle to it (checkRailBoardCollisions), 0 when he isn't on one. An enum, as retail's
// order of loads and stores in updateLean needs a type of its own; with an int it is 97.5%.
// Descriptive name: Which way a rider is on a rail.
enum tRailslideKind { tUnknown1DC_0, tUnknown1DC_1, tUnknown1DC_2, tUnknown1DC_3, tUnknown1DC_4 };

enum tUnknown41C { tUnknown41C_0, tUnknown41C_1 };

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
// How hard the rider's last contact with another was (descriptive names). An enum: retail reads ints past its stores.
enum tContactStrength {
    kContactLight = 0,
    kContactMedium = 1,
    kContactHard = 2
};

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

// The rider's second base (RTTI name "13cBoarderState", type-info function 0x123278), the object at 0x10 of the
// rider (the state constructor 0x122F10 and the rider's own code reach its members as this+0x10+offset). Its
// RTTI base is cReplayRecordHeader (size 0x450 and marker 0xDEADBEF8 when written). 0x460 bytes: the rider's own
// members start at 0x470. The members keep the names of their offset in the rider (the offset
// comment is the one in the state), as the units that read them through a cBoarder do.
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

class cBoarderState : public cReplayRecordHeader {
public:
    // No constructor is declared: retail's cBoarder constructor calls the compiler's own instead of having it in line.
    // Descriptive name: The density of the snow that falls around the rider.
    /* 0x008 */ float SnowDensity; // the density of the snow falling around the rider
    /* 0x00C */ float BoostPowerBar;
    /* 0x010 */ int Unknown20;
    /* 0x014 */ float UberStateSec;
    /* 0x018 */ int Unknown28;
    // Descriptive name: The tick a good reaction was scheduled at, -1 for none.
    /* 0x01C */ int GoodReactionTick;
    // Descriptive name: The tick a bad reaction was scheduled at, -1 for none.
    /* 0x020 */ int BadReactionTick;
    /* 0x024 */ float Unknown34;
    /* 0x028 */ int ViewIndex;
    /* 0x02C */ int Unknown3C;
    /* 0x030 */ tOpponentInfo Slots[6];
    /* 0x0F0 */ int Unknown100;
    /* 0x0F4 */ float LoCheckOffset; // cComputer compares how far another rider is ahead with it
    /* 0x0F8 */ float HiCheckOffset; // the same, the upper one of the two
    /* 0x0FC */ int PrevRanking; // the RaceRanking the audio was last told
    /* 0x100 */ int RaceRanking;
    // Descriptive name: The laps he still has to ride, 0 on a course without laps.
    /* 0x104 */ int LapsLeft;
    /* 0x108 */ bool PissedOff; // whether he is angry (startAnger)
    // Descriptive name: The tick his anger at another rider last started or was renewed.
    /* 0x10C */ int AngerStartTick;
    /* 0x110 */ int PissedAIIndex; // the slot in use
    /* 0x114 */ tContactStrength PissedOffType;
    /* 0x118 */ bool Unknown128;
    /* 0x11C */ float TimeWarp;
    /* 0x120 */ float BoostWarp;
    /* 0x124 */ float SpeedBoostSec;
    /* 0x128 */ float Unknown138;
    /* 0x12C */ int Unknown13C;
    // Descriptive name: The rider's position.
    /* 0x130 */ t4Vector Position; // 16-byte aligned: the state starts at 0x10 of the rider, not at 4
    /* 0x140 */ t4Vector Velocity;
    /* 0x150 */ float DigForce; // read by the audio (GetDigForce)
    /* 0x154 */ float Unknown164;
    /* 0x158 */ float Unknown168;
    // Descriptive name: The cell of the course's grid he is in.
    /* 0x15C */ int GridCell;
    // Descriptive name: The quaternion that turns the rider, from which the three axes are made.
    /* 0x160 */ tquat Rotation; // the rotation
    // Descriptive name: The rider's forward axis, the rotation applied to the y axis.
    /* 0x170 */ t4Vector Forward;
    // Descriptive name: The rider's side axis, the rotation applied to the x axis.
    /* 0x180 */ t4Vector Side;
    // Descriptive name: The rider's up axis, the rotation applied to the z axis.
    /* 0x190 */ t4Vector Up;
    // Descriptive name: The angle of the rider's forward direction in the ground plane, in radians.
    /* 0x1A0 */ float Heading; // the angle of Forward in the ground plane; passed to cBoarder::putAt
    /* 0x1A4 */ bool IsRidingFakie;
    /* 0x1A8 */ bool IsGoofyStance;
    /* 0x1AC */ float SnowOffset;
    /* 0x1B0 */ float KneeOffset;
    /* 0x1B4 */ float TerminalVelocity; // the fastest the rider may go now
    /* 0x1B8 */ float Unknown1C8;
    /* 0x1BC */ float ChatterMag; // how far the board chatters (SSX 3's ChatterMag)
    // Descriptive name: The spin's angle, in radians.
    /* 0x1C0 */ float SpinAngle; // the spin's angle, in radians
    // Descriptive name: The flip's angle, in radians.
    /* 0x1C4 */ float FlipAngle; // the flip's
    // Descriptive name: How far the rider leans, in radians.
    /* 0x1C8 */ float LeanAngle; // how far the rider leans, in radians
    /* 0x1CC */ tRailslideKind RailslideMode;
    /* 0x1D0 */ float Unknown1E0; // the direction func_00127918 was given
    /* 0x1D4 */ int Unknown1E4;
    /* 0x1D8 */ int Unknown1E8;
    /* 0x1DC */ int Unknown1EC;
    /* 0x1E0 */ tBoarderValue Unknown1F0;
    /* 0x1EC */ tBoarderValue Brake;
    /* 0x1F8 */ tBoarderValue Crouch;
    /* 0x204 */ tBoarderValue Lean; // X is scaled by 127 for audio (GetLeanAmount)
    /* 0x210 */ tBoarderValue Unknown220;
    /* 0x21C */ tBoarderValue Unknown22C;
    /* 0x228 */ tBoarderValue Unknown238;
    /* 0x234 */ tBoarderValue Unknown244;
    /* 0x240 */ tBoarderValue Unknown250;
    /* 0x24C */ tBoarderValue Unknown25C;
    /* 0x258 */ tBoarderValue AnimLean;
    /* 0x264 */ float Unknown274; // what Unknown27C goes to
    /* 0x268 */ float Unknown278; // what Unknown280 goes to
    /* 0x26C */ float Unknown27C;
    /* 0x270 */ float Unknown280;
    /* 0x274 */ tBoarderValue Unknown284;
    /* 0x280 */ int SurfaceType; // the rider's surface type (cBXAudio::Surface)
    /* 0x284 */ float PowderDepth1G;
    /* 0x288 */ float PowderDepth3G;
    /* 0x28C */ int Unknown29C;
    /* 0x290 */ t4Vector GroundNormal;
    /* 0x2A0 */ t4Vector Unknown2B0;
    /* 0x2B0 */ t4Vector DampGroundNormal;
    /* 0x2C0 */ t4Vector SurfacePos;
    // Descriptive name: The hit type the line under the board returned last.
    /* 0x2D0 */ eHitType HitType;
    /* 0x2D4 */ float NormalDivergence;
    /* 0x2D8 */ char Unknown2E8[8];
    /* 0x2E0 */ t4Vector LastImpactNormal;
    /* 0x2F0 */ float AirBounceyFactor;
    /* 0x2F4 */ int Unknown304;
    /* 0x2F8 */ float Unknown308;
    /* 0x2FC */ float Unknown30C;
    /* 0x300 */ int Unknown310;
    /* 0x304 */ char Unknown314[0xC];
    /* 0x310 */ t4Vector SlipDir; // dotted with Unknown150 by the audio (GetSlipSpeed)
    /* 0x320 */ t4Vector DigDir;
    /* 0x330 */ float PrevPathParam;
    /* 0x334 */ float PathParam;
    /* 0x338 */ float PathDistXY; // how far Unknown140 is from the AI path
    /* 0x33C */ char Unknown34C[4];
    /* 0x340 */ t4Vector PathPos; // the nearest point on the AI path
    /* 0x350 */ t4Vector IntersectPos;
    /* 0x360 */ float PathHeading; // the direction from Unknown350 to Unknown360
    /* 0x364 */ float DistanceLeft;
    /* 0x368 */ float MinDistanceLeft; // the lowest Unknown374 so far
    /* 0x36C */ float Unknown37C;
    /* 0x370 */ float TotalPathDistance;
    // Descriptive name: The path event types he was in on the frame before, one bit each.
    /* 0x374 */ int PrevEventMask; // a mask of the event types the rider is in
    // Descriptive name: The path event types he is in, one bit each, filled by getEventsInRange.
    /* 0x378 */ int EventMask; // the mask cPath::getEventsInRange fills
    /* 0x37C */ char Unknown38C[4];
    /* 0x380 */ tPathIntersectInfo AIPathIntersect; // on the AI path
    /* 0x3A0 */ tPathIntersectInfo TrackPathIntersect; // on the event path
    /* 0x3C0 */ t3Matrix Unknown3D0; // two bones of the rider relative to the first one of 0x4498
    /* 0x3E4 */ t3Matrix Unknown3F4;
    // Descriptive name: The race time at the finish in hundredths of a second, negative until he has finished.
    /* 0x408 */ int FinishTime;
    /* 0x40C */ tUnknown41C Unknown41C; // who steers the rider
    // Descriptive name: The kind of board he rides, taken from his roster entry.
    /* 0x410 */ tBoardKind BoardKind;
    // Descriptive name. Retail has it in line in updateLean: with the member read in place that is 97.8%.
    tBoardKind getUnknown420() const { return BoardKind; }
    /* 0x414 */ eMotionState MotionState; // the evidence for the enum is cComputer::checkForReset (0x139C20-0x139C30)
    /* 0x418 */ eControlState ControlState;
    // Descriptive name. An inline, as retail compares MotionState with two numbers one after the other
    // (update), which GCC makes a range test for the member itself.
    int getUnknown424() const { return MotionState; }
    // Descriptive name: The cell of the course's grid he was in before.
    /* 0x41C */ int PrevGridCell;
    /* 0x420 */ tGridCell Unknown430;
    /* 0x438 */ float Unknown448;
    // Descriptive name: The alpha the black fade over his view is drawn with.
    /* 0x43C */ float FadeAlpha; // the alpha cBlackFadeOverlay draws with
    /* 0x440 */ t3Vector Unknown450;
    /* 0x44C */ char Unknown45C[4];
    /* 0x450 */ int AIIndex;
    // Descriptive name: The rider's entry in the race's roster.
    /* 0x454 */ tRosterEntry* Entry;
    /* 0x458 */ char Unknown468[8];
};

#endif /* AI_BOARDERSTATE_H */
