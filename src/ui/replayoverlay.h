#ifndef UI_REPLAYOVERLAY_H
#define UI_REPLAYOVERLAY_H

// The two overlays of a replay. Keep the order of their inline functions (doc/decomp_workflow.md).

#include "replay/replay.h"
#include "ui/saveoverlay.h"

class cBoarder;
class cFont;

// Descriptive name: a picture of the full button list, placed from the list's middle.
struct tButtonListPicture {
    /* 0x0 */ float X;
    /* 0x4 */ float Y;
    /* 0x8 */ int Picture;
};

// Descriptive names: how a text of the full button list lies to its X.
enum tButtonTextAlign {
    BUTTON_TEXT_CENTRED,
    BUTTON_TEXT_FROM_X,
    BUTTON_TEXT_UP_TO_X
};

// Descriptive name: a text of the full button list, with the lines from it to its button.
struct tButtonListText {
    /* 0x00 */ float X;
    /* 0x04 */ float Y;
    /* 0x08 */ int Text;
    /* 0x0C */ int Align; // tButtonTextAlign
    /* 0x10 */ float Length; // the first line's, 0 for none
    /* 0x14 */ float Drop; // the second line's, upwards when negative
    /* 0x18 */ int Picture; // -1 for none
    /* 0x1C */ int DrawFlags; // drawPicture's, for the picture
};

// Descriptive name: how much of the control panel shows (PanelSize).
enum tReplayPanelSize {
    kReplayPanel_Hidden = 0,
    kReplayPanel_Controls = 1,
    kReplayPanel_Full = 2 // the help as well
};

// The replay's controls: the panel with the timeline, the camera's name and the list of the buttons.
class cReplayControlOverlay : public cBackdropOverlay {
public:
    cReplayControlOverlay();
    virtual ~cReplayControlOverlay();
    // Descriptive name: Draws the overlay's back layer.
    virtual void renderBack();
    // Descriptive name: Updates the overlay each frame.
    virtual void updateOverlay();
    // Descriptive name: Sets the overlay up when it's shown for a player.
    virtual void onShow(int view);
    // Descriptive name: Cleans up when the overlay is hidden for a player.
    virtual void onHide(int view);

    // Descriptive name: Puts the replay panel at the resting place for its state.
    void snapPanel();
    // Descriptive name: Moves the replay panel a step towards the resting place for its state.
    void slidePanel();
    // Descriptive name: Draws the text of the replay's state.
    void drawStateText();
    // Descriptive name: shows a message over the replay for a while.
    void showMessage(int textId);
    // Descriptive name: sets the view up in which the timeline is drawn.
    void beginTimelineView();
    // Descriptive name: ends the view that beginTimelineView set up.
    void endTimelineView();
    // Descriptive name: Draws the marks on the replay timeline.
    void drawTimelineMarks();
    // Descriptive name: Draws the replay timeline.
    void drawTimeline();
    // Descriptive name: draws the short list of the buttons, without the replay controls.
    void drawShortHelp();
    // Descriptive name: Draws the help for the replay controls.
    void drawHelp();

    // Descriptive name: draws the help in faint colours.
    void dim() { IsDimmed = true; }
    // Descriptive name: stops drawing the overlay.
    void hide() { IsHidden = true; }
    // Descriptive name: draws the help in full colours again.
    void undim() { IsDimmed = false; }
    // Descriptive name: draws the overlay again.
    void unhide() { IsHidden = false; }

