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
    void setRider(cBoarder* rider) { Unknown60 = rider; }
    // Descriptive name: a copy, as cBxCamera::updateTargets has in line.
    t3Vector getUnknown10() const { return asVector3(Unknown10); }
    // In line in resolve__14cWipeOutMotion, which reaches the two through a pointer to this object, and the members
    // after them directly.
    float getUnknown08() const { return Unknown08; }
    int getUnknown40() const { return Unknown40; }
    // Descriptive name. Every read of it from outside the class uses this: the audio's three (func_00215370, func_002174F8
    // and func_0021B828, which needs it), func_00235170 and the rider's update. SSX 3's class has such getters for its
    // air times (getCurrentAirTime, a PSP name).
    float getUnknown44() const { return Unknown44; }
    void reset();
    void func_00123B10();
    // Descriptive name: moves the prediction's times on by a frame.
    void updateTimes();
    void land();
    void writeToReplayFrame(cBxReplayFrame* frame);
    void readFromReplayFrame(cBxReplayFrame* frame);

    /* 0x08 */ float Unknown08; // the time until he lands; read by the audio (cBXAudio::GetCrowdTrickLevel)
    /* 0x10 */ t4Vector Unknown10; // where he lands
    /* 0x20 */ t4Vector Unknown20; // his velocity then; compared with where he faces
    /* 0x30 */ t4Vector Unknown30; // a direction: the rider's normal is this, tipped up (getAirTurn)
    /* 0x40 */ int Unknown40;      // a type
    /* 0x44 */ float Unknown44; // the audio reads it at the rider's 0x57F4 (func_002174F8)
    /* 0x48 */ float Unknown48;
    /* 0x4C */ float Unknown4C; // the audio fades the music over it and Unknown50 (func_0021B828)
    /* 0x50 */ float Unknown50;
    /* 0x54 */ char Unknown54[0xC];
    /* 0x60 */ cBoarder* Unknown60; // the rider
    /* 0x64 */ char Unknown64[0xC];
};
// descriptive name
struct tRiderScoreEvent {
    tRiderScoreEvent() { Type = 0; }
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

// The counts of a rider's run (unnamed): the part at 0x74 of cAIUnknown5820, cleared in one go.
struct tAIUnknown5894 {
    /* 0x00 */ int Unknown00; // the total of Angle30
    /* 0x04 */ int Unknown04; // the total of Angle34
    /* 0x08 */ int Unknown08;
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ int Unknown10;
    /* 0x14 */ int Unknown14;
    /* 0x18 */ int Unknown18;
    /* 0x1C */ int Unknown1C;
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
    /* 0x48 */ int Unknown48;
    /* 0x4C */ int Unknown4C;
    /* 0x50 */ float Unknown50; // seconds
    /* 0x54 */ float Unknown54;
    /* 0x58 */ float Unknown58;
    /* 0x5C */ float Unknown5C; // the longest of the times added to Unknown50
    /* 0x60 */ float Unknown60;
    /* 0x64 */ float Unknown64;
    /* 0x68 */ float Unknown68;
    /* 0x6C */ float Unknown6C;
    /* 0x70 */ int Unknown70;
    /* 0x74 */ tTrickNameDef Unknown74; // the trick Unknown70 was scored by
    /* 0x7C */ int Unknown7C;
    /* 0x80 */ int Unknown80;
    /* 0x84 */ int Unknown84[6]; // tricks by the level of their points (func_0019E7A0)
    /* 0x9C */ char Unknown9C[0x20];
};

// Scoring state at rider offset 0x5820. Replay frames store the first 0x24C bytes.
class cAIUnknown5820 {
public:
    cAIUnknown5820();
    ~cAIUnknown5820() {}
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
    /* 0x010 */ int Unknown10;
    /* 0x014 */ int Unknown14;
    /* 0x018 */ int Unknown18;
    /* 0x01C */ int Unknown1C;
    /* 0x020 */ int Unknown20;
    /* 0x024 */ float Score;
    /* 0x028 */ float Multiplier;
    /* 0x02C */ float Unknown2C;
    /* 0x030 */ int Angle30;
    /* 0x034 */ int Angle34;
    /* 0x038 */ int Unknown38;
    /* 0x03C */ int Unknown3C;
    /* 0x040 */ int Unknown40;
    /* 0x044 */ int Unknown44;
    /* 0x048 */ int Best48;
    /* 0x04C */ int Best4C;
    /* 0x050 */ float Unknown50;
    /* 0x054 */ float Unknown54;
    /* 0x058 */ int Unknown58;
    /* 0x05C */ int Unknown5C;
    /* 0x060 */ int Unknown60[3];
    // Descriptive name: The last trick named.
    /* 0x06C */ tTrickNameDef LastTrick; // the last trick named
    /* 0x074 */ tAIUnknown5894 Unknown74;
    // Descriptive name: The last five tricks.
    /* 0x130 */ tTrickNameDef RecentTricks[5]; // the last tricks
    // Descriptive name: Which of the recent tricks is replaced next.
    /* 0x158 */ int NextRecentTrick; // the next of them to replace
    /* 0x15C */ tRiderScoreEvent Events[12];
    // Descriptive name: The rider whose score it keeps.
    /* 0x24C */ cBoarder* Rider; // the rider
    // Descriptive name: The name of the last trick.
    /* 0x250 */ char LastTrickName[0x70]; // the name of the last trick
};

#endif /* AI_RIDERSCORE_H */
