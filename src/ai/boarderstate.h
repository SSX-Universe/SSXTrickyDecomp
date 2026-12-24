#ifndef AI_BOARDERSTATE_H
#define AI_BOARDERSTATE_H

#include "_Unknown/tu_00257DC0.h"
#include "replay/recordheader.h"
#include "math/eamath.h"
#include "math/matrix3.h"
#include "main/gamedata.h"
#include "math/quat.h"
#include "math/vector.h"

// Where a search along a path ended (cPath::func_00197478), unnamed. Size 0x20.
struct tAIUnknown390 {
    /* 0x00 */ t4vect Unknown00;
    /* 0x10 */ float Unknown10;
    /* 0x14 */ int Unknown14; // the segment, -1 to search the whole path
    /* 0x18 */ char Unknown18[8];
};

// Who steers a rider (unnamed): the computer (cComputer sets 0) or a player (cPlayer sets 1). That it's an enum is
// inferred from cComputer::Init, whose stores come in another order with an int (96.3%).
// Which way a rider is on a rail: 1 to 4 by the angle to it (checkRailBoardCollisions), 0 when he isn't on one. An enum, as retail's
// order of loads and stores in func_00161118 needs a type of its own; with an int it is 97.5%.
enum tUnknown1DC { tUnknown1DC_0, tUnknown1DC_1, tUnknown1DC_2, tUnknown1DC_3, tUnknown1DC_4 };

enum tUnknown41C { tUnknown41C_0, tUnknown41C_1 };

// What a rider keeps about each of the others: how far away he is and in which direction, and the counts between the two.
// Size 0x20.
class tAIUnknownSlot {
public:
    /* 0x00 */ float XYDist; // the distance to the other rider in the ground plane (function 0x115A80)
    /* 0x04 */ float Theta; // the direction to him
    /* 0x08 */ int Unknown08;
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ signed char Unknown10;
    /* 0x11 */ signed char Unknown11;
    /* 0x12 */ signed char Unknown12;
    /* 0x13 */ signed char Unknown13;
    /* 0x14 */ signed char Unknown14;
    /* 0x15 */ unsigned char Unknown15;
    /* 0x16 */ unsigned short Unknown16;
    /* 0x18 */ unsigned short Unknown18;
    /* 0x1A */ unsigned short Unknown1A;
    /* 0x1C */ int Unknown1C;
};

