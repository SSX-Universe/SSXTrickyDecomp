#ifndef AI_AI_H
#define AI_AI_H

#include "math/vector.h"
#include "ai/animbank.h"
#include "ai/skelsequence.h"
#include "math/matrix.h"

class cPS2GraphicsMan;

// The AI manager and its state handlers. Only what decompiled code uses is declared; the members and layouts
// are Tricky's (older than SSX 3's: states 1-11, the node header of a cBxObjNode in front).

#include "bx/bxobjnode.h"
#include "bx/appman.h"
#include "main/gamedata.h"
#include "ui/overlayman.h"
#include "ai/boarderstate.h"
#include "intersect/worldboarder.h"

class cAI;
class cBroadPhaseBox;
class cVideoStreamMan;
class cLessonMan;
class cAIWorld;
class cLessonUnknownA4;
class cAIUnknownPlayer;
class cLessonRiderLink;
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
#include "replay/replay.h"

// CamAnimation derives from cOfflineObject (RTTI at 0x16DC68). Its vtable is at 0x37EE70.
class CamAnimation {
public:
    void func_0016DA10(int rider, bool flag, const t4Vector& position, float value);
    void func_0016DAA8();
    bool func_0016DB88();

    /* 0x00 */ char Unknown00[4]; // cOfflineObject vtable pointer
    /* 0x04 */ int* Animations;
    /* 0x08 */ int Index;
    /* 0x0C */ int Rider;
    /* 0x10 */ int Unknown10;
    /* 0x14 */ int Unknown14;
    /* 0x18 */ char Unknown18[8];
    /* 0x20 */ t4Vector Position;
    /* 0x30 */ float Unknown30;
    /* 0x34 */ char Unknown34[0xC];
};

// The camera in each player view. Its destructor installs the cBxCamera vtable at 0xEB8.
class cBxCamera {
public:
    virtual ~cBxCamera();
    void func_00175C70();
    void func_00175E88(const char* name);
    void func_00175EB8(int arg);
    void func_00176F38();
    void func_00177020();
    int func_00177DA8();
    int func_00177DD0();
    void func_00175DE0(const char* name, int arg);
    int func_00175E50();
    void func_00173A98();
    void func_00177DB0();
    void func_001776D0(int mode);
    void func_001776F0(int value);

    /* 0x000 */ char Unknown000[4];
    /* 0x004 */ int Unknown004;
    /* 0x008 */ int Unknown008;
    /* 0x00C */ int Unknown00C;
    /* 0x010 */ char Unknown010[4];
    /* 0x014 */ int PreviousMode;
    /* 0x018 */ char Unknown018[8];
    /* 0x020 */ int Unknown020;
    /* 0x024 */ char Name[16];
    /* 0x034 */ int Unknown034;
    /* 0x038 */ int Unknown038;
    /* 0x03C */ int Unknown03C;
    /* 0x040 */ int Unknown040;
    /* 0x044 */ int Unknown044;
    /* 0x048 */ int Unknown048;
    /* 0x04C */ int Unknown04C;
    /* 0x050 */ char NextName[16];
    /* 0x060 */ int Unknown060;
    /* 0x064 */ char Unknown064[0x180];
    /* 0x1E4 */ int Unknown1E4;
    /* 0x1E8 */ char Unknown1E8[0x28];
    /* 0x210 */ int Unknown210;
    /* 0x214 */ char Unknown214[0xC];
    /* 0x220 */ CamAnimation Resources[8];
    /* 0x420 */ int Unknown420;
    /* 0x424 */ char Unknown424[4];
    /* 0x428 */ int Mode;
    /* 0x42C */ char Unknown42C[0xA84];
    /* 0xEB0 */ int UnknownEB0;
    /* 0xEB4 */ char UnknownEB4[4];
    /* 0xEB8 */ // vtable pointer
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
class cBoarderHandler;
class cBoarderRender;

// Paired records at 0x20 and 0x200 of the rider handler. Size 0x1E0.
struct tBoarderRenderRecord {
    void clear()
    {
        Unknown1C4 = 0;
        Unknown1C0 = 0;
    }

