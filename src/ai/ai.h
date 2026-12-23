#ifndef AI_AI_H
#define AI_AI_H

#include "math/vector.h"
#include "ai/animbank.h"
#include "path/pathsys.h"
#include "ai/skelsequence.h"
#include "math/eamath.h"
#include "math/matrix.h"
#include "object/broadphasebox.h"

class cDebugMenu;
class cPS2GraphicsMan;
union tComputerInput;
struct tAIUnknownWipeOut;

// The AI manager and its state handlers. Only what decompiled code uses is declared; the members and layouts
// are Tricky's (older than SSX 3's: states 1-11, the node header of a cBxObjNode in front).

#include "bx/bxobjnode.h"
#include "bx/appman.h"
#include "util/menu.h"
#include "main/gamedata.h"
#include "ui/overlayman.h"
#include "_Unknown/tu_00201B50.h"
#include "_Unknown/tu_00203E98.h"
#include "ai/boarderstate.h"
#include "ai/trickname.h"
#include "_Unknown/tu_00168720.h"
#include "intersect/worldboarder.h"

class cAI;
class cVideoStreamMan;
class cParticleMan;
class cLessonMan;
class cAIWorld;
class cAIUnknownPlayer;
class cLessonRiderLink;
struct tComputerInput; // defined in _Unknown/tu_00138210.cpp
class cUnknownTextTable;
class tSequenceAnim;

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
    void func_001147F8();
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

    int func_00112AF0(cAI& ai);

    /* 0x4 */ int State; // the step of the sequence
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
    void func_00115100(cAI& ai);
    void func_00115A80(cAI& ai);
    virtual void OnGainState(cAI& ai);
    virtual void OnLoseState(cAI& ai);
    virtual void OnUpdate(cAI& ai);
};

class cEndRaceHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
    virtual void OnLoseState(cAI& ai);
    virtual void OnUpdate(cAI& ai);

    void func_00115A30(cAI& ai);
    void func_00113BF0(cAI& ai);
    void func_00113C60(cAI& ai);
    void func_00113CE8(cAI& ai);
    void func_00113D58(cAI& ai);

    /* 0x4 */ int Unknown04; // the step of the sequence
    /* 0x8 */ int Unknown08; // the camera animations to play first and second (tRaceLoadList modes, 0x10 for none)
    /* 0xC */ int Unknown0C;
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

// What the camera code reads from the camera files (RTTI name; type-info function 0x16DCE8, vtable 0x37F350).
class cOfflineObject {
public:
    virtual ~cOfflineObject();
    // The record with this name and kind of the first camera file that has it; the second adds a suffix to the name.
    void* func_0016E518(const char* name, int kind);
    void* func_0016E588(const char* name, const char* suffix, int kind);
};
// Where and how a camera looks (unnamed, 0x58 bytes).
struct tCamShot {
    /* 0x00 */ t3Vector Unknown00;
    /* 0x0C */ float Unknown0C;
    /* 0x10 */ float Unknown10;
    /* 0x14 */ float Unknown14;
    /* 0x18 */ float Unknown18;
    /* 0x1C */ float Unknown1C;
    /* 0x20 */ float Unknown20;
    /* 0x24 */ t3Vector Unknown24;
    /* 0x30 */ int Unknown30;
    /* 0x34 */ int Unknown34;
    /* 0x38 */ int Unknown38;
    /* 0x3C */ void* Unknown3C; // or another type than the three before it: retail copies it out of their order
    /* 0x40 */ int Unknown40;
    /* 0x44 */ float Unknown44;
    /* 0x48 */ float Unknown48;
    /* 0x4C */ float Unknown4C;
    /* 0x50 */ float Unknown50;
    /* 0x54 */ int Unknown54;

    tCamShot()
    {
        Unknown0C = 0.0f;
        Unknown10 = 0.0f;
        Unknown14 = 0.0f;
        Unknown18 = 1.6f;
        Unknown1C = 100.0f;
        Unknown20 = 0.0f;
        Unknown00 = t3Vector(0.0f, 0.0f, 0.0f);
        Unknown30 = 0;
        Unknown54 = 0;
    }
};
// What a camera can follow (unnamed): a rider and a position.
struct tCamTarget {
    /* 0x00 */ cBoarder* Boarder;
    /* 0x04 */ char Unknown04[0x1C];
};
// The second part of a camera's data, at 0x120 of it (unnamed).
// Descriptive name: what a camera's look half holds; func_00175450 copies the whole of it.
struct tCamLookValues {
    /* 0x00 */ char Unknown00[0x20];
    /* 0x20 */ float Unknown20;
    /* 0x24 */ char Unknown24[0x1C];
    /* 0x40 */ int Unknown40;
};

