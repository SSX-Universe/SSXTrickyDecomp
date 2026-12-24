// Descriptive file name (the real one isn't known).
#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#include "ai/motionstates.h"
#include "fe/fe3dstates_character.h"
#include "video/videoplayer.h"
#include "video/videostreamman.h"
#include "fe/fe3dsound.h"
#include "fe/fe3dtextentry.h"
#endif
#include "fe/fe3dstates_title.h"
#include "fe/fe3dstatevideo.h"
#include "render/pictureman.h"
#include "realmem.h"
#include "stdio.h"
#ifdef SKIP_ASM
#include "ui/overlaydefaults.h"
#include "ui/overlayman_callees.h"
#include "ui/overlaycolours.h"
#include "main/textids.h"
#endif

INCLUDE_ASM("fe/fe3dstates_character", __25cFE3DStateCharacterSelect);
#ifdef SKIP_ASM
cFE3DStateCharacterSelect::cFE3DStateCharacterSelect()
{
    for (int i = 0; i < 4; i++) {
        StatBars[i] = 0;
        StatTexts[i] = 0;
    }
    StatNames[0] = kCharTitleEdging;
    StatNames[1] = kCharTitleSpeed;
    StatNames[2] = kCharTitleStability;
    StatNames[3] = kCharTitleTricks;
    StatGroup = 0;
}
#endif

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF4B0);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF4C0);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF4F0);

INCLUDE_ASM("fe/fe3dstates_character", createNextState__25cFE3DStateCharacterSelect);
#ifdef SKIP_ASM
cFE3DState* cFE3DStateCharacterSelect::createNextState()
{
    cFE3DState* next;
    if (cAppMan::TheAppMan->FE3D->Mode == kFEMode_WorldCircuit) {
        next = new ("f3stcharmod", 0) cFE3DStateUserName;
        static_cast<cFE3DStateUserName*>(next)->AcceptFollows = 1;
    } else {
        next = new ("f3stcharaccpt", 0) cFE3DStateCharacterAccept;
    }
    next->setAllCtrlBits(getCtrlBitMask());
    next->setCurrentCtrl(getCurrentCtrl());
    next->setUserNum(getUserNum());
    return next;
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", updateLocks__25cFE3DStateCharacterSelect);
#ifdef SKIP_ASM
void cFE3DStateCharacterSelect::updateLocks()
{
    for (int i = 0; i < RIDER_COUNT; i++) {
        int character = cAppMan::TheAppMan->FE3D->getCharacterAt(i);
        CharacterItems[i]->setEnabled(gGameData.isRiderOpen(character));
    }
}
#endif

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF520);

INCLUDE_ASM("fe/fe3dstates_character", onCreateScreen__25cFE3DStateCharacterSelect);
#ifdef SKIP_ASM
// 98.7%, see doc/problematic_functions.md
void cFE3DStateCharacterSelect::onCreateScreen()
{
    createScreen(105.0f, UserNum == 0 ? kFETitleSelectChar1 : kFETitleSelectChar2,
        kCommand_Select | kCommand_Previous | kCommand_Options);
    Menu->setSound(kMenuSound_Move, kFESound_StageMove);
    Menu->setSound(kMenuSound_Refused, kFESound_StageRefused);
    Menu->setSound(kMenuSound_CircleRefused, kFESound_StageRefused);
    Menu->setSound(kMenuSound_Select, kFESound_StageSelect);
    Menu->setSound(kMenuSound_Back, kFESound_StageBack);
    Menu->setSound(kMenuSound_Circle, kFESound_StageSelect);
    Menu->setSound(kMenuSound_Square, kFESound_StageSelect);
    cFE3DMenu* menu = Menu;
    menu->setWrap(1);
    for (int i = 0; i < RIDER_COUNT; i++) {
        int character = cAppMan::TheAppMan->FE3D->getCharacterAt(i);
        cFE3DWSingleLineText* item = new ("f3wsngltxt", 0)
            cFE3DWSingleLineText(this, 0, cAppMan::TheAppMan->TitleFont);
        CharacterItems[i] = item;
        item->setTextScale(kMenuTextScale);
        item->setAsciiString(riderRecord(character).Name);
        item->ID = i;
        menu->addEntry(item);
        RiderRecords[i] = &riderRecord(character);
    }
    updateLocks();
    StatGroup = new ("f3CHARattribGroup", 0) cFE3DWGroup(this, BottomPanel);
    static_cast<cFE3DWGroup*>(BottomPanel)->addToEnd(StatGroup);
    for (int i = 0; i < 4; i++) {
        float y = i * 15.0f + 45.0f;
        cFE3DWGroup* group = StatGroup;
        cFE3DWTextEntry* entry = new ("f3wtxtentry", 0) cFE3DWTextEntry(this, group, cAppMan::TheAppMan->MenuFont);
        cFE3DProgressBar* bar = new ("f3bar", 0) cFE3DProgressBar(this, entry);
        entry->setWidget(bar);
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setTextScale(0.7f);
        entry->setPosition(170.0f, y, 0.0f, 1.0f);
        entry->EntryAlignment = kAlignRight;
        entry->WidgetAlignment = kAlignLeft;
        entry->setText(StatNames[i]);
        entry->Entry->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setShadow(1);
        entry->setDrawLayer(3);
        entry->Spacing = 8.0f;
        bar->setEmptyPicture(kFEPicture_BarEmpty);
        bar->setEndPicture(kFEPicture_BarEnd);
        bar->setFilledPicture(kFEPicture_BarFilled);
        bar->setFilledTileUV(100.0f, 1.0f);
        bar->setSize(250.0f, 10.0f, 0.0f, 0.0f);
        bar->setMaximum(100.0f);
        bar->setValue(0.0f);
        bar->setLimitColour(tARGB(1.0f, 1.0f, 0.0f, 0.0f));
        entry->format();
        cFE3DWBufferedSingleLineText* value = new ("f3wsngltxt", 0)
            cFE3DWBufferedSingleLineText(this, group, cAppMan::TheAppMan->MenuFont);
        value->setAsciiString("10/100");
        value->setTextScale(0.7f);
        value->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        value->setDrawLayer(3);
        value->setShadow(1);
        value->setPosition(
            450.0f, y - cAppMan::TheAppMan->MenuFont->MaxCharHeight * value->getTextScale() * 0.5f, 0.0f, 1.0f);
        StatBars[i] = bar;
        StatTexts[i] = value;
        group->addToEnd(entry);
        group->addToEnd(value);
    }
    cFE3DWGroup* group = StatGroup;
    float width = getOverlay(kFEPicture_Rank)->ScaleX;
    float height = getOverlay(kFEPicture_Rank)->ScaleY;
    cFE3DWSingleLineText* status = new ("f3charstatus", 0)
        cFE3DWSingleLineText(this, group, cAppMan::TheAppMan->MenuFont);
    status->setShadow(1);
    status->setAsciiString("ZZZZZZZZ");
    status->setTextScale(0.8f);
    status->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    {
        t4Vector size;
        status->getSize(&size);
        status->setPosition(250.0f, 75.0f - height - size.Vector.Y - 5.0f, 0.0f, 1.0f);
    }
    status->setVisible(false);
    status->setDrawLayer(3);
    group->addToEnd(status);
    RankName = status;
    cFE3DWTextEntry* rank = new ("f3rdrranktxt", 0) cFE3DWTextEntry(this, group, cAppMan::TheAppMan->MenuFont);
    RankLabel = rank;
    rank->setText(kFERiderRanking);
    RankLabel->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    static_cast<cFE3DWSingleLineText*>(RankLabel->Entry)->setTextScale(0.8f);
    static_cast<cFE3DWSingleLineText*>(RankLabel->Entry)->setShadow(1);
    RankLabel->setVisible(false);
    RankLabel->EntryAlignment = kAlignRight;
    RankLabel->setPosition(250.0f - width - 6.0f, 75.0f, 0.0f, 1.0f);
    RankLabel->setDrawLayer(3);
    RankLabel->format();
    group->addToEnd(RankLabel);
    for (int i = 0; i < 10; i++) {
        cFE3DIcon* icon = new ("f3charrankICN", 0) cFE3DIcon(this, group);
        icon->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        icon->setPosition(i * (width + 6.0f) + 250.0f, 75.0f, 0.0f, 1.0f);
        icon->setSize(width, height, 0.0f, 0.0f);
        icon->setTexture(kFEPicture_Rank);
        icon->setPictureFlags(PICTURE_CENTRED_X | PICTURE_CENTRED_Y);
        icon->setVisible(false);
        icon->setDrawLayer(4);
        group->addToEnd(icon);
        RankIcons[i] = icon;
    }
    cFE3DIcon* current = new ("f3currRankICN", 0) cFE3DIcon(this, group);
    current->setTexture(kFEPicture_Plain);
    RankMarker = current;
    current->setPosition(250.0f, 73.0f, 0.0f, 1.0f);
    RankMarker->setSize(3.0f, getOverlay(kFEPicture_RankReached)->ScaleY + 9.0f, 0.0f, 0.0f);
    RankMarker->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
    RankMarker->setPictureFlags(PICTURE_CENTRED_X | PICTURE_CENTRED_Y);
    RankMarker->setVisible(false);
    RankMarker->setDrawLayer(3);
    group->addToEnd(RankMarker);
    BoardType = new ("f3boadType", 0) cFE3DWSingleLineText(this, BottomPanel, cAppMan::TheAppMan->MenuFont);
    BoardType->setTextScale(kBoardTypeTextScale);
    BoardType->setDrawLayer(8);
    BoardType->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    BoardType->setShadow(1);
    BoardType->setPosition(kBoardTypeLeft, 18.0f, 0.0f, 1.0f);
    BoardType->setAsciiString("");
    static_cast<cFE3DWGroup*>(BottomPanel)->addToEnd(BoardType);
    finishList();
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", onGainFocus__25cFE3DStateCharacterSelectP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateCharacterSelect::onGainFocus(cFE3DState* other)
{
    updateLocks();
    CameraSkippable = 0;
    int player = UserNum;
    cFE3D* scene = cAppMan::TheAppMan->FE3D;
    int selected;
    if (scene->goesToRiderSetup()) {
        selected = scene->findCharacterPlace(gGameData.getRiderId(*gGameData.getSlotIdPointer(player)));
    } else {
        selected = (scene->PlayerChoices + player)->Shown;
    }
    Menu->setSelectedByIndex(selected);
    showCharactersAround(scene, player, scene->NumPlayers, selected);
    showStats(Menu->Selected);
    cFE3DCameraCombined* camera = scene->Camera;
    cListNode* entry = Menu->Selected;
    if (cAppMan::TheAppMan->FE3D->goesToRiderSetup()) {
        camera->showChosenCharacter(entry->ID);
    } else {
        camera->showCharacter(entry->ID);
    }
    if (other->getStateType() == kScreen_CharacterModify && other->UserNum < UserNum) {
        for (int i = 0; i < RIDER_COUNT; i++) {
            scene->Characters[i]->takeLooks(UserNum);
        }
        getChosenCharacter(scene, player);
    }
    for (int i = 0; i < RIDER_COUNT; i++) {
        if (cAppMan::TheAppMan->FE3D->goesToRiderSetup() && i == selected) {
            scene->Characters[i]->setAnim(kCharacterAnim_Transition);
        } else {
            scene->Characters[i]->setAnim(kCharacterAnim_Init);
        }
    }
    scene->Sound->enableScriptEvents(1);
    if (!cAppMan::TheAppMan->FE3D->goesToRiderSetup()) {
        enterCharacterSelect(&scene->Stage);
    }
    cFE3DState::onGainFocus(other);
    if (cAppMan::TheAppMan->FE3D->goesToRiderSetup()) {
        finishClosing();
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", formatWidgets__25cFE3DStateCharacterSelect);
#ifdef SKIP_ASM
void cFE3DStateCharacterSelect::formatWidgets()
{
    cFE3DState::formatWidgets();
    showStats(Menu->Selected);
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", showStats__25cFE3DStateCharacterSelectP9cListNode);
#ifdef SKIP_ASM
void cFE3DStateCharacterSelect::showStats(cListNode* cursor)
{
    cFE3D* scene = cAppMan::TheAppMan->FE3D;
    int character = scene->getCharacterAt(cursor->ID);
    if (static_cast<cFE3DWidget*>(cursor)->Enabled) {
        int player = UserNum;
        gGameData.setupSlot(player, -1, character);
        int id = *gGameData.getSlotIdPointer(player);
        tRiderStat stats[4];
        gGameData.getStatsWithBoard(id, getChosenCharacter(scene, player)->getBoard(), stats);
        for (int i = 0; i < 4; i++) {
            StatBars[i]->setWidth(stats[i].Total * 5.0f);
            StatBars[i]->setMaximum(stats[i].Total);
            StatBars[i]->setValue(stats[i].Current);
            StatBars[i]->setFilledTileUV(stats[i].Total, 1.0f);
            StatBars[i]->setUpperLimit(static_cast<float>(stats[i].Current) + static_cast<float>(stats[i].BoardBonus));
            char text[16];
            sprintf(text, "%d/%d", stats[i].Current + stats[i].BoardBonus, stats[i].Total);
            StatTexts[i]->setAsciiString(text);
        }
        int level = gGameData.getRank(id);
        for (int i = 0; i < 10; i++) {
            if (i != level) {
                RankIcons[i]->Texture = kFEPicture_Rank;
            } else {
                RankIcons[i]->Texture = kFEPicture_RankReached;
            }
        }
        float x = RankIcons[level]->Position.Vector.X;
        RankMarker->setPosition(x, RankMarker->Position.Vector.Y, 0.0f, 1.0f);
        t4Vector size;
        RankName->setUnicodeStringByID(gGameData.getRankTextId(id));
        RankName->getSize(&size);
        RankName->setPosition(x - size.Vector.X * 0.5f, RankName->Position.Vector.Y, 0.0f, 1.0f);
        int name = gGameData.getRankTextId(id);
        int count = 9 - gGameData.getRank(id);
        float right = RankIcons[count]->Position.Vector.X;
        RankName->setUnicodeStringByID(name);
        RankName->getSize(&size);
        RankName->setPosition(right - size.Vector.X * 0.5f, RankName->Position.Vector.Y, 0.0f, 1.0f);
        tARGB from(1.0f, 0.953f, 0.729f, 0.106f);
        tARGB to(1.0f, 1.0f, 0.0f, 0.0f);
        for (int i = 0; i <= count; i++) {
            float fraction = i / 10.0f;
            tARGB colour(from.A + (to.A - from.A) * fraction,
                          from.R + (to.R - from.R) * fraction,
                          from.G + (to.G - from.G) * fraction,
                          from.B + (to.B - from.B) * fraction);
            RankIcons[i]->setColour(colour);
            RankIcons[i]->Texture = kFEPicture_RankReached;
        }
        for (int i = count + 1; i < 10; i++) {
            RankIcons[i]->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
            RankIcons[i]->Texture = kFEPicture_Rank;
        }
        RankMarker->setPosition(right, RankMarker->Position.Vector.Y, 0.0f, 1.0f);
        StatGroup->setVisible(true);
        setText(HelpText, "");
    } else {
        StatGroup->setVisible(false);
        int i;
        for (i = 0; i < RIDER_COUNT; i++) {
            if (kFrontEndRiderOrder[i] == character) {
                break;
            }
        }
        int names[] = {
            kFEHelp_LockedChar1, kFEHelp_LockedChar2, kFEHelp_LockedChar3, kFEHelp_LockedChar4, kFEHelp_LockedChar5,
            kFEHelp_LockedChar6, kFEHelp_LockedChar7, kFEHelp_LockedChar8,
        };
        i -= 4;
        setTextByID(HelpText, names[i]);
    }
    HelpText->format();
    int kind;
    switch (riderBoard(character, 0).Kind) {
    case kBoard_BX:
    default:
        kind = kCharBoardBX;
        break;
    case kBoard_Freestyle:
        kind = kCharBoardFreestyle;
        break;
    case kBoard_Alpine:
        kind = kCharBoardAlpine;
        break;
    }
    BoardType->setUnicodeStringByID(kind);
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", onUpdate__25cFE3DStateCharacterSelect);
#ifdef SKIP_ASM
void cFE3DStateCharacterSelect::onUpdate()
{
    if (StatGroup->Visible) {
        if (SwapCountdown == 0) {
            if (RankName->Visible) {
                RankName->setVisible(false);
                RankLabel->setVisible(false);
                for (int i = 0; i < 10; i++) {
                    RankIcons[i]->setVisible(false);
                    RankMarker->setVisible(false);
                }
                for (int i = 0; i < 4; i++) {
                    StatBars[i]->Parent->setVisible(true);
                    StatTexts[i]->setVisible(true);
                }
                SwapCountdown = 270;
            } else {
                RankName->setVisible(true);
                RankLabel->setVisible(true);
                for (int i = 0; i < 10; i++) {
                    RankIcons[i]->setVisible(true);
                    RankMarker->setVisible(true);
                }
                for (int i = 0; i < 4; i++) {
                    StatBars[i]->Parent->setVisible(false);
                    StatTexts[i]->setVisible(false);
                }
                SwapCountdown = 120;
            }
        }
        SwapCountdown--;
    }
    cFE3DState::onUpdate();
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", onStartClosingBack__25cFE3DStateCharacterSelect);
#ifdef SKIP_ASM
void cFE3DStateCharacterSelect::onStartClosingBack()
{
    if (UserNum == 0) {
        cAppMan::TheAppMan->FE3D->Stage.returnToModeSelect();
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", onSelectionChange__25cFE3DStateCharacterSelectP11cFE3DWidgetT1);
#ifdef SKIP_ASM
void cFE3DStateCharacterSelect::onSelectionChange(cFE3DWidget* previous, cFE3DWidget* next)
{
    cFE3DState::onSelectionChange(previous, next);
    next->setActive(1);
    if (previous) {
        previous->setActive(0);
    }
    if (RankName->Visible) {
        SwapCountdown = 0x78;
    } else {
        SwapCountdown = 270;
    }
    if (previous) {
        int id = next->ID;
        cFE3D* scene = cAppMan::TheAppMan->FE3D;
        tFE3DStage* stage = &scene->Stage;
        showCharactersAround(scene, UserNum, scene->NumPlayers, id);
        showStats(next);
        sayCharacter(stage, cAppMan::TheAppMan->FE3D->getCharacterAt(next->ID));
        scene->Camera->moveToCharacter(id);
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", onSelect__25cFE3DStateCharacterSelectP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateCharacterSelect::onSelect(cFE3DWidget* widget)
{
    for (int i = 0; i < 2; i++) {
        if (isSelectKey(cAppMan::TheAppMan->FE3D->Inputs[i])) {
            CurrentCtrl = i + 1;
            gGameData.setSlotId(UserNum, i);
            CtrlBits = 0;
            setCtrlBitsByCtrlIndex(i);
        }
    }
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_None);
    CameraSkippable = 1;
    cFE3D* scene = cAppMan::TheAppMan->FE3D;
    int player = UserNum;
    scene->setChosenCharacter(player, widget->ID);
    getChosenCharacter(scene, player)->setAnim(kCharacterAnim_Transition);
    scene->Camera->showChosenCharacter(widget->ID);
    startClosingForward();
}
#endif

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF548);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF558);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF560);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF568);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF578);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF588);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF598);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF5A8);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF5B8);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF5C8);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF5D0);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF5D8);

