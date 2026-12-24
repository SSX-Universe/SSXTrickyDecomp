// Descriptive file name (the real one isn't known).
#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#include "ai/motionstates.h"
#include "fe/fe3dscene.h"
#include "fe/fe3dwgroup.h"
#include "fe/fe3dsound.h"
#include "fe/fe3dstates_title.h"
#include "video/videoplayer.h"
#endif
#include "fe/fe3dstates_title.h"
#include "fe/fe3dmenu.h"
#include "fe/fe3dstates_character.h"
#include "fe/fe3dtextentry.h"
#include "fe/fe3dstatevideo.h"
#include "fe/fe3dwlist.h"
#include "main/gamedata.h"
#include "main/textids.h"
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
        scene->Sound->playDVDContentMusic();
        scene->Sound->playDVDContentTransition();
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
    menu->Alignment = kAlignLeft;
    addWidgetToEnd(menu);
    int ids[] = { kFEStartGame, kFEDVDContent };
    for (int i = 0; i < 2; i++) {
        cFE3DWSingleLineText* item =
            new ("f3wtxtTitle", 0) cFE3DWSingleLineText(this, 0, cAppMan::TheAppMan->TitleFont);
        item->ID = i;
        item->setUnicodeStringByID(ids[i]);
        menu->addEntry(item);
    }
    Unknown54 = new ("f3TitleHlp", 0) cFE3DWSingleLineText(this, 0, cAppMan::TheAppMan->MenuFont);
    Unknown54->setUnicodeStringByID(kFE_TitleScreen);
    Unknown54->unknownSlot9(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    Unknown54->setTextScale(0.8f);
    Unknown54->setShadow(1);
    {
        t4Vector size;
        Unknown54->unknownSlot37(&size);
        Unknown54->setPosition(38.0f, 410.0f, 0.0f, 1.0f);
    }
    addWidgetToEnd(Unknown54);
    Unknown58 = new ("f3TitleHlp", 0) cFE3DWSingleLineText(this, 0, cAppMan::TheAppMan->MenuFont);
    Unknown58->setUnicodeStringByID(kFECopyright);
    Unknown58->unknownSlot9(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    Unknown58->setTextScale(0.8f);
    Unknown58->setShadow(1);
    {
        t4Vector size;
        Unknown58->unknownSlot37(&size);
        Unknown58->setPosition(20.0f, 428.0f, 0.0f, 1.0f);
    }
    addWidgetToEnd(Unknown58);
    createButtons(kCommand_Select, 0);
    enableButtons(kCommand_Select);
    Buttons->DrawLayer = 2;
    Buttons->setPosition(Buttons->Position.Vector.X, 428.0f, 0.0f, 1.0f);
    static_cast<cFE3DWSingleLineText*>(static_cast<cFE3DWEntry*>(getButton(kCommand_Select))->Entry)->setTextScale(0.8f);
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
    enterTitle(&cAppMan::TheAppMan->FE3D->Unknown70);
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
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_Title);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onClosedForward__15cFE3DStateTitle);
#ifdef SKIP_ASM
void cFE3DStateTitle::onClosedForward()
{
    RootGroup->setVisible(0);
    if (getUnknown3C(this)->Selected->ID == 0) {
        cAppMan::TheAppMan->FE3D->Unknown70.leaveTitle();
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
        case kDVDEntry_SSX:
            state->setFileName("data/video/evolve.mpc");
            break;
        case kDVDEntry_Tricks:
            state->setFileName("data/video/tricks.mpc");
            break;
        case kDVDEntry_Tracks:
            state->setFileName("data/video/tracks.mpc");
            break;
        case kDVDEntry_Characters:
            state->setFileName("data/video/charactr.mpc");
            break;
        case kDVDEntry_Audio:
            state->setFileName("data/video/audio.mpc");
            break;
        case kDVDEntry_Music:
            state->setFileName("data/video/music.mpc");
            break;
        case kDVDEntry_Voices:
        case kDVDEntry_Jukebox:
        case kDVDEntry_Demos:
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

// The line spacing of the lists.
float kFrontEndListSpacing = 10.0f;
const char* kDVDActorCreditNames[12] = {
    "DAVID ARQUETTE", 0, "OLIVER PLATT", "DJ PRECISE (aka RYAN WALL)", "NICK MALAPERIMAN", "BIF NAKED", 0, "LUCY LIU",
    "JIM ROSE", "MACY GRAY", "BILLY ZANE", "PATRICIA VALESQUEZ",
};
const char* kDVDActorNames[12] = {
    "DAVID ARQUETTE", 0, "OLIVER PLATT", "RYAN WALL", "NICK MALAPERIMAN", "BIF NAKED", 0, "LUCY LIU", "JIM ROSE",
    "MACY GRAY", "BILLY ZANE", "PATRICIA VALESQUEZ",
};
const char* kDVDRiderNames[12] = {
    "EDDIE WACHOWSKI", 0, "LUTHER-DWAYNE GRADY", "MAC FRASER", "MOBY JONES", "ZOE PAYNE", 0, "ELISE RIGGS",
    "PSYMON STARK", "SEEIAH OWENS", "BRODI FORD", "MARISOL DIEZ DELGADO",
};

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
        icon->unknownSlot9(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        tARGB colour(0.0f, 1.0f, 1.0f, 1.0f);
        icon->setTweenStart(5, reinterpret_cast<const t4Vector&>(colour));
        colour = tARGB(1.0f, 1.0f, 1.0f, 1.0f);
        icon->setTween(5, reinterpret_cast<const t4Vector&>(colour), kFrontEndTweenFrames, 1);
        addWidgetToEnd(icon);
    }
    createButtons(kCommand_Select | kCommand_PlayVideo | kCommand_Previous, 0);
    Buttons->DrawLayer = 2;
    cFE3DWEntry* entry;
    entry = static_cast<cFE3DWEntry*>(getButton(kCommand_Select));
    entry->Entry->unknownSlot9(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    static_cast<cFE3DWSingleLineText*>(entry->Entry)->setShadow(0);
    entry = static_cast<cFE3DWEntry*>(getButton(kCommand_PlayVideo));
    entry->Entry->unknownSlot9(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    static_cast<cFE3DWSingleLineText*>(entry->Entry)->setShadow(0);
    entry = static_cast<cFE3DWEntry*>(getButton(kCommand_Previous));
    entry->Entry->unknownSlot9(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    static_cast<cFE3DWSingleLineText*>(entry->Entry)->setShadow(0);
    enableButtons(kCommand_Select | kCommand_Previous);
    {
        t4Vector position(Buttons->Position.Vector.X, 425.0f, 0.0f, 0.0f);
        Buttons->setPosition(position);
    }
    addWidgetToEnd(Buttons);
    {
        cFE3DIcon* icon = new ("f3DVDssxlogo", 0) cFE3DIcon(this, 0);
        icon->DrawLayer = 3;
        icon->setTexture(0x30);
        icon->unknownSlot9(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        icon->setSize(145.0f, 85.0f, 0.0f, 0.0f);
        icon->setPosition(15.0f, 10.0f, 0.0f, 1.0f);
        addWidgetToEnd(icon);
    }
    Unknown58 = new ("f3DVDTitle", 0) cFE3DWTextEntry(this, 0, cAppMan::TheAppMan->MenuFont);
    Unknown5C = new ("f3DVDTitleShadow", 0) cFE3DWTextEntry(this, 0, cAppMan::TheAppMan->TitleFont);
    static_cast<cFE3DWSingleLineText*>(Unknown58->Entry)->setUnicodeStringByID(kFEDVDJukebox);
    static_cast<cFE3DWSingleLineText*>(Unknown58->Entry)->setTextScale(kTitleTextScale);
    Unknown58->unknownSlot9(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    static_cast<cFE3DWSingleLineText*>(Unknown58->Entry)->setShadow(0);
    Unknown58->EntryAlignment = kAlignTop | kAlignRight;
    static_cast<cFE3DWSingleLineText*>(Unknown5C->Entry)->setUnicodeStringByID(kFEDVDJukebox);
    static_cast<cFE3DWSingleLineText*>(Unknown5C->Entry)->setTextScale(kTitleTextScale);
    Unknown5C->unknownSlot9(tARGB(0.2f, 1.0f, 1.0f, 1.0f));
    Unknown5C->EntryAlignment = kAlignTop | kAlignRight;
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
    tARGB colour0(1.0f, 0.0f, 0.0f, 0.0f);
    tARGB colour1(1.0f, 0.0f, 0.0f, 0.0f);
    tARGB colour2(1.0f, 0.5f, 0.5f, 0.5f);
    tARGB colour3(1.0f, 0.5f, 0.5f, 0.5f);
    createMenuList(0);
    float spacing = kFrontEndListSpacing;
    cFE3DWList* list = static_cast<cFE3DWList*>(Menu);
    {
        int ids[] = {
            kFEDVDSSX, kFEDVDTricks, kFEDVDTracks, kFEDVDCharacters, kFEDVDVoices, kFEDVDMusic, kFEDVDAudio,
            kFEDVDJukebox, kFEDVDDemos,
        };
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
        list->Alignment = kAlignLeft;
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
        tARGB from(0.0f, 1.0f, 1.0f, 1.0f);
        tARGB to(1.0f, 1.0f, 1.0f, 1.0f);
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
        tARGB from(0.0f, 1.0f, 1.0f, 1.0f);
        tARGB to(1.0f, 1.0f, 1.0f, 1.0f);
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
        tARGB from(1.0f, 1.0f, 0.0f, 0.0f);
        tARGB to(1.0f, 1.0f, 1.0f, 1.0f);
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
        tARGB from(1.0f, 1.0f, 0.0f, 0.0f);
        tARGB to(1.0f, 1.0f, 1.0f, 1.0f);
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
        Unknown9C->unknownSlot9(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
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
        voice->setUnfocusedColour(tARGB(1.0f, 1.0f, 0.5333f, 0.0f));
        voice->unknownSlot9(tARGB(1.0f, 1.0f, 0.5333f, 0.0f));
        voice->setWidget(text);
        voice->EntryAlignment = kAlignLeft;
        voice->WidgetAlignment = kAlignLeft;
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
    UnknownA8 = kDVDStep_ShowMenu;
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
    case RIDER_EDDIE:
        first = kDVDCharVoiceEddieFirst;
        last = kDVDCharVoiceEddieLast;
        break;
    case RIDER_LUTHER:
        first = kDVDCharVoiceLutherFirst;
        last = kDVDCharVoiceLutherLast;
        break;
    case RIDER_MAC:
        first = kDVDCharVoiceMacFirst;
        last = kDVDCharVoiceMacLast;
        break;
    case RIDER_MOBY:
        first = kDVDCharVoiceMobyFirst;
        last = kDVDCharVoiceMobyLast;
        break;
    case RIDER_ZOE:
        first = kDVDCharVoiceZoeFirst;
        last = kDVDCharVoiceZoeLast;
        break;
    case RIDER_ELISE:
        first = kDVDCharVoiceEliseFirst;
        last = kDVDCharVoiceEliseLast;
        break;
    case RIDER_PSYMON:
        first = kDVDCharVoicePsymonFirst;
        last = kDVDCharVoicePsymonLast;
        break;
    case RIDER_SEEIAH:
        first = kDVDCharVoiceSeeiahFirst;
        last = kDVDCharVoiceSeeiahLast;
        break;
    case RIDER_BRODI:
        first = kDVDCharVoiceBrodiFirst;
        last = kDVDCharVoiceBrodiLast;
        break;
    case RIDER_MARISOL:
        first = kDVDCharVoiceMarisolFirst;
        last = kDVDCharVoiceMarisolLast;
        break;
    }
    tARGB colour(1.0f, 0.0f, 0.0f, 0.0f);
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
            colour = tARGB(1.0f, 1.0f, 1.0f, 1.0f);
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
            colour = tARGB(1.0f, 0.0f, 0.0f, 0.0f);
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
    icon->setFocusedColour(tARGB(0.0f, 0.0f, 0.0f, 0.0f));
    icon->setUnfocusedColour(tARGB(0.0f, 0.0f, 0.0f, 0.0f));
    icon->setSize(10.0f, 10.0f, 0.0f, 0.0f);
    icon->setPosition(100.0f, 400.0f, 0.0f, 1.0f);
    icon->ID = id;
    list->addEntry(icon);
    list->Alignment = kAlignTop | kAlignLeft;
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

tFE3DStateDVDText kDVDSongs[21] = {
    { "Bass Invaders", "John Morgan", "6:35" },
    { "It's Tricky", "Run DMC", "4:32" },
    { "Adam's Revenge", "John Morgan", "6:21" },
    { "Board Burner", "Mixmaster Mike", "4:52" },
    { "Smartbomb (Plump DJ's Remix)", "BT", "4:16" },
    { "Shake What Yo' Mama Gave Ya", "Skank", "1:48" },
    { "Song For Dot", "Space Raiders", "4:13" },
    { "King of Beats", "Aphrodite", "7:05" },
    { "Hip Hop Phenomenon", "BT / Tsunami One", "6:48" },
    { "Slayboarder", "Mixmaster Mike / Rahzel", "3:48" },
    { "Move It With Your Mind", "Plump DJ's", "6:32" },
    { "Reality Detached", "The Forth", "6:01" },
    { "Peaktime", "Rasmus", "5:31" },
    { "Gin & Sin", "John Morgan", "5:30" },
    { "Top Bomb", "John Morgan", "5:41" },
    { "Superwoman", "Rasmus", "5:31" },
    { "System Overload", "Huda Hudia", "6:35" },
    { "Downtime Remix", "John Morgan", "6:14" },
    { "Finished Symphony", "Hybrid", "8:31" },
    { "Bonecracker", "Shocore", "2:53" },
    { "Leader", "Bif Naked", "3:31" },
};

INCLUDE_ASM("fe/fe3dstates_title", createJukebox__20cFE3DStateDVDContent);
#ifdef SKIP_ASM
// Builds the jukebox: two columns of tracks, and the title and artist of the one that plays.
// That y, x and scale are declared first and set afterwards rests on the match alone: no plain order matches (99.6-99.9%).
void cFE3DStateDVDContent::createJukebox()
{
    tARGB colour0(1.0f, 0.0f, 0.0f, 0.0f);
    tARGB colour1(1.0f, 0.0f, 0.0f, 0.0f);
    tARGB colour2(1.0f, 0.5f, 0.5f, 0.5f);
    tARGB colour3(1.0f, 0.5f, 0.5f, 0.5f);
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
    left->Alignment = kAlignTop | kAlignLeft;
    left->ListKind = 1;
    left->Orientation = 1;
    left->FlipInput = 0;
    left->Wrap = 1;
    right->Alignment = kAlignTop | kAlignLeft;
    right->ListKind = 1;
    right->Orientation = 1;
    right->FlipInput = 0;
    right->Wrap = 1;
    columns->Alignment = kAlignTop | kAlignLeft;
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
    static_cast<cFE3DWSingleLineText*>(UnknownA0->Entry)->setUnicodeStringByID(kDVDCurrentPlaying);
    static_cast<cFE3DWSingleLineText*>(UnknownA4->Entry)->setUnicodeStringByID(kDVDArtist);
    UnknownA0->EntryAlignment = kAlignBottom | kAlignRight;
    UnknownA4->EntryAlignment = kAlignBottom | kAlignRight;
    UnknownA0->WidgetAlignment = kAlignBottom | kAlignLeft;
    UnknownA4->WidgetAlignment = kAlignBottom | kAlignLeft;
    UnknownA0->unknownSlot9(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
    UnknownA4->unknownSlot9(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
    static_cast<cFE3DWSingleLineText*>(UnknownA0->Entry)->setShadow(0);
    static_cast<cFE3DWSingleLineText*>(UnknownA0->Entry)->setTextScale(scale);
    static_cast<cFE3DWSingleLineText*>(UnknownA4->Entry)->setShadow(0);
    static_cast<cFE3DWSingleLineText*>(UnknownA4->Entry)->setTextScale(scale);
    cFE3DWSingleLineText* text = new ("f3DVDPlayTitle", 0)
        cFE3DWSingleLineText(this, UnknownA0, cAppMan::TheAppMan->MenuFont);
    text->setShadow(0);
    text->unknownSlot9(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
    text->setAsciiString("");
    text->setTextScale(scale);
    UnknownA0->setWidget(text);
    text = new ("f3DVDPlayArtist", 0)
        cFE3DWSingleLineText(this, UnknownA4, cAppMan::TheAppMan->MenuFont);
    text->setShadow(0);
    text->unknownSlot9(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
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
    tARGB colour0(1.0f, 0.0f, 0.0f, 0.0f);
    tARGB colour1(1.0f, 0.0f, 0.0f, 0.0f);
    tARGB colour2(1.0f, 0.5f, 0.5f, 0.5f);
    tARGB colour3(1.0f, 0.5f, 0.5f, 0.5f);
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
    list->Alignment = kAlignLeft;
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
    tARGB colour0(1.0f, 0.0f, 0.0f, 0.0f);
    tARGB colour1(1.0f, 0.0f, 0.0f, 0.0f);
    tARGB colour2(1.0f, 0.5f, 0.5f, 0.5f);
    tARGB colour3(1.0f, 0.5f, 0.5f, 0.5f);
    float spacing = kFrontEndListSpacing; // read before the list is made, as retail does
    cFE3DWList* list = new ("f3DVDcharLst", 0) cFE3DWList(this, 0, 2, 0, 0, 1);
    list->Spacing = spacing;
    int texts[] = { kDVDDemoSledStorm, kDVDDemoNBAStreet };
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
    list->Alignment = kAlignLeft;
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
                case kDVDStep_ShowMenu:
                    if (finishPictureLoad(cAppMan::TheAppMan->Pictures)) {
                        UnknownA8 = kDVDStep_None;
                        setFocusedWidget(Menu);
                    }
                    func_002994C8(kFEDVDContent);
                    Unknown80[0]->setVisible(1);
                    Unknown80[1]->setVisible(1);
                    Unknown80[2]->setVisible(1);
                    Unknown80[3]->setVisible(1);
                    break;
                case kDVDStep_LeaveMenu:
                    if (static_cast<cFE3DMenu*>(Menu)->Selected->ID == kDVDEntry_Voices) {
                        UnknownA8 = kDVDStep_ShowRiders;
                        Unknown94 = static_cast<cFE3DWidget*>(Unknown68->List.getByIndex(0));
                        loadDVDPictures(cAppMan::TheAppMan->Pictures, 3, 1);
                        func_00262548(&cAppMan::TheAppMan->FE3D->Unknown70);
                    } else if (static_cast<cFE3DMenu*>(Menu)->Selected->ID == kDVDEntry_Jukebox) {
                        UnknownA8 = kDVDStep_ShowJukebox;
                        Unknown94 = static_cast<cFE3DWidget*>(
                            static_cast<cFE3DMenu*>(Unknown70->List.getByIndex(0))->List.getByIndex(0));
                        func_00262588(&cAppMan::TheAppMan->FE3D->Unknown70);
                        static_cast<cFE3DWidget*>(
                            static_cast<cFE3DMenu*>(Unknown70->List.getByIndex(1))->List.getByIndex(0))->setActive(1);
                        static_cast<cFE3DWidget*>(
                            static_cast<cFE3DMenu*>(Unknown70->List.getByIndex(1))->List.getByIndex(0))->TweenReversed =
                            0;
                    } else if (static_cast<cFE3DMenu*>(Menu)->Selected->ID == kDVDEntry_Demos) {
                        UnknownA8 = kDVDStep_ShowDemos;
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
                case kDVDStep_ShowRiders:
                    if (finishPictureLoad(cAppMan::TheAppMan->Pictures)) {
                        UnknownA8 = kDVDStep_None;
                        Unknown94 = 0;
                        setFocusedWidget(Unknown68);
                        func_002994C8(kFEDVDVoices);
                        Unknown60->setActive(1);
                        Unknown60->TweenReversed = 0;
                    }
                    break;
                case kDVDStep_ShowJukebox:
                    if (finishPictureLoad(cAppMan::TheAppMan->Pictures)) {
                        UnknownA8 = kDVDStep_None;
                        Unknown94 = 0;
                        setFocusedWidget(Unknown70);
                        UnknownA0->setVisible(1);
                        UnknownA4->setVisible(1);
                        cAppMan::TheAppMan->FE3D->Sound->startJukebox();
                        playSong(static_cast<cFE3DMenu*>(Unknown70->Selected)->Selected);
                    }
                    func_002994C8(kFEDVDJukebox);
                    Unknown60->setActive(1);
                    Unknown60->TweenReversed = 0;
                    break;
                case kDVDStep_RidersToMenu:
                case kDVDStep_LeaveJukebox:
                case kDVDStep_LeaveDemos:
                    Unknown94 = static_cast<cFE3DWidget*>(static_cast<cFE3DMenu*>(Menu)->List.getByIndex(0));
                    Unknown94->setActive(1);
                    Unknown94->TweenReversed = 0;
                    func_00299688();
                    if (UnknownA8 != kDVDStep_LeaveDemos) {
                        Unknown60->setActive(1);
                        Unknown60->TweenReversed = 1;
                    }
                    UnknownA8 = kDVDStep_ShowMenu;
                    UnknownA0->setVisible(0);
                    UnknownA4->setVisible(0);
                    break;
                case kDVDStep_LeaveRiders:
                    UnknownA8 = kDVDStep_ShowVideos;
                    Unknown94 = static_cast<cFE3DWidget*>(Unknown6C->List.getByIndex(0));
                    Unknown94->setActive(1);
                    Unknown94->TweenReversed = 0;
                    Unknown64->setVisible(1);
                    func_00299688();
                    Unknown60->setActive(1);
                    Unknown60->TweenReversed = 1;
                    break;
                case kDVDStep_ShowVideos:
                    UnknownA8 = kDVDStep_None;
                    Unknown94 = 0;
                    setFocusedWidget(Unknown6C);
                    func_002995A8(kDVDRiderNames[Unknown68->Selected->ID]);
                    Unknown60->setActive(1);
                    Unknown60->TweenReversed = 0;
                    break;
                case kDVDStep_LeaveVideos:
                    UnknownA8 = kDVDStep_ShowRiders;
                    Unknown94 = static_cast<cFE3DWidget*>(Unknown68->List.getByIndex(0));
                    Unknown94->setActive(1);
                    Unknown94->TweenReversed = 0;
                    func_00299688();
                    Unknown60->setActive(1);
                    Unknown60->TweenReversed = 1;
                    break;
                case kDVDStep_ShowDemos:
                    UnknownA8 = kDVDStep_None;
                    Unknown94 = 0;
                    setFocusedWidget(Unknown74);
                    func_002994C8(kFEDVDDemos);
                    break;
                }
            } else {
                cFE3DWidget* last = Unknown94;
                Unknown94 = static_cast<cFE3DWidget*>(last->Next);
                Unknown94->setActive(1);
                Unknown94->setTweenReversed(last->isTweenReversed());
                if (UnknownA8 == kDVDStep_ShowJukebox || UnknownA8 == kDVDStep_LeaveJukebox) {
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
        enterDVDContent(&cAppMan::TheAppMan->FE3D->Unknown70);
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
        case RIDER_EDDIE:
            cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_VoiceEddie);
            UnknownAC = 0x71;
            break;
        case RIDER_LUTHER:
            cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_VoiceLuther);
            UnknownAC = 0x72;
            break;
        case RIDER_MAC:
            cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_VoiceMac);
            UnknownAC = 0x73;
            break;
        case RIDER_MOBY:
            cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_VoiceMoby);
            UnknownAC = 0x74;
            break;
        case RIDER_ZOE:
            cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_VoiceZoe);
            UnknownAC = 0x75;
            break;
        case RIDER_ELISE:
            cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_VoiceElise);
            UnknownAC = 0x76;
            break;
        case RIDER_PSYMON:
            cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_VoicePsymon);
            UnknownAC = 0x77;
            break;
        case RIDER_SEEIAH:
            cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_VoiceSeeiah);
            UnknownAC = 0x78;
            break;
        case RIDER_BRODI:
            cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_VoiceBrodi);
            UnknownAC = 0x79;
            break;
        case RIDER_MARISOL:
            cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_VoiceMarisol);
            UnknownAC = 0x7a;
            break;
        }
        skipTween(Unknown78);
        Unknown78->setActive(1);
        static_cast<cFE3DWSingleLineText*>(Unknown60->Entry)->setUnicodeStringByID(kDVDVoiceBy);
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
        case kDVDEntry_Characters:
            cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_DVDCharacters);
            UnknownB0 = 0x6b;
            break;
        case kDVDEntry_Jukebox:
            cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_DVDJukebox);
            UnknownB0 = 0x6f;
            break;
        case kDVDEntry_SSX:
            cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_DVDSSX);
            UnknownB0 = 0x68;
            break;
        case kDVDEntry_Audio:
            cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_DVDAudio);
            UnknownB0 = 0x6e;
            break;
        case kDVDEntry_Music:
            cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_DVDMusic);
            UnknownB0 = 0x6d;
            break;
        case kDVDEntry_Tricks:
            cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_DVDTricks);
            UnknownB0 = 0x6a;
            break;
        case kDVDEntry_Voices:
            cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_DVDVoices);
            UnknownB0 = 0x6c;
            break;
        case kDVDEntry_Tracks:
            cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_DVDTracks);
            UnknownB0 = 0x69;
            break;
        case kDVDEntry_Demos:
            cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_DVDDemos);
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
        static_cast<cFE3DWSingleLineText*>(Unknown60->Entry)->setUnicodeStringByID(kDVDMusicBy);
        static_cast<cFE3DWSingleLineText*>(Unknown60->Widget)->setAsciiString(kDVDSongs[entry->ID].Artist);
        Unknown60->format();
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onSelect__20cFE3DStateDVDContentP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateDVDContent::onSelect(cFE3DWidget* widget)
{
    if (UnknownA8 != kDVDStep_None) {
        return;
    }
    if (FocusedWidget == Menu) {
        switch (widget->ID) {
        case kDVDEntry_Voices:
        case kDVDEntry_Jukebox:
        case kDVDEntry_Demos:
            UnknownA8 = kDVDStep_LeaveMenu;
            Unknown94 = static_cast<cFE3DWidget*>(static_cast<cFE3DMenu*>(FocusedWidget)->List.getByIndex(0));
            Unknown94->TweenReversed = 1;
            Unknown94->setActive(1);
            setFocusedWidget(0);
            func_00299688();
            Unknown7C->TweenReversed = 1;
            Unknown7C->setActive(1);
            cAppMan::TheAppMan->FE3D->Sound->playSound(1);
            break;
        case kDVDEntry_SSX:
        case kDVDEntry_Tricks:
        case kDVDEntry_Tracks:
        case kDVDEntry_Characters:
        case kDVDEntry_Music:
        case kDVDEntry_Audio:
            cFE3DState::onSelect(widget);
            break;
        }
    } else if (FocusedWidget == Unknown68) {
        int id = widget->ID;
        UnknownA8 = kDVDStep_LeaveRiders;
        Unknown94 = static_cast<cFE3DWidget*>(static_cast<cFE3DMenu*>(FocusedWidget)->List.getByIndex(0));
        Unknown94->TweenReversed = 1;
        Unknown94->setActive(1);
        setFocusedWidget(0);
        createRiderExtras(id);
        enableButtons(kCommand_PlayVideo | kCommand_Previous);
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
        UnknownA8 = kDVDStep_RidersToMenu;
        Unknown94 = static_cast<cFE3DWidget*>(static_cast<cFE3DMenu*>(FocusedWidget)->List.getByIndex(0));
        Unknown94->TweenReversed = 1;
        Unknown94->setActive(1);
        Unknown78->TweenReversed = 1;
        Unknown78->setActive(1);
        loadDVDPictures(cAppMan::TheAppMan->Pictures, 2, 1);
    } else if (FocusedWidget == Unknown6C) {
        UnknownA8 = kDVDStep_LeaveVideos;
        Unknown94 = static_cast<cFE3DWidget*>(static_cast<cFE3DMenu*>(FocusedWidget)->List.getByIndex(0));
        Unknown94->TweenReversed = 1;
        Unknown94->setActive(1);
        Unknown64->setVisible(0);
        enableButtons(kCommand_Select | kCommand_Previous);
    } else if (FocusedWidget == Unknown70) {
        cAppMan::TheAppMan->FE3D->Sound->endJukebox();
        UnknownA8 = kDVDStep_LeaveJukebox;
        Unknown94 = static_cast<cFE3DWidget*>(static_cast<cFE3DMenu*>(Unknown70->List.getByIndex(0))->List.getByIndex(0));
        Unknown94->TweenReversed = 1;
        Unknown94->setActive(1);
        static_cast<cFE3DWidget*>(
            static_cast<cFE3DMenu*>(Unknown70->List.getByIndex(1))->List.getByIndex(0))->TweenReversed = 1;
        static_cast<cFE3DWidget*>(static_cast<cFE3DMenu*>(Unknown70->List.getByIndex(1))->List.getByIndex(0))->setActive(1);
    } else if (FocusedWidget == Unknown74) {
        UnknownA8 = kDVDStep_LeaveDemos;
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
    if (selection == kModeSelect_SingleEvent) {
        state = scene->createNumPlayers(this);
    } else if (selection == kModeSelect_Practice) {
        state = new ("f3stevsel", 0) cFE3DStateEventSel;
    } else if (selection == kModeSelect_WorldCircuit) {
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
    createScreen(105.0f, kFETitleSelectMode, kCommand_Select | kCommand_Previous | kCommand_Options);
    setMenuKey(static_cast<cFE3DMenu*>(Menu), 1, 0);
    setMenuKey(static_cast<cFE3DMenu*>(Menu), 0, 3);
    setMenuKey(static_cast<cFE3DMenu*>(Menu), 6, 3);
    setMenuKey(static_cast<cFE3DMenu*>(Menu), 2, 1);
    setMenuKey(static_cast<cFE3DMenu*>(Menu), 3, 2);
    setMenuKey(static_cast<cFE3DMenu*>(Menu), 4, 1);
    setMenuKey(static_cast<cFE3DMenu*>(Menu), 5, 1);
    cFE3DMenu* menu = static_cast<cFE3DMenu*>(Menu);
    int ids[] = { kFEModePractice, kFEModeSingleEvent, kFEModeWorldCircuit };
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
    enterModeSelect(&cAppMan::TheAppMan->FE3D->Unknown70);
    cFE3DState::onGainFocus(other);
    if (cAppMan::TheAppMan->FE3D->func_00265AF8()) {
        switch (gGameData.Roster.Mode) {
        case kGameModePracticeFreeride:
        case kGameModeLesson:
            static_cast<cFE3DMenu*>(Menu)->setSelectedByIndex(kModeSelect_Practice);
            break;
        case kGameModePracticeRace:
        case kGameModePracticeShowoff:
        case kGameModePracticeTimedRace:
            static_cast<cFE3DMenu*>(Menu)->setSelectedByIndex(kModeSelect_SingleEvent);
            break;
        case kGameModeCircuitRace:
        case kGameModeCircuitShowoff:
            static_cast<cFE3DMenu*>(Menu)->setSelectedByIndex(kModeSelect_WorldCircuit);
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
    cAppMan::TheAppMan->FE3D->Unknown70.stopTitle();
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onClosedForward__20cFE3DStateModeSelect);
#ifdef SKIP_ASM
void cFE3DStateModeSelect::onClosedForward()
{
    int selection = getUnknown3C(this)->Selected->ID;
    if (selection == 2 || (selection == 1 && !cAppMan::TheAppMan->FE3D->hasTwoPads())) {
        cAppMan::TheAppMan->FE3D->Unknown70.openCharacterSelect();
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
        case kModeSelect_WorldCircuit:
            scene->UnknownF0 = kFEMode_WorldCircuit;
            camera->goToPlace(kFECamPlace_WorldCircuit);
            showWorldCircuitMode(&scene->Unknown70);
            break;
        case kModeSelect_SingleEvent:
            scene->UnknownF0 = kFEMode_SingleEvent;
            camera->goToPlace(kFECamPlace_SingleEvent);
            showSingleEventMode(&scene->Unknown70);
            break;
        case kModeSelect_Practice:
            scene->UnknownF0 = kFEMode_Practice;
            camera->goToPlace(kFECamPlace_Practice);
            showPracticeMode(&scene->Unknown70);
            break;
        }
    } else {
        showSingleEventMode(&scene->Unknown70);
        scene->UnknownF0 = kFEMode_SingleEvent;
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
    case kModeSelect_WorldCircuit:
        setTextByID(HelpText, kFEHelp_WorldCircuit);
        break;
    case kModeSelect_SingleEvent:
        setTextByID(HelpText, kFEHelp_SingleEvent);
        break;
    case kModeSelect_Practice:
        setTextByID(HelpText, kFEHelp_Practice);
        break;
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onSelect__20cFE3DStateModeSelectP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateModeSelect::onSelect(cFE3DWidget* widget)
{
    switch (widget->ID) {
    case kModeSelect_WorldCircuit:
        ForwardFade = 1;
        CameraSkippable = 1;
        break;
    case kModeSelect_Practice:
        ForwardFade = 0;
        break;
    case kModeSelect_SingleEvent:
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
    createMenuScreen(194.0f, kFETitleSelectNumPlayers, kCommand_Select | kCommand_Previous | kCommand_Options);
    cFE3DMenu* menu = static_cast<cFE3DMenu*>(Menu);
    int ids[] = { kFEOnePlayer, kFETwoPlayers };
    for (int i = 0; i < 2; i++) {
        cFE3DWSingleLineText* item = new ("f3wsngltxt", 0)
            cFE3DWSingleLineText(this, menu, cAppMan::TheAppMan->TitleFont);
        item->setTextScale(kMenuTextScale);
        item->setUnicodeStringByID(ids[i]);
        item->setFocusedColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        item->setUnfocusedColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        item->unknownSlot9(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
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
    cAppMan::TheAppMan->FE3D->Camera->goToPlace(kFECamPlace_ModeSelect);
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
    enterNumPlayers(&cAppMan::TheAppMan->FE3D->Unknown70);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onClosedForward__20cFE3DStateNumPlayers);
#ifdef SKIP_ASM
void cFE3DStateNumPlayers::onClosedForward()
{
    cAppMan::TheAppMan->FE3D->Unknown70.openCharacterSelect();
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onSelectionChange__20cFE3DStateNumPlayersP11cFE3DWidgetT1);
#ifdef SKIP_ASM
void cFE3DStateNumPlayers::onSelectionChange(cFE3DWidget* previous, cFE3DWidget* next)
{
    cFE3DState::onSelectionChange(previous, next);
    if (previous) {
        if (next->ID == 0) {
            sayOnePlayerLine(&cAppMan::TheAppMan->FE3D->Unknown70);
        } else {
            sayTwoPlayersLine(&cAppMan::TheAppMan->FE3D->Unknown70);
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
        setTextByID(HelpText, kFEHelp_1Player);
    } else {
        setTextByID(HelpText, kFEHelp_2Player);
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
    case kFEEvent_FreeRide:
        scene->Sound->sayLine(kFELine_FreeRide);
        gGameData.Roster.Mode = kGameModePracticeFreeride;
        scene->UnknownF0 = kFEMode_FreeRide;
        state = scene->createNumPlayers(this);
        break;
    case kFEEvent_TimeChallenge:
        scene->Sound->sayLine(kFELine_TimeChallenge);
        gGameData.Roster.Mode = kGameModePracticeTimedRace;
        scene->UnknownF0 = kFEMode_SingleEvent;
        break;
    case kFEEvent_Race:
        scene->Sound->sayLine(kFELine_Race);
        switch (mode) {
        case kFEMode_Practice:
            break;
        case kFEMode_SingleEvent:
            gGameData.Roster.Mode = kGameModePracticeRace;
            state = new ("f3stdiffsel", 0) cFE3DStateDifficultSel;
            break;
        case kFEMode_WorldCircuit:
            gGameData.Roster.Mode = kGameModeCircuitRace;
            break;
        }
        break;
    case kFEEvent_ShowOff:
        scene->Sound->sayLine(kFELine_ShowOff);
        switch (mode) {
        case kFEMode_Practice:
            break;
        case kFEMode_SingleEvent:
            gGameData.Roster.Mode = kGameModePracticeShowoff;
            break;
        case kFEMode_WorldCircuit:
            gGameData.Roster.Mode = kGameModeCircuitShowoff;
            break;
        }
        break;
    case kFEEvent_TrickTutorial:
        scene->Sound->sayLine(kFELine_TrickTutorial);
        gGameData.Roster.Mode = kGameModeLesson;
        scene->UnknownF0 = kFEMode_TrickTutorial;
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
    int ids[] = { kFEEventTimeChallenge, kFEEventFreeRide, kFEEventRace, kFEEventShowOff, kFEEventTrickTutorial };
    static const int events0[] = { kFEEvent_Race, kFEEvent_ShowOff, kFEEvent_TimeChallenge };
    static const int events1[] = { kFEEvent_FreeRide, kFEEvent_TrickTutorial };
    static const int events2[] = { kFEEvent_Race, kFEEvent_ShowOff };
    const int* events = 0;
    unsigned int count = 0;
    switch (scene->UnknownF0) {
    case kFEMode_SingleEvent:
        events = events0;
        count = 3;
        break;
    case kFEMode_Practice:
        events = events1;
        count = 2;
        break;
    case kFEMode_WorldCircuit:
        events = events2;
        count = 2;
        break;
    }
    if (count == 3) {
        createMenuScreen(224.0f, kFETitleSelectEvent, kCommand_Select | kCommand_Previous | kCommand_Options);
    } else {
        createMenuScreen(194.0f, kFETitleSelectEvent, kCommand_Select | kCommand_Previous | kCommand_Options);
    }
    cFE3DMenu* menu = static_cast<cFE3DMenu*>(Menu);
    for (unsigned int i = 0; i < count; i++) {
        cFE3DWSingleLineText* item = new ("f3wsngltxt", 0)
            cFE3DWSingleLineText(this, menu, cAppMan::TheAppMan->TitleFont);
        item->setTextScale(kMenuTextScale);
        item->setUnicodeStringByID(ids[events[i]]);
        item->setFocusedColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        item->setUnfocusedColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        item->unknownSlot9(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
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
        cAppMan::TheAppMan->FE3D->Camera->goToPlace(kFECamPlace_ModeSelect);
    }
    if (other && other->getStateType() == 1) {
        BackFade = 0;
    }
    enterEventSelect(&cAppMan::TheAppMan->FE3D->Unknown70);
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
        cAppMan::TheAppMan->FE3D->Unknown70.openCharacterSelect();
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
        case kFEEvent_FreeRide:
            sayFreerideLine(&cAppMan::TheAppMan->FE3D->Unknown70);
            break;
        case kFEEvent_Race:
            sayRaceLine(&cAppMan::TheAppMan->FE3D->Unknown70);
            break;
        case kFEEvent_ShowOff:
            sayShowoffLine(&cAppMan::TheAppMan->FE3D->Unknown70);
            break;
        case kFEEvent_TrickTutorial:
            sayLessonLine(&cAppMan::TheAppMan->FE3D->Unknown70);
            break;
        case kFEEvent_TimeChallenge:
            sayTimedRaceLine(&cAppMan::TheAppMan->FE3D->Unknown70);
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
    case kFEEvent_TrickTutorial:
        ForwardFade = 1;
        break;
    case kFEEvent_FreeRide:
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
    case kFEEvent_FreeRide:
        setTextByID(HelpText, kFEHelp_Freeride);
        break;
    case kFEEvent_Race:
        setTextByID(HelpText, kFEHelp_Race);
        break;
    case kFEEvent_ShowOff:
        setTextByID(HelpText, kFEHelp_Showoff);
        break;
    case kFEEvent_TrickTutorial:
        setTextByID(HelpText, kFEHelp_TrickTutorial);
        break;
    case kFEEvent_TimeChallenge:
        setTextByID(HelpText, kFEHelp_TimeChallenge);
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
    createMenuScreen(224.0f, kFETitleSelectDifficulty, kCommand_Select | kCommand_Previous | kCommand_Options);
    cFE3DMenu* menu = static_cast<cFE3DMenu*>(Menu);
    int ids[] = { kFEEasy, kFEMedium, kFEHard };
    for (unsigned int i = 0; i < sizeof(ids) / sizeof(ids[0]); i++) {
        cFE3DWSingleLineText* item = new ("f3wsngltxt", 0)
            cFE3DWSingleLineText(this, menu, cAppMan::TheAppMan->TitleFont);
        item->setTextScale(kMenuTextScale);
        item->setUnicodeStringByID(ids[i]);
        item->setFocusedColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        item->setUnfocusedColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        item->unknownSlot9(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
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
    enterDifficultySelect(&cAppMan::TheAppMan->FE3D->Unknown70);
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
        case kDifficultyEasy:
            cAppMan::TheAppMan->FE3D->Unknown70.sayEasyLine();
            gGameData.Roster.Difficulty = kDifficultyEasy;
            break;
        case kDifficultyMedium:
            cAppMan::TheAppMan->FE3D->Unknown70.sayMediumLine();
            gGameData.Roster.Difficulty = id;
            break;
        case kDifficultyHard:
            cAppMan::TheAppMan->FE3D->Unknown70.sayHardLine();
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
    case kDifficultyEasy:
        setTextByID(HelpText, kFEHelp_Easy);
        break;
    case kDifficultyMedium:
        setTextByID(HelpText, kFEHelp_Medium);
        break;
    case kDifficultyHard:
        setTextByID(HelpText, kFEHelp_Hard);
        break;
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", createNextState__18cFE3DStateVenueSel);
#ifdef SKIP_ASM
cFE3DState* cFE3DStateVenueSel::createNextState()
{
    cFE3D* scene = cAppMan::TheAppMan->FE3D;
    gGameData.Roster.Course = static_cast<tVenue>(kFrontEndVenueOrder[getUnknown3C(this)->Selected->ID]);
    scene->startRace();
    return 0;
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", enableUnlockedVenues__18cFE3DStateVenueSel);
#ifdef SKIP_ASM
void cFE3DStateVenueSel::enableUnlockedVenues()
{
    for (int i = 0; i < 10; i++) {
        int unlocked = gGameData.isCourseOpen(gGameData.getRoster()->Mode, kFrontEndVenueOrder[i]);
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
    createScreen(105.0f, kFETitleSelectVenue, kCommand_Select | kCommand_Previous | kCommand_Options);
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
        tVenueRecord* record = &gVenueRecords[kFrontEndVenueOrder[i]];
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
    enterVenueSelect(&cAppMan::TheAppMan->FE3D->Unknown70);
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
    if (cAppMan::TheAppMan->FE3D->UnknownF0 == kFEMode_FreeRide) {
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
    int track = kFrontEndVenueOrder[widget->ID];
    if (widget->Enabled) {
        setTextByID(HelpText, gGameData.getVenueHelpTextId(track));
        return;
    }
    unsigned short text[300];
    if (track == kVenuePipedream) {
        if (gGameData.isCourseOpen(kGameModePracticeFreeride, kVenuePipedream)) {
            copyText(text, LOCALE_getstr(getTextTable(), kFEHelp_PipeDreamUnlocked));
        } else {
            copyText(text, LOCALE_getstr(getTextTable(), gGameData.getLockedVenueTextId(kVenuePipedream)));
        }
    } else if (track == kVenueUntracked) {
        if (gGameData.isCourseOpen(kGameModePracticeFreeride, kVenueUntracked)) {
            copyText(text, LOCALE_getstr(getTextTable(), kFEHelp_UntrackedUnlocked));
        } else {
            copyText(text, LOCALE_getstr(getTextTable(), gGameData.getLockedVenueTextId(kVenueUntracked)));
        }
    } else {
        switch (gGameData.Roster.Mode) {
        case kGameModePracticeFreeride:
        case kGameModePracticeTimedRace:
            formatText(text, LOCALE_getstr(getTextTable(), gGameData.getLockedVenueTextId(track)),
                          LOCALE_getstr(getTextTable(), kSTRRaceOrShowoff));
            break;
        case kGameModePracticeRace:
        case kGameModeCircuitRace:
            formatText(text, LOCALE_getstr(getTextTable(), gGameData.getLockedVenueTextId(track)),
                          LOCALE_getstr(getTextTable(), kEventRace));
            break;
        case kGameModePracticeShowoff:
        case kGameModeCircuitShowoff:
            formatText(text, LOCALE_getstr(getTextTable(), gGameData.getLockedVenueTextId(track)),
                          LOCALE_getstr(getTextTable(), kEventShowOff));
            break;
        case kGameModePracticeKnockdown:
        case kGameModeLesson:
        case kGameModeDemo:
        case kGameModeTest:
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
    createScreen(300.0f, kFETitleUserName, kCommand_Select | kCommand_Previous | kCommand_Options);
    cFE3DMenu* menu = static_cast<cFE3DMenu*>(Menu);
    cFE3DWSingleLineText* item = new ("f3wsngltxt", 0)
        cFE3DWSingleLineText(this, menu, cAppMan::TheAppMan->TitleFont);
    item->setTextScale(kMenuTextScale);
    item->setUnicodeStringByID(kFEUserName);
    menu->addEntry(item);
    Unknown70 = new ("f3namEntry", 0) cFE3DWNameEntry(this, 0, 14);
    Unknown70->setFocusedColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    Unknown70->setUnfocusedColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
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
        tARGB colour(0.88f, 0.1f, 0.1f, 0.1f);
        icon->setTweenStart(5, reinterpret_cast<const t4Vector&>(colour));
        colour = tARGB(1.0f, 1.0f, 1.0f, 1.0f);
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
    Unknown74->unknownSlot9(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
    Unknown74->DrawLayer = 2;
    Unknown74->setShadow(0);
    Unknown74->setPosition(320.0f, 100.0f, 0.0f, 1.0f);
    group->addToEnd(Unknown74);
    {
        cFE3DIcon* icon = new ("f3nameback1", 0) cFE3DIcon(this, group);
        icon->unknownSlot9(tARGB(0.7f, 0.4781f, 0.4781f, 0.4781f));
        icon->setSize(245.0f, 30.0f, 0.0f, 0.0f);
        icon->func_002B43F0(0x20);
        icon->setPosition(320.0f, 94.0f, 0.0f, 1.0f);
        icon->DrawLayer = 1;
        group->addToEnd(icon);
        icon = new ("f3nameback2", 0) cFE3DIcon(this, group);
        icon->setTexture(0x2C);
        icon->unknownSlot9(tARGB(0.7f, 0.3f, 0.3f, 0.3f));
        icon->setSize(getOverlay(0x2C)->ScaleX, 30.0f, 0.0f, 0.0f);
        icon->func_002B43F0(8);
        icon->setPosition(197.5f, 94.0f, 0.0f, 1.0f);
        icon->DrawLayer = 1;
        group->addToEnd(icon);
        icon = new ("f3nameback3", 0) cFE3DIcon(this, group);
        icon->setTexture(0x2C);
        icon->unknownSlot9(tARGB(0.7f, 0.3f, 0.3f, 0.3f));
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

float kDVDSongTextScale = 0.8f;
float kDVDRiderTextScale = 0.9f;
float kDVDDemoTextScale = 0.9f;