// The second part of a camera's data, at 0x120 of it (unnamed).
struct tCamLook {
    void func_001722E8(tCamShot* shot, tCamTarget* targets, int arg2, float* arg3, int arg4, int arg5, float arg6);
    void func_001730C0(float x, float y, float z, float value);

    /* 0x00 */ tCamLookValues Unknown00;
    /* 0x44 */ tCamLookValues* Unknown44;
};

// Descriptive name: what a camera's position half holds; func_00175450 copies the whole of it.
struct tCamDataValues {
    /* 0x000 */ char Unknown000[0xB8];
    /* 0x0B8 */ float Unknown0B8;
    /* 0x0BC */ char Unknown0BC[8];
    /* 0x0C4 */ float Unknown0C4;
    /* 0x0C8 */ char Unknown0C8[4];
    /* 0x0CC */ float Unknown0CC;
    /* 0x0D0 */ char Unknown0D0[0xC];
    /* 0x0DC */ float Unknown0DC;
    /* 0x0E0 */ char Unknown0E0[0x20];
    /* 0x100 */ float Unknown100;
    /* 0x104 */ char Unknown104[0x18];
};

// The first part of a camera's data (unnamed): it reaches its values through the pointer.
struct tCamData {
    void func_0016E8F0(float first, float second);
    void func_001703A0(float x, float y, float z);
    void func_0016E900(tCamShot* shot, tCamTarget* targets, int arg2, float* arg3);

    /* 0x000 */ tCamDataValues Unknown000;
    /* 0x11C */ tCamDataValues* Unknown11C;
};
// The two parts a CamCamera points to (unnamed): func_001786D0 copies them one by one.
struct tCamDataPair : tCamData {
    /* 0x120 */ tCamLook Unknown120;
    /* 0x168 */ float Unknown168;
};
// The camera of a name (RTTI name; vtable 0x37F558).
class CamCamera : public cOfflineObject {
public:
    CamCamera(const char* name);
    virtual ~CamCamera();
    tCamData* func_0016DDA8();
    tCamLook* func_0016DDB8();

    /* 0x4 */ tCamDataPair* Data;
};
// The camera path of a name (RTTI name; type-info function 0x171388, vtable 0x3814C0).
class CamPath : public cOfflineObject {
public:
    CamPath(const char* name);
    virtual ~CamPath();
    void func_00170510(tCamTarget* targets);
    tCamShot func_00170CA8(tCamTarget* targets, int* ended);

    /* 0x04 */ int Unknown04;
    /* 0x08 */ float Unknown08;
    /* 0x0C */ float Unknown0C;
    /* 0x10 */ t3Vector Unknown10;
    /* 0x1C */ float Unknown1C;
    /* 0x20 */ int Unknown20;
    /* 0x24 */ void* Unknown24;
};
// One of the riders a camera scene places (descriptive name).
struct tCamSceneActor {
    /* 0x00 */ char Name[16]; // of its animation
    /* 0x10 */ int Unknown10; // whether the entry is used
    /* 0x14 */ int Who; // descriptive name: which rider it is
    /* 0x18 */ int Unknown18;
    /* 0x1C */ int Unknown1C; // the stage area its position is relative to (func_001777D0's which), 0 for none
    /* 0x20 */ t3vect Position;
    /* 0x2C */ float Angle;
};

// The camera scene of a name (RTTI name; type-info function 0x1721E8, vtable 0x382180).
class CamScene : public cOfflineObject {
public:
    CamScene(const char* name);
    virtual ~CamScene();
    int func_00172100(int index, t4Vector* position, float* angle);

    /* 0x4 */ int Unknown4;
    /* 0x8 */ tCamSceneActor* Actors; // eight of them
};
// CamAnimation derives from cOfflineObject (RTTI at 0x16DC68). Its vtable is at 0x37EE70.
class CamAnimation : public cOfflineObject {
public:
    CamAnimation(const char* name);
    CamAnimation(const char* name, const char* suffix);
    virtual ~CamAnimation();
    void func_0016DA10(int rider, bool flag, const t4Vector& position, float value);
    void func_0016DAA8();
    bool func_0016DB88();

    /* 0x04 */ int* Animations;
    /* 0x08 */ int Index;
    /* 0x0C */ int Rider;
    /* 0x10 */ int Unknown10;
    /* 0x14 */ int Unknown14;
    /* 0x20 */ t4Vector Position;
    /* 0x30 */ float Unknown30;
};

