// Descriptive file name (the real one isn't known).
#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#include "ai/motionstates.h"
#include "fe/fe3dscene.h"
#include "fe/fe3dwgroup.h"
#include "fe/fe3dsound.h"
#include "fe/fe3dstates_title.h"
#endif
#include "fe/fe3dstates_title.h"
#include "fe/fe3dmenu.h"
#include "fe/fe3dstates_character.h"
#include "fe/fe3dtextentry.h"
#include "_Unknown/tu_002AB860.h"
#include "_Unknown/tu_002B51D8.h"
#include "main/gamedata.h"
#include "ui/overlayman_callees.h"
#include "realmem.h"
#include "render/graphicsman.h"
#include "stdio.h"
#ifdef SKIP_ASM
#include "ui/overlaydefaults.h"
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("fe/fe3dstates_title", __15cFE3DStateTitle);
#ifdef SKIP_ASM
cFE3DStateTitle::cFE3DStateTitle()
{
    BackAllowed = 0;
    OptionsAllowed = 0;
}
#endif

INCLUDE_RODATA("fe/fe3dstates_title", D_003B20A0);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B20B0);

INCLUDE_ASM("fe/fe3dstates_title", createNextState__15cFE3DStateTitle);
#ifdef SKIP_ASM
cFE3DState* cFE3DStateTitle::createNextState()
{
    cFE3D* scene = cAppMan::TheAppMan->FE3D;
    int selection = getUnknown3C(this)->Selected->ID;
    cFE3DState* state = 0;
    if (selection == 0) {
        state = new ("f3stmodesel", 0) cFE3DStateModeSelect;
    } else if (selection == 1) {
        state = new ("f3stdvd", 0) cFE3DStateDVDContent;
        scene->Sound->func_00271408();
        scene->Sound->func_00271440();
    }
    return state;
}
#endif

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2108);

INCLUDE_ASM("fe/fe3dstates_title", onCreateScreen__15cFE3DStateTitle);
#ifdef SKIP_ASM
void cFE3DStateTitle::onCreateScreen()
{
    createMenuList(0);
    cFE3DMenu* menu = static_cast<cFE3DMenu*>(Menu);
    menu->Alignment = 2;
    addWidgetToEnd(menu);
    int ids[] = { 0xE70, 0xCF3 };
    for (int i = 0; i < 2; i++) {
        cFE3DWSingleLineText* item =
            new ("f3wtxtTitle", 0) cFE3DWSingleLineText(this, 0, cAppMan::TheAppMan->TitleFont);
        item->ID = i;
        item->setUnicodeStringByID(ids[i]);
        menu->addEntry(item);
    }
    Unknown54 = new ("f3TitleHlp", 0) cFE3DWSingleLineText(this, 0, cAppMan::TheAppMan->MenuFont);
    Unknown54->setUnicodeStringByID(0x6B);
    Unknown54->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
    Unknown54->setTextScale(0.8f);
    Unknown54->setShadow(1);
    {
        t4Vector size;
        Unknown54->unknownSlot37(&size);
        Unknown54->setPosition(38.0f, 410.0f, 0.0f, 1.0f);
    }
    addWidgetToEnd(Unknown54);
    Unknown58 = new ("f3TitleHlp", 0) cFE3DWSingleLineText(this, 0, cAppMan::TheAppMan->MenuFont);
    Unknown58->setUnicodeStringByID(0xDD8);
    Unknown58->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
    Unknown58->setTextScale(0.8f);
    Unknown58->setShadow(1);
    {
        t4Vector size;
        Unknown58->unknownSlot37(&size);
        Unknown58->setPosition(20.0f, 428.0f, 0.0f, 1.0f);
    }
    addWidgetToEnd(Unknown58);
    createButtons(2, 0);
    enableButtons(2);
    Buttons->DrawLayer = 2;
    Buttons->setPosition(Buttons->Position.Vector.X, 428.0f, 0.0f, 1.0f);
    static_cast<cFE3DWSingleLineText*>(static_cast<cFE3DWEntry*>(getButton(2))->Entry)->setTextScale(0.8f);
    Buttons->format();
    addWidgetToEnd(Buttons);
    finishList();
    Menu->setPosition(20.0f, 330.0f, 0.0f, 1.0f);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onGainFocus__15cFE3DStateTitleP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateTitle::onGainFocus(cFE3DState* other)
{
    cAppMan::TheAppMan->FE3D->Video = 0;
    for (int i = 0; i < 2; i++) {
        cAppMan::TheAppMan->FE3D->Inputs[i]->Unknown38 = 1;
    }
    func_00262438(&cAppMan::TheAppMan->FE3D->Unknown70);
    Menu->setVisible(1);
    Unknown54->setVisible(1);
    Unknown58->setVisible(1);
    cFE3DState::onGainFocus(other);
    if (cAppMan::TheAppMan->FE3D->func_00265AF8()) {
        static_cast<cFE3DMenu*>(Menu)->setSelectedByIndex(0);
        finishClosing();
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onLoseFocus__15cFE3DStateTitleP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateTitle::onLoseFocus(cFE3DState* other)
{
    tFE3DUnknown74** record = cAppMan::TheAppMan->FE3D->Inputs;
    int n = 1;
    do {
        (*record)->Unknown38 = 0;
        n--;
        record++;
    } while (n >= 0);
    RootGroup->setVisible(0);
    cFE3DState::onLoseFocus(other);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onOpened__15cFE3DStateTitle);
#ifdef SKIP_ASM
void cFE3DStateTitle::onOpened()
{
    cAppMan::TheAppMan->FE3D->Sound->sayLine(0);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onClosedForward__15cFE3DStateTitle);
#ifdef SKIP_ASM
void cFE3DStateTitle::onClosedForward()
{
    RootGroup->setVisible(0);
    if (getUnknown3C(this)->Selected->ID == 0) {
        cAppMan::TheAppMan->FE3D->Unknown70.func_00262A68();
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onSelect__15cFE3DStateTitleP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateTitle::onSelect(cFE3DWidget* widget)
{
    int value = 0;
    if (widget) {
        value = widget->ID == 1 ? 2 : 0;
    }
    ForwardFade = value;
    cFE3DState::onSelect(widget);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", formatWidgets__15cFE3DStateTitle);
#ifdef SKIP_ASM
void cFE3DStateTitle::formatWidgets()
{
    Unknown54->format();
    Unknown58->format();
    Menu->format();
    Buttons->format();
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", createNextState__20cFE3DStateDVDContent);
#ifdef SKIP_ASM
cFE3DState* cFE3DStateDVDContent::createNextState()
{
    cFE3DWidget* selected = static_cast<cFE3DMenu*>(FocusedWidget)->Selected;
    cFE3DStateVideo* state = new ("f3stvid", 0) cFE3DStateVideo;
    if (FocusedWidget == Menu) {
        switch (selected->ID) {
        case 0:
            state->setFileName("data/video/evolve.mpc");
            break;
        case 1:
            state->setFileName("data/video/tricks.mpc");
            break;
        case 2:
            state->setFileName("data/video/tracks.mpc");
            break;
        case 3:
            state->setFileName("data/video/charactr.mpc");
            break;
        case 6:
            state->setFileName("data/video/audio.mpc");
            break;
        case 5:
            state->setFileName("data/video/music.mpc");
            break;
        case 4:
        case 7:
        case 8:
            break;
        }
    } else if (FocusedWidget == Unknown6C) {
        char name[256];
        tRiderRecord* rider = &gRiderRecords[Unknown68->Selected->ID];
        sprintf(name, "data/video/cv_%s.mpc", rider->Prefix);
        state->setFileName(name);
    } else if (FocusedWidget == Unknown74) {
        switch (selected->ID) {
        case 0:
            state->setFileName("data/video/sled2pr.mpc");
            break;
        case 1:
            state->setFileName("data/video/nbapromo.mpc");
            break;
        }
    }
    return state;
}
#endif

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2238);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2248);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2258);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2278);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2290);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B22A0);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B22B0);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B22C0);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B22D0);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B22E0);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B22F8);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2308);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2318);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2330);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2340);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2350);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2360);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2370);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2380);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2390);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B23A0);

