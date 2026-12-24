#ifndef FE_FE3DSTATES_TITLE_H
#define FE_FE3DSTATES_TITLE_H

#include "bx/core/hashname.h"
#include "fe/fe3dmenu.h"
#include "fe/fe3dscene.h"
#include "fe/fe3dmenu.h"
#include "fe/fe3dstate.h"
#include "fe/fe3dwidgets.h"
#include "fe/fe3dlistwidgets.h"
#include "main/gamedata.h"
#include "render/pictureman.h"
#include "string.h"

// The front end's first menu screens. Their bases and 27-slot vtables come from the RTTI; every virtual that a
// screen overrides takes the base slot's name (cFE3DState's), since none of the screens' own functions is named.
// The Unknown members are laid out from the constructors and the code in tu_002933D0.

inline cFE3DMenu* getUnknown3C(cFE3DState* state)
{
    return state->Menu;
}

// Functions of other units that the screens call.
// Descriptive name: Sends a signal to the instance's node, if there is one.
void signalInstance(cFE3DThing* thing, int index, float value);
// Descriptive name: says the line of two players.
void sayTwoPlayersLine(tFE3DUnknown70* manager);
// Descriptive name: says the line of one player.
void sayOnePlayerLine(tFE3DUnknown70* manager);
// Descriptive name: ends the title and says the line of the number of players.
void enterNumPlayers(tFE3DUnknown70* manager);
// Descriptive name: moves the camera to the title and starts its music.
void enterTitle(tFE3DUnknown70* manager);
void func_00262548(tFE3DUnknown70* manager);
void func_00262588(tFE3DUnknown70* manager);
void func_002625C8(tFE3DUnknown70* manager);
// Descriptive name: moves the camera to the choice of the mode.
void enterModeSelect(tFE3DUnknown70* manager);
// Descriptive name: says the line of the DVD content.
void enterDVDContent(tFE3DUnknown70* manager);
// Descriptive name: says the line of the events and starts their music.
void enterEventSelect(tFE3DUnknown70* manager);
// Descriptive name: says the line of the venues and starts the event music.
void enterVenueSelect(tFE3DUnknown70* manager);
// Descriptive name: says the line of the free ride.
void sayFreerideLine(tFE3DUnknown70* manager);
// Descriptive name: says the line of the race.
void sayRaceLine(tFE3DUnknown70* manager);
// Descriptive name: says the line of the showoff.
void sayShowoffLine(tFE3DUnknown70* manager);
// Descriptive name: says the line of the lessons.
void sayLessonLine(tFE3DUnknown70* manager);
// Descriptive name: says the line of the timed race.
void sayTimedRaceLine(tFE3DUnknown70* manager);
// Descriptive name: says the line of the practice and opens its scene.
void showPracticeMode(tFE3DUnknown70* manager);
// Descriptive name: says the line of the single event and opens its scene.
void showSingleEventMode(tFE3DUnknown70* manager);
// Descriptive name: says the line of the world circuit and opens its scene.
void showWorldCircuitMode(tFE3DUnknown70* manager);
// Descriptive name: loads the file for setDVDPictures, at once or in the background.
void loadDVDPictures(void* application, int a, int b);
// Descriptive name: says the line of the difficulty and starts the event music.
void enterDifficultySelect(tFE3DUnknown70* manager);
// Descriptive name: the venue at each place of the front end's lists.
extern const char kFrontEndVenueOrder[10];
class cGameData;
// Descriptive name of the helper below: the text table the application keeps at 0x50.
class cUnknownTextTable;
class cFE3DWList;
inline cUnknownTextTable* getTextTable()
{
    return static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable);
}
// Descriptive name: sets one entry of a menu's key table.
inline void setMenuKey(cFE3DMenu* menu, int index, char value)
{
    menu->Sounds[index] = value;
}
// Descriptive name: moves a thing's running tween to its last frame.
inline void skipTween(cFE3DThing* thing)
{
    if (thing->Visible) {
        thing->TweenReversed = 1;
        if (thing->TweenTime >= thing->TweenDuration - 1) {
            thing->TweenTime = thing->TweenDuration - 2;
        }
    }
}