// One thing a camera script does at its time (descriptive name): what it is depends on Type.
struct tCamDirectorCue {
    /* 0x00 */ char Name[16];
    /* 0x10 */ int Type;
    /* 0x14 */ int Unknown14;
    /* 0x18 */ float Unknown18;
    /* 0x1C */ float Unknown1C;
    /* 0x20 */ float Start; // in seconds from the start of the script
    /* 0x24 */ float End;
    /* 0x28 */ int Unknown28;
};

// A camera script (descriptive name).
struct tCamDirectorData {
    /* 0x000 */ tCamDirectorCue Cues[20];
    /* 0x370 */ int Count;
};

// The camera script of a name (RTTI name; vtable 0x380200).
class CamDirector : public cOfflineObject {
public:
    CamDirector(const char* name);
    virtual ~CamDirector();

    /* 0x4 */ tCamDirectorData* Data;
};

// How far the camera has got in a director's list (unnamed).
struct tCamProgress {
    /* 0x00 */ float Time;
    /* 0x04 */ char Name[16];
    /* 0x14 */ int Index;
};
// The camera in each player view. Its destructor installs the cBxCamera vtable at 0xEB8.
// A region of the camera file (unnamed): the cameras for its ways in, and which riders it takes.
struct tCamRegionData {
    /* 0x000 */ char Unknown000[0x120];
    /* 0x120 */ char Unknown120[15];
    /* 0x12F */ char Unknown12F[15];
    /* 0x13E */ char Unknown13E[22];
    /* 0x154 */ int Unknown154; // an index into cBxCamera's targets
    /* 0x158 */ int Unknown158;
    /* 0x15C */ int Unknown15C;
    /* 0x160 */ int Unknown160;
    /* 0x164 */ int Unknown164;
    /* 0x168 */ int Unknown168;
    /* 0x16C */ int Unknown16C;
    /* 0x170 */ short Unknown170;
    /* 0x172 */ short Unknown172;
};

// The class whose vtable is at 0x00381B20 (RTTI name).
class CamRegion : public cOfflineObject {
public:
    CamRegion(tCamRegionData* data) { Data = data; }
    virtual ~CamRegion();
    int func_00171E28(tCamTarget* targets, tCamTarget* others, int kind);
    // Descriptive names: whether the region counts in a race of one, and in one of two in mode 7. Inlines, as retail
    // compares their results with 1 and with the number at 0x00337774.
    bool forOne() const { return Data->Unknown164 != 0; }
    bool forTwo() const { return Data->Unknown168 != 0; }

    /* 0x4 */ tCamRegionData* Data;
};

class cBxCamera {
public:
    cBxCamera();
    virtual ~cBxCamera();
    virtual void func_00177078();
    void func_00175C70();
    void func_00175E88(const char* name);
    void func_00175EB8(int arg);
    void func_00174C98(const char* name);
    void func_00175F50();
    void func_00176850(tCamDirectorCue* cue);
    void func_00176F38();
    void func_00177020();
    int func_00177DA8();
    int func_00177DD0();
    void func_00175DE0(const char* name, int arg);
    int func_00175E50();
    void func_00173A88();
    void func_00173A98();
    const tCamShot& func_00173C18(); // the one at 0x42C, of the camera at 0x3368B0 when D_00337774 is set
    int func_00173E08(); // 0 to 3 from Unknown428
    void func_00173E70(int back);
    void func_00173C50(cBoarder* rider);
    void func_00173EB0(int value);
    void func_00177DB0();
    void func_001776D0(int mode);
    void func_001776F0(int value);
    void func_00174010();
    void func_00174238();
    void func_00174B38();
    void func_00174C58(CamCamera& camera);
    void func_00174C70(const char* name);
    int func_00174D28(const char* from, const char* to, float amount);
    int func_00175450(const char* from, const char* to, int arg, float amount);
    int func_00175A08(const char* from, const char* to, float start, float time, float end, int type, int flag, int arg);
    void func_00175BA0(const char* name, float value, int arg);
    void func_00175CB0();
    void func_00177640(int back);
    void func_00177758(float first, float second);

