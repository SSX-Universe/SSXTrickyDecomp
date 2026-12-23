#ifndef TU_00150E38_H
#define TU_00150E38_H

#include "ai/boarderhandler.h"
#include "replay/recordheader.h"

class cBxReplayFrame;
class cInput;
class cPadDevice;
class cReplayCache;
class cUnknown193118;
class cUnknown193A78;
union tComputerInput;

class cPlayerState : public cReplayRecordHeader {
public:
    /* 0x08 */ int Unknown08;
};

// The pad rumble of a player (unnamed; SSX 3 keeps its two levels in cPlayer itself).
class cUnknown150A70 {
public:
    cUnknown150A70(cPadDevice* pad);
    void func_00150A80(const t4Vector& a, const t4Vector& b);
    void func_00150BE8(float amount);
    void func_00150D18();

    /* 0x0 */ cPadDevice* Pad;
    /* 0x4 */ float Unknown4; // the rumble's level
};

class cPlayer : public cBoarderHandler, public cPlayerState {
public:
    cPlayer(int bucket);
    virtual ~cPlayer();
    // These override the rider's virtuals of the same address (cPlayer's vtable of the rider is at 0x36F168).
    virtual void update();
    virtual void func_00122E50(tComputerInput* input);
    virtual void func_0011A798(const t4Vector& position, const t4Vector& a, const t4Vector& b);
    virtual void func_0011A7A0(float amount);
    virtual void func_00122D90(int value);
    virtual void func_00122D88(float value);
    virtual void func_00122D80(float value);
    virtual void func_00122D70();
    virtual void func_00122D68();
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    virtual void readFromReplayFrame(cBxReplayFrame* data);
    // Whether an event of the type lies on the AI path up to this far ahead of the rider.
    bool func_00153220(int type, float distance);
    void func_00152770(cInput* input);
    void func_00153130();
    cUnknown193A78* func_00153538(int index);
    bool func_00153558(int index);
    cInput* func_00153660();

    /* 0x870 */ cInput* Unknown870; // cLessonRiderLink in ai/ai.h
    /* 0x874 */ cUnknown150A70* Unknown874;
    /* 0x878 */ cReplayCache* ReplayCache; // SSX 3 name
    /* 0x87C */ cUnknown193118* Unknown87C;
};

#endif /* TU_00150E38_H */