INCLUDE_ASM("fe/fe3dstates_title", onCreateScreen__20cFE3DStateDVDContent);
#ifdef SKIP_ASM
// Builds the screen: the background and logo, the title with its shadow, the four pulsing pictures, the menu, the rider's
// two pictures, the arrows, the voice's name, and the jukebox, rider and character lists.
// 99.5%, see doc/problematic_functions.md
void cFE3DStateDVDContent::onCreateScreen()
{
    OptionsAllowed = 0;
    {
        cFE3DIcon* icon = new ("f3dDVDBkgrnd", 0) cFE3DIcon(this, 0);
        icon->setSize(640.0f, 480.0f, 0.0f, 0.0f);
        icon->setPosition(0.0f, 0.0f, 0.0f, 1.0f);
        icon->setTexture(0x2F);
        icon->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        tVec4F colour(0.0f, 1.0f, 1.0f, 1.0f);
        icon->setTweenStart(5, reinterpret_cast<const t4Vector&>(colour));
        colour = tVec4F(1.0f, 1.0f, 1.0f, 1.0f);
        icon->setTween(5, reinterpret_cast<const t4Vector&>(colour), kFrontEndTweenFrames, 1);
        addWidgetToEnd(icon);
    }
    createButtons(0xE, 0);
    Buttons->DrawLayer = 2;
    cFE3DWEntry* entry;
    entry = static_cast<cFE3DWEntry*>(getButton(2));
    entry->Entry->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
    static_cast<cFE3DWSingleLineText*>(entry->Entry)->setShadow(0);
    entry = static_cast<cFE3DWEntry*>(getButton(4));
    entry->Entry->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
    static_cast<cFE3DWSingleLineText*>(entry->Entry)->setShadow(0);
    entry = static_cast<cFE3DWEntry*>(getButton(8));
    entry->Entry->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
    static_cast<cFE3DWSingleLineText*>(entry->Entry)->setShadow(0);
    enableButtons(0xA);
    {
        t4Vector position(Buttons->Position.Vector.X, 425.0f, 0.0f, 0.0f);
        Buttons->setPosition(position);
    }
    addWidgetToEnd(Buttons);
    {
        cFE3DIcon* icon = new ("f3DVDssxlogo", 0) cFE3DIcon(this, 0);
        icon->DrawLayer = 3;
        icon->setTexture(0x30);
        icon->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        icon->setSize(145.0f, 85.0f, 0.0f, 0.0f);
        icon->setPosition(15.0f, 10.0f, 0.0f, 1.0f);
        addWidgetToEnd(icon);
    }
    Unknown58 = new ("f3DVDTitle", 0) cFE3DWTextEntry(this, 0, cAppMan::TheAppMan->MenuFont);
    Unknown5C = new ("f3DVDTitleShadow", 0) cFE3DWTextEntry(this, 0, cAppMan::TheAppMan->TitleFont);
    static_cast<cFE3DWSingleLineText*>(Unknown58->Entry)->setUnicodeStringByID(0xCFC);
    static_cast<cFE3DWSingleLineText*>(Unknown58->Entry)->setTextScale(kTitleTextScale);
    Unknown58->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
    static_cast<cFE3DWSingleLineText*>(Unknown58->Entry)->setShadow(0);
    Unknown58->EntryAlignment = 5;
    static_cast<cFE3DWSingleLineText*>(Unknown5C->Entry)->setUnicodeStringByID(0xCFC);
    static_cast<cFE3DWSingleLineText*>(Unknown5C->Entry)->setTextScale(kTitleTextScale);
    Unknown5C->unknownSlot9(tVec4F(0.2f, 1.0f, 1.0f, 1.0f));
    Unknown5C->EntryAlignment = 5;
    static_cast<cFE3DWSingleLineText*>(Unknown5C->Entry)->setShadow(0);
    {
        t4Vector target(-640.0f, 0.0f, 0.0f, 0.0f);
        Unknown58->setTween(2, target, 35, 0);
        Unknown5C->setTween(2, target, 35, 0);
        t4Vector size;
        Unknown58->unknownSlot37(&size);
        Unknown58->setPosition(1250.0f - size.Vector.X, 20.0f, 0.0f, 1.0f);
        Unknown5C->unknownSlot37(&size);
        Unknown5C->setPosition(1250.0f - size.Vector.X + 20.0f, 20.0f, 0.0f, 1.0f);
    }
    addWidgetToEnd(Unknown58);
    addWidgetToEnd(Unknown5C);
    {
        int pictures[] = { 0x31, 0x32, 0x33, 0x34 };
        for (int i = 0; i < 4; i++) {
            cFE3DIcon* icon = new ("f3DVDpulsICN", 0) cFE3DIcon(this, 0);
            icon->setTexture(pictures[i]);
            icon->func_002B43F0(0x60);
            icon->DrawLayer = 2;
            float width = getOverlay(pictures[i])->ScaleX;
            float height = getOverlay(pictures[i])->ScaleY;
            t4Vector small(width * 0.5f, height * 0.5f, 0.0f, 0.0f);
            t4Vector big(width, height, 0.0f, 0.0f);
            if (i & 1) {
                icon->setTweenStart(3, small);
                icon->setTween(3, big, 120, 2);
                icon->unknownSlot38(small);
            } else {
                icon->setTweenStart(3, big);
                icon->setTween(3, small, 120, 2);
                icon->unknownSlot38(big);
            }
            icon->setActive(1);
            icon->setPosition(i * width * 0.7f + 80.0f, 425.0f - i % 2 * 0.3f * height, 0.0f, 1.0f);
            Unknown80[i] = icon;
            addWidgetToEnd(icon);
        }
    }
    tVec4F colour0(1.0f, 0.0f, 0.0f, 0.0f);
    tVec4F colour1(1.0f, 0.0f, 0.0f, 0.0f);
    tVec4F colour2(1.0f, 0.5f, 0.5f, 0.5f);
    tVec4F colour3(1.0f, 0.5f, 0.5f, 0.5f);
    createMenuList(0);
    float spacing = kFrontEndListSpacing;
    cFE3DWList* list = static_cast<cFE3DWList*>(Menu);
    {
        int ids[] = { 0xCFB, 0xCF7, 0xCF6, 0xCF9, 0xCF8, 0xCFA, 0xCF5, 0xCFC, 0xCFD };
        for (int i = 0; i < 9; i++) {
            cFE3DWSingleLineText* item = new ("f3snglLnTxt_DVDMnu", 0)
                cFE3DWSingleLineText(this, list, cAppMan::TheAppMan->MenuFont);
            item->ID = i;
            item->setUnicodeStringByID(ids[i]);
            item->setTextScale(0.9f);
            item->setShadow(0);
            item->setFocusedColour(colour0);
            item->setUnfocusedColour(colour1);
            item->setDisabledFocusedColour(colour2);
            item->setDisabledColour(colour3);
            item->setTween(2, t4Vector(740.0f, 0.0f, 0.0f, 0.0f), 40, 0);
            item->setActive(0);
            item->setEnabled(1);
            list->addEntry(item);
        }
        list->DrawLayer = 2;
        list->ListKind = 1;
        list->FlipInput = 0;
        list->Alignment = 2;
        list->setPosition(-640.0f, 132.0f, 0.0f, 1.0f);
        setMenuKey(list, 2, -1);
        setMenuKey(list, 4, -1);
        setMenuKey(list, 5, -1);
        list->Spacing = spacing;
        list->format();
        addWidgetToEnd(list);
    }
    Unknown7C = new ("f3DVDcharICN", 0) cFE3DIcon(this, 0);
    Unknown7C->setTexture(0x76);
    Unknown7C->DrawLayer = 2;
    Unknown7C->setSize(262.0f, 224.0f, 0.0f, 0.0f);
    Unknown7C->setPosition(355.0f, 124.0f, 0.0f, 1.0f);
    {
        tVec4F from(0.0f, 1.0f, 1.0f, 1.0f);
        tVec4F to(1.0f, 1.0f, 1.0f, 1.0f);
        Unknown7C->setTweenStart(5, reinterpret_cast<const t4Vector&>(from));
        Unknown7C->setTween(5, reinterpret_cast<const t4Vector&>(to), 15, 0);
    }
    Unknown7C->setActive(0);
    Unknown7C->setVisible(0);
    addWidgetToEnd(Unknown7C);
    Unknown78 = new ("f3DVDcharICN", 0) cFE3DIcon(this, 0);
    Unknown78->setTexture(0x76);
    Unknown78->DrawLayer = 2;
    Unknown78->setSize(297.0f, 283.0f, 0.0f, 0.0f);
    Unknown78->setPosition(349.0f, 133.0f, 0.0f, 1.0f);
    {
        tVec4F from(0.0f, 1.0f, 1.0f, 1.0f);
        tVec4F to(1.0f, 1.0f, 1.0f, 1.0f);
        Unknown78->setTweenStart(5, reinterpret_cast<const t4Vector&>(from));
        Unknown78->setTween(5, reinterpret_cast<const t4Vector&>(to), 15, 0);
    }
    Unknown78->setActive(0);
    Unknown78->setVisible(0);
    addWidgetToEnd(Unknown78);
    Unknown54 = new ("f3sldrGRPDVD", 0) cFE3DWGroup(this, 0);
    {
        float width = getOverlay(0x35)->ScaleX;
        float height = getOverlay(0x35)->ScaleY;
        tVec4F from(1.0f, 1.0f, 0.0f, 0.0f);
        tVec4F to(1.0f, 1.0f, 1.0f, 1.0f);
        for (int i = 0; i < 5; i++) {
            cFE3DIcon* icon = new ("f3arrwSldrDVD", 0) cFE3DIcon(this, Unknown54);
            icon->setTexture(0x35);
            icon->setPosition(i * width * 0.8f, 0.0f, 0.0f, 1.0f);
            icon->setSize(width, height, 0.0f, 0.0f);
            icon->setTweenStart(5, reinterpret_cast<const t4Vector&>(from));
            icon->setTween(5, reinterpret_cast<const t4Vector&>(to), 60, 1);
            icon->resetActivity();
            icon->TweenTime = 60 - static_cast<int>(i / 5.0f * 60.0f);
            icon->setActive(1);
            icon->func_002B43F0(0x40);
            Unknown54->addToEnd(icon);
        }
    }
    Unknown54->setActive(1);
    Unknown54->DrawLayer = 3;
    addWidgetToEnd(Unknown54);
    {
        float width = getOverlay(0x35)->ScaleX;
        float height = getOverlay(0x35)->ScaleY;
        tVec4F from(1.0f, 1.0f, 0.0f, 0.0f);
        tVec4F to(1.0f, 1.0f, 1.0f, 1.0f);
        Unknown98 = new ("f3JukearrwDVD", 0) cFE3DIcon(this, 0);
        Unknown98->setTexture(0x35);
        Unknown98->setSize(width, height, 0.0f, 0.0f);
        Unknown98->setTweenStart(5, reinterpret_cast<const t4Vector&>(from));
        Unknown98->setTween(5, reinterpret_cast<const t4Vector&>(to), 35, 2);
        Unknown98->resetActivity();
        Unknown98->setActive(1);
        Unknown98->func_002B43F0(0x48);
        Unknown98->DrawLayer = 4;
        addWidgetToEnd(Unknown98);
    }
    {
        float width = getOverlay(0x37)->ScaleX;
        float height = getOverlay(0x37)->ScaleY;
        Unknown9C = new ("f3JukeplayDVD", 0) cFE3DIcon(this, 0);
        Unknown9C->setTexture(0x37);
        Unknown9C->setSize(width, height, 0.0f, 0.0f);
        Unknown9C->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        Unknown9C->setActive(1);
        Unknown9C->func_002B43F0(0x49);
        Unknown9C->DrawLayer = 3;
        addWidgetToEnd(Unknown9C);
    }
    {
        cFE3DWTextEntry* voice = new ("f3DVDvoicesENTRY", 0) cFE3DWTextEntry(this, 0, cAppMan::TheAppMan->MenuFont);
        cFE3DWSingleLineText* text = new ("f3DVDvoiceTXT", 0)
            cFE3DWSingleLineText(this, voice, cAppMan::TheAppMan->TitleFont);
        text->setAsciiString("TESTING");
        text->setTextScale(0.8f);
        text->setShadow(0);
        voice->setStatic(1);
        static_cast<cFE3DWSingleLineText*>(voice->Entry)->setAsciiString("TESTING");
        static_cast<cFE3DWSingleLineText*>(voice->Entry)->setShadow(0);
        static_cast<cFE3DWSingleLineText*>(voice->Entry)->setTextScale(0.8f);
        voice->setUnfocusedColour(tVec4F(1.0f, 1.0f, 0.5333f, 0.0f));
        voice->unknownSlot9(tVec4F(1.0f, 1.0f, 0.5333f, 0.0f));
        voice->setWidget(text);
        voice->EntryAlignment = 2;
        voice->WidgetAlignment = 2;
        voice->setPosition(-620.0f, 440.0f, 0.0f, 1.0f);
        voice->setTween(2, t4Vector(640.0f, 0.0f, 0.0f, 0.0f), 40, 0);
        voice->setActive(0);
        voice->DrawLayer = 3;
        Unknown60 = voice;
        addWidgetToEnd(voice);
    }
    createJukebox();
    createRiderList();
    func_00298368();
    Unknown64 = new ("f3DVDTalentName", 0) cFE3DWSingleLineText(this, 0, cAppMan::TheAppMan->TitleFont);
    Unknown64->setPosition(90.0f, 94.0f, 0.0f, 1.0f);
    Unknown64->setTextScale(0.9f);
    Unknown64->DrawLayer = 2;
    Unknown64->setAsciiString("TEST");
    Unknown64->setVisible(0);
    addWidgetToEnd(Unknown64);
    UnknownA8 = 1;
    Unknown94 = static_cast<cFE3DWidget*>(static_cast<cFE3DMenu*>(Menu)->List.getByIndex(0));
    Unknown94->setActive(1);
    Unknown94->TweenReversed = 0;
    Menu->format();
    setFocusedWidget(0);
    Unknown54->setVisible(0);
    BackFade = 2;
}
#endif

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2420);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2448);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2460);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2470);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2480);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2490);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B24A0);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B24B0);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B24C8);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B24D8);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B24E0);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B24F0);

INCLUDE_ASM("fe/fe3dstates_title", createRiderExtras__20cFE3DStateDVDContenti);
#ifdef SKIP_ASM
// Fills the list with what the DVD tells about one rider: the lines that start with a tilde are the questions.
void cFE3DStateDVDContent::createRiderExtras(int id)
{
    if (Unknown6C) {
        Unknown6C->destroyListNode();
    } else {
        Unknown6C = new ("f3DVDOnecharLst", 0) cFE3DWList(this, 0, 2, 0, 0, 1);
        Unknown6C->DrawLayer = 2;
    }
    cFE3DWList* list = Unknown6C;
    setMenuKey(list, 1, -1);
    setMenuKey(Unknown6C, 0, -1);
    setMenuKey(Unknown6C, 6, -1);
    setMenuKey(Unknown6C, 2, -1);
    setMenuKey(Unknown6C, 4, -1);
    setMenuKey(Unknown6C, 5, -1);
    list->setPosition(0.0f, 0.0f, 0.0f, 1.0f);
    setMenuKey(list, 4, -1);
    setMenuKey(list, 5, -1);
    Unknown64->setAsciiString(kDVDActorCreditNames[id]);
    int first = 0;
    int last = 0;
    switch (id) {
    case 0:
        first = 0xD33;
        last = 0xD3F;
        break;
    case 2:
        first = 0xD40;
        last = 0xD49;
        break;
    case 3:
        first = 0xD4A;
        last = 0xD52;
        break;
    case 4:
        first = 0xD53;
        last = 0xD5C;
        break;
    case 5:
        first = 0xD5D;
        last = 0xD68;
        break;
    case 7:
        first = 0xD69;
        last = 0xD74;
        break;
    case 8:
        first = 0xD75;
        last = 0xD7F;
        break;
    case 9:
        first = 0xD80;
        last = 0xD89;
        break;
    case 10:
        first = 0xD8A;
        last = 0xD94;
        break;
    case 11:
        first = 0xD95;
        last = 0xDA2;
        break;
    }
    tVec4F colour(1.0f, 0.0f, 0.0f, 0.0f);
    t4Vector position(90.0f, 130.0f, 0.0f, 0.0f);
    int previous = -1;
    for (int i = first; i <= last; i++) {
        const unsigned short* text = LOCALE_getstr(getTextTable(), i);
        cFE3DWSingleLineText* line;
        float scale;
        bool unknown114;
        if (*text == kHeadingMark[0]) {
            line = new ("f3DVDtxt", 0)
                cFE3DWBufferedSingleLineText(this, list, cAppMan::TheAppMan->TitleFont);
            line->setUnicodeString(text + 1);
            if (previous == 0) {
                position.Vector.Y += 25.0f;
            } else if (previous == 1) {
                position.Vector.Y += 20.0f;
            }
            previous = 1;
            colour = tVec4F(1.0f, 1.0f, 1.0f, 1.0f);
            scale = 0.6f;
            unknown114 = true;
        } else {
            line = new ("f3DVDtxt", 0) cFE3DWSingleLineText(this, list, cAppMan::TheAppMan->MenuFont);
            line->setUnicodeStringByID(i);
            if (previous == 1) {
                position.Vector.Y += 20.0f;
            } else if (previous == 0) {
                position.Vector.Y += 15.0f;
            }
            previous = 0;
            colour = tVec4F(1.0f, 0.0f, 0.0f, 0.0f);
            scale = 0.7f;
            unknown114 = false;
        }
        line->setShadow(unknown114);
        line->setUnfocusedColour(colour);
        line->setPosition(position);
        line->setTextScale(scale);
        line->setStatic(1);
        list->addEntry(line);
    }
    cFE3DIcon* icon = new ("f3DVDicon", 0) cFE3DIcon(this, list);
    icon->Texture = -5;
    icon->setFocusedColour(tVec4F(0.0f, 0.0f, 0.0f, 0.0f));
    icon->setUnfocusedColour(tVec4F(0.0f, 0.0f, 0.0f, 0.0f));
    icon->setSize(10.0f, 10.0f, 0.0f, 0.0f);
    icon->setPosition(100.0f, 400.0f, 0.0f, 1.0f);
    icon->ID = id;
    list->addEntry(icon);
    list->Alignment = 6;
    list->ListKind = 1;
    list->Orientation = 1;
    list->Unknown180 = 1;
    list->FlipInput = 0;
    list->format();
    list->setPosition(-640.0f, 0.0f, 0.0f, 1.0f);
    addWidgetToEnd(list);
    cFE3DWidget* widget = static_cast<cFE3DWidget*>(Unknown6C->List.getByIndex(0));
    t4Vector target(640.0f, 0.0f, 0.0f, 0.0f);
    while (widget && !widget->isSentinel()) {
        widget->setTween(2, target, 15, 0);
        widget->setActive(0);
        widget = static_cast<cFE3DWidget*>(widget->Next);
    }
}
#endif

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2560);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2570);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2580);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2588);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2598);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B25A0);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B25A8);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B25B8);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B25C0);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B25D0);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B25E0);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B25E8);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2608);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2610);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2618);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2638);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2640);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2648);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2658);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2668);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2670);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2680);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2690);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2698);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B26B0);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B26C8);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B26D0);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B26E0);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B26F8);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2700);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2718);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2728);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2730);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2748);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2758);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2760);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2770);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2778);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2780);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2790);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2798);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B27A8);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B27B0);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B27C0);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B27D0);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B27E0);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B27F0);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B27F8);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2810);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2818);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2820);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2830);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2838);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2840);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2848);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2858);