// The texts of the DVD content screen's entries (12 bytes each).
struct tFE3DStateDVDText {
    // Descriptive name: The title of the song.
    /* 0x0 */ const char* Title;
    // Descriptive name: The artist of the song.
    /* 0x4 */ const char* Artist;
    // Descriptive name: The length of the song, as text.
    /* 0x8 */ const char* Length;
};
// Descriptive name: The title, artist and length of each song on the DVD content screen.
extern tFE3DStateDVDText kDVDSongs[];
// Descriptive name: The full name of each rider on the DVD content screen.
extern const char* kDVDRiderNames[]; // the texts of the riders' entries, or 0
// Descriptive name: The line spacing of the front end's lists.
extern float kFrontEndListSpacing; // the line spacing of the lists
// Descriptive name: The scale of a screen title's text.
extern const float kTitleTextScale; // the scale of the title
// Descriptive name: The scale of the songs' text on the DVD content screen.
extern float kDVDSongTextScale;
// Descriptive name: The scale of the riders' text on the DVD content screen.
extern float kDVDRiderTextScale;
// Descriptive name: The scale of the demos' text on the DVD content screen.
extern float kDVDDemoTextScale;
// Descriptive name: The actor of each rider, as the headings of the DVD content show it.
extern const char* kDVDActorCreditNames[]; // their real names, or 0
// Descriptive name: The character that starts a heading in the scrolling text.
extern unsigned short kHeadingMark[]; // a tilde: what a question starts with
// Descriptive name: The actor of each rider on the DVD content screen.
extern const char* kDVDActorNames[]; // the riders' names on the DVD content screen

// The title screen. Its allocator (slot 10) builds the mode select or the DVD content screen.
class cFE3DStateTitle : public cFE3DState {
public:
    cFE3DStateTitle();
    // Descriptive name: Returns the number of the kind of screen.
    int getStateType() { return 0; }
    // Descriptive name: Creates the screen that the selection leads to, 0 for none.
    cFE3DState* createNextState();
    // Descriptive name: Called once before the state is pushed; every override builds its widgets here.
    void onCreateScreen();
    // Descriptive name: Called with the other state when this one becomes the top of the stack.
    void onGainFocus(cFE3DState* other);
    // Descriptive name: Called with the other state when this one stops being the top of the stack.
    void onLoseFocus(cFE3DState* other);
    // Descriptive name: Lays out all of the screen's widgets.
    void formatWidgets();
    // Descriptive name: Called when the opening has ended.
    void onOpened();
    // Descriptive name: Called when the closing on the way to the next screen has ended.
    void onClosedForward();
    // Descriptive name: Called when the player selects a widget.
    void onSelect(cFE3DWidget* widget);
    ~cFE3DStateTitle() {}

    /* 0x54 */ cFE3DWSingleLineText* Unknown54;
    /* 0x58 */ cFE3DWSingleLineText* Unknown58;
};

