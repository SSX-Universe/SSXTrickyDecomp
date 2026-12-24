// Descriptive file name (the real one isn't known).
#ifndef AI_RIDERSCORE_H
#define AI_RIDERSCORE_H

#include "ai/trickname.h"
#include "replay/recordheader.h"

class cBoarder;
class cBxReplayFrame;

// The rider's crowd and score members. They have a header of their own because ai/ai.h is an interface header: the
// destructors of these two are emitted by the unit that uses them, ai/boarder, after its constructor.

// The prediction of a rider's landing, at 0x57B0 of the rider (its size isn't known, 0x70 bytes reach the next one).
// SSX 3's name: the members and the calls are the same, but Tricky does its startLaunchIntoAir and simStep in one
// function, func_00123B10. Base from the size and marker in its first 8 bytes and its replay functions; retail has no
// type info for this class.
class cAirPredictor : public cReplayRecordHeader {
public:
    cAirPredictor();
    ~cAirPredictor() {}
    // Descriptive name. In line in the rider's constructor (__8cBoarder), which stores through a pointer to this
    // object kept in a register: a direct store to the rider's member doesn't give that.
    void setRider(cBoarder* rider) { Rider = rider; }
    // Descriptive name: a copy, as cBxCamera::updateTargets has in line.
    t3Vector getUnknown10() const { return asVector3(GuessLandPosition); }
    // In line in resolve__14cWipeOutMotion, which reaches the two through a pointer to this object, and the members
    // after them directly.
    float getUnknown08() const { return AirTimeLeft; }
    int getUnknown40() const { return GuessLandSurface; }
    // Descriptive name. Every read of it from outside the class uses this: the audio's three (UpdateCrowdAnticipation,
    // Lift and UpdateJumpFade, which needs it), SayJumpRemark and the rider's update. SSX 3's class has such
    // getters for its air times (getCurrentAirTime, a PSP name).
    float getUnknown44() const { return TotalAirTime; }
    void reset();
    void func_00123B10();
    // Descriptive name: moves the prediction's times on by a frame.
    void updateTimes();
    void land();
    void writeToReplayFrame(cBxReplayFrame* frame);
    void readFromReplayFrame(cBxReplayFrame* frame);

    // Descriptive name: The seconds until he lands: the time of the whole flight less the time flown.
    /* 0x08 */ float AirTimeLeft; // the time until he lands; read by the audio (cBXAudio::GetCrowdTrickLevel)
    /* 0x10 */ t4Vector GuessLandPosition; // where he lands
    /* 0x20 */ t4Vector GuessLandVelocity; // his velocity then; compared with where he faces
    /* 0x30 */ t4Vector GuessLandNormal; // a direction: the rider's normal is this, tipped up (getAirTurn)
    /* 0x40 */ int GuessLandSurface;      // a type
    /* 0x44 */ float TotalAirTime; // the audio reads it at the rider's 0x57F4 (Lift)
    /* 0x48 */ float ApexTime;
    /* 0x4C */ float CurAirTime; // the audio fades the music over it and Unknown50 (UpdateJumpFade)
    // Descriptive name: The seconds until the highest point of the flight, negative after it.
    /* 0x50 */ float ApexTimeLeft;
    /* 0x54 */ char Unknown54[0xC];
    // Descriptive name: The rider whose flight is predicted.
    /* 0x60 */ cBoarder* Rider; // the rider
    /* 0x64 */ char Unknown64[0xC];
};
// What a rider's score events show on the HUD. The type's name and the prefix are SSX 3's, as are LosePoints, EarnPoints,
// EarnRepeatPoints, Frag, Death, TrickName, CheckpointTime, TrickMultiplier, EarnComboPoints and EarnAirTimePoints (the same
// events there, with other numbers). The rest are descriptive names. Nothing raises 14, which the HUD can draw.
enum eHUDFXID {
    kHFX_None = 0,
    kHFX_LosePoints = 1,
    kHFX_EarnPoints = 2,
    kHFX_EarnRepeatPoints = 3,
    kHFX_Frag = 4,
    kHFX_Death = 5,
    kHFX_AwardPoints = 6,
    kHFX_TrickName = 7,
    kHFX_RepeatTrickName = 8,
    kHFX_TimeBonus = 9,
    kHFX_CheckpointLead = 10,
    kHFX_CheckpointTime = 11,
    kHFX_TrickMultiplier = 12,
    kHFX_LapsLeft = 13,
    kHFX_EarnComboPoints = 15,
    kHFX_EarnAirTimePoints = 16,
    kHFX_TrickGoal = 17,
};

