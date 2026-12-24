#ifndef UI_OVERLAYMAN_H
#define UI_OVERLAYMAN_H

// The in-game screen overlays (RTTI names) and the manager that owns them. This is the header of the unit
// `ui/overlayman` (the file's real name is unknown; SSX 3 has no such classes).
// Inline functions have out-of-line copies in that unit, behind its static initialiser: retail has them at
// 0x1C0018-0x1C01E8, the destructor last, in the reverse of the declaration order. The overlays' classes follow the same
// rule, over the headers too, so their order here is the reverse of retail's: this header, ui/backdropoverlay.h,
// ui/saveoverlay.h, ui/resultsoverlay.h, ui/pausemenuoverlay.h, ui/popoverlays.h. They have no interface pragma: with it
// the destructors and the members that end in a call come at the start of the unit.

#include "bx/bxobjnode.h"
#include "bx/appman.h"
#include "ui/overlayrecord.h"
#include "fe3d_callees.h"

class cPadDevice;
class cScreenOverlay;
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
extern cPadDevice* gOverlayInputPad;

// Descriptive name: what getOverlayPicture returns, a picture of the application's 0x728 member.
struct tOverlayPicture {
    /* 0x00 */ int Unknown00;
    // Descriptive name: its width.
    /* 0x04 */ float Width;
    // Descriptive name: its height.
    /* 0x08 */ float Height;
};

// The race's overlays: the numbers showOverlay and hideOverlay take, the order cOverlayMan's constructor makes them in. The
// names are those of their classes (cHUDOverlay and so on), which the RTTI gives.
enum tOverlayId {
    kOverlayHUD = 0,
    kOverlayRaceResults = 1,
    kOverlayHiScoreRecord = 2,
    kOverlayNextRace = 3,
    kOverlayCountdown = 4,
    kOverlayReplayControl = 5,
    kOverlayPauseMenu = 6,
    kOverlayPopFinish = 7,
    kOverlayPopAsyncLoad = 8,
    kOverlayReplay = 9,
    kOverlayLesson = 10,
    kOverlayViewHiScores = 11,
    kOverlayBlackFade = 12,
    kOverlayUnlocked = 13,
    kOverlayLessonController = 14,
    kOverlayPointDistribution = 15,
    kOverlaySelectNextVenue = 16,
    kOverlaySelectNextEvent = 17,
    kOverlayHelpRace = 18,
    kNumOverlays = 19,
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

