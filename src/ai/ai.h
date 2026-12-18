#ifndef AI_AI_H
#define AI_AI_H

#include "math/vector.h"

class cPS2GraphicsMan;

// The AI manager and its state handlers. Only what decompiled code uses is declared; the members and layouts
// are Tricky's (older than SSX 3's: states 1-11, the node header of a cBxObjNode in front).

#include "bx/bxobjnode.h"

class cAI;
class cLessonMan;
class cAIWorld;
class cLessonUnknownA4;
class cAIUnknownPlayer;
class cLessonRiderLink;
class cAIUnknown38;
class cUnknownTextTable;

// An object driven by the AI before the game's update (RTTI name; vtable slot 1 is its update).
class cPreAI : public cBxObjNode {
public:
    virtual ~cPreAI();
    virtual void update();
};

// The same after it.
class cPostAI : public cBxObjNode {
public:
    cPostAI(int bucket);
    virtual ~cPostAI();
    virtual void update();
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
    virtual void OnUpdate(cAI& ai);
};
class cPreLessonHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
    virtual void OnUpdate(cAI& ai);
};
class cRestartLessonHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
    virtual void OnUpdate(cAI& ai);
};
class cSelectLessonHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
};
class cEndLessonHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
    virtual void OnUpdate(cAI& ai);
};
class cReplayEndRaceHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
};

// What the application global holds at 0x730 (unnamed): the running game. Only the pointers the AI follows.
class cAIUnknownBoarder;
class tAIUnknownEntry;
// It is the replay (SSX 3's cReplay, in an older layout): its state is the same enumeration (9 StartAutoReplay,
// 10 PreRace, 11 StartRace, 13 ReplayEnd), and its code sits with the replay strings ("Frame Block",
// "ReplayCache", "WriteBlock"). Kept under the placeholder name; the real one is cReplay.
class cReplayFrame;
class cReplayCache;
class cUnknown193118;
// One of the four 0xE24-byte records the replay keeps from 0x5C, one per player (unnamed).
class cUnknown194D18 {
public:
    void func_00194D18(int index);
    int func_00194D78();
    void func_001950B8();
    int func_001951D0();
    int func_001951F8();
    int func_00195340(int arg);
    void func_001953C8();

    /* 0x000 */ char Unknown000[0xE24];
};
class cAIUnknown40 {
public:
    cReplayFrame* func_00190D88(int index);
    int func_00190FC0(cReplayFrame* frame);
    int func_00190FF0();
    int func_00191038(cReplayFrame* frame);
    int func_00191078();
    int func_001910C0();
    cReplayFrame* func_00191820();
    void func_00192458();
    void func_00191BE0();
    void func_00190C28();
    int func_00190C40();
    void func_00190C70();
    int func_00190C88();
    int func_00190CB8(int arg);
    void func_00190D40();
    void func_0018EFA0(cReplayFrame* frame);
    void func_00191728(cReplayFrame* frame);
    void func_00192058(int player, cReplayFrame* frame);
    void func_00193C68();