    /* 0x000 */ char Unknown000[0x1C0];
    /* 0x1C0 */ int Unknown1C0;
    /* 0x1C4 */ int Unknown1C4;
    /* 0x1C8 */ char Unknown1C8[0x18];
};

struct tBoarderRenderVector {
    /* 0x00 */ float Values[4];
};

class cAIUnknown5AE0Base {
public:
    void func_0011C648(int state);
    void func_0011C7D8(int state);
    void func_0011C6B0();
    void func_0011C710(int previous);
    void func_0011C840();
    void func_0011C8E8(int previous);
    void func_0011C770();
    void func_0011C9A0();

    /* 0x000 */ cBoarder* Boarder;
    /* 0x004 */ char Unknown004[0x1C];
    /* 0x020 */ tBoarderRenderRecord Unknown020[2];
    /* 0x3E0 */ cBoarderRender* Unknown3E0;
    /* 0x3E4 */ char Unknown3E4[0x1C];
    /* 0x400 */ tBoarderRenderVector Unknown400;
    /* 0x410 */ tBoarderRenderVector Unknown410[3];
    /* 0x440 */ tBoarderRenderVector Unknown440[3];
    /* 0x470 */ tBoarderRenderVector Unknown470;
    /* 0x480 */ char Unknown480[0x30];
    /* 0x4B0 */ char Unknown4B0[0x10];
    /* 0x4C0 */ char Unknown4C0[0x20];
    /* 0x4E0 */ char Unknown4E0[0x10];
    /* 0x4F0 */ char Unknown4F0[0x100];
    /* 0x5F0 */ char Unknown5F0[0x10];
    /* 0x600 */ char Unknown600[0x10];
    /* 0x610 */ char Unknown610[0x20];
    /* 0x630 */ char Unknown630[0x20];
    /* 0x650 */ char Unknown650[0x10];
    /* 0x660 */ char Unknown660[0x10];
    /* 0x670 */ cAIUnknown670 Unknown670;
    /* 0x674 */ char Unknown674[0x1C];
    /* 0x690 */ char Unknown690[0x10];
    /* 0x6A0 */ char Unknown6A0[0x20];
    /* 0x6C0 */ char Unknown6C0[0x10];
    /* 0x6D0 */ char Unknown6D0[0x10];
    /* 0x6E0 */ char Unknown6E0[0x10];
    /* 0x6F0 */ char Unknown6F0[0x10];
    /* 0x700 */ char Unknown700[0x10];
    /* 0x710 */ char Unknown710[0x10];
    /* 0x720 */ char Unknown720[0x20];
    /* 0x740 */ char Unknown740[0x80];
    /* 0x7C0 */ char Unknown7C0[0x10];
    /* 0x7D0 */ char Unknown7D0[0x10];
    /* 0x7E0 */ char Unknown7E0[0x10];
    /* 0x7F0 */ char Unknown7F0[0x10];
    /* 0x800 */ char Unknown800[0x10];
    /* 0x810 */ char Unknown810[0xC];
    /* 0x81C */ float Unknown81C;
    /* 0x820 */ float Unknown820;
    /* 0x824 */ int Unknown824;
    /* 0x828 */ char Unknown828[4];
};
// The rider's handler (RTTI name "15cBoarderHandler", type-info function 0x11F628, vtable 0x3661F0; cPlayer and
// cComputer derive from it). The first base holds the rider pointer and the control objects at 0x480 and after
// (their RTTI names are the control classes the type-info function lists); the vtable belongs to the cBxSortObjNode
// at 0x82C, whose entries adjust `this` back by 0x82C. The virtuals are the ones the vtable overrides.
class cBoarderHandler : public cAIUnknown5AE0Base, public cBxObjNode {
public:
    virtual ~cBoarderHandler();
    virtual void update();
    virtual void func_0017DF00();
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    virtual void readFromReplayFrame(cBxReplayFrame* data);
    void func_001364D0();
    void func_00136E38(t4Matrix* out);
    void func_00136E90();
    tBoarderRenderVector* func_00136FF0(int index);
    tBoarderRenderVector* func_00137000(int index);
    tBoarderRenderVector* func_00137010();
    tBoarderRenderVector* func_00137018();
    void func_00137020();

