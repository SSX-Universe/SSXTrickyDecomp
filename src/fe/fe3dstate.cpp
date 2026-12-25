// Descriptive file name (the real one isn't known).
#include "common.h"
#include "main/textids.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#include "ai/motionstates.h"
#include "bx/appman.h"
#include "fe/fe3dscene.h"
#include "fe/fe3dstate.h"
#include "fe/fe3dwgroup.h"
#include "fe/fe3dsound.h"
#include "video/videoplayer.h"
#include "fe/fe3dtextentry.h"
#endif
#include "fe/fe3dmenu.h"
#include "fe/fe3dwidgets.h"
#include "render/pictureman.h"
#include "fe/fe3ddialog.h"
#include "fe/fe3dinput.h"
#include "fe/fe3dwlist.h"
#include "fe/fe3danim.h"
#include "fe/fe3dstates_options.h"
#include "realmem.h"
#include "render/graphicsman.h"
#include "ui/menudrawing.h"
#ifdef SKIP_ASM
#include "ui/overlaydefaults.h"
#include "ui/overlaycolours.h"
#endif

// Descriptive name: the size of kCommandIcons.
#define NUM_COMMAND_ICONS 17
// Descriptive name: one of the buttons at the bottom of a screen, by the ID of its entry.
struct tMenuCommand {
    /* 0x0 */ int ID;
    /* 0x4 */ int Picture; // the button's picture, -1 for none; two commands can share one
    /* 0x8 */ int TextID;
};
// Descriptive name: The picture and the text of each button command.
extern tMenuCommand kCommandIcons[NUM_COMMAND_ICONS];

INCLUDE_RODATA("fe/fe3dstate", D_003AE4D0);

INCLUDE_RODATA("fe/fe3dstate", D_003AE4E0);

INCLUDE_RODATA("fe/fe3dstate", D_003AE510);

// A duration in frames.
extern const int kFrontEndTweenFrames = 30;

// The scale of a menu entry's text.
extern const float kMenuTextScale = 1.0f;

// The scale of the title.
extern const float kTitleTextScale = 1.0f;

// Nothing refers to these.
extern const float D_003AE528 = 595.0f;
extern const float D_003AE52C = 37.0f;
extern const float D_003AE530 = 20.0f;
extern const float D_003AE534 = 20.0f;

// The x of a menu position.
extern const float kBoardTypeLeft = 20.0f;
// Nothing refers to the float after it.
extern const float D_003AE53C = 37.0f;

// A text scale.
extern const float kBoardTypeTextScale = 0.8f;

INCLUDE_ASM("fe/fe3dstate", __10cFE3DState);
#ifdef SKIP_ASM
cFE3DState::cFE3DState()
    : Phase(kPhase_Open),
      NextState(0),
      OptionsAllowed(1),
      BackAllowed(1),
      BackFade(kFade_InAndOut),
      ForwardFade(kFade_None),
      CameraSkippable(1),
      CurrentCtrl(0),
      UserNum(0),
      FocusedWidget(0),
      RootGroup(0),
      MenuPanel(0),
      Menu(0),
      TitlePanel(0),
      BottomPanel(0),
      Buttons(0),
      Unknown50(0)
{
    RootGroup = new ("f3strtgrp", 0) cFE3DGroup;
    cAppMan::TheAppMan->FE3D->Scene.addToEnd(RootGroup);
    CtrlBits = -1;
}
#endif

INCLUDE_ASM("fe/fe3dstate", _$_10cFE3DState);
#ifdef SKIP_ASM
cFE3DState::~cFE3DState()
{
    onDestroyScreen();
}
#endif

INCLUDE_ASM("fe/fe3dstate", onDestroyScreen__10cFE3DState);
#ifdef SKIP_ASM
void cFE3DState::onDestroyScreen()
{
    setFocusedWidget(0);
    if (RootGroup) {
        delete RootGroup;
    }
    RootGroup = 0;
    MenuPanel = 0;
    Menu = 0;
    TitlePanel = 0;
    BottomPanel = 0;
}
#endif

INCLUDE_ASM("fe/fe3dstate", getButton__10cFE3DStatei);
#ifdef SKIP_ASM
cListNode* cFE3DState::getButton(int id)
{
    return Buttons->List.getByID(id);
}
#endif

INCLUDE_ASM("fe/fe3dstate", isCtrlBitSet__10cFE3DStatec);
#ifdef SKIP_ASM
int cFE3DState::isCtrlBitSet(char bit)
{
    int mask = 1 << bit;
    return (static_cast<unsigned char>(CtrlBits) & mask) != 0;
}
#endif

INCLUDE_ASM("fe/fe3dstate", setCtrlBitsByCtrlIndex__10cFE3DStatec);
#ifdef SKIP_ASM
void cFE3DState::setCtrlBitsByCtrlIndex(char index)
{
    if (index < 0) {
        CtrlBits = -1;
    } else {
        char mask = 1 << index;
        CtrlBits |= mask;
    }
}
#endif

INCLUDE_ASM("fe/fe3dstate", clearCtrlBits__10cFE3DStatec);
#ifdef SKIP_ASM
void cFE3DState::clearCtrlBits(char bit)
{
    char mask = ~(1 << bit);
    CtrlBits &= mask;
}
#endif

INCLUDE_ASM("fe/fe3dstate", enableButtons__10cFE3DStatei);
#ifdef SKIP_ASM
void cFE3DState::enableButtons(int mask)
{
    for (cListNode* node = Buttons->List.getByIndex(0); node && !node->isSentinel(); node = node->Next) {
        cFE3DWidget* entry = static_cast<cFE3DWidget*>(node);
        if (entry->ID & mask) {
            entry->setVisible(true);
        } else {
            entry->setVisible(false);
        }
        mask &= ~entry->ID;
    }
    Buttons->format();
}
#endif

