// Descriptive file name (the real one isn't known).
#ifndef AI_AIMANAGER_H
#define AI_AIMANAGER_H

// The AI manager and the two nodes that run before and after the game's update. ai/ai.h includes this at its
// end. The inline members have out-of-line copies in ai/ai, which defines each class's first virtual function that is not inline.

#include "ai/aistate.h"
#include "bx/bxobjnode.h"
#include "animation/bdrload.h"
#include "ai/aistatehandler.h"

class cBoarder;
class cComputer;
class cInput;
class cPlayer;

// The AI manager. Size 0x504 or more; the virtuals after slot 8 are its own.
class cAI : public cBxObjNode, public cAIState {
public:
    // Descriptive name: resets the effects of every rider.
    void resetAllEffects();
    cAI(int bucket) : cBxObjNode(bucket) {}
    virtual void update();
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    virtual void readFromReplayFrame(cBxReplayFrame* data);
    virtual void setAIState(tAIState state);
    virtual void init();
    virtual void InitPlayers();
    // Descriptive name: starts the scripts of the present kind of event: freeride, race or showoff.
    virtual void startModeScripts();
    virtual void shutdown();
    virtual void func_00111108(int arg1, int arg2);
    // Descriptive name: empties the buckets of effects and starts the race again.
    virtual void restart();
    // Descriptive name: gives every rider his roster entry again for a new run, and sets the race up anew.
    virtual void restartRiders();
    // Descriptive name: ranks the riders at the end of a race and keeps what each did for the results.
    virtual void rankRiders(int arg);
    // Descriptive name: starts the race by going to the state AIS_StartRace.
    virtual void startRace();
    // Descriptive name: ends the race or the replay of one, and ranks the riders.
    virtual void finishRace(int arg);
    // Descriptive name: loads the riders' models one after the other.
    void updateModelLoad();
    void forceAIState(tAIState state);
    // Descriptive name: whether the mode starts with a countdown.
    int hasCountdown();
    // Descriptive name: goes to the view through the rider's eyes while its button is held.
    void updateEyesView();
    // Descriptive name: has the handler for the end of the race go on to what comes next.
    void endRaceGoOn();
    void func_00113BC0();
    // Descriptive name: leaves the results and starts the event again.
    void endRestart();
    void func_00113BE0();
    // Descriptive name: the player who uses the pad, or the first one.
    cPlayer* getPlayerByPad(int arg);
    // Descriptive name: stops the riders' speech and drops the speech lines of a scene.
    void stopScriptSpeech();
    // Descriptive name: gives the sound system the sounds of the mode's parts.
    int loadRaceSounds();
    // Descriptive name: starts the camera script of the mode's view.
    void startRaceView();
    // Descriptive name: whether a player has pressed the button to skip the scene.
    int checkSkip();
    // Descriptive name: whether a rider is steered with the pad, or in a replay whether it is the pad that controls it.
    int isPadInUse(int arg);
    // Descriptive name: ends the lesson by going to the state AIS_EndLesson.
    void endLesson();
    // Descriptive name: whether the game mode is the lesson mode (6).
    bool isLessonMode();

    // The declaration order is the reverse of the copies' order in retail (0x114BA8-0x114BF8).
    tAIState getAIState() { return CurrentAIState; }
    // Descriptive name: returns the name of the current state.
    const char* getAIStateName() { return AIStateName; }
    int getAITick() { return Tick; }
    float func_00114BE0() { return Unknown08; }
    int func_00114BC8() { return NumberOfRidersAllocated - (NumberOfComputersAllocated + Unknown84); }
    int func_00114BB8() { return NumberOfRidersAllocated - Unknown84; }
    int func_00114BA8() { return NumberOfPlayersAllocated + Unknown84; }

    // How many riders there are (SSX 3's inline; its NumberOfRidersAllocated).
    int getNumRiders() const { return NumberOfRidersAllocated; }
    int getNumPlayers() { return NumberOfPlayersAllocated; } // PSP map; SSX 3's inline too

    /* 0x24 */ cPreRaceHandler PreRaceHandler;
    /* 0x2C */ cStartRaceHandler StartRaceHandler;
    /* 0x30 */ cCountdownHandler CountdownHandler;
    /* 0x34 */ cRaceHandler RaceHandler;
    /* 0x38 */ cEndRaceHandler EndRaceHandler;
    /* 0x48 */ cLoadLessonHandler LoadLessonHandler;
    /* 0x4C */ cPreLessonHandler PreLessonHandler;
    /* 0x50 */ cRestartLessonHandler RestartLessonHandler;
    /* 0x54 */ cSelectLessonHandler SelectLessonHandler;
    /* 0x58 */ cEndLessonHandler EndLessonHandler;
    /* 0x5C */ cReplayEndRaceHandler ReplayEndRaceHandler;
    /* 0x60 */ cAIStateHandler* PreviousAIStateHandler;
    /* 0x64 */ cAIStateHandler* CurrentAIStateHandler;
    /* 0x68 */ const char* AIStateName;
    // Descriptive name: The players' inputs, one for each player.
    /* 0x6C */ cInput* Inputs[4];
    /* 0x7C */ int NumberOfPlayersAllocated; // a count (of Players)
    /* 0x80 */ int NumberOfComputersAllocated; // the number of computer riders (func_00115100)
    /* 0x84 */ int Unknown84; // a count too: Players holds NumberOfPlayersAllocated + Unknown84 (startReplayCamera)
    // a count (the array at 0xC4 and the table gGameData have this many entries)
    /* 0x88 */ int NumberOfRidersAllocated;
    /* 0x8C */ cPlayer* Players[4];
    /* 0x9C */ cComputer* Computers[6];
    /* 0xB4 */ void* UnknownB4[4]; // only cleared in what is decompiled
    /* 0xC4 */ cBoarder* Boarders[6]; // the riders, NumberOfRidersAllocated of them
    /* 0xDC */ bool UnknownDC;
    /* 0xE0 */ bool UnknownE0;
    /* 0xE4 */ bool UnknownE4[6];
    /* 0xFC */ cAsyncBigFile AsyncFile0;
    /* 0x110 */ cAsyncBigFile AsyncFile1;
    /* 0x124 */ cAsyncBdrLoad Unknown124;
    /* 0x4F8 */ int Unknown4F8;
    /* 0x4FC */ int Unknown4FC;
    /* 0x500 */ int Unknown500;
};

// An object driven by the AI before the game's update (RTTI name; vtable slot 1 is its update).
class cPreAI : public cBxObjNode {
public:
    cPreAI(int bucket) : cBxObjNode(bucket) {}
    virtual ~cPreAI() {}
    virtual void update();
};

// The same after it.
class cPostAI : public cBxObjNode {
public:
    cPostAI(int bucket) : cBxObjNode(bucket) {}
    virtual ~cPostAI() {}
    virtual void update();
    // Descriptive name: poses the riders' models after they have moved, and sorts the boxes of all nodes.
    void poseRiders();
};

#endif /* AI_AIMANAGER_H */
