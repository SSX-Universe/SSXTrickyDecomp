#ifndef AI_PLAYER_H
#define AI_PLAYER_H

#include "_Unknown/tu_00150670.h"
#include "ai/boarderhandler.h"
#include "ai/ai.h"
#include "replay/frame.h"
#include "replay/recordheader.h"

class cBxReplayFrame;
class cInput;
class cPadDevice;
class cReplayCache;
union tComputerInput;

class cPlayerState : public cReplayRecordHeader {
public:
    /* 0x08 */ int Unknown08;
};

class cPlayer : public cBoarderHandler, public cPlayerState {
public:
    cPlayer(int bucket);
    virtual ~cPlayer();
    // These override the rider's virtuals of the same address (cPlayer's vtable of the rider is at 0x36F168).
    virtual void update();
    virtual void getControlCmd(tComputerInput* input);
    // Descriptive name: shakes the player's pad when he hits a surface, by the speed into it.
    virtual void rumbleOnHit(const t4Vector& position, const t4Vector& a, const t4Vector& b);
    // Descriptive name: shakes the player's pad by an amount.
    virtual void rumble(float amount);
    cInput* getInput() { return Input; }
    virtual void func_00122D90(int value)
    {
        if (Unknown87C) {
            Unknown87C->begin(value);
        }
    }
    virtual void func_00122D88(float value)
    {
        if (Unknown87C) {
            cUnknown193A78* slot = Unknown87C->Current;
            if (slot && value != 0.0f) {
                slot->Unknown0C = value;
            }
        }
    }
    virtual void func_00122D80(float value)
    {
        if (Unknown87C) {
            cUnknown193A78* slot = Unknown87C->Current;
            if (slot && value != 0.0f) {
                slot->Unknown10 = value;
            }
        }
    }
    virtual void func_00122D70()
    {
        if (Unknown87C) {
            Unknown87C->end();
        }
    }
    virtual void func_00122D68()
    {
        if (Unknown87C) {
            Unknown87C->reset();
        }
    }
    bool func_00153558(int index)
    {
        if (Unknown87C) {
            cUnknown193A78* slot = Unknown87C->Highlights[index];
            return slot && slot->Frame;
        }
        return false;
    }
    cUnknown193A78* func_00153538(int index)
    {
        if (Unknown87C) {
            return Unknown87C->Highlights[index];
        }
        return 0;
    }
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    virtual void readFromReplayFrame(cBxReplayFrame* data);
    // Whether an event of the type lies on the AI path up to this far ahead of the rider.
    // Descriptive name: whether the path has an event of a type within a distance ahead.
    bool isEventAhead(int type, float distance);
    void setInput(cInput* input);
    // Descriptive name: speeds the player up a little by how far behind the rider he is tied to he is.
    void updateSpeedScale();

    /* 0x870 */ cInput* Input;
    // Descriptive name: The pad rumble of the player, allocated as "Vibration".
    /* 0x874 */ cUnknown150A70* Vibration;
    /* 0x878 */ cReplayCache* ReplayCache; // SSX 3 name
    /* 0x87C */ cUnknown193118* Unknown87C;
};

#endif /* AI_PLAYER_H */
