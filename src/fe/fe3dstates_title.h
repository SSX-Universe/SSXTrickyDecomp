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

// The front end's first screens (RTTI names). fe/fe3dstatebase.h says what their virtual functions do.

// Functions of other units that the screens call. The first word of a stage function's name says whether it moves the camera
// and starts music too (enter), opens a mode's scene (show), or only says a line (say).
// Descriptive name: Sends a signal to the instance's node, if there is one.
// The front end's models take a tTexFlipSignal (object/railmannode.h): 2 sets the texture, 4 shows or hides the model.
void signalInstance(cFE3DThing* thing, int signal, float arg);
// Descriptive name: says the line of two players.
void sayTwoPlayersLine(tFE3DStage* stage);
// Descriptive name: says the line of one player.
void sayOnePlayerLine(tFE3DStage* stage);
// Descriptive name: ends the title and says the line of the number of players.
void enterNumPlayers(tFE3DStage* stage);
// Descriptive name: moves the camera to the title and starts its music.
void enterTitle(tFE3DStage* stage);
void sayDVDVoicesLine(tFE3DStage* stage);
void sayDVDJukeboxLine(tFE3DStage* stage);
void sayDVDDemosLine(tFE3DStage* stage);
// Descriptive name: moves the camera to the choice of the mode.
void enterModeSelect(tFE3DStage* stage);
// Descriptive name: says the line of the DVD content.
void enterDVDContent(tFE3DStage* stage);
// Descriptive name: says the line of the events and starts their music.
void enterEventSelect(tFE3DStage* stage);
// Descriptive name: says the line of the venues and starts the event music.
void enterVenueSelect(tFE3DStage* stage);
// Descriptive name: says the line of the free ride.
void sayFreerideLine(tFE3DStage* stage);
// Descriptive name: says the line of the race.
void sayRaceLine(tFE3DStage* stage);
// Descriptive name: says the line of the showoff.
void sayShowoffLine(tFE3DStage* stage);
// Descriptive name: says the line of the lessons.
void sayLessonLine(tFE3DStage* stage);
// Descriptive name: says the line of the timed race.
void sayTimedRaceLine(tFE3DStage* stage);
// Descriptive name: says the line of the practice and opens its scene.
void showPracticeMode(tFE3DStage* stage);
// Descriptive name: says the line of the single event and opens its scene.
void showSingleEventMode(tFE3DStage* stage);
// Descriptive name: says the line of the world circuit and opens its scene.
void showWorldCircuitMode(tFE3DStage* stage);
// Descriptive name: loads the file for setDVDPictures, at once or in the background.
void loadDVDPictures(void* pictures, int file, int async);
// Descriptive name: says the line of the difficulty and starts the event music.
void enterDifficultySelect(tFE3DStage* stage);
// Descriptive name: the venue at each place of the front end's lists.
extern const char kFrontEndVenueOrder[10];
class cGameData;
class cFE3DWList;
// Descriptive name: the game's texts.
inline const void* getTextTable()
{
    return cAppMan::TheAppMan->TextTable;
}
// Descriptive name: turns the tween of a visible thing round, so that it goes away.
inline void reverseTween(cFE3DThing* thing)
{
    if (thing->Visible) {
        thing->TweenReversed = 1;
        if (thing->TweenTime >= thing->TweenDuration - 1) {
            thing->TweenTime = thing->TweenDuration - 2;
        }
    }
}

// Descriptive name: a song of the DVD content screen's jukebox.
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
extern const char* kDVDRiderNames[];
// Descriptive name: The line spacing of the front end's lists.
extern float kFrontEndListSpacing;
// Descriptive name: The scale of a screen title's text.
extern const float kTitleTextScale;
// Descriptive name: The scale of the songs' text on the DVD content screen.
extern float kDVDSongTextScale;
// Descriptive name: The scale of the riders' text on the DVD content screen.
extern float kDVDRiderTextScale;
// Descriptive name: The scale of the demos' text on the DVD content screen.
extern float kDVDDemoTextScale;
// Descriptive name: The actor of each rider, as the headings of the DVD content show it.
extern const char* kDVDActorCreditNames[];
// Descriptive name: The character that starts a heading in the scrolling text.
extern unsigned short kHeadingMark[]; // a tilde
// Descriptive name: The actor of each rider on the DVD content screen.
extern const char* kDVDActorNames[];

