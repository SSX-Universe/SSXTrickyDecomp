// Descriptive file name (the real one isn't known).
#include "common.h"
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
#include "_Unknown/tu_001F8C98.h"
#include "_Unknown/tu_00268940.h"
#include "_Unknown/tu_0026CDC8.h"
#include "_Unknown/tu_002B51D8.h"
#include "fe/fe3danim.h"
#include "fe/fe3dstates_options.h"
#include "realmem.h"
#include "render/graphicsman.h"
#ifdef SKIP_ASM
// This order: the file's static initialiser builds the record first.
#include "ui/overlaydefaults.h"
#include "ui/overlaycolours.h"
#endif

// The menu commands a screen can show, by the ID of their entry. Size 0xC.
// Descriptive name: A command a screen's menu can show.
struct tMenuCommand {
    /* 0x0 */ int ID;
    /* 0x4 */ int Unknown4; // -1 or a texture's number; two commands can share one
    /* 0x8 */ int Unknown8;
};
// Descriptive name: The picture and the text of each button command.
extern tMenuCommand kCommandIcons[17];

extern const char D_003AE5C8[]; // an empty string

INCLUDE_RODATA("fe/fe3dstate", D_003AE4D0);

INCLUDE_RODATA("fe/fe3dstate", D_003AE4E0);

INCLUDE_RODATA("fe/fe3dstate", D_003AE510);

// A duration in frames.
extern const int kFrontEndTweenFrames = 0x1E;

// The scale of a menu entry's text.
extern const float kMenuTextScale = 1.0f;

// The scale of the title.
extern const float kTitleTextScale = 1.0f;

INCLUDE_RODATA("fe/fe3dstate", D_003AE528);

// The x of a menu position.
extern const float kBoardTypeLeft = 20.0f;
// Nothing refers to the float after it.
extern const float D_003AE53C = 37.0f;

// A text scale.
extern const float kBoardTypeTextScale = 0.8f;

INCLUDE_ASM("fe/fe3dstate", __10cFE3DState);
#ifdef SKIP_ASM
cFE3DState::cFE3DState()
    : Phase(2),
      NextState(0),
      OptionsAllowed(1),
      BackAllowed(1),
      BackFade(1),
      ForwardFade(0),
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
void cFE3DState::setCtrlBitsByCtrlIndex(char bit)
{
    if (bit < 0) {
        CtrlBits = -1;
    } else {
        char mask = 1 << bit;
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
            entry->setVisible(1);
        } else {
            entry->setVisible(0);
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
        Buttons = new ("f3buttns", 0) cFE3DMenu(this, parent, 1, 2, 0);
        Buttons->setStatic(1);
        for (int i = 0; i < 17; i++) {
            if (kCommandIcons[i].ID && (kCommandIcons[i].ID & commands)) {
                cFE3DTextIcon* entry = new ("f3dBUTTON", 0) cFE3DTextIcon(this, Buttons, cAppMan::TheAppMan->MenuFont);
                entry->setRightIcon(kCommandIcons[i].Unknown4, kCommandIcons[i].Unknown8);
                entry->ID = kCommandIcons[i].ID;
                entry->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
                static_cast<cFE3DWSingleLineText*>(entry->Entry)->Shadow = 1;
                Buttons->addEntry(entry);
                commands &= ~kCommandIcons[i].ID;
            }
        }
        Buttons->Spacing = 2.0f;
        Buttons->format();
        t4Vector size;
        Buttons->unknownSlot37(&size);
        Buttons->setPosition(595.0f, 37.0f, 0.0f, 1.0f);
    }
}
#endif

