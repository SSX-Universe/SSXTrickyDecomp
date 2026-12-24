#ifndef UI_REPLAYOVERLAY_H
#define UI_REPLAYOVERLAY_H

// The two overlays of a replay. GCC writes the inline functions of both classes in ui/replayoverlay, after its static
// initialiser, the last one declared first.

#include "replay/replay.h"
#include "ui/saveoverlay.h"

class cBoarder;
class cFont;

// A picture of the full button list, from the list's middle. Size 0xC.
// Descriptive name: A picture of the full button list.
struct tButtonListPicture {
    /* 0x0 */ float X;
    /* 0x4 */ float Y;
    /* 0x8 */ int Picture;
};

// A text of the full button list, with the lines from it to its button. Size 0x20.
// Descriptive name: A text of the full button list with the lines to its button.
struct tButtonListText {
    /* 0x00 */ float X;
    /* 0x04 */ float Y;
    /* 0x08 */ int Text;
    /* 0x0C */ int Align; // 0 centred, 1 from X, 2 up to X
    /* 0x10 */ float Length; // the first line's, 0 for none
    /* 0x14 */ float Drop; // the second line's, upwards when negative
    /* 0x18 */ int Picture; // -1 for none
    /* 0x1C */ int Unknown1C; // how the picture is drawn, 0 for from its corner
};

// The replay's controls (RTTI name: the string "21cReplayControlOverlay" in the type-info function at 0x1F0808,
// which calls cBackdropOverlay's). Its vtable is at 0x394338.
class cReplayControlOverlay : public cBackdropOverlay {
public:
    cReplayControlOverlay();
    virtual ~cReplayControlOverlay();
    // Descriptive name: Draws the overlay's back layer.
    virtual void renderBack();
    // Descriptive name: Updates the overlay each frame.
    virtual void updateOverlay();
    // Descriptive name: Sets the overlay up when it's shown for a player.
    virtual void onShow(int arg);
    // Descriptive name: Cleans up when the overlay is hidden for a player.
    virtual void onHide(int arg);

    // Descriptive name: Puts the replay panel at the resting place for its state.
    void snapPanel();
    // Descriptive name: Moves the replay panel a step towards the resting place for its state.
    void slidePanel();
    // Descriptive name: Draws the text of the replay's state.
    void drawStateText(); // the panel's texts
    // Descriptive name: shows a message over the replay for a while.
    void showMessage(int value);
    // Descriptive name: sets the view up in which the timeline is drawn.
    void beginTimelineView();
    // Descriptive name: ends the view that beginTimelineView set up.
    void endTimelineView();
    // Descriptive name: Draws the marks on the replay timeline.
    void drawTimelineMarks();
    // Descriptive name: Draws the replay timeline.
    void drawTimeline();
    // Descriptive name: draws the short list of the buttons, without the replay controls.
    void drawShortHelp(); // the short list of the buttons, without the replay controls
    // Descriptive name: Draws the help for the replay controls.
    void drawHelp(); // the full list of the buttons

    // Declared in the reverse of the order retail keeps their copies in.
    // Descriptive name: draws the help in faint colours.
    void dim() { Unknown49C = true; }
    void func_001F07E8() { Unknown498 = true; }
    // Descriptive name: draws the help in full colours again.
    void undim() { Unknown49C = false; }
    void func_001F07D8() { Unknown498 = false; }

