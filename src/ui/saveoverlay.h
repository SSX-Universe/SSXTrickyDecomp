#ifndef UI_SAVEOVERLAY_H
#define UI_SAVEOVERLAY_H

// The overlays of the unit `ui/overlayman` that also act as memory card screens. cSaveOverlay (RTTI name: the string
// "12cSaveOverlay" in the type-info function at 0x1BFF08) derives from cMCOverlayManager and has cBackdropOverlay as
// a virtual base: its constructor (0x1B8568) takes the in-charge flag in a1 and builds the backdrop at 0x438 when
// asked to, so every constructor and destructor here has a flag parameter. The vtable pointer of the memory card
// part is at 0x428, the pointer to the backdrop at 0x42C. In the pause overlay the backdrop sits at 0x820, after
// the overlay's own data.
// The inline functions have out-of-line copies in the unit (#pragma implementation in the .cpp).
#pragma interface

#include "main/memcard.h"
#include "ui/backdropoverlay.h"
#include "input/padcache.h"
#include "math/vector.h"
#include "ui/overlayman_callees.h"
#include "_Unknown/tu_00196128.h"
#include "render/bxps2tex.h"
#include "_Unknown/tu_00154688.h"

// Size 0x438 without the backdrop. Overrides of cMCOverlayManager slots 2, 13, 15, 16, 17, 23, 26 and 47-53.
class cSaveOverlay : public cMCOverlayManager, public virtual cBackdropOverlay {
public:
    cSaveOverlay();
    virtual ~cSaveOverlay() {}
    // The buttons pressed on the last pad that was read; clears its Unknown2C.
    // Descriptive name: Returns the buttons that were just pressed; the base class returns none.
    virtual int getInput()
    {
        int pressed = gOverlayInputPad->Unknown10 & ~gOverlayInputPad->Unknown0C;
        gOverlayInputPad->Unknown2C = 0;
        return pressed;
    }
    // Descriptive name: Draws the text in a box with a yes and a no.
    virtual void drawQuestion(const unsigned short* title, const unsigned short* text, const unsigned short* other, int flag);
    // Descriptive name: Draws the text in a box.
    virtual void drawMessage(const unsigned short* text);
    // Descriptive name: Draws the save screen.
    virtual void drawSaveScreen();
    // Descriptive name: Draws the message shown while a file is saved.
    virtual void drawSaving();
    // Descriptive name: Draws the screen that lists the memory card slots.
    virtual void drawDeviceSelect();
    virtual void func_001D3A88();
    virtual void OnHighlightNextDevice();
    virtual void OnHighlightPrevDevice();
    virtual void func_001D3A58();
    virtual void OnHighlightNextFile();
    virtual void OnHighlightPrevFile();
    virtual void func_001D3A50();
    virtual void func_001D3A48();
    // Descriptive name: Draws a filled rectangle.
    void drawRect(const tARGB& colour, float x, float y, float width, float height); // draws a rectangle
    // Descriptive name: Tells whether the memory card manager is running for the overlay.
    bool isManagerActive() { return Unknown430 == 2; }
    void func_001BFDF8(int value) { TitleText = value; }

    /* 0x42C */ // pointer to the virtual base cBackdropOverlay
    /* 0x430 */ int Unknown430; // 1 when the dialogue asks to save, 2 while the memory card screen runs
    // Descriptive name: The text id of the title.
    /* 0x434 */ int TitleText; // 0x1C2 after construction
};

extern const unsigned short* D_00338230[4];

class cPauseMenuOverlay;

// Descriptive name: a line of a pause menu page. Size 0x18.
struct tPauseMenuEntry {
    // Descriptive name: fills in the line. Retail only has it inlined, in every place that fills one.
    void Set(int id, int value, int count, int flag, const unsigned short* text)
    {
        Unknown00 = id;
        Unknown0C = count;
        Unknown08 = value;
        Unknown14 = text;
        Unknown10 = flag;
    }

    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int Unknown08;
    /* 0x0C */ int Unknown0C; // the number of values (0: the line has none)
    /* 0x10 */ bool Unknown10; // the value picks a text instead of filling a bar
    /* 0x14 */ const unsigned short* Unknown14;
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
    cGameTrickInfo* func_001BE848() { return &Unknown7F8; }
    // Descriptive name: Called when the manager starts to write a file; the overrides call SettingsWriteStart.
    virtual void callbackWriteStart() { SettingsWriteStart(); }
    virtual int callbackWriteUpdate(int remaining) { return 0; }
    virtual void callbackWriteEnd() {}
    virtual void func_001D3AE0() {}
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

// The points screen after a race. The backdrop is at 0x44C.
class cPointDistributionOverlay : public cSaveOverlay {
public:
    cPointDistributionOverlay() { SelectedStat = 0; }
    virtual ~cPointDistributionOverlay() {}
    // Descriptive name: Returns the overlay itself if it's the point distribution overlay, else 0.
    virtual cPointDistributionOverlay* getPointDistributionOverlay() { return this; }
    // Descriptive name: Sets the overlay up when it's shown for a player.
    virtual void onShow(int arg);
    // Descriptive name: Cleans up when the overlay is hidden for a player.
    virtual void onHide(int arg);
    // Descriptive name: Updates the overlay each frame.
    virtual void updateOverlay();
    // Descriptive name: Draws the overlay's front layer.
    virtual void renderFront();
    // Descriptive name: Called when the manager starts to write a file; the overrides call SettingsWriteStart.
    virtual void callbackWriteStart();

