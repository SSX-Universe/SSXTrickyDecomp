#ifndef MAIN_LESSONMAN_H
#define MAIN_LESSONMAN_H

// The trick lesson system (RTTI names): cLessonMan, which runs a state machine, and its state handlers. This
// is the header of the unit `main/lessonman` (the file's real name is unknown; SSX 3 has no lessons).
// Inline functions have out-of-line copies in that unit (#pragma implementation in the .cpp).
#pragma interface

#include "ai/aiworld.h"
#include "ai/trickname.h"
#include "bx/bxobjnode.h"
#include "_Unknown/tu_00154688.h"
#include "_Unknown/tu_0023B520.h"
#include "ui/overlayman_callees.h"

class cLessonMan;
class cAsyncBdrLoad;

// What the lesson passes to the rider's control: 0x20 bytes at 0xBC of cLessonMan.
class tLessonPose {
public:
    /* 0x00 */ char Unknown00[4];
    /* 0x04 */ int Unknown04; // the low four bits are pad directions
    /* 0x08 */ char Unknown08[0x18];
};

// The rider link copies two full blocks and a shorter third block.
class tLessonBlock {
public:
    /* 0x00 */ char Unknown00[0xA4];
};

// descriptive name
class tLessonShortBlock {
public:
    /* 0x00 */ char Unknown00[0x80];
};

// descriptive name
struct tLessonControls {
    /* 0x000 */ tLessonBlock Blocks[2];
    /* 0x148 */ tLessonShortBlock ShortBlock;
};

// The control of the rider the lesson drives (0x870 of the player, through a link; unnamed): 0x3C bytes of data,
// then a vtable pointer at 0x38 with at least eight slots.
class cLessonRiderControl {
public:
    virtual void unknownSlot0();
    virtual void unknownSlot1();
    virtual void unknownSlot2();
    virtual void unknownSlot3();
    virtual void unknownSlot4();
    virtual void unknownSlot5();
    virtual void unknownSlot6(const tLessonPose& pose);
    virtual void unknownSlot7(const tLessonPose& pose);

    /* 0x00 */ char Unknown00[4];
    /* 0x04 */ int Unknown04;
    /* 0x08 */ char Unknown08[4];
    /* 0x0C */ int ConsumedButtons;
    /* 0x10 */ int Buttons;
    /* 0x14 */ char Unknown14[0x18];
    /* 0x2C */ int Unknown2C;
    /* 0x30 */ char Unknown30[8];
    /* 0x38 */ // vtable pointer
};

union tComputerInput;

class cLessonRiderLink {
public:
    int func_00179758(int input);
    int func_001797A8(int input);
    /* 0x00 */ cLessonRiderControl* Unknown0;
    /* 0x04 */ int Unknown4[26]; // the pad's buttons behind each input, -1 for none
    /* 0x6C */ int Unknown6C;
    /* 0x70 */ int Unknown70[14]; // the pad's buttons behind each direction or grab
};

// What 0xA4 of the game object points to (unnamed): a large record; the lesson reads a name at 0x5820.
class cLessonUnknown5820 {
public:
    /* 0x0 */ char Unknown0[4];
};
class cLessonUnknownA4 {
public:
    /* 0x0000 */ char Unknown0000[0x5820];
    /* 0x5820 */ cLessonUnknown5820 Unknown5820;
    /* 0x5824 */ char Unknown5824[0x24C];
    /* 0x5A70 */ char Unknown5A70;
};

// Descriptive name: the tricks of the lesson (0x46C of cLessonMan, freed with it) and how far the lesson has got.
struct tLessonTrick {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Unknown04; // a bit for each entry of cLessonRiderLink::Unknown70
    /* 0x08 */ int Unknown08; // a bit for each entry of cLessonRiderLink::Unknown4
    /* 0x0C */ tLessonPose Pose;
};

class cLessonTrickList {
public:
    /* 0x00 */ int Current;
    /* 0x04 */ int Total;
    /* 0x08 */ char Unknown08[0x10];
    /* 0x18 */ tLessonTrick Tricks[7200]; // Total of them are used
};

// A picture of the pad drawing: where it goes and the buttons it stands for (table D_0031DF88, 14 entries).
struct tUnknown31DF88 {
    /* 0x0 */ float X;
    /* 0x4 */ float Y;
    /* 0x8 */ int Picture; // descriptive name
    /* 0xC */ int Buttons;
};
extern const tUnknown31DF88 D_0031DF88[14];