    // Descriptive name: The font of the overlay's texts, the application's menu font.
    /* 0x348 */ cFont* MessageFont;
    /* 0x34C */ cFont* Unknown34C;
    // Descriptive name: The top of the sliding panel.
    /* 0x350 */ float PanelTop; // the top of the panel, which slides to one of the next two
    /* 0x354 */ float Unknown354;
    /* 0x358 */ float Unknown358;
    // Descriptive name: The panel's left edge.
    /* 0x35C */ float PanelLeft; // the panel's left, right and width
    /* 0x360 */ float Unknown360;
    /* 0x364 */ float Unknown364;
    /* 0x368 */ char Unknown368[4];
    /* 0x36C */ float Unknown36C;
    /* 0x370 */ int Unknown370; // the width of the title
    /* 0x374 */ int Unknown374; // the height of the title's font
    // Descriptive name: What the replay holds, filled by fillSaveInfo.
    /* 0x378 */ cReplaySaveInfo SaveInfo; // what the replay holds
    /* 0x3F0 */ unsigned short Unknown3F0[0x20]; // the title
    // Descriptive name: the highlights the replay is told to follow.
    /* 0x430 */ cHighlightPlaylist Playlist;
    // Descriptive name: How many ticks the view covers.
    /* 0x460 */ int ViewTicks; // how many ticks the close view covers
    // Descriptive name: The first tick of the view.
    /* 0x464 */ int ViewStart; // the first of them, before Unknown474 is added
    /* 0x468 */ int Unknown468;
    // Descriptive name: The tick at which the marked part starts.
    /* 0x46C */ int MarkStartTick; // the tick a marked part starts at
    /* 0x470 */ int Unknown470;
    /* 0x474 */ int Unknown474;
    // Descriptive name: How opaque the message is.
    /* 0x478 */ float MessageAlpha; // how opaque the message is
    /* 0x47C */ int Unknown47C;
    // Descriptive name: The message's text id.
    /* 0x480 */ int MessageText; // the message's string id
    // Descriptive name: The player the replay follows.
    /* 0x484 */ int Player; // the player the replay follows
    /* 0x488 */ int Unknown488;
    /* 0x48C */ int Unknown48C;
    // Descriptive name: How many frames a repeating button has been held.
    /* 0x490 */ int RepeatFrames; // how many frames a repeating button has been held
    // Descriptive name: The button that repeats.
    /* 0x494 */ int RepeatButton; // that button
    /* 0x498 */ bool Unknown498;
    /* 0x49C */ bool Unknown49C; // the panel is drawn dimmed
    // Descriptive name: Set while a part is being marked.
    /* 0x4A0 */ bool Marking; // a part is being marked
    // Descriptive name: Set while the panel slides.
    /* 0x4A4 */ bool PanelMoving; // the panel is sliding
    /* 0x4A8 */ bool Unknown4A8;
};

// The menu over a replay: save it, leave it or go back to it. RTTI at 0x1F0780 identifies the save overlay base. The
// backdrop is a virtual base, at 0x44C.
class cReplayOverlay : public cSaveOverlay {
public:
    cReplayOverlay();
    virtual ~cReplayOverlay() {}
    // Descriptive name: Returns the overlay itself if it's the replay overlay, else 0.
    virtual cReplayOverlay* getReplayOverlay() { return this; }
    // Descriptive name: sets the overlay to show after this one.
    void setNextOverlay(int value) { NextOverlay = value; }
    void func_001F0588() { playConfirmSound(); }
    void func_001F0580() { playBackSound(); }
    void func_001F0578() { playMoveSound(); }
    // Descriptive name: Returns the buttons that were just pressed; the base class returns none.
    virtual int getInput();
    virtual void callbackWriteEnd();
    // Descriptive name: called when a write failed; the replay overlay frees its buffers.
    virtual void callbackWriteFailed();
    virtual int callbackWriteUpdate(int remaining);
    // Descriptive name: Called when the manager starts to write a file; the overrides call SettingsWriteStart.
    virtual void callbackWriteStart();
    // Descriptive name: Updates the overlay each frame.
    virtual void updateOverlay();
    // Descriptive name: Sets the overlay up when it's shown for a player.
    virtual void onShow(int arg);
    // Descriptive name: Cleans up when the overlay is hidden for a player.
    virtual void onHide(int arg);
    // Descriptive name: Draws the overlay's back layer.
    virtual void renderBack();

    // Descriptive name: Sets the state of the replay overlay.
    void setState(int state); // changes Unknown438 and does what goes with it
    void func_001EFDB0(int pad);
    // Descriptive name: Handles the input in the replay menu.
    void updateMenu();
    // Descriptive name: Handles the answer to the question whether to quit the replay.
    void updateQuitMessage();
    // Descriptive name: Draws the replay menu.
    void drawReplayMenu();

    // Descriptive name: What the overlay does: 0 saving, 1 playing, 2 menu, 4 asking to leave, 5 leaving.
    /* 0x438 */ int OverlayState; // 0 saving, 1 playing, 2 the menu, 4 asking whether to leave, 5 leaving
    // Descriptive name: The selected line of the menu.
    /* 0x43C */ int SelectedLine; // the selected line of the menu
    // Descriptive name: The overlay to open afterwards, -1 for none.
    /* 0x440 */ int NextOverlay; // the overlay to open afterwards, -1 for none
    // Descriptive name: The rider the camera goes back to.
    /* 0x444 */ cBoarder* PreviousRider; // the rider the camera goes back to
    // Descriptive name: The player the replay follows.
    /* 0x448 */ int Player; // the player the replay follows
};

#endif /* UI_REPLAYOVERLAY_H */