    int func_001BA300();

    /* 0x438 */ int Unknown438;
    /* 0x43C */ int Unknown43C;
    // Descriptive name: The selected stat, 0 to 3.
    /* 0x440 */ int SelectedStat; // the selected stat (0-3)
    /* 0x444 */ int Unknown444;
    // Descriptive name: The seconds left before the screen closes.
    /* 0x448 */ float TimeLeft; // the time left once Unknown444 is set
};

// The screen that offers the next event. The backdrop is at 0x478.
class cSelectNextEventOverlay : public cSaveOverlay {
public:
    cSelectNextEventOverlay() { Unknown464 = false; }
    virtual ~cSelectNextEventOverlay() {}
    // Descriptive name: Returns the overlay itself if it selects the next event, else 0.
    virtual cSelectNextEventOverlay* getSelectNextEventOverlay() { return this; }
    void func_001BDA30(bool value) { Unknown464 = value; }
    // Descriptive name: Sets the overlay up when it's shown for a player.
    virtual void onShow(int arg);
    // Descriptive name: Updates the overlay each frame.
    virtual void updateOverlay();
    // Descriptive name: Draws the overlay's front layer.
    virtual void renderFront();
    // Descriptive name: Called when the manager starts to write a file; the overrides call SettingsWriteStart.
    virtual void callbackWriteStart();

    // Descriptive name: The texts of the five lines.
    /* 0x438 */ const unsigned short* LineTexts[5]; // the texts of the lines
    // Descriptive name: Whether each line can be chosen.
    /* 0x44C */ bool LineEnabled[5]; // nonzero: the line can be chosen
    // Descriptive name: The selected line, 0 to 4.
    /* 0x460 */ int SelectedLine; // the selected line (0-4)
    /* 0x464 */ bool Unknown464;
    /* 0x468 */ float Unknown468;
    /* 0x46C */ float Unknown46C;
    /* 0x470 */ float Unknown470;
    /* 0x474 */ char Unknown474[4];
};

extern int D_0037ED20; // the numbers of entries of the tables getRaceVenue, getShowoffVenue and getVenue read
extern int D_0037ED24;
extern int D_0037ED28;
extern unsigned short D_003CE378[][0x28]; // the texts of the venue lines
extern int D_0033D6B0[4]; // pictures

// The screen that offers the next venue (RTTI name: the string "23cSelectNextVenueOverlay" in the type-info
// function at 0x1BE088, which calls cSaveOverlay's). The backdrop is at 0x570.
class cSelectNextVenueOverlay : public cSaveOverlay {
public:
    cSelectNextVenueOverlay() { Unknown55C = false; }
    virtual ~cSelectNextVenueOverlay() {}
    // Descriptive name: Returns the overlay itself if it selects the next venue, else 0.
    virtual cSelectNextVenueOverlay* getSelectNextVenueOverlay() { return this; }
    void func_001BDD88(bool value) { Unknown55C = value; }
    // Descriptive name: Sets the overlay up when it's shown for a player.
    virtual void onShow(int arg);
    // Descriptive name: Updates the overlay each frame.
    virtual void updateOverlay();
    // Descriptive name: Draws the overlay's front layer.
    virtual void renderFront();
    // Descriptive name: Called when the manager starts to write a file; the overrides call SettingsWriteStart.
    virtual void callbackWriteStart();

    // Descriptive name: The number of lines: the venues and two more.
    /* 0x438 */ int NumLines; // the number of lines
    // Descriptive name: The number of venues listed.
    /* 0x43C */ int NumVenues; // the number of venues
    // Descriptive name: The venue of each line.
    /* 0x440 */ tVenue Venues[13]; // the venues
    // Descriptive name: The text of each line.
    /* 0x474 */ unsigned short* LineTexts[15]; // the text of each line, in D_003CE378
    // Descriptive name: Whether each venue can be chosen.
    /* 0x4B0 */ bool VenueEnabled[13]; // nonzero: the venue can be chosen
    /* 0x4E4 */ char Unknown4E4[8];
    // Descriptive name: The picture of each venue.
    /* 0x4EC */ int VenuePictures[13]; // the picture of each venue
    /* 0x520 */ char Unknown520[0x38];
    // Descriptive name: The selected line.
    /* 0x558 */ int SelectedLine; // the selected line
    /* 0x55C */ bool Unknown55C;
    /* 0x560 */ float Unknown560;
    /* 0x564 */ float Unknown564;
    /* 0x568 */ char Unknown568[8];
};

#endif /* UI_SAVEOVERLAY_H */