    /* 0x000 */ char Unknown000[4];
    /* 0x004 */ int Unknown004;
    /* 0x008 */ int Unknown008;
    /* 0x00C */ int Unknown00C;
    /* 0x010 */ float Unknown010;
    /* 0x014 */ int PreviousMode;
    /* 0x018 */ int Unknown018;
    /* 0x01C */ int Unknown01C;
    /* 0x020 */ float Unknown020;
    /* 0x024 */ char Name[16];
    /* 0x034 */ int Unknown034;
    /* 0x038 */ int Unknown038;
    /* 0x03C */ int Unknown03C;
    /* 0x040 */ int Unknown040;
    /* 0x044 */ int Unknown044;
    /* 0x048 */ int Unknown048;
    /* 0x04C */ tCamProgress Unknown04C;
    /* 0x064 */ tCamProgress Unknown064[16]; // the ones to return to; Unknown048 is their count
    /* 0x1E4 */ int Unknown1E4;
    /* 0x1E8 */ CamPath Unknown1E8;
    /* 0x210 */ int Unknown210;
    /* 0x214 */ CamScene Unknown214;
    /* 0x220 */ CamAnimation Resources[8];
    /* 0x420 */ int Unknown420;
    /* 0x424 */ float Unknown424;
    /* 0x428 */ int Mode;
    /* 0x42C */ tCamShot Unknown42C;
    /* 0x484 */ tCamShot Unknown484;
    /* 0x4DC */ t3Vector Unknown4DC;
    /* 0x4E8 */ tCamTarget Unknown4E8[26];
    /* 0x828 */ tCamTarget Unknown828[26];
    /* 0xB68 */ tCamTarget UnknownB68[26];
    /* 0xEA8 */ int UnknownEA8;
    /* 0xEAC */ int UnknownEAC;
    /* 0xEB0 */ int UnknownEB0;
    /* 0xEB4 */ int UnknownEB4;
    /* 0xEB8 */ // vtable pointer
};
// What the application keeps at 0x72C (unnamed).
class cAIUnknown72C {
public:
    cAIUnknown72C();
    void func_001FF4C8(float value);
    void func_001FECE8();
    void func_001FF000();

    /* 0x00 */ char Unknown00[0x7C];
};
class cBoarderHandler;

// A set of bone matrices of what the rider keeps at 0x79C.
class cAIUnknown3CF8 {
public:
    /* 0x0 */ char Unknown0[4];
    /* 0x4 */ t4Matrix* Unknown4;
};

// One of the skeletons the rider's sequences move (unnamed): it takes up to ten animations at a time.
class cAIUnknown7C0 {
public:
    void func_00202868();
    void func_00202930(tSequenceAnim* anim, float frame, float weight, int arg, float value, int count);
    void func_00202990();

    /* 0x000 */ char Unknown000[0x28C];
    /* 0x28C */ int Unknown28C; // the count of the animations
    /* 0x290 */ tSequenceAnim* Unknown290[10];
    /* 0x2B8 */ float Unknown2B8[10];
    /* 0x2E0 */ float Unknown2E0[10];
    /* 0x308 */ float Unknown308[10];
    /* 0x330 */ int Unknown330[10];
    /* 0x358 */ int Unknown358[10];
    /* 0x380 */ char Unknown380[4];
    /* 0x384 */ int Unknown384; // which of an animation's children it takes (tSequenceFrames's Unknown08)
    /* 0x388 */ void* Unknown388;
    /* 0x38C */ int Unknown38C;
    /* 0x390 */ char Unknown390[4];
};

// What the rider keeps at 0x79C: a pair of timers first (the size of the object isn't known).
class cAIUnknown79C {
public:
    cAIUnknown79C();
    ~cAIUnknown79C();
    void func_00123060(int first, int second);
    void func_002070A8();
    void func_002083D8(t4Matrix* matrix);
    void func_002083E8(t4Matrix* matrix);

    /* 0x00 */ cAIUnknown79CTimer First;
    /* 0x10 */ cAIUnknown79CTimer Second;
    /* 0x0020 */ int Unknown20; // the count of Unknown24
    /* 0x0024 */ cAIUnknown7C0 Unknown24[1]; // how many it has room for isn't known
    /* 0x03B8 */ char Unknown3B8[0x3940];
    /* 0x3CF8 */ cAIUnknown3CF8* Unknown3CF8;
    /* 0x3CFC */ cAIUnknown3CF8* Unknown3CFC;
};
// What a rider keeps at 0x57B0 (unnamed; its size isn't known, 0x70 bytes reach the next one).
class cAIUnknown57B0 {
public:
    cAIUnknown57B0();
    ~cAIUnknown57B0() {}
    // Descriptive name. In line in the rider's constructor (__8cBoarder), which stores through a pointer to this
    // object kept in a register: a direct store to the rider's member doesn't give that.
    void setRider(cBoarder* rider) { Unknown60 = rider; }
    void func_00123F08(cBxReplayFrame* frame);
    void func_00123F30(cBxReplayFrame* frame);