// Descriptive name: how many events the HUD shows of a rider's score at a time.
enum { kNumScoreEvents = 12 };

// descriptive name
struct tRiderScoreEvent {
    tRiderScoreEvent() { Type = kHFX_None; }
    int getType() const { return Type; } // descriptive name; as a plain member the HUD's two tests of it are merged
    int getValue() const { return Value; } // descriptive name
    // Descriptive names. In line in addHUDfx, which computes the event's address as for a member's call.
    float getProgress() const { return Time / Duration; }
    void set(int type, int value, int arg, float duration)
    {
        Type = type;
        Value = value;
        Duration = duration;
        Time = 0.0f;
        Unknown10 = arg;
    }

    /* 0x00 */ int Type;
    /* 0x04 */ int Value; // descriptive name: what the HUD shows, mostly points
    /* 0x08 */ float Duration; // descriptive names: the HUD shakes by Time / Duration
    /* 0x0C */ float Time;
    /* 0x10 */ int Unknown10; // points; they pick the colour the HUD draws a landed score in
};

// The counts of a rider's run: the part at 0x74 of cRiderMetrix, cleared in one go.
struct tRiderStats {
    /* 0x00 */ int SpinDegs; // the total of Angle30
    /* 0x04 */ int FlipDegs; // the total of Angle34
    /* 0x08 */ int NumGrabs;
    /* 0x0C */ int NumRails;
    /* 0x10 */ int NumTricksLanded;
    /* 0x14 */ int NumUberTricks;
    /* 0x18 */ int NumResets;
    /* 0x1C */ int NumWipeouts;
    /* 0x20 */ int AwardPoints;
    /* 0x24 */ int Awards500;
    /* 0x28 */ int Awards2000;
    /* 0x2C */ int Awards5000;
    /* 0x30 */ int Unknown30;
    /* 0x34 */ int Unknown34;
    /* 0x38 */ int Unknown38;
    /* 0x3C */ int Unknown3C;
    /* 0x40 */ int Unknown40;
    /* 0x44 */ int Unknown44;
    /* 0x48 */ int NumFrags;
    /* 0x4C */ int NumDeaths;
    /* 0x50 */ float AirTime; // seconds
    /* 0x54 */ float GrabTime;
    // Descriptive name: The seconds spent on rails.
    /* 0x58 */ float RailTime;
    /* 0x5C */ float BiggestAirTime; // the longest of the times added to AirTime
    /* 0x60 */ float BiggestGrabTime;
    // Descriptive name: The longest time on one rail, in seconds.
    /* 0x64 */ float BiggestRailTime;
    // Descriptive name: The sum of the speeds of all frames in km/h, divided by SumTick for the average.
    /* 0x68 */ float SumSpeedKmh;
    /* 0x6C */ float SumTick;
    /* 0x70 */ int BestTrickPoints;
    /* 0x74 */ tTrickNameDef BestTrick; // the trick BestTrickPoints was scored by
    /* 0x7C */ int TotalPoints;
    /* 0x80 */ int Unknown80;
    /* 0x84 */ int TricksAtLevel[6]; // tricks by the level of their points (getScoreColour)
    /* 0x9C */ char Unknown9C[0x20];
};

