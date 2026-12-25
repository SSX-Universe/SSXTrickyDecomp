#ifndef FE_FE3DSTATEBASE_H
#define FE_FE3DSTATEBASE_H

#include "ui/uilistops.h"
#include "fe/fe3dwidget.h"
#include "ui/fe3dgroup.h"

// Descriptive file name (the real one isn't known).

class cFE3DWGroup;
class cFE3DMenu;
struct tOverlayPicture;

// Descriptive names, after the classes: the kinds of screen (cFE3DState::getStateType).
enum tScreenType {
    kScreen_Title = 0,
    kScreen_ModeSelect = 1,
    kScreen_EventSelect = 2,
    kScreen_NumPlayers = 3,
    kScreen_CharacterSelect = 4,
    kScreen_CharacterAccept = 5,
    kScreen_CharacterModify = 6,
    kScreen_TrickBook = 7,
    kScreen_VenueSelect = 8,
    kScreen_DifficultySelect = 9,
    kScreen_UserName = 10,
    kScreen_DVDContent = 11,
    kScreen_Video = 12,
    kScreen_MemoryCard = 13,
    kScreen_Other = 15,
};

// Descriptive names: what a screen is doing (cFE3DState::Phase).
enum tScreenPhase {
    kPhase_Opening = 0,
    kPhase_ClosingBack = 1,
    kPhase_Open = 2,
    kPhase_ClosingForward = 3,
    kPhase_WaitingForCamera = 4, // closed, but the camera is still on its way to the next screen
    kPhase_Done = 5
};

// Descriptive names: how the picture fades between two screens.
enum tScreenFade {
    kFade_None = 0,
    kFade_InAndOut = 1, // the colour comes and goes, half a second each
    kFade_Out = 2 // the colour is there at once, and goes in one and a half seconds
};

