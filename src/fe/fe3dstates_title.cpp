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
#include "render/picturefiles.h"
#include "main/textids.h"
#include "ui/overlayman_callees.h"
#include "realmem.h"
#include "render/graphicsman.h"
#include "stdio.h"
#include "ui/menudrawing.h"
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
    int selection = getMenu()->Selected->ID;
    cFE3DState* state = 0;
    if (selection == kTitleEntry_StartGame) {
        state = new ("f3stmodesel", 0) cFE3DStateModeSelect;
    } else if (selection == kTitleEntry_DVDContent) {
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
    cFE3DMenu* menu = Menu;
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
    HelpLine = new ("f3TitleHlp", 0) cFE3DWSingleLineText(this, 0, cAppMan::TheAppMan->MenuFont);
    HelpLine->setUnicodeStringByID(kFE_TitleScreen);
    HelpLine->setColour(COLOUR_WHITE);
    HelpLine->setTextScale(0.8f);
    HelpLine->setShadow(1);
    {
        t4Vector size;
        HelpLine->getSize(&size);
        HelpLine->setPosition(38.0f, 410.0f, 0.0f, 1.0f);
    }
    addWidgetToEnd(HelpLine);
    Copyright = new ("f3TitleHlp", 0) cFE3DWSingleLineText(this, 0, cAppMan::TheAppMan->MenuFont);
    Copyright->setUnicodeStringByID(kFECopyright);
    Copyright->setColour(COLOUR_WHITE);
    Copyright->setTextScale(0.8f);
    Copyright->setShadow(1);
    {
        t4Vector size;
        Copyright->getSize(&size);
        Copyright->setPosition(20.0f, 428.0f, 0.0f, 1.0f);
    }
    addWidgetToEnd(Copyright);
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
        cAppMan::TheAppMan->FE3D->Inputs[i]->CheatsAllowed = 1;
    }
    enterTitle(&cAppMan::TheAppMan->FE3D->Stage);
    Menu->setVisible(true);
    HelpLine->setVisible(true);
    Copyright->setVisible(true);
    cFE3DState::onGainFocus(other);
    if (cAppMan::TheAppMan->FE3D->goesToRiderSetup()) {
        Menu->setSelectedByIndex(0);
        finishClosing();
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onLoseFocus__15cFE3DStateTitleP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateTitle::onLoseFocus(cFE3DState* other)
{
    for (int i = 0; i < 2; i++) {
        cAppMan::TheAppMan->FE3D->Inputs[i]->CheatsAllowed = 0;
    }
    RootGroup->setVisible(false);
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
    RootGroup->setVisible(false);
    if (getMenu()->Selected->ID == kTitleEntry_StartGame) {
        cAppMan::TheAppMan->FE3D->Stage.leaveTitle();
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onSelect__15cFE3DStateTitleP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateTitle::onSelect(cFE3DWidget* widget)
{
    int fade = kFade_None;
    if (widget) {
        fade = widget->ID == kTitleEntry_DVDContent ? kFade_Out : kFade_None;
    }
    ForwardFade = fade;
    cFE3DState::onSelect(widget);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", formatWidgets__15cFE3DStateTitle);
#ifdef SKIP_ASM
void cFE3DStateTitle::formatWidgets()
{
    HelpLine->format();
    Copyright->format();
    Menu->format();
    Buttons->format();
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", createNextState__20cFE3DStateDVDContent);
#ifdef SKIP_ASM
// Every screen after this one is a film.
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
    } else if (FocusedWidget == RiderExtras) {
        char name[256];
        tRiderRecord* rider = &gRiderRecords[RiderList->Selected->ID];
        sprintf(name, "data/video/cv_%s.mpc", rider->Prefix);
        state->setFileName(name);
    } else if (FocusedWidget == DemoList) {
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
// Descriptive name: gives a line its colours and its way in from the side, and adds it to a list.
#define ADD_SLIDING_LINE(list, item, focused, unfocused, disabledFocused, disabled, duration)       \
    item->setFocusedColour(focused);                                                                \
    item->setUnfocusedColour(unfocused);                                                            \
    item->setDisabledFocusedColour(disabledFocused);                                                \
    item->setDisabledColour(disabled);                                                              \
    item->setTween(kTween_Offset, t4Vector(740.0f, 0.0f, 0.0f, 0.0f), duration, kTweenRepeat_Once); \
    item->setActive(0);                                                                             \
    item->setEnabled(1);                                                                            \
    list->addEntry(item)

// Does not match yet, see doc/problematic_functions.md
void cFE3DStateDVDContent::onCreateScreen()
{
    OptionsAllowed = 0;
    // The background fades in.
    {
        cFE3DIcon* icon = new ("f3dDVDBkgrnd", 0) cFE3DIcon(this, 0);
        icon->setSize(640.0f, 480.0f, 0.0f, 0.0f);
        icon->setPosition(0.0f, 0.0f, 0.0f, 1.0f);
        icon->setTexture(kFEPicture_DVDBackground);
        icon->setColour(COLOUR_WHITE);
        tARGB colour(0.0f, 1.0f, 1.0f, 1.0f);
        icon->setTweenStart(kTween_Colour, reinterpret_cast<const t4Vector&>(colour));
        colour = COLOUR_WHITE;
        icon->setTween(kTween_Colour, reinterpret_cast<const t4Vector&>(colour), kFrontEndTweenFrames, kTweenRepeat_Loop);
        addWidgetToEnd(icon);
    }
    // The buttons, in white and without shadows; the one for videos comes with the videos.
    createButtons(kCommand_Select | kCommand_PlayVideo | kCommand_Previous, 0);
    Buttons->DrawLayer = 2;
    cFE3DWEntry* entry = static_cast<cFE3DWEntry*>(getButton(kCommand_Select));
    entry->Entry->setColour(COLOUR_WHITE);
    static_cast<cFE3DWSingleLineText*>(entry->Entry)->setShadow(0);
    entry = static_cast<cFE3DWEntry*>(getButton(kCommand_PlayVideo));
    entry->Entry->setColour(COLOUR_WHITE);
    static_cast<cFE3DWSingleLineText*>(entry->Entry)->setShadow(0);
    entry = static_cast<cFE3DWEntry*>(getButton(kCommand_Previous));
    entry->Entry->setColour(COLOUR_WHITE);
    static_cast<cFE3DWSingleLineText*>(entry->Entry)->setShadow(0);
    enableButtons(kCommand_Select | kCommand_Previous);
    {
        t4Vector position(Buttons->Position.Vector.X, 425.0f, 0.0f, 0.0f);
        Buttons->setPosition(position);
    }
    addWidgetToEnd(Buttons);
    // The logo.
    {
        cFE3DIcon* icon = new ("f3DVDssxlogo", 0) cFE3DIcon(this, 0);
        icon->DrawLayer = 3;
        icon->setTexture(kFEPicture_DVDLogo);
        icon->setColour(COLOUR_WHITE);
        icon->setSize(145.0f, 85.0f, 0.0f, 0.0f);
        icon->setPosition(15.0f, 10.0f, 0.0f, 1.0f);
        addWidgetToEnd(icon);
    }
    // The title, with a faint copy of itself to its right. They come in from the right.
    Title = new ("f3DVDTitle", 0) cFE3DWTextEntry(this, 0, cAppMan::TheAppMan->MenuFont);
    TitleShadow = new ("f3DVDTitleShadow", 0) cFE3DWTextEntry(this, 0, cAppMan::TheAppMan->TitleFont);
    static_cast<cFE3DWSingleLineText*>(Title->Entry)->setUnicodeStringByID(kFEDVDJukebox);
    static_cast<cFE3DWSingleLineText*>(Title->Entry)->setTextScale(kTitleTextScale);
    Title->setColour(COLOUR_WHITE);
    static_cast<cFE3DWSingleLineText*>(Title->Entry)->setShadow(0);
    Title->EntryAlignment = kAlignTop | kAlignRight;
    static_cast<cFE3DWSingleLineText*>(TitleShadow->Entry)->setUnicodeStringByID(kFEDVDJukebox);
    static_cast<cFE3DWSingleLineText*>(TitleShadow->Entry)->setTextScale(kTitleTextScale);
    TitleShadow->setColour(tARGB(0.2f, 1.0f, 1.0f, 1.0f));
    TitleShadow->EntryAlignment = kAlignTop | kAlignRight;
    static_cast<cFE3DWSingleLineText*>(TitleShadow->Entry)->setShadow(0);
    {
        t4Vector target(-640.0f, 0.0f, 0.0f, 0.0f);
        Title->setTween(kTween_Offset, target, 35, kTweenRepeat_Once);
        TitleShadow->setTween(kTween_Offset, target, 35, kTweenRepeat_Once);
        t4Vector size;
        Title->getSize(&size);
        Title->setPosition(1250.0f - size.Vector.X, 20.0f, 0.0f, 1.0f);
        TitleShadow->getSize(&size);
        TitleShadow->setPosition(1250.0f - size.Vector.X + 20.0f, 20.0f, 0.0f, 1.0f);
    }
    addWidgetToEnd(Title);
    addWidgetToEnd(TitleShadow);
    // Four pictures that grow and shrink, the odd ones against the even ones.
    {
        int pictures[] = {
            kFEPicture_DVDPulsing0, kFEPicture_DVDPulsing1, kFEPicture_DVDPulsing2, kFEPicture_DVDPulsing3,
        };
        for (int i = 0; i < 4; i++) {
            cFE3DIcon* icon = new ("f3DVDpulsICN", 0) cFE3DIcon(this, 0);
            icon->setTexture(pictures[i]);
            icon->setPictureFlags(PICTURE_CENTRED_X | PICTURE_CENTRED_Y);
            icon->DrawLayer = 2;
            float width = getOverlayPicture(pictures[i])->Width;
            float height = getOverlayPicture(pictures[i])->Height;
            t4Vector small(width * 0.5f, height * 0.5f, 0.0f, 0.0f);
            t4Vector big(width, height, 0.0f, 0.0f);
            if (i & 1) {
                icon->setTweenStart(kTween_Size, small);
                icon->setTween(kTween_Size, big, 120, kTweenRepeat_BackAndForth);
                icon->setSize(small);
            } else {
                icon->setTweenStart(kTween_Size, big);
                icon->setTween(kTween_Size, small, 120, kTweenRepeat_BackAndForth);
                icon->setSize(big);
            }
            icon->setActive(1);
            icon->setPosition(i * width * 0.7f + 80.0f, 425.0f - i % 2 * 0.3f * height, 0.0f, 1.0f);
            PulsingPictures[i] = icon;
            addWidgetToEnd(icon);
        }
    }
    // The menu.
    tARGB focused(1.0f, 0.0f, 0.0f, 0.0f);
    tARGB unfocused(1.0f, 0.0f, 0.0f, 0.0f);
    tARGB disabledFocused(1.0f, 0.5f, 0.5f, 0.5f);
    tARGB disabled(1.0f, 0.5f, 0.5f, 0.5f);
    createMenuList(0);
    float spacing = kFrontEndListSpacing;
    cFE3DWList* list = static_cast<cFE3DWList*>(Menu);
    {
        int ids[] = {
            kFEDVDSSX, kFEDVDTricks, kFEDVDTracks, kFEDVDCharacters, kFEDVDVoices, kFEDVDMusic, kFEDVDAudio,
            kFEDVDJukebox, kFEDVDDemos,
        };
        for (int i = 0; i <= kDVDEntry_Demos; i++) {
            cFE3DWSingleLineText* item = new ("f3snglLnTxt_DVDMnu", 0)
                cFE3DWSingleLineText(this, list, cAppMan::TheAppMan->MenuFont);
            item->ID = i;
            item->setUnicodeStringByID(ids[i]);
            item->setTextScale(0.9f);
            item->setShadow(0);
            ADD_SLIDING_LINE(list, item, focused, unfocused, disabledFocused, disabled, 40);
        }
        list->DrawLayer = 2;
        list->Style = kListStyle_Plain;
        list->FlipInput = 0;
        list->Alignment = kAlignLeft;
        list->setPosition(-640.0f, 132.0f, 0.0f, 1.0f);
        list->setSound(kMenuSound_Select, kFESound_None);
        list->setSound(kMenuSound_Circle, kFESound_None);
        list->setSound(kMenuSound_Square, kFESound_None);
        list->Spacing = spacing;
        list->format();
        addWidgetToEnd(list);
    }
    // The picture beside the menu, and the one beside the riders. Both fade in.
    MenuPicture = new ("f3DVDcharICN", 0) cFE3DIcon(this, 0);
    MenuPicture->setTexture(kFEPicture_DVDElise);
    MenuPicture->DrawLayer = 2;
    MenuPicture->setSize(262.0f, 224.0f, 0.0f, 0.0f);
    MenuPicture->setPosition(355.0f, 124.0f, 0.0f, 1.0f);
    {
        tARGB from(0.0f, 1.0f, 1.0f, 1.0f);
        tARGB to(1.0f, 1.0f, 1.0f, 1.0f);
        MenuPicture->setTweenStart(kTween_Colour, reinterpret_cast<const t4Vector&>(from));
        MenuPicture->setTween(kTween_Colour, reinterpret_cast<const t4Vector&>(to), 15, kTweenRepeat_Once);
    }
    MenuPicture->setActive(0);
    MenuPicture->setVisible(false);
    addWidgetToEnd(MenuPicture);
    RiderPicture = new ("f3DVDcharICN", 0) cFE3DIcon(this, 0);
    RiderPicture->setTexture(kFEPicture_DVDElise);
    RiderPicture->DrawLayer = 2;
    RiderPicture->setSize(297.0f, 283.0f, 0.0f, 0.0f);
    RiderPicture->setPosition(349.0f, 133.0f, 0.0f, 1.0f);
    {
        tARGB from(0.0f, 1.0f, 1.0f, 1.0f);
        tARGB to(1.0f, 1.0f, 1.0f, 1.0f);
        RiderPicture->setTweenStart(kTween_Colour, reinterpret_cast<const t4Vector&>(from));
        RiderPicture->setTween(kTween_Colour, reinterpret_cast<const t4Vector&>(to), 15, kTweenRepeat_Once);
    }
    RiderPicture->setActive(0);
    RiderPicture->setVisible(false);
    addWidgetToEnd(RiderPicture);
    // The mark beside the selected line: five arrows that go from red to white one after the other.
    Marker = new ("f3sldrGRPDVD", 0) cFE3DWGroup(this, 0);
    {
        float width = getOverlayPicture(kFEPicture_DVDArrow)->Width;
        float height = getOverlayPicture(kFEPicture_DVDArrow)->Height;
        tARGB from(1.0f, 1.0f, 0.0f, 0.0f);
        tARGB to(1.0f, 1.0f, 1.0f, 1.0f);
        for (int i = 0; i < 5; i++) {
            cFE3DIcon* icon = new ("f3arrwSldrDVD", 0) cFE3DIcon(this, Marker);
            icon->setTexture(kFEPicture_DVDArrow);
            icon->setPosition(i * width * 0.8f, 0.0f, 0.0f, 1.0f);
            icon->setSize(width, height, 0.0f, 0.0f);
            icon->setTweenStart(kTween_Colour, reinterpret_cast<const t4Vector&>(from));
            icon->setTween(kTween_Colour, reinterpret_cast<const t4Vector&>(to), 60, kTweenRepeat_Loop);
            icon->resetActivity();
            // Each a fifth of the way behind the one before.
            icon->TweenTime = 60 - static_cast<int>(i / 5.0f * 60.0f);
            icon->setActive(1);
            icon->setPictureFlags(PICTURE_CENTRED_Y);
            Marker->addToEnd(icon);
        }
    }
    Marker->setActive(1);
    Marker->DrawLayer = 3;
    addWidgetToEnd(Marker);
    {
        float width = getOverlayPicture(kFEPicture_DVDArrow)->Width;
        float height = getOverlayPicture(kFEPicture_DVDArrow)->Height;
        tARGB from(1.0f, 1.0f, 0.0f, 0.0f);
        tARGB to(1.0f, 1.0f, 1.0f, 1.0f);
        // The jukebox has one arrow of its own.
        JukeboxArrow = new ("f3JukearrwDVD", 0) cFE3DIcon(this, 0);
        JukeboxArrow->setTexture(kFEPicture_DVDArrow);
        JukeboxArrow->setSize(width, height, 0.0f, 0.0f);
        JukeboxArrow->setTweenStart(kTween_Colour, reinterpret_cast<const t4Vector&>(from));
        JukeboxArrow->setTween(kTween_Colour, reinterpret_cast<const t4Vector&>(to), 35, kTweenRepeat_BackAndForth);
        JukeboxArrow->resetActivity();
        JukeboxArrow->setActive(1);
        JukeboxArrow->setPictureFlags(PICTURE_FROM_RIGHT | PICTURE_CENTRED_Y);
        JukeboxArrow->DrawLayer = 4;
        addWidgetToEnd(JukeboxArrow);
    }
    {
        float width = getOverlayPicture(kFEPicture_DVDPlaying)->Width;
        float height = getOverlayPicture(kFEPicture_DVDPlaying)->Height;
        // The mark beside the song that plays.
        PlayingIcon = new ("f3JukeplayDVD", 0) cFE3DIcon(this, 0);
        PlayingIcon->setTexture(kFEPicture_DVDPlaying);
        PlayingIcon->setSize(width, height, 0.0f, 0.0f);
        PlayingIcon->setColour(COLOUR_WHITE);
        PlayingIcon->setActive(1);
        PlayingIcon->setPictureFlags(PICTURE_MIRRORED | PICTURE_FROM_RIGHT | PICTURE_CENTRED_Y);
        PlayingIcon->DrawLayer = 3;
        addWidgetToEnd(PlayingIcon);
    }
    // The line at the bottom: a label and a name, both filled in later.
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
        voice->setColour(tARGB(1.0f, 1.0f, 0.5333f, 0.0f));
        voice->setWidget(text);
        voice->EntryAlignment = kAlignLeft;
        voice->WidgetAlignment = kAlignLeft;
        voice->setPosition(-620.0f, 440.0f, 0.0f, 1.0f);
        voice->setTween(kTween_Offset, t4Vector(640.0f, 0.0f, 0.0f, 0.0f), 40, kTweenRepeat_Once);
        voice->setActive(0);
        voice->DrawLayer = 3;
        Credit = voice;
        addWidgetToEnd(voice);
    }
    createJukebox();
    createRiderList();
    createDemoList();
    // The name of the rider's voice, above their videos.
    TalentName = new ("f3DVDTalentName", 0) cFE3DWSingleLineText(this, 0, cAppMan::TheAppMan->TitleFont);
    TalentName->setPosition(90.0f, 94.0f, 0.0f, 1.0f);
    TalentName->setTextScale(0.9f);
    TalentName->DrawLayer = 2;
    TalentName->setAsciiString("TEST");
    TalentName->setVisible(false);
    addWidgetToEnd(TalentName);
    // The menu's lines come in one after the other (onUpdate).
    Step = kDVDStep_ShowMenu;
    MovingEntry = static_cast<cFE3DWidget*>(Menu->List.getByIndex(0));
    MovingEntry->setActive(1);
    MovingEntry->TweenReversed = 0;
    Menu->format();
    setFocusedWidget(0);
    Marker->setVisible(false);
    BackFade = kFade_Out;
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
    if (RiderExtras) {
        RiderExtras->destroyListNode();
    } else {
        RiderExtras = new ("f3DVDOnecharLst", 0) cFE3DWList(this, 0, kListStyle_Single, kMenu_Horizontal, kAlignCentre, 1);
        RiderExtras->DrawLayer = 2;
    }
    cFE3DWList* list = RiderExtras;
    list->setSound(kMenuSound_Move, kFESound_None);
    RiderExtras->setSound(kMenuSound_Refused, kFESound_None);
    RiderExtras->setSound(kMenuSound_CircleRefused, kFESound_None);
    RiderExtras->setSound(kMenuSound_Select, kFESound_None);
    RiderExtras->setSound(kMenuSound_Circle, kFESound_None);
    RiderExtras->setSound(kMenuSound_Square, kFESound_None);
    list->setPosition(0.0f, 0.0f, 0.0f, 1.0f);
    list->setSound(kMenuSound_Circle, kFESound_None);
    list->setSound(kMenuSound_Square, kFESound_None);
    TalentName->setAsciiString(kDVDActorCreditNames[id]);
    int first = 0;
    int last = 0;
    switch (id) {
    PICK_TEXTS_FOR_RIDER(first, last, RIDER_EDDIE, kDVDCharVoiceEddieFirst, kDVDCharVoiceEddieLast);
    PICK_TEXTS_FOR_RIDER(first, last, RIDER_LUTHER, kDVDCharVoiceLutherFirst, kDVDCharVoiceLutherLast);
    PICK_TEXTS_FOR_RIDER(first, last, RIDER_MAC, kDVDCharVoiceMacFirst, kDVDCharVoiceMacLast);
    PICK_TEXTS_FOR_RIDER(first, last, RIDER_MOBY, kDVDCharVoiceMobyFirst, kDVDCharVoiceMobyLast);
    PICK_TEXTS_FOR_RIDER(first, last, RIDER_ZOE, kDVDCharVoiceZoeFirst, kDVDCharVoiceZoeLast);
    PICK_TEXTS_FOR_RIDER(first, last, RIDER_ELISE, kDVDCharVoiceEliseFirst, kDVDCharVoiceEliseLast);
    PICK_TEXTS_FOR_RIDER(first, last, RIDER_PSYMON, kDVDCharVoicePsymonFirst, kDVDCharVoicePsymonLast);
    PICK_TEXTS_FOR_RIDER(first, last, RIDER_SEEIAH, kDVDCharVoiceSeeiahFirst, kDVDCharVoiceSeeiahLast);
    PICK_TEXTS_FOR_RIDER(first, last, RIDER_BRODI, kDVDCharVoiceBrodiFirst, kDVDCharVoiceBrodiLast);
    PICK_TEXTS_FOR_RIDER(first, last, RIDER_MARISOL, kDVDCharVoiceMarisolFirst, kDVDCharVoiceMarisolLast);
    }
    tARGB colour(1.0f, 0.0f, 0.0f, 0.0f);
    t4Vector position(90.0f, 130.0f, 0.0f, 0.0f);
    int afterHeading = -1; // -1 for the first line
    for (int i = first; i <= last; i++) {
        const unsigned short* text = LOCALE_getstr(cAppMan::TheAppMan->TextTable, i);
        cFE3DWSingleLineText* line;
        float scale;
        bool shadow;
        if (*text == kHeadingMark[0]) {
            line = new ("f3DVDtxt", 0)
                cFE3DWBufferedSingleLineText(this, list, cAppMan::TheAppMan->TitleFont);
            line->setUnicodeString(text + 1);
            if (afterHeading == 0) {
                position.Vector.Y += 25.0f;
            } else if (afterHeading == 1) {
                position.Vector.Y += 20.0f;
            }
            afterHeading = 1;
            colour = COLOUR_WHITE;
            scale = 0.6f;
            shadow = true;
        } else {
            line = new ("f3DVDtxt", 0) cFE3DWSingleLineText(this, list, cAppMan::TheAppMan->MenuFont);
            line->setUnicodeStringByID(i);
            if (afterHeading == 1) {
                position.Vector.Y += 20.0f;
            } else if (afterHeading == 0) {
                position.Vector.Y += 15.0f;
            }
            afterHeading = 0;
            colour = COLOUR_BLACK;
            scale = 0.7f;
            shadow = false;
        }
        line->setShadow(shadow);
        line->setUnfocusedColour(colour);
        line->setPosition(position);
        line->setTextScale(scale);
        line->setStatic(1);
        list->addEntry(line);
    }
    // The only entry that can be chosen, an invisible one: it stands for the film of the rider.
    cFE3DIcon* icon = new ("f3DVDicon", 0) cFE3DIcon(this, list);
    icon->Texture = kFEPicture_Plain;
    icon->setFocusedColour(tARGB(0.0f, 0.0f, 0.0f, 0.0f));
    icon->setUnfocusedColour(tARGB(0.0f, 0.0f, 0.0f, 0.0f));
    icon->setSize(10.0f, 10.0f, 0.0f, 0.0f);
    icon->setPosition(100.0f, 400.0f, 0.0f, 1.0f);
    icon->ID = id;
    list->addEntry(icon);
    list->Alignment = kAlignTop | kAlignLeft;
    list->Style = kListStyle_Plain;
    list->Orientation = kMenu_Vertical;
    list->ManualLayout = 1;
    list->FlipInput = 0;
    list->format();
    list->setPosition(-640.0f, 0.0f, 0.0f, 1.0f);
    addWidgetToEnd(list);
    cFE3DWidget* widget = static_cast<cFE3DWidget*>(RiderExtras->List.getByIndex(0));
    t4Vector target(640.0f, 0.0f, 0.0f, 0.0f);
    while (widget && !widget->isSentinel()) {
        widget->setTween(kTween_Offset, target, 15, kTweenRepeat_Once);
        widget->setActive(0);
        widget = static_cast<cFE3DWidget*>(widget->Next);
    }
}
#endif

#define NUM_DVD_SONGS 21
tFE3DStateDVDText kDVDSongs[NUM_DVD_SONGS] = {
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
void cFE3DStateDVDContent::createJukebox()
{
    tARGB focused(1.0f, 0.0f, 0.0f, 0.0f);
    tARGB unfocused(1.0f, 0.0f, 0.0f, 0.0f);
    tARGB disabledFocused(1.0f, 0.5f, 0.5f, 0.5f);
    tARGB disabled(1.0f, 0.5f, 0.5f, 0.5f);
    float spacing = kFrontEndListSpacing;
    cFE3DWList* columns = new ("f3DVDjukeLst", 0) cFE3DWList(this, 0, kListStyle_Single, kMenu_Horizontal, kAlignCentre, 1);
    cFE3DWList* left = new ("f3DVDLeftJukeLst", 0) cFE3DWList(this, 0, kListStyle_Single, kMenu_Horizontal, kAlignCentre, 1);
    cFE3DWList* right = new ("f3DVDRightJukeLst", 0) cFE3DWList(this, 0, kListStyle_Single, kMenu_Horizontal, kAlignCentre, 1);
    left->Spacing = spacing;
    right->Spacing = spacing;
    columns->addEntry(left);
    columns->addEntry(right);
    for (int i = 0; i < NUM_DVD_SONGS; i++) {
        cFE3DWSingleLineText* item;
        if (i < NUM_DVD_SONGS / 2 + 1) { // the left column has one more
            item = new ("f3dtxtTRACK", 0)
                cFE3DWSingleLineText(this, left, cAppMan::TheAppMan->MenuFont);
            item->setTween(kTween_Offset, t4Vector(640.0f, 0.0f, 0.0f, 0.0f), 30, kTweenRepeat_Once);
            item->setActive(0);
            item->setEnabled(1);
            left->addEntry(item);
        } else {
            item = new ("f3dtxtTRACK", 0)
                cFE3DWSingleLineText(this, right, cAppMan::TheAppMan->MenuFont);
            item->setTween(kTween_Offset, t4Vector(-640.0f, 0.0f, 0.0f, 0.0f), 30, kTweenRepeat_Once);
            item->setActive(0);
            item->setEnabled(1);
            right->addEntry(item);
        }
        item->ID = i;
        item->setAsciiString(kDVDSongs[i].Title);
        item->setFocusedColour(focused);
        item->setUnfocusedColour(unfocused);
        item->setDisabledColour(disabled);
        item->setDisabledFocusedColour(disabledFocused);
        item->setColour(unfocused);
        item->setTextScale(kDVDSongTextScale);
        item->setShadow(0);
    }
    // The columns wait outside the screen, one on each side, until they are moved in.
    left->setPosition(-600.0f, 0.0f, 0.0f, 1.0f);
    right->setPosition(1020.0f, 0.0f, 0.0f, 1.0f);
    left->Alignment = kAlignTop | kAlignLeft;
    left->Style = kListStyle_Plain;
    left->Orientation = kMenu_Vertical;
    left->FlipInput = 0;
    left->Wrap = 1;
    right->Alignment = kAlignTop | kAlignLeft;
    right->Style = kListStyle_Plain;
    right->Orientation = kMenu_Vertical;
    right->FlipInput = 0;
    right->Wrap = 1;
    columns->Alignment = kAlignTop | kAlignLeft;
    columns->Style = kListStyle_Plain;
    columns->FlipInput = 0;
    columns->Orientation = kMenu_Horizontal;
    columns->Wrap = 1;
    columns->DrawLayer = 2;
    columns->setPosition(0.0f, 160.0f, 0.0f, 1.0f);
    columns->ManualLayout = 1;
    left->setSound(kMenuSound_Circle, kFESound_None);
    left->setSound(kMenuSound_Square, kFESound_None);
    right->setSound(kMenuSound_Circle, kFESound_None);
    right->setSound(kMenuSound_Square, kFESound_None);
    columns->setSound(kMenuSound_Circle, kFESound_None);
    columns->setSound(kMenuSound_Square, kFESound_None);
    columns->format();
    Jukebox = columns;
    addWidgetToEnd(columns);
    // The title and the artist of the song that plays.
    // Declared before they are set: no other order matches.
    float y;
    float x;
    float scale;
    x = 250.0f;
    y = 115.0f;
    scale = 0.9f;
    SongTitle = new ("f3DVDcurPlayTitle", 0) cFE3DWTextEntry(this, 0, cAppMan::TheAppMan->MenuFont);
    SongArtist = new ("f3DVDcurPlayArtist", 0) cFE3DWTextEntry(this, 0, cAppMan::TheAppMan->MenuFont);
    static_cast<cFE3DWSingleLineText*>(SongTitle->Entry)->setUnicodeStringByID(kDVDCurrentPlaying);
    static_cast<cFE3DWSingleLineText*>(SongArtist->Entry)->setUnicodeStringByID(kDVDArtist);
    SongTitle->EntryAlignment = kAlignBottom | kAlignRight;
    SongArtist->EntryAlignment = kAlignBottom | kAlignRight;
    SongTitle->WidgetAlignment = kAlignBottom | kAlignLeft;
    SongArtist->WidgetAlignment = kAlignBottom | kAlignLeft;
    SongTitle->setColour(COLOUR_BLACK);
    SongArtist->setColour(COLOUR_BLACK);
    static_cast<cFE3DWSingleLineText*>(SongTitle->Entry)->setShadow(0);
    static_cast<cFE3DWSingleLineText*>(SongTitle->Entry)->setTextScale(scale);
    static_cast<cFE3DWSingleLineText*>(SongArtist->Entry)->setShadow(0);
    static_cast<cFE3DWSingleLineText*>(SongArtist->Entry)->setTextScale(scale);
    cFE3DWSingleLineText* text = new ("f3DVDPlayTitle", 0)
        cFE3DWSingleLineText(this, SongTitle, cAppMan::TheAppMan->MenuFont);
    text->setShadow(0);
    text->setColour(COLOUR_BLACK);
    text->setAsciiString("");
    text->setTextScale(scale);
    SongTitle->setWidget(text);
    text = new ("f3DVDPlayArtist", 0)
        cFE3DWSingleLineText(this, SongArtist, cAppMan::TheAppMan->MenuFont);
    text->setShadow(0);
    text->setColour(COLOUR_BLACK);
    text->setAsciiString("");
    text->setTextScale(scale);
    SongArtist->setWidget(text);
    SongTitle->setPosition(x, y, 0.0f, 1.0f);
    SongArtist->setPosition(x, y + 30.0f, 0.0f, 1.0f);
    SongTitle->format();
    SongArtist->format();
    SongTitle->setVisible(false);
    SongArtist->setVisible(false);
    addWidgetToEnd(SongTitle);
    addWidgetToEnd(SongArtist);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", createRiderList__20cFE3DStateDVDContent);
#ifdef SKIP_ASM
void cFE3DStateDVDContent::createRiderList()
{
    tARGB focused(1.0f, 0.0f, 0.0f, 0.0f);
    tARGB unfocused(1.0f, 0.0f, 0.0f, 0.0f);
    tARGB disabledFocused(1.0f, 0.5f, 0.5f, 0.5f);
    tARGB disabled(1.0f, 0.5f, 0.5f, 0.5f);
    float spacing = kFrontEndListSpacing; // read before the list is made: the match needs it
    cFE3DWList* list = new ("f3DVDcharLst", 0) cFE3DWList(this, 0, kListStyle_Single, kMenu_Horizontal, kAlignCentre, 1);
    list->Spacing = spacing;
    int ids[] = {
        RIDER_EDDIE, RIDER_SEEIAH, RIDER_ELISE, RIDER_ZOE, RIDER_PSYMON, RIDER_LUTHER,
        RIDER_MARISOL, RIDER_BRODI, RIDER_MOBY, RIDER_MAC, RIDER_JP, RIDER_KAORI,
    };
    for (int i = 0; i < RIDER_COUNT; i++) {
        if (kDVDRiderNames[ids[i]]) {
            cFE3DWSingleLineText* item = new ("f3snglLnTxt_DVDMnu", 0)
                cFE3DWSingleLineText(this, list, cAppMan::TheAppMan->MenuFont);
            item->ID = ids[i];
            item->setAsciiString(kDVDRiderNames[ids[i]]);
            item->setShadow(0);
            item->setTextScale(kDVDRiderTextScale);
            ADD_SLIDING_LINE(list, item, focused, unfocused, disabledFocused, disabled, 30);
        }
    }
    list->Orientation = kMenu_Vertical;
    list->Style = kListStyle_Plain;
    list->DrawLayer = 2;
    list->Alignment = kAlignLeft;
    list->FlipInput = 0;
    list->setPosition(-640.0f, 132.0f, 0.0f, 1.0f);
    list->setSound(kMenuSound_Circle, kFESound_None);
    list->setSound(kMenuSound_Square, kFESound_None);
    list->format();
    RiderList = list;
    addWidgetToEnd(list);
}
#endif

INCLUDE_RODATA("fe/fe3dstates_title", D_003B28F0);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B28F8);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2908);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2918);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2948);

INCLUDE_ASM("fe/fe3dstates_title", createDemoList__20cFE3DStateDVDContent);
#ifdef SKIP_ASM
void cFE3DStateDVDContent::createDemoList()
{
    tARGB focused(1.0f, 0.0f, 0.0f, 0.0f);
    tARGB unfocused(1.0f, 0.0f, 0.0f, 0.0f);
    tARGB disabledFocused(1.0f, 0.5f, 0.5f, 0.5f);
    tARGB disabled(1.0f, 0.5f, 0.5f, 0.5f);
    float spacing = kFrontEndListSpacing; // read before the list is made: the match needs it
    cFE3DWList* list = new ("f3DVDcharLst", 0) cFE3DWList(this, 0, kListStyle_Single, kMenu_Horizontal, kAlignCentre, 1);
    list->Spacing = spacing;
    int texts[] = { kDVDDemoSledStorm, kDVDDemoNBAStreet };
    for (int i = 0; i < 2; i++) {
        cFE3DWSingleLineText* item = new ("f3snglLnTxt_DVDDmo", 0)
            cFE3DWSingleLineText(this, list, cAppMan::TheAppMan->MenuFont);
        item->ID = i;
        item->setUnicodeStringByID(texts[i]);
        item->setShadow(0);
        item->setTextScale(kDVDDemoTextScale);
        ADD_SLIDING_LINE(list, item, focused, unfocused, disabledFocused, disabled, 30);
    }
    list->Orientation = kMenu_Vertical;
    list->Style = kListStyle_Plain;
    list->DrawLayer = 2;
    list->Alignment = kAlignLeft;
    list->FlipInput = 0;
    list->setPosition(-640.0f, 200.0f, 0.0f, 1.0f);
    list->setSound(kMenuSound_Circle, kFESound_None);
    list->setSound(kMenuSound_Square, kFESound_None);
    list->format();
    DemoList = list;
    addWidgetToEnd(list);
}
#undef ADD_SLIDING_LINE
#endif

INCLUDE_ASM("fe/fe3dstates_title", onUpdate__20cFE3DStateDVDContent);
#ifdef SKIP_ASM
// Lets the lists slide in and out, changes the pictures and plays the songs of the jukebox one after the other.
void cFE3DStateDVDContent::onUpdate()
{
    // A list is coming in or going out: when a line is half way the next one starts. After the last one comes the step's end.
    if (Step) {
        float progress = static_cast<float>(MovingEntry->TweenTime) / static_cast<float>(MovingEntry->TweenDuration);
        if (!MovingEntry->Active || progress >= 0.5f) {
            if (MovingEntry->Next->isSentinel()) {
                switch (Step) {
                case kDVDStep_ShowMenu:
                    if (finishPictureLoad(cAppMan::TheAppMan->Pictures)) {
                        Step = kDVDStep_None;
                        setFocusedWidget(Menu);
                    }
                    showTitle(kFEDVDContent);
                    PulsingPictures[0]->setVisible(true);
                    PulsingPictures[1]->setVisible(true);
                    PulsingPictures[2]->setVisible(true);
                    PulsingPictures[3]->setVisible(true);
                    break;
                // The menu is gone: the list of the chosen entry comes in.
                case kDVDStep_LeaveMenu:
                    if (Menu->Selected->ID == kDVDEntry_Voices) {
                        Step = kDVDStep_ShowRiders;
                        MovingEntry = static_cast<cFE3DWidget*>(RiderList->List.getByIndex(0));
                        loadDVDPictures(cAppMan::TheAppMan->Pictures, kPictureFile_DVDRiders, 1);
                        sayDVDVoicesLine(&cAppMan::TheAppMan->FE3D->Stage);
                    } else if (Menu->Selected->ID == kDVDEntry_Jukebox) {
                        Step = kDVDStep_ShowJukebox;
                        MovingEntry = static_cast<cFE3DWidget*>(
                            static_cast<cFE3DMenu*>(Jukebox->List.getByIndex(0))->List.getByIndex(0));
                        sayDVDJukeboxLine(&cAppMan::TheAppMan->FE3D->Stage);
                        static_cast<cFE3DWidget*>(
                            static_cast<cFE3DMenu*>(Jukebox->List.getByIndex(1))->List.getByIndex(0))->setActive(1);
                        static_cast<cFE3DWidget*>(
                            static_cast<cFE3DMenu*>(Jukebox->List.getByIndex(1))->List.getByIndex(0))->TweenReversed =
                            0;
                    } else if (Menu->Selected->ID == kDVDEntry_Demos) {
                        Step = kDVDStep_ShowDemos;
                        MovingEntry = static_cast<cFE3DWidget*>(DemoList->List.getByIndex(0));
                        sayDVDDemosLine(&cAppMan::TheAppMan->FE3D->Stage);
                    }
                    PulsingPictures[0]->setVisible(false);
                    PulsingPictures[1]->setVisible(false);
                    PulsingPictures[2]->setVisible(false);
                    PulsingPictures[3]->setVisible(false);
                    MovingEntry->setActive(1);
                    MovingEntry->TweenReversed = 0;
                    break;
                // The riders or the jukebox are there: they get the title and the focus.
                case kDVDStep_ShowRiders:
                    if (finishPictureLoad(cAppMan::TheAppMan->Pictures)) {
                        Step = kDVDStep_None;
                        MovingEntry = 0;
                        setFocusedWidget(RiderList);
                        showTitle(kFEDVDVoices);
                        Credit->setActive(1);
                        Credit->TweenReversed = 0;
                    }
                    break;
                case kDVDStep_ShowJukebox:
                    if (finishPictureLoad(cAppMan::TheAppMan->Pictures)) {
                        Step = kDVDStep_None;
                        MovingEntry = 0;
                        setFocusedWidget(Jukebox);
                        SongTitle->setVisible(true);
                        SongArtist->setVisible(true);
                        cAppMan::TheAppMan->FE3D->Sound->startJukebox();
                        playSong(static_cast<cFE3DMenu*>(Jukebox->Selected)->Selected);
                    }
                    showTitle(kFEDVDJukebox);
                    Credit->setActive(1);
                    Credit->TweenReversed = 0;
                    break;
                // A list is gone: the menu comes back.
                case kDVDStep_RidersToMenu:
                case kDVDStep_LeaveJukebox:
                case kDVDStep_LeaveDemos:
                    MovingEntry = static_cast<cFE3DWidget*>(Menu->List.getByIndex(0));
                    MovingEntry->setActive(1);
                    MovingEntry->TweenReversed = 0;
                    hideTitle();
                    if (Step != kDVDStep_LeaveDemos) {
                        Credit->setActive(1);
                        Credit->TweenReversed = 1;
                    }
                    Step = kDVDStep_ShowMenu;
                    SongTitle->setVisible(false);
                    SongArtist->setVisible(false);
                    break;
                // From the riders to what the voice of one of them says, and back.
                case kDVDStep_LeaveRiders:
                    Step = kDVDStep_ShowVideos;
                    MovingEntry = static_cast<cFE3DWidget*>(RiderExtras->List.getByIndex(0));
                    MovingEntry->setActive(1);
                    MovingEntry->TweenReversed = 0;
                    TalentName->setVisible(true);
                    hideTitle();
                    Credit->setActive(1);
                    Credit->TweenReversed = 1;
                    break;
                case kDVDStep_ShowVideos:
                    Step = kDVDStep_None;
                    MovingEntry = 0;
                    setFocusedWidget(RiderExtras);
                    showTitle(kDVDRiderNames[RiderList->Selected->ID]);
                    Credit->setActive(1);
                    Credit->TweenReversed = 0;
                    break;
                case kDVDStep_LeaveVideos:
                    Step = kDVDStep_ShowRiders;
                    MovingEntry = static_cast<cFE3DWidget*>(RiderList->List.getByIndex(0));
                    MovingEntry->setActive(1);
                    MovingEntry->TweenReversed = 0;
                    hideTitle();
                    Credit->setActive(1);
                    Credit->TweenReversed = 1;
                    break;
                case kDVDStep_ShowDemos:
                    Step = kDVDStep_None;
                    MovingEntry = 0;
                    setFocusedWidget(DemoList);
                    showTitle(kFEDVDDemos);
                    break;
                }
            } else {
                cFE3DWidget* last = MovingEntry;
                MovingEntry = static_cast<cFE3DWidget*>(last->Next);
                MovingEntry->setActive(1);
                MovingEntry->setTweenReversed(last->isTweenReversed());
                if (Step == kDVDStep_ShowJukebox || Step == kDVDStep_LeaveJukebox) {
                    cFE3DMenu* column = static_cast<cFE3DMenu*>(Jukebox->List.getByIndex(1));
                    cFE3DWidget* entry = static_cast<cFE3DWidget*>(column->getByIndex(MovingEntry->getIndex()));
                    if (entry) {
                        entry->setActive(1);
                        entry->TweenReversed = last->TweenReversed;
                    }
                }
            }
        }
    } else if (FocusedWidget == Jukebox) {
        // At the end of a song play the next one, which can be in either column.
        if (cAppMan::TheAppMan->FE3D->Sound->isJukeboxSongDone()) {
            int id = (PlayingSong + 1) % NUM_DVD_SONGS;
            cFE3DMenu* left = static_cast<cFE3DMenu*>(Jukebox->List.getByIndex(0));
            cFE3DMenu* right = static_cast<cFE3DMenu*>(Jukebox->List.getByIndex(1));
            cFE3DWidget* entry = static_cast<cFE3DWidget*>(left->List.getByID(id));
            if (entry) {
                left->setSelectedByIndex(entry->getIndex());
                Jukebox->setSelectedByIndex(0);
            } else {
                entry = static_cast<cFE3DWidget*>(right->List.getByID(id));
                right->setSelectedByIndex(entry->getIndex());
                Jukebox->setSelectedByIndex(1);
            }
            playSong(entry);
        }
    } else if (FocusedWidget == RiderList) {
        // The rider's picture: show it once it is loaded, and change it once the old one has faded out.
        if (!RiderPicture->Visible) {
            if (finishPictureLoad(cAppMan::TheAppMan->Pictures)) {
                RiderPicture->setVisible(true);
                RiderPicture->Texture = NextRiderPicture;
                RiderPicture->setActive(1);
                RiderPicture->TweenReversed = 0;
                RiderPicture->resetActivity();
            }
        } else if (RiderPicture->TweenReversed == 1 && RiderPicture->TweenTime == RiderPicture->TweenDuration) {
            RiderPicture->Texture = NextRiderPicture;
            RiderPicture->setActive(1);
            RiderPicture->TweenReversed = 0;
            RiderPicture->resetActivity();
        }
    } else if (FocusedWidget == Menu) {
        // The same for the menu's picture.
        if (!MenuPicture->Visible) {
            if (finishPictureLoad(cAppMan::TheAppMan->Pictures)) {
                MenuPicture->setVisible(true);
                MenuPicture->Texture = NextMenuPicture;
                MenuPicture->setActive(1);
                MenuPicture->TweenReversed = 0;
                MenuPicture->resetActivity();
            }
        } else if (MenuPicture->TweenReversed == 1 && MenuPicture->TweenTime == MenuPicture->TweenDuration) {
            MenuPicture->Texture = NextMenuPicture;
            MenuPicture->setActive(1);
            MenuPicture->TweenReversed = 0;
            MenuPicture->resetActivity();
        }
    }
    // Put the arrows beside the selected line, in the middle of its height.
    Marker->setVisible(false);
    JukeboxArrow->setVisible(false);
    PlayingIcon->setVisible(false);
    if (FocusedWidget && FocusedWidget != RiderExtras && FocusedWidget != Jukebox) {
        cFE3DWidget* entry = static_cast<cFE3DMenu*>(FocusedWidget)->Selected;
        if (entry) {
            t4Vector position(entry->Position);
            t4Vector size;
            entry->getSize(&size);
            position.Vector.Y += size.Vector.Y * 0.5f;
            position.Vector.X -= 80.0f;
            Marker->setPosition(position);
            Marker->setVisible(true);
        }
    } else if (FocusedWidget == Jukebox) {
        cFE3DWidget* entry = static_cast<cFE3DMenu*>(Jukebox->Selected)->Selected;
        if (entry) {
            t4Vector position(entry->Position);
            t4Vector size;
            entry->getSize(&size);
            position.Vector.Y += size.Vector.Y * 0.5f;
            position.Vector.X -= 5.0f;
            JukeboxArrow->setPosition(position);
            JukeboxArrow->setVisible(true);
        }
        PlayingIcon->setVisible(true);
    }
    cFE3DState::onUpdate();
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onGainFocus__20cFE3DStateDVDContentP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateDVDContent::onGainFocus(cFE3DState* other)
{
    if (other->getStateType() != kScreen_Video) {
        enterDVDContent(&cAppMan::TheAppMan->FE3D->Stage);
        loadDVDPictures(cAppMan::TheAppMan->Pictures, kPictureFile_DVDMain, 1);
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
    PlayingSong = widget->ID;
    t4Vector position(widget->Position);
    t4Vector size;
    widget->getSize(&size);
    position.Vector.Y += size.Vector.Y * 0.5f;
    position.Vector.X -= 5.0f;
    PlayingIcon->setPosition(position);
    static_cast<cFE3DWSingleLineText*>(SongTitle->Widget)->setAsciiString(kDVDSongs[widget->ID].Title);
    static_cast<cFE3DWSingleLineText*>(SongArtist->Widget)->setAsciiString(kDVDSongs[widget->ID].Artist);
    SongTitle->format();
    SongArtist->format();
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", showTitle__20cFE3DStateDVDContenti);
#ifdef SKIP_ASM
void cFE3DStateDVDContent::showTitle(int id)
{
    if (!Title->Active) {
        static_cast<cFE3DWSingleLineText*>(Title->Entry)->setUnicodeStringByID(id);
        Title->setActive(1);
        Title->TweenReversed = 0;
        Title->format();
        static_cast<cFE3DWSingleLineText*>(TitleShadow->Entry)->setUnicodeStringByID(id);
        TitleShadow->setActive(1);
        TitleShadow->TweenReversed = 0;
        TitleShadow->format();
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", showTitle__20cFE3DStateDVDContentPCc);
#ifdef SKIP_ASM
void cFE3DStateDVDContent::showTitle(const char* text)
{
    if (!Title->Active) {
        static_cast<cFE3DWSingleLineText*>(Title->Entry)->setAsciiString(text);
        Title->setActive(1);
        Title->TweenReversed = 0;
        Title->format();
        static_cast<cFE3DWSingleLineText*>(TitleShadow->Entry)->setAsciiString(text);
        TitleShadow->setActive(1);
        TitleShadow->TweenReversed = 0;
        TitleShadow->format();
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", hideTitle__20cFE3DStateDVDContent);
#ifdef SKIP_ASM
void cFE3DStateDVDContent::hideTitle()
{
    Title->setActive(1);
    Title->TweenReversed = 1;
    TitleShadow->setActive(1);
    TitleShadow->TweenReversed = 1;
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onSelectionChange__20cFE3DStateDVDContentP11cFE3DWidgetT1);
#ifdef SKIP_ASM
// Descriptive name: a case of a switch over a list's entries: says the entry's line and chooses the picture to show next.
#define PRESENT_ENTRY(entry, line, nextPicture, picture) \
    case entry:                                          \
        cAppMan::TheAppMan->FE3D->Sound->sayLine(line);  \
        nextPicture = picture;                           \
        break

void cFE3DStateDVDContent::onSelectionChange(cFE3DWidget* previous, cFE3DWidget* next)
{
    cFE3DState::onSelectionChange(previous, next);
    if (FocusedWidget == RiderList) {
        NextRiderPicture = -5;
        switch (next->ID) {
        PRESENT_ENTRY(RIDER_EDDIE, kFELine_VoiceEddie, NextRiderPicture, kFEPicture_DVDEddie);
        PRESENT_ENTRY(RIDER_LUTHER, kFELine_VoiceLuther, NextRiderPicture, kFEPicture_DVDLuther);
        PRESENT_ENTRY(RIDER_MAC, kFELine_VoiceMac, NextRiderPicture, kFEPicture_DVDMac);
        PRESENT_ENTRY(RIDER_MOBY, kFELine_VoiceMoby, NextRiderPicture, kFEPicture_DVDMoby);
        PRESENT_ENTRY(RIDER_ZOE, kFELine_VoiceZoe, NextRiderPicture, kFEPicture_DVDZoe);
        PRESENT_ENTRY(RIDER_ELISE, kFELine_VoiceElise, NextRiderPicture, kFEPicture_DVDElise);
        PRESENT_ENTRY(RIDER_PSYMON, kFELine_VoicePsymon, NextRiderPicture, kFEPicture_DVDPsymon);
        PRESENT_ENTRY(RIDER_SEEIAH, kFELine_VoiceSeeiah, NextRiderPicture, kFEPicture_DVDSeeiah);
        PRESENT_ENTRY(RIDER_BRODI, kFELine_VoiceBrodi, NextRiderPicture, kFEPicture_DVDBrodi);
        PRESENT_ENTRY(RIDER_MARISOL, kFELine_VoiceMarisol, NextRiderPicture, kFEPicture_DVDMarisol);
        }
        reverseTween(RiderPicture);
        RiderPicture->setActive(1);
        static_cast<cFE3DWSingleLineText*>(Credit->Entry)->setUnicodeStringByID(kDVDVoiceBy);
        static_cast<cFE3DWSingleLineText*>(Credit->Widget)->setAsciiString(kDVDActorNames[next->ID]);
        Credit->format();
    } else {
        RiderPicture->setVisible(false);
    }
    if (FocusedWidget == RiderExtras) {
        static_cast<cFE3DWSingleLineText*>(Credit->Entry)->setAsciiString(kDVDActorNames[next->ID]);
        // A sum rather than an index: retail's addition has the scaled number first and the table's address second.
        static_cast<cFE3DWSingleLineText*>(Credit->Widget)->setAsciiString((gRiderRecords + next->ID)->Name);
        Credit->format();
    }
    if (FocusedWidget == Menu) {
        switch (next->ID) {
        PRESENT_ENTRY(kDVDEntry_Characters, kFELine_DVDCharacters, NextMenuPicture, kFEPicture_DVDCharacters);
        PRESENT_ENTRY(kDVDEntry_Jukebox, kFELine_DVDJukebox, NextMenuPicture, kFEPicture_DVDJukebox);
        PRESENT_ENTRY(kDVDEntry_SSX, kFELine_DVDSSX, NextMenuPicture, kFEPicture_DVDSSX);
        PRESENT_ENTRY(kDVDEntry_Audio, kFELine_DVDAudio, NextMenuPicture, kFEPicture_DVDAudio);
        PRESENT_ENTRY(kDVDEntry_Music, kFELine_DVDMusic, NextMenuPicture, kFEPicture_DVDMusic);
        PRESENT_ENTRY(kDVDEntry_Tricks, kFELine_DVDTricks, NextMenuPicture, kFEPicture_DVDTricks);
        PRESENT_ENTRY(kDVDEntry_Voices, kFELine_DVDVoices, NextMenuPicture, kFEPicture_DVDVoices);
        PRESENT_ENTRY(kDVDEntry_Tracks, kFELine_DVDTracks, NextMenuPicture, kFEPicture_DVDTracks);
        PRESENT_ENTRY(kDVDEntry_Demos, kFELine_DVDDemos, NextMenuPicture, kFEPicture_DVDDemos);
        }
        MenuPicture->setActive(1);
        reverseTween(MenuPicture);
    } else {
        MenuPicture->setVisible(false);
    }
    if (FocusedWidget == Jukebox) {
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
        static_cast<cFE3DWSingleLineText*>(Credit->Entry)->setUnicodeStringByID(kDVDMusicBy);
        static_cast<cFE3DWSingleLineText*>(Credit->Widget)->setAsciiString(kDVDSongs[entry->ID].Artist);
        Credit->format();
    }
}
#undef PRESENT_ENTRY
#endif

INCLUDE_ASM("fe/fe3dstates_title", onSelect__20cFE3DStateDVDContentP11cFE3DWidget);
#ifdef SKIP_ASM
// From the menu and the riders on to the next list, which comes in once this one is gone; a film is a screen of its own.
void cFE3DStateDVDContent::onSelect(cFE3DWidget* widget)
{
    if (Step != kDVDStep_None) {
        return;
    }
    if (FocusedWidget == Menu) {
        switch (widget->ID) {
        case kDVDEntry_Voices:
        case kDVDEntry_Jukebox:
        case kDVDEntry_Demos:
            Step = kDVDStep_LeaveMenu;
            MovingEntry = static_cast<cFE3DWidget*>(static_cast<cFE3DMenu*>(FocusedWidget)->List.getByIndex(0));
            MovingEntry->TweenReversed = 1;
            MovingEntry->setActive(1);
            setFocusedWidget(0);
            hideTitle();
            MenuPicture->TweenReversed = 1;
            MenuPicture->setActive(1);
            cAppMan::TheAppMan->FE3D->Sound->playSound(kFESound_StageSelect);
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
    } else if (FocusedWidget == RiderList) {
        int id = widget->ID;
        Step = kDVDStep_LeaveRiders;
        MovingEntry = static_cast<cFE3DWidget*>(static_cast<cFE3DMenu*>(FocusedWidget)->List.getByIndex(0));
        MovingEntry->TweenReversed = 1;
        MovingEntry->setActive(1);
        setFocusedWidget(0);
        createRiderExtras(id);
        enableButtons(kCommand_PlayVideo | kCommand_Previous);
        RiderPicture->TweenReversed = 1;
        RiderPicture->setActive(1);
    } else if (FocusedWidget == Jukebox) {
        playSong(widget);
    } else if (FocusedWidget == RiderExtras) {
        cFE3DState::onSelect(widget);
    } else if (FocusedWidget == DemoList) {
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
    if (FocusedWidget == RiderList) {
        Step = kDVDStep_RidersToMenu;
        MovingEntry = static_cast<cFE3DWidget*>(static_cast<cFE3DMenu*>(FocusedWidget)->List.getByIndex(0));
        MovingEntry->TweenReversed = 1;
        MovingEntry->setActive(1);
        RiderPicture->TweenReversed = 1;
        RiderPicture->setActive(1);
        loadDVDPictures(cAppMan::TheAppMan->Pictures, kPictureFile_DVDMain, 1);
    } else if (FocusedWidget == RiderExtras) {
        Step = kDVDStep_LeaveVideos;
        MovingEntry = static_cast<cFE3DWidget*>(static_cast<cFE3DMenu*>(FocusedWidget)->List.getByIndex(0));
        MovingEntry->TweenReversed = 1;
        MovingEntry->setActive(1);
        TalentName->setVisible(false);
        enableButtons(kCommand_Select | kCommand_Previous);
    } else if (FocusedWidget == Jukebox) {
        cAppMan::TheAppMan->FE3D->Sound->endJukebox();
        Step = kDVDStep_LeaveJukebox;
        MovingEntry = static_cast<cFE3DWidget*>(static_cast<cFE3DMenu*>(Jukebox->List.getByIndex(0))->List.getByIndex(0));
        MovingEntry->TweenReversed = 1;
        MovingEntry->setActive(1);
        static_cast<cFE3DWidget*>(
            static_cast<cFE3DMenu*>(Jukebox->List.getByIndex(1))->List.getByIndex(0))->TweenReversed = 1;
        static_cast<cFE3DWidget*>(static_cast<cFE3DMenu*>(Jukebox->List.getByIndex(1))->List.getByIndex(0))->setActive(1);
    } else if (FocusedWidget == DemoList) {
        Step = kDVDStep_LeaveDemos;
        MovingEntry = static_cast<cFE3DWidget*>(static_cast<cFE3DMenu*>(FocusedWidget)->List.getByIndex(0));
        MovingEntry->TweenReversed = 1;
        MovingEntry->setActive(1);
    }
    setFocusedWidget(0);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onSquare__20cFE3DStateDVDContentP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateDVDContent::onSquare(cFE3DWidget* widget)
{
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onCircle__20cFE3DStateDVDContentP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateDVDContent::onCircle(cFE3DWidget* widget)
{
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", createNextState__20cFE3DStateModeSelect);
#ifdef SKIP_ASM
cFE3DState* cFE3DStateModeSelect::createNextState()
{
    cFE3D* scene = cAppMan::TheAppMan->FE3D;
    int selection = getMenu()->Selected->ID;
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
    Menu->setSound(kMenuSound_Move, kFESound_StageMove);
    Menu->setSound(kMenuSound_Refused, kFESound_StageRefused);
    Menu->setSound(kMenuSound_CircleRefused, kFESound_StageRefused);
    Menu->setSound(kMenuSound_Select, kFESound_StageSelect);
    Menu->setSound(kMenuSound_Back, kFESound_StageBack);
    Menu->setSound(kMenuSound_Circle, kFESound_StageSelect);
    Menu->setSound(kMenuSound_Square, kFESound_StageSelect);
    cFE3DMenu* menu = Menu;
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
    Menu->setSelectedByIndex(1);
}
#endif

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2A38);

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2A48);

INCLUDE_ASM("fe/fe3dstates_title", onGainFocus__20cFE3DStateModeSelectP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateModeSelect::onGainFocus(cFE3DState* other)
{
    enterModeSelect(&cAppMan::TheAppMan->FE3D->Stage);
    cFE3DState::onGainFocus(other);
    if (cAppMan::TheAppMan->FE3D->goesToRiderSetup()) {
        switch (gGameData.Roster.Mode) {
        case kGameModePracticeFreeride:
        case kGameModeLesson:
            Menu->setSelectedByIndex(kModeSelect_Practice);
            break;
        case kGameModePracticeRace:
        case kGameModePracticeShowoff:
        case kGameModePracticeTimedRace:
            Menu->setSelectedByIndex(kModeSelect_SingleEvent);
            break;
        case kGameModeCircuitRace:
        case kGameModeCircuitShowoff:
            Menu->setSelectedByIndex(kModeSelect_WorldCircuit);
            break;
        }
        finishClosing();
    }
    cFE3DWidget* selected = Menu->Selected;
    onSelectionChange(selected, selected);
    showHelpText(selected);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onStartClosingBack__20cFE3DStateModeSelect);
#ifdef SKIP_ASM
void cFE3DStateModeSelect::onStartClosingBack()
{
    cAppMan::TheAppMan->FE3D->Stage.returnToTitle();
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onOpened__20cFE3DStateModeSelect);
#ifdef SKIP_ASM
void cFE3DStateModeSelect::onOpened()
{
    cAppMan::TheAppMan->FE3D->Stage.stopTitle();
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onClosedForward__20cFE3DStateModeSelect);
#ifdef SKIP_ASM
void cFE3DStateModeSelect::onClosedForward()
{
    int selection = getMenu()->Selected->ID;
    if (selection == kModeSelect_WorldCircuit
        || (selection == kModeSelect_SingleEvent && !cAppMan::TheAppMan->FE3D->hasTwoPads())) {
        cAppMan::TheAppMan->FE3D->Stage.openCharacterSelect();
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
            scene->Mode = kFEMode_WorldCircuit;
            camera->goToPlace(kFECamPlace_WorldCircuit);
            showWorldCircuitMode(&scene->Stage);
            break;
        case kModeSelect_SingleEvent:
            scene->Mode = kFEMode_SingleEvent;
            camera->goToPlace(kFECamPlace_SingleEvent);
            showSingleEventMode(&scene->Stage);
            break;
        case kModeSelect_Practice:
            scene->Mode = kFEMode_Practice;
            camera->goToPlace(kFECamPlace_Practice);
            showPracticeMode(&scene->Stage);
            break;
        }
    } else {
        showSingleEventMode(&scene->Stage);
        scene->Mode = kFEMode_SingleEvent;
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
        ForwardFade = kFade_InAndOut;
        CameraSkippable = 1;
        break;
    case kModeSelect_Practice:
        ForwardFade = kFade_None;
        break;
    case kModeSelect_SingleEvent:
        ForwardFade = !cAppMan::TheAppMan->FE3D->hasTwoPads() ? kFade_InAndOut : kFade_None;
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
    int players = getMenu()->Selected->ID + 1;
    cAppMan::TheAppMan->FE3D->setNumPlayers(players);
    return cAppMan::TheAppMan->FE3D->createCharacterSelect(this);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onCreateScreen__20cFE3DStateNumPlayers);
#ifdef SKIP_ASM
void cFE3DStateNumPlayers::onCreateScreen()
{
    createMenuScreen(194.0f, kFETitleSelectNumPlayers, kCommand_Select | kCommand_Previous | kCommand_Options);
    cFE3DMenu* menu = Menu;
    int ids[] = { kFEOnePlayer, kFETwoPlayers };
    for (int i = 0; i < 2; i++) {
        cFE3DWSingleLineText* item = new ("f3wsngltxt", 0)
            cFE3DWSingleLineText(this, menu, cAppMan::TheAppMan->TitleFont);
        item->setTextScale(kMenuTextScale);
        item->setUnicodeStringByID(ids[i]);
        item->setFocusedColour(COLOUR_YELLOW);
        item->setUnfocusedColour(COLOUR_WHITE);
        item->setColour(COLOUR_WHITE);
        item->ID = i;
        menu->addEntry(item);
    }
    finishList();
    BackFade = kFade_None;
    CameraSkippable = 1;
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onGainFocus__20cFE3DStateNumPlayersP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateNumPlayers::onGainFocus(cFE3DState* other)
{
    cAppMan::TheAppMan->FE3D->Camera->goToPlace(kFECamPlace_ModeSelect);
    cFE3DState::onGainFocus(other);
    ForwardFade = kFade_InAndOut;
    if (cAppMan::TheAppMan->FE3D->goesToRiderSetup()) {
        if (gGameData.countPlayers() == 1) {
            Menu->setSelectedByIndex(0);
        } else {
            Menu->setSelectedByIndex(1);
        }
        cFE3DState::onSelectionChange(static_cast<cFE3DWidget*>(Menu->List.getByIndex(0)),
                                  Menu->Selected);
        finishClosing();
    }
    showHelpText(Menu->Selected);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onOpened__20cFE3DStateNumPlayers);
#ifdef SKIP_ASM
void cFE3DStateNumPlayers::onOpened()
{
    enterNumPlayers(&cAppMan::TheAppMan->FE3D->Stage);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onClosedForward__20cFE3DStateNumPlayers);
#ifdef SKIP_ASM
void cFE3DStateNumPlayers::onClosedForward()
{
    cAppMan::TheAppMan->FE3D->Stage.openCharacterSelect();
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onSelectionChange__20cFE3DStateNumPlayersP11cFE3DWidgetT1);
#ifdef SKIP_ASM
void cFE3DStateNumPlayers::onSelectionChange(cFE3DWidget* previous, cFE3DWidget* next)
{
    cFE3DState::onSelectionChange(previous, next);
    if (previous) {
        if (next->ID == 0) {
            sayOnePlayerLine(&cAppMan::TheAppMan->FE3D->Stage);
        } else {
            sayTwoPlayersLine(&cAppMan::TheAppMan->FE3D->Stage);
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
// Sets the game mode of the chosen event. The venues come next, but for the free ride (how many players), a single race
// (how hard) and the tutorial (which rider).
cFE3DState* cFE3DStateEventSel::createNextState()
{
    cFE3D* scene = cAppMan::TheAppMan->FE3D;
    int mode = scene->Mode;
    cFE3DState* state = 0;
    switch (getMenu()->Selected->ID) {
    case kFEEvent_FreeRide:
        scene->Sound->sayLine(kFELine_FreeRide);
        gGameData.Roster.Mode = kGameModePracticeFreeride;
        scene->Mode = kFEMode_FreeRide;
        state = scene->createNumPlayers(this);
        break;
    case kFEEvent_TimeChallenge:
        scene->Sound->sayLine(kFELine_TimeChallenge);
        gGameData.Roster.Mode = kGameModePracticeTimedRace;
        scene->Mode = kFEMode_SingleEvent;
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
        scene->Mode = kFEMode_TrickTutorial;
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
    static const int singleEvents[] = { kFEEvent_Race, kFEEvent_ShowOff, kFEEvent_TimeChallenge };
    static const int practiceEvents[] = { kFEEvent_FreeRide, kFEEvent_TrickTutorial };
    static const int circuitEvents[] = { kFEEvent_Race, kFEEvent_ShowOff };
    const int* events = 0;
    unsigned int count = 0;
    switch (scene->Mode) {
    case kFEMode_SingleEvent:
        events = singleEvents;
        count = 3;
        break;
    case kFEMode_Practice:
        events = practiceEvents;
        count = 2;
        break;
    case kFEMode_WorldCircuit:
        events = circuitEvents;
        count = 2;
        break;
    }
    if (count == 3) {
        createMenuScreen(224.0f, kFETitleSelectEvent, kCommand_Select | kCommand_Previous | kCommand_Options);
    } else {
        createMenuScreen(194.0f, kFETitleSelectEvent, kCommand_Select | kCommand_Previous | kCommand_Options);
    }
    cFE3DMenu* menu = Menu;
    for (unsigned int i = 0; i < count; i++) {
        cFE3DWSingleLineText* item = new ("f3wsngltxt", 0)
            cFE3DWSingleLineText(this, menu, cAppMan::TheAppMan->TitleFont);
        item->setTextScale(kMenuTextScale);
        item->setUnicodeStringByID(ids[events[i]]);
        item->setFocusedColour(COLOUR_YELLOW);
        item->setUnfocusedColour(COLOUR_WHITE);
        item->setColour(COLOUR_WHITE);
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
    int selection = getMenu()->Selected->ID;
    if (selection == kFEEvent_TrickTutorial
        || (selection == kFEEvent_FreeRide && !cAppMan::TheAppMan->FE3D->hasTwoPads())) {
        cAppMan::TheAppMan->FE3D->Camera->goToPlace(kFECamPlace_ModeSelect);
    }
    if (other && other->getStateType() == kScreen_ModeSelect) {
        BackFade = kFade_None;
    }
    enterEventSelect(&cAppMan::TheAppMan->FE3D->Stage);
    cFE3DState::onGainFocus(other);
    showHelpText(getMenu()->Selected);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onStartClosingBack__18cFE3DStateEventSel);
#ifdef SKIP_ASM
void cFE3DStateEventSel::onStartClosingBack()
{
    int mode = cAppMan::TheAppMan->FE3D->Mode;
    if (mode == kFEMode_SingleEvent || mode == kFEMode_WorldCircuit) {
        cAppMan::TheAppMan->FE3D->Stage.returnToCharacterSelect();
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onClosedForward__18cFE3DStateEventSel);
#ifdef SKIP_ASM
void cFE3DStateEventSel::onClosedForward()
{
    int selection = getMenu()->Selected->ID;
    if (selection == kFEEvent_TrickTutorial
        || (selection == kFEEvent_FreeRide && !cAppMan::TheAppMan->FE3D->hasTwoPads())) {
        cAppMan::TheAppMan->FE3D->Stage.openCharacterSelect();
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
            sayFreerideLine(&cAppMan::TheAppMan->FE3D->Stage);
            break;
        case kFEEvent_Race:
            sayRaceLine(&cAppMan::TheAppMan->FE3D->Stage);
            break;
        case kFEEvent_ShowOff:
            sayShowoffLine(&cAppMan::TheAppMan->FE3D->Stage);
            break;
        case kFEEvent_TrickTutorial:
            sayLessonLine(&cAppMan::TheAppMan->FE3D->Stage);
            break;
        case kFEEvent_TimeChallenge:
            sayTimedRaceLine(&cAppMan::TheAppMan->FE3D->Stage);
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
    ForwardFade = kFade_None;
    switch (id) {
    case kFEEvent_TrickTutorial:
        ForwardFade = kFade_InAndOut;
        break;
    case kFEEvent_FreeRide:
        if (!cAppMan::TheAppMan->FE3D->hasTwoPads()) {
            ForwardFade = kFade_InAndOut;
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
    cFE3DMenu* menu = Menu;
    int ids[] = { kFEEasy, kFEMedium, kFEHard };
    for (unsigned int i = 0; i < sizeof(ids) / sizeof(ids[0]); i++) {
        cFE3DWSingleLineText* item = new ("f3wsngltxt", 0)
            cFE3DWSingleLineText(this, menu, cAppMan::TheAppMan->TitleFont);
        item->setTextScale(kMenuTextScale);
        item->setUnicodeStringByID(ids[i]);
        item->setFocusedColour(COLOUR_YELLOW);
        item->setUnfocusedColour(COLOUR_WHITE);
        item->setColour(COLOUR_WHITE);
        item->ID = i;
        menu->addEntry(item);
    }
    finishList();
    BackFade = kFade_None;
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onGainFocus__22cFE3DStateDifficultSelP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateDifficultSel::onGainFocus(cFE3DState* other)
{
    enterDifficultySelect(&cAppMan::TheAppMan->FE3D->Stage);
    cFE3DState::onGainFocus(other);
    showHelpText(getMenu()->Selected);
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
            cAppMan::TheAppMan->FE3D->Stage.sayEasyLine();
            gGameData.Roster.Difficulty = kDifficultyEasy;
            break;
        case kDifficultyMedium:
            cAppMan::TheAppMan->FE3D->Stage.sayMediumLine();
            gGameData.Roster.Difficulty = id;
            break;
        case kDifficultyHard:
            cAppMan::TheAppMan->FE3D->Stage.sayHardLine();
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
    gGameData.Roster.Course = static_cast<tVenue>(kFrontEndVenueOrder[getMenu()->Selected->ID]);
    scene->startRace();
    return 0;
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", enableUnlockedVenues__18cFE3DStateVenueSel);
#ifdef SKIP_ASM
void cFE3DStateVenueSel::enableUnlockedVenues()
{
    for (int i = 0; i < kNumFEVenues; i++) {
        int unlocked = gGameData.isCourseOpen(gGameData.getRoster()->Mode, kFrontEndVenueOrder[i]);
        VenueEntries[i]->setEnabled(unlocked);
        // The venue's; read before the test, as in retail.
        cFE3DMovieGeometry* movie = cAppMan::TheAppMan->FE3D->VenueMovies[i];
        signalInstance(movie, kTexFlipSignal_SetTexture, unlocked ? 1.0f : 0.0f);
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onCreateScreen__18cFE3DStateVenueSel);
#ifdef SKIP_ASM
void cFE3DStateVenueSel::onCreateScreen()
{
    cFE3D* scene = cAppMan::TheAppMan->FE3D;
    createScreen(105.0f, kFETitleSelectVenue, kCommand_Select | kCommand_Previous | kCommand_Options);
    Menu->setSound(kMenuSound_Move, kFESound_StageMove);
    Menu->setSound(kMenuSound_Refused, kFESound_StageRefused);
    Menu->setSound(kMenuSound_CircleRefused, kFESound_StageRefused);
    Menu->setSound(kMenuSound_Select, kFESound_StageSelect);
    Menu->setSound(kMenuSound_Back, kFESound_StageBack);
    Menu->setSound(kMenuSound_Circle, kFESound_StageSelect);
    Menu->setSound(kMenuSound_Square, kFESound_StageSelect);
    cFE3DMenu* menu = Menu;
    menu->Wrap = 1;
    for (int i = 0; i < kNumFEVenues; i++) {
        tVenueRecord* record = &gVenueRecords[kFrontEndVenueOrder[i]];
        const char* name = record->Name;
        cFE3DWSingleLineText* item = new ("f3wsngltxt", 0)
            cFE3DWSingleLineText(this, menu, cAppMan::TheAppMan->TitleFont);
        VenueEntries[i] = item;
        item->setTextScale(kMenuTextScale);
        item->setAsciiString(name);
        item->HashName = bxStringHash(const_cast<char*>(name));
        item->ID = i;
        menu->addEntry(item);
    }
    enableUnlockedVenues();
    finishList();
    Menu->setSelectedByIndex(scene->Camera->VenuePlace);
    CameraSkippable = 0;
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onGainFocus__18cFE3DStateVenueSelP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateVenueSel::onGainFocus(cFE3DState* other)
{
    enableUnlockedVenues();
    cAppMan::TheAppMan->FE3D->Stage.showMedals(1);
    if (other && other->getStateType() == kScreen_CharacterModify) {
        BackFade = kFade_InAndOut;
    } else {
        BackFade = kFade_None;
    }
    cFE3DState::onGainFocus(other);
    showHelpText(Menu->Selected);
    cFE3DWidget* selected = Menu->Selected;
    if (selected) {
        cAppMan::TheAppMan->FE3D->Stage.showVenueMovie(selected->ID, selected->Enabled);
    }
    enterVenueSelect(&cAppMan::TheAppMan->FE3D->Stage);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onLoseFocus__18cFE3DStateVenueSelP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateVenueSel::onLoseFocus(cFE3DState* other)
{
    cAppMan::TheAppMan->FE3D->Stage.showMedals(0);
    for (int i = 0; i < kNumFEVenues; i++) {
        cAppMan::TheAppMan->FE3D->Stage.showVenueMovie(-1, 0);
    }
    cFE3DState::onLoseFocus(other);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onStartClosingBack__18cFE3DStateVenueSel);
#ifdef SKIP_ASM
void cFE3DStateVenueSel::onStartClosingBack()
{
    if (cAppMan::TheAppMan->FE3D->Mode == kFEMode_FreeRide) {
        cAppMan::TheAppMan->FE3D->Stage.returnToCharacterSelect();
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", formatWidgets__18cFE3DStateVenueSel);
#ifdef SKIP_ASM
void cFE3DStateVenueSel::formatWidgets()
{
    showHelpText(Menu->Selected);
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
        // One further, or from the last venue on to the first.
        if ((from < to && from == to - 1) || (to == 0 && (unsigned char)from == kNumFEVenues - 1)) {
            camera->moveToNextVenue(id);
        } else {
            camera->moveToPreviousVenue(id);
        }
    }
    cAppMan::TheAppMan->FE3D->Stage.showVenueMovie(next->ID, next->Enabled);
    showHelpText(next);
}
#endif

INCLUDE_RODATA("fe/fe3dstates_title", D_003B2B28);

INCLUDE_ASM("fe/fe3dstates_title", showHelpText__18cFE3DStateVenueSelP11cFE3DWidget);
#ifdef SKIP_ASM
// Says what the venue is like, or for a locked one what opens it.
void cFE3DStateVenueSel::showHelpText(cFE3DWidget* widget)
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
            copyText(text,
                LOCALE_getstr(getTextTable(), gGameData.getLockedVenueTextId(kVenuePipedream)));
        }
    } else if (track == kVenueUntracked) {
        if (gGameData.isCourseOpen(kGameModePracticeFreeride, kVenueUntracked)) {
            copyText(text, LOCALE_getstr(getTextTable(), kFEHelp_UntrackedUnlocked));
        } else {
            copyText(text,
                LOCALE_getstr(getTextTable(), gGameData.getLockedVenueTextId(kVenueUntracked)));
        }
    } else {
        switch (gGameData.Roster.Mode) {
        case kGameModePracticeFreeride:
        case kGameModePracticeTimedRace:
            formatText(text,
                LOCALE_getstr(getTextTable(), gGameData.getLockedVenueTextId(track)),
                LOCALE_getstr(getTextTable(), kSTRRaceOrShowoff));
            break;
        case kGameModePracticeRace:
        case kGameModeCircuitRace:
            formatText(text,
                LOCALE_getstr(getTextTable(), gGameData.getLockedVenueTextId(track)),
                LOCALE_getstr(getTextTable(), kEventRace));
            break;
        case kGameModePracticeShowoff:
        case kGameModeCircuitShowoff:
            formatText(text,
                LOCALE_getstr(getTextTable(), gGameData.getLockedVenueTextId(track)),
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
    cAppMan::TheAppMan->FE3D->Camera->showChosenVenue(widget->ID);
    cAppMan::TheAppMan->FE3D->Stage.openVenue(widget->ID);
    startFade(cAppMan::TheAppMan->TransitionMan, tRGB(0.0f, 0.0f, 0.0f), 1.0f, 10.0f, 0.0f, GM_BLEND_ALPHA);
    cFE3DState::onSelect(widget);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", createNextState__18cFE3DStateUserName);
#ifdef SKIP_ASM
cFE3DState* cFE3DStateUserName::createNextState()
{
    if (AcceptFollows) {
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
    cFE3DMenu* menu = Menu;
    cFE3DWSingleLineText* item = new ("f3wsngltxt", 0)
        cFE3DWSingleLineText(this, menu, cAppMan::TheAppMan->TitleFont);
    item->setTextScale(kMenuTextScale);
    item->setUnicodeStringByID(kFEUserName);
    menu->addEntry(item);
    Letters = new ("f3namEntry", 0) cFE3DWNameEntry(this, 0, 14);
    Letters->setFocusedColour(COLOUR_WHITE);
    Letters->setUnfocusedColour(COLOUR_WHITE);
    Letters->selectChar('e'); // the key that ends the name
    {
        t4Vector size;
        Letters->getSize(&size);
        Letters->setPosition((640.0f - size.Vector.X) * 0.5f, 300.0f - size.Vector.Y - 73.0f, 0.0f, 1.0f);
    }
    Letters->DrawLayer = 2;
    Letters->setSound(kNameEntrySound_Move, kFESound_LetterMove);
    Letters->setSound(kNameEntrySound_Select, kFESound_LetterChosen);
    Letters->setSound(kNameEntrySound_Back, kFESound_LetterChosen);
    {
        cFE3DIcon* icon = new ("f3namHILIGH", 0) cFE3DIcon(this, Letters);
        icon->setSize(getOverlayPicture(kFEPicture_LetterCursor)->Width * 1.1f,
            getOverlayPicture(kFEPicture_LetterCursor)->Height * 1.1f, 0.0f, 0.0f);
        tARGB colour(0.88f, 0.1f, 0.1f, 0.1f);
        icon->setTweenStart(kTween_Colour, reinterpret_cast<const t4Vector&>(colour));
        colour = COLOUR_WHITE;
        icon->setTween(kTween_Colour, reinterpret_cast<const t4Vector&>(colour), 30, kTweenRepeat_BackAndForth);
        icon->setActive(1);
        icon->setTexture(kFEPicture_LetterCursor);
        icon->setPictureFlags(PICTURE_CENTRED_X | PICTURE_CENTRED_Y);
        icon->DrawLayer = -1;
        Letters->setCursor(icon);
    }
    // The name typed so far, on a bar with an end on each side.
    cFE3DWGroup* group = MenuPanel;
    NameText = new ("f3usrName", 0)
        cFE3DWSingleLineText(this, group, cAppMan::TheAppMan->TitleFont);
    NameText->setAsciiString(Name);
    NameText->setTextScale(0.7f);
    NameText->setColour(COLOUR_YELLOW);
    NameText->DrawLayer = 2;
    NameText->setShadow(0);
    NameText->setPosition(320.0f, 100.0f, 0.0f, 1.0f);
    group->addToEnd(NameText);
    {
        cFE3DIcon* icon = new ("f3nameback1", 0) cFE3DIcon(this, group);
        icon->setColour(tARGB(0.7f, 0.4781f, 0.4781f, 0.4781f));
        icon->setSize(245.0f, 30.0f, 0.0f, 0.0f);
        icon->setPictureFlags(PICTURE_CENTRED_X);
        icon->setPosition(320.0f, 94.0f, 0.0f, 1.0f);
        icon->DrawLayer = 1;
        group->addToEnd(icon);
        icon = new ("f3nameback2", 0) cFE3DIcon(this, group);
        icon->setTexture(kFEPicture_NameEdge);
        icon->setColour(tARGB(0.7f, 0.3f, 0.3f, 0.3f));
        icon->setSize(getOverlayPicture(kFEPicture_NameEdge)->Width, 30.0f, 0.0f, 0.0f);
        icon->setPictureFlags(PICTURE_FROM_RIGHT);
        icon->setPosition(197.5f, 94.0f, 0.0f, 1.0f);
        icon->DrawLayer = 1;
        group->addToEnd(icon);
        icon = new ("f3nameback3", 0) cFE3DIcon(this, group);
        icon->setTexture(kFEPicture_NameEdge);
        icon->setColour(tARGB(0.7f, 0.3f, 0.3f, 0.3f));
        icon->setSize(getOverlayPicture(kFEPicture_NameEdge)->Width, 30.0f, 0.0f, 0.0f);
        icon->setPictureFlags(PICTURE_MIRRORED);
        icon->setPosition(442.5f, 94.0f, 0.0f, 1.0f);
        icon->DrawLayer = 1;
        group->addToEnd(icon);
    }
    MenuPanel->addToEnd(Letters);
    finishList();
    setFocusedWidget(Letters);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onGainFocus__18cFE3DStateUserNameP10cFE3DState);
#ifdef SKIP_ASM
// Does not match yet, see doc/problematic_functions.md
void cFE3DStateUserName::onGainFocus(cFE3DState* other)
{
    sprintf(Name,
        reinterpret_cast<const char*>(gGameData.getPlayerName(*gGameData.getSlotIdPointer(UserNum))));
    t4Vector size;
    NameText->getSize(&size);
    NameText->setPosition((640.0f - size.Vector.X) * 0.5f, NameText->Position.Vector.Y, 0.0f, 1.0f);
    ReplaceName = 1;
    cFE3DState::onGainFocus(other);
    if (cAppMan::TheAppMan->FE3D->goesToRiderSetup()) {
        finishClosing();
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onBack__18cFE3DStateUserNameP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateUserName::onBack(cFE3DWidget* widget)
{
    sprintf(Name,
        reinterpret_cast<const char*>(gGameData.getPlayerName(*gGameData.getSlotIdPointer(UserNum))));
    t4Vector size;
    NameText->getSize(&size);
    NameText->setPosition((640.0f - size.Vector.X) * 0.5f, NameText->Position.Vector.Y, 0.0f, 1.0f);
    cFE3DState::onBack(widget);
}
#endif

INCLUDE_ASM("fe/fe3dstates_title", onSelect__18cFE3DStateUserNameP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateUserName::onSelect(cFE3DWidget* widget)
{
    int key = Letters->getSelectedChar();
    if (key == 'd') {
        int length = libc__strlen(Name);
        if (length > 0) {
            Name[length - 1] = 0;
        }
        t4Vector size;
        NameText->getSize(&size);
        NameText->setPosition((640.0f - size.Vector.X) * 0.5f, NameText->Position.Vector.Y, 0.0f, 1.0f);
        ReplaceName = 0;
    } else if (key == 'e') {
        gGameData.setPlayerName(*gGameData.getSlotIdPointer(UserNum), Name);
        if (AcceptFollows) {
            startClosingForward();
        } else {
            startClosingBack();
        }
    } else {
        int length = libc__strlen(Name);
        if (ReplaceName) {
            length = 0;
        }
        ReplaceName = 0;
        if (length < 9) {
            Name[length] = key;
            Name[length + 1] = 0;
            t4Vector size;
            NameText->getSize(&size);
            NameText->setPosition((640.0f - size.Vector.X) * 0.5f, NameText->Position.Vector.Y, 0.0f, 1.0f);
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

INCLUDE_ASM("fe/fe3dstates_title", setAcceptFollows__18cFE3DStateUserNamei);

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


float kDVDSongTextScale = 0.8f;
float kDVDRiderTextScale = 0.9f;
float kDVDDemoTextScale = 0.9f;
