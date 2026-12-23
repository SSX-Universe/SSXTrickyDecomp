#ifndef AI_AI_H
#define AI_AI_H

// The inline constructors have out-of-line copies in ai/aistate and _Unknown/tu_00114C00.
#pragma interface

#include "math/vector.h"
#include "ai/animbank.h"
#include "path/pathsys.h"
#include "ai/skelsequence.h"
#include "math/eamath.h"
#include "math/matrix.h"
#include "object/broadphasebox.h"

class cDebugMenu;
class cPlayerShadow;
struct tARGB;
class cPS2GraphicsMan;
union tComputerInput;
struct tAIUnknownWipeOut;
struct tCharModel;

// The AI manager and its state handlers. Only what decompiled code uses is declared; the members and layouts
// are Tricky's (older than SSX 3's: states 1-11, the node header of a cBxObjNode in front).

#include "bx/bxobjnode.h"
#include "bx/appman.h"
#include "util/menu.h"
#include "main/gamedata.h"
#include "ui/overlayman.h"
#include "_Unknown/tu_00201B50.h"
#include "_Unknown/tu_00203E98.h"
#include "_Unknown/tu_001FECC8.h"
#include "ai/boarderstate.h"
#include "ai/trickname.h"
#include "ai/aistatehandler.h"
#include "ai/riderscore.h"
#include "_Unknown/tu_00168720.h"
#include "intersect/worldboarder.h"

class cAI;
class cPostAI;
class cPreAI;
class cVideoStreamMan;
class cParticleMan;
class cLessonMan;
class cAIWorld;
class cAIUnknownPlayer;
class cLessonRiderLink;
union tComputerInput; // defined in ai/boarderstate.h or tu_00138210.cpp
class cUnknownTextTable;
class tSequenceAnim;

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

// What the application global holds at 0x730 (unnamed): the running game. Only the pointers the AI follows.
class cBoarder;
class tAIUnknownEntry;
#include "replay/replay.h"

class cBxCamera; // camera/camera.h
class cBoarderHandler;

// Descriptive names: whether an animation is played mirrored.
enum tAnimMirror {
    ANIM_NORMAL = 0,
    ANIM_MIRRORED = 1,
};

// One of the skeletons the rider's sequences move (unnamed): it takes up to ten animations at a time.
class cAIUnknown7C0 {
public:
    // Descriptive name. By value: cSpinControl::loseFocus makes a copy before it takes the height.
    t3Vector getUnknown108() const { return Unknown108; }

    void func_00267F08();
    cAIUnknown7C0() : Unknown380(1.0f), Unknown384(-1), Unknown390(0) {}
    void func_00202868();
    void func_00202930(tSequenceAnim* anim, float frame, float weight, int arg, float value, int count);
    void func_00202990();
    void func_002029D8();
    void func_00202B00();
    // Descriptive name.
    int getNumJoints() { return Unknown388 ? Unknown38C : 0; }

    /* 0x000 */ t3Vector Unknown000[22]; // the joints' angles
    /* 0x108 */ t3Vector Unknown108[22]; // the joints' positions
    /* 0x210 */ float Unknown210[30];    // the morph targets' weights
    /* 0x288 */ int Unknown288;          // set once the weights are filled
    /* 0x28C */ int Unknown28C; // the count of the animations
    /* 0x290 */ tSequenceAnim* Unknown290[10];
    /* 0x2B8 */ float Unknown2B8[10];
    /* 0x2E0 */ float Unknown2E0[10];
    /* 0x308 */ float Unknown308[10];
    /* 0x330 */ tAnimMirror Unknown330[10]; // an enum: func_00202930 stores one without reading the count again
    /* 0x358 */ int Unknown358[10];
    /* 0x380 */ float Unknown380;
    /* 0x384 */ int Unknown384; // which of an animation's children it takes (tSequenceFrames's Unknown08)
    /* 0x388 */ tAnimJoint* Unknown388; // the joints; 0 for a skeleton with weights only
    /* 0x38C */ int Unknown38C;         // how many joints or weights there are
    /* 0x390 */ int Unknown390;
};