// Base of the front end's screens (RTTI name): a title at the top, a menu on a panel, and help and buttons at the bottom.
class cFE3DState : public cListNode {
public:
    cFE3DState();
    virtual ~cFE3DState();
    // Descriptive name: Returns what the screen is doing: opening, open, closing or done.
    int getPhase() { return Phase; }
    // Descriptive name: Whether the screen is open.
    int isOpen() { return Phase == kPhase_Open; }
    // Descriptive name: Whether the screen has done its closing.
    int isDone() { return Phase == kPhase_Done; }
    // Descriptive name: Starts moving the panels in.
    virtual void startOpening();
    // Descriptive name: Starts the way back: fades if asked to and moves the panels out.
    virtual void startClosingBack();
    // Descriptive name: Starts the way to the next screen: fades if asked to and moves the panels out.
    virtual void startClosingForward();
    // Descriptive name: Marks the screen as open.
    virtual void markOpen() { Phase = kPhase_Open; }
    // Descriptive name: Ends the closing: goes back to the screen before, or creates the next one.
    virtual void finishClosing();
    // Descriptive name: Ends the opening or closing at once.
    virtual void skipTransition();
    // Descriptive name: Goes on to the next step when the panels have stopped moving.
    virtual void updateTransition();
    // Descriptive name: Creates the screen that the selection leads to, 0 for none.
    virtual cFE3DState* createNextState() { return 0; }
    // Descriptive name: Stores whether square opens the options.
    void setOptionsAllowed(int value) { OptionsAllowed = value; }
    // Descriptive name: Stores whether the player can go back from the screen.
    void setBackAllowed(int value) { BackAllowed = value; }
    // Descriptive name: Whether the player can go back from the screen.
    int isBackAllowed() { return BackAllowed; }
    // Descriptive name: Stores the kind of fade on the way back.
    void setBackFade(int value) { BackFade = value; }
    // Descriptive name: Stores the kind of fade on the way to the next screen.
    void setForwardFade(int value) { ForwardFade = value; }
    // Descriptive name: Stores whether select may rush the camera script.
    void setCameraSkippable(int value) { CameraSkippable = value; }
    // Descriptive name: Whether select may rush the camera script.
    int isCameraSkippable() { return CameraSkippable; }
    // Descriptive name: Called once before the state is pushed; every override builds its widgets here.
    virtual void onCreateScreen() {}
    // Descriptive name: Stores the number of the pad that selected the character, counted from 1.
    void setCurrentCtrl(char value) { CurrentCtrl = value; }
    // Descriptive name: Returns the number of the pad that selected the character, counted from 1.
    char getCurrentCtrl() { return CurrentCtrl; }
    // Descriptive name: Stores the mask of the pads that the screen listens to, one bit each.
    void setAllCtrlBits(char value) { CtrlBits = value; }
    // Descriptive name: Returns the mask of the pads that the screen listens to, one bit each.
    char getCtrlBitMask() { return CtrlBits; }
    // Descriptive name: Takes all pads out of the mask.
    void clearAllCtrlBits() { CtrlBits = 0; }
    // Descriptive name: Called when the state is popped; deletes the widgets.
    virtual void onDestroyScreen();
    // Descriptive name: Returns the number of the kind of screen.
    virtual int getStateType() { return kScreen_Other; }
    // Descriptive name: Called with the other state when this one becomes the top of the stack.
    virtual void onGainFocus(cFE3DState* other);
    // Descriptive name: Called with the other state when this one stops being the top of the stack.
    virtual void onLoseFocus(cFE3DState* other);
    // Descriptive name: Lays out all of the screen's widgets.
    virtual void formatWidgets();
    // Descriptive name: Called every frame on the top state by the stack's update.
    virtual void onUpdate();
    // Descriptive name: Called when the screen starts to close on the way back.
    virtual void onStartClosingBack() {}
    // Descriptive name: Called when the opening has ended.
    virtual void onOpened() {}
    // Descriptive name: Called when the closing on the way to the next screen has ended.
    virtual void onClosedForward() {}
    // Descriptive name: Stores the player that the screen is for, counted from 0.
    void setUserNum(char value) { UserNum = value; }
    // Descriptive name: Returns the player that the screen is for, counted from 0.
    char getUserNum() { return UserNum; }
    // Descriptive name: Returns the widget with the focus.
    cFE3DWidget* getFocusedWidget() { return FocusedWidget; }
    // Descriptive name: Adds a widget to the front of the screen's group.
    void addWidgetToFront(cFE3DWidget* widget) { RootGroup->addToFront(widget); }
    // Descriptive name: Adds a widget to the end of the screen's group.
    void addWidgetToEnd(cFE3DWidget* widget) { RootGroup->addToEnd(widget); }
    // Descriptive name: Returns the group that holds all of the screen's widgets.
    cFE3DGroup* getRootGroup() { return RootGroup; }
    // Descriptive name: Returns the panel that holds the menu.
    cFE3DWGroup* getMenuPanel() { return MenuPanel; }
    // Descriptive name: Returns the screen's menu.
    cFE3DMenu* getMenu() { return Menu; }
    // Descriptive name: Returns the panel with the title.
    cFE3DWidget* getTitlePanel() { return TitlePanel; }
    // Descriptive name: Returns the panel that comes in from the bottom.
    cFE3DWidget* getBottomPanel() { return BottomPanel; }
    // Descriptive name: Returns the widget that shows the help text.
    cFE3DWidget* getHelpText() { return HelpText; }
    void func_002763B8(int value) { Unknown50 = value; }
    // Descriptive name: Called when the player goes back from a widget.
    virtual void onBack(cFE3DWidget* widget);
    // Descriptive name: Called with the old and the new entry when the selection changes.
    virtual void onSelectionChange(cFE3DWidget* previous, cFE3DWidget* next);
    // Descriptive name: Called with the progress bar whose value the player changed. It is a cFE3DProgressBar, read as ints.
    virtual void onValueChange(const int* bar) {}
    // Descriptive name: Called when the player presses circle on a menu entry.
    virtual void onCircle(cFE3DWidget* widget) {}
    // Descriptive name: Called when the player presses square on a menu entry.
    virtual void onSquare(cFE3DWidget* widget) {}
    // Descriptive name: Called when the player selects a widget.
    virtual void onSelect(cFE3DWidget* widget);