// Descriptive names: the entries of the title screen's menu.
enum tTitleEntry { kTitleEntry_StartGame, kTitleEntry_DVDContent };

// The title screen: starts the game, or shows the DVD content.
class cFE3DStateTitle : public cFE3DState {
public:
    cFE3DStateTitle();
    int getStateType() { return kScreen_Title; }
    cFE3DState* createNextState();
    void onCreateScreen();
    void onGainFocus(cFE3DState* other);
    void onLoseFocus(cFE3DState* other);
    void formatWidgets();
    void onOpened();
    void onClosedForward();
    void onSelect(cFE3DWidget* widget);
    ~cFE3DStateTitle() {}

    /* 0x54 */ cFE3DWSingleLineText* HelpLine;
    /* 0x58 */ cFE3DWSingleLineText* Copyright;
};

class cFE3DStateDVDContent : public cFE3DState {
public:
    int getStateType() { return kScreen_DVDContent; }
    cFE3DStateDVDContent()
    {
        Marker = 0;
        Title = 0;
        Credit = 0;
        TalentName = 0;
        RiderList = 0;
        RiderExtras = 0;
        Jukebox = 0;
        DemoList = 0;
        RiderPicture = 0;
        Unknown90 = 0;
        MovingEntry = 0;
        JukeboxArrow = 0;
        PlayingIcon = 0;
    }
    cFE3DState* createNextState();
    void onCreateScreen();
    void onSelectionChange(cFE3DWidget* previous, cFE3DWidget* next);
    void onSelect(cFE3DWidget* widget);
    void onBack(cFE3DWidget* widget);
    void onUpdate();
    void onGainFocus(cFE3DState* other);
    void onLoseFocus(cFE3DState* other);
    ~cFE3DStateDVDContent() {}
    void onCircle(cFE3DWidget* widget);
    void onSquare(cFE3DWidget* widget);
    // Descriptive name: fills the list with what the DVD tells about one rider.
    void createRiderExtras(int id);
    // Descriptive name: makes the jukebox: two columns of tracks, and the title and artist of the one that plays.
    void createJukebox();
    // Descriptive name: makes the list of the riders that the DVD tells about.
    void createRiderList();
    // Descriptive name: makes the list of the demos of other games.
    void createDemoList();
    // Descriptive name: plays the jukebox song of an entry, and shows its title and artist.
    void playSong(cFE3DWidget* widget);
    // Descriptive names: moves the title in or out.
    void showTitle(int id);
    void showTitle(const char* text);
    void hideTitle();

    /* 0x54 */ cFE3DWGroup* Marker; // the arrows in front of the chosen entry
    /* 0x58 */ cFE3DWEntry* Title;
    /* 0x5C */ cFE3DWEntry* TitleShadow;
    /* 0x60 */ cFE3DWEntry* Credit; // whose voice or music it is
    /* 0x64 */ cFE3DWSingleLineText* TalentName; // the actor whose extras are shown
    /* 0x68 */ cFE3DMenu* RiderList;
    /* 0x6C */ cFE3DWList* RiderExtras; // what the DVD tells about one rider
    /* 0x70 */ cFE3DMenu* Jukebox; // two lists of songs
    /* 0x74 */ cFE3DMenu* DemoList;
    /* 0x78 */ cFE3DIcon* RiderPicture;
    /* 0x7C */ cFE3DIcon* MenuPicture;
    /* 0x80 */ cFE3DWidget* PulsingPictures[4];
    /* 0x90 */ int Unknown90;
    /* 0x94 */ cFE3DWidget* MovingEntry; // a step's entries start to move one after the other: the last one that did
    /* 0x98 */ cFE3DIcon* JukeboxArrow; // in front of the chosen song
    /* 0x9C */ cFE3DIcon* PlayingIcon; // in front of the song that plays
    /* 0xA0 */ cFE3DWEntry* SongTitle;
    /* 0xA4 */ cFE3DWEntry* SongArtist;
    /* 0xA8 */ int Step; // a tDVDMenuStep
    /* 0xAC */ int NextRiderPicture; // shown when the last one has faded out
    /* 0xB0 */ int NextMenuPicture;
    /* 0xB4 */ int PlayingSong;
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
    int getStateType() { return kScreen_ModeSelect; }
    cFE3DStateModeSelect() {}
    cFE3DState* createNextState();
    void onCreateScreen();
    void onGainFocus(cFE3DState* other);
    void onSelectionChange(cFE3DWidget* previous, cFE3DWidget* next);
    void onSelect(cFE3DWidget* widget);
    // Descriptive name: Shows the help text of the entry.
    void showHelpText(cListNode* widget);
    void onStartClosingBack();
    void onOpened();
    void onClosedForward();
    ~cFE3DStateModeSelect() {}
};