INCLUDE_ASM("fe/fe3dstate", createButtons__10cFE3DStateiP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DState::createButtons(int commands, cFE3DWidget* parent)
{
    if (commands) {
        Buttons = new ("f3buttns", 0) cFE3DMenu(this, parent, kMenu_Vertical, kAlignLeft, 0);
        Buttons->setStatic(1);
        for (int i = 0; i < NUM_COMMAND_ICONS; i++) {
            if (kCommandIcons[i].ID && (kCommandIcons[i].ID & commands)) {
                cFE3DTextIcon* entry = new ("f3dBUTTON", 0) cFE3DTextIcon(this, Buttons, cAppMan::TheAppMan->MenuFont);
                entry->setRightIcon(kCommandIcons[i].Picture, kCommandIcons[i].TextID);
                entry->ID = kCommandIcons[i].ID;
                entry->setColour(COLOUR_WHITE);
                static_cast<cFE3DWSingleLineText*>(entry->Entry)->Shadow = 1;
                Buttons->addEntry(entry);
                commands &= ~kCommandIcons[i].ID;
            }
        }
        Buttons->Spacing = 2.0f;
        Buttons->format();
        t4Vector size;
        Buttons->getSize(&size);
        Buttons->setPosition(595.0f, 37.0f, 0.0f, 1.0f);
    }
}
#endif

INCLUDE_ASM("fe/fe3dstate", createFrame__10cFE3DStateiii);
#ifdef SKIP_ASM
// Descriptive name: adds one half of a panel's edge or area to the panel. type is the icon's class.
#define ADD_PANEL_PIECE(panel, type, name, icon, picture, x, y, height, brightness) \
    icon = new (name, 0) type(this, panel);                                         \
    icon->Texture = picture;                                                        \
    icon->setPosition(x, y, 0.0f, 1.0f);                                            \
    icon->setSize(320.0f, height, 0.0f, 0.0f);                                      \
    icon->setColour(tARGB(1.0f, brightness, brightness, brightness));               \
    panel->addToEnd(icon)

// Does not match yet, see doc/problematic_functions.md
void cFE3DState::createFrame(int titleId, int commands, int duration)
{
    float barHeight = getOverlayPicture(9)->Height;
    float cornerHeight = getOverlayPicture(kFEPicture_TopPanelEdgeLeft)->Height;
    float sideHeight = getOverlayPicture(kFEPicture_TopPanelLeft)->Height;
    getOverlayPicture(kFEPicture_TopPanelEdgeLeft); // the original looks this up and doesn't use it
    // The panel at the top: the title on its bar, the area behind and the edge below.
    cFE3DWGroup* group = new ("f3wgrp", 0) cFE3DWGroup(this, 0);
    cFE3DIcon* icon;
    {
        cFE3DWSingleLineText* title = new ("f3wtxt", 0) cFE3DWSingleLineText(this, group, cAppMan::TheAppMan->MenuFont);
        title->setColour(COLOUR_WHITE);
        title->TextScale = 1.0f;
        title->setUnicodeStringByID(titleId);
        title->setPosition(20.0f, 20.0f, 0.0f, 1.0f);
        title->DrawLayer = 5;
        group->addToEnd(title);
        t4Vector size;
        title->getSize(&size);
        float bottom = size.Vector.Y + 20.0f + 7.0f;
        icon = new ("f3icntitle1", 0) cFE3DIcon(this, group);
        icon->Texture = kFEPicture_TitleBar;
        icon->PictureFlags = PICTURE_FROM_BOTTOM;
        icon->setPosition(0.0f, bottom, 0.0f, 1.0f);
        icon->setSize(size.Vector.X + 20.0f, bottom - 0.0f, 0.0f, 0.0f);
        icon->setColour(tARGB(1.0f, 0.8f, 0.8f, 0.8f));
        icon->DrawLayer = 2;
        group->addToEnd(icon);
        icon = new ("f3icntitle2", 0) cFE3DIcon(this, group);
        icon->Texture = kFEPicture_TitleEnd;
        icon->PictureFlags = PICTURE_FROM_BOTTOM;
        icon->setPosition(size.Vector.X + 20.0f, bottom, 0.0f, 1.0f);
        icon->setSize(getOverlayPicture(kFEPicture_TitleEnd)->Width, bottom - 0.0f, 0.0f, 0.0f);
        icon->setColour(tARGB(1.0f, 0.8f, 0.8f, 0.8f));
        icon->DrawLayer = 2;
        group->addToEnd(icon);
    }
    ADD_PANEL_PIECE(group, cFE3DTiledIcon, "f3frmtl", icon, kFEPicture_TopPanelLeft, 0.0f, 0.0f, sideHeight, 1.0f);
    ADD_PANEL_PIECE(group, cFE3DTiledIcon, "f3frmtl", icon, kFEPicture_TopPanelRight, 320.0f, 0.0f, sideHeight, 1.0f);
    ADD_PANEL_PIECE(group, cFE3DIcon, "f3icn", icon, kFEPicture_TopPanelEdgeLeft, 0.0f, sideHeight, cornerHeight, 1.0f);
    ADD_PANEL_PIECE(group, cFE3DIcon, "f3icn", icon, kFEPicture_TopPanelEdgeRight, 320.0f, sideHeight, cornerHeight, 1.0f);
    TitlePanel = group;
    // The panel at the bottom: its area, the edge above, the buttons and the help text.
    cFE3DWGroup* panel = new ("f3wgrp", 0) cFE3DWGroup(this, 0);
    float panelHeight = sideHeight + barHeight;
    icon = new ("f3frmtl", 0) cFE3DTiledIcon(this, panel);
    icon->Texture = kFEPicture_BottomPanelLeft;
    icon->setSize(320.0f, panelHeight, 0.0f, 0.0f);
    icon->setPosition(0.0f, cornerHeight, 0.0f, 1.0f);
    icon->setColour(tARGB(1.0f, 0.8f, 0.8f, 0.8f));
    panel->addToEnd(icon);
    icon = new ("f3frmtl", 0) cFE3DTiledIcon(this, panel);
    icon->Texture = kFEPicture_BottomPanelRight;
    icon->setSize(320.0f, panelHeight, 0.0f, 0.0f);
    icon->setPosition(320.0f, cornerHeight, 0.0f, 1.0f);
    icon->setColour(tARGB(1.0f, 0.8f, 0.8f, 0.8f));
    panel->addToEnd(icon);
    ADD_PANEL_PIECE(panel, cFE3DIcon, "f3icn", icon, kFEPicture_BottomPanelEdgeLeft, 0.0f, 0.0f, cornerHeight, 0.8f);
    ADD_PANEL_PIECE(panel, cFE3DIcon, "f3icn", icon, kFEPicture_BottomPanelEdgeRight, 320.0f, 0.0f, cornerHeight, 0.8f);
    if (commands) {
        createButtons(commands, panel);
        Buttons->DrawLayer = 3;
        panel->addToEnd(Buttons);
    }
    BottomPanel = panel;
    HelpText = new ("f3hlptxt", 0) cFE3DWText(this, BottomPanel, cAppMan::TheAppMan->MenuFont);
    HelpText->setColour(COLOUR_YELLOW);
    static_cast<cFE3DWText*>(HelpText)->setShadow(1);
    HelpText->setPosition(20.0f, 37.0f, 0.0f, 1.0f);
    HelpText->DrawLayer = 3;
    HelpText->setSize(480.0f, 40.0f, 0.0f, 0.0f);
    setText(HelpText, "");
    static_cast<cFE3DWText*>(HelpText)->setTextScale(0.8f);
    static_cast<cFE3DWText*>(HelpText)->setLineHeight(cAppMan::TheAppMan->MenuFont->MaxCharHeight);
    static_cast<cFE3DWGroup*>(BottomPanel)->addToEnd(HelpText);
    TitlePanel->DrawLayer = 6;
    BottomPanel->DrawLayer = 6;
    addWidgetToEnd(TitlePanel);
    addWidgetToEnd(BottomPanel);
}
#undef ADD_PANEL_PIECE
#endif

INCLUDE_RODATA("fe/fe3dstate", D_003AE5C8);

INCLUDE_ASM("fe/fe3dstate", createDialog__10cFE3DStatefi);
#ifdef SKIP_ASM
void cFE3DState::createDialog(float y, int duration)
{
    cFE3DDialog* dialog = new ("f3dlg", 0) cFE3DDialog(this, 0);
    dialog->placeAtTop(y);
    dialog->setTween(kTween_Position, t4Vector(0.0f, 0.0f, 0.0f, 0.0f), duration, kTweenRepeat_Once);
    dialog->setActive(0);
    MenuPanel = dialog;
    MenuPanel->DrawLayer = 2;
    addWidgetToEnd(MenuPanel);
}
#endif

INCLUDE_ASM("fe/fe3dstate", createList__10cFE3DStateP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DState::createList(cFE3DWidget* parent)
{
    cFE3DWList* list = new ("f3wlst", 0) cFE3DWList(this, parent, kListStyle_Single, kMenu_Horizontal, kAlignCentre, 1);
    Menu = list;
    list->showSingleEntry();
    Menu->ArrowsFixed = 1;
    Menu->Wrap = 0;
    Menu->setPosition(320.0f, 63.0f, 0.0f, 1.0f);
    Menu->DrawLayer = 1;
}
#endif

INCLUDE_ASM("fe/fe3dstate", createMenuList__10cFE3DStateP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DState::createMenuList(cFE3DWidget* parent)
{
    cFE3DWList* list = new ("f3wlst", 0) cFE3DWList(this, parent, kListStyle_Single, kMenu_Horizontal, kAlignCentre, 1);
    Menu = list;
    list->Orientation = kMenu_Vertical;
    list->Style = kListStyle_Plain;
    list->Wrap = 1;
    list->Spacing = 4.0f;
    list->FlipInput = 0;
    list->Alignment = kAlignCentre;
    list->setPosition(320.0f, 93.0f, 0.0f, 1.0f);
    Menu->DrawLayer = 1;
}
#endif

INCLUDE_ASM("fe/fe3dstate", createScreen__10cFE3DStatefii);
#ifdef SKIP_ASM
void cFE3DState::createScreen(float y, int titleId, int mask)
{
    createFrame(titleId, mask, 30);
    createDialog(y, 30);
    createList(MenuPanel);
    MenuPanel->addToEnd(Menu);
    enableButtons(mask);
}
#endif

INCLUDE_ASM("fe/fe3dstate", createMenuScreen__10cFE3DStatefii);
#ifdef SKIP_ASM
void cFE3DState::createMenuScreen(float y, int titleId, int mask)
{
    createFrame(titleId, mask, 30);
    createDialog(y, 30);
    createMenuList(MenuPanel);
    MenuPanel->addToEnd(Menu);
    enableButtons(mask);
}
#endif

INCLUDE_ASM("fe/fe3dstate", finishList__10cFE3DState);
#ifdef SKIP_ASM
// Lays the finished screen out: centres the menu, starts the pulsing of its entries and lets the panels slide in from
// above and below.
void cFE3DState::finishList()
{
    if (Menu) {
        Menu->format();
        Menu->moveBy(Menu->CellSize * -0.5f);
        // Arrows that stay in place are at the two sides of the panel.
        if (Menu->ArrowsFixed && Menu->PreviousArrow) {
            t4Vector size;
            static_cast<cFE3DWidget*>(Menu->PreviousArrow)->getSize(&size);
            float y = Menu->Position.Vector.Y
                      + (Menu->CellSize.Vector.Y - size.Vector.Y) * 0.5f + 2.0f;
            t4Vector left(138.0f, y, 0.0f, 0.0f);
            t4Vector right(485.0f, y, 0.0f, 0.0f);
            Menu->PreviousArrow->setPosition(left);
            Menu->NextArrow->setPosition(right);
        }
        // The colour of the chosen entry goes between white and orange.
        if (Menu->isVertical()) {
            t4Vector from(1.0f, 1.0f, 1.0f, 1.0f);
            t4Vector to(1.0f, 0.953f, 0.729f, 0.106f);
            cListNode* node = Menu->List.getByIndex(0);
            while (node && !node->isSentinel()) {
                cFE3DThing* entry = static_cast<cFE3DThing*>(node);
                if (entry->TweenKind == kTween_None) {
                    entry->setTweenStart(kTween_Colour, from);
                    entry->setTween(kTween_Colour, to, 30, kTweenRepeat_BackAndForth);
                    entry->setActive(0);
                }
                node = node->Next;
            }
        }
        Menu->setActive(1);
        setFocusedWidget(Menu);
    }
    if (MenuPanel) {
        t4Vector size;
        MenuPanel->getSize(&size);
        getMenuPanel()->setPosition(0.0f, -size.Vector.Y, 0.0f, 1.0f);
    }
    if (TitlePanel) {
        t4Vector min;
        t4Vector max;
        TitlePanel->getExtent(&min, &max);
        getTitlePanel()->setPosition(0.0f, min.Vector.Y - max.Vector.Y, 0.0f, 1.0f);
        TitlePanel->setTween(kTween_Position, t4Vector(0.0f, 0.0f, 0.0f, 1.0f), 30, kTweenRepeat_Once);
        TitlePanel->setActive(0);
    }
    if (BottomPanel) {
        resizePanel(getOverlayPicture(kFEPicture_BottomPanelEdgeLeft)->Height + 40.0f + 35.0f);
        BottomPanel->setPosition(0.0f, 480.0f, 0.0f, 1.0f);
        t4Vector min;
        t4Vector max;
        BottomPanel->getExtent(&min, &max);
        t4Vector position(0.0f, 480.0f - (max.Vector.Y - min.Vector.Y), 0.0f, 1.0f);
        BottomPanel->setTween(kTween_Position, position, 30, kTweenRepeat_Once);
        BottomPanel->setActive(0);
    }
    RootGroup->setActive(1);
    startOpening();
}
#endif

INCLUDE_ASM("fe/fe3dstate", startOpening__10cFE3DState);
#ifdef SKIP_ASM
// Descriptive name: moves the panels in, or out again when reversed is set.
#define START_PANEL_TWEENS(reversed)           \
    if (MenuPanel) {                           \
        MenuPanel->TweenReversed = reversed;   \
        MenuPanel->setActive(1);               \
    }                                          \
    if (TitlePanel) {                          \
        TitlePanel->TweenReversed = reversed;  \
        TitlePanel->setActive(1);              \
    }                                          \
    if (BottomPanel) {                         \
        BottomPanel->TweenReversed = reversed; \
        BottomPanel->setActive(1);             \
    }

void cFE3DState::startOpening()
{
    START_PANEL_TWEENS(0);
    Phase = kPhase_Opening;
    if (BottomPanel || TitlePanel) {
        cAppMan::TheAppMan->FE3D->Sound->playPanelOpenSound();
    }
}
#endif

INCLUDE_ASM("fe/fe3dstate", startClosingBack__10cFE3DState);
#ifdef SKIP_ASM
void cFE3DState::startClosingBack()
{
    switch (BackFade) {
    case kFade_InAndOut:
    {
        tRGB colour(1.0f, 1.0f, 1.0f);
        startFade(cAppMan::TheAppMan->TransitionMan, colour, 0.5f, 0.0f, 0.5f, GM_BLEND_ALPHA);
        break;
    }
    case kFade_Out:
    {
        tRGB colour(1.0f, 1.0f, 1.0f);
        startFade(cAppMan::TheAppMan->TransitionMan, colour, 0.0f, 0.0f, 1.5f, GM_BLEND_ALPHA);
        break;
    }
    }
    onStartClosingBack();
    START_PANEL_TWEENS(1);
    Phase = kPhase_ClosingBack;
    cAppMan::TheAppMan->FE3D->Sound->playPanelCloseSound();
}
#endif

INCLUDE_ASM("fe/fe3dstate", startClosingForward__10cFE3DState);
#ifdef SKIP_ASM
void cFE3DState::startClosingForward()
{
    switch (ForwardFade) {
    case kFade_InAndOut:
    {
        tRGB colour(0.0f, 0.0f, 0.0f);
        startFade(cAppMan::TheAppMan->TransitionMan, colour, 0.5f, 0.0f, 0.5f, GM_BLEND_ALPHA);
        break;
    }
    case kFade_Out:
    {
        tRGB colour(0.0f, 0.0f, 0.0f);
        startFade(cAppMan::TheAppMan->TransitionMan, colour, 0.0f, 0.0f, 1.5f, GM_BLEND_ALPHA);
        break;
    }
    }
    START_PANEL_TWEENS(1);
    Phase = kPhase_ClosingForward;
    cAppMan::TheAppMan->FE3D->Sound->playPanelCloseSound();
}
#undef START_PANEL_TWEENS
#endif

INCLUDE_ASM("fe/fe3dstate", finishClosing__10cFE3DState);
#ifdef SKIP_ASM
void cFE3DState::finishClosing()
{
    if (Phase == kPhase_ClosingBack) {
        cFE3DStateStack* states = &cAppMan::TheAppMan->FE3D->StateStack;
        states->OpenStates.last();
        states->pop();
    } else {
        NextState = createNextState();
        if (NextState) {
            NextState->onCreateScreen();
        }
    }
    Phase = kPhase_Done;
}
#endif

INCLUDE_ASM("fe/fe3dstate", skipTransition__10cFE3DState);
#ifdef SKIP_ASM
void cFE3DState::skipTransition()
{
    if (isOpen() || isDone()) {
        return;
    }
    if (Phase == kPhase_Opening) {
        markOpen();
        RootGroup->skipActivity();
    } else if (Phase == kPhase_ClosingForward) {
        finishClosing();
        RootGroup->skipActivity();
    } else {
        finishClosing();
    }
}
#endif

INCLUDE_ASM("fe/fe3dstate", updateTransition__10cFE3DState);
#ifdef SKIP_ASM
void cFE3DState::updateTransition()
{
    if (isOpen() || isDone()) {
        return;
    }
    bool busy = false;
    if (MenuPanel) {
        busy = MenuPanel->Active != 0;
    }
    if (TitlePanel && TitlePanel->Active) {
        busy = true;
    }
    if (BottomPanel && BottomPanel->Active) {
        busy = true;
    }
    switch (Phase) {
    case kPhase_Opening:
        if (!busy) {
            markOpen();
            onOpened();
        }
        break;
    case kPhase_ClosingBack:
        if (!busy) {
            finishClosing();
        }
        break;
    case kPhase_ClosingForward:
        if (!busy) {
            onClosedForward();
            Phase = kPhase_WaitingForCamera;
        }
        break;
    case kPhase_WaitingForCamera:
        if (cAppMan::TheAppMan->FE3D->Camera && cAppMan::TheAppMan->FE3D->Camera->isFinished()) {
            finishClosing();
        }
        break;
    }
}
#endif

INCLUDE_ASM("fe/fe3dstate", onGainFocus__10cFE3DStateP10cFE3DState);
#ifdef SKIP_ASM
// Descriptive name: one of the pad records. An accessor inferred from the code: retail works out the element's address
// before the call of isCtrlBitSet and reads the pointer after it.
inline cFE3DInput*& getPad(cFE3DInput** pads, int index)
{
    return pads[index];
}

void cFE3DState::onGainFocus(cFE3DState* other)
{
    ForwardFade = kFade_None;
    RootGroup->setActive(1);
    RootGroup->setVisible(true);
    startOpening();
    for (int i = 0; i < 2; i++) {
        getPad(cAppMan::TheAppMan->FE3D->Inputs, i)->InputAllowed = isCtrlBitSet(i);
    }
}
#endif

INCLUDE_ASM("fe/fe3dstate", onLoseFocus__10cFE3DStateP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DState::onLoseFocus(cFE3DState* other)
{
    RootGroup->setActive(0);
    RootGroup->setVisible(false);
}
#endif

INCLUDE_ASM("fe/fe3dstate", formatWidgets__10cFE3DState);
#ifdef SKIP_ASM
void cFE3DState::formatWidgets()
{
    cListNode* node = RootGroup->List.first();
    while (node && !node->isSentinel()) {
        if (static_cast<cFE3DThing*>(node)->isWidget()) {
            static_cast<cFE3DWidget*>(node)->format();
        }
        node = node->Next;
    }
    // The menu goes back to the middle and its fixed arrows stay where they are.
    if (Menu) {
        t4Vector size = Menu->CellSize;
        t4Vector position = Menu->Position;
        t4Vector offset;
        offset[0] = (640.0f - size.Vector.X) * 0.5f - position.Vector.X;
        offset[1] = 0.0f;
        offset[2] = 0.0f;
        Menu->moveBy(offset);
        if (Menu->ArrowsFixed) {
            offset[0] = -offset[0];
            Menu->PreviousArrow->moveBy(offset);
            Menu->NextArrow->moveBy(offset);
        }
    }
    // The bar behind the title is as wide as the title.
    if (TitlePanel) {
        cFE3DWidget* title = static_cast<cFE3DWidget*>(static_cast<cFE3DWGroup*>(TitlePanel)->List.getByIndex(0));
        cFE3DWidget* bar = static_cast<cFE3DWidget*>(static_cast<cFE3DWGroup*>(TitlePanel)->List.getByIndex(1));
        cFE3DWidget* barEnd = static_cast<cFE3DWidget*>(static_cast<cFE3DWGroup*>(TitlePanel)->List.getByIndex(2));
        t4Vector titleSize;
        t4Vector barSize;
        bar->getSize(&barSize);
        title->getSize(&titleSize);
        bar->setSize(titleSize.Vector.X + 20.0f, barSize.Vector.Y, 0.0f, 0.0f);
        barEnd->setPosition(titleSize.Vector.X + 20.0f, barEnd->Position.Vector.Y, 0.0f, 1.0f);
    }
}
#endif

INCLUDE_RODATA("fe/fe3dstate", D_003AE5D8);

INCLUDE_ASM("fe/fe3dstate", onUpdate__10cFE3DState);
#ifdef SKIP_ASM
// Handles the pads once the screen is open and the camera has arrived, and opens the next screen when this one is done.
void cFE3DState::onUpdate()
{
    cFE3D* scene = cAppMan::TheAppMan->FE3D;
    updateTransition();
    // A press of select cuts the way of the camera short.
    if (scene->Camera && !scene->Camera->isFinished() && CameraSkippable) {
        for (int i = 0; i < 2; i++) {
            if (isSelectKey(scene->Inputs[i])) {
                scene->Camera->rushScript();
                scene->Sound->stopTransitionSound();
                tRGB colour(0.0f, 0.0f, 0.0f);
                startFade(cAppMan::TheAppMan->TransitionMan, colour, 0.0f, 0.0f, 0.5f, GM_BLEND_ALPHA);
            }
        }
    }
    if (isOpen() && (!scene->Camera || scene->Camera->isFinished())) {
        int handled = 0;
        for (int i = 0; i < 2; i++) {
            // Square opens the options over any screen that allows it.
            if (OptionsAllowed && isSquareKey(scene->Inputs[i])) {
                ForwardFade = kFade_None;
                startClosingForward();
                RootGroup->skipActivity();
                cFE3DState* next = new ("f3stopt", MEMF_FROMTOP) cFE3DStateOptions;
                next->onCreateScreen();
                scene->StateStack.push(next);
                return;
            }
            if (FocusedWidget && BackAllowed && isBackKey(scene->Inputs[i])) {
                handled = FocusedWidget->onInput(scene->Inputs[i]);
            }
            bool pressed = false;
            if (scene->Inputs[i]->InputAllowed) {
                pressed = isPadConnected(scene->Inputs[i]) != 0;
            }
            if (pressed && scene->Inputs[i]->Key && !handled && FocusedWidget) {
                scene->ActivePad = i + 1;
                handled = FocusedWidget->onInput(scene->Inputs[i]);
            }
        }
    } else if (isDone()) {
        if (NextState) {
            scene->StateStack.push(NextState);
            NextState = 0;
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3dstate", setFocusedWidget__10cFE3DStateP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DState::setFocusedWidget(cFE3DWidget* widget)
{
    if (FocusedWidget) {
        FocusedWidget->setFocus(0);
    }
    FocusedWidget = widget;
    if (widget) {
        widget->setFocus(1);
    }
}
#endif

INCLUDE_ASM("fe/fe3dstate", countButtons__10cFE3DState);
#ifdef SKIP_ASM
int cFE3DState::countButtons()
{
    if (!Buttons) {
        return 0;
    }
    int count = 0;
    for (int i = 0; i < NUM_COMMAND_ICONS; i++) {
        if (Buttons->List.getByID(kCommandIcons[i].ID)) {
            int j;
            for (j = 0; j < i; j++) {
                if (kCommandIcons[i].Picture == kCommandIcons[j].Picture) {
                    break;
                }
            }
            if (j == i) {
                count++;
            }
        }
    }
    return count;
}
#endif

INCLUDE_ASM("fe/fe3dstate", resizePanel__10cFE3DStatef);
#ifdef SKIP_ASM
void cFE3DState::resizePanel(float y)
{
    t4Vector size;
    static_cast<cFE3DWidget*>(static_cast<cFE3DWGroup*>(BottomPanel)->List.getByIndex(3))->getSize(&size);
    float top = getOverlayPicture(kFEPicture_TopPanelEdgeLeft)->Height;
    float tileHeight = getOverlayPicture(15)->Height;
    float height = y - top - 0.0f;
    if (height > 0.0f) {
        cFE3DTiledIcon* icon = static_cast<cFE3DTiledIcon*>(static_cast<cFE3DWGroup*>(BottomPanel)->List.getByIndex(0));
        t4Vector old;
        icon->getSize(&old);
        float scale = height / tileHeight;
        icon->setSize(320.0f, height, 0.0f, 0.0f);
        icon->setTileUV(1.0f, scale);
        icon = static_cast<cFE3DTiledIcon*>(static_cast<cFE3DWGroup*>(BottomPanel)->List.getByIndex(1));
        icon->setSize(320.0f, height, 0.0f, 0.0f);
        icon->setTileUV(1.0f, scale);
    }
}
#endif

INCLUDE_ASM("fe/fe3dstate", setTitle__10cFE3DStatei);
#ifdef SKIP_ASM
void cFE3DState::setTitle(int id)
{
    if (TitlePanel) {
        t4Vector size;
        cFE3DWSingleLineText* text =
            static_cast<cFE3DWSingleLineText*>(static_cast<cFE3DWGroup*>(TitlePanel)->List.getByIndex(0));
        text->setUnicodeStringByID(id);
        text->getSize(&size);
        cFE3DWidget* bar = static_cast<cFE3DWidget*>(static_cast<cFE3DWGroup*>(TitlePanel)->List.getByIndex(1));
        float width = size.Vector.X + 20.0f;
        float height = getOverlayPicture(kFEPicture_TitleBar)->Height;
        bar->setSize(width, height, 0.0f, 0.0f);
        cFE3DWidget* end = static_cast<cFE3DWidget*>(static_cast<cFE3DWGroup*>(TitlePanel)->List.getByIndex(2));
        end->setPosition(size.Vector.X + 20.0f, end->Position.Vector.Y, 0.0f, 1.0f);
    }
}
#endif

INCLUDE_ASM("fe/fe3dstate", onBack__10cFE3DStateP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DState::onBack(cFE3DWidget* widget)
{
    if (BackAllowed) {
        startClosingBack();
    }
}
#endif

INCLUDE_ASM("fe/fe3dstate", onSelectionChange__10cFE3DStateP11cFE3DWidgetT1);
#ifdef SKIP_ASM
void cFE3DState::onSelectionChange(cFE3DWidget* previous, cFE3DWidget* next)
{
    if (previous && previous->Enabled && previous->Active && previous->TweenKind == kTween_Colour) {
        previous->resetActivity();
        previous->setActive(0);
    }
    if (next && next->Enabled && !next->Active && next->TweenKind == kTween_Colour) {
        next->setActive(1);
        next->resetActivity();
    }
}
#endif

INCLUDE_ASM("fe/fe3dstate", onSelect__10cFE3DStateP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DState::onSelect(cFE3DWidget* widget)
{
    startClosingForward();
}
#endif

INCLUDE_ASM("fe/fe3dstate", getOverlayPicture__10cFE3DStatei);
#ifdef SKIP_ASM
tOverlayPicture* cFE3DState::getOverlayPicture(int index)
{
    return static_cast<tOverlayPicture*>(getPicture(cAppMan::TheAppMan->Pictures, index));
}
#endif

INCLUDE_ASM("fe/fe3dstate", _$_15cFE3DStateStack);
#ifdef SKIP_ASM
cFE3DStateStack::~cFE3DStateStack()
{
    OpenStates.destroyList();
    ClosedStates.destroyList();
}
#endif

INCLUDE_ASM("fe/fe3dstate", formatStates__15cFE3DStateStack);
#ifdef SKIP_ASM
void cFE3DStateStack::formatStates()
{
    for (cListNode* node = OpenStates.first(); !node->isSentinel(); node = node->Next) {
        static_cast<cFE3DState*>(node)->formatWidgets();
    }
}
#endif

INCLUDE_ASM("fe/fe3dstate", update__15cFE3DStateStack);
#ifdef SKIP_ASM
void cFE3DStateStack::update()
{
    cFE3DState* state = static_cast<cFE3DState*>(OpenStates.last());
    if (state) {
        state->onUpdate();
    }
    ClosedStates.destroyList();
}
#endif

INCLUDE_ASM("fe/fe3dstate", push__15cFE3DStateStackP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateStack::push(cFE3DState* state)
{
    cFE3DState* previous = static_cast<cFE3DState*>(OpenStates.last());
    if (previous) {
        previous->onLoseFocus(state);
    }
    OpenStates.addToEnd(state);
    state->onGainFocus(previous);
}
#endif

INCLUDE_ASM("fe/fe3dstate", removeTop__15cFE3DStateStack);
#ifdef SKIP_ASM
cFE3DState* cFE3DStateStack::removeTop()
{
    cFE3DState* state = static_cast<cFE3DState*>(OpenStates.last());
    state->removeFromList();
    cFE3DState* next = static_cast<cFE3DState*>(OpenStates.last());
    state->onLoseFocus(next);
    if (next) {
        next->onGainFocus(state);
    }
    return state;
}
#endif

INCLUDE_ASM("fe/fe3dstate", pop__15cFE3DStateStack);
#ifdef SKIP_ASM
void cFE3DStateStack::pop()
{
    cFE3DState* state = removeTop();
    state->onDestroyScreen();
    ClosedStates.addToEnd(state);
}
#endif

INCLUDE_ASM("fe/fe3dstate", destroyStates__15cFE3DStateStack);
#ifdef SKIP_ASM
void cFE3DStateStack::destroyStates()
{
    OpenStates.destroyList();
    ClosedStates.destroyList();
}
#endif

INCLUDE_ASM("fe/fe3dstate", _GLOBAL_$I$kFrontEndTweenFrames);

INCLUDE_ASM("fe/fe3dstate", isEntry__13cFE3DTextIcon);

INCLUDE_ASM("fe/fe3dstate", isTextIcon__13cFE3DTextIcon);

INCLUDE_ASM("fe/fe3dstate", func_00275DC0__13cFE3DTextIcon);

INCLUDE_ASM("fe/fe3dstate", isIcon__13cFE3DTextIcon);

INCLUDE_ASM("fe/fe3dstate", _$_13cFE3DTextIcon);

// The unit's .data (doc/data_sections.md). It stands here because retail has the names' strings here.
tMenuCommand kCommandIcons[NUM_COMMAND_ICONS] = {
    { 0, -1, kSTRAccept },
    { kCommand_Next, kFEPicture_Cross, kSTRNext },
    { kCommand_Select, kFEPicture_Cross, kSTRSelect },
    { kCommand_PlayVideo, kFEPicture_Cross, kSTRPlayVideo },
    { kCommand_Previous, kFEPicture_Triangle, kSTRPrevious },
    { kCommand_Yes, kFEPicture_Cross, kSTRYes },
    { kCommand_No, kFEPicture_Cross, kSTRNo },
    { kCommand_Continue, kFEPicture_Cross, kSTRContinue },
    { kCommand_Retry, kFEPicture_Cross, kSTRRetry },
    { kCommand_Cancel, kFEPicture_Triangle, kSTRCancel },
    { kCommand_Save, kFEPicture_Cross, kSTRSave },
    { kCommand_Load, kFEPicture_Cross, kSTRLoad },
    { kCommand_Delete, kFEPicture_Circle, kSTRDelete },
    { kCommand_Format, kFEPicture_Triangle, kSTRFormat },
    { kCommand_Options, kFEPicture_Square, kSTROptions },
    { kCommand_Accept, kFEPicture_Cross, kSTRAccept },
    { kCommand_Tutorial, kFEPicture_Circle, kSTRTutorial },
};

// Nothing refers to these: a number after the table, then a table of names.
int D_00347FEC = 3;
int D_00347FF0[2] = { 0 };
// Descriptive name: The game's modes by number, as tGameMode counts them.
const char* kGameModeNames[10] = {
    "PRACTICE_KNOCKDOWN", "PRACTICE_FREERIDE", "PRACTICE_RACE", "PRACTICE_SHOWOFF", "CIRCUIT_RACE",
    "CIRCUIT_SHOWOFF", "LESSON", "PRACTICE_TIMEDRACE", "DEMO", "TEST",
};

INCLUDE_RODATA("fe/fe3dstate", _vt$13cFE3DTextIcon);

INCLUDE_RODATA("fe/fe3dstate", _vt$15cFE3DWTextEntry);

INCLUDE_RODATA("fe/fe3dstate", _vt$10cFE3DState);

INCLUDE_ASM("fe/fe3dstate", __tf13cFE3DTextIcon);

INCLUDE_ASM("fe/fe3dstate", isTextEntry__15cFE3DWTextEntry);

INCLUDE_ASM("fe/fe3dstate", func_00275DC0__15cFE3DWTextEntry);

INCLUDE_ASM("fe/fe3dstate", _$_15cFE3DWTextEntry);

INCLUDE_ASM("fe/fe3dstate", __tf15cFE3DWTextEntry);

INCLUDE_ASM("fe/fe3dstate", func_00275E30);

INCLUDE_ASM("fe/fe3dstate", func_00275E38);

INCLUDE_ASM("fe/fe3dstate", func_00275E88);

INCLUDE_ASM("fe/fe3dstate", func_00275ED8);

INCLUDE_ASM("fe/fe3dstate", func_00275F28);

INCLUDE_ASM("fe/fe3dstate", func_00275F88);

INCLUDE_ASM("fe/fe3dstate", func_00275FE8);

INCLUDE_ASM("fe/fe3dstate", func_002760B0);

INCLUDE_ASM("fe/fe3dstate", func_00276188);

INCLUDE_ASM("fe/fe3dstate", func_002761C0);

INCLUDE_ASM("fe/fe3dstate", func_002761F0);

INCLUDE_ASM("fe/fe3dstate", func_00276268);

INCLUDE_ASM("fe/fe3dstate", addToEnd__11cFE3DWGroupP9cListNode);

INCLUDE_ASM("fe/fe3dstate", func_002762E8);

INCLUDE_ASM("fe/fe3dstate", func_00276338);

INCLUDE_ASM("fe/fe3dstate", func_00276388);

INCLUDE_ASM("fe/fe3dstate", func_00276390);

INCLUDE_ASM("fe/fe3dstate", func_00276398);

INCLUDE_ASM("fe/fe3dstate", onSquare__10cFE3DStateP11cFE3DWidget);

INCLUDE_ASM("fe/fe3dstate", onCircle__10cFE3DStateP11cFE3DWidget);

INCLUDE_ASM("fe/fe3dstate", onValueChange__10cFE3DStatePCi);

INCLUDE_ASM("fe/fe3dstate", func_002763B8__10cFE3DStatei);

INCLUDE_ASM("fe/fe3dstate", getHelpText__10cFE3DState);

INCLUDE_ASM("fe/fe3dstate", getBottomPanel__10cFE3DState);

INCLUDE_ASM("fe/fe3dstate", getTitlePanel__10cFE3DState);

INCLUDE_ASM("fe/fe3dstate", getMenu__10cFE3DState);

INCLUDE_ASM("fe/fe3dstate", getMenuPanel__10cFE3DState);

INCLUDE_ASM("fe/fe3dstate", getRootGroup__10cFE3DState);

INCLUDE_ASM("fe/fe3dstate", addWidgetToEnd__10cFE3DStateP11cFE3DWidget);

INCLUDE_ASM("fe/fe3dstate", addWidgetToFront__10cFE3DStateP11cFE3DWidget);

INCLUDE_ASM("fe/fe3dstate", getFocusedWidget__10cFE3DState);

INCLUDE_ASM("fe/fe3dstate", getUserNum__10cFE3DState);

INCLUDE_ASM("fe/fe3dstate", setUserNum__10cFE3DStatec);

INCLUDE_ASM("fe/fe3dstate", onClosedForward__10cFE3DState);

INCLUDE_ASM("fe/fe3dstate", onOpened__10cFE3DState);

INCLUDE_ASM("fe/fe3dstate", onStartClosingBack__10cFE3DState);

INCLUDE_ASM("fe/fe3dstate", getStateType__10cFE3DState);

INCLUDE_ASM("fe/fe3dstate", clearAllCtrlBits__10cFE3DState);

INCLUDE_ASM("fe/fe3dstate", getCtrlBitMask__10cFE3DState);

INCLUDE_ASM("fe/fe3dstate", setAllCtrlBits__10cFE3DStatec);

INCLUDE_ASM("fe/fe3dstate", getCurrentCtrl__10cFE3DState);

INCLUDE_ASM("fe/fe3dstate", setCurrentCtrl__10cFE3DStatec);

INCLUDE_ASM("fe/fe3dstate", onCreateScreen__10cFE3DState);

INCLUDE_ASM("fe/fe3dstate", isCameraSkippable__10cFE3DState);

INCLUDE_ASM("fe/fe3dstate", setCameraSkippable__10cFE3DStatei);

INCLUDE_ASM("fe/fe3dstate", setForwardFade__10cFE3DStatei);

INCLUDE_ASM("fe/fe3dstate", setBackFade__10cFE3DStatei);

INCLUDE_ASM("fe/fe3dstate", isBackAllowed__10cFE3DState);

INCLUDE_ASM("fe/fe3dstate", setBackAllowed__10cFE3DStatei);

INCLUDE_ASM("fe/fe3dstate", setOptionsAllowed__10cFE3DStatei);

INCLUDE_ASM("fe/fe3dstate", createNextState__10cFE3DState);

INCLUDE_ASM("fe/fe3dstate", markOpen__10cFE3DState);

INCLUDE_ASM("fe/fe3dstate", isDone__10cFE3DState);

INCLUDE_ASM("fe/fe3dstate", isOpen__10cFE3DState);

INCLUDE_ASM("fe/fe3dstate", getPhase__10cFE3DState);

INCLUDE_RODATA("fe/fe3dstate", D_003AEFD8);

INCLUDE_RODATA("fe/fe3dstate", D_003AEFF0);

INCLUDE_RODATA("fe/fe3dstate", D_003AF008);

INCLUDE_ASM("fe/fe3dstate", __tf10cFE3DState);

INCLUDE_ASM("fe/fe3dstate", func_00276530);

INCLUDE_ASM("fe/fe3dstate", func_00276538);

INCLUDE_ASM("fe/fe3dstate", func_00276540);

INCLUDE_ASM("fe/fe3dstate", func_00276548);

INCLUDE_ASM("fe/fe3dstate", func_00276550);

INCLUDE_ASM("fe/fe3dstate", func_00276558);

INCLUDE_ASM("fe/fe3dstate", func_00276560);

INCLUDE_ASM("fe/fe3dstate", func_00276568);

INCLUDE_ASM("fe/fe3dstate", func_00276590);

INCLUDE_ASM("fe/fe3dstate", func_002765D0);

INCLUDE_ASM("fe/fe3dstate", func_002766B8);

INCLUDE_ASM("fe/fe3dstate", func_00276708);

INCLUDE_ASM("fe/fe3dstate", func_00276748);

INCLUDE_ASM("fe/fe3dstate", func_00276798);

INCLUDE_ASM("fe/fe3dstate", func_002767C8);

INCLUDE_ASM("fe/fe3dstate", func_00276818);

INCLUDE_ASM("fe/fe3dstate", func_00276848);

INCLUDE_ASM("fe/fe3dstate", func_00276898);

INCLUDE_ASM("fe/fe3dstate", func_002768C8);

INCLUDE_ASM("fe/fe3dstate", func_00276918);

INCLUDE_ASM("fe/fe3dstate", func_00276948);

INCLUDE_ASM("fe/fe3dstate", func_00276998);

INCLUDE_ASM("fe/fe3dstate", func_002769D0);

INCLUDE_ASM("fe/fe3dstate", func_00276A20);

INCLUDE_ASM("fe/fe3dstate", func_00276A50);

INCLUDE_ASM("fe/fe3dstate", func_00276AA0);

INCLUDE_ASM("fe/fe3dstate", func_00276AD0);

INCLUDE_ASM("fe/fe3dstate", func_00276B20);

INCLUDE_ASM("fe/fe3dstate", func_00276B58);

INCLUDE_ASM("fe/fe3dstate", func_00276BA8);