    /* 0x00 */ char Unknown00[0x8];
    /* 0x08 */ float Unknown08; // read by the audio (cBXAudio::GetCrowdTrickLevel)
    /* 0x0C */ char Unknown0C[0x38];
    /* 0x44 */ float Unknown44; // the audio reads it at the rider's 0x57F4 (func_002174F8)
    /* 0x48 */ char Unknown48[0x4];
    /* 0x4C */ float Unknown4C; // the audio fades the music over it and Unknown50 (func_0021B828)
    /* 0x50 */ float Unknown50;
    /* 0x54 */ char Unknown54[0xC];
    /* 0x60 */ cBoarder* Unknown60; // the rider
    /* 0x64 */ char Unknown64[0xC];
};
// descriptive name
struct tRiderScoreEvent {
    tRiderScoreEvent() { Type = 0; }

    /* 0x00 */ int Type;
    /* 0x04 */ char Unknown04[0x10];
};

// The counts of a rider's run (unnamed): the part at 0x74 of cAIUnknown5820, cleared in one go.
struct tAIUnknown5894 {
    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ char Unknown10[4];
    /* 0x14 */ int Unknown14;
    /* 0x18 */ int Unknown18;
    /* 0x1C */ char Unknown1C[4];
    /* 0x20 */ int AwardPoints;
    /* 0x24 */ int Awards500;
    /* 0x28 */ int Awards2000;
    /* 0x2C */ int Awards5000;
    /* 0x30 */ int Unknown30;
    /* 0x34 */ int Unknown34;
    /* 0x38 */ int Unknown38;
    /* 0x3C */ int Unknown3C;
    /* 0x40 */ int Unknown40;
    /* 0x44 */ int Unknown44;
    /* 0x48 */ int Unknown48;
    /* 0x4C */ char Unknown4C[0xC];
    /* 0x58 */ float Unknown58;
    /* 0x5C */ char Unknown5C[8];
    /* 0x64 */ float Unknown64;
    /* 0x68 */ float Unknown68;
    /* 0x6C */ float Unknown6C;
    /* 0x70 */ int Unknown70;
    /* 0x74 */ tTrickNameDef Unknown74; // the trick Unknown70 was scored by
    /* 0x7C */ int Unknown7C;
    /* 0x80 */ int Unknown80;
    /* 0x84 */ char Unknown84[0x38];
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
    int func_00155588();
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
    void func_00155EE8(int type);
    void func_00156050(int type);
    void func_00156148(int type, float value);
    float func_00156568(int type);
    float func_00156618(int arg1, int rail, int arg3, int arg4);
    void func_00156898();
    int func_001568B0(int count);
    void func_00157008();
    int func_00157198(int angle);
    int func_00157088(const tTrickNameDef* trick, int arg);
    int func_00157268(const tTrickNameDef* trick);
    int func_00157490(tTrickNameDef* trick, int arg2, int type, int arg4);
    int func_00157C50();
    void func_001579E0(const tTrickNameDef* trick);
    void func_001571E0(int type);
    void func_00157330(int type, int value, int arg, float duration);

    /* 0x000 */ char Unknown00[0xC];
    /* 0x00C */ int Unknown0C;
    /* 0x010 */ int Unknown10;
    /* 0x014 */ int Unknown14;
    /* 0x018 */ int Unknown18;
    /* 0x01C */ int Unknown1C;
    /* 0x020 */ int Unknown20;
    /* 0x024 */ float Score;
    /* 0x028 */ float Multiplier;
    /* 0x02C */ float Unknown2C;
    /* 0x030 */ int Angle30;
    /* 0x034 */ int Angle34;
    /* 0x038 */ int Unknown38;
    /* 0x03C */ int Unknown3C;
    /* 0x040 */ int Unknown40;
    /* 0x044 */ int Unknown44;
    /* 0x048 */ int Best48;
    /* 0x04C */ int Best4C;
    /* 0x050 */ float Unknown50;
    /* 0x054 */ float Unknown54;
    /* 0x058 */ int Unknown58;
    /* 0x05C */ int Unknown5C;
    /* 0x060 */ int Unknown60[3];
    /* 0x06C */ char Unknown6C[8];
    /* 0x074 */ tAIUnknown5894 Unknown74;
    /* 0x130 */ char Unknown130[0x28];
    /* 0x158 */ int Unknown158;
    /* 0x15C */ tRiderScoreEvent Events[12];
    /* 0x24C */ int Unknown24C;
    /* 0x250 */ char Unknown250[0x70];
};
void func_001507E8(void* object, t4vect* first, t4vect* second);
// What a rider holds at 0x46C0 (unnamed); func_0015F7C8 walks its world at 0x24. The rider's constructor builds
// the next object at 0x4838, so it is at most 0x178 bytes.
class cAIUnknown46C0 {
public:
    cAIUnknown46C0();
    void func_0015F7C8();
    void func_0015EE30();
    void func_0015F700();
    void func_0015F300(cBoarderSequence* sequence);
    void func_0015F390(float value);
    void func_0015F440(cBoarderSequence* sequence, float delta);
    void func_00160058(cBxReplayFrame* frame);
    void func_001600D0(cBxReplayFrame* frame);
    float func_0015FE70(int arg);

