#ifndef UI_PAUSEMENUOVERLAY_H
#define UI_PAUSEMENUOVERLAY_H

// Descriptive file name. The pause menu of the unit `ui/overlayman`. In a header of its own because its place among the
// classes is behind the results screens (ui/overlayman.h).
#include "ui/saveoverlay.h"

class cPauseMenuOverlay;

// Descriptive name: a line of a pause menu page. Size 0x18.
struct tPauseMenuEntry {
    // Descriptive name: fills in the line. Retail only has it inlined, in every place that fills one.
    void Set(int id, int value, int count, int flag, const unsigned short* text)
    {
        Id = id;
        NumValues = count;
        Value = value;
        Text = text;
        Unknown10 = flag;
    }

    // Descriptive name: Which option the line stands for.
    /* 0x00 */ int Id;
    /* 0x04 */ int Unknown04;
    // Descriptive name: The value the option is set to.
    /* 0x08 */ int Value;
    // Descriptive name: The number of values the option can take, 0 when the line has none.
    /* 0x0C */ int NumValues; // the number of values (0: the line has none)
    /* 0x10 */ bool Unknown10; // the value picks a text instead of filling a bar
    // Descriptive name: The text of the line.
    /* 0x14 */ const unsigned short* Text;
};

// Descriptive name: a page of the pause menu. Size 0x138: the callbacks are pointers to members of the overlay.
struct tPauseMenuPage {
    /* 0x000 */ char Unknown000[0x14];
    /* 0x014 */ int Unknown014;
    /* 0x018 */ int Unknown018;
    /* 0x01C */ tPauseMenuEntry Entries[10];
    /* 0x10C */ const unsigned short* Unknown10C;
    /* 0x110 */ void (cPauseMenuOverlay::*Unknown110)();
    /* 0x118 */ void (cPauseMenuOverlay::*Unknown118)();
    /* 0x120 */ void (cPauseMenuOverlay::*Unknown120)();
    /* 0x128 */ void (cPauseMenuOverlay::*Unknown128)();
    /* 0x130 */ void (cPauseMenuOverlay::*Unknown130)(int closing);
};

// The pause menu. The backdrop is at 0x820.
class cPauseMenuOverlay : public cSaveOverlay {
public:
    cPauseMenuOverlay();
    virtual ~cPauseMenuOverlay() {}
    // Descriptive name: Returns the overlay itself if it's the pause menu, else 0.
    virtual cPauseMenuOverlay* getPauseMenuOverlay() { return this; }
    // Descriptive name: the trick info of the menu.
    cGameTrickInfo* getTrickInfo() { return &Unknown7F8; }
    // Descriptive name: Called when the manager starts to write a file; the overrides call SettingsWriteStart.
    virtual void callbackWriteStart() { SettingsWriteStart(); }
    virtual int callbackWriteUpdate(int remaining) { return 0; }
    virtual void callbackWriteEnd() {}
    // Descriptive name: called when a write failed; the replay overlay frees its buffers.
    virtual void callbackWriteFailed() {}
    // Descriptive name: Sets the overlay up when it's shown for a player.
    virtual void onShow(int arg);
    // Descriptive name: Draws the overlay's back layer.
    virtual void renderBack();
    // Descriptive name: Draws the overlay's front layer.
    virtual void renderFront();
    // Descriptive name: Updates the overlay each frame.
    virtual void updateOverlay();

    // Descriptive name: Opens a page of the pause menu on top of the current one.
    void pushPage(int page); // opens a page
    // Descriptive name: Goes back to the page of the pause menu before this one.
    void popPage(); // closes the open one
    // Descriptive name: Sets the lines of the pause menu's main page.
    void setUpMainPage(); // fills in the first page
    // Descriptive name: Draws the pause menu's main page.
    void drawMainPage();
    // Descriptive name: Handles the input on the pause menu's main page.
    void updateMainPage();
    // Descriptive name: Sets the lines of the pause menu's options page.
    void setUpOptionsPage(); // fills in the options page
    // Descriptive name: Draws the pause menu's options page.
    void drawOptionsPage();
    // Descriptive name: Handles the input on the pause menu's options page.
    void updateOptionsPage();

    // Descriptive name: The menu's pages.
    /* 0x438 */ tPauseMenuPage Pages[3]; // the third is unused
    /* 0x7E0 */ tPauseMenuPage* Unknown7E0[2];
    // Descriptive name: The index of the open page in the stack, -1 for none.
    /* 0x7E8 */ int PageDepth; // the index of the open page in the stack, -1 for none
    /* 0x7EC */ int Unknown7EC; // the dialogue asks to leave (0: to start again)
    // Descriptive name: Set while the trick book is open.
    /* 0x7F0 */ int TrickBookOpen; // the trick book is open
    // Descriptive name: The open page of the trick book.
    /* 0x7F4 */ int TrickBookPage; // its page
    /* 0x7F8 */ cGameTrickInfo Unknown7F8;
};

#endif /* UI_PAUSEMENUOVERLAY_H */