// Scoring state at rider offset 0x5820. Replay frames store the first 0x24C bytes.
class cRiderMetrix {
public:
    cRiderMetrix();
    ~cRiderMetrix() {}
    float evWipeout(int arg);
    void func_00155CC8();
    // Descriptive name: the bonus for a time in the air, 1000 points for each second from the fourth.
    int getAirTimeBonus(float seconds);
    float evLand(int rail, int arg2, int arg3);
    void removeHUDfx(int type);
    // Descriptive name: whether two tricks are the same for a lesson.
    bool isSameTrick(const tTrickNameDef* a, const tTrickNameDef* b);
    void evFrag();
    float getCurTrickPower();
    int getCurTrickPointsWithMult();
    int getCurTrickPoints();
    // Descriptive name: the name of the trick on show, if there is one, and whether it is a repeat.
    char* getShownTrickName(int* flag);
    // Descriptive name: grades the points of the trick being made from 0, the best, to 5.
    int getTrickGrade();
    void reset();
    void update();
    float evReset();
    void setUnknown24C(cBoarder* rider) { Rider = rider; } // descriptive name
    float evAddPoints(int points);
    // Descriptive name: shows the seconds a time icon gives and counts the icon.
    void addTimeBonus(float arg);
    void writeToReplayFrame(cBxReplayFrame* frame);
    void readFromReplayFrame(cBxReplayFrame* frame);
    void evCollectMultiplier(float arg);
    void func_00155C60(int flag, float value);
    // Descriptive name: shows how many laps are left when it is at least two.
    void showLapsLeft(int value);
    // Descriptive name: adds a speed to the sum and count the average speed comes from.
    void addSpeed(float value);
    void evSpin(int angle);
    void evFlip(int angle);
    void evGrabHold(int type);
    // Descriptive name: picks the power a held grab earns each tick, by its animation.
    void setGrabPower(int type);
    void evReleaseGrab(int type, float value);
    float evLateSpin(int type);
    float evTakeoff(int arg1, int rail, int arg3, int arg4);
    void func_00156898();
    // Descriptive name: how many tricks in a row these points stand for.
    int getComboCount(int points);
    // Descriptive name: the HUD's loops keep the address of the scoring state, as an inline accessor makes them do.
    const tRiderScoreEvent& getEvent(int index) const { return Events[index]; }
    // Descriptive name: the points for this many tricks in a row.
    int getComboPoints(int count);
    void resetCurTrick();
    // Descriptive name: the angle rounded to the nearest half turn.
    int roundToHalfTurn(int angle);
    void addTrick(const tTrickNameDef* trick, int arg);
    int addToHistory(const tTrickNameDef* trick);
    int buildTrickName(tTrickNameDef* trick, int arg2, int type, int arg4);
    int func_00157C50();
    // Descriptive name: the name of the last trick.
    const char* getTrickName();
    // Descriptive name: checks the trick against the lesson's, or against the rider's list of tricks to do.
    void checkTrickGoals(const tTrickNameDef* trick);
    void addGrab(int type);
    void addHUDfx(int type, int value, int arg, float duration);

    /* 0x000 */ int StateSize;
    /* 0x004 */ int StateMarker;
    /* 0x008 */ int Unknown08;
    /* 0x00C */ bool Unknown0C;
    /* 0x010 */ int InitTrickIsFakie;
    /* 0x014 */ int Unknown14;
    /* 0x018 */ int Unknown18;
    /* 0x01C */ int Unknown1C;
    /* 0x020 */ int InitTrickRailslideMode;
    /* 0x024 */ float Score;
    /* 0x028 */ float Multiplier;
    /* 0x02C */ float CurGrabPowerPerTick;
    /* 0x030 */ int Angle30;
    /* 0x034 */ int Angle34;
    // Descriptive name: The frames the current grab has been held, -1 for none.
    /* 0x038 */ int CurGrabHoldTicks;
    // Descriptive name: The frames spent on the current rail, -1 off a rail.
    /* 0x03C */ int CurTrickRailTicks;
    /* 0x040 */ int Unknown40;
    // Descriptive name: The frames spent in the air in the current trick, -1 on the ground.
    /* 0x044 */ int CurTrickAirTicks;
    /* 0x048 */ int Best48;
    /* 0x04C */ int Best4C;
    /* 0x050 */ float CurTrickTotalGrabHoldSec;
    /* 0x054 */ float CurTrickMaxGrabHoldSec;
    /* 0x058 */ int CurTrickNumGrabs;
    /* 0x05C */ int CurTrickNumUbers;
    /* 0x060 */ int CurTrickGrabList[3];
    // Descriptive name: The last trick named.
    /* 0x06C */ tTrickNameDef LastTrick; // the last trick named
    /* 0x074 */ tRiderStats Totals;
    // Descriptive name: The last five tricks.
    /* 0x130 */ tTrickNameDef RecentTricks[5]; // the last tricks
    // Descriptive name: Which of the recent tricks is replaced next.
    /* 0x158 */ int NextRecentTrick; // the next of them to replace
    /* 0x15C */ tRiderScoreEvent Events[kNumScoreEvents];
    // Descriptive name: The rider whose score it keeps.
    /* 0x24C */ cBoarder* Rider; // the rider
    // Descriptive name: The name of the last trick.
    /* 0x250 */ char LastTrickName[0x70]; // the name of the last trick
};

#endif /* AI_RIDERSCORE_H */