    int func_001C0258() { return ActivePad; }
    void func_001C0250(int value) { ActivePad = value; }
    // Descriptive name: Hides every overlay.
    void hideAll();
    // Descriptive name: whether a shown overlay keeps the pad from the riders.
    bool isInputBlocked();
    // Descriptive name: whether a shown overlay pauses the game.
    bool isGamePaused();
    // Descriptive name: Shows the overlay with this index for a player.
    void showOverlay(int index, int arg);
    // Descriptive name: Hides the overlay with this index for a player.
    void hideOverlay(int index, int arg);
    // Descriptive name: Gives the overlays the pad to read.
    void setPad(int pad);
    // Descriptive name: saves the flags of every overlay.
    void saveAllFlags();
    // Descriptive name: gives every overlay its saved flags back.
    void restoreAllFlags();
    // Descriptive name: Returns the replay overlay.
    cReplayOverlay* getReplayOverlay();
    // Descriptive name: Returns the finish overlay.
    cPopFinishOverlay* getPopFinishOverlay();
    // Descriptive name: returns the overlay with the replay's controls.
    cScreenOverlay* getReplayControlOverlay();
    // Descriptive name: returns the lesson's overlay.
    cScreenOverlay* getLessonOverlay();
    // Descriptive name: returns the overlay with the lesson's controller.
    cScreenOverlay* getLessonControllerOverlay();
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
    // Descriptive name: the number of the pad the overlays listen to.
    /* 0x0C */ int ActivePad;
    /* 0x10 */ cScreenOverlay* Items[19];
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
    virtual void saveFlags() { SavedFlags = Flags; }
    // Descriptive name: Sets the overlay's flags back to the remembered ones.
    virtual void restoreFlags() { Flags = SavedFlags; }
    // Descriptive name: updates the overlay if it is shown.
    void updateIfShown() // calls the update of an overlay with Flags set
    {
        if (Flags) {
            updateOverlay();
        }
    }
    // Descriptive name: sets the pad that the overlays listen to.
    void setInputPad(cPadDevice* pad) { gOverlayInputPad = pad; }
    // Descriptive name: sets whether the overlay keeps the pad from the riders, and whether it pauses the game, while
    // it is shown.
    void setBlocking(bool a, bool b)
    {
        BlocksInput = a;
        PausesGame = b;
    }
    // Descriptive name: whether the overlay is shown and keeps the pad from the riders.
    bool blocksInput() const { return Flags && BlocksInput; }
    // Descriptive name: whether the overlay is shown and pauses the game.
    bool pausesGame() const { return Flags && PausesGame; }
    // Descriptive name: Tells whether the overlay is shown.
    bool isShown() const { return Flags != 0; }
    // Runs drawPictureScaled on a record of the application's 0x728 member.
    // Descriptive name: Draws the overlay picture with this index at a position and scale.
    void drawPicture(int index, float a, float b, int arg, float c, float d)
    {
        drawPictureScaled(getOverlayPicture(index), a, b, arg, c, d);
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
    // Descriptive name: whether the overlay is shown and hidden for each view by itself.
    virtual bool isPerView() { return false; }
    // Descriptive name: Returns the overlay picture with this index.
    tOverlayPicture* getOverlayPicture(int index) { return static_cast<tOverlayPicture*>(getPicture(Pictures, index)); }
    int func_001C0018() const { return Unknown18; }

    // Descriptive name: Plays the menu's select sound.
    void playSelectSound();
    // Descriptive name: the sound of a point that is moved.
    void playPointSound();
    // Descriptive name: Plays the menu's move sound.
    void playMoveSound();
    // Descriptive name: Plays the menu's back sound.
    void playBackSound();
    // Descriptive name: plays the menu's select sound.
    void playConfirmSound();
    // Descriptive name: the sound of a point that can't be moved.
    void playRefusedSound();
    // Descriptive name: Returns the buttons that were just pressed on a pad.
    int getPressed(int pad);
    // Descriptive name: Returns the buttons that were just pressed on a pad, repeated while held.
    int getPressedRepeat(int pad);
    // Descriptive name: Shows the overlay for a player.
    void show(int arg);
    // Descriptive name: Hides the overlay for a player.
    void hide(int arg);
    // Descriptive name: draws the back of the overlay if it is shown in the current view.
    void renderBackForView();
    // Descriptive name: draws the front of the overlay if it is shown in the current view.
    void renderFrontForView();

    // Descriptive name: The application's pictures.
    /* 0x00 */ void* Pictures;
    // Descriptive name: the font of the menus.
    /* 0x04 */ cFont* MenuFont;
    // Descriptive name: the font of the titles.
    /* 0x08 */ cFont* TitleFont;
    /* 0x0C */ int Flags;
    // Descriptive name: whether the overlay keeps the pad from the riders while it is shown.
    /* 0x10 */ bool BlocksInput;
    // Descriptive name: whether the overlay pauses the game while it is shown.
    /* 0x14 */ bool PausesGame;
    /* 0x18 */ int Unknown18;
    // Descriptive name: how many frames the same buttons have been held.
    /* 0x1C */ int HeldFrames;
    // Descriptive name: the buttons that are held, for the repeat.
    /* 0x20 */ int HeldButtons;
    // Descriptive name: The flags saveFlags kept for restoreFlags.
    /* 0x24 */ int SavedFlags;
    /* 0x28 */ // vtable pointer
};

// Writes a time in hundredths of a second as text, with a minus sign for a negative one.
// Descriptive name: writes a time in hundredths of a second as text, with a minus sign for a negative one.
void formatSignedTime(int time, unsigned short* out);

// Writes a time in hundredths of a second as text: a fixed text for 50000, another for a negative time.
void formatRaceTime(int time, unsigned short* out);

#endif /* UI_OVERLAYMAN_H */