    // Descriptive name: The font of the overlay's texts, the application's menu font.
    /* 0x348 */ cFont* MessageFont;
    // Descriptive name: the font of the camera's and the rider's names, the application's title font.
    /* 0x34C */ cFont* TitleFont;
    // Descriptive name: The top of the sliding panel.
    /* 0x350 */ float PanelTop;
    // Descriptive name: where the top of the panel rests when it shows the controls.
    /* 0x354 */ float ControlsTop;
    // Descriptive name: where the top of the panel rests when it shows the help as well.
    /* 0x358 */ float FullTop;
    // Descriptive name: The panel's left edge.
    /* 0x35C */ float PanelLeft;
    // Descriptive name: the panel's right edge.
    /* 0x360 */ float PanelRight;
    // Descriptive name: the panel's width.
    /* 0x364 */ float PanelWidth;
    /* 0x368 */ char Unknown368[4];
    // Descriptive name: the middle of the panel.
    /* 0x36C */ float PanelCentre;
    // Descriptive name: the width of the title.
    /* 0x370 */ int TitleWidth;
    // Descriptive name: the height of the title's font.
    /* 0x374 */ int TitleHeight;
    // Descriptive name: What the replay holds, filled by fillSaveInfo.
    /* 0x378 */ cReplaySaveInfo SaveInfo;
    // Descriptive name: the overlay's title.
    /* 0x3F0 */ unsigned short Title[0x20];
    // Descriptive name: the highlights the replay is told to follow.
    /* 0x430 */ cHighlightPlaylist Playlist;
    // Descriptive name: How many ticks the view covers.
    /* 0x460 */ int ViewTicks;
    // Descriptive name: The first tick of the view.
    /* 0x464 */ int ViewStart;
    // Descriptive name: how many ticks of the old view stay when the view moves on.
    /* 0x468 */ int ScrollTicks;
    // Descriptive name: The tick at which the marked part starts.
    /* 0x46C */ int MarkStartTick;
    // Descriptive name: counts the frames, from 0 again after 60; nothing reads it.
    /* 0x470 */ int FrameCount;
    // Descriptive name: how many ticks the view still has to move to its place, 5 a frame.
    /* 0x474 */ int ScrollOffset;
    // Descriptive name: How opaque the message is.
    /* 0x478 */ float MessageAlpha;
    // Descriptive name: how many frames the message stays before it fades.
    /* 0x47C */ int MessageFrames;
    // Descriptive name: The message's text id.
    /* 0x480 */ int MessageText;
    // Descriptive name: The player the replay follows.
    /* 0x484 */ int Player;
    // Descriptive name: what the panel shows, a tReplayPanelSize.
    /* 0x488 */ int PanelSize;
    // Descriptive name: the largest PanelSize: kReplayPanel_Full with the full controls, else kReplayPanel_Controls.
    /* 0x48C */ int MaxPanelSize;
    // Descriptive name: How many frames a repeating button has been held.
    /* 0x490 */ int RepeatFrames;
    // Descriptive name: The button that repeats.
    /* 0x494 */ int RepeatButton;
    // Descriptive name: whether the overlay isn't drawn.
    /* 0x498 */ bool IsHidden;
    // Descriptive name: whether the overlay is drawn in faint colours.
    /* 0x49C */ bool IsDimmed;
    // Descriptive name: Set while a part is being marked.
    /* 0x4A0 */ bool Marking;
    // Descriptive name: Set while the panel slides.
    /* 0x4A4 */ bool PanelMoving;
    // Descriptive name: whether the options ask for the full controls.
    /* 0x4A8 */ bool FullControls;
};

// Descriptive names: what cReplayOverlay does (OverlayState).
enum tReplayOverlayState {
    REPLAY_OVERLAY_SAVING,
    REPLAY_OVERLAY_PLAYING,
    REPLAY_OVERLAY_MENU,
    REPLAY_OVERLAY_RESUMING, // only for setState, which goes on to PLAYING
    REPLAY_OVERLAY_ASKING_TO_LEAVE,
    REPLAY_OVERLAY_LEAVING
};

// Descriptive names: the lines of cReplayOverlay's menu.
enum tReplayMenuLine {
    REPLAY_MENU_SAVE,
    REPLAY_MENU_EXIT,
    REPLAY_MENU_CONTINUE
};

// The menu over a replay: save it, leave it or go back to it.
class cReplayOverlay : public cSaveOverlay {
public:
    cReplayOverlay();
    virtual ~cReplayOverlay() {}
    // Descriptive name: Returns the overlay itself if it's the replay overlay, else 0.
    virtual cReplayOverlay* getReplayOverlay() { return this; }
    // Descriptive name: sets the overlay to show after this one.
    void setNextOverlay(int value) { NextOverlay = value; }
    // Descriptive name: the sound of a choice; nothing calls it.
    void playConfirm() { playConfirmSound(); }
    // Descriptive name: the sound of going back; nothing calls it.
    void playBack() { playBackSound(); }
    // Descriptive name: the sound of moving between lines; nothing calls it.
    void playMove() { playMoveSound(); }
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
    virtual void onShow(int view);
    // Descriptive name: Cleans up when the overlay is hidden for a player.
    virtual void onHide(int view);
    // Descriptive name: Draws the overlay's back layer.
    virtual void renderBack();

    // Descriptive name: changes the overlay's state and does what goes with it.
    void setState(int state);
    // Descriptive name: opens the menu while the replay plays, if the pad is the one that the menus read or that one is
    // unplugged.
    void openMenu(int pad);
    // Descriptive name: Handles the input in the replay menu.
    void updateMenu();
    // Descriptive name: Handles the answer to the question whether to quit the replay.
    void updateQuitMessage();
    // Descriptive name: Draws the replay menu.
    void drawReplayMenu();

    // Descriptive name: what the overlay does (tReplayOverlayState).
    /* 0x438 */ int OverlayState;
    // Descriptive name: The selected line of the menu.
    /* 0x43C */ int SelectedLine;
    // Descriptive name: The overlay to open afterwards, -1 for none.
    /* 0x440 */ int NextOverlay;
    // Descriptive name: The rider the camera goes back to.
    /* 0x444 */ cBoarder* PreviousRider;
    // Descriptive name: The player the replay follows.
    /* 0x448 */ int Player;
};

#endif /* UI_REPLAYOVERLAY_H */
