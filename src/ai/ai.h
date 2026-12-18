#ifndef AI_AI_H
#define AI_AI_H

#include "math/vector.h"

class cPS2GraphicsMan;

// The AI manager and its state handlers. Only what decompiled code uses is declared; the members and layouts
// are Tricky's (older than SSX 3's: states 1-11, the node header of a cBxObjNode in front).

#include "bx/bxobjnode.h"
#include "bx/appman.h"
#include "main/gamedata.h"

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
class cBoarder;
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
// What a rider keeps at 0x5AE0 (unnamed): a node of the buckets sits at 0x82C of it. Its first word leads back to
// the rider.
class cAIUnknown670 {
public:
    int func_001065C8();
    int func_001065F0();

    /* 0x0 */ char Unknown00[4]; // the size isn't known
};
class cAIUnknown5AE0Base {
public:
    void func_0011C648(int state);
    void func_0011C7D8(int state);
    void func_0011C6B0();
    void func_0011C710(int previous);
    void func_0011C840();
    void func_0011C8E8(int previous);

    /* 0x000 */ cBoarder* Boarder;
    /* 0x004 */ char Unknown004[0x66C];
    /* 0x670 */ cAIUnknown670 Unknown670;
    /* 0x674 */ char Unknown674[0x1B8];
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
// A pair of timers the rider keeps at 0x79C (the size of the object isn't known).
class cAIUnknown79C {
public:
    void func_00123060(int first, int second);

    /* 0x0 */ char Unknown00[4];
};
// What a rider keeps at 0x5820 (unnamed; the size isn't known).
class cAIUnknown5820 {
public:
    void func_00156DE0(int arg);
    void func_00155D98();
    float func_00155B10();
    void func_00155BB8(float arg);
    void func_00155CD0(float arg);

    /* 0x00 */ char Unknown00[0x88];
    /* 0x88 */ int Unknown88;
};
// What a rider holds at 0x46C0 (unnamed); func_0015F7C8 walks its world at 0x24.
class cAIUnknown46C0 {
public:
    void func_0015F7C8();
    void func_0015EE30();
    void func_0015F700();
    void func_0015F390(float value);
    float func_0015FE70(int arg);

