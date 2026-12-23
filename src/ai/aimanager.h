// Descriptive file name (the real one isn't known).
#ifndef AI_AIMANAGER_H
#define AI_AIMANAGER_H

// The AI manager and the two nodes that run before and after the game's update. Only ai/ai.h includes this, at its
// end. The inline members have out-of-line copies in ai/aistate and _Unknown/tu_00114C00 (#pragma implementation there).
#pragma interface

// The AI manager. Size 0x504 or more; the virtuals after slot 8 are its own.
class cAI : public cBxObjNode, public cAIState {
public:
    void func_001128B8();
    cAI(int bucket) : cBxObjNode(bucket) {}
    virtual ~cAI();
    virtual void update();
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    virtual void readFromReplayFrame(cBxReplayFrame* data);
    virtual void setAIState(tAIState state);
    virtual void func_001108F0();
    virtual void func_00110BF8();
    virtual void func_00112550();
    virtual void func_00110FA0();
    virtual void func_00111108(int arg1, int arg2);
    virtual void func_001114D0();
    virtual void func_00111560();
    virtual void func_00111820(int arg);
    virtual void func_00111708();
    virtual void func_00111738(int arg);
    void func_00112920();
    void forceAIState(tAIState state);
    int func_00112848();
    void func_00113A88();
    void func_00113BB0();
    void func_00113BC0();
    void func_00113BD0();
    void func_00113BE0();
    cPlayer* func_001148E8(int arg);
    void func_00110980();
    int func_001109B0();
    void func_00110A40();
    int func_00110AB8();
    int func_00110F28(int arg);
    void func_001117F0();
    bool func_001148D0();

    // The declaration order is the reverse of the copies' order in retail (0x114BA8-0x114BF8).
    tAIState func_00114BF8() { return CurrentAIState; }
    const char* func_00114BF0() { return AIStateName; }
    int func_00114BE8() { return Tick; }
    float func_00114BE0() { return Unknown08; }
    int func_00114BC8() { return Unknown88 - (Unknown80 + Unknown84); }
    int func_00114BB8() { return Unknown88 - Unknown84; }
    int func_00114BA8() { return Unknown7C + Unknown84; }

    // How many riders there are (SSX 3's inline; its NumberOfRidersAllocated).
    int getNumRiders() const { return Unknown88; }
    int getNumPlayers() { return Unknown7C; } // PSP map; SSX 3's inline too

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
    /* 0x6C */ cInput* Unknown6C[4];
    /* 0x7C */ int Unknown7C; // a count (of Unknown8C)
    /* 0x80 */ int Unknown80; // the number of computer riders (func_00115100)
    /* 0x84 */ int Unknown84; // a count too: Unknown8C holds Unknown7C + Unknown84 (func_001785C0)
    /* 0x88 */ int Unknown88; // a count (the array at 0xC4 and the table D_0032B390 have this many entries)
    /* 0x8C */ cPlayer* Unknown8C[4];
    /* 0x9C */ cComputer* Unknown9C[6];
    /* 0xB4 */ void* UnknownB4[4]; // only cleared in what is decompiled
    /* 0xC4 */ cBoarder* Boarders[6]; // the riders, Unknown88 of them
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
    void func_001147F8();
};

#endif /* AI_AIMANAGER_H */