// The lesson states (cLessonManState::State), numbered after the handler each one selects (func_0014BB08).
enum tLessonState {
    kLessonStateNull = 0,
    kLessonStateInit = 1,
    kLessonStateIntro = 2,
    kLessonStateStart = 3,
    kLessonStateWait = 4,
    kLessonStatePreview = 5,
    kLessonStatePreviewEnd = 6,
    kLessonStatePerform = 7,
    kLessonStatePractice = 8,
    kLessonStatePracticeEnd = 9,
    kLessonStateEnd = 10,
    kLessonStateBase = 11 // the plain cLessonStateHandler
};

// The base of the lesson state handlers: the same three-slot interface as the AI's cAIStateHandler, called
// with the lesson manager. Slot 1's default is an empty function (0x14F348).
class cLessonStateHandler {
public:
    virtual void OnGainState(cLessonMan& man);
    virtual void OnLoseState(cLessonMan& man);
    virtual void OnUpdate(cLessonMan& man);
};

class cLessonInitHandler : public cLessonStateHandler {
public:
    virtual void OnGainState(cLessonMan& man);
    virtual void OnUpdate(cLessonMan& man);
};

class cLessonIntroHandler : public cLessonStateHandler {
public:
    virtual void OnGainState(cLessonMan& man);
    virtual void OnUpdate(cLessonMan& man);

    /* 0x4 */ int Unknown04;
};

class cLessonStartHandler : public cLessonStateHandler {
public:
    virtual void OnGainState(cLessonMan& man);
    virtual void OnUpdate(cLessonMan& man);
};

class cLessonWaitHandler : public cLessonStateHandler {
public:
    virtual void OnGainState(cLessonMan& man);
    virtual void OnUpdate(cLessonMan& man);
};

class cLessonPreviewHandler : public cLessonStateHandler {
public:
    virtual void OnGainState(cLessonMan& man);
    virtual void OnLoseState(cLessonMan& man);
    virtual void OnUpdate(cLessonMan& man);
};

class cLessonPreviewEndHandler : public cLessonStateHandler {
public:
    virtual void OnGainState(cLessonMan& man);
    virtual void OnUpdate(cLessonMan& man);
};

class cLessonPerformHandler : public cLessonStateHandler {
public:
    virtual void OnGainState(cLessonMan& man);
    virtual void OnLoseState(cLessonMan& man);
    virtual void OnUpdate(cLessonMan& man);
};

class cLessonPracticeHandler : public cLessonStateHandler {
public:
    virtual void OnGainState(cLessonMan& man);
    virtual void OnLoseState(cLessonMan& man);
    virtual void OnUpdate(cLessonMan& man);
};

class cLessonPracticeEndHandler : public cLessonStateHandler {
public:
    virtual void OnGainState(cLessonMan& man);
    virtual void OnUpdate(cLessonMan& man);
};

class cLessonEndHandler : public cLessonStateHandler {
public:
    virtual void OnGainState(cLessonMan& man);
    virtual void OnUpdate(cLessonMan& man);
};

// Leaves the lesson.
class cLessonExitHandler : public cLessonStateHandler {
public:
    virtual void OnGainState(cLessonMan& man);
    virtual void OnUpdate(cLessonMan& man);
};

// The state of the lesson manager (RTTI base of cLessonMan; 0xC into it). The handlers are cLessonMan's own: its
// constructor sets its vtable pointer before theirs. Whether PreviousState belongs here isn't known.
class cLessonManState {
public:
    /* 0x0C */ int State; // a tLessonState
    /* 0x10 */ int NextState; // the state setState asked for; update switches to it
    /* 0x14 */ int PreviousState;
};

// The lesson manager: a node that runs the lesson's state handlers. The vtable pointer is at 8 (cBxObjNode's);
// it adds four virtuals to cBxObjNode's nine. Size 0x540 or more.
class cLessonMan : public cBxObjNode, private cLessonManState {
public:
    cLessonMan(cAsyncBdrLoad* loader, int bucket);
    virtual ~cLessonMan();
    virtual void update();
    virtual void func_0017DF00();

