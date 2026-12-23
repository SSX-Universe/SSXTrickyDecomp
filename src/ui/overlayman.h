#ifndef UI_OVERLAYMAN_H
#define UI_OVERLAYMAN_H

// The in-game screen overlays (RTTI names) and the manager that owns them. This is the header of the unit
// `ui/overlayman` (the file's real name is unknown; SSX 3 has no such classes).
// Inline functions have out-of-line copies in that unit (#pragma implementation in the .cpp): retail has them at
// 0x1C0018-0x1C01E8, the destructor last, in the reverse of the declaration order.
#pragma interface

#include "bx/bxobjnode.h"
#include "bx/appman.h"
#include "fe3d_callees.h"

class cPadDevice;
class cReplayOverlay;
class cPauseMenuOverlay;
class cRaceResultsOverlay;
class cPopFinishOverlay;
class cPointDistributionOverlay;
class cSelectNextEventOverlay;
class cSelectNextVenueOverlay;
class cNextRaceOverlay;
class cHelpRaceOverlay;
// Descriptive name: The pad of the overlay that read the input last.
extern cPadDevice* gOverlayInputPad; // the pad of the overlay that read the input last
void func_0014EED0(void* record, float a, float b, int arg, float c, float d);

// Descriptive name: what getOverlayPicture returns, a picture of the application's 0x728 member.
struct tOverlayPicture {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ float Unknown04; // its width
    /* 0x08 */ float Unknown08; // its height
};

// The base of the overlays. Size 0x2C: the data, then a vtable pointer at 0x28. Flags has a bit per kind of
// request (show sets the bit of its argument and hide clears it; -1 is every bit).
class cScreenOverlay {
public:
    cScreenOverlay();
    virtual ~cScreenOverlay() {}
    // Each of these is overridden by one class only, which returns itself.
    // Descriptive name: Returns the overlay itself if it's the replay overlay, else 0.
    virtual cReplayOverlay* getReplayOverlay() { return 0; }
    // Descriptive name: Returns the overlay itself if it's the pause menu, else 0.
    virtual cPauseMenuOverlay* getPauseMenuOverlay() { return 0; }
    // Descriptive name: Returns the overlay itself if it's the race results overlay, else 0.
    virtual cRaceResultsOverlay* getRaceResultsOverlay() { return 0; }
    // Descriptive name: Returns the overlay itself if it's the finish overlay, else 0.
    virtual cPopFinishOverlay* getPopFinishOverlay() { return 0; }
    // Descriptive name: Returns the overlay itself if it's the point distribution overlay, else 0.
    virtual cPointDistributionOverlay* getPointDistributionOverlay() { return 0; }
    // Descriptive name: Returns the overlay itself if it selects the next event, else 0.
    virtual cSelectNextEventOverlay* getSelectNextEventOverlay() { return 0; }
    // Descriptive name: Returns the overlay itself if it selects the next venue, else 0.
    virtual cSelectNextVenueOverlay* getSelectNextVenueOverlay() { return 0; }
    // Descriptive name: Returns the overlay itself if it's the next race overlay, else 0.
    virtual cNextRaceOverlay* getNextRaceOverlay() { return 0; }
    // Descriptive name: Returns the overlay itself if it's the race help overlay, else 0.
    virtual cHelpRaceOverlay* getHelpRaceOverlay() { return 0; }
    // Descriptive name: Remembers the overlay's flags.
    virtual void saveFlags() { Unknown24 = Flags; }
    // Descriptive name: Sets the overlay's flags back to the remembered ones.
    virtual void restoreFlags() { Flags = Unknown24; }
    void func_001C0148() // calls the update of an overlay with Flags set
    {
        if (Flags) {
            updateOverlay();
        }
    }
    void func_001C0138(cPadDevice* pad) { gOverlayInputPad = pad; }
    void func_001C0128(bool a, bool b)
    {
        Unknown10 = a;
        Unknown14 = b;
    }
    bool func_001C0108() const { return Flags && Unknown10; }
    bool func_001C00E8() const { return Flags && Unknown14; }
    // Descriptive name: Tells whether the overlay is shown.
    bool isShown() const { return Flags != 0; }
    // Runs func_0014EED0 on a record of the application's 0x728 member.
    // Descriptive name: Draws the overlay picture with this index at a position and scale.
    void drawPicture(int index, float a, float b, int arg, float c, float d)
    {
        func_0014EED0(getOverlayPicture(index), a, b, arg, c, d);
    }
    // Descriptive name: Draws the overlay's back layer.
    virtual void renderBack() {}
    // Descriptive name: Draws the overlay's front layer.
    virtual void renderFront() {}
    // Descriptive name: Updates the overlay each frame.
    virtual void updateOverlay();
    // Descriptive name: Sets the overlay up when it's shown for a player.
    virtual void onShow(int arg) {}
    // Descriptive name: Cleans up when the overlay is hidden for a player.
    virtual void onHide(int arg) {}
    virtual bool func_001C0040() { return false; }
    // Descriptive name: Returns the overlay picture with this index.
    void* getOverlayPicture(int index) { return getPicture(Unknown00, index); }
    int func_001C0018() const { return Unknown18; }