INCLUDE_ASM("fe/fe3dstate", createFrame__10cFE3DStateiii);
#ifdef SKIP_ASM
// 96.3%, see doc/problematic_functions.md
void cFE3DState::createFrame(int titleId, int commands, int duration)
{
    float barHeight = getOverlay(9)->ScaleY;
    float cornerHeight = getOverlay(5)->ScaleY;
    float sideHeight = getOverlay(13)->ScaleY;
    getOverlay(5);
    cFE3DWGroup* group = new ("f3wgrp", 0) cFE3DWGroup(this, 0);
    cFE3DIcon* icon;
    {
        cFE3DWSingleLineText* title = new ("f3wtxt", 0) cFE3DWSingleLineText(this, group, cAppMan::TheAppMan->MenuFont);
        title->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        title->TextScale = 1.0f;
        title->setUnicodeStringByID(titleId);
        title->setPosition(20.0f, 20.0f, 0.0f, 1.0f);
        title->DrawLayer = 5;
        group->addToEnd(title);
        t4Vector size;
        title->unknownSlot37(&size);
        float bottom = size.Vector.Y + 20.0f + 7.0f;
        icon = new ("f3icntitle1", 0) cFE3DIcon(this, group);
        icon->Texture = 0x21;
        icon->Unknown114 = 4;
        icon->setPosition(0.0f, bottom, 0.0f, 1.0f);
        icon->setSize(size.Vector.X + 20.0f, bottom - 0.0f, 0.0f, 0.0f);
        icon->unknownSlot9(tVec4F(1.0f, 0.8f, 0.8f, 0.8f));
        icon->DrawLayer = 2;
        group->addToEnd(icon);
        icon = new ("f3icntitle2", 0) cFE3DIcon(this, group);
        icon->Texture = 0x20;
        icon->Unknown114 = 4;
        icon->setPosition(size.Vector.X + 20.0f, bottom, 0.0f, 1.0f);
        icon->setSize(getOverlay(0x20)->ScaleX, bottom - 0.0f, 0.0f, 0.0f);
        icon->unknownSlot9(tVec4F(1.0f, 0.8f, 0.8f, 0.8f));
        icon->DrawLayer = 2;
        group->addToEnd(icon);
    }
    icon = new ("f3frmtl", 0) cFE3DTiledIcon(this, group);
    icon->Texture = 0xD;
    icon->setPosition(0.0f, 0.0f, 0.0f, 1.0f);
    icon->setSize(320.0f, sideHeight, 0.0f, 0.0f);
    icon->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
    group->addToEnd(icon);
    icon = new ("f3frmtl", 0) cFE3DTiledIcon(this, group);
    icon->Texture = 0xE;
    icon->setPosition(320.0f, 0.0f, 0.0f, 1.0f);
    icon->setSize(320.0f, sideHeight, 0.0f, 0.0f);
    icon->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
    group->addToEnd(icon);
    icon = new ("f3icn", 0) cFE3DIcon(this, group);
    icon->Texture = 5;
    icon->setPosition(0.0f, sideHeight, 0.0f, 1.0f);
    icon->setSize(320.0f, cornerHeight, 0.0f, 0.0f);
    icon->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
    group->addToEnd(icon);
    icon = new ("f3icn", 0) cFE3DIcon(this, group);
    icon->Texture = 6;
    icon->setPosition(320.0f, sideHeight, 0.0f, 1.0f);
    icon->setSize(320.0f, cornerHeight, 0.0f, 0.0f);
    icon->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
    group->addToEnd(icon);
    TitlePanel = group;
    cFE3DWGroup* panel = new ("f3wgrp", 0) cFE3DWGroup(this, 0);
    float panelHeight = sideHeight + barHeight;
    icon = new ("f3frmtl", 0) cFE3DTiledIcon(this, panel);
    icon->Texture = 0xB;
    icon->setSize(320.0f, panelHeight, 0.0f, 0.0f);
    icon->setPosition(0.0f, cornerHeight, 0.0f, 1.0f);
    icon->unknownSlot9(tVec4F(1.0f, 0.8f, 0.8f, 0.8f));
    panel->addToEnd(icon);
    icon = new ("f3frmtl", 0) cFE3DTiledIcon(this, panel);
    icon->Texture = 0xC;
    icon->setSize(320.0f, panelHeight, 0.0f, 0.0f);
    icon->setPosition(320.0f, cornerHeight, 0.0f, 1.0f);
    icon->unknownSlot9(tVec4F(1.0f, 0.8f, 0.8f, 0.8f));
    panel->addToEnd(icon);
    icon = new ("f3icn", 0) cFE3DIcon(this, panel);
    icon->Texture = 7;
    icon->setPosition(0.0f, 0.0f, 0.0f, 1.0f);
    icon->setSize(320.0f, cornerHeight, 0.0f, 0.0f);
    icon->unknownSlot9(tVec4F(1.0f, 0.8f, 0.8f, 0.8f));
    panel->addToEnd(icon);
    icon = new ("f3icn", 0) cFE3DIcon(this, panel);
    icon->Texture = 8;
    icon->setPosition(320.0f, 0.0f, 0.0f, 1.0f);
    icon->setSize(320.0f, cornerHeight, 0.0f, 0.0f);
    icon->unknownSlot9(tVec4F(1.0f, 0.8f, 0.8f, 0.8f));
    panel->addToEnd(icon);
    if (commands) {
        createButtons(commands, panel);
        Buttons->DrawLayer = 3;
        panel->addToEnd(Buttons);
    }
    BottomPanel = panel;
    HelpText = new ("f3hlptxt", 0) cFE3DWText(this, BottomPanel, cAppMan::TheAppMan->MenuFont);
    HelpText->unknownSlot9(tVec4F(1.0f, 0.953f, 0.729f, 0.106f));
    static_cast<cFE3DWText*>(HelpText)->setShadow(1);
    HelpText->setPosition(20.0f, 37.0f, 0.0f, 1.0f);
    HelpText->DrawLayer = 3;
    HelpText->setSize(480.0f, 40.0f, 0.0f, 0.0f);
    setText(HelpText, D_003AE5C8);
    static_cast<cFE3DWText*>(HelpText)->func_002B4CC8(0.8f);
    static_cast<cFE3DWText*>(HelpText)->setLineHeight(cAppMan::TheAppMan->MenuFont->MaxCharHeight);
    static_cast<cFE3DWGroup*>(BottomPanel)->addToEnd(HelpText);
    TitlePanel->DrawLayer = 6;
    BottomPanel->DrawLayer = 6;
    addWidgetToEnd(TitlePanel);
    addWidgetToEnd(BottomPanel);
}
#endif