    void func_0014B5A8();
    int func_0014D6E0();
    void func_0014D5E0(int arg);
    void func_0014D7D0();
    void func_0014D898();
    void func_0014DAA8();
    void func_0014B638();
    void func_0014B768();
    void func_0014B7C8();
    void func_0014B8A8(tComputerInput* input);
    void func_0014B958();
    void func_0014BAA8(int state);
    void func_0014CF38(float arg0, float arg1);
    void func_0014BB08(int state);
    void func_0014BD98();
    // A member, as it reads State, which is in a private base.
    void func_0014C098(cScreenOverlay* overlay);
    void func_0014C2A8();
    void func_0014D928(int arg); // empty
    void func_0014D930();
    void func_0014D948();
    void func_0014D9C8();
    void func_0014DA38();
    const unsigned short* func_0014ED88(int id);

    // The out-of-line copies of these are the accessors at 0x14EF00-0x14EF68.
    bool func_0014EF00() { return Unknown50C == 5; }
    int func_0014EF10() { return 0; }
    bool func_0014EF18() { return State == kLessonStatePerform; }
    bool func_0014EF28() { return State == kLessonStatePreview; }
    bool func_0014EF38()
    {
        return State != kLessonStatePreview && State != kLessonStatePerform && State != kLessonStatePractice;
    }
    int func_0014EF60() { return Unknown4E8; }
    int func_0014EF68() { return Unknown64; }

    /* 0x018 */ cLessonInitHandler InitHandler;
    /* 0x01C */ cLessonIntroHandler IntroHandler;
    /* 0x024 */ cLessonStartHandler StartHandler;
    /* 0x028 */ cLessonWaitHandler WaitHandler;
    /* 0x02C */ cLessonPreviewHandler PreviewHandler;
    /* 0x030 */ cLessonPreviewEndHandler PreviewEndHandler;
    /* 0x034 */ cLessonPerformHandler PerformHandler;
    /* 0x038 */ cLessonPracticeHandler PracticeHandler;
    /* 0x03C */ cLessonPracticeEndHandler PracticeEndHandler;
    /* 0x040 */ cLessonEndHandler EndHandler;
    /* 0x044 */ cLessonExitHandler ExitHandler;
    /* 0x048 */ cLessonStateHandler* CurrentHandler;
    /* 0x04C */ cLessonStateHandler* PreviousHandler;
    /* 0x050 */ int Ticks; // updates since the last state change
    /* 0x054 */ int Unknown54; // a flag
    /* 0x058 */ int Selected; // the menu choice (index into Choices)
    /* 0x05C */ int NumChoices;
    /* 0x060 */ int Unknown60;
    /* 0x064 */ int Unknown64; // a flag
    /* 0x068 */ const unsigned short* Choices[7]; // strings of the menu
    /* 0x084 */ int Unknown84[7];
    /* 0x0A0 */ float UnknownA0;
    /* 0x0A4 */ float UnknownA4;
    /* 0x0A8 */ cUnknown23BB70* UnknownA8;
    /* 0x0AC */ int UnknownAC;
    /* 0x0B0 */ int UnknownB0;
    /* 0x0B4 */ int UnknownB4;
    /* 0x0B8 */ int UnknownB8;
    /* 0x0BC */ tLessonPose Pose;
    /* 0x0DC */ tLessonControls Controls;
    /* 0x2A4 */ tLessonControls PreviewControls;
    /* 0x46C */ cLessonTrickList* TrickList;
    /* 0x470 */ int Unknown470[30]; // the textures of the trick pictures
    /* 0x4E8 */ int Unknown4E8;
    /* 0x4EC */ char Unknown4EC[0xC];
    /* 0x4F8 */ int Unknown4F8;
    /* 0x4FC */ char Unknown4FC[0x10];
    /* 0x50C */ int Unknown50C;
    /* 0x510 */ int Unknown510;
    /* 0x514 */ cGameTrickInfo TrickInfo;
    /* 0x53C */ float Unknown53C;
};

// Unnamed functions of the game's own code the lesson system calls.
void func_00174C48();
void func_00136EA0(cBoarderHandler* object);
const char* func_00157978(cLessonUnknown5820* record);
int func_002FD260(const char* text);

void func_0017A290(cLessonRiderLink* link, tLessonBlock* a, tLessonBlock* b, tLessonShortBlock* c);
void func_0017A2F8(cLessonRiderLink* link, tLessonBlock* a, tLessonBlock* b, tLessonShortBlock* c);

#endif /* MAIN_LESSONMAN_H */
