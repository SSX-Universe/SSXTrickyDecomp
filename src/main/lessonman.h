#ifndef MAIN_LESSONMAN_H
#define MAIN_LESSONMAN_H

// The trick lesson system (RTTI names): cLessonMan, which runs a state machine, and its state handlers. This
// is the header of the unit `main/lessonman` (the file's real name is unknown; SSX 3 has no lessons).
// Inline functions have out-of-line copies in that unit (#pragma implementation in the .cpp).
#include "ai/trickname.h"
#include "bx/bxobjnode.h"
#include "input/input.h"
#include "ai/trickinfo.h"
#include "bx/asyncbigfile.h"
#include "string.h"

class cLessonMan;
class cAsyncBdrLoad;

// What the lesson saves of a cInput (descriptive name): its three tables.
struct tLessonControls {
    /* 0x000 */ unsigned int Buttons[kIS_Num];
    /* 0x0A4 */ int Masks[kIS_Num];
    /* 0x148 */ cInput::tAxis Axes[kISAxis_Num];
};

union tComputerInput;

// Descriptive name: the tricks of the lesson (0x46C of cLessonMan, freed with it) and how far the lesson has got.
struct tLessonTrick {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Unknown04; // a bit for each entry of the last 14 of cInput::Buttons
    /* 0x08 */ int Unknown08; // a bit for each entry of the first 26 of cInput::Buttons
    /* 0x0C */ tPadDeviceState Pose;
};

class cLessonTrickList {
public:
    /* 0x00 */ int Current;
    /* 0x04 */ int Total;
    /* 0x08 */ char Unknown08[0x10];
    /* 0x18 */ tLessonTrick Tricks[7200]; // Total of them are used
};

// A picture of the pad drawing: where it goes and the buttons it stands for (table kPadPictures, 14 entries).
// Descriptive name: A picture of the pad drawing and the buttons it stands for.
struct tPadPicture {
    /* 0x0 */ float X;
    /* 0x4 */ float Y;
    /* 0x8 */ int Picture; // descriptive name
    /* 0xC */ int Buttons;
};
// Descriptive name: The pictures of the pad drawing and the buttons they stand for.
extern tPadPicture kPadPictures[14];

// The lesson states (cLessonManState::State), numbered after the handler each one selects (changeState).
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
    kLessonStateBase = 11 // selects ExitHandler
};

// The base of the lesson state handlers: the same three-slot interface as the AI's cAIStateHandler, called
// with the lesson manager. Slot 1's default is an empty function (0x14F348).
class cLessonStateHandler {
public:
    virtual void OnGainState(cLessonMan& man) = 0;
    virtual void OnLoseState(cLessonMan& man) {}
    virtual void OnUpdate(cLessonMan& man) = 0;
};

// Behind the handler: retail declares cLessonStateHandler before bx/appman.h's classes, which this header brings.
#include "ui/overlayman_callees.h"

class cLessonInitHandler : public cLessonStateHandler {
public:
    virtual void OnGainState(cLessonMan& man);
    virtual void OnUpdate(cLessonMan& man) {}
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
    virtual void render();

    // Descriptive name: sets the lesson back to its first state.
    void reset();
    // Descriptive name: moves the menu's choice by the buttons pressed, and returns them.
    int updateMenu();
    // Descriptive name: draws the menu under the overlay, unless the overlay asks a question of its own.
    void drawMenu(int arg);
    // Descriptive name: clears the course's scripts and effects and puts the rider back.
    void clearWorld();
    // Descriptive name: puts the player back on the start of his path.
    void resetPlayer();
    // Descriptive name: sets the choices for the menu before a lesson.
    void setupWaitMenu();
    // Descriptive name: starts the lesson's present step again.
    void restart();
    // Descriptive name: clears the lesson's flags and gives the rider the boost the lesson needs.
    void resetRider();
    // Descriptive name: gives the pad the pose of the current trick and keeps the player's own state.
    void showPose();
    // Descriptive name: goes to the next step of the trick's input while the game shows or performs it.
    void stepTrickInput(tComputerInput* input);
    // Descriptive name: gives the pad the player's own state back.
    void restorePad();
    // Descriptive name: asks for a state at the next update.
    void setNextState(int state);
    // Descriptive name: draws the keys of the trick at a place.
    void drawTrick(float arg0, float arg1);
    // Descriptive name: goes to a state now, with its handler.
    void changeState(int state);
    // Descriptive name: draws the controller and the input of the trick.
    void drawController();
    // A member, as it reads State, which is in a private base.
    // Descriptive name: draws the lesson's part of an overlay.
    void drawOverlay(cScreenOverlay* overlay);
    // Descriptive name: notes that the lesson's trick was done.
    void markTrickDone();
    // Descriptive name: called when another trick than the lesson's was done; does nothing.
    void onWrongTrick();
    void func_0014D928(int arg); // empty
    // Descriptive name: notes that the rider crossed the finish line.
    void onFinishLine();
    // Descriptive name: sets the choices for the end of the preview.
    void setupPreviewEndMenu();
    // Descriptive name: sets the choices for the end of the practice.
    void setupPracticeEndMenu();
    // Descriptive name: sets the choices for the end of the lesson.
    void setupLessonEndMenu();
    // Descriptive name: the text with a number, in the game's language.
    const unsigned short* getText(int id);

    // The out-of-line copies of these are the accessors at 0x14EF00-0x14EF68, the last one first.
    // Descriptive name: whether the lesson's trick was done.
    int isTrickDone() { return Unknown64; }
    // Descriptive name: the number of the lesson's trick.
    int getSelectedTrick() { return Unknown4E8; }
    bool func_0014EF38()
    {
        return State != kLessonStatePreview && State != kLessonStatePerform && State != kLessonStatePractice;
    }
    // Descriptive name: whether the lesson shows its trick now.
    bool isPreviewing() { return State == kLessonStatePreview; }
    // Descriptive name: whether the player performs the lesson's trick now.
    bool isPerforming() { return State == kLessonStatePerform; }
    int func_0014EF10() { return 0; }
    // Descriptive name: whether the trick book shows its last page.
    bool isOnLastPage() { return Unknown50C == 5; }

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
    /* 0x084 */ bool Unknown84[7];
    /* 0x0A0 */ float UnknownA0;
    /* 0x0A4 */ float UnknownA4;
    /* 0x0A8 */ cUnknown23BB70* UnknownA8;
    /* 0x0AC */ int UnknownAC;
    /* 0x0B0 */ int UnknownB0;
    /* 0x0B4 */ int UnknownB4;
    /* 0x0B8 */ int UnknownB8;
    /* 0x0BC */ tPadDeviceState Pose;
    /* 0x0DC */ tLessonControls Controls;
    /* 0x2A4 */ tLessonControls PreviewControls;
    /* 0x46C */ cLessonTrickList* TrickList;
    /* 0x470 */ int Unknown470[30]; // the textures of the trick pictures
    /* 0x4E8 */ int Unknown4E8;
    /* 0x4EC */ char Unknown4EC[0xC];
    /* 0x4F8 */ int Unknown4F8;
    /* 0x4FC */ char Unknown4FC[0x10];
    /* 0x50C */ int Unknown50C;
    /* 0x510 */ tRiderId Unknown510; // the rider the lesson is for
    /* 0x514 */ cGameTrickInfo TrickInfo;
    /* 0x53C */ float Unknown53C;
};

// Unnamed functions of the game's own code the lesson system calls.
// Descriptive name: keeps the last picture on the screen for ten frames.
void holdPicture();

#endif /* MAIN_LESSONMAN_H */