class cFE3DStateDVDContent : public cFE3DState {
public:
    // Descriptive name: Returns the number of the kind of screen.
    int getStateType() { return 0xB; }
    cFE3DStateDVDContent()
    {
        Unknown54 = 0;
        Unknown58 = 0;
        Unknown60 = 0;
        Unknown64 = 0;
        Unknown68 = 0;
        Unknown6C = 0;
        Unknown70 = 0;
        Unknown74 = 0;
        Unknown78 = 0;
        Unknown90 = 0;
        Unknown94 = 0;
        Unknown98 = 0;
        Unknown9C = 0;
    }
    // Descriptive name: Creates the screen that the selection leads to, 0 for none.
    cFE3DState* createNextState();
    // Descriptive name: Called once before the state is pushed; every override builds its widgets here.
    void onCreateScreen();
    // Descriptive name: Called with the old and the new entry when the selection changes.
    void onSelectionChange(cFE3DWidget* previous, cFE3DWidget* next);
    // Descriptive name: Called when the player selects a widget.
    void onSelect(cFE3DWidget* widget);
    // Descriptive name: Called when the player goes back from a widget.
    void onBack(cFE3DWidget* widget);
    // Descriptive name: Called every frame on the top state by the stack's update.
    void onUpdate();
    // Descriptive name: Called with the other state when this one becomes the top of the stack.
    void onGainFocus(cFE3DState* other);
    // Descriptive name: Called with the other state when this one stops being the top of the stack.
    void onLoseFocus(cFE3DState* other);
    ~cFE3DStateDVDContent() {}
    // Descriptive name: Called when the player presses key 0x63 on a menu entry.
    void onKeyC(cFE3DWidget* widget);
    // Descriptive name: Called when the player presses key 0x61 on a menu entry.
    void onKeyA(cFE3DWidget* widget);
    // Descriptive name: fills the list with what the DVD tells about one rider.
    void createRiderExtras(int id);
    // Descriptive name: makes the jukebox: two columns of tracks, and the title and artist of the one that plays.
    void createJukebox();
    // Descriptive name: makes the list of the riders that the DVD tells about.
    void createRiderList();
    void func_00298368();
    // Descriptive name: plays the jukebox song of an entry, and shows its title and artist.
    void playSong(cFE3DWidget* widget);
    void func_002994C8(int id);
    void func_002995A8(const char* text);
    void func_00299688();

    /* 0x54 */ cFE3DWGroup* Unknown54;
    /* 0x58 */ cFE3DWEntry* Unknown58;
    /* 0x5C */ cFE3DWEntry* Unknown5C;
    /* 0x60 */ cFE3DWEntry* Unknown60;
    /* 0x64 */ cFE3DWSingleLineText* Unknown64;
    /* 0x68 */ cFE3DMenu* Unknown68;
    /* 0x6C */ cFE3DWList* Unknown6C;
    /* 0x70 */ cFE3DMenu* Unknown70;
    /* 0x74 */ cFE3DMenu* Unknown74;
    /* 0x78 */ cFE3DIcon* Unknown78;
    /* 0x7C */ cFE3DIcon* Unknown7C;
    /* 0x80 */ cFE3DWidget* Unknown80[4]; // the pulsing pictures
    /* 0x90 */ int Unknown90;
    /* 0x94 */ cFE3DWidget* Unknown94;
    /* 0x98 */ cFE3DIcon* Unknown98;
    /* 0x9C */ cFE3DIcon* Unknown9C;
    /* 0xA0 */ cFE3DWEntry* UnknownA0;
    /* 0xA4 */ cFE3DWEntry* UnknownA4;
    /* 0xA8 */ int UnknownA8; // a tDVDMenuStep
    /* 0xAC */ int UnknownAC;
    /* 0xB0 */ int UnknownB0;
    /* 0xB4 */ int UnknownB4;
};

// Descriptive names, after EA's texts for them (kFEDVDSSX and on): the entries of the DVD menu.
enum tDVDMenuEntry {
    kDVDEntry_SSX = 0,
    kDVDEntry_Tricks = 1,
    kDVDEntry_Tracks = 2,
    kDVDEntry_Characters = 3,
    kDVDEntry_Voices = 4,
    kDVDEntry_Music = 5,
    kDVDEntry_Audio = 6,
    kDVDEntry_Jukebox = 7,
    kDVDEntry_Demos = 8,
};

// Descriptive names: what the DVD menu is doing between two of its lists; none while the player can choose.
enum tDVDMenuStep {
    kDVDStep_None = 0,
    kDVDStep_ShowMenu = 1,
    kDVDStep_LeaveMenu = 2,
    kDVDStep_ShowRiders = 3,
    kDVDStep_LeaveRiders = 4,
    kDVDStep_RidersToMenu = 5,
    kDVDStep_ShowVideos = 6,
    kDVDStep_LeaveVideos = 7,
    kDVDStep_ShowJukebox = 8,
    kDVDStep_LeaveJukebox = 9,
    kDVDStep_ShowDemos = 10,
    kDVDStep_LeaveDemos = 11,
};