    void func_0015F020();
    int func_0015EEC0(int layer);
    int func_0015F060(cBoarderSequence* sequence, tSkelSequenceList* list, int id, int offset, int start);
    void func_0015F5B8(cBoarderSequence* sequence);
    t4Vector func_0015FA40(int layer);
    int func_0015FB08(int id);
    void func_0015FBB8(int id, int mark);
    int func_0015FCF8(int id, int arg, int frames);
    int func_0015FDD0(int layer);
    float func_0015FDE0(int mark, int layer);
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
    int func_00161360(cBoarderSequence* sequence);
    int func_001613A0(cBoarderSequence* sequence);
    int func_00161400(cBoarderSequence* sequence);
    int func_00161528(cBoarderSequence* sequence);
    int func_00161568(cBoarderSequence* sequence);
    int func_001615A8(cBoarderSequence* sequence);
    int func_001615E8(cBoarderSequence* sequence);
    int func_00161640(cBoarderSequence* sequence, int id);

    /* 0x000 */ int StateSize;
    /* 0x004 */ int StateMarker;
    /* 0x008 */ int SequenceIds[3];
    /* 0x014 */ int Unknown014;
    /* 0x018 */ float Unknown018;
    /* 0x01C */ int Unknown01C;
    /* 0x020 */ float Unknown020;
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

// Descriptive name: a row of a matrix by value. Retail has the copy in line in functions 0x11A098, 0x11D4E8 and 0x136C48.
inline t4Vector getRow(const t4Matrix& matrix, int row)
{
    t4Vector v = matrix.Rows[row];
    return v;
}

// A matrix of the rider at 0x5760, unnamed: his constructor runs one for each of its rows. Size 0x40.
struct tAIUnknown5760 {
    /* 0x00 */ t4Vector Rows[4];
};

class cBoarder : public cBoarderCache, public cBoarderState {
public:
    cBoarder();
    virtual ~cBoarder();
    virtual void update();
    virtual void func_00116AB8();
    virtual void func_00122E50(tComputerInput* input);
    virtual void func_0011A348(tPathEventNode* event);
    virtual void func_0011A798(int arg, const t4Vector& a, const t4Vector& b);
    virtual void func_0011A7A0(float value);
    virtual float func_00122E20();
    virtual void func_00122D90(int value);
    virtual void func_00122D88(float value);
    virtual void func_00122D80(float value);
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
    void func_00126FC0();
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
    void func_00118068(cEventPath* first, cAIPath* second);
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
    t4Vector func_00122D98(const t4Vector& vector);
    void func_0011D4E8();
    void func_0011D830(const tAIUnknownWipeOut& wipeOut);
    int func_0011F2A0();
    void func_00116A18(int flag);
    void func_00119BE0(float first, float second);
    void func_00119C90(float first, float second, int third);
    void func_00118090();
    void func_00118298();
    void func_00118610(int leave);
    void func_00118C08(float ahead);
    void func_0011A098(const t4Matrix& start);
    void func_00118830(int arg);
    void func_00119220(float value, int arg);
    void func_00119D30(float first, float second, int third);
    void func_0011A020(float first, float second, int index);
    void func_0011B1F8();
    void func_00117170();
    /* 0x000 */ // vtable pointer (cBoarderCache's)
    /* 0x010 */ // cBoarderState (0x460 bytes; 16-byte aligned)
    /* 0x470 */ cBoarderSphereTree Unknown470;
    /* 0x6E0 */ t4vect Unknown6E0[2]; // the corners the box at 0x700 is set to
    /* 0x700 */ cBroadPhaseBox Unknown700; // its edges follow Unknown6E0
    /* 0x788 */ int Unknown788; // the motion type the sound last started with (cBXAudio::BeginRiderSound, Unknown424's value)
    /* 0x78C */ int Unknown78C; // the same
    /* 0x790 */ int Unknown790; // the surface type the sound last started with
    /* 0x794 */ int Unknown794; // the same
    /* 0x798 */ float Unknown798; // the landing and wipeout sounds take their volume from it
    /* 0x79C */ cAIUnknown79C Unknown79C;
    /* 0x449C */ char Unknown449C[0x214];
    /* 0x46B0 */ int Unknown46B0;
    /* 0x46B4 */ char Unknown46B4[4];
    /* 0x46B8 */ int Unknown46B8;
    /* 0x46BC */ char Unknown46BC[4];
    /* 0x46C0 */ cAIUnknown46C0 Unknown46C0;
    /* 0x4838 */ cAIUnknown4838 Unknown4838;
    /* 0x4AA0 */ t4Matrix Unknown4AA0;
    /* 0x4AE0 */ t4Matrix Unknown4AE0[50];
    /* 0x5760 */ tAIUnknown5760 Unknown5760;
    /* 0x57A0 */ cEventPath* Unknown57A0;
    /* 0x57A4 */ cAIPath* Unknown57A4;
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
#include "ai/boarderhandler.h"

// What the game keeps at 0x30 (unnamed): a list the AI refreshes after the riders.
class cAIUnknown30 {
public:
    ~cAIUnknown30();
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
    /* 0x68 */ int Unknown68; // whether the two texture filter settings below apply
    /* 0x6C */ float Unknown6C;
    /* 0x70 */ int Unknown70;
    /* 0x74 */ float Unknown74;
    /* 0x78 */ int Unknown78;
    /* 0x7C */ char Unknown7C[4];
    /* 0x80 */ float Unknown80; // how much of the colour below the riders' light takes
    /* 0x84 */ t3vect Unknown84;
    /* 0x90 */ float Unknown90; // scales the riders' light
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
};

// descriptive name
struct tGameView {
    /* 0x00 */ tRect Window; // descriptive name: the part of the screen it draws to, in pixels
    /* 0x10 */ cBxCamera* Unknown10;
    /* 0x14 */ cBoarder* Unknown14;
    /* 0x20 */ cAIUnknownView View;