class cFE3DStateNumPlayers : public cFE3DState {
public:
    int getStateType() { return kScreen_NumPlayers; }
    cFE3DStateNumPlayers() {}
    void onCreateScreen();
    void onGainFocus(cFE3DState* other);
    cFE3DState* createNextState();
    void onOpened();
    void onClosedForward();
    void onSelectionChange(cFE3DWidget* previous, cFE3DWidget* next);
    void onSelect(cFE3DWidget* widget);
    // Descriptive name: Shows the help text of the entry.
    void showHelpText(cListNode* widget);
    ~cFE3DStateNumPlayers() {}
};

class cFE3DStateEventSel : public cFE3DState {
public:
    int getStateType() { return kScreen_EventSelect; }
    cFE3DStateEventSel() {}
    cFE3DState* createNextState();
    void onCreateScreen();
    void onGainFocus(cFE3DState* other);
    void onSelectionChange(cFE3DWidget* previous, cFE3DWidget* next);
    void onSelect(cFE3DWidget* widget);
    // Descriptive name: Shows the help text of the entry.
    void showHelpText(cListNode* widget);
    void onStartClosingBack();
    void onClosedForward();
    ~cFE3DStateEventSel() {}
};

class cFE3DStateDifficultSel : public cFE3DState {
public:
    int getStateType() { return kScreen_DifficultySelect; }
    cFE3DStateDifficultSel() {}
    void onCreateScreen();
    void onGainFocus(cFE3DState* other);
    cFE3DState* createNextState();
    void onSelectionChange(cFE3DWidget* previous, cFE3DWidget* next);
    // Descriptive name: Shows the help text of the entry.
    void showHelpText(cListNode* widget);
    ~cFE3DStateDifficultSel() {}
};

class cFE3DStateVenueSel : public cFE3DState {
public:
    int getStateType() { return kScreen_VenueSelect; }
    cFE3DStateVenueSel() {}
    void onCreateScreen();
    void onGainFocus(cFE3DState* other);
    void onLoseFocus(cFE3DState* other);
    cFE3DState* createNextState();
    void formatWidgets();
    void onSelectionChange(cFE3DWidget* previous, cFE3DWidget* next);
    void onStartClosingBack();
    // Descriptive name: Enables the venues that are unlocked in the game mode.
    void enableUnlockedVenues();
    void onSelect(cFE3DWidget* widget);
    // Descriptive name: Shows the help text of the venue, or what is needed to open it.
    void showHelpText(cFE3DWidget* widget);
    ~cFE3DStateVenueSel() {}

    /* 0x54 */ cFE3DWidget* VenueEntries[10]; // the menu's entries
};

class cFE3DStateUserName : public cFE3DState {
public:
    int getStateType() { return kScreen_UserName; }
    cFE3DStateUserName()
    {
        ReplaceName = 1;
        AcceptFollows = 0;
        Letters = 0;
    }
    cFE3DState* createNextState();
    void onCreateScreen();
    void onGainFocus(cFE3DState* other);
    void onBack(cFE3DWidget* widget);
    void onSelect(cFE3DWidget* widget);
    ~cFE3DStateUserName() {}
    // Descriptive name: stores whether the accept screen follows; otherwise the player goes back.
    void setAcceptFollows(int value) { AcceptFollows = value; }

    /* 0x54 */ char Name[20]; // the name being typed
    /* 0x68 */ int ReplaceName; // whether the next letter replaces the name
    /* 0x6C */ int AcceptFollows;
    /* 0x70 */ cFE3DWNameEntry* Letters;
    /* 0x74 */ cFE3DWSingleLineText* NameText;
};

#endif /* FE_FE3DSTATES_TITLE_H */