// What the rider keeps at 0x430 (unnamed, 0x18 bytes): three halfwords and the object the game finds from them
// (getGroupPatch, in the table gCourseData), which the replay reader looks up again when it restores the rider.
class tAIUnknownCell {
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
    /* 0x008 */ float Unknown18; // the time the rider was reset
    /* 0x00C */ float Unknown1C;
    /* 0x010 */ int Unknown20;
    /* 0x014 */ float Unknown24;
    /* 0x018 */ int Unknown28;
    /* 0x01C */ int Unknown2C;
    /* 0x020 */ int Unknown30;
    /* 0x024 */ float Unknown34;
    /* 0x028 */ int Unknown38;
    /* 0x02C */ int Unknown3C;
    /* 0x030 */ tAIUnknownSlot Slots[6];
    /* 0x0F0 */ int Unknown100;
    /* 0x0F4 */ float Unknown104; // cComputer compares how far another rider is ahead with it
    /* 0x0F8 */ float Unknown108; // the same, the upper one of the two
    /* 0x0FC */ int Unknown10C; // the Unknown110 the audio was last told
    /* 0x100 */ int Unknown110;
    /* 0x104 */ int Unknown114;
    /* 0x108 */ bool Unknown118; // whether he is angry (startAnger)
    /* 0x10C */ int Unknown11C;
    /* 0x110 */ int Unknown120; // the slot in use
    /* 0x114 */ tContactStrength Unknown124;
    /* 0x118 */ bool Unknown128;
    /* 0x11C */ float Unknown12C;
    /* 0x120 */ float Unknown130;
    /* 0x124 */ float SpeedBoostSec;
    /* 0x128 */ float Unknown138;
    /* 0x12C */ int Unknown13C;
    // Descriptive name: The rider's position.
    /* 0x130 */ t4Vector Position; // 16-byte aligned: the state starts at 0x10 of the rider, not at 4
    /* 0x140 */ t4Vector Velocity;
    /* 0x150 */ float DigForce; // read by the audio (func_0021A6F0)
    /* 0x154 */ float Unknown164;
    /* 0x158 */ float Unknown168;
    /* 0x15C */ int Unknown16C;
    /* 0x160 */ tquat Unknown170; // the rotation
    /* 0x170 */ t4Vector Unknown180;
    /* 0x180 */ t4Vector Unknown190;
    /* 0x190 */ t4Vector Unknown1A0;
    /* 0x1A0 */ float Unknown1B0; // the angle of Unknown180 in the ground plane; passed to cBoarder::putAt
    /* 0x1A4 */ bool Unknown1B4;
    /* 0x1A8 */ bool Unknown1B8;
    /* 0x1AC */ float SnowOffset;
    /* 0x1B0 */ float Unknown1C0;
    /* 0x1B4 */ float Unknown1C4; // the fastest the rider may go now
    /* 0x1B8 */ float Unknown1C8;
    /* 0x1BC */ float Unknown1CC; // how far the board chatters (SSX 3's ChatterMag)
    // Descriptive name: The spin's angle, in radians.
    /* 0x1C0 */ float SpinAngle; // the spin's angle, in radians
    // Descriptive name: The flip's angle, in radians.
    /* 0x1C4 */ float FlipAngle; // the flip's
    // Descriptive name: How far the rider leans, in radians.
    /* 0x1C8 */ float LeanAngle; // how far the rider leans, in radians
    /* 0x1CC */ tUnknown1DC Unknown1DC;
    /* 0x1D0 */ float Unknown1E0; // the direction func_00127918 was given
    /* 0x1D4 */ int Unknown1E4;
    /* 0x1D8 */ int Unknown1E8;
    /* 0x1DC */ int Unknown1EC;
    /* 0x1E0 */ tBoarderValue Unknown1F0;
    /* 0x1EC */ tBoarderValue Brake;
    /* 0x1F8 */ tBoarderValue Unknown208;
    /* 0x204 */ tBoarderValue Lean; // X is scaled by 127 for audio (func_0021A710)
    /* 0x210 */ tBoarderValue Unknown220;
    /* 0x21C */ tBoarderValue Unknown22C;
    /* 0x228 */ tBoarderValue Unknown238;
    /* 0x234 */ tBoarderValue Unknown244;
    /* 0x240 */ tBoarderValue Unknown250;
    /* 0x24C */ tBoarderValue Unknown25C;
    /* 0x258 */ tBoarderValue Unknown268;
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
    /* 0x2B0 */ t4Vector Unknown2C0;
    /* 0x2C0 */ t4Vector Unknown2D0;
    /* 0x2D0 */ tUnknown2E0 Unknown2E0;
    /* 0x2D4 */ float Unknown2E4;
    /* 0x2D8 */ char Unknown2E8[8];
    /* 0x2E0 */ t4Vector Unknown2F0;
    /* 0x2F0 */ float Unknown300;
    /* 0x2F4 */ int Unknown304;
    /* 0x2F8 */ float Unknown308;
    /* 0x2FC */ float Unknown30C;
    /* 0x300 */ int Unknown310;
    /* 0x304 */ char Unknown314[0xC];
    /* 0x310 */ t4Vector SlipDir; // dotted with Unknown150 by the audio (func_0021A6A8)
    /* 0x320 */ t4Vector DigDir;
    /* 0x330 */ float Unknown340;
    /* 0x334 */ float PathParam;
    /* 0x338 */ float PathDistXY; // how far Unknown140 is from the AI path
    /* 0x33C */ char Unknown34C[4];
    /* 0x340 */ t4Vector PathPos; // the nearest point on the AI path
    /* 0x350 */ t4Vector IntersectPos;
    /* 0x360 */ float PathHeading; // the direction from Unknown350 to Unknown360
    /* 0x364 */ float DistanceLeft;
    /* 0x368 */ float MinDistanceLeft; // the lowest Unknown374 so far
    /* 0x36C */ float Unknown37C;
    /* 0x370 */ float Unknown380;
    /* 0x374 */ int Unknown384; // a mask of the event types the rider is in
    /* 0x378 */ int Unknown388; // the mask cPath::getEventsInRange fills
    /* 0x37C */ char Unknown38C[4];
    /* 0x380 */ tAIUnknown390 Unknown390; // on the AI path
    /* 0x3A0 */ tAIUnknown390 Unknown3B0; // on the event path
    /* 0x3C0 */ t3Matrix Unknown3D0; // two bones of the rider relative to the first one of 0x4498
    /* 0x3E4 */ t3Matrix Unknown3F4;
    /* 0x408 */ int Unknown418;
    /* 0x40C */ tUnknown41C Unknown41C; // who steers the rider
    /* 0x410 */ tBoardKind Unknown420;
    // Descriptive name. Retail has it in line in func_00161118: with the member read in place that is 97.8%.
    tBoardKind getUnknown420() const { return Unknown420; }
    /* 0x414 */ eMotionState Unknown424; // the evidence for the enum is cComputer::checkForReset (0x139C20-0x139C30)
    /* 0x418 */ eControlState Unknown428;
    // Descriptive name. An inline, as retail compares Unknown424 with two numbers one after the other
    // (update), which GCC makes a range test for the member itself.
    int getUnknown424() const { return Unknown424; }
    /* 0x41C */ int Unknown42C;
    /* 0x420 */ tAIUnknownCell Unknown430;
    /* 0x438 */ float Unknown448;
    /* 0x43C */ float Unknown44C; // the alpha cBlackFadeOverlay draws with
    /* 0x440 */ t3Vector Unknown450;
    /* 0x44C */ char Unknown45C[4];
    /* 0x450 */ int Unknown460;
    /* 0x454 */ tAIUnknownEntry* Unknown464;
    /* 0x458 */ char Unknown468[8];
};

#endif /* AI_BOARDERSTATE_H */