    // Descriptive name: Plays the menu's select sound.
    void playSelectSound();
    void func_001A8638();
    // Descriptive name: Plays the menu's move sound.
    void playMoveSound();
    // Descriptive name: Plays the menu's back sound.
    void playBackSound();
    void func_001A8668();
    void func_001A8678();
    // Descriptive name: Returns the buttons that were just pressed on a pad.
    int getPressed(int pad);
    // Descriptive name: Returns the buttons that were just pressed on a pad, repeated while held.
    int getPressedRepeat(int pad);
    // Descriptive name: Shows the overlay for a player.
    void show(int arg);
    // Descriptive name: Hides the overlay for a player.
    void hide(int arg);
    void func_001A7F40(); // draws the overlay (slot 12) for the current view
    void func_001A8110(); // the same for slot 13

    /* 0x00 */ void* Unknown00; // the application's 0x728
    /* 0x04 */ cFont* Unknown04; // the application's menu font
    /* 0x08 */ cFont* Unknown08; // the application's title font
    /* 0x0C */ int Flags;
    /* 0x10 */ bool Unknown10;
    /* 0x14 */ bool Unknown14;
    /* 0x18 */ int Unknown18;
    /* 0x1C */ int Unknown1C;
    /* 0x20 */ int Unknown20;
    /* 0x24 */ int Unknown24; // Flags saved by saveFlags
    /* 0x28 */ // vtable pointer
};

// Fades the screen to black. Size 0x2C.
class cBlackFadeOverlay : public cScreenOverlay {
public:
    cBlackFadeOverlay() {}
    virtual ~cBlackFadeOverlay() {}
    // Descriptive name: Draws the overlay's back layer.
    virtual void renderBack();
};

// The countdown before a race. Size 0x38.
class cCountdownOverlay : public cScreenOverlay {
public:
    cCountdownOverlay() {}
    virtual ~cCountdownOverlay() {}
    // Descriptive name: Draws the overlay's back layer.
    virtual void renderBack();
    // Descriptive name: Updates the overlay each frame.
    virtual void updateOverlay();
    // Descriptive name: Sets the overlay up when it's shown for a player.
    virtual void onShow(int arg);

    /* 0x2C */ int Unknown2C;
    /* 0x30 */ int Unknown30;
    /* 0x34 */ float Unknown34;
};

// Size 0x30.
class cPopAsyncLoadOverlay : public cScreenOverlay {
public:
    cPopAsyncLoadOverlay() {}
    virtual ~cPopAsyncLoadOverlay() {}
    // Descriptive name: Draws the overlay's back layer.
    virtual void renderBack();
    // Descriptive name: Draws the overlay's front layer.
    virtual void renderFront() {}
    // Descriptive name: Updates the overlay each frame.
    virtual void updateOverlay();
    // Descriptive name: Sets the overlay up when it's shown for a player.
    virtual void onShow(int arg) { Unknown2C = 0; }

