#ifndef MAIN_LESSONMAN_H
#define MAIN_LESSONMAN_H

// The trick lessons (RTTI names): cLessonMan, which runs a state machine, and its state handlers. SSX 3 has no lessons.
#include "ai/trickname.h"
#include "bx/bxobjnode.h"
#include "input/input.h"
#include "ai/trickinfo.h"
#include "bx/asyncbigfile.h"
#include "string.h"

class cLessonMan;
class cAsyncBdrLoad;

// Descriptive name: how many lines a menu of the lesson can have.
enum { kMaxLessonChoices = 7 };

// What the lesson saves of a cInput (descriptive name): its three tables.
struct tLessonControls {
    /* 0x000 */ unsigned int Buttons[kIS_Num];
    /* 0x0A4 */ int Masks[kIS_Num];
    /* 0x148 */ cInput::tAxis Axes[kISAxis_Num];
};

union tControlCmd;

// Descriptive name: one frame of a recorded trick.
struct tLessonFrame {
    /* 0x00 */ int Unknown00; // bits, by the recordings on the disc; nothing reads them
    /* 0x04 */ int Actions; // a bit for each control from kIS_Antic on
    /* 0x08 */ int Grabs; // a bit for each grab, from kIS_CanadianBacon on
    /* 0x0C */ tPadDeviceState Pose;
};

// Descriptive name: how a trick is done, frame by frame: the lesson plays it back to show the trick.
class cLessonRecording {
public:
    /* 0x00 */ int Current; // the present frame
    /* 0x04 */ int Total;
    /* 0x08 */ char Unknown08[0x10]; // 0 in the recordings on the disc
    /* 0x18 */ tLessonFrame Frames[7200]; // Total of them are used
};

// Descriptive name: a picture of a button on the drawing of the controller, shown while the button is held.
struct tPadPicture {
    /* 0x0 */ float X;
    /* 0x4 */ float Y;
    /* 0x8 */ int Picture; // descriptive name
    /* 0xC */ int Buttons;
};
enum { NUM_PAD_PICTURES = 14 };
// Descriptive name.
extern tPadPicture kPadPictures[NUM_PAD_PICTURES];

// Descriptive names: the trick book's size.
enum {
    kNumLessonPages = 6,
    kPicturesPerPage = 5, // shown at once
};

// Descriptive names: what the menu before a lesson asks for (cLessonMan::MenuLevel).
enum {
    kLessonMenu_Page = 0,
    kLessonMenu_Trick = 1,
    kLessonMenu_Action = 2,
};

// Descriptive names: the choices of the lesson's menus: what to do with a trick, after it was shown, and after the
// player tried it.
enum {
    kWaitChoice_Preview = 0,
    kWaitChoice_Perform = 1,
    kWaitChoice_Practice = 2,
    kWaitChoice_Quit = 3,
    kWaitChoice_Num = 4,
};
enum {
    kPreviewChoice_NewTrick = 0,
    kPreviewChoice_Perform = 1,
    kPreviewChoice_Again = 2,
    kPreviewChoice_Quit = 3,
    kPreviewChoice_Num = 4,
};
enum {
    kEndChoice_NewTrick = 0,
    kEndChoice_Again = 1,
    kEndChoice_Quit = 2,
    kEndChoice_Num = 3,
};

// The lesson states (cLessonManState::State), named after the handler each one selects.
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
    kLessonStateExit = 11
};

// What the lesson does when it comes into a state, in each frame and when it leaves the state.
class cLessonStateHandler {
public:
    virtual void OnGainState(cLessonMan& man) = 0;
    virtual void OnLoseState(cLessonMan& man) {}
    virtual void OnUpdate(cLessonMan& man) = 0;
};

// Order matters for the match.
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

    /* 0x4 */ int Unknown04; // nothing uses it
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

// The state of the lesson manager. Whether PreviousState belongs here isn't known.
class cLessonManState {
public:
    /* 0x0C */ int State; // a tLessonState
    /* 0x10 */ int NextState; // the state setState asked for; update switches to it
    /* 0x14 */ int PreviousState;
};

