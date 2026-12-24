// Descriptive file name (the real one isn't known).
#ifndef AI_COMPUTER_H
#define AI_COMPUTER_H

#include "ai/boarderhandler.h"
#include "replay/recordheader.h"

// Saved immediately after the boarder handler, starting at 0x860.
class cComputerState : public cReplayRecordHeader {
public:
    /* 0x08 */ float mDesiredSpeed;
    /* 0x0C */ float mAccuracy;
    // Descriptive name: The accuracy the difficulty gives, copied to mAccuracy at the start.
    /* 0x10 */ float BaseAccuracy;
    /* 0x14 */ float Unknown874;
    /* 0x18 */ int mGrabID;
    /* 0x1C */ int mIsSpinTrick;
    /* 0x20 */ int Unknown880;
    /* 0x24 */ int mIsNaturalAir;
    /* 0x28 */ float mSpinAxis;
    /* 0x2C */ float mFlipAxis;
    /* 0x30 */ int mTargetID;
    /* 0x34 */ int mWanderTime;
    /* 0x38 */ int mBadHeadingTime;
    /* 0x3C */ short HandlerIndex;
    /* 0x3E */ char Unknown89E[2];
};

class cComputer : public cBoarderHandler, public cComputerState {
public:
    typedef void (cComputer::*CruiseLogic)(tControlCmd*);
    cComputer(const int bucket);
    float calcTurn(const t4vect& target);
    void Init();
    virtual void initAlways();
    virtual void getControlCmd(tControlCmd* cmd);
    // Descriptive name: how skilled the rider is, 1 being the most.
    virtual float getSkill();
    void getCruiseCmd(tControlCmd* cmd);
    void getGateCmd(tControlCmd* cmd);
    void getPrewindCmd(tControlCmd* cmd);
    void getJumpCmd(tControlCmd* cmd);
    void getNaturalAirCmd(tControlCmd* cmd);
    void getWipeoutCmd(tControlCmd* cmd);
    void getRailslideCmd(tControlCmd* cmd);
    void getSpinCmd(tControlCmd* cmd);
    // The handlers of mCruiseLogic (SSX 3 names), in ai/cmpturn.
    void followPathCruise(tControlCmd* cmd);
    void jumpSetupCruise(tControlCmd* cmd);
    void attackTargetCruise(tControlCmd* cmd);
    void avoidTargetCruise(tControlCmd* cmd);
    float calcTilt(const t4vect& target);
    int checkForRail();
    bool checkForTargets(int* value); // whether a rider is near enough to attack (value 1) or to avoid (0)
    bool checkForJumpEvent(float* angle, int* passed, int* left, int* right);
    bool checkForSpeedZone(float* angle, int* passed);
    bool checkForPunching(int* value);
    bool checkForAttack(int index);
    void setupPrewindState(int left, int right);
    int isFarBehind();
    int isFarAhead();
    bool checkForReset();
    float setupWarp();
    void setupCrouch(tControlCmd* cmd);
    void setupRecklessCrouch(tControlCmd* cmd);
    // Descriptive name: every second, picks the lower or higher skill factor by whether the rival is ahead.
    void updateSkill();
    // Descriptive name: sets the rider's two skill factors for the mode, the round and the difficulty.
    void initSkill();
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    virtual void readFromReplayFrame(cBxReplayFrame* data);
    void setCruiseLogic(int index);

    static CruiseLogic mCruiseLogic[];

    /* 0x8A0 */ CruiseLogic CurrentHandler;
};

// Inlined into readFromReplayFrame; the compiler also emits the out-of-line copy at 0x13A5A0.
inline void cComputer::setCruiseLogic(int index)
{
    CurrentHandler = mCruiseLogic[index];
    HandlerIndex = index;
}

#endif /* AI_COMPUTER_H */