    /* 0x838 */ char Unknown838[0x28]; // cPlayerState follows at 0x860
};
// One of the pair of timers at 0x79C of the rider (0x10 bytes or more).
class cAIUnknown79CTimer {
public:
    void func_00203E98(int value);

    /* 0x00 */ char Unknown00[0x10];
};
// A pair of timers the rider keeps at 0x79C (the size of the object isn't known beyond them).
class cAIUnknown79C {
public:
    ~cAIUnknown79C();
    void func_00123060(int first, int second);
    void func_002070A8();

    /* 0x00 */ cAIUnknown79CTimer First;
    /* 0x10 */ cAIUnknown79CTimer Second;
};
// What a rider keeps at 0x4838 (unnamed, 0xF28 bytes up to the matrix at 0x5760).
class cAIUnknown4838 {
public:
    ~cAIUnknown4838();

    /* 0x000 */ char Unknown000[0xF28];
};
// What a rider keeps at 0x57B0 (unnamed; its size isn't known, 0x70 bytes reach the next one).
class cAIUnknown57B0 {
public:
    ~cAIUnknown57B0() {}
    void func_00123F08(cBxReplayFrame* frame);
    void func_00123F30(cBxReplayFrame* frame);

    /* 0x00 */ char Unknown00[0x8];
    /* 0x08 */ float Unknown08; // read by the audio (func_0020EA38)
    /* 0x0C */ char Unknown0C[0x38];
    /* 0x44 */ float Unknown44; // the audio reads it at the rider's 0x57F4 (func_002174F8)
    /* 0x48 */ char Unknown48[0x28];
};
struct tRiderScoreEvent {
    /* 0x00 */ int Type;
    /* 0x04 */ char Unknown04[0x10];
};

// Scoring state at rider offset 0x5820. Replay frames store the first 0x24C bytes.
class cAIUnknown5820 {
public:
    cAIUnknown5820();
    ~cAIUnknown5820() {}
    void func_00156DE0(int arg);
    void func_00155D98();
    float func_00155410();
    int func_00155440();
    int func_001554C0();
    char* func_00155538(int* flag);
    void func_00155A20();
    float func_00155AA8();
    float func_00155B10(int points);
    void func_00155BB8(float arg);
    void func_00157980(cBxReplayFrame* frame);
    void func_001579A8(cBxReplayFrame* frame);
    void func_00155CD0(float arg);
    void func_00155C60(int flag, float value);
    void func_00155CA0(int value);
    void func_00155DC8(float value);
    void func_00155E00(int angle);
    void func_00155E68(int angle);
    void func_00156898();
    int func_001568B0(int count);
    void func_00157008();
    int func_00157198(int angle);
    void func_00157330(int type, int value, int arg, float duration);