    /* 0x0000 */ char Unknown0000[0x10E0];
    /* 0x10E0 */ int Unknown10E0; // 0x57A0 of the rider
    /* 0x10E4 */ int Unknown10E4;
    /* 0x10E8 */ char Unknown10E8[0x78];
    /* 0x1160 */ cAIUnknown5820 Unknown1160; // 0x5820 of the rider
    /* 0x11EC */ char Unknown11EC[0x234];
    /* 0x1420 */ cAIUnknown5AE0* Unknown1420; // 0x5AE0 of the rider
};
// A rider (what the game's rider list holds). RTTI name "8cBoarder" (type-info function 0x122EB0, vtable
// 0x367640); Tricky's boarder is SSX 3's cRider. Its RTTI bases are cBoarderCache (the vtable pointer at offset
// 0, vtable 0x3676F0, destructor 0x122FF8) and cBoarderState at 0x10 (a cReplayRecordHeader); the members of
// both are listed here as the rider's own for now.
class cBoarderCache {
public:
    virtual ~cBoarderCache();
    virtual void func_00122FF0();
    virtual void func_00122FE8();
    virtual void func_00122FE0();
    virtual void func_00122FD8();
    virtual int func_00122FD0();
    virtual int func_00122FC8();
};
class cBoarder : public cBoarderCache {
public:
    cBoarder();
    virtual ~cBoarder();
    virtual void func_00117198();
    virtual void func_00116AB8();
    virtual void func_00122E50();
    virtual void func_0011A348();
    virtual void func_0011A798();
    virtual void func_0011A7A0();
    virtual float func_00122E20();
    virtual void func_00122D90();
    virtual void func_00122D88();
    virtual void func_00122D80();
    virtual void func_00122D78();
    virtual void func_00122D70();
    virtual void func_00122D68();
    virtual void func_00122D60();
    void func_00117180();
    void func_00117190();
    void func_00129628();
    void func_00126748();
    void func_0011A7B0();
    void func_0011A7D0(int flag);
    void func_0011F608(int arg);
    void func_00116A68(int count, tAIUnknownEntry* entry);
    int func_00122D38();
    void func_00122D40(int value);
    int func_00122D48();
    void func_00122D50(int value);
    int func_00122D58();
    int func_00122E10();
    void func_00122E18(int value);
    int func_00122E30();
    int func_00122E38();
    int func_00122E40();
    int func_00122E48();
    int func_00122E90();
    void func_00122EA8();
    void func_00122E58();
    void func_00122E68();
    bool func_00122E78();
    bool func_00122E98();
    float func_0011EA20();
    bool func_0011F430();
    void func_0011F440(int value);
    int func_0011F468();
    void func_0011E910(float value);
    void func_0011E930(float value);
    void func_00118068(int first, int second);
    void func_0011F3B8(float value, int flag);
    void func_0011F3F8(int flag);
    void func_0011A7A8();
    void func_0011F610(int arg);
    void func_00116A88(int flag);
    void func_0011E988();
    void func_0011E9A0();
    void func_0011AFA8();
    void func_0011AFE8();
    void func_0011E958(float value);
    void func_0011E608();
    int func_0011CA88();
    int func_0011D998();
    int func_0011D9E0();
    bool func_0011F488();
    void func_0011CFF0(float value);
    void func_0011B018(float value);
    void func_0011A840(int arg);
    void func_0011E660(float value);
    void func_0011E8A0(float value);
    /* 0x000 */ // vtable pointer (cBoarderCache's)
    /* 0x004 */ char Unknown004[0x18];
    /* 0x01C */ float Unknown1C;
    /* 0x020 */ char Unknown020[0x4];
    /* 0x024 */ float Unknown24;
    /* 0x028 */ char Unknown028[0x4];
    /* 0x02C */ int Unknown2C;
    /* 0x030 */ int Unknown30;
    /* 0x034 */ float Unknown34;
    /* 0x038 */ int Unknown38;
    /* 0x03C */ int Unknown3C;
    /* 0x040 */ char Unknown040[0x10];
    /* 0x050 */ tAIUnknownSlot Slots[6];
    /* 0x110 */ char Unknown110[0x4];
    /* 0x114 */ char Unknown114[0x18];
    /* 0x12C */ float Unknown12C;
    /* 0x130 */ char Unknown130[0x4];
    /* 0x134 */ float Unknown134;
    /* 0x138 */ float Unknown138;
    /* 0x13C */ int Unknown13C;
    /* 0x140 */ char Unknown140[0x2C];
    /* 0x16C */ int Unknown16C;
    /* 0x170 */ char Unknown170[0x48];
    /* 0x1B8 */ int Unknown1B8;
    /* 0x1BC */ char Unknown1BC[0x2C];
    /* 0x1E8 */ int Unknown1E8;
    /* 0x1EC */ int Unknown1EC;
    /* 0x1F0 */ char Unknown1F0[0x150];
    /* 0x340 */ int Unknown340;
    /* 0x344 */ int Unknown344;
    /* 0x348 */ int Unknown348;
    /* 0x34C */ char Unknown34C[0x34];
    /* 0x380 */ float Unknown380;
    /* 0x384 */ char Unknown384[0x20];
    /* 0x3A4 */ int Unknown3A4;
    /* 0x3A8 */ char Unknown3A8[0x1C];
    /* 0x3C4 */ int Unknown3C4;
    /* 0x3C8 */ char Unknown3C8[0x50];
    /* 0x418 */ int Unknown418;
    /* 0x41C */ int Unknown41C;
    /* 0x420 */ int Unknown420;
    /* 0x424 */ int Unknown424;
    /* 0x428 */ int Unknown428;
    /* 0x42C */ int Unknown42C;
    /* 0x430 */ char Unknown430[0x18];
    /* 0x448 */ float Unknown448;
    /* 0x44C */ int Unknown44C;
    /* 0x450 */ char Unknown450[0x10];
    /* 0x460 */ int Unknown460;
    /* 0x464 */ tAIUnknownEntry* Unknown464;
    /* 0x468 */ char Unknown468[0x334];
    /* 0x79C */ cAIUnknown79C Unknown79C;
    /* 0x7A0 */ char Unknown7A0[0x3F10];
    /* 0x46B0 */ int Unknown46B0;
    /* 0x46B4 */ char Unknown46B4[0xC];
    /* 0x46C0 */ cAIUnknown46C0 Unknown46C0;
    /* 0x5AE4 */ int Unknown5AE4;
    /* 0x5AE8 */ int Unknown5AE8;
    /* 0x5AEC */ int Unknown5AEC;
    /* 0x5AF0 */ int Unknown5AF0;
    /* 0x5AF4 */ char Unknown5AF4[0xC];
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
    cBoarder* func_001814A8(int index);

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
void func_00136E70(cAIUnknown5AE0* object);
void func_00136EA0(cAIUnknown5AE0* object);
int func_00181470(int id);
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
    /* 0x0 */ cBoarder* Unknown0;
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
    /* 0xC4 */ cBoarder* Boarders[6]; // the riders, Unknown88 of them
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