INCLUDE_ASM("fe/fe3dstates_character", createNextState__25cFE3DStateCharacterModify);
#ifdef SKIP_ASM
cFE3DState* cFE3DStateCharacterModify::createNextState()
{
    cFE3DState* next = 0;
    cFE3D* scene = cAppMan::TheAppMan->FE3D;
    int id = Menu->Selected->ID;
    if (id == kModifyEntry_Continue) {
        if (UserNum + 1 == scene->NumPlayers) {
            if (scene->Mode == kFEMode_FreeRide) {
                next = new ("f3stvenuesel", 0) cFE3DStateVenueSel;
            } else if (scene->Mode == kFEMode_TrickTutorial) {
                scene->Sound->stopSpeech();
                cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_None);
                scene->startRace();
            } else {
                next = new ("f3steventsel", 0) cFE3DStateEventSel;
            }
        } else {
            char player = getUserNum() + 1;
            next = scene->createCharacterSelect(this);
            next->UserNum = player;
            char pad = CtrlBits;
            if (pad == 1) {
                gGameData.setSlotId(player, 1);
                pad = -2;
            } else {
                gGameData.setSlotId(player, 0);
                pad = ~pad;
            }
            next->CtrlBits = pad;
        }
    } else {
        switch (id) {
        case kModifyEntry_UserName:
            scene->Sound->sayLine(kFELine_UserName);
            next = new ("f3stusrname", 0) cFE3DStateUserName;
            next->setAllCtrlBits(getCtrlBitMask());
            next->setCurrentCtrl(getCurrentCtrl());
            next->setUserNum(getUserNum());
            static_cast<cFE3DStateUserName*>(next)->AcceptFollows = 0;
            break;
        case kModifyEntry_TrickBook:
            scene->Sound->sayLine(kFELine_TrickBook);
            next = new ("f3sttkbk", 0) cFE3DStateTrickBook;
            next->setAllCtrlBits(getCtrlBitMask());
            next->setUserNum(getUserNum());
            next->setCurrentCtrl(getCurrentCtrl());
            break;
        case kModifyEntry_RiderProfile:
            scene->Sound->sayLine(kFELine_RiderProfile);
            next = new ("f3stprofile", 0) cFE3DStateRiderProfile;
            next->setAllCtrlBits(getCtrlBitMask());
            next->setUserNum(getUserNum());
            next->setCurrentCtrl(getCurrentCtrl());
            break;
        case kModifyEntry_Board:
            scene->Sound->sayLine(kFELine_Board);
            next = new ("f3stboard", 0) cFE3DStateCustomBoard;
            next->setAllCtrlBits(getCtrlBitMask());
            next->setUserNum(getUserNum());
            next->setCurrentCtrl(getCurrentCtrl());
            break;
        case kModifyEntry_Outfit:
            scene->Sound->sayLine(kFELine_Outfit);
            next = new ("f3stoutfit", 0) cFE3DStateCustomBody;
            next->setAllCtrlBits(getCtrlBitMask());
            next->setUserNum(getUserNum());
            next->setCurrentCtrl(getCurrentCtrl());
            break;
        default:
            return 0;
        }
    }
    return next;
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", onCreateScreen__25cFE3DStateCharacterModify);
#ifdef SKIP_ASM
void cFE3DStateCharacterModify::onCreateScreen()
{
    createMenuScreen(314.0f, UserNum == 0 ? kFETitleSetupChar1 : kFETitleSetupChar2,
        kCommand_Select | kCommand_Previous | kCommand_Options);
    static const int ids[] = { kFEContinue, kFEOutfit, kFEBoard, kFERiderProfile, kFETrickBook, kFEUserName };
    cFE3DMenu* menu = Menu;
    for (int i = 0; i < static_cast<int>(sizeof(ids) / sizeof(ids[0])); i++) {
        cFE3DWSingleLineText* item = new ("f3wsngltxt", 0)
            cFE3DWSingleLineText(this, menu, cAppMan::TheAppMan->TitleFont);
        item->setTextScale(kMenuTextScale);
        item->setUnicodeStringByID(ids[i]);
        item->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        item->ID = i;
        menu->addEntry(item);
    }
    finishList();
    BackFade = kFade_None;
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", onGainFocus__25cFE3DStateCharacterModifyP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateCharacterModify::onGainFocus(cFE3DState* other)
{
    if (other->getStateType() == kScreen_TrickBook && cAppMan::TheAppMan->FE3D->Mode == kFEMode_TrickTutorial
        && !static_cast<cFE3DStateTrickBook*>(other)->Left) {
        cAppMan::TheAppMan->FE3D->startRace();
        return;
    }
    cFE3D* scene = cAppMan::TheAppMan->FE3D;
    enterCharacterModify(&scene->Stage);
    char player = UserNum;
    char character = (scene->PlayerChoices + player)->Shown;
    showCharactersAround(cAppMan::TheAppMan->FE3D, player, scene->NumPlayers, character);
    scene->Camera->showCharacterToModify(character);
    if (other) {
        if (other->UserNum != player) {
            if (other->getStateType() == kScreen_CharacterSelect) {
                for (int i = 0; i < RIDER_COUNT; i++) {
                    scene->Characters[i]->takeLooks(player);
                }
            }
            scene->Characters[character]->setAnim(kCharacterAnim_Cycle);
        }
    }
    cFE3DState::onGainFocus(other);
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", onClosedForward__25cFE3DStateCharacterModify);
#ifdef SKIP_ASM
void cFE3DStateCharacterModify::onClosedForward()
{
    if (Menu->Selected->ID == kModifyEntry_Continue) {
        cFE3D* scene = cAppMan::TheAppMan->FE3D;
        if (UserNum + 1 == scene->NumPlayers) {
            if (scene->Mode != kFEMode_TrickTutorial) {
                scene->Sound->enableScriptEvents(0);
                cAppMan::TheAppMan->FE3D->Stage.openVenueSelect();
            }
        }
    }
}
#endif

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF618);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF628);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF638);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF648);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF658);

INCLUDE_RODATA("fe/fe3dstates_character", jtbl_003AF670);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF688);

