#ifndef AI_AI_H
#define AI_AI_H

#include "math/vector.h"

class cPS2GraphicsMan;

// The AI manager and its state handlers. Only what decompiled code uses is declared; the members and layouts
// are Tricky's (older than SSX 3's: states 1-11, the node header of a cBxObjNode in front).

class cAI;

// A replay frame: the node state is written to it and read back (see object/counternode.h).
class cBxReplayFrame {
public:
    void write(const char* data, int size);
    void read(char* data, int size);
    void func_0017D260();
    void func_0017D2A0();
};

// A world node: 8 bytes of state, then the vtable pointer (GCC 2.x layout). Slots 2-8 point at shared empty
// functions in retail.
class cBxObjNode {
public:
    cBxObjNode();
    virtual ~cBxObjNode();
    // Slots 1-6: purpose unknown (2-6 are the same empty function in every node).
    virtual void unknownSlot1();
    virtual void unknownSlot2();
    virtual void unknownSlot3();
    virtual void unknownSlot4();
    virtual void unknownSlot5();
    virtual void unknownSlot6();
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    virtual void readFromReplayFrame(cBxReplayFrame* data);

    /* 0x00 */ char Unknown00[8];
};

// An object driven by the AI before the game's update (RTTI name; vtable slot 1 is its update).
class cPreAI : public cBxObjNode {
public:
    virtual ~cPreAI();
    virtual void unknownSlot1();
};

// The same after it.
class cPostAI : public cBxObjNode {
public:
    cPostAI();
    virtual ~cPostAI();
    virtual void unknownSlot1();
};

// The names of Tricky's AI states, taken from the strings forceAIState stores.
enum tAIState {
    AIS_Null = 0,
    AIS_PreRace = 1,
    AIS_StartRace = 2,
    AIS_Countdown = 3,
    AIS_Race = 4,
    AIS_EndRace = 5,
    AIS_LoadLesson = 6,
    AIS_PreLesson = 7,
    AIS_RestartLesson = 8,
    AIS_SelectLesson = 9,
    AIS_EndLesson = 10,
    AIS_ReplayEndRace = 11
};

// The AI state handlers (RTTI names). Each is a vtable pointer, apart from the pre-race and end-of-race
// handlers; they live inside the cAI.
class cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
    virtual void OnLoseState(cAI& ai);
    virtual void OnUpdate(cAI& ai);
};

class cPreRaceHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
    virtual void OnLoseState(cAI& ai);
    virtual void OnUpdate(cAI& ai);

    /* 0x4 */ int State;
};

class cStartRaceHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
    virtual void OnLoseState(cAI& ai);
    virtual void OnUpdate(cAI& ai);
};

class cCountdownHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
    virtual void OnLoseState(cAI& ai);
    virtual void OnUpdate(cAI& ai);
};

class cRaceHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
    virtual void OnLoseState(cAI& ai);
    virtual void OnUpdate(cAI& ai);
};

class cEndRaceHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
    virtual void OnLoseState(cAI& ai);
    virtual void OnUpdate(cAI& ai);

    void func_00113BF0(cAI& ai);
    void func_00113C60(cAI& ai);
    void func_00113CE8(cAI& ai);
    void func_00113D58(cAI& ai);

    /* 0x4 */ int Unknown04;
    /* 0x8 */ char Unknown08[8];
};

// The lesson handlers and the replay one are defined in other files.
class cLoadLessonHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
};
class cPreLessonHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
};
class cRestartLessonHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
};
class cSelectLessonHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
};
class cEndLessonHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
};
class cReplayEndRaceHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
};