    // Descriptive name: makes the screen's frame, dialog and list. The mask says which buttons it has, by tMenuCommandId.
    void createScreen(float y, int titleId, int mask);
    // Descriptive name: makes the screen's frame, dialog and menu list.
    void createMenuScreen(float y, int titleId, int mask);
    // Descriptive name: formats the list and puts it in its place, when the entries are in.
    void finishList();
    // Descriptive name: Shows one button for each command in the mask and hides the others.
    void enableButtons(int mask);
    // Descriptive name: makes the column of buttons at the bottom of the screen.
    void createButtons(int mask, cFE3DWidget* parent);
    // Descriptive name: makes the screen's frame with its title and buttons.
    void createFrame(int titleId, int mask, int duration);
    // Descriptive name: makes the screen's dialog.
    void createDialog(float y, int duration);
    // Descriptive name: makes the list of a screen made by createScreen.
    void createList(cFE3DWidget* parent);
    // Descriptive name: makes the list of a screen made by createMenuScreen.
    void createMenuList(cFE3DWidget* parent);
    // Descriptive name: changes the height of the screen's panel.
    void resizePanel(float y);
    // Descriptive name: Moves the focus to a widget, or away from the old one for 0.
    void setFocusedWidget(cFE3DWidget* widget);
    // Descriptive name: counts the buttons with different icons.
    int countButtons();
    // Descriptive name: Sets the text of the title panel and fits the panel to it.
    void setTitle(int id);
    // Descriptive name: Returns the overlay picture with the index.
    tOverlayPicture* getOverlayPicture(int index);
    // Descriptive name: Returns the command button with the ID.
    cListNode* getButton(int id);
    // Descriptive name: Whether the state listens to a pad.
    int isCtrlBitSet(char bit);
    // Descriptive name, as in SSX 3: adds one pad to the mask, or all pads for a negative number.
    void setCtrlBitsByCtrlIndex(char index);
    // Descriptive name, as in SSX 3: takes one pad out of the mask.
    void clearCtrlBits(char bit);

    // Descriptive name: What the screen is doing, a tScreenPhase.
    /* 0x10 */ int Phase;
    // Descriptive name: The screen that follows this one.
    /* 0x14 */ cFE3DState* NextState;
    // Descriptive name: Whether the options screen can be opened from here.
    /* 0x18 */ int OptionsAllowed;
    // Descriptive name: Whether the player can go back from here.
    /* 0x1C */ int BackAllowed;
    // Descriptive name: How the screen fades when the player goes back, a tScreenFade.
    /* 0x20 */ int BackFade;
    // Descriptive name: How the screen fades when the player goes on, a tScreenFade.
    /* 0x24 */ int ForwardFade;
    // Descriptive name: Whether a button skips the camera's move.
    /* 0x28 */ int CameraSkippable;
    // Descriptive name: The pad that controls the screen.
    /* 0x2C */ char CurrentCtrl;
    // Descriptive name: The pads that may control the screen, one bit each.
    /* 0x2D */ char CtrlBits;
    // Descriptive name: The number of the player the screen belongs to.
    /* 0x2E */ char UserNum;
    // Descriptive name: The widget that has the focus.
    /* 0x30 */ cFE3DWidget* FocusedWidget;
    // Descriptive name: The group all widgets of the screen are in.
    /* 0x34 */ cFE3DGroup* RootGroup;
    // Descriptive name: The panel the menu is in.
    /* 0x38 */ cFE3DWGroup* MenuPanel;
    // Descriptive name: The screen's menu.
    /* 0x3C */ cFE3DMenu* Menu;
    // Descriptive name: The panel the title is in.
    /* 0x40 */ cFE3DWidget* TitlePanel;
    // Descriptive name: The panel at the bottom with the help text and the buttons.
    /* 0x44 */ cFE3DWidget* BottomPanel;
    // Descriptive name: The menu of the button hints at the bottom.
    /* 0x48 */ cFE3DMenu* Buttons;
    // Descriptive name: The help text at the bottom.
    /* 0x4C */ cFE3DWidget* HelpText;
    /* 0x50 */ int Unknown50; // 0; only func_002763B8 changes it, and nothing calls that
};

#endif /* FE_FE3DSTATEBASE_H */