// The lesson manager: a node that runs the lesson's state handlers.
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
    void drawMenu(int animate);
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
    void stepTrickInput(tControlCmd* cmd);
    // Descriptive name: gives the pad the player's own state back.
    void restorePad();
    // Descriptive name: asks for a state at the next update.
    void setNextState(int state);
    // Descriptive name: draws the keys of the trick at a place.
    void drawTrick(float x, float y);
    // Descriptive name: goes to a state now, with its handler.
    void changeState(int state);
    // Descriptive name: draws the controller and the input of the trick.
    void drawController();
    // Descriptive name: draws the lesson's part of an overlay.
    void drawOverlay(cScreenOverlay* overlay);
    // Descriptive name: notes that the lesson's trick was done.
    void markTrickDone();
    // Descriptive name: called when another trick than the lesson's was done; does nothing.
    void onWrongTrick();
    // Descriptive name: called at the path events of type 0x10; does nothing.
    void onEvent(int arg);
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

    // Descriptive name: whether the lesson's trick was done.
    int isTrickDone() { return TrickDone; }
    // Descriptive name: the number of the lesson's trick.
    int getSelectedTrick() { return Trick; }
    // Descriptive name: whether the player is not on the course: neither previewing, performing nor practising.
    bool isOffCourse()
    {
        return State != kLessonStatePreview && State != kLessonStatePerform && State != kLessonStatePractice;
    }
    // Descriptive name: whether the lesson shows its trick now.
    bool isPreviewing() { return State == kLessonStatePreview; }
    // Descriptive name: whether the player performs the lesson's trick now.
    bool isPerforming() { return State == kLessonStatePerform; }
    int func_0014EF10() { return 0; }
    // Descriptive name: whether the trick book shows its last page.
    bool isOnLastPage() { return Page == kNumLessonPages - 1; }

    // Descriptive names.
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
    /* 0x054 */ int Finished; // the finish line was crossed, or the recording is over
    /* 0x058 */ int Selected; // the menu choice (index into Choices)
    /* 0x05C */ int NumChoices;
    /* 0x060 */ int SavedChoice; // the last choice on the level kLessonMenu_Action
    /* 0x064 */ int TrickDone; // the lesson's trick, or in practice any
    /* 0x068 */ const unsigned short* Choices[kMaxLessonChoices]; // strings of the menu
    /* 0x084 */ bool ChoiceAllowed[kMaxLessonChoices]; // a choice that isn't is grey
    /* 0x0A0 */ float ControllerX; // where the controller is drawn
    /* 0x0A4 */ float ControllerY;
    /* 0x0A8 */ cBigFile* InputFile; // the archive with the recordings
    /* 0x0AC */ int NoTrickText; // the text for a practice without a trick
    /* 0x0B0 */ int MenuLevel; // kLessonMenu_Page to kLessonMenu_Action
    /* 0x0B4 */ int ChosenPicture; // 0 to 4, among those shown
    /* 0x0B8 */ int FirstPicture; // the first trick whose picture is shown
    /* 0x0BC */ tPadDeviceState Pose;
    /* 0x0DC */ tLessonControls Controls;
    /* 0x2A4 */ tLessonControls PreviewControls;
    /* 0x46C */ cLessonRecording* Recording;
    /* 0x470 */ int TrickTextures[kNumLessonPages * kPicturesPerPage];
    /* 0x4E8 */ int Trick; // the chosen trick
    /* 0x4EC */ char Unknown4EC[0xC]; // nothing uses it
    /* 0x4F8 */ int Unknown4F8; // nothing uses it
    /* 0x4FC */ char Unknown4FC[0x10]; // nothing uses it
    /* 0x50C */ int Page; // the chosen page of the trick book
    /* 0x510 */ tRiderId Rider; // the rider the lesson is for
    /* 0x514 */ cGameTrickInfo TrickInfo;
    /* 0x53C */ float BackdropHeight;
};

// Descriptive name: keeps the last picture on the screen for ten frames.
void holdPicture();

#endif /* MAIN_LESSONMAN_H */
