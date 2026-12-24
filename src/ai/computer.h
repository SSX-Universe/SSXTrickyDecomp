// Descriptive file name (the real one isn't known).
#ifndef AI_COMPUTER_H
#define AI_COMPUTER_H

#include "ai/boarderhandler.h"
#include "ai/ai.h"
#include "replay/recordheader.h"

// The input word a computer rider makes each frame, in place of the pad's. Each handler fills it in its own way.
union tComputerInput {
    // Descriptive name: which side to hit a rider on. An inline setter, inferred: getCruiseCmd has it in line, and
    // with the field assigned there directly it drops to 95.65%.
    void setAttack(unsigned int side) { Ground.Unknown23 = side; }

    struct {
        unsigned int Unknown0 : 1;
        unsigned int Unknown1 : 6;
        unsigned int Unknown7 : 6;
        unsigned int Unknown13 : 10;
        unsigned int Unknown23 : 2;
        unsigned int Unknown25 : 7;
    } Ground;
    struct {
        unsigned int Unknown0 : 1;
        unsigned int Unknown1 : 1;
        unsigned int Unknown2 : 1;
        unsigned int Unknown3 : 1;
        unsigned int Unknown4 : 1;
        int Unknown5 : 6;
        int Unknown11 : 6;
        int Unknown17 : 6;
        unsigned int Unknown23 : 9;
    } Air;
    struct {
        int Unknown0 : 6;
        unsigned int Unknown6 : 26;
    } Rail;
    struct {
        unsigned int Unknown0 : 8;
        int Unknown8 : 6;
        unsigned int Unknown14 : 18;
    } Sit;
    struct {
        unsigned int Unknown0 : 8;
        unsigned int Unknown8 : 4;
        int Unknown12 : 2;
        int Unknown14 : 2;
        unsigned int Unknown16 : 4;
        int Unknown20 : 2;
        int Unknown22 : 2;
        unsigned int Unknown24 : 8;
    } Spin;
};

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
    typedef void (cComputer::*Handler)(tComputerInput*);
    cComputer(const int bucket);
    float calcTurn(const t4vect& target);
    void Init();
    virtual void initAlways();
    virtual void getControlCmd(tComputerInput* input);
    // Descriptive name: how skilled the rider is, 1 being the most.
    virtual float getSkill();
    void getCruiseCmd(tComputerInput* input);
    void getGateCmd(tComputerInput* input);
    void getPrewindCmd(tComputerInput* input);
    void func_001389C0(tComputerInput* input);
    void getNaturalAirCmd(tComputerInput* input);
    void getWipeoutCmd(tComputerInput* input);
    void getRailslideCmd(tComputerInput* input);
    void getSpinCmd(tComputerInput* input);
    // The handlers of D_0031D318 (SSX 3 names), in ai/cmpturn.
    void followPathCruise(tComputerInput* input);
    void jumpSetupCruise(tComputerInput* input);
    void attackTargetCruise(tComputerInput* input);
    void avoidTargetCruise(tComputerInput* input);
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
    void setupCrouch(tComputerInput* input);
    void setupRecklessCrouch(tComputerInput* input);
    // Descriptive name: every second, picks the lower or higher skill factor by whether the rival is ahead.
    void updateSkill();
    // Descriptive name: sets the rider's two skill factors for the mode, the round and the difficulty.
    void initSkill();
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    virtual void readFromReplayFrame(cBxReplayFrame* data);
    void setCruiseLogic(int index);

    /* 0x8A0 */ Handler CurrentHandler;
};

extern cComputer::Handler D_0031D318[];

// Inlined into readFromReplayFrame; the compiler also emits the out-of-line copy at 0x13A5A0.
inline void cComputer::setCruiseLogic(int index)
{
    CurrentHandler = D_0031D318[index];
    HandlerIndex = index;
}

#endif /* AI_COMPUTER_H */