    tGameView() {}
    // Retail copies a view field by field, down to the members of View (func_00180518, func_00180848).
    tGameView(const tGameView& v) : Window(v.Window)
    {
        Unknown10 = v.Unknown10;
        Unknown14 = v.Unknown14;
        View.Position = v.View.Position;
        View.Matrix = v.View.Matrix;
        View.Unknown50 = v.View.Unknown50;
        View.Unknown54 = v.View.Unknown54;
        View.Unknown58 = v.View.Unknown58;
    }
    tGameView& operator=(const tGameView& v)
    {
        Window = v.Window;
        Unknown10 = v.Unknown10;
        Unknown14 = v.Unknown14;
        View.Position = v.View.Position;
        View.Matrix = v.View.Matrix;
        View.Unknown50 = v.View.Unknown50;
        View.Unknown54 = v.View.Unknown54;
        View.Unknown58 = v.View.Unknown58;
        return *this;
    }
};

// The game's state, cGame's first base (RTTI; it has no vtable). Size 8.
class cGameState {
public:
    /* 0x0 */ char Unknown0[8];
};

// The running game (RTTI cGame: cGameState at 0, cGameModule at 8). Size 0x2B0.
// Two of its objects (unnamed): "SnowCache" at 0x24 and "WorldConf" at 0x28.
class cAIUnknown24 {
public:
    void func_002575B0(); // empty

    /* 0x000 */ char Unknown000[0x7D0];
};

class cAIUnknown28 {
public:
    void func_00259028(); // empty

    /* 0x000 */ char Unknown000[0x784];
};

class cCamControl;
class cDebugMenu;

class cAIUnknown730 : public cGameState, public cGameModule {
public:
    cAIUnknown730();
    virtual ~cAIUnknown730();
    virtual void unknownSlot1();
    virtual int unknownSlot2();
    virtual int unknownSlot3();
    virtual void func_00182068();
    virtual void unknownSlot5();
    virtual int unknownSlot6();
    void func_00180A10();
    bool func_0017F1F0(int id); // whether the rider with this id is the one to follow
    void func_00180030(); // makes the cameras
    void func_001802B8(); // deletes them
    void func_00180518(); // puts the view swapped by func_00180848 back
    int func_00180760(); // the view of the leader
    void func_00180848(); // swaps the leader's view with the first
    void func_00180C70();
    void func_00181638();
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
    cCamControl* func_00181B68();
    t4Matrix* func_00181B70(int index);
    t3Vector func_00181B80(const t3Vector& point, int index);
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
    cBoarder* func_00181D00(int index);
    cBoarder* func_00181D10();
    tGameView* func_00181D28();
    tGameView* func_00181D40(int index);
    void func_00181D60();
    int func_00181D70();
    int func_00181D78();
    cUnknown19C788* func_00181D80();
    cUnknown19C788* func_00181D90();
    void func_00181DA0();
    void func_00181DA8();
    int func_00181DB8();
    float func_00181DC0();
    int func_00181DC8();
    void func_00181DD0(int value);
    int func_00181DD8();

