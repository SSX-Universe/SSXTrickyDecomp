// Descriptive file name. The saved states of the rider's motions and controls, apart from ai/boarderhandler.h: in retail's files
// that have all of them, their type names come from the first declarations, before cBoarderCache's (replay/replay, main/gamedata).
#ifndef AI_MOTIONSTATES_H
#define AI_MOTIONSTATES_H

#include "math/vector.h"
#include "replay/recordheader.h"

// The saved states. Each derives from cReplayRecordHeader (their type info).
class cAirMotionState : public cReplayRecordHeader {
public:
    /* 0x08 */ char Unknown08[0x18];
};

class cGroundMotionState : public cReplayRecordHeader {
public:
    /* 0x08 */ float Unknown08; // where the board's chatter is, in radians (SSX 3's ChatterTime)
};

class cRailSlideMotionState : public cReplayRecordHeader {
public:
    /* 0x08 */ float Unknown08; // how far the rider leans on the rail, in degrees or radians (SSX 3's RailLeanAngle)
    /* 0x0C */ float Unknown0C; // the time on the rail in seconds (SSX 3's RailTime)
};

// How a wipe-out starts (unnamed).
// It is SSX 3's tCollideInfo (position, direction, reflection and speed of a hit).
struct tAIUnknownWipeOut {
    /* 0x00 */ t4Vector Unknown00;
    /* 0x10 */ t4Vector Unknown10;
    /* 0x20 */ t4Vector Velocity;
    /* 0x30 */ float Unknown30;
};

class cWipeoutMotionState : public cReplayRecordHeader {
public:
    /* 0x08 */ float Unknown08; // over 0.1 the slide sound is silent
    /* 0x0C */ float Unknown0C;
    /* 0x10 */ float Unknown10;
    /* 0x14 */ float Unknown14;
    /* 0x18 */ float Unknown18;
    /* 0x20 */ tAIUnknownWipeOut WipeOut;
};

class cWipeOutRecoverMotionState : public cReplayRecordHeader {
public:
    /* 0x08 */ int Unknown08;
};

class cBumpControlState : public cReplayRecordHeader {
public:
    /* 0x08 */ float Unknown08; // the spin a hard bump gives him
    /* 0x0C */ float Unknown0C; // the angle turned so far
};

class cCruiseControlState : public cReplayRecordHeader {
public:
    /* 0x08 */ float Unknown08; // the seconds since lookBehind last had something to do
    /* 0x0C */ float Unknown0C; // the same for func_00103660
    /* 0x10 */ int Unknown10;
};

// Descriptive names: what a rider does after the finish line.
enum tFinishStep {
    kFinishStep_Brake,
    kFinishStep_Stop, // comes to rest
    kFinishStep_Stand, // stands up from the ride
    kFinishStep_React, // is glad or angry about the result
    kFinishStep_Done
};

class cFinishLineControlState : public cReplayRecordHeader {
public:
    /* 0x08 */ int FinishStep; // descriptive name; a tFinishStep
    /* 0x0C */ int Unknown0C; // the frames since
};

class cResetWaitControlState : public cReplayRecordHeader {
public:
    /* 0x08 */ float Unknown08; // the seconds waited
    /* 0x0C */ float Unknown0C;
    /* 0x10 */ float Unknown10;
    /* 0x14 */ int Unknown14;
};

class cLessonWaitControlState : public cReplayRecordHeader {
public:
    /* 0x08 */ int Unknown08;
};

class cGateAnticipateControlState : public cReplayRecordHeader {
public:
    // SSX 3's names (its cGateControlState).
    /* 0x08 */ float HeldAtExtremeSec;
    /* 0x0C */ float CurThrustMin;
    /* 0x10 */ float CurThrustMax;
};

class cLandNormalControlState : public cReplayRecordHeader {
public:
    /* 0x08 */ float Unknown08;
};

class cNaturalAirControlState : public cReplayRecordHeader {
public:
    /* 0x08 */ float Unknown08; // the rider's Unknown214 when the control began
};

class cPrewindControlState : public cReplayRecordHeader {
public:
    /* 0x08 */ int Unknown08;
};

// Descriptive names: the slide a turn on a rail ends in (eRailslideMode has the same in another order).
enum tRailTurn { kRailTurn_None, kRailTurn_ToBS, kRailTurn_ToFS, kRailTurn_ToRiding, kRailTurn_ToFakie };

class cRailSlideControlState : public cReplayRecordHeader {
public:
    /* 0x08 */ int RailTurn; // descriptive name; a tRailTurn
    /* 0x0C */ int Unknown0C; // the angle turned so far, in degrees
    /* 0x10 */ int Unknown10;
};

// Descriptive names: the steps of a spin in the air.
enum tSpinStep {
    kSpinStep_Start, // until the cycle animation or a tweak runs
    kSpinStep_Cycle,
    kSpinStep_Settle // nothing is held: the turn slows down to a clean angle
};

class cSpinControlState : public cReplayRecordHeader {
public:
    /* 0x08 */ int SpinStep; // descriptive name; a tSpinStep
    /* 0x0C */ float Unknown0C;
    /* 0x10 */ float Unknown10;
    /* 0x14 */ float Unknown14;
    /* 0x18 */ float Unknown18;
    /* 0x1C */ float Unknown1C;
    /* 0x20 */ float Unknown20;
    /* 0x24 */ float Unknown24;
    /* 0x28 */ float Unknown28;
    /* 0x2C */ float Unknown76C; // how fast he turns, in radians a second; its handler offset, as the rider has an Unknown2C
    /* 0x30 */ float Unknown770; // how fast he flips; its handler offset
    /* 0x34 */ float Unknown34; // the angle about Unknown40 (getAirTurn)
    /* 0x38 */ char Unknown38[8];
    /* 0x40 */ t4Vector Unknown40;
    /* 0x50 */ float Unknown50;
    /* 0x54 */ float Unknown54;
    /* 0x58 */ bool Unknown58;
    /* 0x5C */ int Unknown5C;
    /* 0x60 */ int Unknown60;
    /* 0x64 */ int Unknown64;
    /* 0x68 */ char Unknown68[8];
};

#endif /* AI_MOTIONSTATES_H */
