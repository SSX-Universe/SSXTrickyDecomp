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
union tComputerInput;

// The pad rumble of a player (SSX 3 keeps its two levels in cPlayer itself).
// Descriptive name: The pad rumble of a player.
class cPadRumble {
public:
    cPadRumble(cPadDevice* pad);
    // Descriptive name: adds a hit to the rumble, by the speed into the surface.
    void addHit(const t4Vector& velocity, const t4Vector& normal); // a hit
    // Descriptive name: adds an amount to the rumble, up to 2.
    void addAmount(float amount);
    // Descriptive name: passes the rumble's level to the pad and lets it fade.
    void update(); // passes the level to the pad and lets it fade

    /* 0x0 */ cPadDevice* Pad;
    /* 0x4 */ float Unknown4; // the rumble's level
};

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
    // Descriptive names: mark a highlight for the replay, and how good it is.
    virtual void beginHighlight(int type)
    {
        if (Recorder) {
            Recorder->begin(type);
        }
    }
    virtual void setTrickScore(float value)
    {
        if (Recorder) {
            cHighlight* highlight = Recorder->Current;
            if (highlight && value != 0.0f) {
                highlight->TrickScore = value;
            }
        }
    }
    virtual void setWipeoutScore(float value)
    {
        if (Recorder) {
            cHighlight* highlight = Recorder->Current;
            if (highlight && value != 0.0f) {
                highlight->WipeoutScore = value;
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
    /* 0x874 */ cPadRumble* Vibration;
    /* 0x878 */ cReplayCache* ReplayCache; // SSX 3 name
    /* 0x87C */ cHighlightRecorder* Recorder;
};

#endif /* AI_PLAYER_H */