INCLUDE_RODATA("fe/fe3dstate", D_003AE5C8);

INCLUDE_ASM("fe/fe3dstate", createDialog__10cFE3DStatefi);
#ifdef SKIP_ASM
void cFE3DState::createDialog(float y, int duration)
{
    cFE3DDialog* dialog = new ("f3dlg", 0) cFE3DDialog(this, 0);
    dialog->func_00268808(y);
    dialog->setTween(1, t4Vector(0.0f, 0.0f, 0.0f, 0.0f), duration, 0);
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
    cFE3DWList* list = new ("f3wlst", 0) cFE3DWList(this, parent, 2, 0, 0, 1);
    Menu = list;
    list->unknownSlot44();
    Menu->Unknown144 = 1;
    Menu->Wrap = 0;
    Menu->setPosition(320.0f, 63.0f, 0.0f, 1.0f);
    Menu->DrawLayer = 1;
}
#endif

INCLUDE_ASM("fe/fe3dstate", createMenuList__10cFE3DStateP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DState::createMenuList(cFE3DWidget* parent)
{
    cFE3DWList* list = new ("f3wlst", 0) cFE3DWList(this, parent, 2, 0, 0, 1);
    Menu = list;
    list->Orientation = 1;
    list->ListKind = 1;
    list->Wrap = 1;
    list->Spacing = 4.0f;
    list->FlipInput = 0;
    list->Alignment = 0;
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
void cFE3DState::finishList()
{
    if (Menu) {
        Menu->format();
        Menu->unknownSlot13(Menu->Unknown170 * -0.5f);
        if (Menu->Unknown144 && Menu->PreviousArrow) {
            t4Vector size;
            static_cast<cFE3DWidget*>(Menu->PreviousArrow)->unknownSlot37(&size);
            float y = Menu->Position.Vector.Y
                      + (Menu->Unknown170.Vector.Y - size.Vector.Y) * 0.5f + 2.0f;
            t4Vector left(138.0f, y, 0.0f, 0.0f);
            t4Vector right(485.0f, y, 0.0f, 0.0f);
            Menu->PreviousArrow->setPosition(left);
            Menu->NextArrow->setPosition(right);
        }
        if (Menu->isVertical()) {
            t4Vector from(1.0f, 1.0f, 1.0f, 1.0f);
            t4Vector to(1.0f, 0.953f, 0.729f, 0.106f);
            cListNode* node = Menu->List.getByIndex(0);
            while (node && !node->isSentinel()) {
                cFE3DThing* entry = static_cast<cFE3DThing*>(node);
                if (entry->TweenKind == 0) {
                    entry->setTweenStart(5, from);
                    entry->setTween(5, to, 30, 2);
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
        MenuPanel->unknownSlot37(&size);
        getMenuPanel()->setPosition(0.0f, -size.Vector.Y, 0.0f, 1.0f);
    }
    if (TitlePanel) {
        t4Vector min;
        t4Vector max;
        TitlePanel->getExtent(&min, &max);
        getTitlePanel()->setPosition(0.0f, min.Vector.Y - max.Vector.Y, 0.0f, 1.0f);
        TitlePanel->setTween(1, t4Vector(0.0f, 0.0f, 0.0f, 1.0f), 30, 0);
        TitlePanel->setActive(0);
    }
    if (BottomPanel) {
        resizePanel(getOverlay(7)->ScaleY + 40.0f + 35.0f);
        BottomPanel->setPosition(0.0f, 480.0f, 0.0f, 1.0f);
        t4Vector min;
        t4Vector max;
        BottomPanel->getExtent(&min, &max);
        t4Vector position(0.0f, 480.0f - (max.Vector.Y - min.Vector.Y), 0.0f, 1.0f);
        BottomPanel->setTween(1, position, 30, 0);
        BottomPanel->setActive(0);
    }
    RootGroup->setActive(1);
    startOpening();
}
#endif

INCLUDE_ASM("fe/fe3dstate", startOpening__10cFE3DState);
#ifdef SKIP_ASM
void cFE3DState::startOpening()
{
    if (MenuPanel) {
        MenuPanel->TweenReversed = 0;
        MenuPanel->setActive(1);
    }
    if (TitlePanel) {
        TitlePanel->TweenReversed = 0;
        TitlePanel->setActive(1);
    }
    if (BottomPanel) {
        BottomPanel->TweenReversed = 0;
        BottomPanel->setActive(1);
    }
    Phase = 0;
    if (BottomPanel || TitlePanel) {
        cAppMan::TheAppMan->FE3D->Sound->func_002713F0();
    }
}
#endif

INCLUDE_ASM("fe/fe3dstate", startClosingBack__10cFE3DState);
#ifdef SKIP_ASM
void cFE3DState::startClosingBack()
{
    switch (BackFade) {
    case 1:
    {
        tRGB colour(1.0f, 1.0f, 1.0f);
        startFade(cAppMan::TheAppMan->Unknown72C, colour, 0.5f, 0.0f, 0.5f, 3);
        break;
    }
    case 2:
    {
        tRGB colour(1.0f, 1.0f, 1.0f);
        startFade(cAppMan::TheAppMan->Unknown72C, colour, 0.0f, 0.0f, 1.5f, 3);
        break;
    }
    }
    onStartClosingBack();
    if (MenuPanel) {
        MenuPanel->TweenReversed = 1;
        MenuPanel->setActive(1);
    }
    if (TitlePanel) {
        TitlePanel->TweenReversed = 1;
        TitlePanel->setActive(1);
    }
    if (BottomPanel) {
        BottomPanel->TweenReversed = 1;
        BottomPanel->setActive(1);
    }
    Phase = 1;
    cAppMan::TheAppMan->FE3D->Sound->func_002713F8();
}
#endif

INCLUDE_ASM("fe/fe3dstate", startClosingForward__10cFE3DState);
#ifdef SKIP_ASM
void cFE3DState::startClosingForward()
{
    switch (ForwardFade) {
    case 1:
    {
        tRGB colour(0.0f, 0.0f, 0.0f);
        startFade(cAppMan::TheAppMan->Unknown72C, colour, 0.5f, 0.0f, 0.5f, 3);
        break;
    }
    case 2:
    {
        tRGB colour(0.0f, 0.0f, 0.0f);
        startFade(cAppMan::TheAppMan->Unknown72C, colour, 0.0f, 0.0f, 1.5f, 3);
        break;
    }
    }
    if (MenuPanel) {
        MenuPanel->TweenReversed = 1;
        MenuPanel->setActive(1);
    }
    if (TitlePanel) {
        TitlePanel->TweenReversed = 1;
        TitlePanel->setActive(1);
    }
    if (BottomPanel) {
        BottomPanel->TweenReversed = 1;
        BottomPanel->setActive(1);
    }
    Phase = 3;
    cAppMan::TheAppMan->FE3D->Sound->func_002713F8();
}
#endif

INCLUDE_ASM("fe/fe3dstate", finishClosing__10cFE3DState);
#ifdef SKIP_ASM
void cFE3DState::finishClosing()
{
    if (Phase == 1) {
        cFE3DStateStack* states = &cAppMan::TheAppMan->FE3D->StateStack;
        states->Unknown00.last();
        states->pop();
    } else {
        NextState = createNextState();
        if (NextState) {
            NextState->onCreateScreen();
        }
    }
    Phase = 5;
}
#endif

INCLUDE_ASM("fe/fe3dstate", skipTransition__10cFE3DState);
#ifdef SKIP_ASM
void cFE3DState::skipTransition()
{
    if (isOpen() || isDone()) {
        return;
    }
    if (Phase == 0) {
        markOpen();
        RootGroup->skipActivity();
    } else if (Phase == 3) {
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
    case 0:
        if (!busy) {
            markOpen();
            onOpened();
        }
        break;
    case 1:
        if (!busy) {
            finishClosing();
        }
        break;
    case 3:
        if (!busy) {
            onClosedForward();
            Phase = 4;
        }
        break;
    case 4:
        if (cAppMan::TheAppMan->FE3D->Camera && cAppMan::TheAppMan->FE3D->Camera->isFinished()) {
            finishClosing();
        }
        break;
    }
}
#endif

INCLUDE_ASM("fe/fe3dstate", onGainFocus__10cFE3DStateP10cFE3DState);
#ifdef SKIP_ASM
// Descriptive name: one of the pad records. An accessor inferred from the code alone: retail works out the element's
// address before the call of isCtrlBitSet and reads the pointer after it, as when an inline returns a reference.
// Indexing the array in cFE3DState::onGainFocus gives 71.3%.
inline tFE3DUnknown74*& getPad(tFE3DUnknown74** pads, int index)
{
    return pads[index];
}

void cFE3DState::onGainFocus(cFE3DState* other)
{
    ForwardFade = 0;
    RootGroup->setActive(1);
    RootGroup->setVisible(1);
    startOpening();
    for (int i = 0; i < 2; i++) {
        getPad(cAppMan::TheAppMan->FE3D->Inputs, i)->Unknown3C = isCtrlBitSet(i);
    }
}
#endif

INCLUDE_ASM("fe/fe3dstate", onLoseFocus__10cFE3DStateP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DState::onLoseFocus(cFE3DState* other)
{
    RootGroup->setActive(0);
    RootGroup->setVisible(0);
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
    if (Menu) {
        t4Vector size = Menu->Unknown170;
        t4Vector position = Menu->Position;
        t4Vector offset;
        offset[0] = (640.0f - size.Vector.X) * 0.5f - position.Vector.X;
        offset[1] = 0.0f;
        offset[2] = 0.0f;
        Menu->unknownSlot13(offset);
        if (Menu->Unknown144) {
            offset[0] = -offset[0];
            Menu->PreviousArrow->unknownSlot13(offset);
            Menu->NextArrow->unknownSlot13(offset);
        }
    }
    if (TitlePanel) {
        cFE3DWidget* first = static_cast<cFE3DWidget*>(static_cast<cFE3DWGroup*>(TitlePanel)->List.getByIndex(0));
        cFE3DWidget* second = static_cast<cFE3DWidget*>(static_cast<cFE3DWGroup*>(TitlePanel)->List.getByIndex(1));
        cFE3DWidget* third = static_cast<cFE3DWidget*>(static_cast<cFE3DWGroup*>(TitlePanel)->List.getByIndex(2));
        t4Vector firstSize;
        t4Vector secondSize;
        second->unknownSlot37(&secondSize);
        first->unknownSlot37(&firstSize);
        second->setSize(firstSize.Vector.X + 20.0f, secondSize.Vector.Y, 0.0f, 0.0f);
        third->setPosition(firstSize.Vector.X + 20.0f, third->Position.Vector.Y, 0.0f, 1.0f);
    }
}
#endif

INCLUDE_RODATA("fe/fe3dstate", D_003AE5D8);

INCLUDE_ASM("fe/fe3dstate", onUpdate__10cFE3DState);
#ifdef SKIP_ASM
void cFE3DState::onUpdate()
{
    cFE3D* scene = cAppMan::TheAppMan->FE3D;
    updateTransition();
    if (scene->Camera && !scene->Camera->isFinished() && CameraSkippable) {
        for (int i = 0; i < 2; i++) {
            if (isSelectKey(scene->Inputs[i])) {
                scene->Camera->rushScript();
                scene->Sound->func_00271438();
                tRGB colour(0.0f, 0.0f, 0.0f);
                startFade(cAppMan::TheAppMan->Unknown72C, colour, 0.0f, 0.0f, 0.5f, 3);
            }
        }
    }
    if (isOpen() && (scene->Camera == 0 || scene->Camera->isFinished())) {
        int handled = 0;
        for (int i = 0; i < 2; i++) {
            if (OptionsAllowed && isKeyA(scene->Inputs[i])) {
                ForwardFade = 0;
                startClosingForward();
                RootGroup->skipActivity();
                cFE3DState* next = new ("f3stopt", 0x10) cFE3DStateOptions;
                next->onCreateScreen();
                scene->StateStack.push(next);
                return;
            }
            if (FocusedWidget && BackAllowed && isBackKey(scene->Inputs[i])) {
                handled = FocusedWidget->onInput(scene->Inputs[i]);
            }
            bool pressed = false;
            if (scene->Inputs[i]->Unknown3C) {
                pressed = isPadConnected(scene->Inputs[i]) != 0;
            }
            if (pressed && scene->Inputs[i]->Unknown00 && handled == 0 && FocusedWidget) {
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
    for (int i = 0; i < 17; i++) {
        if (Buttons->List.getByID(kCommandIcons[i].ID)) {
            int j;
            for (j = 0; j < i; j++) {
                if (kCommandIcons[i].Unknown4 == kCommandIcons[j].Unknown4) {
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
    static_cast<cFE3DWidget*>(static_cast<cFE3DWGroup*>(BottomPanel)->List.getByIndex(3))->unknownSlot37(&size);
    float top = getOverlay(5)->ScaleY;
    float tileHeight = getOverlay(15)->ScaleY;
    float height = y - top - 0.0f;
    if (height > 0.0f) {
        cFE3DTiledIcon* icon = static_cast<cFE3DTiledIcon*>(static_cast<cFE3DWGroup*>(BottomPanel)->List.getByIndex(0));
        t4Vector old;
        icon->unknownSlot37(&old);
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
        text->unknownSlot37(&size);
        cFE3DWidget* bar = static_cast<cFE3DWidget*>(static_cast<cFE3DWGroup*>(TitlePanel)->List.getByIndex(1));
        float width = size.Vector.X + 20.0f;
        float height = getOverlay(0x21)->ScaleY;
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
    if (previous && previous->Enabled && previous->Active && previous->TweenKind == 5) {
        previous->resetActivity();
        previous->setActive(0);
    }
    if (next && next->Enabled && !next->Active && next->TweenKind == 5) {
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

INCLUDE_ASM("fe/fe3dstate", getOverlay__10cFE3DStatei);
#ifdef SKIP_ASM
tOverlayRecord* cFE3DState::getOverlay(int index)
{
    return static_cast<tOverlayRecord*>(getPicture(cAppMan::TheAppMan->Pictures, index));
}
#endif

INCLUDE_ASM("fe/fe3dstate", _$_15cFE3DStateStack);
#ifdef SKIP_ASM
cFE3DStateStack::~cFE3DStateStack()
{
    Unknown00.destroyList();
    Unknown24.destroyList();
}
#endif

INCLUDE_ASM("fe/fe3dstate", formatStates__15cFE3DStateStack);
#ifdef SKIP_ASM
void cFE3DStateStack::formatStates()
{
    for (cListNode* node = Unknown00.first(); !node->isSentinel(); node = node->Next) {
        static_cast<cFE3DState*>(node)->formatWidgets();
    }
}
#endif

INCLUDE_ASM("fe/fe3dstate", update__15cFE3DStateStack);
#ifdef SKIP_ASM
void cFE3DStateStack::update()
{
    cFE3DState* state = static_cast<cFE3DState*>(Unknown00.last());
    if (state) {
        state->onUpdate();
    }
    Unknown24.destroyList();
}
#endif

INCLUDE_ASM("fe/fe3dstate", push__15cFE3DStateStackP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateStack::push(cFE3DState* state)
{
    cFE3DState* previous = static_cast<cFE3DState*>(Unknown00.last());
    if (previous) {
        previous->onLoseFocus(state);
    }
    Unknown00.addToEnd(state);
    state->onGainFocus(previous);
}
#endif

INCLUDE_ASM("fe/fe3dstate", removeTop__15cFE3DStateStack);
#ifdef SKIP_ASM
cFE3DState* cFE3DStateStack::removeTop()
{
    cFE3DState* state = static_cast<cFE3DState*>(Unknown00.last());
    state->removeFromList();
    cFE3DState* next = static_cast<cFE3DState*>(Unknown00.last());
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
    Unknown24.addToEnd(state);
}
#endif

INCLUDE_ASM("fe/fe3dstate", destroyStates__15cFE3DStateStack);
#ifdef SKIP_ASM
void cFE3DStateStack::destroyStates()
{
    Unknown00.destroyList();
    Unknown24.destroyList();
}
#endif

INCLUDE_ASM("fe/fe3dstate", _GLOBAL_$I$kFrontEndTweenFrames);

INCLUDE_ASM("fe/fe3dstate", isEntry__13cFE3DTextIcon);

INCLUDE_ASM("fe/fe3dstate", func_00275D38__13cFE3DTextIcon);

INCLUDE_ASM("fe/fe3dstate", func_00275DC0__13cFE3DTextIcon);

INCLUDE_ASM("fe/fe3dstate", isIcon__13cFE3DTextIcon);

INCLUDE_ASM("fe/fe3dstate", _$_13cFE3DTextIcon);

INCLUDE_RODATA("fe/fe3dstate", D_003AE5E8);

INCLUDE_RODATA("fe/fe3dstate", D_003AE600);

INCLUDE_RODATA("fe/fe3dstate", D_003AE618);

INCLUDE_RODATA("fe/fe3dstate", D_003AE628);

INCLUDE_RODATA("fe/fe3dstate", D_003AE640);

INCLUDE_RODATA("fe/fe3dstate", D_003AE650);

INCLUDE_RODATA("fe/fe3dstate", D_003AE660);

INCLUDE_RODATA("fe/fe3dstate", D_003AE668);

INCLUDE_RODATA("fe/fe3dstate", D_003AE680);

INCLUDE_RODATA("fe/fe3dstate", D_003AE688);

INCLUDE_RODATA("fe/fe3dstate", _vt$13cFE3DTextIcon);

INCLUDE_RODATA("fe/fe3dstate", _vt$15cFE3DWTextEntry);

INCLUDE_RODATA("fe/fe3dstate", _vt$10cFE3DState);

INCLUDE_ASM("fe/fe3dstate", __tf13cFE3DTextIcon);

INCLUDE_ASM("fe/fe3dstate", func_00275DB8__15cFE3DWTextEntry);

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

INCLUDE_ASM("fe/fe3dstate", onKeyA__10cFE3DStateP11cFE3DWidget);

INCLUDE_ASM("fe/fe3dstate", onKeyC__10cFE3DStateP11cFE3DWidget);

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

// The unit's .data, at the end of the file (doc/data_sections.md).
tMenuCommand kCommandIcons[17] = {
    { 0, -1, 529 },
    { 1, 81, 535 },
    { 2, 81, 541 },
    { 4, 81, 3326 },
    { 8, 80, 538 },
    { 16, 81, 543 },
    { 32, 81, 536 },
    { 64, 81, 531 },
    { 128, 81, 539 },
    { 256, 80, 530 },
    { 512, 81, 540 },
    { 1024, 81, 534 },
    { 2048, 79, 532 },
    { 4096, 80, 533 },
    { 8192, 82, 537 },
    { 16384, 81, 529 },
    { 32768, 79, 542 },
};
extern const char D_003AE5E8[];
extern const char D_003AE600[];
extern const char D_003AE618[];
extern const char D_003AE628[];
extern const char D_003AE640[];
extern const char D_003AE650[];
extern const char D_003AE660[];
extern const char D_003AE668[];
extern const char D_003AE680[];
extern const char D_003AE688[];

// Nothing refers to these: a number after the table, then a table of names.
int D_00347FEC = 3;
const char* D_00347FF0[12] = {
    0, 0, D_003AE5E8, D_003AE600, D_003AE618, D_003AE628, D_003AE640, D_003AE650, D_003AE660, D_003AE668, D_003AE680,
    D_003AE688,
};