    /* 0x2C */ int Unknown2C;
};

// One of the two entries of cPopFinishOverlay. Size 0x3C.
class tPopFinishEntry {
public:
    /* 0x00 */ bool Unknown00;
    /* 0x04 */ int Unknown04; // frames until the entry fills in its text
    /* 0x08 */ bool Unknown08; // it is waiting to
    /* 0x0C */ bool Unknown0C;
    /* 0x10 */ int Unknown10; // the picture, -1 for none
    /* 0x14 */ char Unknown14[2]; // the place as a character
    /* 0x16 */ unsigned short Unknown16[0x11];
    /* 0x38 */ float Unknown38; // its alpha
};

extern int D_003CE368[]; // per view: a score

// Size 0xA4.
class cPopFinishOverlay : public cScreenOverlay {
public:
    cPopFinishOverlay() {}
    virtual ~cPopFinishOverlay() {}
    // Descriptive name: Returns the overlay itself if it's the finish overlay, else 0.
    virtual cPopFinishOverlay* getPopFinishOverlay() { return this; }
    // Descriptive name: Draws the overlay's back layer.
    virtual void renderBack();
    // Descriptive name: Draws the overlay's front layer.
    virtual void renderFront();
    // Descriptive name: Updates the overlay each frame.
    virtual void updateOverlay();
    // Descriptive name: Sets the overlay up when it's shown for a player.
    virtual void onShow(int arg);
    // Descriptive name: Cleans up when the overlay is hidden for a player.
    virtual void onHide(int arg);
    virtual bool func_001C0040() { return true; }

    /* 0x2C */ tPopFinishEntry Entries[2];
};

// Keeps 19 overlays (the retail constructor, 0x700 bytes, makes them in this order: the HUD, ..., the
// countdown at 4, the pop-finish at 7, the pop-async-load at 8, the lesson at 10, the black fade at 12, the
// lesson controller at 14, ...).
// The game holds it at 0x38 of the object the application keeps at 0x730. Size 0x5C.
class cOverlayMan : public cBxObjNode {
public:
    cOverlayMan(int bucket);
    virtual ~cOverlayMan();
    virtual void update();
    virtual void render();

    void func_001C0250(int value);
    int func_001C0258();
    // Descriptive name: Hides every overlay.
    void hideAll();
    bool func_001A77A8();
    bool func_001A77F8();
    // Descriptive name: Shows the overlay with this index for a player.
    void showOverlay(int index, int arg);
    // Descriptive name: Hides the overlay with this index for a player.
    void hideOverlay(int index, int arg);
    // Descriptive name: Gives the overlays the pad to read.
    void setPad(int pad);
    void func_001A7B30();
    void func_001A7B88();
    // Descriptive name: Returns the replay overlay.
    cReplayOverlay* getReplayOverlay();
    // Descriptive name: Returns the finish overlay.
    cPopFinishOverlay* getPopFinishOverlay();
    cScreenOverlay* func_001A7C40();
    cScreenOverlay* func_001A7C48();
    cScreenOverlay* func_001A7C50();
    // Descriptive name: Returns the pause menu.
    cPauseMenuOverlay* getPauseMenuOverlay();
    // Descriptive name: Returns the race results overlay.
    cRaceResultsOverlay* getRaceResultsOverlay();
    // Descriptive name: Returns the point distribution overlay.
    cPointDistributionOverlay* getPointDistributionOverlay();
    // Descriptive name: Returns the overlay that selects the next event.
    cSelectNextEventOverlay* getSelectNextEventOverlay();
    // Descriptive name: Returns the next race overlay.
    cNextRaceOverlay* getNextRaceOverlay();
    // Descriptive name: Returns the overlay that selects the next venue.
    cSelectNextVenueOverlay* getSelectNextVenueOverlay();

    /* 0x08 */ // vtable pointer
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ cScreenOverlay* Items[19];
};

#endif /* UI_OVERLAYMAN_H */