    /* 0x000 */ char Unknown00[0xC];
    /* 0x00C */ int Unknown0C;
    /* 0x010 */ char Unknown10[0x14];
    /* 0x024 */ float Score;
    /* 0x028 */ float Multiplier;
    /* 0x02C */ float Unknown2C;
    /* 0x030 */ int Angle30;
    /* 0x034 */ int Angle34;
    /* 0x038 */ char Unknown38[8];
    /* 0x040 */ int Unknown40;
    /* 0x044 */ char Unknown44[4];
    /* 0x048 */ int Best48;
    /* 0x04C */ int Best4C;
    /* 0x050 */ char Unknown50[0x24];
    /* 0x074 */ char Unknown74[0x14];
    /* 0x088 */ int Unknown88;
    /* 0x08C */ int Unknown8C;
    /* 0x090 */ char Unknown90[4];
    /* 0x094 */ int AwardPoints;
    /* 0x098 */ int Awards500;
    /* 0x09C */ int Awards2000;
    /* 0x0A0 */ int Awards5000;
    /* 0x0A4 */ int UnknownA4;
    /* 0x0A8 */ int UnknownA8;
    /* 0x0AC */ int UnknownAC;
    /* 0x0B0 */ int UnknownB0;
    /* 0x0B4 */ int UnknownB4;
    /* 0x0B8 */ int UnknownB8;
    /* 0x0BC */ int UnknownBC;
    /* 0x0C0 */ char UnknownC0[0x1C];
    /* 0x0DC */ float UnknownDC;
    /* 0x0E0 */ float UnknownE0;
    /* 0x0E4 */ int UnknownE4;
    /* 0x0E8 */ char UnknownE8[0xC];
    /* 0x0F4 */ int UnknownF4;
    /* 0x0F8 */ char UnknownF8[0x38];
    /* 0x130 */ char Unknown130[0x28];
    /* 0x158 */ int Unknown158;
    /* 0x15C */ tRiderScoreEvent Events[12];
    /* 0x24C */ int Unknown24C;
    /* 0x250 */ char Unknown250[0x70];
};
// What a rider keeps at 0x700 (unnamed, 0x88 bytes): six pointers of it lead into the pair of vectors at 0x6E0 of
// the rider (func_001507E8 sets them from two vectors).
class cAIUnknown700 {
public:
    void func_00123098(t4vect* box);

    /* 0x00 */ char Unknown00[0x88];
};
void func_001507E8(void* object, t4vect* first, t4vect* second);
// What a rider holds at 0x46C0 (unnamed); func_0015F7C8 walks its world at 0x24. The rider's constructor builds
// the next object at 0x4838, so it is at most 0x178 bytes.
class cAIUnknown46C0 {
public:
    void func_0015F7C8();
    void func_0015EE30();
    void func_0015F700();
    void func_0015F300(cBoarderSequence* sequence);
    void func_0015F390(float value);
    void func_0015F440(cBoarderSequence* sequence, float delta);
    void func_00160058(cBxReplayFrame* frame);
    void func_001600D0(cBxReplayFrame* frame);
    float func_0015FE70(int arg);

    int func_0015FCF8(int id, int arg, int frames);
    int func_0015FDD0(int layer);
    float func_0015FEC8(int layer);
    int func_0015FF40(int layer);
    int func_0015FFB8(int bit, int layer);
    int func_00160008(int bit, int layer);
    void func_00161340(cBoarderSequence* sequence, float delta);
    void func_00161348(cBoarderSequence* sequence, float delta);
    void func_00161350(cBoarderSequence* sequence, float delta);
    void func_00161358(cBoarderSequence* sequence, float delta);
    void func_00160680(cBoarderSequence* sequence, float delta);
    void func_001605A0(cBoarderSequence* sequence, float delta);
    void func_00161300(cBoarderSequence* sequence);
    void func_00161118(cBoarderSequence* sequence, float delta);
    void func_00160140(cBoarderSequence* sequence);
    void func_001601D0(cBoarderSequence* sequence);
    void func_00160B20(cBoarderSequence* sequence);
    void func_00160AF0(cBoarderSequence* sequence);
    void func_00161360(cBoarderSequence* sequence);
    void func_001613A0(cBoarderSequence* sequence);

    /* 0x000 */ int StateSize;
    /* 0x004 */ int StateMarker;
    /* 0x008 */ int SequenceIds[3];
    /* 0x014 */ char Unknown014[0x10];
    /* 0x024 */ cBoarder* Unknown24; // the rider
    /* 0x028 */ tSkelSequenceList Layers[3];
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

// Replay frames identify the rider's two records by index in these tables.
class tRiderRecord3C {
public:
    /* 0x00 */ char Unknown00[0x38];
    /* 0x38 */ float Unknown38;
};
class tRiderRecord40 {
public:
    /* 0x00 */ char Unknown00[0x40];
};
class cAIUnknown337FB8 {
public:
    tRiderRecord3C* func_00197EF0();
    tRiderRecord40* func_00197EF8(int index);
    int func_00198688(tRiderRecord3C* record);
    int func_001986D8(tRiderRecord40* record);

