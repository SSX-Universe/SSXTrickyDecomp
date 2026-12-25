#ifndef UI_PAUSEMENUOVERLAY_H
#define UI_PAUSEMENUOVERLAY_H

// Descriptive file name. The pause menu of the unit `ui/overlayman`. In a header of its own because its place among the
// classes is behind the results screens (ui/overlayman.h).
#include "ui/saveoverlay.h"

class cPauseMenuOverlay;

// Descriptive names: the pages of the pause menu that are used.
enum tPausePage { kPausePage_Main = 0, kPausePage_Options = 1 };

// Descriptive names: the lines of the pause menu (tPauseMenuEntry::Id).
enum tPauseOption {
    PAUSE_CONTINUE = 1,
    PAUSE_RESTART = 4,
    PAUSE_OPTIONS = 5,
    PAUSE_TRICK_BOOK = 6,
    PAUSE_QUIT = 7,
    PAUSE_BRIGHTNESS = 8,
    PAUSE_HUD_DETAIL = 9,
    PAUSE_SPLIT_SCREEN = 10,
    PAUSE_CAMERA_1 = 11,
    PAUSE_CAMERA_2 = 12,
    PAUSE_SONG = 13,
    PAUSE_MASTER_VOLUME = 14,
    PAUSE_MUSIC_VOLUME = 15,
    PAUSE_SPEECH_VOLUME = 16,
    PAUSE_SFX_VOLUME = 19,
    PAUSE_CHARACTER_SPEECH = 21,
};

// Descriptive name: a line of a pause menu page. Size 0x18.
struct tPauseMenuEntry {
    // Descriptive name: fills in the line.
    void Set(int id, int value, int count, int isChoice, const unsigned short* text)
    {
        Id = id;
        NumValues = count;
        Value = value;
        Text = text;
        IsChoice = isChoice;
    }

    // Descriptive name: Which option the line stands for.
    /* 0x00 */ int Id;
    /* 0x04 */ int Unknown04; // nothing uses it
    // Descriptive name: The value the option is set to.
    /* 0x08 */ int Value;
    // Descriptive name: The number of values the option can take, 0 when the line has none.
    /* 0x0C */ int NumValues;
    // Descriptive name: whether the value picks a text instead of filling a bar.
    /* 0x10 */ bool IsChoice;
    // Descriptive name: The text of the line.
    /* 0x14 */ const unsigned short* Text;
};

// Descriptive name: a page of the pause menu. Size 0x138: the callbacks are pointers to members of the overlay.
struct tPauseMenuPage {
    /* 0x000 */ char Unknown000[0x14]; // nothing uses it
    // Descriptive name: the selected line.
    /* 0x014 */ int SelectedLine;
    // Descriptive name: the number of lines.
    /* 0x018 */ int NumLines;
    /* 0x01C */ tPauseMenuEntry Entries[10];
    // Descriptive name: the page's title.
    /* 0x10C */ const unsigned short* Title;
    // Descriptive name: handles the input on the page.
    /* 0x110 */ void (cPauseMenuOverlay::*Update)();
    // Descriptive name: draws the page's back layer.
    /* 0x118 */ void (cPauseMenuOverlay::*DrawBack)();
    // Descriptive name: draws the page's front layer, if it has one.
    /* 0x120 */ void (cPauseMenuOverlay::*DrawFront)();
    // Descriptive name: called when the page opens.
    /* 0x128 */ void (cPauseMenuOverlay::*Open)();
    // Descriptive name: called when the page closes, or when another one opens on top of it.
    /* 0x130 */ void (cPauseMenuOverlay::*Close)(int closing);
};

// The pause menu. The backdrop is at 0x820.
class cPauseMenuOverlay : public cSaveOverlay {
public:
    cPauseMenuOverlay();
    virtual ~cPauseMenuOverlay() {}
    // Descriptive name: Returns the overlay itself if it's the pause menu, else 0.
    virtual cPauseMenuOverlay* getPauseMenuOverlay() { return this; }
    // Descriptive name: the trick info of the menu.
    cGameTrickInfo* getTrickInfo() { return &TrickInfo; }
    // Descriptive name: Called when the manager starts to write a file; the overrides call SettingsWriteStart.
    virtual void callbackWriteStart() { SettingsWriteStart(); }
    virtual int callbackWriteUpdate(int remaining) { return 0; }
    virtual void callbackWriteEnd() {}
    // Descriptive name: called when a write failed; the replay overlay frees its buffers.
    virtual void callbackWriteFailed() {}
    // Descriptive name: Sets the overlay up when it's shown for a player.
    virtual void onShow(int view);
    // Descriptive name: Draws the overlay's back layer.
    virtual void renderBack();
    // Descriptive name: Draws the overlay's front layer.
    virtual void renderFront();
    // Descriptive name: Updates the overlay each frame.
    virtual void updateOverlay();

    // Descriptive name: Opens a page of the pause menu on top of the current one.
    void pushPage(int page);
    // Descriptive name: Goes back to the page of the pause menu before this one.
    void popPage();
    // Descriptive name: Sets the lines of the pause menu's main page.
    void setUpMainPage();
    // Descriptive name: Draws the pause menu's main page.
    void drawMainPage();
    // Descriptive name: Handles the input on the pause menu's main page.
    void updateMainPage();
    // Descriptive name: Sets the lines of the pause menu's options page.
    void setUpOptionsPage();
    // Descriptive name: Draws the pause menu's options page.
    void drawOptionsPage();
    // Descriptive name: Handles the input on the pause menu's options page.
    void updateOptionsPage();

    // Descriptive name: The menu's pages.
    /* 0x438 */ tPauseMenuPage Pages[3];
    // Descriptive name: the open page and the one below it.
    /* 0x7E0 */ tPauseMenuPage* OpenPages[2];
    // Descriptive name: The index of the open page in the stack, -1 for none.
    /* 0x7E8 */ int PageDepth;
    // Descriptive name: whether the question on screen is about leaving the race; else it is about starting again.
    /* 0x7EC */ int IsQuitting;
    // Descriptive name: Set while the trick book is open.
    /* 0x7F0 */ int TrickBookOpen;
    // Descriptive name: The open page of the trick book.
    /* 0x7F4 */ int TrickBookPage;
    // Descriptive name: draws the buttons of the trick on the trick book's page.
    /* 0x7F8 */ cGameTrickInfo TrickInfo;
};

#endif /* UI_PAUSEMENUOVERLAY_H */