// What the application global holds at 0x730 (unnamed): the running game. Only the pointers the AI follows.
class cAIUnknown40 {
public:
    /* 0x00 */ char Unknown00[0x20];
    /* 0x20 */ int Unknown20;
    /* 0x24 */ char Unknown24[0x28];
    /* 0x4C */ int Unknown4C;
};
// Unnamed members of the game object (0xA0 of the 0x730 object); the calls take it as this.
class cAIUnknownA0 {
public:
    void func_00175EB8(int arg);
    void func_00175DE0(const char* name, int arg);
};
// What the application keeps at 0x72C (unnamed).
class cAIUnknown72C {
public:
    /* 0x00 */ char Unknown00[4];
};
// A rider (what the game's rider list holds; unnamed here).
class cAIUnknownBoarder {
public:
    void func_00117180();
    void func_00117190();
    void func_00129628();
    void func_00126748();

    /* 0x000 */ char Unknown000[0x16C];
    /* 0x16C */ int Unknown16C;
    /* 0x170 */ char Unknown170[0x2BC];
    /* 0x42C */ int Unknown42C;
    /* 0x430 */ char Unknown430[0x4280];
    /* 0x46B0 */ int Unknown46B0;
};
// The game's rider list (0x1C of the 0x730 object).
class cAIUnknown1C {
public:
    void func_00113A88();

    /* 0x00 */ char Unknown00[0x88];
    /* 0x88 */ int Unknown88; // the number of riders
};
// A near/far pair the sky and terrain nodes read (0x60 and 0x64 of what 0x2C of the 0x730 object points to).
class cAIUnknown2C {
public:
    /* 0x00 */ char Unknown00[0x60];
    /* 0x60 */ float Unknown60;
    /* 0x64 */ float Unknown64;
};
// A record of the 0x730 object, stride 0x80, starting at 0xB0; the node classes read the first quadword.
class cAIUnknownView {
public:
    /* 0x00 */ t4vect Position;
    /* 0x10 */ char Unknown10[0x70];
};
class cAIUnknown730 {
public:
    cAIUnknownBoarder* func_001814A8(int index);

    /* 0x00 */ char Unknown00[0x10];
    /* 0x10 */ int Unknown10; // the course's index
    /* 0x14 */ char Unknown14[8];
    /* 0x1C */ cAIUnknown1C* Unknown1C;
    /* 0x20 */ char Unknown20[0xC];
    /* 0x2C */ cAIUnknown2C* Unknown2C;
    /* 0x30 */ char Unknown30[0x10];
    /* 0x40 */ cAIUnknown40* Unknown40;
    /* 0x44 */ char Unknown44[0x10];
    /* 0x54 */ int Unknown54;
    /* 0x58 */ char Unknown58[0x48];
    /* 0xA0 */ cAIUnknownA0* UnknownA0;
    /* 0xA4 */ char UnknownA4[0xC];
    /* 0xB0 */ cAIUnknownView Views[1]; // more than one; the count isn't known
    /* 0x130 */ char Unknown130[0x160];
    /* 0x290 */ int CurrentView; // index into Views
    /* 0x294 */ char Unknown294[4];
    /* 0x298 */ int Unknown298;
};
// What the application keeps at 0x64 (unnamed): a table of 0x84-byte records, the name of each at 0x44. It ends
// where the graphics manager pointer starts.
class cAIUnknown64 {
public:
    /* 0x000 */ char Unknown000[0x6C0];
};
class cAIUnknownApp {
public:
    /* 0x000 */ char Unknown000[0x64];
    /* 0x064 */ cAIUnknown64 Unknown64;
    /* 0x724 */ cPS2GraphicsMan* Graphics;
    /* 0x728 */ char Unknown728[4];
    /* 0x72C */ cAIUnknown72C* Unknown72C;
    /* 0x730 */ cAIUnknown730* Unknown730;
};
extern cAIUnknownApp* D_00337C58;