// What the rider keeps at 0x79C: a pair of timers first (the size of the object isn't known).
// What the rider keeps at 0x79C: a pair of timers first (0x3F24 bytes, up to the next member).
class cAIUnknown79C {
public:
    cAIUnknown79C();
    ~cAIUnknown79C();
    void func_00123060(int first, int second);
    void func_002070A8();
    void func_00207F18(cPlayerShadow* shadow, const tARGB& colour, const tARGB& colour2);
    void func_002083D8(t4Matrix* matrix);
    void func_002083E8(t4Matrix* matrix);
    void func_002083F8(t4Matrix* matrix, const t4Vector* first, const t4Vector* second);
    t4Vector func_00208398(int part, int index, t4Matrix* matrices);
    void func_00207C30(int index);
    void func_00207E50(int index);
    void func_00208010(int index);
    void func_00208400();
    // Descriptive name. cFE3DCharacter's func_002663F8 needs it for the order of the address (w11).
    cAIUnknown7C0* getSkeleton(int index) { return &Unknown24[index]; }
    // Descriptive name. In line six times in func_00127D08 and about 50 times in the controls at 0x1000B8-0x108378: the bit of one
    // of the skeleton's bones in cAIUnknown46C0's Unknown01C.
    int getMask(int index, int bit) const
    {
        if (index < 0) {
            return 0;
        }
        return 1 << ((Unknown24 + index)->Unknown390 + bit);
    }
    // Descriptive name. In line in functions 0x116AB8 and 0x2021F8, which read it through a pointer to this object.
    int isLoaded() const { return Unknown3F14; }
    void func_00207198(t4Matrix* matrices, float value);
    void func_00207B58(int count); // makes that many models
    void func_00208220(float value);
    void func_002082B8(cAIUnknown4838* textures);
    void func_00208328(cAIUnknown4838* textures);
    // Descriptive names: the rider loader has both inlined (without them its code differs).
    tCharModel* getModels() { return Unknown3F18; }
    void setLoaded(int loaded) { Unknown3F14 = loaded; }
    t4Matrix* getBoneMatrices() { return Unknown3D80; }
    cAIUnknown7C0* getSkeletons() { return Unknown24; }

    /* 0x00 */ cAIUnknown79CTimer First;
    /* 0x10 */ cAIUnknown79CTimer Second;
    /* 0x0020 */ int Unknown20; // the count of Unknown24
    /* 0x0024 */ cAIUnknown7C0 Unknown24[17];
    /* 0x3CF8 */ cUnknown205018* Unknown3CF8[17]; // the parts by their ID, 0 for the ones he doesn't have
    /* 0x3D3C */ int Unknown3D3C[17]; // which of Unknown24 each part is posed with, by its ID, -1 for none
    /* 0x3D80 */ t4Matrix* Unknown3D80; // the bones' matrices
    /* 0x3D84 */ char Unknown3D84[0x190];
    /* 0x3F14 */ int Unknown3F14;
    /* 0x3F18 */ tCharModel* Unknown3F18; // the models, most detailed first
    /* 0x3F1C */ int Unknown3F1C;         // how many there are
    /* 0x3F20 */ tCharModel* Unknown3F20; // the shadow's
};
void func_001507E8(void* object, t4vect* first, t4vect* second);
// What a rider holds at 0x46C0 (unnamed); func_0015F7C8 walks its world at 0x24. The rider's constructor builds
// the next object at 0x4838, so it is at most 0x178 bytes.
class cAIUnknown46C0 {
public:
    cAIUnknown46C0();
    void setGraftingMask(unsigned int mask) { Unknown01C = mask; } // descriptive name
    void setFrameRateFactor(float factor) { Unknown018 = factor; } // SSX 3's name
    void setHeadingOffset(float angle) { Unknown020 = minradian(angle); } // SSX 3's name
    // Descriptive name. In line in cRailSlideControl::gainFocus and function 0x107730, which take the address first.
    void setUnknown014(int value) { Unknown014 = value; }
    void clearGraftingMask() { Unknown01C = 0xFFFFFFFF; } // SSX 3's name
    void func_0015F7C8();
    void func_0015EE30();
    void func_0015F700();
    void func_0015F300(cBoarderSequence* sequence);
    void func_0015F390(float value);
    void func_0015F440(cBoarderSequence* sequence, float delta);
    void func_00160058(cBxReplayFrame* frame);
    void func_001600D0(cBxReplayFrame* frame);
    float func_0015FE70(int arg);
    void func_0015EEF8(float angle);
    void func_0015EF48(int arg);
    void func_0015F050();