// The entries of the first menu, and the events of the next one (their ID); named after EA's texts for them.
enum tFEModeSelectEntry {
    kModeSelect_Practice,
    kModeSelect_SingleEvent,
    kModeSelect_WorldCircuit,
};

enum tFEEvent {
    kFEEvent_TimeChallenge,
    kFEEvent_FreeRide,
    kFEEvent_Race,
    kFEEvent_ShowOff,
    kFEEvent_TrickTutorial,
};

class cFE3DStateModeSelect : public cFE3DState {
public:
    // Descriptive name: Returns the number of the kind of screen.
    int getStateType() { return 1; }
    cFE3DStateModeSelect() {}
    // Descriptive name: Creates the screen that the selection leads to, 0 for none.
    cFE3DState* createNextState();
    // Descriptive name: Called once before the state is pushed; every override builds its widgets here.
    void onCreateScreen();
    // Descriptive name: Called with the other state when this one becomes the top of the stack.
    void onGainFocus(cFE3DState* other);
    // Descriptive name: Called with the old and the new entry when the selection changes.
    void onSelectionChange(cFE3DWidget* previous, cFE3DWidget* next);
    // Descriptive name: Called when the player selects a widget.
    void onSelect(cFE3DWidget* widget);
    // Descriptive name: Shows the help text of the entry.
    void showHelpText(cListNode* widget);
    // Descriptive name: Called when the screen starts to close on the way back.
    void onStartClosingBack();
    // Descriptive name: Called when the opening has ended.
    void onOpened();
    // Descriptive name: Called when the closing on the way to the next screen has ended.
    void onClosedForward();
    ~cFE3DStateModeSelect() {}
};

class cFE3DStateNumPlayers : public cFE3DState {
public:
    // Descriptive name: Returns the number of the kind of screen.
    int getStateType() { return 3; }
    cFE3DStateNumPlayers() {}
    // Descriptive name: Called once before the state is pushed; every override builds its widgets here.
    void onCreateScreen();
    // Descriptive name: Called with the other state when this one becomes the top of the stack.
    void onGainFocus(cFE3DState* other);
    // Descriptive name: Creates the screen that the selection leads to, 0 for none.
    cFE3DState* createNextState();
    // Descriptive name: Called when the opening has ended.
    void onOpened();
    // Descriptive name: Called when the closing on the way to the next screen has ended.
    void onClosedForward();
    // Descriptive name: Called with the old and the new entry when the selection changes.
    void onSelectionChange(cFE3DWidget* previous, cFE3DWidget* next);
    // Descriptive name: Called when the player selects a widget.
    void onSelect(cFE3DWidget* widget);
    // Descriptive name: Shows the help text of the entry.
    void showHelpText(cListNode* widget);
    ~cFE3DStateNumPlayers() {}
};

class cFE3DStateEventSel : public cFE3DState {
public:
    // Descriptive name: Returns the number of the kind of screen.
    int getStateType() { return 2; }
    cFE3DStateEventSel() {}
    // Descriptive name: Creates the screen that the selection leads to, 0 for none.
    cFE3DState* createNextState();
    // Descriptive name: Called once before the state is pushed; every override builds its widgets here.
    void onCreateScreen();
    // Descriptive name: Called with the other state when this one becomes the top of the stack.
    void onGainFocus(cFE3DState* other);
    // Descriptive name: Called with the old and the new entry when the selection changes.
    void onSelectionChange(cFE3DWidget* previous, cFE3DWidget* next);
    // Descriptive name: Called when the player selects a widget.
    void onSelect(cFE3DWidget* widget);
    // Descriptive name: Shows the help text of the entry.
    void showHelpText(cListNode* widget);
    // Descriptive name: Called when the screen starts to close on the way back.
    void onStartClosingBack();
    // Descriptive name: Called when the closing on the way to the next screen has ended.
    void onClosedForward();
    ~cFE3DStateEventSel() {}
};