    /* 0x00 */ char Unknown00[4];
    /* 0x04 */ tRiderRecord40* Unknown04;
    /* 0x08 */ char Unknown08[4];
    /* 0x0C */ tRiderRecord3C* Unknown0C;
};
extern cAIUnknown337FB8 D_00337FB8;

class cBoarder : public cBoarderCache, public cBoarderState {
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
    virtual void func_00122D88(float value);
    virtual void func_00122D80();
    virtual void func_00122D78();
    virtual void func_00122D70();
    virtual void func_00122D68();
    virtual void func_00122D60();
    void func_00117180();
    void func_00117190();
    bool func_00122CE0(int type);
    float func_00122D00(float from, float to, unsigned char amount);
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
    void func_00118068(tRiderRecord3C* first, tRiderRecord40* second);
    void func_0011F3B8(float value, int flag);
    void func_0011DA40();
    void func_0011E6F8(int amount);
    void func_0011D438();
    void func_0011D038(int first, int second);
    int func_0011F118();
    bool func_0011F350();
    void func_0011F3F8(int flag);
    void func_0011A7A8();
    void func_0011F610(int arg);
    void func_00116A88(int flag);
    void func_0011E988();
    void func_0011E9A0();
    void func_0011AFA8();
    void func_0011AFE8();
    void func_0011E958(float value);
    void func_0011E608(int points);
    cBxCamera* func_0011CA88();
    void func_0011CAE8(const t4Vector& position, const t4Vector& vector, int flag, float value, float arg);
    int func_0011D998();
    int func_0011D9E0();
    bool func_0011F488();
    void func_0011CFF0(float value);
    void func_0011B018(float value);
    void func_0011A840(int arg);
    void func_0011E660(float value);
    void func_0011E8A0(float value);
    bool func_0011CAC0();
    int func_0011D3D8();
    int func_0011D368();
    float func_0011D7B0();
    float func_0011EA00();
    float func_0011E9D8();
    int func_0011EA28();
    void func_0011EA70(cBoarder* other);
    void func_0011EAF8(cBoarder* other);
    void func_0011EBF8(cBoarder* other);
    void func_0011ECF8(cBoarder* other);
    void func_0011EF00(int which);
    void func_0011EFD8();
    float func_001170D0();
    void func_0011F050(cBoarder* other);
    int func_0011F2A0();
    void func_00116A18(int flag);
    void func_00119BE0(float first, float second);
    void func_00119C90(float first, float second, int third);
    void func_00119D30(float first, float second, int third);
    void func_0011A020(float first, float second, int index);
    void func_0011B1F8();
    void func_00117170();
    /* 0x000 */ // vtable pointer (cBoarderCache's)
    /* 0x010 */ // cBoarderState (0x460 bytes; 16-byte aligned)
    /* 0x470 */ cBoarderSphereTree Unknown470;
    /* 0x6E0 */ char Unknown6E0[0x20];
    /* 0x700 */ cAIUnknown700 Unknown700;
    /* 0x788 */ int Unknown788; // the motion type the sound last started with (cBXAudio::BeginRiderSound, Unknown424's value)
    /* 0x78C */ int Unknown78C; // the same
    /* 0x790 */ int Unknown790; // the surface type the sound last started with
    /* 0x794 */ int Unknown794; // the same
    /* 0x798 */ char Unknown798[4];
    /* 0x79C */ cAIUnknown79C Unknown79C;
    /* 0x7BC */ char Unknown7BC[0x3EF4];
    /* 0x46B0 */ int Unknown46B0;
    /* 0x46B4 */ char Unknown46B4[0xC];
    /* 0x46C0 */ cAIUnknown46C0 Unknown46C0;
    /* 0x4838 */ cAIUnknown4838 Unknown4838;
    /* 0x5760 */ t4Matrix Unknown5760;
    /* 0x57A0 */ tRiderRecord3C* Unknown57A0;
    /* 0x57A4 */ tRiderRecord40* Unknown57A4;
    /* 0x57A8 */ char Unknown57A8[8];
    /* 0x57B0 */ cAIUnknown57B0 Unknown57B0;
    /* 0x5820 */ cAIUnknown5820 Unknown5820;
    /* 0x5AE0 */ cBoarderHandler* Unknown5AE0;
    /* 0x5AE4 */ int Unknown5AE4;
    /* 0x5AE8 */ int Unknown5AE8;
    /* 0x5AEC */ int Unknown5AEC;
    /* 0x5AF0 */ int Unknown5AF0;
    /* 0x5AF4 */ char Unknown5AF4[0xC];
};
// What the game keeps at 0x30 (unnamed): a list the AI refreshes after the riders.
class cAIUnknown30 {
public:
    int func_0014FA70(cBroadPhaseBox* box); // adds a node's box to the list (returns its index)
    void func_0014FB38(cBroadPhaseBox* box); // removes it
    void func_0014FE18();
    void func_00150428();
};
// A near/far pair the sky and terrain nodes read (0x60 and 0x64 of what 0x2C of the 0x730 object points to).
class cAIUnknown2C {
public:
    /* 0x00 */ char Unknown00[0x60];
    /* 0x60 */ float Unknown60;
    /* 0x64 */ float Unknown64;
};
// The record getters at 0x181D28 and 0x181D40 use a base of 0x90 and a stride of 0x80.
// The terrain and camera routines take the view starting 0x20 bytes into that record.
class cAIUnknownView {
public:
    /* 0x00 */ t4vect Position;
    /* 0x10 */ t4Matrix Matrix;
    /* 0x50 */ float Unknown50;
    /* 0x54 */ float Unknown54;
    /* 0x58 */ float Unknown58;
    /* 0x5C */ char Unknown5C[4];
};

struct tGameView {
    /* 0x00 */ char Unknown00[0x10];
    /* 0x10 */ cBxCamera* Unknown10;
    /* 0x14 */ cLessonUnknownA4* Unknown14;
    /* 0x18 */ char Unknown18[8];
    /* 0x20 */ cAIUnknownView View;
};

class cAIUnknown730 {
public:
    bool func_0017F078();
    bool func_0017F0F8();
    void func_0017F168(int value);
    void func_0017F1A0(int value);
    bool func_0017F190();
    void func_0017F328();
    void func_0017F390();
    void func_001814C0();
    bool func_001815A0();
    void func_00181878();
    cBoarder* func_001814A8(int index);
    int func_00181B68();
    t4Matrix* func_00181B70(int index);
    t4Matrix* func_00181C08();
    t4Matrix* func_00181C20(int index);
    cBxCamera* func_00181C30();
    cBxCamera* func_00181C48(int index);
    float func_00181C58();
    float func_00181C70(int index);
    void func_00181C80(float value);
    float func_00181C98();
    float func_00181CB0();
    cAIUnknownView* func_00181CC8();
    cAIUnknownView* func_00181CE0(int index);
    void func_00181CF0(int value);
    int func_00181CF8();
    cLessonUnknownA4* func_00181D00(int index);
    cLessonUnknownA4* func_00181D10();
    tGameView* func_00181D28();
    tGameView* func_00181D40(int index);
    void func_00181D60();
    int func_00181D70();
    int func_00181D78();
    int func_00181D80();
    int func_00181D90();
    void func_00181DA0();
    void func_00181DA8();
    int func_00181DB8();
    float func_00181DC0();
    int func_00181DC8();
    void func_00181DD0(int value);
    int func_00181DD8();
    int func_00181DE0();

    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ int Unknown10; // the course's index
    /* 0x14 */ cAIWorld* Unknown14;
    /* 0x18 */ char Unknown18[4];
    /* 0x1C */ cAI* Unknown1C; // the AI manager
    /* 0x20 */ char Unknown20[0xC];
    /* 0x2C */ cAIUnknown2C* Unknown2C;
    /* 0x30 */ cAIUnknown30* Unknown30;
    /* 0x34 */ cLessonMan* LessonMan;
    /* 0x38 */ cOverlayMan* Unknown38;
    /* 0x3C */ int Unknown3C;
    /* 0x40 */ cReplay* Unknown40; // the replay
    /* 0x44 */ cVideoStreamMan* VideoStreamMan; // descriptive name: plays the movies (RTTI of its vtable)
    /* 0x48 */ int Unknown48;
    /* 0x4C */ int Unknown4C;
    /* 0x50 */ int Unknown50;
    /* 0x54 */ int Unknown54;
    /* 0x58 */ char Unknown58[0x10];
    /* 0x68 */ int Unknown68;
    /* 0x6C */ char Unknown6C[8];
    /* 0x74 */ int Unknown74;
    /* 0x78 */ float Unknown78;
    /* 0x7C */ char Unknown7C[8];
    /* 0x84 */ int Unknown84;
    /* 0x88 */ char Unknown88[8];
    /* 0x90 */ tGameView Views[4];
    /* 0x290 */ int CurrentView;
    /* 0x294 */ int Unknown294;
    /* 0x298 */ int Unknown298;
    /* 0x29C */ int Unknown29C;
};

// Unnamed functions of the game's own code the AI calls.
void func_0013BAD8(const char* name);
void func_00181D50(cAIUnknown730* game);
void func_00136E70(cBoarderHandler* object);
void func_00136EA0(cBoarderHandler* object);
cBxCamera* func_00181470(int id);
void func_00180B58(cAIUnknown730* game);
void func_001FF2B0(cAIUnknown72C* obj, float value);
struct tRaceLoadMode {
    /* 0x00 */ int View;
    /* 0x04 */ char Unknown04[0x60];
};

class tRaceLoadList {
public:
    tRaceLoadList();
    ~tRaceLoadList();
    void func_00169688();
    int* func_00169948(int* count);
    int* func_00169B60(int* count);
    const char* func_00169BB8();
    void func_00169BE8(cBoarder* rider, int animation);