    void func_0015F020();
    void func_0015F050();
    void func_0015EF98(int id);
    int func_0015EEC0(int layer);
    void func_0015EEF8(float delta);
    void func_0015EF48(int value);
    void func_0015EF98(int kind);
    void func_0015F050();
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
    /* 0x01C */ unsigned int Unknown01C;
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
    // Descriptive name: the point a distance ahead of the rider, the way he moves. In line in functions 0x118610 and 0x118830:
    // written in place, they drop to 83.9% and 97.6%.
    t4Vector getAhead(float distance) const { return Unknown140 + distance * !Unknown150; }

    cBoarder();
    virtual ~cBoarder();
    virtual void update();
    virtual void func_00116AB8();
    virtual void func_00122E50(tComputerInput* input);
    virtual void func_0011A348(tPathEventNode* event);
    virtual void func_0011A798(const t4Vector& position, const t4Vector& a, const t4Vector& b);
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
    void func_001166F0();
    void func_00123FC8();
    void func_00129500();
    void func_00118F10(float time);
    void func_0011DB00(t4Vector& axis, float& angle);
    void func_00125C48(const t4Vector& vector);
    void func_001267A0(const t4Vector& offset);
    bool func_00128AE8();
    void func_00126948(float value);
    bool func_001272E8(bool start, int tweak);
    void func_00126AC8(float value);
    void func_00126B38(float first, float second);
    void func_00126C00(float value);
    void func_00126C78(float value);
    void func_00126E30();
    void func_00126FC0();
    void func_00127298();
    int func_001272E8(bool arg1, int arg2);
    void func_00127918(float x, float y);
    void func_00127D08();
    void func_00127E80();
    void func_00128150();
    void func_00128470();
    void func_001284E0(float value);
    void func_00128E20();
    void func_00128E90(const t4Vector& axis, float angle);
    void func_00129008();
    void func_0012AE18(float value);
    void func_0012B340(t4Vector& position, t4Vector& velocity, float time, int fine);
    bool func_0012BA78(const t4Vector& normal, float& angle, float& turn);
    void func_0012BEE0();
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
    void func_0011D038(bool first, bool second);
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
    /* 0x46C0 */ cAIUnknown46C0 Unknown46C0;
    /* 0x4838 */ cAIUnknown4838 Unknown4838;
    /* 0x4A60 */ t4Matrix Unknown4A60;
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

#include "main/game.h"

// Unnamed functions of the game's own code the AI calls.
void func_0013BAD8(const char* name);
void func_00180350(cGame* game);
void func_00181D50(cGame* game);
void func_00136EA0(cBoarderHandler* object);
cBxCamera* func_00181470(int id);
void func_00180B58(cGame* game);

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
void func_0016C228(tAIUnknown320C* out, int count, tAIUnknownEntry* entries);

// The state block the replay saves (RTTI base of cAI): 0x18 bytes, 0x0C into the cAI (size 0x18 and
// marker 0xDEADBEF1 when written).
class cAIState : public cReplayRecordHeader {
public:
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
    /* 0x6C */ void* Unknown6C[4];
    /* 0x7C */ int Unknown7C; // a count (of Unknown8C)
    /* 0x80 */ int Unknown80; // the number of computer riders (func_00115100)
    /* 0x84 */ int Unknown84; // a count too: Unknown8C holds Unknown7C + Unknown84 (func_001785C0)
    /* 0x88 */ int Unknown88; // a count (the array at 0xC4 and the table D_0032B390 have this many entries)
    /* 0x8C */ cAIUnknownPlayer* Unknown8C[4];
    /* 0x9C */ cAIUnknownPlayer* Unknown9C[6];
    /* 0xB4 */ cAIUnknownPlayer* UnknownB4[4];
    /* 0xC4 */ cBoarder* Boarders[6]; // the riders, Unknown88 of them
    /* 0xDC */ int UnknownDC;
    /* 0xE0 */ int UnknownE0;
    /* 0xE4 */ bool UnknownE4[6];
    /* 0xFC */ cAsyncBigFile AsyncFile0;
    /* 0x110 */ cAsyncBigFile AsyncFile1;
    /* 0x124 */ cAsyncBdrLoad Unknown124;
    /* 0x4F8 */ int Unknown4F8;
    /* 0x4FC */ int Unknown4FC;
    /* 0x500 */ int Unknown500;
};

#endif /* AI_AI_H */