    /* 0x00 */ cReplayFrame* Unknown00;
    /* 0x04 */ char Unknown04[8];
    /* 0x0C */ int Unknown0C; // the size of a frame's block
    /* 0x10 */ cReplayFrame* Unknown10;
    /* 0x14 */ cReplayFrame* Unknown14;
    /* 0x18 */ int Unknown18;
    /* 0x1C */ cReplayFrame* Unknown1C;
    /* 0x20 */ int Unknown20;
    // The test both countdown paths make. An inline (retail keeps its result in a register); the name is a
    // placeholder after the member it tests.
    int Unknown20Test() const { return Unknown20 && Unknown20 < 10; }
    /* 0x24 */ int Unknown24;
    /* 0x28 */ int Unknown28;
    /* 0x2C */ int Unknown2C;
    /* 0x30 */ unsigned int Unknown30;
    /* 0x34 */ unsigned int Unknown34;
    /* 0x38 */ char Unknown38[4];
    /* 0x3C */ int Unknown3C;
    /* 0x40 */ int Unknown40;
    /* 0x44 */ char Unknown44[4];
    /* 0x48 */ int Unknown48;
    /* 0x4C */ int Unknown4C;
    /* 0x50 */ int Unknown50;
    /* 0x54 */ int Unknown54;
    /* 0x58 */ int Unknown58;
    /* 0x5C */ cUnknown194D18 Unknown5C[4];
    /* 0x38EC */ char Unknown38EC[0x30];
    /* 0x391C */ void* Unknown391C;
    /* 0x3920 */ cUnknown193118* Unknown3920[4];
    /* 0x3930 */ cReplayCache* Caches[4];
};
// Unnamed members of the game object (0xA0 of the 0x730 object); the calls take it as this.
class cAIUnknownA0 {
public:
    void func_00175EB8(int arg);
    void func_00175DE0(const char* name, int arg);
    int func_00175E50();
    void func_00173A98();
    void func_00177DB0();
};
// What the application keeps at 0x72C (unnamed).
class cAIUnknown72C {
public:
    /* 0x00 */ char Unknown00[4];
};
// What a rider keeps at 0x5AE0 (unnamed): a node of the buckets sits at 0x82C of it.
class cAIUnknown5AE0Base {
public:
    /* 0x00 */ char Unknown00[0x82C];
};
class cAIUnknown5AE0 : public cAIUnknown5AE0Base, public cBxObjNode {
public:
};
// A slot of a rider: 0x20 bytes, the byte at 0x0 is read by func_0016C228.
class tAIUnknownSlot {
public:
    /* 0x00 */ signed char Unknown00;
    /* 0x01 */ char Unknown01[0x1F];
};
// What a rider holds at 0x46C0 (unnamed); func_0015F7C8 walks its world at 0x24.
class cAIUnknown46C0 {
public:
    void func_0015F7C8();

    /* 0x0000 */ char Unknown0000[0x1420];
    /* 0x1420 */ cAIUnknown5AE0* Unknown1420; // 0x5AE0 of the rider
};
// A rider (what the game's rider list holds; unnamed here).
// The vtable pointer of a rider sits at offset 0 (its destructor is slot 0).
class cAIUnknownVirtual {
public:
    virtual ~cAIUnknownVirtual();
};
class cAIUnknownBoarder : public cAIUnknownVirtual {
public:
    virtual ~cAIUnknownBoarder();
    void func_00117180();
    void func_00117190();
    void func_00129628();
    void func_00126748();
    void func_0011A7B0();
    void func_0011A7D0(int flag);
    void func_0011F608(int arg);
    void func_00116A68(int count, tAIUnknownEntry* entry);

    /* 0x000 */ // vtable pointer
    /* 0x004 */ char Unknown004[0x18];
    /* 0x01C */ float Unknown1C;
    /* 0x020 */ char Unknown020[4];
    /* 0x024 */ float Unknown24;
    /* 0x028 */ char Unknown028[0x28];
    /* 0x050 */ tAIUnknownSlot Slots[6];
    /* 0x110 */ char Unknown110[0x5C];
    /* 0x16C */ int Unknown16C;
    /* 0x170 */ char Unknown170[0x48];
    /* 0x1B8 */ int Unknown1B8;
    /* 0x1BC */ char Unknown1BC[0x264];
    /* 0x420 */ int Unknown420;
    /* 0x424 */ char Unknown424[4];
    /* 0x428 */ int Unknown428;
    /* 0x42C */ int Unknown42C;
    /* 0x430 */ char Unknown430[0x30];
    /* 0x460 */ int Unknown460;
    /* 0x464 */ tAIUnknownEntry* Unknown464;
    /* 0x468 */ char Unknown468[0x4248];
    /* 0x46B0 */ int Unknown46B0;
    /* 0x46B4 */ char Unknown46B4[0xC];
    /* 0x46C0 */ cAIUnknown46C0 Unknown46C0;
};
// What the game keeps at 0x30 (unnamed): a list the AI refreshes after the riders.
class cAIUnknown30 {
public:
    void func_0014FE18();
    void func_00150428();
};
// What the game keeps at 0x38 (unnamed): holds an object per index at 0x10.
class cAIUnknown38Item {
public:
    void func_001A7DB8(int arg);
    void func_001A7E70(int arg);
};
class cAIUnknown38 {
public:
    void func_001A7848(int index, int arg);
    void func_001A7860(int index, int arg);