INCLUDE_ASM("fe/fe3dstates_title", createJukebox__20cFE3DStateDVDContent);
#ifdef SKIP_ASM
// Builds the jukebox: two columns of tracks, and the title and artist of the one that plays.
// That y, x and scale are declared first and set afterwards rests on the match alone: no plain order matches (99.6-99.9%).
void cFE3DStateDVDContent::createJukebox()
{
    tVec4F colour0(1.0f, 0.0f, 0.0f, 0.0f);
    tVec4F colour1(1.0f, 0.0f, 0.0f, 0.0f);
    tVec4F colour2(1.0f, 0.5f, 0.5f, 0.5f);
    tVec4F colour3(1.0f, 0.5f, 0.5f, 0.5f);
    float spacing = kFrontEndListSpacing;
    cFE3DWList* columns = new ("f3DVDjukeLst", 0) cFE3DWList(this, 0, 2, 0, 0, 1);
    cFE3DWList* left = new ("f3DVDLeftJukeLst", 0) cFE3DWList(this, 0, 2, 0, 0, 1);
    cFE3DWList* right = new ("f3DVDRightJukeLst", 0) cFE3DWList(this, 0, 2, 0, 0, 1);
    left->Spacing = spacing;
    right->Spacing = spacing;
    columns->addEntry(left);
    columns->addEntry(right);
    for (int i = 0; i < 21; i++) {
        cFE3DWSingleLineText* item;
        if (i < 11) {
            item = new ("f3dtxtTRACK", 0)
                cFE3DWSingleLineText(this, left, cAppMan::TheAppMan->MenuFont);
            item->setTween(2, t4Vector(640.0f, 0.0f, 0.0f, 0.0f), 30, 0);
            item->setActive(0);
            item->setEnabled(1);
            left->addEntry(item);
        } else {
            item = new ("f3dtxtTRACK", 0)
                cFE3DWSingleLineText(this, right, cAppMan::TheAppMan->MenuFont);
            item->setTween(2, t4Vector(-640.0f, 0.0f, 0.0f, 0.0f), 30, 0);
            item->setActive(0);
            item->setEnabled(1);
            right->addEntry(item);
        }
        item->ID = i;
        item->setAsciiString(kDVDSongs[i].Title);
        item->setFocusedColour(colour0);
        item->setUnfocusedColour(colour1);
        item->setDisabledColour(colour3);
        item->setDisabledFocusedColour(colour2);
        item->unknownSlot9(colour1);
        item->setTextScale(kDVDSongTextScale);
        item->setShadow(0);
    }
    left->setPosition(-600.0f, 0.0f, 0.0f, 1.0f);
    right->setPosition(1020.0f, 0.0f, 0.0f, 1.0f);
    left->Alignment = 6;
    left->ListKind = 1;
    left->Orientation = 1;
    left->FlipInput = 0;
    left->Wrap = 1;
    right->Alignment = 6;
    right->ListKind = 1;
    right->Orientation = 1;
    right->FlipInput = 0;
    right->Wrap = 1;
    columns->Alignment = 6;
    columns->ListKind = 1;
    columns->FlipInput = 0;
    columns->Orientation = 0;
    columns->Wrap = 1;
    columns->DrawLayer = 2;
    columns->setPosition(0.0f, 160.0f, 0.0f, 1.0f);
    columns->Unknown180 = 1;
    setMenuKey(left, 4, -1);
    setMenuKey(left, 5, -1);
    setMenuKey(right, 4, -1);
    setMenuKey(right, 5, -1);
    setMenuKey(columns, 4, -1);
    setMenuKey(columns, 5, -1);
    columns->format();
    Unknown70 = columns;
    addWidgetToEnd(columns);
    float y;
    float x;
    float scale;
    x = 250.0f;
    y = 115.0f;
    scale = 0.9f;
    UnknownA0 = new ("f3DVDcurPlayTitle", 0) cFE3DWTextEntry(this, 0, cAppMan::TheAppMan->MenuFont);
    UnknownA4 = new ("f3DVDcurPlayArtist", 0) cFE3DWTextEntry(this, 0, cAppMan::TheAppMan->MenuFont);
    static_cast<cFE3DWSingleLineText*>(UnknownA0->Entry)->setUnicodeStringByID(0xDD1);
    static_cast<cFE3DWSingleLineText*>(UnknownA4->Entry)->setUnicodeStringByID(0xDD2);
    UnknownA0->EntryAlignment = 9;
    UnknownA4->EntryAlignment = 9;
    UnknownA0->WidgetAlignment = 10;
    UnknownA4->WidgetAlignment = 10;
    UnknownA0->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
    UnknownA4->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
    static_cast<cFE3DWSingleLineText*>(UnknownA0->Entry)->setShadow(0);
    static_cast<cFE3DWSingleLineText*>(UnknownA0->Entry)->setTextScale(scale);
    static_cast<cFE3DWSingleLineText*>(UnknownA4->Entry)->setShadow(0);
    static_cast<cFE3DWSingleLineText*>(UnknownA4->Entry)->setTextScale(scale);
    cFE3DWSingleLineText* text = new ("f3DVDPlayTitle", 0)
        cFE3DWSingleLineText(this, UnknownA0, cAppMan::TheAppMan->MenuFont);
    text->setShadow(0);
    text->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
    text->setAsciiString("");
    text->setTextScale(scale);
    UnknownA0->setWidget(text);
    text = new ("f3DVDPlayArtist", 0)
        cFE3DWSingleLineText(this, UnknownA4, cAppMan::TheAppMan->MenuFont);
    text->setShadow(0);
    text->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
    text->setAsciiString("");
    text->setTextScale(scale);
    UnknownA4->setWidget(text);
    UnknownA0->setPosition(x, y, 0.0f, 1.0f);
    UnknownA4->setPosition(x, y + 30.0f, 0.0f, 1.0f);
    UnknownA0->format();
    UnknownA4->format();
    UnknownA0->setVisible(0);
    UnknownA4->setVisible(0);
    addWidgetToEnd(UnknownA0);
    addWidgetToEnd(UnknownA4);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", createRiderList__20cFE3DStateDVDContent);
#ifdef SKIP_ASM
void cFE3DStateDVDContent::createRiderList()
{
    tVec4F colour0(1.0f, 0.0f, 0.0f, 0.0f);
    tVec4F colour1(1.0f, 0.0f, 0.0f, 0.0f);
    tVec4F colour2(1.0f, 0.5f, 0.5f, 0.5f);
    tVec4F colour3(1.0f, 0.5f, 0.5f, 0.5f);
    float spacing = kFrontEndListSpacing; // read before the list is made, as retail does
    cFE3DWList* list = new ("f3DVDcharLst", 0) cFE3DWList(this, 0, 2, 0, 0, 1);
    list->Spacing = spacing;
    int ids[] = { 0, 9, 7, 5, 8, 2, 11, 10, 4, 3, 6, 1 };
    for (int i = 0; i < 12; i++) {
        if (kDVDRiderNames[ids[i]]) {
            cFE3DWSingleLineText* item = new ("f3snglLnTxt_DVDMnu", 0)
                cFE3DWSingleLineText(this, list, cAppMan::TheAppMan->MenuFont);
            item->ID = ids[i];
            item->setAsciiString(kDVDRiderNames[ids[i]]);
            item->setShadow(0);
            item->setTextScale(kDVDRiderTextScale);
            item->setFocusedColour(colour0);
            item->setUnfocusedColour(colour1);
            item->setDisabledFocusedColour(colour2);
            item->setDisabledColour(colour3);
            item->setTween(2, t4Vector(740.0f, 0.0f, 0.0f, 0.0f), 30, 0);
            item->setActive(0);
            item->setEnabled(1);
            list->addEntry(item);
        }
    }
    list->Orientation = 1;
    list->ListKind = 1;
    list->DrawLayer = 2;
    list->Alignment = 2;
    list->FlipInput = 0;
    list->setPosition(-640.0f, 132.0f, 0.0f, 1.0f);
    setMenuKey(list, 4, -1);
    setMenuKey(list, 5, -1);
    list->format();
    Unknown68 = list;
    addWidgetToEnd(list);
}
#endif

INCLUDE_RODATA("fe/fe3dstates_title", D_003B28F0);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B28F8);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2908);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2918);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2948);

INCLUDE_ASM("fe/fe3dstates_title", func_00298368__20cFE3DStateDVDContent);
#ifdef SKIP_ASM
void cFE3DStateDVDContent::func_00298368()
{
    tVec4F colour0(1.0f, 0.0f, 0.0f, 0.0f);
    tVec4F colour1(1.0f, 0.0f, 0.0f, 0.0f);
    tVec4F colour2(1.0f, 0.5f, 0.5f, 0.5f);
    tVec4F colour3(1.0f, 0.5f, 0.5f, 0.5f);
    float spacing = kFrontEndListSpacing; // read before the list is made, as retail does
    cFE3DWList* list = new ("f3DVDcharLst", 0) cFE3DWList(this, 0, 2, 0, 0, 1);
    list->Spacing = spacing;
    int texts[] = { 0xDDB, 0xDDC };
    for (int i = 0; i < 2; i++) {
        cFE3DWSingleLineText* item = new ("f3snglLnTxt_DVDDmo", 0)
            cFE3DWSingleLineText(this, list, cAppMan::TheAppMan->MenuFont);
        item->ID = i;
        item->setUnicodeStringByID(texts[i]);
        item->setShadow(0);
        item->setTextScale(kDVDDemoTextScale);
        item->setFocusedColour(colour0);
        item->setUnfocusedColour(colour1);
        item->setDisabledFocusedColour(colour2);
        item->setDisabledColour(colour3);
        item->setTween(2, t4Vector(740.0f, 0.0f, 0.0f, 0.0f), 30, 0);
        item->setActive(0);
        item->setEnabled(1);
        list->addEntry(item);
    }
    list->Orientation = 1;
    list->ListKind = 1;
    list->DrawLayer = 2;
    list->Alignment = 2;
    list->FlipInput = 0;
    list->setPosition(-640.0f, 200.0f, 0.0f, 1.0f);
    setMenuKey(list, 4, -1);
    setMenuKey(list, 5, -1);
    list->format();
    Unknown74 = list;
    addWidgetToEnd(list);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onUpdate__20cFE3DStateDVDContent);