class cFE3DStateDifficultSel : public cFE3DState {
public:
    // Descriptive name: Returns the number of the kind of screen.
    int getStateType() { return 9; }
    cFE3DStateDifficultSel() {}
    // Descriptive name: Called once before the state is pushed; every override builds its widgets here.
    void onCreateScreen();
    // Descriptive name: Called with the other state when this one becomes the top of the stack.
    void onGainFocus(cFE3DState* other);
    // Descriptive name: Creates the screen that the selection leads to, 0 for none.
    cFE3DState* createNextState();
    // Descriptive name: Called with the old and the new entry when the selection changes.
    void onSelectionChange(cFE3DWidget* previous, cFE3DWidget* next);
    // Descriptive name: Shows the help text of the entry.
    void showHelpText(cListNode* widget);
    ~cFE3DStateDifficultSel() {}
};

class cFE3DStateVenueSel : public cFE3DState {
public:
    // Descriptive name: Returns the number of the kind of screen.
    int getStateType() { return 8; }
    cFE3DStateVenueSel() {}
    // Descriptive name: Called once before the state is pushed; every override builds its widgets here.
    void onCreateScreen();
    // Descriptive name: Called with the other state when this one becomes the top of the stack.
    void onGainFocus(cFE3DState* other);
    // Descriptive name: Called with the other state when this one stops being the top of the stack.
    void onLoseFocus(cFE3DState* other);
    // Descriptive name: Creates the screen that the selection leads to, 0 for none.
    cFE3DState* createNextState();
    // Descriptive name: Lays out all of the screen's widgets.
    void formatWidgets();
    // Descriptive name: Called with the old and the new entry when the selection changes.
    void onSelectionChange(cFE3DWidget* previous, cFE3DWidget* next);
    // Descriptive name: Called when the screen starts to close on the way back.
    void onStartClosingBack();
    // Descriptive name: Enables the venues that are unlocked in the game mode.
    void enableUnlockedVenues();
    // Descriptive name: Called when the player selects a widget.
    void onSelect(cFE3DWidget* widget);
    void func_0029C010(cFE3DWidget* widget);
    ~cFE3DStateVenueSel() {}

    /* 0x54 */ cFE3DWidget* Unknown54[10]; // the menu's entries, one per track
};

class cFE3DStateUserName : public cFE3DState {
public:
    // Descriptive name: Returns the number of the kind of screen.
    int getStateType() { return 0xA; }
    cFE3DStateUserName()
    {
        Unknown68 = 1;
        Unknown6C = 0;
        Unknown70 = 0;
    }
    // Descriptive name: Creates the screen that the selection leads to, 0 for none.
    cFE3DState* createNextState();
    // Descriptive name: Called once before the state is pushed; every override builds its widgets here.
    void onCreateScreen();
    // Descriptive name: Called with the other state when this one becomes the top of the stack.
    void onGainFocus(cFE3DState* other);
    // Descriptive name: Called when the player goes back from a widget.
    void onBack(cFE3DWidget* widget);
    // Descriptive name: Called when the player selects a widget.
    void onSelect(cFE3DWidget* widget);
    ~cFE3DStateUserName() {}
    void func_0029D7A8(int value) { Unknown6C = value; }

    /* 0x54 */ char Unknown54[0x14]; // the name being typed
    /* 0x68 */ int Unknown68; // the next key replaces the name
    /* 0x6C */ int Unknown6C;
    /* 0x70 */ cFE3DWNameEntry* Unknown70;
    /* 0x74 */ cFE3DWSingleLineText* Unknown74; // shows the name
};

#endif /* FE_FE3DSTATES_TITLE_H */