    /* 0x00 */ char Unknown00[0x10];
    /* 0x10 */ cAIUnknown38Item* Items[1]; // more follow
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
    /* 0x14 */ cAIWorld* Unknown14;
    /* 0x18 */ char Unknown18[4];
    /* 0x1C */ cAI* Unknown1C; // the AI manager
    /* 0x20 */ char Unknown20[0xC];
    /* 0x2C */ cAIUnknown2C* Unknown2C;
    /* 0x30 */ cAIUnknown30* Unknown30;
    /* 0x34 */ cLessonMan* LessonMan;
    /* 0x38 */ cAIUnknown38* Unknown38;
    /* 0x3C */ int Unknown3C;
    /* 0x40 */ cAIUnknown40* Unknown40;
    /* 0x44 */ char Unknown44[0x10];
    /* 0x54 */ int Unknown54;
    /* 0x58 */ char Unknown58[0x48];
    /* 0xA0 */ cAIUnknownA0* UnknownA0;
    /* 0xA4 */ cLessonUnknownA4* UnknownA4;
    /* 0xA8 */ char UnknownA8[8];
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
    /* 0x000 */ char Unknown000[0x50];
    /* 0x050 */ cUnknownTextTable* TextTable;
    /* 0x054 */ char Unknown054[0x10];
    /* 0x064 */ cAIUnknown64 Unknown64;
    /* 0x724 */ cPS2GraphicsMan* Graphics;
    /* 0x728 */ char Unknown728[4];
    /* 0x72C */ cAIUnknown72C* Unknown72C;
    /* 0x730 */ cAIUnknown730* Unknown730;
};
extern cAIUnknownApp* D_00337C58;

// A game object the AI clears when it is destroyed (unnamed; the global D_003211A8, about 0x2D00 bytes: a table
// of 0x1BE entries of 0x18 bytes at 0x724, with a list of pointers at 0x18).
class cAIUnknown3211A8 {
public:
    void func_00159070();
};
extern cAIUnknown3211A8 D_003211A8;

// Unnamed functions of the game's own code the AI calls.
void func_0013BAD8(const char* name);
void func_00181D50(cAIUnknown730* game);
void func_00191278(cAIUnknown40* net);
void func_00191230(cAIUnknown40* net);
void func_00193C98(cAIUnknown40* net);
void func_00180B58(cAIUnknown730* game);
void func_001FF2B0(cAIUnknown72C* obj, float value);
int* func_00169B60(void* list, int* count);
const char* func_00169BB8(void* list);
// Unnamed globals the AI code reads.
class cBXAudio;
extern cBXAudio* D_00343050; // the sound system object
extern char D_0032EDC0[]; // a list object
extern int D_0032E5EC;
// A record of the table at 0x332F28 (0x1C bytes).
class tAIUnknownRecord {
public:
    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ char Unknown10[0xC];
};
extern tAIUnknownRecord D_00332F28[];
void func_001147F8();
extern int D_0032DE8C; // the current mode number (0-9)
extern int D_00337C68;
extern int D_00337C6C;
// A table of entries of 0x84 bytes at 0x27E0 (unnamed).
class tAIUnknownEntry {
public:
    /* 0x00 */ char Unknown00[0x38];
    /* 0x38 */ int Unknown38;
    /* 0x3C */ char Unknown3C[4];
    /* 0x40 */ int Unknown40;
    /* 0x44 */ int Unknown44;
    /* 0x48 */ char Unknown48[0x1D];
    /* 0x65 */ signed char Unknown65;
    /* 0x66 */ char Unknown66[0x1E];
};
// The array at 0x320C of the table: the rest of the table is unknown.
class tAIUnknown320C {
public:
    /* 0x00 */ char Unknown00[0x1C];
    /* 0x1C */ int Values[2];
};
// The part of the table that starts at 0x27DC: the retail code addresses the count, the entries and the
// values after them from one base.
class tAIUnknownRoster {
public:
    /* 0x000 */ int Count; // the number of entries
    /* 0x004 */ tAIUnknownEntry Entries[6];
    /* 0x31C */ int Unknown31C; // an index into D_00332F28
    /* 0x320 */ int Unknown320; // a mode (3 and 5 read D_00332F28)
    /* 0x324 */ int Unknown324; // a random seed (BXrand)
    /* 0x328 */ char Unknown328[0x708];
};
class tAIUnknownTable {
public:
    void func_00161840();
    void func_00163980();
    void func_00163AB0();
    void func_00166550(int arg);
    void func_00114F70();