    /* 0x000 */ int Mode;
    /* 0x004 */ char Unknown004[0x438];
    /* 0x43C */ tRaceLoadMode* Modes;
    /* 0x440 */ int Sounds[6];
    /* 0x458 */ int Animations[90];
};

// Unnamed globals the AI code reads.
class cBXAudio;
extern cBXAudio* D_00343050; // the sound system object
void debug_printf(const char* format, ...); // the game's own printf
extern tRaceLoadList D_0032EDC0;
extern int D_0032E5EC;
// A record of the table at 0x332F28 (0x1C bytes).
class tAIUnknownRecord {
public:
    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ const char* Unknown10; // a string read by setTitleString
    /* 0x14 */ char Unknown14[8];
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
struct tBigFileRequest;
class cAsyncBigFile {
public:
    cAsyncBigFile();
    virtual ~cAsyncBigFile();
    virtual void func_0023BE90(const char* path, int flags);
    virtual void func_0023BEA0();
    virtual void func_0023BE98();
    virtual void func_0023BEA8();
    virtual int func_0023D080();
    virtual void func_0023C088();
    virtual void func_0023C190(char* dest, const char* path);
    virtual int func_0023C010(const char* path, int flags);
    virtual void func_0023C050(tBigFileRequest* request);
    virtual void func_0023C8D0(int index);
    virtual bool func_0023C370(int index);
    virtual void func_0023C398();
    virtual void func_0023C5C0();
    virtual int func_0023C1D0();
    virtual int func_0023C210(const char* path, int flags, int arg3, int arg4);
    void func_0023C818(int index, void* dest);
    int func_0023C7C8(int index);
    void func_0023D040();
    void func_0023D050();
    int func_0023D058();
    void func_0023D060();
    void func_0023D070();
    int func_0023D078();

    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int Unknown08;
    /* 0x0C */ int Unknown0C;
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
    void func_00112920();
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