INCLUDE_ASM("fe/fe3dstates_character", onSelectionChange__25cFE3DStateCharacterModifyP11cFE3DWidgetT1);
#ifdef SKIP_ASM
void cFE3DStateCharacterModify::onSelectionChange(cFE3DWidget* previous, cFE3DWidget* next)
{
    cFE3DState::onSelectionChange(previous, next);
    switch (next->ID) {
    case kModifyEntry_Outfit:
        setTextByID(HelpText, kFEHelp_ModifyOutfit);
        sayCustomBodyLine(&cAppMan::TheAppMan->FE3D->Stage);
        break;
    case kModifyEntry_Board:
        setTextByID(HelpText, kFEHelp_ModifyBoard);
        sayCustomBoardLine(&cAppMan::TheAppMan->FE3D->Stage);
        break;
    case kModifyEntry_RiderProfile:
        setTextByID(HelpText, kFEHelp_RiderProfile);
        sayRiderProfileLine(&cAppMan::TheAppMan->FE3D->Stage);
        break;
    case kModifyEntry_TrickBook:
        setTextByID(HelpText, kFEHelp_TrickBook);
        sayTrickBookLine(&cAppMan::TheAppMan->FE3D->Stage);
        break;
    case kModifyEntry_UserName:
        setTextByID(HelpText, kFEHelp_UserName);
        sayUserNameLine(&cAppMan::TheAppMan->FE3D->Stage);
        break;
    case kModifyEntry_Continue:
        cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_None);
        setTextByID(HelpText, kFEHelp_AcceptCharacter);
        break;
    }
    HelpText->format();
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", onSelect__25cFE3DStateCharacterModifyP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateCharacterModify::onSelect(cFE3DWidget* widget)
{
    ForwardFade = widget->ID == kModifyEntry_Continue;
    cFE3DState::onSelect(widget);
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", createNextState__25cFE3DStateCharacterAccept);
#ifdef SKIP_ASM
cFE3DState* cFE3DStateCharacterAccept::createNextState()
{
    // Starts at 0 as in cFE3DStateCharacterModify's: retail goes on with a second copy of the new state, which needs it.
    cFE3DState* next = 0;
    next = new ("f3stusrname", 0) cFE3DStateCharacterModify;
    next->setAllCtrlBits(getCtrlBitMask());
    next->setCurrentCtrl(getCurrentCtrl());
    next->setUserNum(getUserNum());
    return next;
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", onCreateScreen__25cFE3DStateCharacterAccept);
#ifdef SKIP_ASM
void cFE3DStateCharacterAccept::onCreateScreen()
{
    createScreen(105.0f, UserNum == 0 ? kFETitleSetupChar1 : kFETitleSetupChar2,
        kCommand_Select | kCommand_Previous | kCommand_Options);
    static const int ids[] = { kFEContinue };
    cFE3DMenu* menu = Menu;
    for (int i = 0; i < static_cast<int>(sizeof(ids) / sizeof(ids[0])); i++) {
        cFE3DWSingleLineText* item = new ("f3wsngltxt", 0)
            cFE3DWSingleLineText(this, menu, cAppMan::TheAppMan->TitleFont);
        item->setTextScale(kMenuTextScale);
        item->setUnicodeStringByID(ids[i]);
        item->ID = i;
        menu->addEntry(item);
    }
    finishList();
    BackFade = kFade_InAndOut;
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", onGainFocus__25cFE3DStateCharacterAcceptP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateCharacterAccept::onGainFocus(cFE3DState* other)
{
    cFE3D* scene = cAppMan::TheAppMan->FE3D;
    enterCharacterAccept(&scene->Stage);
    scene->Sound->enableScriptEvents(1);
    showHelpText(Menu->Selected);
    cFE3DState::onGainFocus(other);
    if (gGameData.NextScreen == NEXT_RIDER_SETUP) {
        gGameData.NextScreen = NEXT_FRONT_END;
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", onLoseFocus__25cFE3DStateCharacterAcceptP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateCharacterAccept::onLoseFocus(cFE3DState* other)
{
    cFE3D* scene = cAppMan::TheAppMan->FE3D;
    char index = UserNum;
    char* value = gGameData.getSlotIdPointer(index);
    getChosenCharacter(scene, index)->applyLooks(*value);
    scene->Sound->enableScriptEvents(0);
    cFE3DState::onLoseFocus(other);
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", onSelectionChange__25cFE3DStateCharacterAcceptP11cFE3DWidgetT1);
#ifdef SKIP_ASM
void cFE3DStateCharacterAccept::onSelectionChange(cFE3DWidget* previous, cFE3DWidget* next)
{
    showHelpText(next);
    cFE3DState::onSelectionChange(previous, next);
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", onSelect__25cFE3DStateCharacterAcceptP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateCharacterAccept::onSelect(cFE3DWidget* widget)
{
    cFE3D* scene = cAppMan::TheAppMan->FE3D;
    int player = UserNum;
    gGameData.getSlotIdPointer(player);
    getChosenCharacter(scene, player);
    if (UserNum == scene->NumPlayers - 1) {
        gGameData.saveRecords();
        gGameData.applyOptions();
    }
    cFE3DState::onSelect(widget);
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", showHelpText__25cFE3DStateCharacterAcceptP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateCharacterAccept::showHelpText(cFE3DWidget* widget)
{
    setTextByID(HelpText, kFEHelp_ModifyCharacter);
    HelpText->format();
}
#endif

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF6B8);

INCLUDE_ASM("fe/fe3dstates_character", showPage__19cFE3DStateTrickBooki);
#ifdef SKIP_ASM
void cFE3DStateTrickBook::showPage(int index)
{
    if (Page == index) {
        return;
    }
    setFocusedWidget(0);
    Page = index;
    if (index >= 0 && index < kNumTrickPages) {
        int file;
        switch (gGameData.getRiderId(*gGameData.getSlotIdPointer(UserNum))) {
        case RIDER_EDDIE:
            file = 0x60;
            break;
        case RIDER_KAORI:
            file = 0x108;
            break;
        case RIDER_LUTHER:
            file = 0xD0;
            break;
        case RIDER_MAC:
            file = 0x140;
            break;
        case RIDER_MOBY:
            file = 0x178;
            break;
        case RIDER_ZOE:
            file = 0x1B0;
            break;
        case RIDER_JP:
            file = 0x98;
            break;
        case RIDER_ELISE:
            file = 0x28;
            break;
        case RIDER_PSYMON:
            file = 0x1E8;
            break;
        case RIDER_SEEIAH:
            file = 0x220;
            break;
        case RIDER_BRODI:
            file = 0x258;
            break;
        case RIDER_MARISOL:
            file = 0x290;
            break;
        }
        static_cast<cPictureMan*>(cAppMan::TheAppMan->Pictures)->loadTrickPagePictures(file + index, 1);
        Loading = kTrickBookLoad_Page;
        int first = index * kTricksPerPage + 6;
        Unknown5C = file + first;
        NumTricks = kTricksPerPage;
        TrickPicture->Texture = kFEPicture_Plain;
        TrickPicture->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        for (int i = 0; i < kTricksPerPage; i++) {
            cFE3DIcon* entry = static_cast<cFE3DIcon*>(TrickList->getByIndex(i));
            entry->Texture = kFEPicture_Plain;
            entry->resetActivity();
            entry->TweenReversed = 0;
            entry->TweenTime = 0;
            entry->setVisible(false);
        }
        tARGB colour;
        getScoreColourAt(index, &colour);
        TrickNameBack->setColour(colour);
        showPageTotal(index);
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", showPageTotal__19cFE3DStateTrickBooki);
#ifdef SKIP_ASM
void cFE3DStateTrickBook::showPageTotal(int count)
{
    tTrickBook* slot =
        gGameData.getTrickBook(*gGameData.getSlotIdPointer(UserNum));
    int total = slot->countDoneOnPage(count);
    t4Vector size;
    unsigned short text[56];
    formatText(text, LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kTT_numtricks), total,
        NumTricks);
    TotalText->setUnicodeString(text);
    TotalText->getSize(&size);
    TotalText->setPosition((640.0f - size.Vector.X) * 0.5f, TotalText->Position.Vector.Y, 0.0f, 1.0f);
}
#endif

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF6F0);

INCLUDE_ASM("fe/fe3dstates_character", onCreateScreen__19cFE3DStateTrickBook);
#ifdef SKIP_ASM
void cFE3DStateTrickBook::onCreateScreen()
{
    // The menu's entries.
    static const int titles[kNumTrickPages] = {
        kFEChapter1, kFEChapter2, kFEChapter3, kFEChapter4, kFEChapter5, kFEChapter6,
    };
    createScreen(105.0f, kFETitleTrickBook, kCommand_Select | kCommand_PlayVideo | kCommand_Previous | kCommand_Tutorial);
    setTrickBookSounds(Menu);
    enableButtons(kCommand_Select | kCommand_Previous | kCommand_Tutorial);
    OptionsAllowed = 0;
    int character = *gGameData.getSlotIdPointer(UserNum);
    cFE3DMenu* menu = Menu;
    for (int i = 0; i < kNumTrickPages; i++) {
        cFE3DWSingleLineText* item =
            new ("f3wsngltxt", 0) cFE3DWSingleLineText(this, menu, cAppMan::TheAppMan->TitleFont);
        item->setTextScale(kMenuTextScale);
        item->setUnicodeStringByID(titles[i]);
        item->ID = i;
        menu->addEntry(item);
    }

    cFE3DIcon* shade = new ("f3icnblackcirc", 0) cFE3DIcon(this, 0);
    shade->setColour(tARGB(1.0f, 1.1137f, 0.8627f, 0.0f));
    shade->setSize(640.0f, 480.0f, 0.0f, 0.0f);
    shade->setPosition(0.0f, 0.0f, 0.0f, 1.0f);
    addWidgetToEnd(shade);
    cFE3DTiledIcon* tile = new ("f3tileiconTB", 0) cFE3DTiledIcon(this, 0);
    tile->DrawLayer = 1;
    tile->setColour(tARGB(0.3921f, 1.0f, 1.0f, 1.0f));
    tile->Texture = kFEPicture_TrickBookTile;
    tile->setTileUV(6.0f, 1.0f);
    tile->setSize(640.0f, 80.0f, 0.0f, 0.0f);
    tile->setPosition(0.0f, 320.0f, 0.0f, 1.0f);
    tile->PictureFlags = PICTURE_FROM_BOTTOM;
    addWidgetToEnd(tile);
    cFE3DIcon* portrait = new ("f3icnchar", 0) cFE3DIcon(this, 0);
    portrait->setColour(tARGB(0.88f, 0.1f, 0.1f, 0.1f));
    portrait->DrawLayer = 2;
    portrait->setSize(195.0f, 195.0f, 0.0f, 0.0f);
    portrait->setPosition(0.0f, 150.0f, 0.0f, 1.0f);
    {
        t4Vector from(1.0f, 0.5f, 0.5f, 0.8f);
        t4Vector to(1.0f, 1.0f, 1.0f, 1.0f);
        portrait->setTweenStart(kTween_Colour, from);
        portrait->setTween(kTween_Colour, to, kTrickBookTweenFrames, kTweenRepeat_BackAndForth);
    }
    portrait->setEnabled(1);
    portrait->setActive(1);
    Portrait = portrait;
    portrait->Texture = kFEPicture_Plain;
    addWidgetToEnd(portrait);

    cFE3DWSingleLineText* name = new ("f3plrname", 0) cFE3DWSingleLineText(this, 0, cAppMan::TheAppMan->TitleFont);
    name->TextScale = 1.0f;
    name->setUnfocusedColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    name->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    name->DrawLayer = 3;
    int rider = gGameData.getRiderId(character);
    name->setAsciiString(riderRecord(rider).Name);
    {
        t4Vector iconSize;
        t4Vector nameSize;
        Portrait->getSize(&iconSize);
        name->getSize(&nameSize);
        name->setPosition(
            Portrait->Position.Vector.X + (iconSize.Vector.X - nameSize.Vector.X) * 0.5f, 105.0f, 0.0f, 1.0f);
    }
    addWidgetToEnd(name);
    // the grid behind the trick's name
    float gridWidth = getOverlay(kFEPicture_TrickNameBack)->ScaleX;
    float gridHeight = getOverlay(kFEPicture_TrickNameBack)->ScaleY;
    cFE3DIcon* grid = new ("f3icngrd", 0) cFE3DIcon(this, 0);
    grid->Texture = kFEPicture_TrickNameBack;
    TrickNameBack = grid;
    TrickNameBack->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    TrickNameBack->DrawLayer = 2;
    TrickNameBack->setSize(gridWidth, gridHeight, 0.0f, 0.0f);
    TrickNameBack->setPosition(480.0f, 105.0f, 0.0f, 1.0f);
    addWidgetToEnd(TrickNameBack);

    TrickName = new ("f3trickname", 0) cFE3DWText(this, 0, cAppMan::TheAppMan->MenuFont);
    TrickName->setSize(150.0f, 175.0f, 0.0f, 0.0f);
    TrickName->setPosition(460.0f, 142.0f, 0.0f, 1.0f);
    TrickName->DrawLayer = 2;
    TrickName->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
    static_cast<cFE3DWText*>(TrickName)->setTextScale(0.85f);
    static_cast<cFE3DWText*>(TrickName)->setShadow(false);
    static_cast<cFE3DWText*>(TrickName)->func_002B4DE0(true);
    addWidgetToEnd(TrickName);
    TrickPicture = new ("f3icnTRICK", 0) cFE3DIcon(this, 0);
    TrickPicture->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
    TrickPicture->DrawLayer = 4;
    TrickPicture->setSize(257.0f, 158.0f, 0.0f, 0.0f);
    TrickPicture->setPosition(320.0f, 205.0f, 0.0f, 1.0f);
    TrickPicture->PictureFlags = PICTURE_CENTRED_X | PICTURE_CENTRED_Y;
    addWidgetToEnd(TrickPicture);

    // the frame's pieces are half as high as their picture
    float frameHeight = getOverlay(kFEPicture_TrickBookFrame)->ScaleY * 0.5f;
    cFE3DIcon* icon = new ("f3dframe", 0) cFE3DIcon(this, 0);
    icon->DrawLayer = 5;
    icon->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
    icon->Texture = kFEPicture_TrickBookFrame;
    icon->setSize(128.5f, frameHeight, 0.0f, 0.0f);
    icon->setPosition(191.5f, 126.0f, 0.0f, 1.0f);
    icon->PictureFlags = PICTURE_MIRRORED | PICTURE_FROM_BOTTOM;
    addWidgetToEnd(icon);
    icon = new ("f3dframe", 0) cFE3DIcon(this, 0);
    icon->DrawLayer = 5;
    icon->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
    icon->Texture = kFEPicture_TrickBookFrame;
    icon->setSize(128.5f, frameHeight, 0.0f, 0.0f);
    icon->setPosition(320.0f, 126.0f, 0.0f, 1.0f);
    icon->PictureFlags = PICTURE_FROM_BOTTOM;
    addWidgetToEnd(icon);
    icon = new ("f3dframe", 0) cFE3DIcon(this, 0);
    icon->DrawLayer = 5;
    icon->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
    icon->Texture = kFEPicture_TrickBookFrame;
    icon->setSize(79.0f, frameHeight, 0.0f, 0.0f);
    icon->setPosition(448.5f, 126.0f, 0.0f, 1.0f);
    icon->PictureFlags = PICTURE_UPSIDE_DOWN | PICTURE_ON_SIDE;
    addWidgetToEnd(icon);
    icon = new ("f3dframe", 0) cFE3DIcon(this, 0);
    icon->DrawLayer = 5;
    icon->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
    icon->Texture = kFEPicture_TrickBookFrame;
    icon->setSize(79.0f, frameHeight, 0.0f, 0.0f);
    icon->setPosition(448.5f, 205.0f, 0.0f, 1.0f);
    icon->PictureFlags = PICTURE_MIRRORED | PICTURE_UPSIDE_DOWN | PICTURE_ON_SIDE;
    addWidgetToEnd(icon);
    icon = new ("f3dframe", 0) cFE3DIcon(this, 0);
    icon->DrawLayer = 5;
    icon->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
    icon->Texture = kFEPicture_TrickBookFrame;
    icon->setSize(128.5f, frameHeight, 0.0f, 0.0f);
    icon->setPosition(320.0f, 284.0f, 0.0f, 1.0f);
    icon->PictureFlags = PICTURE_UPSIDE_DOWN;
    addWidgetToEnd(icon);
    icon = new ("f3dframe", 0) cFE3DIcon(this, 0);
    icon->DrawLayer = 5;
    icon->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
    icon->Texture = kFEPicture_TrickBookFrame;
    icon->setSize(128.5f, frameHeight, 0.0f, 0.0f);
    icon->setPosition(191.5f, 284.0f, 0.0f, 1.0f);
    icon->PictureFlags = PICTURE_MIRRORED | PICTURE_UPSIDE_DOWN;
    addWidgetToEnd(icon);
    icon = new ("f3dframe", 0) cFE3DIcon(this, 0);
    icon->DrawLayer = 5;
    icon->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
    icon->Texture = kFEPicture_TrickBookFrame;
    icon->setSize(79.0f, frameHeight, 0.0f, 0.0f);
    icon->setPosition(191.5f, 205.0f, 0.0f, 1.0f);
    icon->PictureFlags = PICTURE_MIRRORED | PICTURE_FROM_RIGHT | PICTURE_ON_SIDE;
    addWidgetToEnd(icon);
    icon = new ("f3dframe", 0) cFE3DIcon(this, 0);
    icon->DrawLayer = 5;
    icon->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
    icon->Texture = kFEPicture_TrickBookFrame;
    icon->setSize(79.0f, frameHeight, 0.0f, 0.0f);
    icon->setPosition(191.5f, 126.0f, 0.0f, 1.0f);
    icon->PictureFlags = PICTURE_FROM_RIGHT | PICTURE_ON_SIDE;
    addWidgetToEnd(icon);
    cFE3DWGroup* group = new ("f3wgrpTricks", 0) cFE3DWGroup(this, 0);
    group->DrawLayer = 3;
    // the black bar behind the list is as high as its picture
    float barHeight = getOverlay(kFEPicture_TrickBookFrame)->ScaleY;
    cFE3DIcon* back = new ("f3icnblackcirc", 0) cFE3DIcon(this, group);
    back->Texture = kFEPicture_TrickBookFrame;
    back->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
    back->setSize(320.0f, barHeight, 0.0f, 0.0f);
    back->PictureFlags = PICTURE_MIRRORED;
    back->setPosition(0.0f, 0.0f, 0.0f, 1.0f);
    group->addToEnd(back);
    back = new ("f3icnblackcirc", 0) cFE3DIcon(this, group);
    back->Texture = kFEPicture_TrickBookFrame;
    back->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
    back->setSize(320.0f, barHeight, 0.0f, 0.0f);
    back->setPosition(320.0f, 0.0f, 0.0f, 1.0f);
    group->addToEnd(back);
    back = new ("f3icnblackcirc", 0) cFE3DIcon(this, group);
    back->Texture = kFEPicture_Plain;
    back->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
    back->setSize(640.0f, 165.0f, 0.0f, 0.0f);
    back->setPosition(0.0f, barHeight, 0.0f, 1.0f);
    group->addToEnd(back);

    cFE3DWList* list = new ("f3wlstTricks", 0) cFE3DWList(this, group, kListStyle_Single, kMenu_Horizontal, kAlignCentre, 1);
    setTrickBookSounds(list);
    list->showSingleEntry();
    list->setStyle(kListStyle_Cursor);
    list->Spacing = 9.0f;
    list->setPosition(68.0f, 10.0f, 0.0f, 1.0f);
    list->Wrap = 0;
    list->setFocus(0);
    list->DrawLayer = 1;
    // the arrows' sizes (30.000002f is the value retail loads)
    static_cast<cFE3DWidget*>(list->PreviousArrow)->setSize(30.000002f, 40.0f, 0.0f, 0.0f);
    static_cast<cFE3DWidget*>(list->NextArrow)->setSize(30.000002f, 40.0f, 0.0f, 0.0f);
    list->PreviousArrow->setPosition(29.0f, 15.0f, 0.0f, 1.0f);
    list->NextArrow->setPosition(563.0f, 15.0f, 0.0f, 1.0f);
    list->ArrowsFixed = 1;
    for (int i = 0; i < kTricksPerPage; i++) {
        cFE3DIcon* entry = new ("f3icnTrick", 0) cFE3DIcon(this, list);
        entry->setSize(90.0f, 50.0f, 0.0f, 0.0f);
        entry->ID = i + kFirstTrickEntry;
        entry->setFocusedColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        entry->setUnfocusedColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        entry->setDisabledColour(tARGB(1.0f, 1.0f, 0.3f, 0.3f));
        entry->setDisabledFocusedColour(tARGB(1.0f, 1.0f, 0.3f, 0.3f));
        {
            t4Vector from(1.0f, 0.0f, 0.0f, 0.0f);
            t4Vector to(1.0f, 0.5f, 0.5f, 0.8f);
            entry->setTweenStart(kTween_Colour, from);
            entry->setTween(kTween_Colour, to, kTrickBookTweenFrames, kTweenRepeat_Loop);
        }
        entry->setEnabled(1);
        list->addEntry(entry);
    }
    group->addToEnd(list);
    group->setActive(1);
    TrickList = list;
    cFE3DIcon* slider = new ("f3tbslider", 0) cFE3DIcon(this, TrickList);
    slider->setSize(100.0f, 60.0f, 0.0f, 0.0f);
    slider->DrawLayer = 2;
    slider->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    {
        slider->setTexture(kFEPicture_TrickCursor);
        tARGB from(1.0f, 1.0f, 1.0f, 1.0f);
        tARGB to(1.0f, 0.953f, 0.729f, 0.106f);
        slider->setTweenStart(kTween_Colour, reinterpret_cast<const t4Vector&>(from));
        slider->setTween(kTween_Colour, reinterpret_cast<const t4Vector&>(to), 30, kTweenRepeat_BackAndForth);
    }
    slider->setActive(1);
    static_cast<cFE3DWList*>(TrickList)->Cursor = slider;

    cFE3DWBufferedSingleLineText* count = new ("f3bufsngltxt", 0)
        cFE3DWBufferedSingleLineText(this, group, cAppMan::TheAppMan->TitleFont);
    TotalText = count;
    count->setAsciiString("3 / 10 Tricks Completed");
    TotalText->TextScale = 0.7f;
    TotalText->setUnfocusedColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
    TotalText->setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
    TotalText->DrawLayer = 4;
    {
        t4Vector size;
        TotalText->getSize(&size);
        TotalText->setPosition((640.0f - size.Vector.X) * 0.5f, 65.0f, 0.0f, 1.0f);
    }
    static_cast<cFE3DWGroup*>(BottomPanel)->addToEnd(TotalText);
    TrickPanel = group;
    group->format();
    group->setPosition(0.0f, 305.0f, 0.0f, 1.0f);
    addWidgetToEnd(group);
    Page = -1;
    finishList();
    // the slider starts 5 up and left of the list's first entry
    {
        t4Vector position = static_cast<cFE3DWidget*>(TrickList->getByIndex(0))->Position;
        position[0] -= 5.0f;
        position[1] -= 5.0f;
        static_cast<cFE3DWList*>(TrickList)->Cursor->setPosition(position);
    }
    setFocusedWidget(0);
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", onUpdate__19cFE3DStateTrickBook);
#ifdef SKIP_ASM
void cFE3DStateTrickBook::onUpdate()
{
    char character = *gGameData.getSlotIdPointer(UserNum);
    if (Stream >= 0
        && static_cast<cVideoStreamMan*>(cAppMan::TheAppMan->FE3D->VideoStreams)->getStreamStatus(Stream)) {
        static_cast<cVideoStreamMan*>(cAppMan::TheAppMan->FE3D->VideoStreams)->releaseStream(Stream);
        Stream = -1;
        TrickPicture->Texture = static_cast<cFE3DIcon*>(TrickList->Selected)->Texture;
    }
    if (Loading == kTrickBookLoad_Portrait) {
        if (finishPictureLoad(cAppMan::TheAppMan->Pictures)) {
            Portrait->Texture = 0x86;
            Portrait->setActive(0);
            Portrait->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
            Loading = kTrickBookLoad_None;
            showPage(0);
        }
    } else if (Loading == kTrickBookLoad_Page) {
        if (finishPictureLoad(cAppMan::TheAppMan->Pictures)) {
            tTrickBook* slot = gGameData.getTrickBook(character);
            int first = Menu->Selected->ID * kTricksPerPage;
            for (int i = 0; i < NumTricks; i++) {
                cFE3DIcon* entry = static_cast<cFE3DIcon*>(TrickList->getByIndex(i));
                entry->setVisible(true);
                entry->setActive(0);
                if (slot->isDone(first + i)) {
                    entry->setEnabled(1);
                } else {
                    entry->setEnabled(0);
                }
                entry->Texture = i + 0x7C;
            }
            TrickList->setSelectedByIndex(0);
            float gap = TrickList->Spacing;
            float step = gap + 90.0f;
            float x = (640.0f - NumTricks * step) * 0.5f;
            TrickList->setPosition(x, TrickList->Position.Vector.Y, 0.0f, 1.0f);
            t4Vector size;
            cFE3DWidget* left = static_cast<cFE3DWidget*>(TrickList->PreviousArrow);
            left->getSize(&size);
            left->setPosition(x - size.Vector.X - gap, left->Position.Vector.Y, 0.0f, 1.0f);
            cFE3DThing* right = TrickList->NextArrow;
            right->setPosition(x + NumTricks * step, right->Position.Vector.Y, 0.0f, 1.0f);
            TrickPicture->Texture = static_cast<cFE3DIcon*>(TrickList->Selected)->Texture;
            TrickPicture->setColour(TrickList->Selected->Colour);
            Loading = kTrickBookLoad_None;
            if (FocusedWidget == 0) {
                setFocusedWidget(Menu);
            }
        }
    }
    cFE3DState::onUpdate();
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", onGainFocus__19cFE3DStateTrickBookP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateTrickBook::onGainFocus(cFE3DState* other)
{
    cAppMan::TheAppMan->FE3D->Sound->playCharacterMusic();
    Left = 0;
    loadTrickDefs();
    char character = *gGameData.getSlotIdPointer(UserNum);
    int rider = gGameData.getRiderId(character);
    if (Portrait->Texture == kFEPicture_Plain) {
        int file;
        if (rider == RIDER_EDDIE) {
            file = 5;
        } else if (rider == RIDER_KAORI) {
            file = 8;
        } else if (rider == RIDER_LUTHER) {
            file = 7;
        } else if (rider == RIDER_MAC) {
            file = 9;
        } else if (rider == RIDER_MOBY) {
            file = 10;
        } else if (rider == RIDER_ZOE) {
            file = 11;
        } else if (rider == RIDER_JP) {
            file = 6;
        } else if (rider == RIDER_ELISE) {
            file = 4;
        } else if (rider == RIDER_PSYMON) {
            file = 12;
        } else if (rider == RIDER_SEEIAH) {
            file = 13;
        } else if (rider == RIDER_BRODI) {
            file = 14;
        } else if (rider == RIDER_MARISOL) {
            file = 15;
        }
        static_cast<cPictureMan*>(cAppMan::TheAppMan->Pictures)->loadTrickBookPicture(file, 1);
        Loading = kTrickBookLoad_Portrait;
    } else if (Page == -1 && Loading == kTrickBookLoad_None) {
        showPage(0);
    }
    char path[0x100];
    sprintf(path, "data/video/tb/tb_%s.big", riderRecord(rider).Prefix);
    Movies.open(path, MEMF_FROMTOP);
    int level = gGameData.getTrickBook(character)->countCompletePages();
    for (int i = 0; i < kNumTrickPages; i++) {
        if (i <= level) {
            static_cast<cFE3DWidget*>(Menu->getByIndex(i))->setVisible(true);
        } else {
            static_cast<cFE3DWidget*>(Menu->getByIndex(i))->setVisible(false);
        }
    }
    Menu->format();
    cFE3DState::onGainFocus(other);
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", onLoseFocus__19cFE3DStateTrickBookP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateTrickBook::onLoseFocus(cFE3DState* other)
{
    unloadTrickDefs();
    if (Stream >= 0) {
        static_cast<cVideoStreamMan*>(cAppMan::TheAppMan->FE3D->VideoStreams)->releaseStream(Stream);
        Stream = -1;
        TrickPicture->Texture = static_cast<cFE3DIcon*>(TrickList->Selected)->Texture;
    }
    static_cast<cVideoStreamMan*>(cAppMan::TheAppMan->FE3D->VideoStreams)->resetAll();
    Movies.close();
    cFE3DState::onLoseFocus(other);
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", onBack__19cFE3DStateTrickBookP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateTrickBook::onBack(cFE3DWidget* widget)
{
    if (Loading) {
        return;
    }
    if (widget->getID() >= kFirstTrickEntry && widget->getID() < kFirstTrickEntry + kTricksPerPage) {
        setFocusedWidget(Menu);
        TrickPicture->Texture = static_cast<cFE3DIcon*>(TrickList->Selected)->Texture;
        setText(TrickName, "");
    } else {
        Left = 1;
        cFE3DState::onBack(widget);
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", onSelect__19cFE3DStateTrickBookP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateTrickBook::onSelect(cFE3DWidget* widget)
{
    if (Loading) {
        return;
    }
    char character = *gGameData.getSlotIdPointer(UserNum);
    if (widget->getID() < kNumTrickPages && widget->getID() >= 0) {
        if (Page != widget->getID()) {
            showPage(widget->getID());
            TrickList->setSelectedByIndex(0);
        }
        setFocusedWidget(TrickList);
        TrickPicture->Texture = static_cast<cFE3DIcon*>(TrickList->Selected)->Texture;
        TrickPicture->setColour(TrickList->Selected->Colour);
    } else if (widget->getID() >= kFirstTrickEntry && widget->getID() < kFirstTrickEntry + kTricksPerPage) {
        int entry = widget->getID() - kFirstTrickEntry;
        int trick = Page * kTricksPerPage + entry;
        int rider = gGameData.getRiderId(character);
        char path[0x100];
        sprintf(path, "data\\video\\tb\\%s_%03d.sss", riderRecord(rider).Prefix, trick);
        if (Stream < 0) {
            Stream =
                static_cast<cVideoStreamMan*>(cAppMan::TheAppMan->FE3D->VideoStreams)->OpenFile(path, 128, 128, 1, 15);
            tOverlayRecord picture = *getOverlay(kFEPicture_TrickVideo);
            picture.TextureId =
                static_cast<cVideoStreamMan*>(cAppMan::TheAppMan->FE3D->VideoStreams)->GetGsMemoryHandle(Stream);
            picture.ScaleX = 128.0f;
            picture.ScaleY = 128.0f;
            static_cast<cPictureMan*>(cAppMan::TheAppMan->Pictures)->setPicture(kFEPicture_TrickVideo, picture);
            TrickPicture->Texture = kFEPicture_TrickVideo;
        }
    } else {
        cFE3DState::onSelect(widget);
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", onSelectionChange__19cFE3DStateTrickBookP11cFE3DWidgetT1);
#ifdef SKIP_ASM
void cFE3DStateTrickBook::onSelectionChange(cFE3DWidget* previous, cFE3DWidget* next)
{
    if (Stream >= 0) {
        static_cast<cVideoStreamMan*>(cAppMan::TheAppMan->FE3D->VideoStreams)->releaseStream(Stream);
        Stream = -1;
    }
    char character = *gGameData.getSlotIdPointer(UserNum);
    if (next->getID() >= 0 && next->getID() < kNumTrickPages) {
        showPageTotal(next->ID);
        enableButtons(kCommand_Select | kCommand_Previous | kCommand_Tutorial);
        if (Portrait->Texture != kFEPicture_Plain && Loading == kTrickBookLoad_None) {
            showPage(next->ID);
        }
        setTextByID(HelpText, kFEHelp_SelectChapter);
    } else if (next->getID() >= kFirstTrickEntry && next->getID() < kFirstTrickEntry + kTricksPerPage) {
        int entry = next->ID - kFirstTrickEntry;
        TrickPicture->Texture = static_cast<cFE3DIcon*>(next)->Texture;
        TrickPicture->setColour(next->Colour);
        int trick = Page * kTricksPerPage + entry;
        char text[0x70];
        tARGB colour;
        gGenTrickName(text, &getTrickDef(gGameData.getRiderId(character), trick)->Name);
        getScoreColourAt(trick / kTricksPerPage, &colour);
        TrickNameBack->setColour(colour);
        setText(TrickName, text);
        TrickName->format();
        enableButtons(kCommand_PlayVideo | kCommand_Previous | kCommand_Tutorial);
        if (next->Enabled) {
            static_cast<cFE3DWidget*>(getButton(kCommand_PlayVideo))->setEnabled(1);
        } else {
            static_cast<cFE3DWidget*>(getButton(kCommand_PlayVideo))->setEnabled(0);
        }
        setTextByID(HelpText, kFEHelp_SelectTrick);
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", onCircle__19cFE3DStateTrickBookP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateTrickBook::onCircle(cFE3DWidget* widget)
{
    if (UserNum == 1) {
        char index = *gGameData.getSlotIdPointer(1);
        int entry = gGameData.getRiderId(index);
        gGameData.clearSlot(0);
        gGameData.clearSlot(1);
        gGameData.setupSlot(0, index, entry);
    } else {
        gGameData.clearSlot(1);
    }
    gGameData.Roster.Mode = kGameModeLesson;
    cAppMan::TheAppMan->FE3D->Sound->sayLine(kFELine_None);
    cAppMan::TheAppMan->FE3D->Mode = kFEMode_TrickTutorial;
    startClosingBack();
    skipTransition();
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", createPages__22cFE3DStateRiderProfile);
#ifdef SKIP_ASM
void cFE3DStateRiderProfile::createPages()
{
    cFE3DIcon* back = new ("f3drdrprflback", 0) cFE3DIcon(this, 0);
    back->setColour(tARGB(1.0f, 0.6235f, 0.8392f, 0.8274f));
    back->setSize(460.0f, 480.0f, 0.0f, 0.0f);
    back->setPosition(180.0f, 0.0f, 0.0f, 1.0f);
    back->DrawLayer = 0;
    addWidgetToEnd(back);
    cFE3DIcon* portrait = new ("f3drdrPIC", 0) cFE3DIcon(this, 0);
    portrait->setSize(180.0f, 364.0f, 0.0f, 0.0f);
    portrait->setPosition(0.0f, 58.0f, 0.0f, 1.0f);
    portrait->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    portrait->Texture = 0x7C;
    portrait->DrawLayer = 2;
    addWidgetToEnd(portrait);
    Portrait = portrait;
    cFE3DTiledIcon* edge = new ("f3dtldIconEdge", 0) cFE3DTiledIcon(this, 0);
    edge->Texture = kFEPicture_ProfileEdge;
    edge->setSize(getOverlay(kFEPicture_ProfileEdge)->ScaleX, 364.0f, 0.0f, 0.0f);
    edge->setColour(tARGB(1.0f, 0.3912f, 0.5265f, 0.5191f));
    edge->setPosition(180.0f - getOverlay(kFEPicture_ProfileEdge)->ScaleX, 58.0f, 0.0f, 1.0f);
    edge->DrawLayer = 3;
    edge->setTileUV(1.0f, 480.0f / getOverlay(kFEPicture_ProfileEdge)->ScaleY);
    addWidgetToEnd(edge);
    cFE3DIcon* bar = new ("f3dltrbox", 0) cFE3DIcon(this, 0);
    bar->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
    bar->Texture = kFEPicture_Plain;
    bar->setPosition(0.0f, 0.0f, 0.0f, 1.0f);
    bar->setSize(640.0f, 58.0f, 0.0f, 0.0f);
    bar->DrawLayer = 2;
    addWidgetToEnd(bar);
    bar = new ("f3dltrbox", 0) cFE3DIcon(this, 0);
    bar->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
    bar->Texture = kFEPicture_Plain;
    bar->setPosition(0.0f, 422.0f, 0.0f, 1.0f);
    bar->setSize(640.0f, 58.0f, 0.0f, 0.0f);
    bar->DrawLayer = 2;
    addWidgetToEnd(bar);
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", createBiographyPage__22cFE3DStateRiderProfile);
#ifdef SKIP_ASM
void cFE3DStateRiderProfile::createBiographyPage()
{
    cFE3DWGroup* group = PageGroups[kProfilePage_Biography];
    char character = *gGameData.getSlotIdPointer(UserNum);
    cFE3DMenu* menu = new ("f3rdrBioMnu", 0) cFE3DMenu(this, group, kMenu_Vertical, kAlignLeft, 0);
    float scale = 0.8f;
    int first = 0;
    switch (gGameData.getRiderId(character)) {
    case RIDER_EDDIE:
        first = kFEEddieShortBio1;
        break;
    case RIDER_KAORI:
        first = kFEKaoriShortBio1;
        break;
    case RIDER_LUTHER:
        first = kFELutherShortBio1;
        break;
    case RIDER_MAC:
        first = kFEMacShortBio1;
        break;
    case RIDER_MOBY:
        first = kFEMobyShortBio1;
        break;
    case RIDER_ZOE:
        first = kFEZoeShortBio1;
        break;
    case RIDER_JP:
        first = kFEJPShortBio1;
        break;
    case RIDER_ELISE:
        first = kFEEliseShortBio1;
        break;
    case RIDER_PSYMON:
        first = kFEPsymonShortBio1;
        break;
    case RIDER_SEEIAH:
        first = kFESeeiahShortBio1;
        break;
    case RIDER_BRODI:
        first = kFEBrodiShortBio1;
        break;
    case RIDER_MARISOL:
        first = kFEMarisolShortBio1;
        break;
    }
    {
        cFE3DWTextEntry* entry = new ("f3drdrBioTXTNTRY", 0) cFE3DWTextEntry(this, group, cAppMan::TheAppMan->MenuFont);
        cFE3DWSingleLineText* text =
            new ("f3drdrBioTxt", 0) cFE3DWSingleLineText(this, group, cAppMan::TheAppMan->MenuFont);
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setUnicodeStringByID(kFEShortBio1);
        text->setUnicodeStringByID(first);
        entry->EntryAlignment = kAlignTop | kAlignRight;
        entry->setWidget(text);
        entry->WidgetAlignment = kAlignTop | kAlignLeft;
        entry->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        text->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        text->setTextScale(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setTextScale(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setShadow(0);
        text->setShadow(0);
        menu->addEntry(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3drdrBioTXTNTRY", 0) cFE3DWTextEntry(this, group, cAppMan::TheAppMan->MenuFont);
        cFE3DWSingleLineText* text =
            new ("f3drdrBioTxt", 0) cFE3DWSingleLineText(this, group, cAppMan::TheAppMan->MenuFont);
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setUnicodeStringByID(kFEShortBio2);
        text->setUnicodeStringByID(first + 1);
        entry->EntryAlignment = kAlignTop | kAlignRight;
        entry->setWidget(text);
        entry->WidgetAlignment = kAlignTop | kAlignLeft;
        entry->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        text->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        text->setTextScale(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setTextScale(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setShadow(0);
        text->setShadow(0);
        menu->addEntry(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3drdrBioTXTNTRY", 0) cFE3DWTextEntry(this, group, cAppMan::TheAppMan->MenuFont);
        cFE3DWSingleLineText* text =
            new ("f3drdrBioTxt", 0) cFE3DWSingleLineText(this, group, cAppMan::TheAppMan->MenuFont);
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setUnicodeStringByID(kFEShortBio3);
        text->setUnicodeStringByID(first + 2);
        entry->EntryAlignment = kAlignTop | kAlignRight;
        entry->setWidget(text);
        entry->WidgetAlignment = kAlignTop | kAlignLeft;
        entry->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        text->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        text->setTextScale(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setTextScale(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setShadow(0);
        text->setShadow(0);
        menu->addEntry(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3drdrBioTXTNTRY", 0) cFE3DWTextEntry(this, group, cAppMan::TheAppMan->MenuFont);
        cFE3DWSingleLineText* text =
            new ("f3drdrBioTxt", 0) cFE3DWSingleLineText(this, group, cAppMan::TheAppMan->MenuFont);
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setUnicodeStringByID(kFEShortBio4);
        text->setUnicodeStringByID(first + 3);
        entry->EntryAlignment = kAlignTop | kAlignRight;
        entry->setWidget(text);
        entry->WidgetAlignment = kAlignTop | kAlignLeft;
        entry->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        text->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        text->setTextScale(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setTextScale(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setShadow(0);
        text->setShadow(0);
        menu->addEntry(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3drdrBioTXTNTRY", 0) cFE3DWTextEntry(this, group, cAppMan::TheAppMan->MenuFont);
        cFE3DWSingleLineText* text =
            new ("f3drdrBioTxt", 0) cFE3DWSingleLineText(this, group, cAppMan::TheAppMan->MenuFont);
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setUnicodeStringByID(kFEShortBio5);
        text->setUnicodeStringByID(first + 4);
        entry->EntryAlignment = kAlignTop | kAlignRight;
        entry->setWidget(text);
        entry->WidgetAlignment = kAlignTop | kAlignLeft;
        entry->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        text->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        text->setTextScale(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setTextScale(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setShadow(0);
        text->setShadow(0);
        menu->addEntry(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3drdrBioTXTNTRY", 0) cFE3DWTextEntry(this, group, cAppMan::TheAppMan->MenuFont);
        cFE3DWSingleLineText* text =
            new ("f3drdrBioTxt", 0) cFE3DWSingleLineText(this, group, cAppMan::TheAppMan->MenuFont);
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setUnicodeStringByID(kFEShortBio6);
        text->setUnicodeStringByID(first + 5);
        entry->EntryAlignment = kAlignTop | kAlignRight;
        entry->setWidget(text);
        entry->WidgetAlignment = kAlignTop | kAlignLeft;
        entry->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        text->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        text->setTextScale(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setTextScale(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setShadow(0);
        text->setShadow(0);
        menu->addEntry(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3drdrBioTXTNTRY", 0) cFE3DWTextEntry(this, group, cAppMan::TheAppMan->MenuFont);
        cFE3DWSingleLineText* text =
            new ("f3drdrBioTxt", 0) cFE3DWSingleLineText(this, group, cAppMan::TheAppMan->MenuFont);
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setUnicodeStringByID(kFEShortBio7);
        text->setUnicodeStringByID(first + 6);
        entry->EntryAlignment = kAlignTop | kAlignRight;
        entry->setWidget(text);
        entry->WidgetAlignment = kAlignTop | kAlignLeft;
        entry->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        text->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        text->setTextScale(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setTextScale(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setShadow(0);
        text->setShadow(0);
        menu->addEntry(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3drdrBioTXTNTRY", 0) cFE3DWTextEntry(this, group, cAppMan::TheAppMan->MenuFont);
        cFE3DWSingleLineText* text =
            new ("f3drdrBioTxt", 0) cFE3DWSingleLineText(this, group, cAppMan::TheAppMan->MenuFont);
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setUnicodeStringByID(kFEShortBio8);
        text->setUnicodeStringByID(first + 7);
        entry->EntryAlignment = kAlignTop | kAlignRight;
        entry->setWidget(text);
        entry->WidgetAlignment = kAlignTop | kAlignLeft;
        entry->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        text->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        text->setTextScale(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setTextScale(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setShadow(0);
        text->setShadow(0);
        menu->addEntry(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3drdrBioTXTNTRY", 0) cFE3DWTextEntry(this, group, cAppMan::TheAppMan->MenuFont);
        cFE3DWSingleLineText* text =
            new ("f3drdrBioTxt", 0) cFE3DWSingleLineText(this, group, cAppMan::TheAppMan->MenuFont);
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setUnicodeStringByID(kFEShortBio9);
        text->setUnicodeStringByID(first + 8);
        entry->EntryAlignment = kAlignTop | kAlignRight;
        entry->setWidget(text);
        entry->WidgetAlignment = kAlignTop | kAlignLeft;
        entry->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        text->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        text->setTextScale(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setTextScale(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setShadow(0);
        text->setShadow(0);
        menu->addEntry(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3drdrBioTXTNTRY", 0) cFE3DWTextEntry(this, group, cAppMan::TheAppMan->MenuFont);
        cFE3DWSingleLineText* text =
            new ("f3drdrBioTxt", 0) cFE3DWSingleLineText(this, group, cAppMan::TheAppMan->MenuFont);
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setUnicodeStringByID(kFEShortBio10);
        text->setUnicodeStringByID(first + 9);
        entry->EntryAlignment = kAlignTop | kAlignRight;
        entry->setWidget(text);
        entry->WidgetAlignment = kAlignTop | kAlignLeft;
        entry->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        text->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        text->setTextScale(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setTextScale(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setShadow(0);
        text->setShadow(0);
        menu->addEntry(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3drdrBioTXTNTRY", 0) cFE3DWTextEntry(this, group, cAppMan::TheAppMan->MenuFont);
        cFE3DWSingleLineText* text =
            new ("f3drdrBioTxt", 0) cFE3DWSingleLineText(this, group, cAppMan::TheAppMan->MenuFont);
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setUnicodeStringByID(kFEShortBio11);
        text->setUnicodeStringByID(first + 10);
        entry->EntryAlignment = kAlignTop | kAlignRight;
        entry->setWidget(text);
        entry->WidgetAlignment = kAlignTop | kAlignLeft;
        entry->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        text->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        text->setTextScale(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setTextScale(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setShadow(0);
        text->setShadow(0);
        menu->addEntry(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3drdrBioTXTNTRY", 0) cFE3DWTextEntry(this, group, cAppMan::TheAppMan->MenuFont);
        cFE3DWSingleLineText* text =
            new ("f3drdrBioTxt", 0) cFE3DWSingleLineText(this, group, cAppMan::TheAppMan->MenuFont);
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setUnicodeStringByID(kFEShortBio12);
        text->setUnicodeStringByID(first + 11);
        entry->EntryAlignment = kAlignTop | kAlignRight;
        entry->setWidget(text);
        entry->WidgetAlignment = kAlignTop | kAlignLeft;
        entry->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        text->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        text->setTextScale(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setTextScale(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setShadow(0);
        text->setShadow(0);
        menu->addEntry(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3drdrBioTXTNTRY", 0) cFE3DWTextEntry(this, group, cAppMan::TheAppMan->MenuFont);
        cFE3DWSingleLineText* text =
            new ("f3drdrBioTxt", 0) cFE3DWSingleLineText(this, group, cAppMan::TheAppMan->MenuFont);
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setUnicodeStringByID(kFEShortBio13);
        text->setUnicodeStringByID(first + 12);
        entry->EntryAlignment = kAlignTop | kAlignRight;
        entry->setWidget(text);
        entry->WidgetAlignment = kAlignTop | kAlignLeft;
        entry->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        text->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        text->setTextScale(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setTextScale(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setShadow(0);
        text->setShadow(0);
        menu->addEntry(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3drdrBioTXTNTRY", 0) cFE3DWTextEntry(this, group, cAppMan::TheAppMan->MenuFont);
        cFE3DWSingleLineText* text =
            new ("f3drdrBioTxt", 0) cFE3DWSingleLineText(this, group, cAppMan::TheAppMan->MenuFont);
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setUnicodeStringByID(kFEShortBio14);
        text->setUnicodeStringByID(first + 13);
        entry->EntryAlignment = kAlignTop | kAlignRight;
        entry->setWidget(text);
        entry->WidgetAlignment = kAlignTop | kAlignLeft;
        entry->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        text->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        text->setTextScale(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setTextScale(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setShadow(0);
        text->setShadow(0);
        menu->addEntry(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3drdrBioTXTNTRY", 0) cFE3DWTextEntry(this, group, cAppMan::TheAppMan->MenuFont);
        cFE3DWSingleLineText* text =
            new ("f3drdrBioTxt", 0) cFE3DWSingleLineText(this, group, cAppMan::TheAppMan->MenuFont);
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setUnicodeStringByID(kFEShortBio15);
        text->setUnicodeStringByID(first + 14);
        entry->EntryAlignment = kAlignTop | kAlignRight;
        entry->setWidget(text);
        entry->WidgetAlignment = kAlignTop | kAlignLeft;
        entry->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        text->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        text->setTextScale(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setTextScale(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setShadow(0);
        text->setShadow(0);
        menu->addEntry(entry);
    }
    menu->setOrientation(kMenu_Vertical);
    menu->setPosition(350.0f, 111.0f, 0.0f, 1.0f);
    menu->setAlignment(kAlignLeft);
    menu->setSpacing(4.0f);
    group->addToEnd(menu);
    group->setActive(1);
}
#endif

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF8D0);

INCLUDE_ASM("fe/fe3dstates_character", createRecordsPage__22cFE3DStateRiderProfile);
#ifdef SKIP_ASM
void cFE3DStateRiderProfile::createRecordsPage()
{
    cFE3DWGroup* group = PageGroups[kProfilePage_Status];
    char character = *gGameData.getSlotIdPointer(UserNum);
    int tracks[10] = { 0, 1, 2, 3, 4, 8, 5, 11, 7, 6 };
    cFE3DMenu* times = new ("f3rdrraceMnu", 0) cFE3DMenu(this, group, kMenu_Vertical, kAlignLeft, 0);
    cFE3DMenu* scores = new ("f3rdrShowoffMnu", 0) cFE3DMenu(this, group, kMenu_Vertical, kAlignLeft, 0);
    int rider = gGameData.getRiderId(character);
    for (int i = 0; i < 10; i++) {
        int track = tracks[i];
        cFE3DWTextEntry* entry = new ("f3drdrBstTXTNTRY", 0) cFE3DWTextEntry(this, times, cAppMan::TheAppMan->MenuFont);
        cFE3DTextIcon* time = new ("f3drdrBstRCVal", 0) cFE3DTextIcon(this, times, cAppMan::TheAppMan->MenuFont);
        cFE3DWSingleLineText* name =
            new ("f3buftxt", 0) cFE3DWSingleLineText(this, times, cAppMan::TheAppMan->MenuFont);
        name->setUnicodeStringByID(gGameData.getTrackNameId(track));
        name->setTextScale(0.8f);
        name->setShadow(0);
        name->setUnfocusedColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        name->setDisabledColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        entry->setEntry(name);
        entry->setWidget(time);
        entry->EntryAlignment = kAlignTop | kAlignRight;
        entry->WidgetAlignment = kAlignTop | kAlignLeft;
        time->EntryAlignment = kAlignTop | kAlignLeft;
        time->WidgetAlignment = kAlignTop | kAlignLeft;
        time->EntryBox = t4Vector(70.0f, 0.0f, 0.0f, 0.0f);
        static_cast<cFE3DWSingleLineText*>(time->Entry)->setShadow(0);
        if (track == kVenuePipedream || track == kVenueUntracked) {
            if (track == kVenuePipedream) {
                name->setEnabled(gGameData.isCourseOpen(kGameModePracticeShowoff, track));
            } else {
                name->setEnabled(gGameData.isCourseOpen(kGameModePracticeFreeride, track));
            }
            if (name->Enabled) {
                static_cast<cFE3DWSingleLineText*>(time->Entry)->setUnicodeStringByID(kFEUNLOCKED);
            } else {
                time->setText("---");
            }
            time->setIcon(kFEPicture_MedalBronze, 20.0f, 15.0f);
            time->Widget->setVisible(false);
        } else {
            switch (gGameData.getMedal(kGameModeCircuitRace, track)) {
            case kMedalGold:
                time->setIcon(kFEPicture_MedalGold, 20.0f, 15.0f);
                break;
            case kMedalSilver:
                time->setIcon(kFEPicture_MedalSilver, 20.0f, 15.0f);
                break;
            case kMedalBronze:
                time->setIcon(kFEPicture_MedalBronze, 20.0f, 15.0f);
                break;
            default:
                time->setIcon(kFEPicture_MedalBronze, 20.0f, 15.0f);
                time->Widget->setVisible(false);
                break;
            }
            if (gGameData.Options.RiderProgress[rider].BestRaceTimes[track] <= 0) {
                widenText(BestTimeTexts[track], "---");
            } else {
                formatRaceTime(gGameData.Options.RiderProgress[rider].BestRaceTimes[track], BestTimeTexts[track]);
            }
            time->setText(BestTimeTexts[track]);
            name->setEnabled(1);
        }
        static_cast<cFE3DWSingleLineText*>(time->Entry)->setTextScale(0.8f);
        time->Entry->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        if (!(track == kVenuePipedream || track == kVenueUntracked)) {
            cFE3DTextIcon* score =
                new ("f3drdrBstShowVal", 0) cFE3DTextIcon(this, scores, cAppMan::TheAppMan->MenuFont);
            switch (gGameData.getMedal(kGameModeCircuitShowoff, track)) {
            case kMedalGold:
                score->setIcon(kFEPicture_MedalGold, 20.0f, 15.0f);
                break;
            case kMedalSilver:
                score->setIcon(kFEPicture_MedalSilver, 20.0f, 15.0f);
                break;
            case kMedalBronze:
                score->setIcon(kFEPicture_MedalBronze, 20.0f, 15.0f);
                break;
            default:
                score->setIcon(kFEPicture_MedalGold, 20.0f, 15.0f);
                score->Widget->setVisible(false);
                break;
            }
            score->EntryAlignment = kAlignTop | kAlignLeft;
            score->WidgetAlignment = kAlignTop | kAlignLeft;
            score->EntryBox = t4Vector(70.0f, 0.0f, 0.0f, 0.0f);
            static_cast<cFE3DWSingleLineText*>(score->Entry)->setShadow(0);
            if (gGameData.Options.RiderProgress[rider].BestShowoffScores[track] <= 0) {
                strcpy(BestScoreTexts[track], "---");
            } else {
                sprintf(BestScoreTexts[track], "%d", gGameData.Options.RiderProgress[rider].BestShowoffScores[track]);
            }
            score->setText(BestScoreTexts[track]);
            static_cast<cFE3DWSingleLineText*>(score->Entry)->setTextScale(0.8f);
            score->Entry->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
            scores->addEntry(score);
        }
        times->addEntry(entry);
    }
    times->setOrientation(kMenu_Vertical);
    times->setPosition(320.0f, 150.0f, 0.0f, 1.0f);
    times->setAlignment(kAlignLeft);
    times->setSpacing(6.0f);
    group->addToEnd(times);
    scores->setOrientation(kMenu_Vertical);
    scores->setPosition(470.0f, 150.0f, 0.0f, 1.0f);
    scores->setAlignment(kAlignLeft);
    scores->setSpacing(6.0f);
    group->addToEnd(scores);
    cFE3DWSingleLineText* title =
        new ("f3colmntitle", 0) cFE3DWSingleLineText(this, group, cAppMan::TheAppMan->MenuFont);
    title->setUnicodeStringByID(kFEStatusRace);
    title->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
    title->setShadow(0);
    title->setPosition(320.0f, 110.0f, 0.0f, 1.0f);
    title->setTextScale(0.8f);
    group->addToEnd(title);
    title = new ("f3colmntitle", 0) cFE3DWSingleLineText(this, group, cAppMan::TheAppMan->MenuFont);
    title->setUnicodeStringByID(kFEStatusTIme);
    title->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
    title->setShadow(0);
    title->setPosition(320.0f, 125.0f, 0.0f, 1.0f);
    title->setTextScale(0.8f);
    group->addToEnd(title);
    title = new ("f3colmntitle", 0) cFE3DWSingleLineText(this, group, cAppMan::TheAppMan->MenuFont);
    title->setUnicodeStringByID(kFEStatsuMedal);
    title->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
    title->setShadow(0);
    title->setPosition(390.0f, 125.0f, 0.0f, 1.0f);
    title->setTextScale(0.8f);
    group->addToEnd(title);
    title = new ("f3colmntitle", 0) cFE3DWSingleLineText(this, group, cAppMan::TheAppMan->MenuFont);
    title->setUnicodeStringByID(kFEStatusShowoff);
    title->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
    title->setShadow(0);
    title->setPosition(470.0f, 110.0f, 0.0f, 1.0f);
    title->setTextScale(0.8f);
    group->addToEnd(title);
    title = new ("f3colmntitle", 0) cFE3DWSingleLineText(this, group, cAppMan::TheAppMan->MenuFont);
    title->setUnicodeStringByID(kFEStatusPoints);
    title->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
    title->setShadow(0);
    title->setPosition(470.0f, 125.0f, 0.0f, 1.0f);
    title->setTextScale(0.8f);
    group->addToEnd(title);
    title = new ("f3colmntitle", 0) cFE3DWSingleLineText(this, group, cAppMan::TheAppMan->MenuFont);
    title->setUnicodeStringByID(kFEStatsuMedal);
    title->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
    title->setShadow(0);
    title->setPosition(540.0f, 125.0f, 0.0f, 1.0f);
    title->setTextScale(0.8f);
    group->addToEnd(title);
    t4Vector offset(120.0f, 20.0f, 0.0f, 0.0f);
    cFE3DWList* list = new ("f3wlstWCrank", 0) cFE3DWList(this, group, kListStyle_Single, kMenu_Horizontal, kAlignCentre, 1);
    list->setOrientation(kMenu_Vertical);
    list->setStyle(kListStyle_Plain);
    list->setAlignment(kAlignRight);
    list->setCellSizeMeasured(0);
    list->CellSize = offset;
    list->setSpacing(7.0f);
    list->setStatic(1);
    tARGB colour(1.0f, 0.5f, 0.5f, 0.5f);
    for (int i = 0; i < 10; i++) {
        cFE3DWSingleLineText* item =
            new ("f3snglntxtRANK", 0) cFE3DWSingleLineText(this, list, cAppMan::TheAppMan->TitleFont);
        item->setFocusedColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        item->setUnfocusedColour(colour);
        item->setColour(colour);
        int id;
        if (i == 0) {
            id = kCharStatus0;
        }
        if (i == 1) {
            id = kCharStatus1;
        }
        if (i == 2) {
            id = kCharStatus2;
        }
        if (i == 3) {
            id = kCharStatus3;
        }
        if (i == 4) {
            id = kCharStatus4;
        }
        if (i == 5) {
            id = kCharStatus5;
        }
        if (i == 6) {
            id = kCharStatus6;
        }
        if (i == 7) {
            id = kCharStatus7;
        }
        if (i == 8) {
            id = kCharStatus8;
        }
        if (i == 9) {
            id = kCharStatus9;
        }
        item->ID = i;
        item->setShadow(0);
        item->setTextScale(0.7f);
        item->DrawLayer = 1;
        item->setUnicodeStringByID(id);
        list->addEntry(item);
    }
    cFE3DIcon* bar = new ("f3diconSLDR", 0) cFE3DIcon(this, list);
    bar->Texture = kFEPicture_Plain;
    bar->setColour(tARGB(0.7f, 1.5625f, 1.2499f, 0.2687f));
    bar->setSize(180.0f, 30.0f, 0.0f, 0.0f);
    bar->DrawLayer = -2;
    group->addToEnd(bar);
    RowMarker = bar;
    list->setPosition(45.0f, 100.0f, 0.0f, 1.0f);
    group->addToEnd(list);
    RankList = list;
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", createInterviewPage__22cFE3DStateRiderProfile);
#ifdef SKIP_ASM
void cFE3DStateRiderProfile::createInterviewPage()
{
    cFE3DWGroup* group = PageGroups[kProfilePage_Interview];
    char character = *gGameData.getSlotIdPointer(UserNum);
    cFE3DScrollingText* text = new ("f3rdrbiotxt", 0)
            cFE3DScrollingText(this, group, cAppMan::TheAppMan->MenuFont);
    int index = gGameData.getRiderId(character);
    // The IDs of the heading and the last line, for each rider.
    int ranges[12][2] = {
        { kInterviewEddieFirst, kInterviewEddie78 }, { kInterviewKaoriFirst, kInterviewKaori131 },
        { kInterviewLutherFirst, kInterviewLuther86 }, { kInterviewMacFirst, kInterviewMac95 },
        { kInterviewMobyFirst, kInterviewMoby90 }, { kInterviewZoeFirst, kInterviewZoe92 },
        { kInterviewJPFirst, kInterviewJP98 }, { kInterviewEliseFirst, kInterviewElise94 },
        { kInterviewPsymonFirst, kInterviewPsymon126 }, { kInterviewSeeiahFirst, kInterviewSeeiah78 },
        { kInterviewBrodiFirst, kInterviewBrodi100 }, { kInterviewMarisolFirst, kInterviewMarisol75 },
    };
    int first = ranges[index][0];
    int last = ranges[index][1];
    text->setFirstString(first + 1);
    text->setLastString(last);
    text->setAlign(0);
    text->setSize(t4Vector(350.0f, 260.0f, 0.0f, 1.0f));
    text->setPosition(205.0f, 120.0f, 0.0f, 1.0f);
    text->setFocusedColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    text->setUnfocusedColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
    text->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
    text->setHeadingShadow(1);
    text->setTextScale(0.8f);
    text->setLineSpacing(8.0f);
    text->setTextShadow(0);
    text->format();
    group->addToEnd(text);
    group->setActive(1);
}
#endif

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF918);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF930);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF940);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF950);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF958);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF970);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF978);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF988);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF998);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF9A8);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF9B8);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF9C8);

INCLUDE_ASM("fe/fe3dstates_character", createBackstoryPage__22cFE3DStateRiderProfile);
#ifdef SKIP_ASM
void cFE3DStateRiderProfile::createBackstoryPage()
{
    cFE3DWGroup* group = PageGroups[kProfilePage_Backstory];
    char character = *gGameData.getSlotIdPointer(UserNum);
    cFE3DScrollingText* text = new ("f3rdrbiotxt", 0)
            cFE3DScrollingText(this, group, cAppMan::TheAppMan->MenuFont);
    int index = gGameData.getRiderId(character);
    int first = 0;
    int last = 0;
    switch (index) {
    case RIDER_EDDIE:
        first = kBioEddieFirst;
        last = kBioEddieLast;
        break;
    case RIDER_KAORI:
        first = kBioKaoriFirst;
        last = kBioKaoriLast;
        break;
    case RIDER_LUTHER:
        first = kBioLutherFirst;
        last = kBioLutherLast;
        break;
    case RIDER_MAC:
        first = kBioMacFirst;
        last = kBioMacLast;
        break;
    case RIDER_MOBY:
        first = kBioMobyFirst;
        last = kBioMobyLast;
        break;
    case RIDER_ZOE:
        first = kBioZoeFirst;
        last = kBioZoeLast;
        break;
    case RIDER_JP:
        first = kBioJPFirst;
        last = kBioJPLast;
        break;
    case RIDER_ELISE:
        first = kBioEliseFirst;
        last = kBioEliseLast;
        break;
    case RIDER_PSYMON:
        first = kBioPsymonFirst;
        last = kBioPsymonLast;
        break;
    case RIDER_SEEIAH:
        first = kBioSeeiahFirst;
        last = kBioSeeiahLast;
        break;
    case RIDER_BRODI:
        first = kBioBrodiFirst;
        last = kBioBrodiLast;
        break;
    case RIDER_MARISOL:
        first = kBioMarisolFirst;
        last = kBioMarisolLast;
        break;
    }
    first++;
    text->setFirstString(first);
    text->setLastString(last);
    text->setAlign(0);
    text->setSize(t4Vector(350.0f, 260.0f, 0.0f, 1.0f));
    text->setPosition(205.0f, 120.0f, 0.0f, 1.0f);
    text->setFocusedColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    text->setUnfocusedColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
    text->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
    text->setHeadingShadow(1);
    text->setTextScale(0.8f);
    text->setLineSpacing(8.0f);
    text->setTextShadow(0);
    text->format();
    group->addToEnd(text);
    group->setActive(1);
}
#endif

// Descriptive name: a track's record.
inline const tVenueRecord& trackRecord(int track)
{
    return gVenueRecords[track];
}

INCLUDE_ASM("fe/fe3dstates_character", createBestsPage__22cFE3DStateRiderProfile);
#ifdef SKIP_ASM
void cFE3DStateRiderProfile::createBestsPage()
{
    // The text of the lines, one row each.
    // Descriptive name: The numbers of the rider profile's lines as text.
    static unsigned short gProfileLineTexts[20][20];
    // Descriptive name: The favourite venue of the rider profile as text.
    static char gProfileVenueText[0x100];
    char character = *gGameData.getSlotIdPointer(UserNum);
    cFE3DWGroup* group = PageGroups[kProfilePage_Bests];
    tRiderBests bests = gGameData.getRiderBests(gGameData.getRiderId(character));
    {
        t4Vector place(80.0f, 0.0f, 0.0f, 0.0f);
        int line = 0;
        cFE3DMenu* menu = new ("f3rdrShortBioMnu", 0) cFE3DMenu(this, group, kMenu_Vertical, kAlignLeft, 0);
        {
            cFE3DWTextEntry* entry =
                new ("f3drdrBstTXTNTRY", 0) cFE3DWTextEntry(this, menu, cAppMan::TheAppMan->MenuFont);
            cFE3DWTextEntry* value =
                new ("f3drdrBstvalues", 0) cFE3DWTextEntry(this, entry, cAppMan::TheAppMan->MenuFont);
            cFE3DWSingleLineText* venue =
                new ("f3drdrBstvenue", 0) cFE3DWSingleLineText(this, value, cAppMan::TheAppMan->MenuFont);
            entry->EntryAlignment = kAlignTop | kAlignRight;
            entry->setWidget(value);
            entry->WidgetAlignment = kAlignTop | kAlignLeft;
            entry->Spacing = 15.0f;
            value->EntryAlignment = kAlignTop | kAlignLeft;
            value->WidgetAlignment = kAlignTop | kAlignLeft;
            value->EntryBox = place;
            value->setWidget(venue);
            entry->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
            value->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
            venue->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
            static_cast<cFE3DWSingleLineText*>(entry->Entry)->setUnicodeStringByID(kFEBest1);
            if (bests.MostFrags.Value <= 0) {
                widenText(gProfileLineTexts[line], "-");
                venue->setAsciiString("---");
            } else {
                usprintf(gProfileLineTexts[line], "%d", bests.MostFrags.Value);
                venue->setAsciiString(trackRecord(bests.MostFrags.Track).Name);
            }
            value->setText(gProfileLineTexts[line++]);
            static_cast<cFE3DWSingleLineText*>(entry->Entry)->setShadow(0);
            static_cast<cFE3DWSingleLineText*>(entry->Entry)->setTextScale(0.8f);
            static_cast<cFE3DWSingleLineText*>(value->Entry)->setShadow(0);
            static_cast<cFE3DWSingleLineText*>(value->Entry)->setTextScale(0.8f);
            venue->setShadow(0);
            venue->setTextScale(0.8f);
            menu->addEntry(entry);
        }
        {
            cFE3DWTextEntry* entry =
                new ("f3drdrBstTXTNTRY", 0) cFE3DWTextEntry(this, menu, cAppMan::TheAppMan->MenuFont);
            cFE3DWTextEntry* value =
                new ("f3drdrBstvalues", 0) cFE3DWTextEntry(this, entry, cAppMan::TheAppMan->MenuFont);
            cFE3DWSingleLineText* venue =
                new ("f3drdrBstvenue", 0) cFE3DWSingleLineText(this, value, cAppMan::TheAppMan->MenuFont);
            entry->EntryAlignment = kAlignTop | kAlignRight;
            entry->setWidget(value);
            entry->WidgetAlignment = kAlignTop | kAlignLeft;
            entry->Spacing = 15.0f;
            value->EntryAlignment = kAlignTop | kAlignLeft;
            value->WidgetAlignment = kAlignTop | kAlignLeft;
            value->EntryBox = place;
            value->setWidget(venue);
            entry->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
            value->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
            venue->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
            static_cast<cFE3DWSingleLineText*>(entry->Entry)->setUnicodeStringByID(kFEBest2);
            if (bests.MostWipeouts.Value <= 0) {
                widenText(gProfileLineTexts[line], "-");
                venue->setAsciiString("---");
            } else {
                usprintf(gProfileLineTexts[line], "%d", bests.MostWipeouts.Value);
                venue->setAsciiString(trackRecord(bests.MostWipeouts.Track).Name);
            }
            value->setText(gProfileLineTexts[line++]);
            static_cast<cFE3DWSingleLineText*>(entry->Entry)->setShadow(0);
            static_cast<cFE3DWSingleLineText*>(entry->Entry)->setTextScale(0.8f);
            static_cast<cFE3DWSingleLineText*>(value->Entry)->setShadow(0);
            static_cast<cFE3DWSingleLineText*>(value->Entry)->setTextScale(0.8f);
            venue->setShadow(0);
            venue->setTextScale(0.8f);
            menu->addEntry(entry);
        }
        {
            cFE3DWTextEntry* entry =
                new ("f3drdrBstTXTNTRY", 0) cFE3DWTextEntry(this, menu, cAppMan::TheAppMan->MenuFont);
            cFE3DWTextEntry* value =
                new ("f3drdrBstvalues", 0) cFE3DWTextEntry(this, entry, cAppMan::TheAppMan->MenuFont);
            cFE3DWSingleLineText* venue =
                new ("f3drdrBstvenue", 0) cFE3DWSingleLineText(this, value, cAppMan::TheAppMan->MenuFont);
            entry->EntryAlignment = kAlignTop | kAlignRight;
            entry->setWidget(value);
            entry->WidgetAlignment = kAlignTop | kAlignLeft;
            entry->Spacing = 15.0f;
            value->EntryAlignment = kAlignTop | kAlignLeft;
            value->WidgetAlignment = kAlignTop | kAlignLeft;
            value->EntryBox = place;
            value->setWidget(venue);
            entry->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
            value->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
            venue->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
            static_cast<cFE3DWSingleLineText*>(entry->Entry)->setUnicodeStringByID(kFEBest3);
            if (bests.MostTricks.Value <= 0) {
                widenText(gProfileLineTexts[line], "-");
                venue->setAsciiString("---");
            } else {
                usprintf(gProfileLineTexts[line], "%d", bests.MostTricks.Value);
                venue->setAsciiString(trackRecord(bests.MostTricks.Track).Name);
            }
            value->setText(gProfileLineTexts[line++]);
            static_cast<cFE3DWSingleLineText*>(entry->Entry)->setShadow(0);
            static_cast<cFE3DWSingleLineText*>(entry->Entry)->setTextScale(0.8f);
            static_cast<cFE3DWSingleLineText*>(value->Entry)->setShadow(0);
            static_cast<cFE3DWSingleLineText*>(value->Entry)->setTextScale(0.8f);
            venue->setShadow(0);
            venue->setTextScale(0.8f);
            menu->addEntry(entry);
        }
        {
            cFE3DWTextEntry* entry =
                new ("f3drdrBstTXTNTRY", 0) cFE3DWTextEntry(this, menu, cAppMan::TheAppMan->MenuFont);
            cFE3DWTextEntry* value =
                new ("f3drdrBstvalues", 0) cFE3DWTextEntry(this, entry, cAppMan::TheAppMan->MenuFont);
            cFE3DWSingleLineText* venue =
                new ("f3drdrBstvenue", 0) cFE3DWSingleLineText(this, value, cAppMan::TheAppMan->MenuFont);
            entry->EntryAlignment = kAlignTop | kAlignRight;
            entry->setWidget(value);
            entry->WidgetAlignment = kAlignTop | kAlignLeft;
            entry->Spacing = 15.0f;
            value->EntryAlignment = kAlignTop | kAlignLeft;
            value->WidgetAlignment = kAlignTop | kAlignLeft;
            value->EntryBox = place;
            value->setWidget(venue);
            entry->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
            value->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
            venue->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
            static_cast<cFE3DWSingleLineText*>(entry->Entry)->setUnicodeStringByID(kFEBest9);
            if (bests.MostTricksAtLevel[0].Value <= 0) {
                widenText(gProfileLineTexts[line], "-");
                venue->setAsciiString("---");
            } else {
                usprintf(gProfileLineTexts[line], "%d", bests.MostTricksAtLevel[0].Value);
                venue->setAsciiString(trackRecord(bests.MostTricksAtLevel[0].Track).Name);
            }
            value->setText(gProfileLineTexts[line++]);
            static_cast<cFE3DWSingleLineText*>(entry->Entry)->setShadow(0);
            static_cast<cFE3DWSingleLineText*>(entry->Entry)->setTextScale(0.8f);
            static_cast<cFE3DWSingleLineText*>(value->Entry)->setShadow(0);
            static_cast<cFE3DWSingleLineText*>(value->Entry)->setTextScale(0.8f);
            venue->setShadow(0);
            venue->setTextScale(0.8f);
            menu->addEntry(entry);
        }
        {
            cFE3DWTextEntry* entry =
                new ("f3drdrBstTXTNTRY", 0) cFE3DWTextEntry(this, menu, cAppMan::TheAppMan->MenuFont);
            cFE3DWTextEntry* value =
                new ("f3drdrBstvalues", 0) cFE3DWTextEntry(this, entry, cAppMan::TheAppMan->MenuFont);
            cFE3DWSingleLineText* venue =
                new ("f3drdrBstvenue", 0) cFE3DWSingleLineText(this, value, cAppMan::TheAppMan->MenuFont);
            entry->EntryAlignment = kAlignTop | kAlignRight;
            entry->setWidget(value);
            entry->WidgetAlignment = kAlignTop | kAlignLeft;
            entry->Spacing = 15.0f;
            value->EntryAlignment = kAlignTop | kAlignLeft;
            value->WidgetAlignment = kAlignTop | kAlignLeft;
            value->EntryBox = place;
            value->setWidget(venue);
            entry->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
            value->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
            venue->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
            static_cast<cFE3DWSingleLineText*>(entry->Entry)->setUnicodeStringByID(kFEBest10);
            if (bests.MostTricksAtLevel[1].Value <= 0) {
                widenText(gProfileLineTexts[line], "-");
                venue->setAsciiString("---");
            } else {
                usprintf(gProfileLineTexts[line], "%d", bests.MostTricksAtLevel[1].Value);
                venue->setAsciiString(trackRecord(bests.MostTricksAtLevel[1].Track).Name);
            }
            value->setText(gProfileLineTexts[line++]);
            static_cast<cFE3DWSingleLineText*>(entry->Entry)->setShadow(0);
            static_cast<cFE3DWSingleLineText*>(entry->Entry)->setTextScale(0.8f);
            static_cast<cFE3DWSingleLineText*>(value->Entry)->setShadow(0);
            static_cast<cFE3DWSingleLineText*>(value->Entry)->setTextScale(0.8f);
            venue->setShadow(0);
            venue->setTextScale(0.8f);
            menu->addEntry(entry);
        }
        {
            cFE3DWTextEntry* entry =
                new ("f3drdrBstTXTNTRY", 0) cFE3DWTextEntry(this, menu, cAppMan::TheAppMan->MenuFont);
            cFE3DWTextEntry* value =
                new ("f3drdrBstvalues", 0) cFE3DWTextEntry(this, entry, cAppMan::TheAppMan->MenuFont);
            cFE3DWSingleLineText* venue =
                new ("f3drdrBstvenue", 0) cFE3DWSingleLineText(this, value, cAppMan::TheAppMan->MenuFont);
            entry->EntryAlignment = kAlignTop | kAlignRight;
            entry->setWidget(value);
            entry->WidgetAlignment = kAlignTop | kAlignLeft;
            entry->Spacing = 15.0f;
            value->EntryAlignment = kAlignTop | kAlignLeft;
            value->WidgetAlignment = kAlignTop | kAlignLeft;
            value->EntryBox = place;
            value->setWidget(venue);
            entry->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
            value->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
            venue->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
            static_cast<cFE3DWSingleLineText*>(entry->Entry)->setUnicodeStringByID(kFEBest11);
            if (bests.MostTricksAtLevel[2].Value <= 0) {
                widenText(gProfileLineTexts[line], "-");
                venue->setAsciiString("---");
            } else {
                usprintf(gProfileLineTexts[line], "%d", bests.MostTricksAtLevel[2].Value);
                venue->setAsciiString(trackRecord(bests.MostTricksAtLevel[2].Track).Name);
            }
            value->setText(gProfileLineTexts[line++]);
            static_cast<cFE3DWSingleLineText*>(entry->Entry)->setShadow(0);
            static_cast<cFE3DWSingleLineText*>(entry->Entry)->setTextScale(0.8f);
            static_cast<cFE3DWSingleLineText*>(value->Entry)->setShadow(0);
            static_cast<cFE3DWSingleLineText*>(value->Entry)->setTextScale(0.8f);
            venue->setShadow(0);
            venue->setTextScale(0.8f);
            menu->addEntry(entry);
        }
        {
            cFE3DWTextEntry* entry =
                new ("f3drdrBstTXTNTRY", 0) cFE3DWTextEntry(this, menu, cAppMan::TheAppMan->MenuFont);
            cFE3DWTextEntry* value =
                new ("f3drdrBstvalues", 0) cFE3DWTextEntry(this, entry, cAppMan::TheAppMan->MenuFont);
            cFE3DWSingleLineText* venue =
                new ("f3drdrBstvenue", 0) cFE3DWSingleLineText(this, value, cAppMan::TheAppMan->MenuFont);
            entry->EntryAlignment = kAlignTop | kAlignRight;
            entry->setWidget(value);
            entry->WidgetAlignment = kAlignTop | kAlignLeft;
            entry->Spacing = 15.0f;
            value->EntryAlignment = kAlignTop | kAlignLeft;
            value->WidgetAlignment = kAlignTop | kAlignLeft;
            value->EntryBox = place;
            value->setWidget(venue);
            entry->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
            value->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
            venue->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
            static_cast<cFE3DWSingleLineText*>(entry->Entry)->setUnicodeStringByID(kFEBest12);
            if (bests.MostTricksAtLevel[3].Value <= 0) {
                widenText(gProfileLineTexts[line], "-");
                venue->setAsciiString("---");
            } else {
                usprintf(gProfileLineTexts[line], "%d", bests.MostTricksAtLevel[3].Value);
                venue->setAsciiString(trackRecord(bests.MostTricksAtLevel[3].Track).Name);
            }
            value->setText(gProfileLineTexts[line++]);
            static_cast<cFE3DWSingleLineText*>(entry->Entry)->setShadow(0);
            static_cast<cFE3DWSingleLineText*>(entry->Entry)->setTextScale(0.8f);
            static_cast<cFE3DWSingleLineText*>(value->Entry)->setShadow(0);
            static_cast<cFE3DWSingleLineText*>(value->Entry)->setTextScale(0.8f);
            venue->setShadow(0);
            venue->setTextScale(0.8f);
            menu->addEntry(entry);
        }
        {
            cFE3DWTextEntry* entry =
                new ("f3drdrBstTXTNTRY", 0) cFE3DWTextEntry(this, menu, cAppMan::TheAppMan->MenuFont);
            cFE3DWTextEntry* value =
                new ("f3drdrBstvalues", 0) cFE3DWTextEntry(this, entry, cAppMan::TheAppMan->MenuFont);
            cFE3DWSingleLineText* venue =
                new ("f3drdrBstvenue", 0) cFE3DWSingleLineText(this, value, cAppMan::TheAppMan->MenuFont);
            entry->EntryAlignment = kAlignTop | kAlignRight;
            entry->setWidget(value);
            entry->WidgetAlignment = kAlignTop | kAlignLeft;
            entry->Spacing = 15.0f;
            value->EntryAlignment = kAlignTop | kAlignLeft;
            value->WidgetAlignment = kAlignTop | kAlignLeft;
            value->EntryBox = place;
            value->setWidget(venue);
            entry->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
            value->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
            venue->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
            static_cast<cFE3DWSingleLineText*>(entry->Entry)->setUnicodeStringByID(kFEBest13);
            if (bests.MostTricksAtLevel[4].Value <= 0) {
                widenText(gProfileLineTexts[line], "-");
                venue->setAsciiString("---");
            } else {
                usprintf(gProfileLineTexts[line], "%d", bests.MostTricksAtLevel[4].Value);
                venue->setAsciiString(trackRecord(bests.MostTricksAtLevel[4].Track).Name);
            }
            value->setText(gProfileLineTexts[line++]);
            static_cast<cFE3DWSingleLineText*>(entry->Entry)->setShadow(0);
            static_cast<cFE3DWSingleLineText*>(entry->Entry)->setTextScale(0.8f);
            static_cast<cFE3DWSingleLineText*>(value->Entry)->setShadow(0);
            static_cast<cFE3DWSingleLineText*>(value->Entry)->setTextScale(0.8f);
            venue->setShadow(0);
            venue->setTextScale(0.8f);
            menu->addEntry(entry);
        }
        {
            cFE3DWTextEntry* entry =
                new ("f3drdrBstTXTNTRY", 0) cFE3DWTextEntry(this, menu, cAppMan::TheAppMan->MenuFont);
            cFE3DWTextEntry* value =
                new ("f3drdrBstvalues", 0) cFE3DWTextEntry(this, entry, cAppMan::TheAppMan->MenuFont);
            cFE3DWSingleLineText* venue =
                new ("f3drdrBstvenue", 0) cFE3DWSingleLineText(this, value, cAppMan::TheAppMan->MenuFont);
            entry->EntryAlignment = kAlignTop | kAlignRight;
            entry->setWidget(value);
            entry->WidgetAlignment = kAlignTop | kAlignLeft;
            entry->Spacing = 15.0f;
            value->EntryAlignment = kAlignTop | kAlignLeft;
            value->WidgetAlignment = kAlignTop | kAlignLeft;
            value->EntryBox = place;
            value->setWidget(venue);
            entry->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
            value->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
            venue->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
            static_cast<cFE3DWSingleLineText*>(entry->Entry)->setUnicodeStringByID(kFEBest14);
            if (bests.MostTricksAtLevel[5].Value <= 0) {
                widenText(gProfileLineTexts[line], "-");
                venue->setAsciiString("---");
            } else {
                usprintf(gProfileLineTexts[line], "%d", bests.MostTricksAtLevel[5].Value);
                venue->setAsciiString(trackRecord(bests.MostTricksAtLevel[5].Track).Name);
            }
            value->setText(gProfileLineTexts[line++]);
            static_cast<cFE3DWSingleLineText*>(entry->Entry)->setShadow(0);
            static_cast<cFE3DWSingleLineText*>(entry->Entry)->setTextScale(0.8f);
            static_cast<cFE3DWSingleLineText*>(value->Entry)->setShadow(0);
            static_cast<cFE3DWSingleLineText*>(value->Entry)->setTextScale(0.8f);
            venue->setShadow(0);
            venue->setTextScale(0.8f);
            menu->addEntry(entry);
        }
        {
            cFE3DWTextEntry* entry =
                new ("f3drdrBstTXTNTRY", 0) cFE3DWTextEntry(this, menu, cAppMan::TheAppMan->MenuFont);
            cFE3DWTextEntry* value =
                new ("f3drdrBstvalues", 0) cFE3DWTextEntry(this, entry, cAppMan::TheAppMan->MenuFont);
            cFE3DWSingleLineText* venue =
                new ("f3drdrBstvenue", 0) cFE3DWSingleLineText(this, value, cAppMan::TheAppMan->MenuFont);
            entry->EntryAlignment = kAlignTop | kAlignRight;
            entry->setWidget(value);
            entry->WidgetAlignment = kAlignTop | kAlignLeft;
            entry->Spacing = 15.0f;
            value->EntryAlignment = kAlignTop | kAlignLeft;
            value->WidgetAlignment = kAlignTop | kAlignLeft;
            value->EntryBox = place;
            value->setWidget(venue);
            entry->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
            value->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
            venue->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
            static_cast<cFE3DWSingleLineText*>(entry->Entry)->setUnicodeStringByID(kFEBest4);
            if (bests.MostUberTricks.Value <= 0) {
                widenText(gProfileLineTexts[line], "-");
                venue->setAsciiString("---");
            } else {
                usprintf(gProfileLineTexts[line], "%d", bests.MostUberTricks.Value);
                venue->setAsciiString(trackRecord(bests.MostUberTricks.Track).Name);
            }
            value->setText(gProfileLineTexts[line++]);
            static_cast<cFE3DWSingleLineText*>(entry->Entry)->setShadow(0);
            static_cast<cFE3DWSingleLineText*>(entry->Entry)->setTextScale(0.8f);
            static_cast<cFE3DWSingleLineText*>(value->Entry)->setShadow(0);
            static_cast<cFE3DWSingleLineText*>(value->Entry)->setTextScale(0.8f);
            venue->setShadow(0);
            venue->setTextScale(0.8f);
            menu->addEntry(entry);
        }
        {
            cFE3DWTextEntry* entry =
                new ("f3drdrBstTXTNTRY", 0) cFE3DWTextEntry(this, menu, cAppMan::TheAppMan->MenuFont);
            cFE3DWTextEntry* value =
                new ("f3drdrBstvalues", 0) cFE3DWTextEntry(this, entry, cAppMan::TheAppMan->MenuFont);
            cFE3DWSingleLineText* venue =
                new ("f3drdrBstvenue", 0) cFE3DWSingleLineText(this, value, cAppMan::TheAppMan->MenuFont);
            entry->EntryAlignment = kAlignTop | kAlignRight;
            entry->setWidget(value);
            entry->WidgetAlignment = kAlignTop | kAlignLeft;
            entry->Spacing = 15.0f;
            value->EntryAlignment = kAlignTop | kAlignLeft;
            value->WidgetAlignment = kAlignTop | kAlignLeft;
            value->EntryBox = place;
            value->setWidget(venue);
            entry->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
            value->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
            venue->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
            static_cast<cFE3DWSingleLineText*>(entry->Entry)->setUnicodeStringByID(kFEBest5);
            if (bests.LongestTimes[0].Value <= 0.0f) {
                widenText(gProfileLineTexts[line], "-");
                venue->setAsciiString("---");
            } else {
                formatRaceTime(EA::Math::floatToInt(bests.LongestTimes[0].Value * 100.0f), gProfileLineTexts[line]);
                venue->setAsciiString(trackRecord(bests.LongestTimes[0].Track).Name);
            }
            value->setText(gProfileLineTexts[line++]);
            static_cast<cFE3DWSingleLineText*>(entry->Entry)->setShadow(0);
            static_cast<cFE3DWSingleLineText*>(entry->Entry)->setTextScale(0.8f);
            static_cast<cFE3DWSingleLineText*>(value->Entry)->setShadow(0);
            static_cast<cFE3DWSingleLineText*>(value->Entry)->setTextScale(0.8f);
            venue->setShadow(0);
            venue->setTextScale(0.8f);
            menu->addEntry(entry);
        }
        {
            cFE3DWTextEntry* entry =
                new ("f3drdrBstTXTNTRY", 0) cFE3DWTextEntry(this, menu, cAppMan::TheAppMan->MenuFont);
            cFE3DWTextEntry* value =
                new ("f3drdrBstvalues", 0) cFE3DWTextEntry(this, entry, cAppMan::TheAppMan->MenuFont);
            cFE3DWSingleLineText* venue =
                new ("f3drdrBstvenue", 0) cFE3DWSingleLineText(this, value, cAppMan::TheAppMan->MenuFont);
            entry->EntryAlignment = kAlignTop | kAlignRight;
            entry->setWidget(value);
            entry->WidgetAlignment = kAlignTop | kAlignLeft;
            entry->Spacing = 15.0f;
            value->EntryAlignment = kAlignTop | kAlignLeft;
            value->WidgetAlignment = kAlignTop | kAlignLeft;
            value->EntryBox = place;
            value->setWidget(venue);
            entry->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
            value->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
            venue->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
            static_cast<cFE3DWSingleLineText*>(entry->Entry)->setUnicodeStringByID(kFEBest6);
            if (bests.LongestTimes[1].Value <= 0.0f) {
                widenText(gProfileLineTexts[line], "-");
                venue->setAsciiString("---");
            } else {
                formatRaceTime(EA::Math::floatToInt(bests.LongestTimes[1].Value * 100.0f), gProfileLineTexts[line]);
                venue->setAsciiString(trackRecord(bests.LongestTimes[1].Track).Name);
            }
            value->setText(gProfileLineTexts[line++]);
            static_cast<cFE3DWSingleLineText*>(entry->Entry)->setShadow(0);
            static_cast<cFE3DWSingleLineText*>(entry->Entry)->setTextScale(0.8f);
            static_cast<cFE3DWSingleLineText*>(value->Entry)->setShadow(0);
            static_cast<cFE3DWSingleLineText*>(value->Entry)->setTextScale(0.8f);
            venue->setShadow(0);
            venue->setTextScale(0.8f);
            menu->addEntry(entry);
        }
        {
            cFE3DWTextEntry* entry =
                new ("f3drdrBstTXTNTRY", 0) cFE3DWTextEntry(this, menu, cAppMan::TheAppMan->MenuFont);
            cFE3DWTextEntry* value =
                new ("f3drdrBstvalues", 0) cFE3DWTextEntry(this, entry, cAppMan::TheAppMan->MenuFont);
            cFE3DWSingleLineText* venue =
                new ("f3drdrBstvenue", 0) cFE3DWSingleLineText(this, value, cAppMan::TheAppMan->MenuFont);
            entry->EntryAlignment = kAlignTop | kAlignRight;
            entry->setWidget(value);
            entry->WidgetAlignment = kAlignTop | kAlignLeft;
            entry->Spacing = 15.0f;
            value->EntryAlignment = kAlignTop | kAlignLeft;
            value->WidgetAlignment = kAlignTop | kAlignLeft;
            value->EntryBox = place;
            value->setWidget(venue);
            entry->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
            value->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
            venue->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
            static_cast<cFE3DWSingleLineText*>(entry->Entry)->setUnicodeStringByID(kFEBest7);
            if (bests.LongestTimes[2].Value <= 0.0f) {
                widenText(gProfileLineTexts[line], "-");
                venue->setAsciiString("---");
            } else {
                formatRaceTime(EA::Math::floatToInt(bests.LongestTimes[2].Value * 100.0f), gProfileLineTexts[line]);
                venue->setAsciiString(trackRecord(bests.LongestTimes[2].Track).Name);
            }
            value->setText(gProfileLineTexts[line++]);
            static_cast<cFE3DWSingleLineText*>(entry->Entry)->setShadow(0);
            static_cast<cFE3DWSingleLineText*>(entry->Entry)->setTextScale(0.8f);
            static_cast<cFE3DWSingleLineText*>(value->Entry)->setShadow(0);
            static_cast<cFE3DWSingleLineText*>(value->Entry)->setTextScale(0.8f);
            venue->setShadow(0);
            venue->setTextScale(0.8f);
            menu->addEntry(entry);
        }
        cFE3DWTextEntry* entry = new ("f3drdrBstTXTNTRY", 0) cFE3DWTextEntry(this, menu, cAppMan::TheAppMan->MenuFont);
        cFE3DWSingleLineText* venue =
            new ("f3drdrBstfavvenue", 0) cFE3DWSingleLineText(this, entry, cAppMan::TheAppMan->MenuFont);
        entry->EntryAlignment = kAlignTop | kAlignRight;
        entry->setWidget(venue);
        entry->Spacing = 15.0f;
        entry->WidgetAlignment = kAlignTop | kAlignLeft;
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setUnicodeStringByID(kFEBest8);
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setShadow(0);
        entry->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setTextScale(0.8f);
        venue->setShadow(0);
        venue->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        venue->setTextScale(0.8f);
        int favourite = 13;
        unsigned int most = 0;
        for (int i = 0; i < 13; i++) {
            if (bests.TimesRidden[i] > most) {
                most = bests.TimesRidden[i];
                favourite = i;
            }
        }
        if (favourite != 13) {
            sprintf(gProfileVenueText, "%s (%d)", trackRecord(favourite).Name, most);
            venue->setAsciiString(gProfileVenueText);
        } else {
            venue->setAsciiString("---");
        }
        menu->addEntry(entry);
        menu->setOrientation(kMenu_Vertical);
        menu->setPosition(390.0f, 135.0f, 0.0f, 1.0f);
        menu->setAlignment(kAlignLeft);
        menu->setSpacing(3.0f);
        group->addToEnd(menu);
    }
    cFE3DWSingleLineText* title =
        new ("f3colmntitle", 0) cFE3DWSingleLineText(this, group, cAppMan::TheAppMan->MenuFont);
    title->setUnicodeStringByID(kFEBestResults);
    title->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
    title->setShadow(0);
    title->setPosition(375.0f, 110.0f, 0.0f, 1.0f);
    title->setTextScale(0.8f);
    group->addToEnd(title);
    title = new ("f3colmntitle", 0) cFE3DWSingleLineText(this, group, cAppMan::TheAppMan->MenuFont);
    title->setUnicodeStringByID(kFEBestVenue);
    title->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
    title->setShadow(0);
    title->setPosition(500.0f, 110.0f, 0.0f, 1.0f);
    title->setTextScale(0.8f);
    group->addToEnd(title);
    group->setActive(1);
}
#endif

INCLUDE_RODATA("fe/fe3dstates_character", D_003AFAC0);

INCLUDE_ASM("fe/fe3dstates_character", onCreateScreen__22cFE3DStateRiderProfile);
#ifdef SKIP_ASM
void cFE3DStateRiderProfile::onCreateScreen()
{
    createScreen(105.0f, kFETitleRiderProfile, kCommand_PlayVideo | kCommand_Previous);
    enableButtons(kCommand_PlayVideo | kCommand_Previous);
    OptionsAllowed = 0;
    createPages();
    static const int ids[] = { kFERiderBio, kFERiderBackStory, kFERiderStatus, kFERiderBest, kFERiderInterview };
    cFE3DMenu* menu = Menu;
    for (int i = 0; i < kNumProfilePages; i++) {
        cFE3DWSingleLineText* item = new ("f3wsngltxt", 0)
            cFE3DWSingleLineText(this, menu, cAppMan::TheAppMan->TitleFont);
        item->setTextScale(kMenuTextScale);
        item->setUnicodeStringByID(ids[i]);
        item->ID = i;
        menu->addEntry(item);
        PageGroups[i] = new ("f3rdrPrflGrp", 0) cFE3DWGroup(this);
        PageGroups[i]->setDrawLayer(4);
        addWidgetToEnd(PageGroups[i]);
    }
    createBiographyPage();
    createBackstoryPage();
    createRecordsPage();
    createBestsPage();
    createInterviewPage();
    for (int i = 0; i < kNumProfilePages; i++) {
        PageGroups[i]->format();
        PageGroups[i]->setVisible(false);
    }
    PageGroups[kProfilePage_Biography]->setVisible(true);
    MenuPanel->DrawLayer = 4;
    TitlePanel->DrawLayer = 8;
    BottomPanel->DrawLayer = 8;
    HelpText->setSize(420.0f, 40.0f, 0.0f, 0.0f);
    finishList();
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", onUpdate__22cFE3DStateRiderProfile);
#ifdef SKIP_ASM
void cFE3DStateRiderProfile::onUpdate()
{
    if (PicturesLoaded == 0) {
        if (finishPictureLoad(cAppMan::TheAppMan->Pictures)) {
            PicturesLoaded = 1;
        }
    }
    cFE3DState::onUpdate();
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", createNextState__22cFE3DStateRiderProfile);
#ifdef SKIP_ASM
cFE3DState* cFE3DStateRiderProfile::createNextState()
{
    getButton(kCommand_PlayVideo);
    cFE3DStateVideo* next = new ("f3rdrRNKVideo", 0) cFE3DStateVideo;
    int rider = gGameData.getRiderId(*gGameData.getSlotIdPointer(UserNum));
    char path[0x100];
    sprintf(path, "data/video/rr_%s.mpc", riderRecord(rider).Prefix);
    next->setFileName(path);
    return next;
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", onGainFocus__22cFE3DStateRiderProfileP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateRiderProfile::onGainFocus(cFE3DState* other)
{
    cAppMan::TheAppMan->FE3D->Sound->playCharacterMusic();
    char character = *gGameData.getSlotIdPointer(UserNum);
    if (PicturesLoaded == 0) {
        int file;
        switch (gGameData.getRiderId(character)) {
        case RIDER_EDDIE:
            file = 0x11;
            break;
        case RIDER_KAORI:
            file = 0x14;
            break;
        case RIDER_LUTHER:
            file = 0x13;
            break;
        case RIDER_MAC:
            file = 0x15;
            break;
        case RIDER_MOBY:
            file = 0x16;
            break;
        case RIDER_ZOE:
            file = 0x17;
            break;
        case RIDER_JP:
            file = 0x12;
            break;
        case RIDER_ELISE:
            file = 0x10;
            break;
        case RIDER_PSYMON:
            file = 0x18;
            break;
        case RIDER_SEEIAH:
            file = 0x19;
            break;
        case RIDER_BRODI:
            file = 0x1A;
            break;
        case RIDER_MARISOL:
            file = 0x1B;
            break;
        }
        static_cast<cPictureMan*>(cAppMan::TheAppMan->Pictures)->loadProfilePictures(file, 0);
    }
    int selected = gGameData.getRank(character);
    RankList->setSelectedByIndex(selected);
    RankList->Selected->setFocus(1);
    t4Vector position = RankList->Selected->Position;
    t4Vector cell = RankList->CellSize;
    t4Vector size;
    RankList->Selected->getSize(&size);
    RowMarker->setPosition(0.0f, position.Vector.Y + (size.Vector.Y - cell.Vector.Y) * 0.5f - 2.0f, 0.0f, 1.0f);
    cFE3DState::onGainFocus(other);
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", onSelect__22cFE3DStateRiderProfileP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateRiderProfile::onSelect(cFE3DWidget* widget)
{
    if (Menu->Selected->ID == kProfilePage_Status) {
        if (static_cast<cFE3DWidget*>(getButton(kCommand_PlayVideo))->Enabled) {
            cFE3DState::onSelect(widget);
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", onBack__22cFE3DStateRiderProfileP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateRiderProfile::onBack(cFE3DWidget* widget)
{
    if (1 == PicturesLoaded) {
        cFE3DState::onBack(widget);
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", onSelectionChange__22cFE3DStateRiderProfileP11cFE3DWidgetT1);
#ifdef SKIP_ASM
void cFE3DStateRiderProfile::onSelectionChange(cFE3DWidget* previous, cFE3DWidget* next)
{
    cFE3DState::onSelectionChange(previous, next);
    for (int i = 0; i < kNumProfilePages; i++) {
        PageGroups[i]->setVisible(false);
        PageGroups[i]->setActive(0);
    }
    if (next->ID == kProfilePage_Status) {
        enableButtons(kCommand_PlayVideo | kCommand_Previous);
        if (RankList->Selected->ID == 0) {
            static_cast<cFE3DWidget*>(getButton(kCommand_PlayVideo))->setEnabled(1);
        } else {
            static_cast<cFE3DWidget*>(getButton(kCommand_PlayVideo))->setEnabled(0);
        }
    } else {
        enableButtons(kCommand_Previous);
    }
    switch (next->ID) {
    case kProfilePage_Biography:
        setTextByID(HelpText, kFEHelp_RiderBio);
        Portrait->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        Portrait->Texture = 0x7C;
        PageGroups[kProfilePage_Biography]->setVisible(true);
        PageGroups[kProfilePage_Biography]->setActive(1);
        break;
    case kProfilePage_Status:
        setTextByID(HelpText, kFEHelp_RiderWCStatus);
        Portrait->setColour(tARGB(1.0f, 0.5f, 0.5f, 0.5f));
        Portrait->Texture = 0x7D;
        PageGroups[kProfilePage_Status]->setVisible(true);
        PageGroups[kProfilePage_Status]->setActive(1);
        break;
    case kProfilePage_Interview:
        setTextByID(HelpText, kFEHelp_RiderInterview);
        Portrait->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        Portrait->Texture = 0x7F;
        PageGroups[kProfilePage_Interview]->setVisible(true);
        PageGroups[kProfilePage_Interview]->setActive(1);
        break;
    case kProfilePage_Backstory:
        setTextByID(HelpText, kFEHelp_RiderBackstory);
        Portrait->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        Portrait->Texture = 0x7D;
        PageGroups[kProfilePage_Backstory]->setVisible(true);
        PageGroups[kProfilePage_Backstory]->setActive(1);
        break;
    case kProfilePage_Bests:
        setTextByID(HelpText, kFEHelp_RiderBest);
        Portrait->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        Portrait->Texture = 0x7E;
        PageGroups[kProfilePage_Bests]->setVisible(true);
        PageGroups[kProfilePage_Bests]->setActive(1);
        break;
    }
    HelpText->format();
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", onCreateScreen__18cFE3DStateHintBook);
#ifdef SKIP_ASM
void cFE3DStateHintBook::onCreateScreen()
{
    createScreen(105.0f, kFETitleDiary, kCommand_Select | kCommand_Previous | kCommand_Options);
    static const int ids[] = { kFEDiary };
    cFE3DMenu* menu = Menu;
    for (int i = 0; i < static_cast<int>(sizeof(ids) / sizeof(ids[0])); i++) {
        cFE3DWSingleLineText* item = new ("f3wsngltxt", 0)
            cFE3DWSingleLineText(this, menu, cAppMan::TheAppMan->TitleFont);
        item->setTextScale(kMenuTextScale);
        item->setUnicodeStringByID(ids[i]);
        item->ID = i;
        menu->addEntry(item);
    }
    finishList();
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", onSelect__18cFE3DStateHintBookP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateHintBook::onSelect(cFE3DWidget* widget)
{
    cFE3DState::onSelect(widget);
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", __21cFE3DStateCustomBoard);
#ifdef SKIP_ASM
cFE3DStateCustomBoard::cFE3DStateCustomBoard()
{
    PreviousBoard = 0;
    BoardType = 0;
    StatGroup = 0;
    for (int i = 0; i < 4; i++) {
        StatBars[i] = 0;
        StatTexts[i] = 0;
    }
    StatNames[0] = kCharTitleEdging;
    StatNames[1] = kCharTitleSpeed;
    StatNames[2] = kCharTitleStability;
    StatNames[3] = kCharTitleTricks;
}
#endif

INCLUDE_RODATA("fe/fe3dstates_character", D_003AFB58);

INCLUDE_ASM("fe/fe3dstates_character", onCreateScreen__21cFE3DStateCustomBoard);
#ifdef SKIP_ASM
// 99.8%, see doc/problematic_functions.md
void cFE3DStateCustomBoard::onCreateScreen()
{
    int player = UserNum;
    cFE3D* scene = cAppMan::TheAppMan->FE3D;
    gGameData.getSlotIdPointer(player);
    cFE3DCharacter* character = getChosenCharacter(scene, player);
    createScreen(105.0f, kFETitleCustomizeBoard, kCommand_Select | kCommand_Previous | kCommand_Options);
    cFE3DMenu* menu = Menu;
    for (int i = 0; i < 12; i++) {
        cFE3DWSingleLineText* item = new ("f3wsngltxt", 0)
            cFE3DWSingleLineText(this, menu, cAppMan::TheAppMan->TitleFont);
        item->ID = i;
        item->setTextScale(kMenuTextScale);
        menu->addEntry(item);
        item->setAsciiString(riderBoard(character->getRider(), i).Name);
        item->setEnabled(character->hasBoard(player, i));
    }
    StatGroup = new ("f3BoardattribGrp", 0) cFE3DWGroup(this, BottomPanel);
    static_cast<cFE3DWGroup*>(BottomPanel)->addToEnd(StatGroup);
    cFE3DWGroup* group = StatGroup;
    for (int i = 0; i < 4; i++) {
        float y = i * 15.0f + 45.0f;
        cFE3DWTextEntry* entry = new ("f3wtxtentry", 0) cFE3DWTextEntry(this, group, cAppMan::TheAppMan->MenuFont);
        cFE3DProgressBar* bar = new ("f3bar", 0) cFE3DProgressBar(this, entry);
        entry->setWidget(bar);
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setTextScale(0.7f);
        entry->setPosition(170.0f, y, 0.0f, 1.0f);
        entry->EntryAlignment = kAlignRight;
        entry->WidgetAlignment = kAlignLeft;
        entry->Entry->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        static_cast<cFE3DWSingleLineText*>(entry->Entry)->setShadow(1);
        entry->setText(StatNames[i]);
        entry->DrawLayer = 4;
        entry->Spacing = 8.0f;
        bar->setEmptyPicture(kFEPicture_BarEmpty);
        bar->setEndPicture(kFEPicture_BarEnd);
        bar->setFilledPicture(kFEPicture_BarFilled);
        bar->setFilledTileUV(100.0f, 1.0f);
        bar->setSize(250.0f, 10.0f, 0.0f, 0.0f);
        bar->setMaximum(100.0f);
        bar->setValue(0.0f);
        bar->setLimitColour(tARGB(1.0f, 1.0f, 0.0f, 0.0f));
        entry->format();
        cFE3DWBufferedSingleLineText* value = new ("f3wsngltxt", 0)
            cFE3DWBufferedSingleLineText(this, group, cAppMan::TheAppMan->MenuFont);
        value->setAsciiString("10/100");
        value->setTextScale(0.7f);
        value->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        value->DrawLayer = 4;
        value->setShadow(1);
        value->setPosition(
            450.0f, y - cAppMan::TheAppMan->MenuFont->MaxCharHeight * value->getTextScale() * 0.5f, 0.0f, 1.0f);
        StatBars[i] = bar;
        StatTexts[i] = value;
        group->addToEnd(entry);
        group->addToEnd(value);
    }
    resizePanel(kBoardPanelBottom);
    BoardType = new ("f3boadType", 0) cFE3DWSingleLineText(this, BottomPanel, cAppMan::TheAppMan->MenuFont);
    BoardType->setTextScale(kBoardTypeTextScale);
    BoardType->DrawLayer = 8;
    BoardType->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    BoardType->setShadow(1);
    BoardType->setPosition(kBoardTypeLeft, 18.0f, 0.0f, 1.0f);
    static_cast<cFE3DWGroup*>(BottomPanel)->addToEnd(BoardType);
    finishList();
    setBackFade(0);
    char current = character->getBoard();
    PreviousBoard = current;
    Menu->setSelectedByIndex(current);
    showBoard(Menu->Selected);
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", onGainFocus__21cFE3DStateCustomBoardP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateCustomBoard::onGainFocus(cFE3DState* other)
{
    cAppMan::TheAppMan->FE3D->Camera->moveForBoard(0);
    enterCustomBoard(&cAppMan::TheAppMan->FE3D->Stage);
    cFE3DState::onGainFocus(other);
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", onStartClosingBack__21cFE3DStateCustomBoard);
#ifdef SKIP_ASM
void cFE3DStateCustomBoard::onStartClosingBack()
{
    cAppMan::TheAppMan->FE3D->Camera->moveForBoard(1);
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", onBack__21cFE3DStateCustomBoardP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateCustomBoard::onBack(cFE3DWidget* widget)
{
    int player = UserNum;
    cFE3D* scene = cAppMan::TheAppMan->FE3D;
    gGameData.getSlotIdPointer(player);
    getChosenCharacter(scene, player)->setBoard(PreviousBoard);
    cFE3DState::onBack(widget);
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", onSelectionChange__21cFE3DStateCustomBoardP11cFE3DWidgetT1);
#ifdef SKIP_ASM
void cFE3DStateCustomBoard::onSelectionChange(cFE3DWidget* previous, cFE3DWidget* next)
{
    cFE3DState::onSelectionChange(previous, next);
    if (previous) {
        showBoard(next);
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", onSelect__21cFE3DStateCustomBoardP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateCustomBoard::onSelect(cFE3DWidget* widget)
{
    cFE3D* scene = cAppMan::TheAppMan->FE3D;
    char index = UserNum;
    char* value = gGameData.getSlotIdPointer(index);
    getChosenCharacter(scene, index)->applyLooks(*value);
    cFE3DState::onBack(widget);
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", showBoard__21cFE3DStateCustomBoardP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateCustomBoard::showBoard(cFE3DWidget* widget)
{
    int player = UserNum;
    int board = widget->ID;
    int character = *gGameData.getSlotIdPointer(player);
    cFE3D* scene = cAppMan::TheAppMan->FE3D;
    getChosenCharacter(scene, player)->setBoard(board);
    if (widget->Enabled) {
        tRiderStat stats[4];
        gGameData.getStatsWithBoard(character, board, stats);
        for (int i = 0; i < 4; i++) {
            StatBars[i]->setWidth(stats[i].Total * 5.0f);
            StatBars[i]->setMaximum(stats[i].Total);
            StatBars[i]->setValue(stats[i].Current);
            StatBars[i]->setFilledTileUV(stats[i].Total, 1.0f);
            StatBars[i]->setUpperLimit(static_cast<float>(stats[i].Current) + static_cast<float>(stats[i].BoardBonus));
            char text[16];
            sprintf(text, "%d/%d", stats[i].Current + stats[i].BoardBonus, stats[i].Total);
            StatTexts[i]->setAsciiString(text);
        }
        StatGroup->setVisible(true);
        setText(HelpText, "");
    } else {
        StatGroup->setVisible(false);
        int entry = board - 2;
        int names[] = {
            kFEHelp_LockedBoard1, kFEHelp_LockedBoard2, kFEHelp_LockedBoard3, kFEHelp_LockedBoard4,
            kFEHelp_LockedBoard5, kFEHelp_LockedBoard6, kFEHelp_LockedBoard7, kFEHelp_LockedBoard8,
            kFEHelp_LockedBoard9, kFEHelp_LockedBoard10,
        };
        setTextByID(HelpText, names[entry]);
    }
    HelpText->format();
    int index = gGameData.getRiderId(character);
    int kind;
    switch (riderBoard(index, board).Kind) {
    case kBoard_BX:
    default:
        kind = kCharBoardBX;
        break;
    case kBoard_Freestyle:
        kind = kCharBoardFreestyle;
        break;
    case kBoard_Alpine:
        kind = kCharBoardAlpine;
        break;
    }
    BoardType->setUnicodeStringByID(kind);
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", onCreateScreen__20cFE3DStateCustomBody);
#ifdef SKIP_ASM
void cFE3DStateCustomBody::onCreateScreen()
{
    int player = UserNum;
    cFE3D* scene = cAppMan::TheAppMan->FE3D;
    gGameData.getSlotIdPointer(player);
    cFE3DCharacter* character = getChosenCharacter(scene, player);
    createScreen(105.0f, kFETitleCustomizeOutfit, kCommand_Select | kCommand_Previous | kCommand_Options);
    cFE3DMenu* menu = Menu;
    for (int i = 0; i < 7; i++) {
        cFE3DWSingleLineText* item = new ("f3wsngltxt", 0)
            cFE3DWSingleLineText(this, menu, cAppMan::TheAppMan->TitleFont);
        item->setTextScale(kMenuTextScale);
        item->ID = i;
        menu->addEntry(item);
        item->setAsciiString(characterOutfit(character->getRider(), i).Name);
        item->setEnabled(character->canUseBody(player, i));
    }
    finishList();
    BackFade = kFade_None;
    char current = character->Body;
    PreviousOutfit = current;
    Menu->setSelectedByIndex(current);
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", onGainFocus__20cFE3DStateCustomBodyP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateCustomBody::onGainFocus(cFE3DState* other)
{
    int player = UserNum;
    cFE3D* scene = cAppMan::TheAppMan->FE3D;
    gGameData.getSlotIdPointer(player);
    cFE3DCharacter* character = getChosenCharacter(scene, player);
    Menu->setSelectedByIndex(character->getOutfit());
    showBodyText(Menu->Selected);
    cAppMan::TheAppMan->FE3D->Camera->moveForBody(0);
    enterCustomBody(&cAppMan::TheAppMan->FE3D->Stage);
    cFE3DState::onGainFocus(other);
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", onStartClosingBack__20cFE3DStateCustomBody);
#ifdef SKIP_ASM
void cFE3DStateCustomBody::onStartClosingBack()
{
    cAppMan::TheAppMan->FE3D->Camera->moveForBody(1);
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", onBack__20cFE3DStateCustomBodyP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateCustomBody::onBack(cFE3DWidget* widget)
{
    int player = UserNum;
    cFE3D* scene = cAppMan::TheAppMan->FE3D;
    gGameData.getSlotIdPointer(player);
    getChosenCharacter(scene, player)->setOutfit(PreviousOutfit);
    cFE3DState::onBack(widget);
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", onSelectionChange__20cFE3DStateCustomBodyP11cFE3DWidgetT1);
#ifdef SKIP_ASM
void cFE3DStateCustomBody::onSelectionChange(cFE3DWidget* previous, cFE3DWidget* next)
{
    cFE3DState::onSelectionChange(previous, next);
    if (previous) {
        int player = UserNum;
        cFE3D* scene = cAppMan::TheAppMan->FE3D;
        gGameData.getSlotIdPointer(player);
        getChosenCharacter(scene, player)->setOutfit(next->ID);
    }
    showBodyText(next);
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", onSelect__20cFE3DStateCustomBodyP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateCustomBody::onSelect(cFE3DWidget* widget)
{
    cFE3D* scene = cAppMan::TheAppMan->FE3D;
    char index = UserNum;
    char* value = gGameData.getSlotIdPointer(index);
    getChosenCharacter(scene, index)->applyLooks(*value);
    cFE3DState::onBack(widget);
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", showBodyText__20cFE3DStateCustomBodyP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateCustomBody::showBodyText(cFE3DWidget* widget)
{
    if (widget->Enabled) {
        setTextByID(HelpText, kFEHelp_UnlockedOutfit);
    } else {
        int texts[6] = {
            kFEHelp_LockedOutfit1, kFEHelp_LockedOutfit2, kFEHelp_LockedOutfit3, kFEHelp_LockedOutfit4,
            kFEHelp_LockedOutfit5, kFEHelp_LockedOutfit6,
        };
        int id = widget->ID;
        if (id >= 1 && id <= 6) {
            setTextByID(HelpText, texts[id - 1]);
        } else {
            setTextByID(HelpText, kFEHelp_UnlockedOutfit);
        }
    }
    HelpText->format();
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", _GLOBAL_$I$__25cFE3DStateCharacterSelect);

INCLUDE_ASM("fe/fe3dstates_character", func_0028E000);

INCLUDE_ASM("fe/fe3dstates_character", func_0028E008);

INCLUDE_ASM("fe/fe3dstates_character", func_0028E010);

INCLUDE_ASM("fe/fe3dstates_character", func_0028E018);

INCLUDE_ASM("fe/fe3dstates_character", setIcon__13cFE3DTextIconiff);

INCLUDE_ASM("fe/fe3dstates_character", func_0028E028);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AFB78);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AFBA0);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AFE70);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AFF50);

INCLUDE_RODATA("fe/fe3dstates_character", D_003B002C);

INCLUDE_RODATA("fe/fe3dstates_character", D_003B0030);

INCLUDE_RODATA("fe/fe3dstates_character", _vt$22cFE3DStateRiderProfile);

INCLUDE_RODATA("fe/fe3dstates_character", _vt$19cFE3DStateTrickBook);

INCLUDE_RODATA("fe/fe3dstates_character", _vt$25cFE3DStateCharacterAccept);

INCLUDE_RODATA("fe/fe3dstates_character", _vt$25cFE3DStateCharacterModify);

INCLUDE_RODATA("fe/fe3dstates_character", _vt$25cFE3DStateCharacterSelect);

INCLUDE_ASM("fe/fe3dstates_character", func_0028E040);

INCLUDE_ASM("fe/fe3dstates_character", func_0028E090);

INCLUDE_ASM("fe/fe3dstates_character", func_0028E098);

INCLUDE_ASM("fe/fe3dstates_character", func_0028E0A0);

INCLUDE_ASM("fe/fe3dstates_character", func_0028E0B8);

INCLUDE_ASM("fe/fe3dstates_character", _$_20cFE3DStateCustomBody);

INCLUDE_ASM("fe/fe3dstates_character", __20cFE3DStateCustomBody);

INCLUDE_ASM("fe/fe3dstates_character", __tf20cFE3DStateCustomBody);

INCLUDE_ASM("fe/fe3dstates_character", _$_21cFE3DStateCustomBoard);

INCLUDE_ASM("fe/fe3dstates_character", __tf21cFE3DStateCustomBoard);

INCLUDE_ASM("fe/fe3dstates_character", _$_18cFE3DStateHintBook);

INCLUDE_ASM("fe/fe3dstates_character", __18cFE3DStateHintBook);

INCLUDE_ASM("fe/fe3dstates_character", __tf18cFE3DStateHintBook);

INCLUDE_ASM("fe/fe3dstates_character", _$_22cFE3DStateRiderProfile);

INCLUDE_ASM("fe/fe3dstates_character", __22cFE3DStateRiderProfile);

INCLUDE_ASM("fe/fe3dstates_character", __tf22cFE3DStateRiderProfile);

INCLUDE_ASM("fe/fe3dstates_character", isLeft__19cFE3DStateTrickBook);

INCLUDE_ASM("fe/fe3dstates_character", _$_19cFE3DStateTrickBook);

INCLUDE_ASM("fe/fe3dstates_character", __19cFE3DStateTrickBook);

INCLUDE_ASM("fe/fe3dstates_character", getStateType__19cFE3DStateTrickBook);

INCLUDE_ASM("fe/fe3dstates_character", __tf19cFE3DStateTrickBook);

INCLUDE_ASM("fe/fe3dstates_character", _$_25cFE3DStateCharacterAccept);

INCLUDE_ASM("fe/fe3dstates_character", __25cFE3DStateCharacterAccept);

INCLUDE_ASM("fe/fe3dstates_character", getStateType__25cFE3DStateCharacterAccept);

INCLUDE_ASM("fe/fe3dstates_character", __tf25cFE3DStateCharacterAccept);

INCLUDE_ASM("fe/fe3dstates_character", _$_25cFE3DStateCharacterModify);

INCLUDE_ASM("fe/fe3dstates_character", __25cFE3DStateCharacterModify);

INCLUDE_ASM("fe/fe3dstates_character", getStateType__25cFE3DStateCharacterModify);

INCLUDE_ASM("fe/fe3dstates_character", __tf25cFE3DStateCharacterModify);

INCLUDE_ASM("fe/fe3dstates_character", _$_25cFE3DStateCharacterSelect);

INCLUDE_ASM("fe/fe3dstates_character", getStateType__25cFE3DStateCharacterSelect);

INCLUDE_ASM("fe/fe3dstates_character", __tf25cFE3DStateCharacterSelect);

INCLUDE_ASM("fe/fe3dstates_character", func_0028E638);

INCLUDE_ASM("fe/fe3dstates_character", func_0028E640);

INCLUDE_ASM("fe/fe3dstates_character", func_0028E690);

INCLUDE_ASM("fe/fe3dstates_character", func_0028E6E0);

INCLUDE_ASM("fe/fe3dstates_character", func_0028E730);

INCLUDE_ASM("fe/fe3dstates_character", func_0028E790);

INCLUDE_ASM("fe/fe3dstates_character", func_0028E7F0);

INCLUDE_ASM("fe/fe3dstates_character", func_0028E8B8);

INCLUDE_ASM("fe/fe3dstates_character", func_0028E990);

INCLUDE_ASM("fe/fe3dstates_character", func_0028E9C8);

INCLUDE_ASM("fe/fe3dstates_character", func_0028E9F8);

INCLUDE_ASM("fe/fe3dstates_character", func_0028EA70);

INCLUDE_ASM("fe/fe3dstates_character", func_0028EAE8);

INCLUDE_ASM("fe/fe3dstates_character", func_0028EAF0);

INCLUDE_ASM("fe/fe3dstates_character", func_0028EB40);

INCLUDE_ASM("fe/fe3dstates_character", func_0028EB90);

INCLUDE_ASM("fe/fe3dstates_character", func_0028EB98);

INCLUDE_ASM("fe/fe3dstates_character", func_0028EBA0);

INCLUDE_ASM("fe/fe3dstates_character", func_0028EBA8);

INCLUDE_ASM("fe/fe3dstates_character", func_0028EBB0);

INCLUDE_ASM("fe/fe3dstates_character", func_0028EBB8);

INCLUDE_ASM("fe/fe3dstates_character", func_0028EBC0);

INCLUDE_ASM("fe/fe3dstates_character", func_0028EBC8);

INCLUDE_ASM("fe/fe3dstates_character", func_0028EBD0);

INCLUDE_ASM("fe/fe3dstates_character", func_0028EBD8);

INCLUDE_ASM("fe/fe3dstates_character", func_0028EBE0);

INCLUDE_ASM("fe/fe3dstates_character", func_0028EC08);

INCLUDE_ASM("fe/fe3dstates_character", func_0028EC48);

INCLUDE_ASM("fe/fe3dstates_character", func_0028ED30);

INCLUDE_ASM("fe/fe3dstates_character", func_0028ED80);

INCLUDE_ASM("fe/fe3dstates_character", func_0028EDC0);

INCLUDE_ASM("fe/fe3dstates_character", func_0028EE10);

INCLUDE_ASM("fe/fe3dstates_character", func_0028EE40);

INCLUDE_ASM("fe/fe3dstates_character", func_0028EE90);

INCLUDE_ASM("fe/fe3dstates_character", func_0028EEC0);

INCLUDE_ASM("fe/fe3dstates_character", func_0028EF10);

INCLUDE_ASM("fe/fe3dstates_character", func_0028EF40);

INCLUDE_ASM("fe/fe3dstates_character", func_0028EF90);

INCLUDE_ASM("fe/fe3dstates_character", func_0028EFC0);

INCLUDE_ASM("fe/fe3dstates_character", func_0028F010);

INCLUDE_ASM("fe/fe3dstates_character", func_0028F048);

INCLUDE_ASM("fe/fe3dstates_character", func_0028F098);

INCLUDE_ASM("fe/fe3dstates_character", func_0028F0C8);

INCLUDE_ASM("fe/fe3dstates_character", func_0028F118);

INCLUDE_ASM("fe/fe3dstates_character", func_0028F148);

INCLUDE_ASM("fe/fe3dstates_character", func_0028F198);

INCLUDE_ASM("fe/fe3dstates_character", func_0028F1D0);

INCLUDE_ASM("fe/fe3dstates_character", func_0028F220);

int kTrickBookTweenFrames = 30;
float kBoardPanelBottom = 120.0f;
