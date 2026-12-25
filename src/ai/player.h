#ifndef AI_PLAYER_H
#define AI_PLAYER_H

#include "math/vector.h"
#include "ai/boarderhandler.h"
#include "replay/frame.h"
#include "replay/recordheader.h"

class cBxReplayFrame;
class cInput;
class cPadDevice;
class cReplayCache;
union tControlCmd;

// Descriptive name: the pad rumble of a player (SSX 3 keeps its two levels in cPlayer itself).
class cPadRumble {
public:
    cPadRumble(cPadDevice* pad);
    // Descriptive name: adds a hit to the rumble, by the speed into the surface.
    void addHit(const t4Vector& velocity, const t4Vector& normal);
    // Descriptive name: adds an amount to the rumble, up to 2.
    void addAmount(float amount);
    // Descriptive name: passes the rumble's level to the pad and lets it fade.
    void update();

    /* 0x0 */ cPadDevice* Pad;
    /* 0x4 */ float Level; // descriptive name: 0 for none up to 2
};

class cPlayerState : public cReplayRecordHeader {
public:
    /* 0x08 */ int RandomGrab; // descriptive name: the grab picked for the button of a random grab, kIS_NoGrab when it isn't held
};

class cPlayer : public cBoarderHandler, public cPlayerState {
public:
    cPlayer(int bucket);
    virtual ~cPlayer();
    // These override the rider's virtuals of the same address (cPlayer's vtable of the rider is at 0x36F168).
    virtual void update();
    virtual void getControlCmd(tControlCmd* cmd);
    // Descriptive name: shakes the player's pad when the rider hits a surface, by the speed into it.
    virtual void rumbleOnHit(const t4Vector& position, const t4Vector& velocity, const t4Vector& normal);
    // Descriptive name: shakes the player's pad by an amount.
    virtual void rumble(float amount);
    cInput* getInput() { return Input; }
    // Descriptive names: mark a highlight for the replay, and how good it is.
    virtual void beginHighlight(int type)
    {
        if (Recorder) {
            Recorder->begin(type);
        }
    }
    virtual void setTrickScore(float score)
    {
        if (Recorder) {
            cHighlight* highlight = Recorder->Current;
            if (highlight && score != 0.0f) {
                highlight->TrickScore = score;
            }
        }
    }
    virtual void setWipeoutScore(float score)
    {
        if (Recorder) {
            cHighlight* highlight = Recorder->Current;
            if (highlight && score != 0.0f) {
                highlight->WipeoutScore = score;
            }
        }
    }
    virtual void endHighlight()
    {
        if (Recorder) {
            Recorder->end();
        }
    }
    virtual void clearHighlights()
    {
        if (Recorder) {
            Recorder->reset();
        }
    }
    // Descriptive name: whether the recorder holds a highlight at the index.
    bool hasHighlight(int index)
    {
        if (Recorder) {
            cHighlight* highlight = Recorder->Highlights[index];
            return highlight && highlight->Frame;
        }
        return false;
    }
    // Descriptive name: a highlight that the recorder holds, 0 for none.
    cHighlight* getHighlight(int index)
    {
        if (Recorder) {
            return Recorder->Highlights[index];
        }
        return 0;
    }
    virtual void writeToReplayFrame(cBxReplayFrame* frame);
    virtual void readFromReplayFrame(cBxReplayFrame* frame);
    // Descriptive name: whether the AI path has an event of a type within a distance ahead of the rider.
    bool isEventAhead(int type, float distance);
    void setInput(cInput* input);
    // Descriptive name: speeds the player up a little by how far behind the rider in CheckID they are.
    void updateSpeedScale();

    /* 0x870 */ cInput* Input;
    // Descriptive name: The pad rumble of the player, allocated as "Vibration".
    /* 0x874 */ cPadRumble* Vibration;
    /* 0x878 */ cReplayCache* ReplayCache; // SSX 3 name
    /* 0x87C */ cHighlightRecorder* Recorder;
};

#endif /* AI_PLAYER_H */