    /* 0x0C */ int Unknown0C;
    /* 0x10 */ int Unknown10; // the course's index
    /* 0x14 */ cAIWorld* Unknown14;
    /* 0x18 */ cPreAI* PreAI; // descriptive name
    /* 0x1C */ cAI* Unknown1C; // the AI manager
    /* 0x20 */ cPostAI* PostAI; // descriptive name
    /* 0x24 */ cAIUnknown24* Unknown24;
    /* 0x28 */ cAIUnknown28* Unknown28;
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
    /* 0x58 */ int Unknown58; // set once the loading screen has been made
    /* 0x5C */ tRGB Unknown5C; // the colour the screen is cleared to
    /* 0x68 */ int Unknown68; // the view func_00180848 swapped with the first
    /* 0x6C */ int Unknown6C;
    /* 0x70 */ float Unknown70;
    /* 0x74 */ bool Unknown74; // whether snow falls (the debug menu)
    /* 0x78 */ float Unknown78;
    /* 0x7C */ char Unknown7C[4];
    /* 0x80 */ cParticleMan* ParticleMan;
    /* 0x84 */ cCamControl* CamControl; // descriptive name
    /* 0x88 */ char Unknown88[8];
    /* 0x90 */ tGameView Views[4];
    /* 0x290 */ int CurrentView;
    /* 0x294 */ int Unknown294;
    /* 0x298 */ int Unknown298;
    /* 0x29C */ int Unknown29C;
    /* 0x2A0 */ cDebugMenu* DebugMenu; // descriptive name
};

// Unnamed functions of the game's own code the AI calls.
void func_0013BAD8(const char* name);
void func_00180350(cAIUnknown730* game);
void func_00181D50(cAIUnknown730* game);
void func_00136EA0(cBoarderHandler* object);
cBxCamera* func_00181470(int id);
void func_00180B58(cAIUnknown730* game);
void func_001FF2B0(cAIUnknown72C* obj, float value);

// Unnamed globals the AI code reads.
class cBXAudio;
extern cBXAudio* D_00343050; // the sound system object
void debug_printf(const char* format, ...); // the game's own printf
extern tRaceLoadList D_0032EDC0;
extern int D_0032E5EC;
// A record of the table at 0x332F28 (0x1C bytes).
class tAIUnknownRecord {
public:
    /* 0x00 */ int Unknown00; // the id cAIUnknown64 finds the model by
    /* 0x04 */ const char* Unknown04; // the name the venue screen shows
    /* 0x08 */ char Unknown08[4];
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ const char* Unknown10; // a string read by setTitleString
    /* 0x14 */ const char* Unknown14; // the model's file name
    /* 0x18 */ char Unknown18[4];
};
extern tAIUnknownRecord D_00332F28[];
extern int D_0032DE8C; // the current mode number (0-9)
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


// The AI's players (unnamed): each one leads to its rider, and through it to its entry of the table.
class cAIUnknownPlayer {
public:
    /* 0x0 */ cBoarder* Unknown0;
    /* 0x4 */ char Unknown4[0x86C];
    /* 0x870 */ cLessonRiderLink* Unknown870;
};

// The AI manager. Size 0x504 or more; the virtuals after slot 8 are its own.
class cAI : public cBxObjNode, public cAIState {
public:
    void func_001128B8();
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
    void func_00110980();
    int func_001109B0();
    void func_00110A40();
    int func_00110AB8();
    int func_00110F28(int arg);
    void func_001117F0();
    bool func_001148D0();

    // How many riders there are (SSX 3's inline; its NumberOfRidersAllocated).
    int getNumRiders() const { return Unknown88; }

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
    /* 0x80 */ char Unknown80[4];
    /* 0x84 */ int Unknown84; // a count too: Unknown8C holds Unknown7C + Unknown84 (func_001785C0)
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
    /* 0x124 */ cAsyncBdrLoad Unknown124;
    /* 0x4F8 */ int Unknown4F8;
    /* 0x4FC */ int Unknown4FC;
    /* 0x500 */ int Unknown500;
};

#endif /* AI_AI_H */