#ifdef SKIP_ASM
void cFE3DStateDVDContent::onUpdate()
{
    if (UnknownA8) {
        float progress = static_cast<float>(Unknown94->TweenTime) / static_cast<float>(Unknown94->TweenDuration);
        if (!Unknown94->Active || progress >= 0.5f) {
            if (Unknown94->Next->isSentinel()) {
                switch (UnknownA8) {
                case 1:
                    if (finishPictureLoad(cAppMan::TheAppMan->Pictures)) {
                        UnknownA8 = 0;
                        setFocusedWidget(Menu);
                    }
                    func_002994C8(0xCF3);
                    Unknown80[0]->setVisible(1);
                    Unknown80[1]->setVisible(1);
                    Unknown80[2]->setVisible(1);
                    Unknown80[3]->setVisible(1);
                    break;
                case 2:
                    if (static_cast<cFE3DMenu*>(Menu)->Selected->ID == 4) {
                        UnknownA8 = 3;
                        Unknown94 = static_cast<cFE3DWidget*>(Unknown68->List.getByIndex(0));
                        loadDVDPictures(cAppMan::TheAppMan->Pictures, 3, 1);
                        func_00262548(&cAppMan::TheAppMan->FE3D->Unknown70);
                    } else if (static_cast<cFE3DMenu*>(Menu)->Selected->ID == 7) {
                        UnknownA8 = 8;
                        Unknown94 = static_cast<cFE3DWidget*>(
                            static_cast<cFE3DMenu*>(Unknown70->List.getByIndex(0))->List.getByIndex(0));
                        func_00262588(&cAppMan::TheAppMan->FE3D->Unknown70);
                        static_cast<cFE3DWidget*>(
                            static_cast<cFE3DMenu*>(Unknown70->List.getByIndex(1))->List.getByIndex(0))->setActive(1);
                        static_cast<cFE3DWidget*>(
                            static_cast<cFE3DMenu*>(Unknown70->List.getByIndex(1))->List.getByIndex(0))->TweenReversed =
                            0;
                    } else if (static_cast<cFE3DMenu*>(Menu)->Selected->ID == 8) {
                        UnknownA8 = 10;
                        Unknown94 = static_cast<cFE3DWidget*>(Unknown74->List.getByIndex(0));
                        func_002625C8(&cAppMan::TheAppMan->FE3D->Unknown70);
                    }
                    Unknown80[0]->setVisible(0);
                    Unknown80[1]->setVisible(0);
                    Unknown80[2]->setVisible(0);
                    Unknown80[3]->setVisible(0);
                    Unknown94->setActive(1);
                    Unknown94->TweenReversed = 0;
                    break;
                case 3:
                    if (finishPictureLoad(cAppMan::TheAppMan->Pictures)) {
                        UnknownA8 = 0;
                        Unknown94 = 0;
                        setFocusedWidget(Unknown68);
                        func_002994C8(0xCF8);
                        Unknown60->setActive(1);
                        Unknown60->TweenReversed = 0;
                    }
                    break;
                case 8:
                    if (finishPictureLoad(cAppMan::TheAppMan->Pictures)) {
                        UnknownA8 = 0;
                        Unknown94 = 0;
                        setFocusedWidget(Unknown70);
                        UnknownA0->setVisible(1);
                        UnknownA4->setVisible(1);
                        cAppMan::TheAppMan->FE3D->Sound->startJukebox();
                        playSong(static_cast<cFE3DMenu*>(Unknown70->Selected)->Selected);
                    }
                    func_002994C8(0xCFC);
                    Unknown60->setActive(1);
                    Unknown60->TweenReversed = 0;
                    break;
                case 5:
                case 9:
                case 11:
                    Unknown94 = static_cast<cFE3DWidget*>(static_cast<cFE3DMenu*>(Menu)->List.getByIndex(0));
                    Unknown94->setActive(1);
                    Unknown94->TweenReversed = 0;
                    func_00299688();
                    if (UnknownA8 != 11) {
                        Unknown60->setActive(1);
                        Unknown60->TweenReversed = 1;
                    }
                    UnknownA8 = 1;
                    UnknownA0->setVisible(0);
                    UnknownA4->setVisible(0);
                    break;
                case 4:
                    UnknownA8 = 6;
                    Unknown94 = static_cast<cFE3DWidget*>(Unknown6C->List.getByIndex(0));
                    Unknown94->setActive(1);
                    Unknown94->TweenReversed = 0;
                    Unknown64->setVisible(1);
                    func_00299688();
                    Unknown60->setActive(1);
                    Unknown60->TweenReversed = 1;
                    break;
                case 6:
                    UnknownA8 = 0;
                    Unknown94 = 0;
                    setFocusedWidget(Unknown6C);
                    func_002995A8(kDVDRiderNames[Unknown68->Selected->ID]);
                    Unknown60->setActive(1);
                    Unknown60->TweenReversed = 0;
                    break;
                case 7:
                    UnknownA8 = 3;
                    Unknown94 = static_cast<cFE3DWidget*>(Unknown68->List.getByIndex(0));
                    Unknown94->setActive(1);
                    Unknown94->TweenReversed = 0;
                    func_00299688();
                    Unknown60->setActive(1);
                    Unknown60->TweenReversed = 1;
                    break;
                case 10:
                    UnknownA8 = 0;
                    Unknown94 = 0;
                    setFocusedWidget(Unknown74);
                    func_002994C8(0xCFD);
                    break;
                }
            } else {
                cFE3DWidget* last = Unknown94;
                Unknown94 = static_cast<cFE3DWidget*>(last->Next);
                Unknown94->setActive(1);
                Unknown94->setTweenReversed(last->isTweenReversed());
                if (UnknownA8 == 8 || UnknownA8 == 9) {
                    cFE3DMenu* column = static_cast<cFE3DMenu*>(Unknown70->List.getByIndex(1));
                    cFE3DWidget* entry = static_cast<cFE3DWidget*>(column->getByIndex(Unknown94->getIndex()));
                    if (entry) {
                        entry->setActive(1);
                        entry->TweenReversed = last->TweenReversed;
                    }
                }
            }
        }
    } else if (FocusedWidget == Unknown70) {
        if (cAppMan::TheAppMan->FE3D->Sound->isJukeboxSongDone()) {
            int id = (UnknownB4 + 1) % 21;
            cFE3DMenu* left = static_cast<cFE3DMenu*>(Unknown70->List.getByIndex(0));
            cFE3DMenu* right = static_cast<cFE3DMenu*>(Unknown70->List.getByIndex(1));
            cFE3DWidget* entry = static_cast<cFE3DWidget*>(left->List.getByID(id));
            if (entry) {
                left->setSelectedByIndex(entry->getIndex());
                Unknown70->setSelectedByIndex(0);
            } else {
                entry = static_cast<cFE3DWidget*>(right->List.getByID(id));
                right->setSelectedByIndex(entry->getIndex());
                Unknown70->setSelectedByIndex(1);
            }
            playSong(entry);
        }
    } else if (FocusedWidget == Unknown68) {
        if (!Unknown78->Visible) {
            if (finishPictureLoad(cAppMan::TheAppMan->Pictures)) {
                Unknown78->setVisible(1);
                Unknown78->Texture = UnknownAC;
                Unknown78->setActive(1);
                Unknown78->TweenReversed = 0;
                Unknown78->resetActivity();
            }
        } else if (Unknown78->TweenReversed == 1 && Unknown78->TweenTime == Unknown78->TweenDuration) {
            Unknown78->Texture = UnknownAC;
            Unknown78->setActive(1);
            Unknown78->TweenReversed = 0;
            Unknown78->resetActivity();
        }
    } else if (FocusedWidget == Menu) {
        if (!Unknown7C->Visible) {
            if (finishPictureLoad(cAppMan::TheAppMan->Pictures)) {
                Unknown7C->setVisible(1);
                Unknown7C->Texture = UnknownB0;
                Unknown7C->setActive(1);
                Unknown7C->TweenReversed = 0;
                Unknown7C->resetActivity();
            }
        } else if (Unknown7C->TweenReversed == 1 && Unknown7C->TweenTime == Unknown7C->TweenDuration) {
            Unknown7C->Texture = UnknownB0;
            Unknown7C->setActive(1);
            Unknown7C->TweenReversed = 0;
            Unknown7C->resetActivity();
        }
    }
    Unknown54->setVisible(0);
    Unknown98->setVisible(0);
    Unknown9C->setVisible(0);
    if (FocusedWidget && FocusedWidget != Unknown6C && FocusedWidget != Unknown70) {
        cFE3DWidget* entry = static_cast<cFE3DMenu*>(FocusedWidget)->Selected;
        if (entry) {
            t4Vector position(entry->Position);
            t4Vector size;
            entry->unknownSlot37(&size);
            position.Vector.Y += size.Vector.Y * 0.5f;
            position.Vector.X -= 80.0f;
            Unknown54->setPosition(position);
            Unknown54->setVisible(1);
        }
    } else if (FocusedWidget == Unknown70) {
        cFE3DWidget* entry = static_cast<cFE3DMenu*>(Unknown70->Selected)->Selected;
        if (entry) {
            t4Vector position(entry->Position);
            t4Vector size;
            entry->unknownSlot37(&size);
            position.Vector.Y += size.Vector.Y * 0.5f;
            position.Vector.X -= 5.0f;
            Unknown98->setPosition(position);
            Unknown98->setVisible(1);
        }
        Unknown9C->setVisible(1);
    }
    cFE3DState::onUpdate();
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onGainFocus__20cFE3DStateDVDContentP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateDVDContent::onGainFocus(cFE3DState* other)
{
    if (other->getStateType() != 0xC) {
        func_00262508(&cAppMan::TheAppMan->FE3D->Unknown70);
        loadDVDPictures(cAppMan::TheAppMan->Pictures, 2, 1);
    }
    cFE3DState::onGainFocus(other);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onLoseFocus__20cFE3DStateDVDContentP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateDVDContent::onLoseFocus(cFE3DState* other)
{
    finishPictureLoad(cAppMan::TheAppMan->Pictures);
    cFE3DState::onLoseFocus(other);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", playSong__20cFE3DStateDVDContentP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateDVDContent::playSong(cFE3DWidget* widget)
{
    cAppMan::TheAppMan->FE3D->Sound->playJukeboxSong(widget->ID);
    UnknownB4 = widget->ID;
    t4Vector position(widget->Position);
    t4Vector size;
    widget->unknownSlot37(&size);
    position.Vector.Y += size.Vector.Y * 0.5f;
    position.Vector.X -= 5.0f;
    Unknown9C->setPosition(position);
    static_cast<cFE3DWSingleLineText*>(UnknownA0->Widget)->setAsciiString(kDVDSongs[widget->ID].Title);
    static_cast<cFE3DWSingleLineText*>(UnknownA4->Widget)->setAsciiString(kDVDSongs[widget->ID].Artist);
    UnknownA0->format();
    UnknownA4->format();
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", func_002994C8__20cFE3DStateDVDContenti);
#ifdef SKIP_ASM
void cFE3DStateDVDContent::func_002994C8(int id)
{
    if (!Unknown58->Active) {
        static_cast<cFE3DWSingleLineText*>(Unknown58->Entry)->setUnicodeStringByID(id);
        Unknown58->setActive(1);
        Unknown58->TweenReversed = 0;
        Unknown58->format();
        static_cast<cFE3DWSingleLineText*>(Unknown5C->Entry)->setUnicodeStringByID(id);
        Unknown5C->setActive(1);
        Unknown5C->TweenReversed = 0;
        Unknown5C->format();
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", func_002995A8__20cFE3DStateDVDContentPCc);
#ifdef SKIP_ASM
void cFE3DStateDVDContent::func_002995A8(const char* text)
{
    if (!Unknown58->Active) {
        static_cast<cFE3DWSingleLineText*>(Unknown58->Entry)->setAsciiString(text);
        Unknown58->setActive(1);
        Unknown58->TweenReversed = 0;
        Unknown58->format();
        static_cast<cFE3DWSingleLineText*>(Unknown5C->Entry)->setAsciiString(text);
        Unknown5C->setActive(1);
        Unknown5C->TweenReversed = 0;
        Unknown5C->format();
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", func_00299688__20cFE3DStateDVDContent);
#ifdef SKIP_ASM
void cFE3DStateDVDContent::func_00299688()
{
    Unknown58->setActive(1);
    Unknown58->TweenReversed = 1;
    Unknown5C->setActive(1);
    Unknown5C->TweenReversed = 1;
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onSelectionChange__20cFE3DStateDVDContentP11cFE3DWidgetT1);
#ifdef SKIP_ASM
void cFE3DStateDVDContent::onSelectionChange(cFE3DWidget* previous, cFE3DWidget* next)
{
    cFE3DState::onSelectionChange(previous, next);
    if (FocusedWidget == Unknown68) {
        UnknownAC = -5;
        switch (next->ID) {
        case 0:
            cAppMan::TheAppMan->FE3D->Sound->sayLine(0x47);
            UnknownAC = 0x71;
            break;
        case 2:
            cAppMan::TheAppMan->FE3D->Sound->sayLine(0x46);
            UnknownAC = 0x72;
            break;
        case 3:
            cAppMan::TheAppMan->FE3D->Sound->sayLine(0x43);
            UnknownAC = 0x73;
            break;
        case 4:
            cAppMan::TheAppMan->FE3D->Sound->sayLine(0x44);
            UnknownAC = 0x74;
            break;
        case 5:
            cAppMan::TheAppMan->FE3D->Sound->sayLine(0x4b);
            UnknownAC = 0x75;
            break;
        case 7:
            cAppMan::TheAppMan->FE3D->Sound->sayLine(0x4a);
            UnknownAC = 0x76;
            break;
        case 8:
            cAppMan::TheAppMan->FE3D->Sound->sayLine(0x4c);
            UnknownAC = 0x77;
            break;
        case 9:
            cAppMan::TheAppMan->FE3D->Sound->sayLine(0x4d);
            UnknownAC = 0x78;
            break;
        case 10:
            cAppMan::TheAppMan->FE3D->Sound->sayLine(0x4e);
            UnknownAC = 0x79;
            break;
        case 11:
            cAppMan::TheAppMan->FE3D->Sound->sayLine(0x49);
            UnknownAC = 0x7a;
            break;
        }
        skipTween(Unknown78);
        Unknown78->setActive(1);
        static_cast<cFE3DWSingleLineText*>(Unknown60->Entry)->setUnicodeStringByID(0xDD0);
        static_cast<cFE3DWSingleLineText*>(Unknown60->Widget)->setAsciiString(kDVDActorNames[next->ID]);
        Unknown60->format();
    } else {
        Unknown78->setVisible(0);
    }
    if (FocusedWidget == Unknown6C) {
        static_cast<cFE3DWSingleLineText*>(Unknown60->Entry)->setAsciiString(kDVDActorNames[next->ID]);
        // A sum rather than an index: retail's addition has the scaled number first and the table's address second.
        static_cast<cFE3DWSingleLineText*>(Unknown60->Widget)->setAsciiString((gRiderRecords + next->ID)->Unknown04);
        Unknown60->format();
    }
    if (FocusedWidget == Menu) {
        switch (next->ID) {
        case 3:
            cAppMan::TheAppMan->FE3D->Sound->sayLine(0x3d);
            UnknownB0 = 0x6b;
            break;
        case 7:
            cAppMan::TheAppMan->FE3D->Sound->sayLine(0x41);
            UnknownB0 = 0x6f;
            break;
        case 0:
            cAppMan::TheAppMan->FE3D->Sound->sayLine(0x3a);
            UnknownB0 = 0x68;
            break;
        case 6:
            cAppMan::TheAppMan->FE3D->Sound->sayLine(0x40);
            UnknownB0 = 0x6e;
            break;
        case 5:
            cAppMan::TheAppMan->FE3D->Sound->sayLine(0x3f);
            UnknownB0 = 0x6d;
            break;
        case 1:
            cAppMan::TheAppMan->FE3D->Sound->sayLine(0x3c);
            UnknownB0 = 0x6a;
            break;
        case 4:
            cAppMan::TheAppMan->FE3D->Sound->sayLine(0x3e);
            UnknownB0 = 0x6c;
            break;
        case 2:
            cAppMan::TheAppMan->FE3D->Sound->sayLine(0x3b);
            UnknownB0 = 0x69;
            break;
        case 8:
            cAppMan::TheAppMan->FE3D->Sound->sayLine(0x42);
            UnknownB0 = 0x70;
            break;
        }
        Unknown7C->setActive(1);
        skipTween(Unknown7C);
    } else {
        Unknown7C->setVisible(0);
    }
    if (FocusedWidget == Unknown70) {
        cFE3DWidget* entry = next;
        if (next->isList()) {
            if (previous) {
                int index = static_cast<cFE3DMenu*>(previous)->Selected->getIndex();
                while (index >= 0 && !static_cast<cFE3DMenu*>(next)->List.getByIndex(index)) {
                    index--;
                }
                static_cast<cFE3DMenu*>(next)->setSelectedByIndex(index);
            }
            entry = static_cast<cFE3DMenu*>(next)->Selected;
        }
        static_cast<cFE3DWSingleLineText*>(Unknown60->Entry)->setUnicodeStringByID(0xDD4);
        static_cast<cFE3DWSingleLineText*>(Unknown60->Widget)->setAsciiString(kDVDSongs[entry->ID].Artist);
        Unknown60->format();
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onSelect__20cFE3DStateDVDContentP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateDVDContent::onSelect(cFE3DWidget* widget)
{
    if (UnknownA8 != 0) {
        return;
    }
    if (FocusedWidget == Menu) {
        switch (widget->ID) {
        case 4:
        case 7:
        case 8:
            UnknownA8 = 2;
            Unknown94 = static_cast<cFE3DWidget*>(static_cast<cFE3DMenu*>(FocusedWidget)->List.getByIndex(0));
            Unknown94->TweenReversed = 1;
            Unknown94->setActive(1);
            setFocusedWidget(0);
            func_00299688();
            Unknown7C->TweenReversed = 1;
            Unknown7C->setActive(1);
            cAppMan::TheAppMan->FE3D->Sound->playSound(1);
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 5:
        case 6:
            cFE3DState::onSelect(widget);
            break;
        }
    } else if (FocusedWidget == Unknown68) {
        int id = widget->ID;
        UnknownA8 = 4;
        Unknown94 = static_cast<cFE3DWidget*>(static_cast<cFE3DMenu*>(FocusedWidget)->List.getByIndex(0));
        Unknown94->TweenReversed = 1;
        Unknown94->setActive(1);
        setFocusedWidget(0);
        createRiderExtras(id);
        enableButtons(0xC);
        Unknown78->TweenReversed = 1;
        Unknown78->setActive(1);
    } else if (FocusedWidget == Unknown70) {
        playSong(widget);
    } else if (FocusedWidget == Unknown6C) {
        cFE3DState::onSelect(widget);
    } else if (FocusedWidget == Unknown74) {
        cFE3DState::onSelect(widget);
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onBack__20cFE3DStateDVDContentP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateDVDContent::onBack(cFE3DWidget* widget)
{
    if (FocusedWidget == Menu) {
        cFE3DState::onBack(widget);
        return;
    }
    if (FocusedWidget == Unknown68) {
        UnknownA8 = 5;
        Unknown94 = static_cast<cFE3DWidget*>(static_cast<cFE3DMenu*>(FocusedWidget)->List.getByIndex(0));
        Unknown94->TweenReversed = 1;
        Unknown94->setActive(1);
        Unknown78->TweenReversed = 1;
        Unknown78->setActive(1);
        loadDVDPictures(cAppMan::TheAppMan->Pictures, 2, 1);
    } else if (FocusedWidget == Unknown6C) {
        UnknownA8 = 7;
        Unknown94 = static_cast<cFE3DWidget*>(static_cast<cFE3DMenu*>(FocusedWidget)->List.getByIndex(0));
        Unknown94->TweenReversed = 1;
        Unknown94->setActive(1);
        Unknown64->setVisible(0);
        enableButtons(10);
    } else if (FocusedWidget == Unknown70) {
        cAppMan::TheAppMan->FE3D->Sound->endJukebox();
        UnknownA8 = 9;
        Unknown94 = static_cast<cFE3DWidget*>(static_cast<cFE3DMenu*>(Unknown70->List.getByIndex(0))->List.getByIndex(0));
        Unknown94->TweenReversed = 1;
        Unknown94->setActive(1);
        static_cast<cFE3DWidget*>(
            static_cast<cFE3DMenu*>(Unknown70->List.getByIndex(1))->List.getByIndex(0))->TweenReversed = 1;
        static_cast<cFE3DWidget*>(static_cast<cFE3DMenu*>(Unknown70->List.getByIndex(1))->List.getByIndex(0))->setActive(1);
    } else if (FocusedWidget == Unknown74) {
        UnknownA8 = 11;
        Unknown94 = static_cast<cFE3DWidget*>(static_cast<cFE3DMenu*>(FocusedWidget)->List.getByIndex(0));
        Unknown94->TweenReversed = 1;
        Unknown94->setActive(1);
    }
    setFocusedWidget(0);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onKeyA__20cFE3DStateDVDContentP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateDVDContent::onKeyA(cFE3DWidget* widget)
{
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onKeyC__20cFE3DStateDVDContentP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateDVDContent::onKeyC(cFE3DWidget* widget)
{
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", createNextState__20cFE3DStateModeSelect);
#ifdef SKIP_ASM
cFE3DState* cFE3DStateModeSelect::createNextState()
{
    cFE3D* scene = cAppMan::TheAppMan->FE3D;
    int selection = getUnknown3C(this)->Selected->ID;
    cFE3DState* state = 0;
    if (selection == 1) {
        state = scene->createNumPlayers(this);
    } else if (selection == 0) {
        state = new ("f3stevsel", 0) cFE3DStateEventSel;
    } else if (selection == 2) {
        scene->setNumPlayers(1);
        state = cAppMan::TheAppMan->FE3D->createCharacterSelect(this);
    }
    return state;
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onCreateScreen__20cFE3DStateModeSelect);
#ifdef SKIP_ASM
void cFE3DStateModeSelect::onCreateScreen()
{
    createScreen(105.0f, 0xDAB, 0x200A);
    setMenuKey(static_cast<cFE3DMenu*>(Menu), 1, 0);
    setMenuKey(static_cast<cFE3DMenu*>(Menu), 0, 3);
    setMenuKey(static_cast<cFE3DMenu*>(Menu), 6, 3);
    setMenuKey(static_cast<cFE3DMenu*>(Menu), 2, 1);
    setMenuKey(static_cast<cFE3DMenu*>(Menu), 3, 2);
    setMenuKey(static_cast<cFE3DMenu*>(Menu), 4, 1);
    setMenuKey(static_cast<cFE3DMenu*>(Menu), 5, 1);
    cFE3DMenu* menu = static_cast<cFE3DMenu*>(Menu);
    int ids[] = { 0xE0A, 0xE0B, 0xE0C };
    for (unsigned int i = 0; i < sizeof(ids) / sizeof(ids[0]); i++) {
        cFE3DWSingleLineText* item = new ("f3wsngltxt", 0)
            cFE3DWSingleLineText(this, menu, cAppMan::TheAppMan->TitleFont);
        item->setTextScale(kMenuTextScale);
        item->setUnicodeStringByID(ids[i]);
        item->ID = i;
        menu->addEntry(item);
    }
    finishList();
    CameraSkippable = 0;
    static_cast<cFE3DMenu*>(Menu)->setSelectedByIndex(1);
}
#endif

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2A38);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2A48);

INCLUDE_ASM("fe/fe3dstates_title", onGainFocus__20cFE3DStateModeSelectP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateModeSelect::onGainFocus(cFE3DState* other)
{
    func_002623D8(&cAppMan::TheAppMan->FE3D->Unknown70);
    cFE3DState::onGainFocus(other);
    if (cAppMan::TheAppMan->FE3D->func_00265AF8()) {
        switch (gGameData.Roster.Mode) {
        case 1:
        case 6:
            static_cast<cFE3DMenu*>(Menu)->setSelectedByIndex(0);
            break;
        case 2:
        case 3:
        case 7:
            static_cast<cFE3DMenu*>(Menu)->setSelectedByIndex(1);
            break;
        case 4:
        case 5:
            static_cast<cFE3DMenu*>(Menu)->setSelectedByIndex(2);
            break;
        }
        finishClosing();
    }
    cFE3DWidget* selected = static_cast<cFE3DMenu*>(Menu)->Selected;
    onSelectionChange(selected, selected);
    showHelpText(selected);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onStartClosingBack__20cFE3DStateModeSelect);
#ifdef SKIP_ASM
void cFE3DStateModeSelect::onStartClosingBack()
{
    cAppMan::TheAppMan->FE3D->Unknown70.func_00262BD0();
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onOpened__20cFE3DStateModeSelect);
#ifdef SKIP_ASM
void cFE3DStateModeSelect::onOpened()
{
    cAppMan::TheAppMan->FE3D->Unknown70.func_00262CD8();
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onClosedForward__20cFE3DStateModeSelect);
#ifdef SKIP_ASM
void cFE3DStateModeSelect::onClosedForward()
{
    int selection = getUnknown3C(this)->Selected->ID;
    if (selection == 2 || (selection == 1 && !cAppMan::TheAppMan->FE3D->hasTwoPads())) {
        cAppMan::TheAppMan->FE3D->Unknown70.func_00262AD0();
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onSelectionChange__20cFE3DStateModeSelectP11cFE3DWidgetT1);
#ifdef SKIP_ASM
void cFE3DStateModeSelect::onSelectionChange(cFE3DWidget* previous, cFE3DWidget* next)
{
    cFE3D* scene = cAppMan::TheAppMan->FE3D;
    if (previous) {
        cFE3DCameraCombined* camera = scene->Camera;
        switch (next->ID) {
        case 2:
            scene->UnknownF0 = 2;
            camera->goToPlace(3);
            func_00262890(&scene->Unknown70);
            break;
        case 1:
            scene->UnknownF0 = 0;
            camera->goToPlace(5);
            func_00262840(&scene->Unknown70);
            break;
        case 0:
            scene->UnknownF0 = 1;
            camera->goToPlace(4);
            func_002627F0(&scene->Unknown70);
            break;
        }
    } else {
        func_00262840(&scene->Unknown70);
        scene->UnknownF0 = 0;
    }
    showHelpText(next);
    cFE3DState::onSelectionChange(previous, next);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", showHelpText__20cFE3DStateModeSelectP9cListNode);
#ifdef SKIP_ASM
void cFE3DStateModeSelect::showHelpText(cListNode* widget)
{
    switch (widget->ID) {
    case 2:
        setTextByID(HelpText, 0xCA2);
        break;
    case 1:
        setTextByID(HelpText, 0xCA1);
        break;
    case 0:
        setTextByID(HelpText, 0xCA3);
        break;
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onSelect__20cFE3DStateModeSelectP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateModeSelect::onSelect(cFE3DWidget* widget)
{
    switch (widget->ID) {
    case 2:
        ForwardFade = 1;
        CameraSkippable = 1;
        break;
    case 0:
        ForwardFade = 0;
        break;
    case 1:
        ForwardFade = !cAppMan::TheAppMan->FE3D->hasTwoPads() ? 1 : 0;
        CameraSkippable = !cAppMan::TheAppMan->FE3D->hasTwoPads() ? 1 : 0;
        break;
    }
    cFE3DState::onSelect(widget);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", createNextState__20cFE3DStateNumPlayers);
#ifdef SKIP_ASM
cFE3DState* cFE3DStateNumPlayers::createNextState()
{
    int count = getUnknown3C(this)->Selected->ID + 1;
    cAppMan::TheAppMan->FE3D->setNumPlayers(count);
    return cAppMan::TheAppMan->FE3D->createCharacterSelect(this);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onCreateScreen__20cFE3DStateNumPlayers);
#ifdef SKIP_ASM
void cFE3DStateNumPlayers::onCreateScreen()
{
    createMenuScreen(194.0f, 0xDAC, 0x200A);
    cFE3DMenu* menu = static_cast<cFE3DMenu*>(Menu);
    int ids[] = { 0xE0D, 0xE1B };
    for (int i = 0; i < 2; i++) {
        cFE3DWSingleLineText* item = new ("f3wsngltxt", 0)
            cFE3DWSingleLineText(this, menu, cAppMan::TheAppMan->TitleFont);
        item->setTextScale(kMenuTextScale);
        item->setUnicodeStringByID(ids[i]);
        item->setFocusedColour(tVec4F(1.0f, 0.953f, 0.729f, 0.106f));
        item->setUnfocusedColour(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        item->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        item->ID = i;
        menu->addEntry(item);
    }
    finishList();
    BackFade = 0;
    CameraSkippable = 1;
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onGainFocus__20cFE3DStateNumPlayersP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateNumPlayers::onGainFocus(cFE3DState* other)
{
    cAppMan::TheAppMan->FE3D->Camera->goToPlace(2);
    cFE3DState::onGainFocus(other);
    ForwardFade = 1;
    if (cAppMan::TheAppMan->FE3D->func_00265AF8()) {
        if (gGameData.countPlayers() == 1) {
            static_cast<cFE3DMenu*>(Menu)->setSelectedByIndex(0);
        } else {
            static_cast<cFE3DMenu*>(Menu)->setSelectedByIndex(1);
        }
        cFE3DState::onSelectionChange(static_cast<cFE3DWidget*>(static_cast<cFE3DMenu*>(Menu)->List.getByIndex(0)),
                                  static_cast<cFE3DMenu*>(Menu)->Selected);
        finishClosing();
    }
    showHelpText(static_cast<cFE3DMenu*>(Menu)->Selected);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onOpened__20cFE3DStateNumPlayers);
#ifdef SKIP_ASM
void cFE3DStateNumPlayers::onOpened()
{
    func_002623F0(&cAppMan::TheAppMan->FE3D->Unknown70);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onClosedForward__20cFE3DStateNumPlayers);
#ifdef SKIP_ASM
void cFE3DStateNumPlayers::onClosedForward()
{
    cAppMan::TheAppMan->FE3D->Unknown70.func_00262AD0();
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onSelectionChange__20cFE3DStateNumPlayersP11cFE3DWidgetT1);
#ifdef SKIP_ASM
void cFE3DStateNumPlayers::onSelectionChange(cFE3DWidget* previous, cFE3DWidget* next)
{
    cFE3DState::onSelectionChange(previous, next);
    if (previous) {
        if (next->ID == 0) {
            func_002628E0(&cAppMan::TheAppMan->FE3D->Unknown70);
        } else {
            func_00262920(&cAppMan::TheAppMan->FE3D->Unknown70);
        }
    }
    showHelpText(next);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onSelect__20cFE3DStateNumPlayersP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateNumPlayers::onSelect(cFE3DWidget* widget)
{
    startClosingForward();
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", showHelpText__20cFE3DStateNumPlayersP9cListNode);
#ifdef SKIP_ASM
void cFE3DStateNumPlayers::showHelpText(cListNode* widget)
{
    if (widget->ID == 0) {
        setTextByID(HelpText, 0xCA6);
    } else {
        setTextByID(HelpText, 0xCA7);
    }
}
#endif

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2A80);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2A88);

INCLUDE_ASM("fe/fe3dstates_title", createNextState__18cFE3DStateEventSel);
#ifdef SKIP_ASM
cFE3DState* cFE3DStateEventSel::createNextState()
{
    cFE3D* scene = cAppMan::TheAppMan->FE3D;
    int mode = scene->UnknownF0;
    cFE3DState* state = 0;
    switch (getUnknown3C(this)->Selected->ID) {
    case 1:
        scene->Sound->sayLine(10);
        gGameData.Roster.Mode = kGameMode1;
        scene->UnknownF0 = 4;
        state = scene->createNumPlayers(this);
        break;
    case 0:
        scene->Sound->sayLine(12);
        gGameData.Roster.Mode = kGameMode7;
        scene->UnknownF0 = 0;
        break;
    case 2:
        scene->Sound->sayLine(8);
        switch (mode) {
        case 1:
            break;
        case 0:
            gGameData.Roster.Mode = kGameMode2;
            state = new ("f3stdiffsel", 0) cFE3DStateDifficultSel;
            break;
        case 2:
            gGameData.Roster.Mode = kGameMode4;
            break;
        }
        break;
    case 3:
        scene->Sound->sayLine(9);
        switch (mode) {
        case 1:
            break;
        case 0:
            gGameData.Roster.Mode = kGameMode3;
            break;
        case 2:
            gGameData.Roster.Mode = kGameMode5;
            break;
        }
        break;
    case 4:
        scene->Sound->sayLine(11);
        gGameData.Roster.Mode = kGameMode6;
        scene->UnknownF0 = 3;
        scene->setNumPlayers(1);
        state = cAppMan::TheAppMan->FE3D->createCharacterSelect(this);
        break;
    }
    if (!state) {
        state = new ("f3stdiffsel", 0) cFE3DStateVenueSel;
    }
    return state;
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onCreateScreen__18cFE3DStateEventSel);
#ifdef SKIP_ASM
void cFE3DStateEventSel::onCreateScreen()
{
    cFE3D* scene = cAppMan::TheAppMan->FE3D;
    int ids[] = { 0xE85, 0xE04, 0xE05, 0xE06, 0xE07 };
    static const int events0[] = { 2, 3, 0 };
    static const int events1[] = { 1, 4 };
    static const int events2[] = { 2, 3 };
    const int* events = 0;
    unsigned int count = 0;
    switch (scene->UnknownF0) {
    case 0:
        events = events0;
        count = 3;
        break;
    case 1:
        events = events1;
        count = 2;
        break;
    case 2:
        events = events2;
        count = 2;
        break;
    }
    if (count == 3) {
        createMenuScreen(224.0f, 0xDAA, 0x200A);
    } else {
        createMenuScreen(194.0f, 0xDAA, 0x200A);
    }
    cFE3DMenu* menu = static_cast<cFE3DMenu*>(Menu);
    for (unsigned int i = 0; i < count; i++) {
        cFE3DWSingleLineText* item = new ("f3wsngltxt", 0)
            cFE3DWSingleLineText(this, menu, cAppMan::TheAppMan->TitleFont);
        item->setTextScale(kMenuTextScale);
        item->setUnicodeStringByID(ids[events[i]]);
        item->setFocusedColour(tVec4F(1.0f, 0.953f, 0.729f, 0.106f));
        item->setUnfocusedColour(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        item->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        item->ID = events[i];
        menu->addEntry(item);
    }
    finishList();
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onGainFocus__18cFE3DStateEventSelP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateEventSel::onGainFocus(cFE3DState* other)
{
    int selection = getUnknown3C(this)->Selected->ID;
    if (selection == 4 || (selection == 1 && !cAppMan::TheAppMan->FE3D->hasTwoPads())) {
        cAppMan::TheAppMan->FE3D->Camera->goToPlace(2);
    }
    if (other && other->getStateType() == 1) {
        BackFade = 0;
    }
    func_00262388(&cAppMan::TheAppMan->FE3D->Unknown70);
    cFE3DState::onGainFocus(other);
    showHelpText(getUnknown3C(this)->Selected);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onStartClosingBack__18cFE3DStateEventSel);
#ifdef SKIP_ASM
void cFE3DStateEventSel::onStartClosingBack()
{
    int state = cAppMan::TheAppMan->FE3D->UnknownF0;
    if (state == 0 || state == 2) {
        cAppMan::TheAppMan->FE3D->Unknown70.func_00262C60();
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onClosedForward__18cFE3DStateEventSel);
#ifdef SKIP_ASM
void cFE3DStateEventSel::onClosedForward()
{
    int selection = getUnknown3C(this)->Selected->ID;
    if (selection == 4 || (selection == 1 && !cAppMan::TheAppMan->FE3D->hasTwoPads())) {
        cAppMan::TheAppMan->FE3D->Unknown70.func_00262AD0();
    }
}
#endif

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2AB8);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2AD0);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2AE0);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2AE8);

INCLUDE_ASM("fe/fe3dstates_title", onSelectionChange__18cFE3DStateEventSelP11cFE3DWidgetT1);
#ifdef SKIP_ASM
void cFE3DStateEventSel::onSelectionChange(cFE3DWidget* previous, cFE3DWidget* next)
{
    cFE3DState::onSelectionChange(previous, next);
    if (previous) {
        switch (next->ID) {
        case 1:
            func_002620E0(&cAppMan::TheAppMan->FE3D->Unknown70);
            break;
        case 2:
            func_00262060(&cAppMan::TheAppMan->FE3D->Unknown70);
            break;
        case 3:
            func_002620A0(&cAppMan::TheAppMan->FE3D->Unknown70);
            break;
        case 4:
            func_00262120(&cAppMan::TheAppMan->FE3D->Unknown70);
            break;
        case 0:
            func_00262160(&cAppMan::TheAppMan->FE3D->Unknown70);
            break;
        }
    }
    showHelpText(next);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onSelect__18cFE3DStateEventSelP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateEventSel::onSelect(cFE3DWidget* widget)
{
    int id = widget->ID;
    ForwardFade = 0;
    switch (id) {
    case 4:
        ForwardFade = 1;
        break;
    case 1:
        if (!cAppMan::TheAppMan->FE3D->hasTwoPads()) {
            ForwardFade = 1;
        }
        break;
    }
    cFE3DState::onSelect(widget);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", showHelpText__18cFE3DStateEventSelP9cListNode);
#ifdef SKIP_ASM
void cFE3DStateEventSel::showHelpText(cListNode* widget)
{
    switch (widget->ID) {
    case 1:
        setTextByID(HelpText, 0xCA4);
        break;
    case 2:
        setTextByID(HelpText, 0xCC7);
        break;
    case 3:
        setTextByID(HelpText, 0xCCB);
        break;
    case 4:
        setTextByID(HelpText, 0xCA5);
        break;
    case 0:
        setTextByID(HelpText, 0xCCC);
        break;
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", createNextState__22cFE3DStateDifficultSel);
#ifdef SKIP_ASM
cFE3DState* cFE3DStateDifficultSel::createNextState()
{
    return new ("f3stdiffsel", 0) cFE3DStateVenueSel;
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onCreateScreen__22cFE3DStateDifficultSel);
#ifdef SKIP_ASM
void cFE3DStateDifficultSel::onCreateScreen()
{
    createMenuScreen(224.0f, 0xDA9, 0x200A);
    cFE3DMenu* menu = static_cast<cFE3DMenu*>(Menu);
    int ids[] = { 0xE03, 0xE09, 0xE08 };
    for (unsigned int i = 0; i < sizeof(ids) / sizeof(ids[0]); i++) {
        cFE3DWSingleLineText* item = new ("f3wsngltxt", 0)
            cFE3DWSingleLineText(this, menu, cAppMan::TheAppMan->TitleFont);
        item->setTextScale(kMenuTextScale);
        item->setUnicodeStringByID(ids[i]);
        item->setFocusedColour(tVec4F(1.0f, 0.953f, 0.729f, 0.106f));
        item->setUnfocusedColour(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        item->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        item->ID = i;
        menu->addEntry(item);
    }
    finishList();
    BackFade = 0;
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onGainFocus__22cFE3DStateDifficultSelP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateDifficultSel::onGainFocus(cFE3DState* other)
{
    func_00262338(&cAppMan::TheAppMan->FE3D->Unknown70);
    cFE3DState::onGainFocus(other);
    showHelpText(getUnknown3C(this)->Selected);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onSelectionChange__22cFE3DStateDifficultSelP11cFE3DWidgetT1);
#ifdef SKIP_ASM
void cFE3DStateDifficultSel::onSelectionChange(cFE3DWidget* previous, cFE3DWidget* next)
{
    cFE3DState::onSelectionChange(previous, next);
    if (previous) {
        int id = next->ID;
        switch (id) {
        case 0:
            cAppMan::TheAppMan->FE3D->Unknown70.func_002631B0();
            gGameData.Roster.Difficulty = 0;
            break;
        case 1:
            cAppMan::TheAppMan->FE3D->Unknown70.func_002631F0();
            gGameData.Roster.Difficulty = id;
            break;
        case 2:
            cAppMan::TheAppMan->FE3D->Unknown70.func_00263230();
            gGameData.Roster.Difficulty = id;
            break;
        }
    }
    showHelpText(next);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", showHelpText__22cFE3DStateDifficultSelP9cListNode);
#ifdef SKIP_ASM
void cFE3DStateDifficultSel::showHelpText(cListNode* widget)
{
    switch (widget->ID) {
    case 0:
        setTextByID(HelpText, 0xCC8);
        break;
    case 1:
        setTextByID(HelpText, 0xCC9);
        break;
    case 2:
        setTextByID(HelpText, 0xCCA);
        break;
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", createNextState__18cFE3DStateVenueSel);
#ifdef SKIP_ASM
cFE3DState* cFE3DStateVenueSel::createNextState()
{
    cFE3D* scene = cAppMan::TheAppMan->FE3D;
    gGameData.Roster.Course = static_cast<tVenue>(D_003A8AF0[getUnknown3C(this)->Selected->ID]);
    scene->func_002657A8();
    return 0;
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", enableUnlockedVenues__18cFE3DStateVenueSel);
#ifdef SKIP_ASM
void cFE3DStateVenueSel::enableUnlockedVenues()
{
    for (int i = 0; i < 10; i++) {
        int unlocked = gGameData.isCourseOpen(gGameData.getRoster()->Mode, D_003A8AF0[i]);
        Unknown54[i]->setEnabled(unlocked);
        // The venue's; read before the test, as in retail. The match needs it so (97.0% without).
        cFE3DMovieGeometry* movie = cAppMan::TheAppMan->FE3D->VenueMovies[i];
        signalInstance(movie, 2, unlocked ? 1.0f : 0.0f);
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onCreateScreen__18cFE3DStateVenueSel);
#ifdef SKIP_ASM
void cFE3DStateVenueSel::onCreateScreen()
{
    cFE3D* scene = cAppMan::TheAppMan->FE3D;
    createScreen(105.0f, 0xDAD, 0x200A);
    setMenuKey(static_cast<cFE3DMenu*>(Menu), 1, 0);
    setMenuKey(static_cast<cFE3DMenu*>(Menu), 0, 3);
    setMenuKey(static_cast<cFE3DMenu*>(Menu), 6, 3);
    setMenuKey(static_cast<cFE3DMenu*>(Menu), 2, 1);
    setMenuKey(static_cast<cFE3DMenu*>(Menu), 3, 2);
    setMenuKey(static_cast<cFE3DMenu*>(Menu), 4, 1);
    setMenuKey(static_cast<cFE3DMenu*>(Menu), 5, 1);
    cFE3DMenu* menu = static_cast<cFE3DMenu*>(Menu);
    menu->Wrap = 1;
    for (int i = 0; i < 10; i++) {
        tVenueRecord* record = &gVenueRecords[D_003A8AF0[i]];
        const char* name = record->Unknown04;
        cFE3DWSingleLineText* item = new ("f3wsngltxt", 0)
            cFE3DWSingleLineText(this, menu, cAppMan::TheAppMan->TitleFont);
        Unknown54[i] = item;
        item->setTextScale(kMenuTextScale);
        item->setAsciiString(name);
        item->Unknown74 = bxStringHash(const_cast<char*>(name));
        item->ID = i;
        menu->addEntry(item);
    }
    enableUnlockedVenues();
    finishList();
    static_cast<cFE3DMenu*>(Menu)->setSelectedByIndex(scene->Camera->Unknown185);
    CameraSkippable = 0;
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onGainFocus__18cFE3DStateVenueSelP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateVenueSel::onGainFocus(cFE3DState* other)
{
    enableUnlockedVenues();
    cAppMan::TheAppMan->FE3D->Unknown70.showMedals(1);
    if (other && other->getStateType() == 6) {
        BackFade = 1;
    } else {
        BackFade = 0;
    }
    cFE3DState::onGainFocus(other);
    func_0029C010(static_cast<cFE3DMenu*>(Menu)->Selected);
    cFE3DWidget* selected = static_cast<cFE3DMenu*>(Menu)->Selected;
    if (selected) {
        cAppMan::TheAppMan->FE3D->Unknown70.showVenueMovie(selected->ID, selected->Enabled);
    }
    func_002624B8(&cAppMan::TheAppMan->FE3D->Unknown70);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onLoseFocus__18cFE3DStateVenueSelP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateVenueSel::onLoseFocus(cFE3DState* other)
{
    cAppMan::TheAppMan->FE3D->Unknown70.showMedals(0);
    for (int i = 0; i < 10; i++) {
        cAppMan::TheAppMan->FE3D->Unknown70.showVenueMovie(-1, 0);
    }
    cFE3DState::onLoseFocus(other);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onStartClosingBack__18cFE3DStateVenueSel);
#ifdef SKIP_ASM
void cFE3DStateVenueSel::onStartClosingBack()
{
    if (cAppMan::TheAppMan->FE3D->UnknownF0 == 4) {
        cAppMan::TheAppMan->FE3D->Unknown70.func_00262C60();
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", formatWidgets__18cFE3DStateVenueSel);
#ifdef SKIP_ASM
void cFE3DStateVenueSel::formatWidgets()
{
    func_0029C010(static_cast<cFE3DMenu*>(Menu)->Selected);
    cFE3DState::formatWidgets();
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onSelectionChange__18cFE3DStateVenueSelP11cFE3DWidgetT1);
#ifdef SKIP_ASM
void cFE3DStateVenueSel::onSelectionChange(cFE3DWidget* previous, cFE3DWidget* next)
{
    cFE3DState::onSelectionChange(previous, next);
    if (previous) {
        char from = previous->ID;
        char to = next->ID;
        int id = next->ID;
        cFE3DCameraCombined* camera = cAppMan::TheAppMan->FE3D->Camera;
        if ((from < to && from == to - 1) || (to == 0 && (unsigned char)from == 9)) {
            camera->func_0026C1A8(id);
        } else {
            camera->func_0026C090(id);
        }
    }
    cAppMan::TheAppMan->FE3D->Unknown70.showVenueMovie(next->ID, next->Enabled);
    func_0029C010(next);
}
#endif

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2B28);

INCLUDE_ASM("fe/fe3dstates_title", func_0029C010__18cFE3DStateVenueSelP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateVenueSel::func_0029C010(cFE3DWidget* widget)
{
    int track = D_003A8AF0[widget->ID];
    if (widget->Enabled) {
        setTextByID(HelpText, gGameData.func_0016B8E0(track));
        return;
    }
    unsigned short text[300];
    if (track == 6) {
        if (gGameData.isCourseOpen(1, 6)) {
            copyText(text, LOCALE_getstr(getTextTable(), 0xDE7));
        } else {
            copyText(text, LOCALE_getstr(getTextTable(), gGameData.func_0016B860(6)));
        }
    } else if (track == 7) {
        if (gGameData.isCourseOpen(1, 7)) {
            copyText(text, LOCALE_getstr(getTextTable(), 0xDE8));
        } else {
            copyText(text, LOCALE_getstr(getTextTable(), gGameData.func_0016B860(7)));
        }
    } else {
        switch (gGameData.Roster.Mode) {
        case 1:
        case 7:
            formatText(text, LOCALE_getstr(getTextTable(), gGameData.func_0016B860(track)),
                          LOCALE_getstr(getTextTable(), 0xD31));
            break;
        case 2:
        case 4:
            formatText(text, LOCALE_getstr(getTextTable(), gGameData.func_0016B860(track)),
                          LOCALE_getstr(getTextTable(), 0x31));
            break;
        case 3:
        case 5:
            formatText(text, LOCALE_getstr(getTextTable(), gGameData.func_0016B860(track)),
                          LOCALE_getstr(getTextTable(), 0x32));
            break;
        case 0:
        case 6:
        case 8:
        case 9:
        default:
            return;
        }
    }
    static_cast<cFE3DWText*>(HelpText)->setUnicodeString(text);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onSelect__18cFE3DStateVenueSelP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateVenueSel::onSelect(cFE3DWidget* widget)
{
    cAppMan::TheAppMan->FE3D->Camera->func_0026C2C0(widget->ID);
    cAppMan::TheAppMan->FE3D->Unknown70.openEntry(widget->ID);
    startFade(cAppMan::TheAppMan->Unknown72C, tRGB(0.0f, 0.0f, 0.0f), 1.0f, 10.0f, 0.0f, 3);
    cFE3DState::onSelect(widget);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", createNextState__18cFE3DStateUserName);
#ifdef SKIP_ASM
cFE3DState* cFE3DStateUserName::createNextState()
{
    if (Unknown6C) {
        cFE3DState* state = new ("f3stcharaccpt", 0) cFE3DStateCharacterAccept;
        state->setAllCtrlBits(CtrlBits);
        state->setCurrentCtrl(CurrentCtrl);
        state->setUserNum(UserNum);
        return state;
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onCreateScreen__18cFE3DStateUserName);
#ifdef SKIP_ASM
// Builds the screen for typing a name: the heading, the letters with their highlight, and the name on its background.
void cFE3DStateUserName::onCreateScreen()
{
    createScreen(300.0f, 0xDB1, 0x200A);
    cFE3DMenu* menu = static_cast<cFE3DMenu*>(Menu);
    cFE3DWSingleLineText* item = new ("f3wsngltxt", 0)
        cFE3DWSingleLineText(this, menu, cAppMan::TheAppMan->TitleFont);
    item->setTextScale(kMenuTextScale);
    item->setUnicodeStringByID(0xE1C);
    menu->addEntry(item);
    Unknown70 = new ("f3namEntry", 0) cFE3DWNameEntry(this, 0, 14);
    Unknown70->setFocusedColour(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
    Unknown70->setUnfocusedColour(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
    Unknown70->selectChar('e');
    {
        t4Vector size;
        Unknown70->unknownSlot37(&size);
        Unknown70->setPosition((640.0f - size.Vector.X) * 0.5f, 300.0f - size.Vector.Y - 73.0f, 0.0f, 1.0f);
    }
    Unknown70->DrawLayer = 2;
    Unknown70->func_002B2970(0, 12);
    Unknown70->func_002B2970(1, 13);
    Unknown70->func_002B2970(2, 13);
    {
        cFE3DIcon* icon = new ("f3namHILIGH", 0) cFE3DIcon(this, Unknown70);
        icon->setSize(getOverlay(0x2A)->ScaleX * 1.1f, getOverlay(0x2A)->ScaleY * 1.1f, 0.0f, 0.0f);
        tVec4F colour(0.88f, 0.1f, 0.1f, 0.1f);
        icon->setTweenStart(5, reinterpret_cast<const t4Vector&>(colour));
        colour = tVec4F(1.0f, 1.0f, 1.0f, 1.0f);
        icon->setTween(5, reinterpret_cast<const t4Vector&>(colour), 30, 2);
        icon->setActive(1);
        icon->setTexture(0x2A);
        icon->func_002B43F0(0x60);
        icon->DrawLayer = -1;
        Unknown70->func_002B2A08(icon);
    }
    cFE3DWGroup* group = MenuPanel;
    Unknown74 = new ("f3usrName", 0)
        cFE3DWSingleLineText(this, group, cAppMan::TheAppMan->TitleFont);
    Unknown74->setAsciiString(Unknown54);
    Unknown74->setTextScale(0.7f);
    Unknown74->unknownSlot9(tVec4F(1.0f, 0.953f, 0.729f, 0.106f));
    Unknown74->DrawLayer = 2;
    Unknown74->setShadow(0);
    Unknown74->setPosition(320.0f, 100.0f, 0.0f, 1.0f);
    group->addToEnd(Unknown74);
    {
        cFE3DIcon* icon = new ("f3nameback1", 0) cFE3DIcon(this, group);
        icon->unknownSlot9(tVec4F(0.7f, 0.4781f, 0.4781f, 0.4781f));
        icon->setSize(245.0f, 30.0f, 0.0f, 0.0f);
        icon->func_002B43F0(0x20);
        icon->setPosition(320.0f, 94.0f, 0.0f, 1.0f);
        icon->DrawLayer = 1;
        group->addToEnd(icon);
        icon = new ("f3nameback2", 0) cFE3DIcon(this, group);
        icon->setTexture(0x2C);
        icon->unknownSlot9(tVec4F(0.7f, 0.3f, 0.3f, 0.3f));
        icon->setSize(getOverlay(0x2C)->ScaleX, 30.0f, 0.0f, 0.0f);
        icon->func_002B43F0(8);
        icon->setPosition(197.5f, 94.0f, 0.0f, 1.0f);
        icon->DrawLayer = 1;
        group->addToEnd(icon);
        icon = new ("f3nameback3", 0) cFE3DIcon(this, group);
        icon->setTexture(0x2C);
        icon->unknownSlot9(tVec4F(0.7f, 0.3f, 0.3f, 0.3f));
        icon->setSize(getOverlay(0x2C)->ScaleX, 30.0f, 0.0f, 0.0f);
        icon->func_002B43F0(1);
        icon->setPosition(442.5f, 94.0f, 0.0f, 1.0f);
        icon->DrawLayer = 1;
        group->addToEnd(icon);
    }
    MenuPanel->addToEnd(Unknown70);
    finishList();
    setFocusedWidget(Unknown70);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onGainFocus__18cFE3DStateUserNameP10cFE3DState);
#ifdef SKIP_ASM
// 92.5%, see doc/problematic_functions.md
void cFE3DStateUserName::onGainFocus(cFE3DState* other)
{
    sprintf(Unknown54,
        reinterpret_cast<const char*>(gGameData.getPlayerName(*gGameData.getSlotIdPointer(UserNum))));
    t4Vector size;
    Unknown74->unknownSlot37(&size);
    Unknown74->setPosition((640.0f - size.Vector.X) * 0.5f, Unknown74->Position.Vector.Y, 0.0f, 1.0f);
    Unknown68 = 1;
    cFE3DState::onGainFocus(other);
    if (cAppMan::TheAppMan->FE3D->func_00265AF8()) {
        finishClosing();
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onBack__18cFE3DStateUserNameP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateUserName::onBack(cFE3DWidget* widget)
{
    sprintf(Unknown54,
        reinterpret_cast<const char*>(gGameData.getPlayerName(*gGameData.getSlotIdPointer(UserNum))));
    t4Vector size;
    Unknown74->unknownSlot37(&size);
    Unknown74->setPosition((640.0f - size.Vector.X) * 0.5f, Unknown74->Position.Vector.Y, 0.0f, 1.0f);
    cFE3DState::onBack(widget);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onSelect__18cFE3DStateUserNameP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateUserName::onSelect(cFE3DWidget* widget)
{
    int key = Unknown70->getSelectedChar();
    if (key == 100) {
        int length = func_002FD260(Unknown54);
        if (length > 0) {
            Unknown54[length - 1] = 0;
        }
        t4Vector size;
        Unknown74->unknownSlot37(&size);
        Unknown74->setPosition((640.0f - size.Vector.X) * 0.5f, Unknown74->Position.Vector.Y, 0.0f, 1.0f);
        Unknown68 = 0;
    } else if (key == 101) {
        gGameData.setPlayerName(*gGameData.getSlotIdPointer(UserNum), Unknown54);
        if (Unknown6C) {
            startClosingForward();
        } else {
            startClosingBack();
        }
    } else {
        int length = func_002FD260(Unknown54);
        if (Unknown68) {
            length = 0;
        }
        Unknown68 = 0;
        if (length < 9) {
            Unknown54[length] = key;
            Unknown54[length + 1] = 0;
            t4Vector size;
            Unknown74->unknownSlot37(&size);
            Unknown74->setPosition((640.0f - size.Vector.X) * 0.5f, Unknown74->Position.Vector.Y, 0.0f, 1.0f);
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", _GLOBAL_$I$__15cFE3DStateTitle);

INCLUDE_ASM("fe/fe3dstates_title", func_0029D730);

INCLUDE_ASM("fe/fe3dstates_title", func_0029D738);

INCLUDE_ASM("fe/fe3dstates_title", func_0029D740);

INCLUDE_RODATA("fe/fe3dstates_title", _vt$18cFE3DStateUserName);

INCLUDE_RODATA("fe/fe3dstates_title", _vt$18cFE3DStateVenueSel);

INCLUDE_RODATA("fe/fe3dstates_title", _vt$22cFE3DStateDifficultSel);

INCLUDE_RODATA("fe/fe3dstates_title", _vt$18cFE3DStateEventSel);

INCLUDE_RODATA("fe/fe3dstates_title", _vt$20cFE3DStateNumPlayers);

INCLUDE_RODATA("fe/fe3dstates_title", _vt$20cFE3DStateModeSelect);

INCLUDE_RODATA("fe/fe3dstates_title", _vt$20cFE3DStateDVDContent);

INCLUDE_RODATA("fe/fe3dstates_title", _vt$15cFE3DStateTitle);

INCLUDE_ASM("fe/fe3dstates_title", func_0029D758);

INCLUDE_ASM("fe/fe3dstates_title", func_0029D7A8__18cFE3DStateUserNamei);

INCLUDE_ASM("fe/fe3dstates_title", _$_18cFE3DStateUserName);

INCLUDE_ASM("fe/fe3dstates_title", __18cFE3DStateUserName);

INCLUDE_ASM("fe/fe3dstates_title", getStateType__18cFE3DStateUserName);

INCLUDE_ASM("fe/fe3dstates_title", __tf18cFE3DStateUserName);

INCLUDE_ASM("fe/fe3dstates_title", _$_18cFE3DStateVenueSel);

INCLUDE_ASM("fe/fe3dstates_title", __18cFE3DStateVenueSel);

INCLUDE_ASM("fe/fe3dstates_title", getStateType__18cFE3DStateVenueSel);

INCLUDE_ASM("fe/fe3dstates_title", __tf18cFE3DStateVenueSel);

INCLUDE_ASM("fe/fe3dstates_title", _$_22cFE3DStateDifficultSel);

INCLUDE_ASM("fe/fe3dstates_title", __22cFE3DStateDifficultSel);

INCLUDE_ASM("fe/fe3dstates_title", getStateType__22cFE3DStateDifficultSel);

INCLUDE_ASM("fe/fe3dstates_title", __tf22cFE3DStateDifficultSel);

INCLUDE_ASM("fe/fe3dstates_title", _$_18cFE3DStateEventSel);

INCLUDE_ASM("fe/fe3dstates_title", __18cFE3DStateEventSel);

INCLUDE_ASM("fe/fe3dstates_title", getStateType__18cFE3DStateEventSel);

INCLUDE_ASM("fe/fe3dstates_title", __tf18cFE3DStateEventSel);

INCLUDE_ASM("fe/fe3dstates_title", _$_20cFE3DStateNumPlayers);

INCLUDE_ASM("fe/fe3dstates_title", __20cFE3DStateNumPlayers);

INCLUDE_ASM("fe/fe3dstates_title", getStateType__20cFE3DStateNumPlayers);

INCLUDE_ASM("fe/fe3dstates_title", __tf20cFE3DStateNumPlayers);

INCLUDE_ASM("fe/fe3dstates_title", _$_20cFE3DStateModeSelect);

INCLUDE_ASM("fe/fe3dstates_title", __20cFE3DStateModeSelect);

INCLUDE_ASM("fe/fe3dstates_title", getStateType__20cFE3DStateModeSelect);

INCLUDE_ASM("fe/fe3dstates_title", __tf20cFE3DStateModeSelect);

INCLUDE_ASM("fe/fe3dstates_title", _$_20cFE3DStateDVDContent);

INCLUDE_ASM("fe/fe3dstates_title", __20cFE3DStateDVDContent);

INCLUDE_ASM("fe/fe3dstates_title", getStateType__20cFE3DStateDVDContent);

INCLUDE_ASM("fe/fe3dstates_title", __tf20cFE3DStateDVDContent);

INCLUDE_ASM("fe/fe3dstates_title", _$_15cFE3DStateTitle);

INCLUDE_ASM("fe/fe3dstates_title", getStateType__15cFE3DStateTitle);

INCLUDE_ASM("fe/fe3dstates_title", __tf15cFE3DStateTitle);

INCLUDE_ASM("fe/fe3dstates_title", func_0029DCF8);

INCLUDE_ASM("fe/fe3dstates_title", func_0029DD00);

INCLUDE_ASM("fe/fe3dstates_title", func_0029DD50);

INCLUDE_ASM("fe/fe3dstates_title", func_0029DDA0);

INCLUDE_ASM("fe/fe3dstates_title", func_0029DDF0);

INCLUDE_ASM("fe/fe3dstates_title", func_0029DE50);

INCLUDE_ASM("fe/fe3dstates_title", func_0029DEB0);

INCLUDE_ASM("fe/fe3dstates_title", func_0029DF78);

INCLUDE_ASM("fe/fe3dstates_title", func_0029E050);

INCLUDE_ASM("fe/fe3dstates_title", func_0029E088);

INCLUDE_ASM("fe/fe3dstates_title", func_0029E0B8);

INCLUDE_ASM("fe/fe3dstates_title", func_0029E130);

INCLUDE_ASM("fe/fe3dstates_title", func_0029E1A8);

INCLUDE_ASM("fe/fe3dstates_title", func_0029E1B0);

INCLUDE_ASM("fe/fe3dstates_title", func_0029E200);

INCLUDE_ASM("fe/fe3dstates_title", func_0029E250);

INCLUDE_ASM("fe/fe3dstates_title", func_0029E258);

INCLUDE_ASM("fe/fe3dstates_title", func_0029E260);

INCLUDE_ASM("fe/fe3dstates_title", func_0029E268);

INCLUDE_ASM("fe/fe3dstates_title", func_0029E270);

INCLUDE_ASM("fe/fe3dstates_title", func_0029E278);

INCLUDE_ASM("fe/fe3dstates_title", func_0029E280);

INCLUDE_ASM("fe/fe3dstates_title", func_0029E288);

INCLUDE_ASM("fe/fe3dstates_title", func_0029E290);

INCLUDE_ASM("fe/fe3dstates_title", func_0029E298);

INCLUDE_ASM("fe/fe3dstates_title", func_0029E2A0);

INCLUDE_ASM("fe/fe3dstates_title", func_0029E2C8);

INCLUDE_ASM("fe/fe3dstates_title", func_0029E308);

INCLUDE_ASM("fe/fe3dstates_title", func_0029E3F0);

INCLUDE_ASM("fe/fe3dstates_title", func_0029E440);

INCLUDE_ASM("fe/fe3dstates_title", func_0029E480);

INCLUDE_ASM("fe/fe3dstates_title", func_0029E4D0);

INCLUDE_ASM("fe/fe3dstates_title", func_0029E500);

INCLUDE_ASM("fe/fe3dstates_title", func_0029E550);

INCLUDE_ASM("fe/fe3dstates_title", func_0029E580);

INCLUDE_ASM("fe/fe3dstates_title", func_0029E5D0);

INCLUDE_ASM("fe/fe3dstates_title", func_0029E600);

INCLUDE_ASM("fe/fe3dstates_title", func_0029E650);

INCLUDE_ASM("fe/fe3dstates_title", func_0029E680);

INCLUDE_ASM("fe/fe3dstates_title", func_0029E6D0);

INCLUDE_ASM("fe/fe3dstates_title", func_0029E708);

INCLUDE_ASM("fe/fe3dstates_title", func_0029E758);

INCLUDE_ASM("fe/fe3dstates_title", func_0029E788);

INCLUDE_ASM("fe/fe3dstates_title", func_0029E7D8);

INCLUDE_ASM("fe/fe3dstates_title", func_0029E808);

INCLUDE_ASM("fe/fe3dstates_title", func_0029E858);

INCLUDE_ASM("fe/fe3dstates_title", func_0029E890);

INCLUDE_ASM("fe/fe3dstates_title", func_0029E8E0);

// The unit's .data, at the end of the file (doc/data_sections.md).
extern const char D_003B2238[];
extern const char D_003B2248[];
extern const char D_003B2258[];
extern const char D_003B2278[];
extern const char D_003B2290[];
extern const char D_003B22A0[];
extern const char D_003B22B0[];
extern const char D_003B22C0[];
extern const char D_003B22D0[];
extern const char D_003B22E0[];
extern const char D_003B22F8[];
extern const char D_003B2308[];
extern const char D_003B2318[];
extern const char D_003B2330[];
extern const char D_003B2340[];
extern const char D_003B2350[];
extern const char D_003B2360[];
extern const char D_003B2370[];
extern const char D_003B2380[];
extern const char D_003B2390[];
extern const char D_003B23A0[];
extern const char D_003B2560[];
extern const char D_003B2570[];
extern const char D_003B2580[];
extern const char D_003B2588[];
extern const char D_003B2598[];
extern const char D_003B25A0[];
extern const char D_003B25A8[];
extern const char D_003B25B8[];
extern const char D_003B25C0[];
extern const char D_003B25D0[];
extern const char D_003B25E0[];
extern const char D_003B25E8[];
extern const char D_003B2608[];
extern const char D_003B2610[];
extern const char D_003B2618[];
extern const char D_003B2638[];
extern const char D_003B2640[];
extern const char D_003B2648[];
extern const char D_003B2658[];
extern const char D_003B2668[];
extern const char D_003B2670[];
extern const char D_003B2680[];
extern const char D_003B2690[];
extern const char D_003B2698[];
extern const char D_003B26B0[];
extern const char D_003B26C8[];
extern const char D_003B26D0[];
extern const char D_003B26E0[];
extern const char D_003B26F8[];
extern const char D_003B2700[];
extern const char D_003B2718[];
extern const char D_003B2728[];
extern const char D_003B2730[];
extern const char D_003B2748[];
extern const char D_003B2758[];
extern const char D_003B2760[];
extern const char D_003B2770[];
extern const char D_003B2778[];
extern const char D_003B2780[];
extern const char D_003B2790[];
extern const char D_003B2798[];
extern const char D_003B27A8[];
extern const char D_003B27B0[];
extern const char D_003B27C0[];
extern const char D_003B27D0[];
extern const char D_003B27E0[];
extern const char D_003B27F0[];
extern const char D_003B27F8[];
extern const char D_003B2810[];
extern const char D_003B2818[];
extern const char D_003B2820[];
extern const char D_003B2830[];
extern const char D_003B2838[];
extern const char D_003B2840[];
extern const char D_003B2848[];
extern const char D_003B2858[];

// The line spacing of the lists.
float kFrontEndListSpacing = 10.0f;
const char* kDVDActorCreditNames[12] = {
    D_003B2238, 0, D_003B2248, D_003B2258, D_003B2278, D_003B2290, 0, D_003B22A0, D_003B22B0, D_003B22C0, D_003B22D0,
    D_003B22E0,
};
const char* kDVDActorNames[12] = {
    D_003B2238, 0, D_003B2248, D_003B22F8, D_003B2278, D_003B2290, 0, D_003B22A0, D_003B22B0, D_003B22C0, D_003B22D0,
    D_003B22E0,
};
const char* kDVDRiderNames[12] = {
    D_003B2308, 0, D_003B2318, D_003B2330, D_003B2340, D_003B2350, 0, D_003B2360, D_003B2370, D_003B2380, D_003B2390,
    D_003B23A0,
};
tFE3DStateDVDText kDVDSongs[21] = {
    { D_003B2560, D_003B2570, D_003B2580 },
    { D_003B2588, D_003B2598, D_003B25A0 },
    { D_003B25A8, D_003B2570, D_003B25B8 },
    { D_003B25C0, D_003B25D0, D_003B25E0 },
    { D_003B25E8, D_003B2608, D_003B2610 },
    { D_003B2618, D_003B2638, D_003B2640 },
    { D_003B2648, D_003B2658, D_003B2668 },
    { D_003B2670, D_003B2680, D_003B2690 },
    { D_003B2698, D_003B26B0, D_003B26C8 },
    { D_003B26D0, D_003B26E0, D_003B26F8 },
    { D_003B2700, D_003B2718, D_003B2728 },
    { D_003B2730, D_003B2748, D_003B2758 },
    { D_003B2760, D_003B2770, D_003B2778 },
    { D_003B2780, D_003B2570, D_003B2790 },
    { D_003B2798, D_003B2570, D_003B27A8 },
    { D_003B27B0, D_003B2770, D_003B2778 },
    { D_003B27C0, D_003B27D0, D_003B2580 },
    { D_003B27E0, D_003B2570, D_003B27F0 },
    { D_003B27F8, D_003B2810, D_003B2818 },
    { D_003B2820, D_003B2830, D_003B2838 },
    { D_003B2840, D_003B2848, D_003B2858 },
};
float kDVDSongTextScale = 0.8f;
float kDVDRiderTextScale = 0.9f;
float kDVDDemoTextScale = 0.9f;