// Unnamed functions of the game's own code the AI calls.
void func_0013BAD8(const char* name);
void func_00181D50(cAIUnknown730* game);
void func_00191278(cAIUnknown40* net);
void func_00191230(cAIUnknown40* net);
void func_00193C98(cAIUnknown40* net);
void func_00180B58(cAIUnknown730* game);
void func_00235B70(int handle);
void func_002356A0(int handle);
void func_002355C8(int handle);
void func_002356F0(int handle, int value);
void func_001FF2B0(cAIUnknown72C* obj, float value);
int* func_00169B60(void* list, int* count);
const char* func_00169BB8(void* list);
// Unnamed globals the AI code reads.
extern int D_00343050; // a handle
extern char D_0032EDC0[]; // a list object
extern int D_0032E5EC;
extern int D_00337C68;
extern int D_00337C6C;
// A table of entries of 0x84 bytes at 0x27E0 (unnamed).
class tAIUnknownEntry {
public:
    /* 0x00 */ char Unknown00[0x65];
    /* 0x65 */ signed char Unknown65;
    /* 0x66 */ char Unknown66[0x1E];
};
class tAIUnknownTable {
public:
    void func_00161840();
    void func_00163980();
    void func_00163AB0();

    /* 0x0000 */ char Unknown0000[0x27E0];
    /* 0x27E0 */ tAIUnknownEntry Entries[20];
    /* 0x3230 */ char Unknown3230[0x30];
    /* 0x3260 */ int Unknown3260;
};
extern tAIUnknownTable D_0032B390;

// The state block the replay saves (RTTI base of cAI): 0x18 bytes, 0x0C into the cAI.
class cAIState {
public:
    /* 0x00 */ int StateSize; // 0x18 when written
    /* 0x04 */ int StateMarker; // 0xDEADBEF1 when written
    /* 0x08 */ float Unknown08;
    /* 0x0C */ int Tick;
    /* 0x10 */ tAIState CurrentAIState;
    /* 0x14 */ tAIState PreviousAIState; // the state whose handler was last entered
};

void func_00110980();
int func_001109B0();
void func_00110A40();

// The AI's players (unnamed): each one leads through two pointers to a byte it is looked up by.
class cAIUnknownPlayerInfo {
public:
    /* 0x00 */ char Unknown00[0x65];
    /* 0x65 */ signed char Unknown65;
};
class cAIUnknownPlayerData {
public:
    /* 0x000 */ char Unknown000[0x464];
    /* 0x464 */ cAIUnknownPlayerInfo* Unknown464;
};
class cAIUnknownPlayer {
public:
    /* 0x0 */ cAIUnknownPlayerData* Unknown0;
};

// The AI manager. Size 0x504 or more; the virtuals after slot 8 are its own.
class cAI : public cBxObjNode, public cAIState {
public:
    virtual ~cAI();
    virtual void unknownSlot1();
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    virtual void readFromReplayFrame(cBxReplayFrame* data);
    virtual void setAIState(tAIState state);
    virtual void func_001108F0();
    virtual void func_00110BF8();
    virtual void func_00112550();
    virtual void func_00110FA0();
    virtual void func_00111108();
    virtual void func_001114D0();
    virtual void func_00111560();
    virtual void func_00111820(int arg);
    virtual void func_00111708();
    virtual void func_00111738(int arg);
    void forceAIState(tAIState state);
    int func_00112848();
    void func_00113BB0();
    void func_00113BC0();
    void func_00113BD0();
    void func_00113BE0();
    cAIUnknownPlayer* func_001148E8(int arg);
    int func_00110F28(int arg);
    void func_001117F0();
    bool func_001148D0();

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
    /* 0x6C */ int Unknown6C[4];
    /* 0x7C */ int Unknown7C; // a count (of Unknown8C)
    /* 0x80 */ char Unknown80[8];
    /* 0x88 */ int Unknown88; // a count (the array at 0xC4 and the table D_0032B390 have this many entries)
    /* 0x8C */ cAIUnknownPlayer* Unknown8C[4];
    /* 0x9C */ char Unknown9C[0x40];
    /* 0xDC */ int UnknownDC;
    /* 0xE0 */ int UnknownE0;
    /* 0xE4 */ char UnknownE4[0x414];
    /* 0x4F8 */ int Unknown4F8;
    /* 0x4FC */ int Unknown4FC;
    /* 0x500 */ int Unknown500;
};

#endif /* AI_AI_H */