    /* 0x0000 */ char Unknown0000[0x27DC];
    /* 0x27DC */ tAIUnknownRoster Roster;
    /* 0x320C */ tAIUnknown320C Unknown320C;
    /* 0x3230 */ char Unknown3230[0x30];
    /* 0x3260 */ int Unknown3260;
};
extern tAIUnknownTable D_0032B390;
void func_0016C228(tAIUnknown320C* out, int count, tAIUnknownEntry* entries);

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

// The AI's players (unnamed): each one leads to its rider, and through it to its entry of the table.
class cAIUnknownPlayer {
public:
    /* 0x0 */ cAIUnknownBoarder* Unknown0;
    /* 0x4 */ char Unknown4[0x86C];
    /* 0x870 */ cLessonRiderLink* Unknown870;
};

// Two RTTI classes a cAI holds (their code is in other units): an asynchronous big-file loader (0x14 bytes,
// vtable pointer last) and the wipe-out recovery control (0x3D4 bytes: a vtable pointer at 4 and twelve slots).
class cAsyncBigFile {
public:
    cAsyncBigFile();
    virtual ~cAsyncBigFile();
    virtual void func_0023BE90();
    virtual void func_0023BEA0();
    virtual void func_0023BE98();
    virtual void func_0023BEA8();

    /* 0x00 */ char Unknown00[0x10];
};
class cWipeOutRecoverControl {
public:
    cWipeOutRecoverControl();
    ~cWipeOutRecoverControl();

    /* 0x00 */ char Unknown00[0x3D4];
};

// The AI manager. Size 0x504 or more; the virtuals after slot 8 are its own.
class cAI : public cBxObjNode, public cAIState {
public:
    cAI(int bucket);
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
    void forceAIState(tAIState state);
    int func_00112848();
    void func_00113A88();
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
    /* 0x6C */ void* Unknown6C[4];
    /* 0x7C */ int Unknown7C; // a count (of Unknown8C)
    /* 0x80 */ char Unknown80[8];
    /* 0x88 */ int Unknown88; // a count (the array at 0xC4 and the table D_0032B390 have this many entries)
    /* 0x8C */ cAIUnknownPlayer* Unknown8C[4];
    /* 0x9C */ cAIUnknownPlayer* Unknown9C[6];
    /* 0xB4 */ cAIUnknownPlayer* UnknownB4[4];
    /* 0xC4 */ cAIUnknownBoarder* Boarders[6]; // the riders, Unknown88 of them
    /* 0xDC */ int UnknownDC;
    /* 0xE0 */ int UnknownE0;
    /* 0xE4 */ int UnknownE4[6];
    /* 0xFC */ cAsyncBigFile AsyncFile0;
    /* 0x110 */ cAsyncBigFile AsyncFile1;
    /* 0x124 */ cWipeOutRecoverControl RecoverControl;
    /* 0x4F8 */ int Unknown4F8;
    /* 0x4FC */ int Unknown4FC;
    /* 0x500 */ int Unknown500;
};

#endif /* AI_AI_H */
