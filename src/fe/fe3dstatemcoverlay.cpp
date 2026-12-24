// Descriptive file name (the real one isn't known).
#include "common.h"
#ifdef SKIP_ASM
#include "ai/motionstates.h"
#include "sound/bxaudio.h"
#include "bx/appman.h"
#include "render/ps2graphicsman.h"
#include "main/memcard.h"
#include "ui/resultsoverlay.h"
#include "fe/fe3dwgroup.h"
#include "fe/fe3dsound.h"
#include "fe/fe3dtextentry.h"
#include "fe/fe3dscene.h"
#include "fe/fe3dstatemcoverlay.h"
#endif
#include "string.h"
#include <stdio.h>
#ifdef SKIP_ASM
#include "fe/fe3dmenu.h"
#include "main/gamedata.h"
#include "main/textids.h"
#include "ui/overlayman_callees.h"
#include "ui/overlaycolours.h"
#include "ui/overlaydefaults.h"
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", __17cFEStateMCOverlayii);
#ifdef SKIP_ASM
cFEStateMCOverlay::cFEStateMCOverlay(int fileType, int save)
{
    Unknown484 = 0;
    Unknown480 = 0;
    Unknown488 = false;
    Unknown4A0 = 0;
    Unknown2C78 = 0;
    Unknown2C7C = 0;
    Unknown494 = 0;
    Unknown498 = 0;
    Unknown49C = 0;
    ManagerGainState();
    setOptionsAllowed(0);
    if (save) {
        switch (fileType) {
        case 0:
            break;
        case 1:
            writeSetSize(sizeof(tGameOptions));
            Unknown490 = 0x1C4;
            break;
        }
        writeSetFileType(fileType);
    } else {
        switch (fileType) {
        case 1:
            readSetSize(sizeof(tGameOptions));
            Unknown490 = 0x177;
            break;
        case 0:
            readSetSize(0x80000);
            Unknown490 = 0x176;
            break;
        }
        readSetFileType(fileType);
    }
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", _$_17cFEStateMCOverlay);
#ifdef SKIP_ASM
cFEStateMCOverlay::~cFEStateMCOverlay()
{
    ManagerLoseState();
}
#endif

INCLUDE_RODATA("fe/fe3dstatemcoverlay", D_003B10C0);

INCLUDE_ASM("fe/fe3dstatemcoverlay", onCreateScreen__17cFEStateMCOverlay);
#ifdef SKIP_ASM
void cFEStateMCOverlay::onCreateScreen()
{
    char text[0x30];
    t4Vector position;
    int i;
    cFE3DWidget* widget;
    createDialog(450.0f, kFrontEndTweenFrames);
    if (mSave == 1) {
        createFrame(kFESaveGameOptionsUC,
            kCommand_Continue | kCommand_Cancel | kCommand_Save | kCommand_Load | kCommand_Delete | kCommand_Format,
            kFrontEndTweenFrames);
    } else {
        if (mFileType == kMCFileType_Replay) {
            createFrame(kFELoadReplayUC,
                kCommand_Continue | kCommand_Cancel | kCommand_Save | kCommand_Load | kCommand_Delete | kCommand_Format,
                kFrontEndTweenFrames);
        } else {
            createFrame(kFELoadGameOptionsUC,
                kCommand_Continue | kCommand_Cancel | kCommand_Save | kCommand_Load | kCommand_Delete | kCommand_Format,
                kFrontEndTweenFrames);
        }
        static_cast<cFE3DWidget*>(getButton(kCommand_Delete))->setVisible(false);
    }
    enableButtons(0);

    cFE3DMenu* devices = new ("cFE3DMenu", 0x10) cFE3DMenu(this, 0, 1, kAlignLeft, 0);
    devices->Wrap = mWrapItems;
    devices->ID = 0;
    static_cast<cFE3DWGroup*>(getMenuPanel())->addToEnd(devices);
    int id = 1;
    for (i = 0; i < mpMemCard->GetMaxDevices(); i++) {
        widget = new ("cFE3DWBufferedSingleLineText", 0x10)
            cFE3DWBufferedSingleLineText(this, 0, cAppMan::TheAppMan->MenuFont);
        static_cast<cFE3DWSingleLineText*>(widget)->setAsciiString(" ");
        widget->ID = id++;
        widget->setFocusedColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        widget->setDisabledFocusedColour(tARGB(0.7f, 0.953f, 0.729f, 0.106f));
        devices->addEntry(widget);
    }
    devices->CellSize = t4Vector(640.0f, 0.0f, 0.0f, 0.0f);
    devices->CellSizeMeasured = 0;
    devices->setPosition(0.0f, 140.0f, 0.0f, 1.0f);
    devices->Alignment = kAlignTop;
    devices->format();
    devices->DrawLayer = 1;
    devices->setVisible(true);

    cFE3DMenu* files = new ("cFE3DMenu", 0x10) cFE3DMenu(this, 0, 1, mWrapItems, 0);
    files->Wrap = mWrapItems;
    files->ID = 11;
    static_cast<cFE3DWGroup*>(getMenuPanel())->addToEnd(files);
    for (i = 0; i < 4; i++) {
        cFE3DWEntry* entry = new ("cFE3DWEntry", 0x10) cFE3DWEntry(this, 0, kAlignTop | kAlignLeft, kAlignTop | kAlignLeft);
        entry->EntryAlignment = kAlignTop;
        entry->WidgetAlignment = kAlignTop | kAlignLeft;
        entry->EntryBox = t4Vector(30.0f, 0.0f, 0.0f, 0.0f);
        widget = new ("cFE3DWBufferedSingleLineText", 0x10)
            cFE3DWBufferedSingleLineText(this, 0, cAppMan::TheAppMan->MenuFont);
        sprintf(text, "%d", i + 1);
        static_cast<cFE3DWSingleLineText*>(widget)->setAsciiString(text);
        widget->setFocusedColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        entry->setEntry(widget);
        widget = new ("cFE3DWBufferedSingleLineText", 0x10)
            cFE3DWBufferedSingleLineText(this, 0, cAppMan::TheAppMan->MenuFont);
        static_cast<cFE3DWSingleLineText*>(widget)->setAsciiString(" ");
        widget->ID = i + 12;
        widget->setFocusedColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        entry->setWidget(widget);
        files->addEntry(entry);
        if (mFileType != kMCFileType_Replay) {
            break;
        }
    }
    files->CellSize = t4Vector(640.0f, 0.0f, 0.0f, 0.0f);
    files->CellSizeMeasured = 0;
    files->setPosition(185.0f, 190.0f, 0.0f, 1.0f);
    files->Alignment = kAlignTop | kAlignLeft;
    files->format();
    files->DrawLayer = 1;
    files->setVisible(false);

    widget = new ("cFE3DWBufferedSingleLineText", 0x10)
        cFE3DWBufferedSingleLineText(this, 0, cAppMan::TheAppMan->TitleFont);
    strcpy(text, "  ");
    static_cast<cFE3DWSingleLineText*>(widget)->setAsciiString(text);
    widget->ID = 21;
    static_cast<cFE3DWGroup*>(getMenuPanel())->addToEnd(widget);
    widget = new ("cFE3DWText", 0x10)
        cFE3DWText(this, 0, cAppMan::TheAppMan->MenuFont);
    strcpy(text, "  ");
    setText(widget, text);
    widget->ID = 22;
    static_cast<cFE3DWGroup*>(getMenuPanel())->addToEnd(widget);

    cFE3DDialog* dialog = new ("cFE3DDialog", 0x10) cFE3DDialog(this, 0);
    Unknown2C78 = dialog;
    addWidgetToEnd(Unknown2C78);
    widget = new ("cFE3DWText", 0x10)
        cFE3DWText(this, Unknown2C78, cAppMan::TheAppMan->MenuFont);
    widget->ID = 16;
    widget->DrawLayer = 1;
    widget->setPosition(t4Vector(0.0f, 50.0f, 0.0f, 0.0f));
    widget->setSize(t4Vector(640.0f, 50.0f, 0.0f, 0.0f));
    setText(widget, "  ");
    Unknown2C78->addToEnd(widget);
    Unknown2C78->DrawLayer = 6;
    Unknown2C78->setVisible(false);
    static_cast<cFE3DDialog*>(Unknown2C78)->placeInMiddle(225.0f);
    position = Unknown2C78->Position;

    cFE3DIconText* icon = new ("cFE3DIconText", 0x10) cFE3DIconText(this, Unknown2C78, cAppMan::TheAppMan->MenuFont);
    icon->setPosition(270.0f, position.Vector.Y + 225.0f - 60.0f, 0.0f, 1.0f);
    static_cast<cFE3DWSingleLineText*>(icon->Widget)->setAsciiString("ic1");
    icon->ID = 19;
    icon->DrawLayer = 1;
    icon->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    Unknown2C78->addToEnd(icon);
    icon = new ("cFE3DIconText", 0x10) cFE3DIconText(this, Unknown2C78, cAppMan::TheAppMan->MenuFont);
    icon->setPosition(370.0f, position.Vector.Y + 225.0f - 60.0f, 0.0f, 1.0f);
    static_cast<cFE3DWSingleLineText*>(icon->Widget)->setAsciiString("ic2");
    icon->ID = 20;
    icon->DrawLayer = 1;
    icon->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    Unknown2C78->addToEnd(icon);

    Unknown2C7C = new ("cFE3DWText", 0x10)
        cFE3DWText(this, 0, cAppMan::TheAppMan->MenuFont);
    setText(Unknown2C7C, "Status message");
    Unknown2C7C->ID = 17;
    Unknown2C7C->setVisible(false);
    Unknown2C7C->DrawLayer = 1;
    cFE3DWText* status = Unknown2C7C;
    if (mSave) {
        status->setPosition(t4Vector(20.0f, 255.0f, 0.0f, 0.0f));
    } else {
        status->setPosition(t4Vector(20.0f, 280.0f, 0.0f, 0.0f));
    }
    Unknown2C7C->setSize(t4Vector(600.0f, 50.0f, 0.0f, 0.0f));
    static_cast<cFE3DWGroup*>(getMenuPanel())->addToEnd(Unknown2C7C);
    Unknown2C80 = new ("cFE3DWText", 0x10)
        cFE3DWText(this, 0, cAppMan::TheAppMan->MenuFont);
    Unknown2C80->ID = 18;
    Unknown2C80->setVisible(false);
    Unknown2C80->DrawLayer = 1;
    cFE3DWText* prompt = Unknown2C80;
    prompt->setPosition(t4Vector(0.0f, 325.0f, 0.0f, 0.0f));
    Unknown2C80->setSize(t4Vector(640.0f, 50.0f, 0.0f, 0.0f));
    static_cast<cFE3DWGroup*>(getMenuPanel())->addToEnd(Unknown2C80);
    finishList();
    if (mAction != kMCOVAction_DeviceSelect) {
        update();
    }
    Unknown494 = 0;
    getMenuPanel()->setPosition(0.0f, 0.0f, 0.0f, 1.0f);
    getMenuPanel()->TweenKind = 0;
    getTitlePanel()->setPosition(0.0f, 0.0f, 0.0f, 1.0f);
    getTitlePanel()->TweenKind = 0;
    t4Vector low;
    t4Vector high;
    getBottomPanel()->getExtent(&low, &high);
    getBottomPanel()->setPosition(0.0f, 480.0f - (high.Vector.Y - low.Vector.Y), 0.0f, 1.0f);
    getBottomPanel()->TweenKind = 0;
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", onDestroyScreen__17cFEStateMCOverlay);
#ifdef SKIP_ASM
void cFEStateMCOverlay::onDestroyScreen()
{
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", getInput__17cFEStateMCOverlay);
#ifdef SKIP_ASM
int cFEStateMCOverlay::getInput()
{
    cFE3DInput* first = cAppMan::TheAppMan->FE3D->Inputs[0];
    cFE3DInput* second = cAppMan::TheAppMan->FE3D->Inputs[1];
    if (mAction == kMCOVAction_LoadSave) {
        switch (mState) {
        case kMCOverlay_OverwriteConfirm:
            if (isEnterKey(&first->Key) || isEnterKey(&second->Key)) {
                return 0;
            }
            break;
        case kMCOverlay_Save:
        case kMCOverlay_DeleteConfirm:
        case kMCOverlay_Load:
            if (isCircleKey(&first->Key) || isCircleKey(&second->Key)) {
                return 0x40;
            }
            break;
        case kMCOverlay_FormatConfirm:
            if (isBackKey(first) || isBackKey(second)) {
                if (isEscapeKey(&first->Key) || isEscapeKey(&second->Key)) {
                    return 0;
                }
                return 0x20;
            }
            if (isSelectKey(first) || isSelectKey(second)) {
                if (isEnterKey(&first->Key) || isEnterKey(&second->Key)) {
                    return 0;
                }
                return 0x800;
            }
            break;
        }
    }
    if (isSelectKey(first) || isSelectKey(second)) {
        return 0x800;
    }
    if (isBackKey(first) || isBackKey(second)) {
        return 0x20;
    }
    if (isUpKey(&first->Key) || isUpKey(&second->Key)) {
        return PAD_UP;
    }
    if (isDownKey(&first->Key) || isDownKey(&second->Key)) {
        return PAD_DOWN;
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_00290FC8__17cFEStateMCOverlay);
#ifdef SKIP_ASM
int cFEStateMCOverlay::func_00290FC8()
{
    return Unknown484;
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", UpdateLoadDone__17cFEStateMCOverlay);
#ifdef SKIP_ASM
void cFEStateMCOverlay::UpdateLoadDone()
{
    cMCOverlayManager::UpdateLoadDone();
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", onUpdate__17cFEStateMCOverlay);
#ifdef SKIP_ASM
void cFEStateMCOverlay::onUpdate()
{
    cFE3DState::onUpdate();
    cMCOverlayManager::update();
    if (Unknown2C80->Visible) {
        tARGB colour = Unknown2C80->Colour;
        colour.A = mFlash;
        Unknown2C80->setColour(colour);
    }
    if (mAction == kMCOVAction_LoadSave && mState < kMCOverlay_NoCardsError && mState >= kMCOverlay_CheckCardsWait) {
        if (!isOpen()) {
            getWidget(this, 0xB)->setVisible(false);
            Unknown2C78->setVisible(false);
            gMemCardPromptShown = 0;
        } else if (gMemCardPromptShown == 0) {
            getWidget(this, 0xB)->setVisible(true);
            gMemCardPromptShown = 1;
            mFlash = 1.0f;
            mFlashStep = 0.01667f;
        }
    }
    if (isManagerDone()) {
        Unknown480 = 1;
    } else if (isManagerLoaded() && mFileType != kMCFileType_Settings) {
        Unknown484 = 1;
    }
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", callbackLoadStart__17cFEStateMCOverlay);
#ifdef SKIP_ASM
void cFEStateMCOverlay::callbackLoadStart()
{
    if (!mFileType) {
        gGameData.allocReplayFile();
    }
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", callbackReadStart__17cFEStateMCOverlay);
#ifdef SKIP_ASM
void cFEStateMCOverlay::callbackReadStart()
{
    switch (mFileType) {
    case kMCFileType_Settings:
        MEM_fill(&Unknown4A4, 0, sizeof(Unknown4A4));
        readFile(mFileCursor, reinterpret_cast<char*>(&Unknown4A4), sizeof(Unknown4A4));
        break;
    case kMCFileType_Replay: {
        void* block = gGameData.Unknown36FC;
        Unknown488 = true;
        Unknown4A0 = static_cast<char*>(block);
        readFile(mFileCursor, static_cast<char*>(block), sizeof(tRaceRoster));
        break;
    }
    }
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", callbackReadUpdate__17cFEStateMCOverlayi);
#ifdef SKIP_ASM
int cFEStateMCOverlay::callbackReadUpdate(int remaining)
{
    if (mFileType != kMCFileType_Replay) {
        return 0;
    }
    if (Unknown488) {
        tRaceRoster* roster = reinterpret_cast<tRaceRoster*>(Unknown4A0);
        Unknown488 = false;
        int checksum = roster->Checksum;
        roster->Checksum = 0;
        int sum = func_002CE04C(roster, sizeof(tRaceRoster));
        Unknown4A0 += sizeof(tRaceRoster);
        if (sum != checksum) {
            return 0;
        }
    }
    if (remaining > 0) {
        if (remaining > 0x4000) {
            remaining = 0x4000;
        }
        ReadData(Unknown4A0, remaining);
        Unknown4A0 += remaining;
    }
    return 1;
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", callbackReadEnd__17cFEStateMCOverlay);
#ifdef SKIP_ASM
int cFEStateMCOverlay::callbackReadEnd()
{
    switch (mFileType) {
    case kMCFileType_Settings: {
        int checksum = Unknown4A4.Checksum;
        Unknown4A4.Checksum = 0;
        if (func_002CE04C(&Unknown4A4, sizeof(Unknown4A4)) != checksum) {
            return 0;
        }
        cGameData* table = &gGameData;
        tGameOptions* options = &table->Options;
        MEM_copy(options, &Unknown4A4, sizeof(Unknown4A4));
        cAppMan::TheAppMan->FE3D->Sound->setAudioMode(options->Settings.SoundMode);
        table->applyOptions();
        Unknown49C = 1;
        break;
    }
    case kMCFileType_Replay: {
        char* data = static_cast<char*>(gGameData.Unknown36FC);
        const tWriteCheckSum* checkSum = reinterpret_cast<const tWriteCheckSum*>(data + 0x80000 - sizeof(tWriteCheckSum));
        data += sizeof(tRaceRoster);
        int size = checkSum->Size;
        if (size <= 0) {
            return 0;
        }
        int sum = 0xDEADBEEF;
        for (int i = 0; i < size; i++) {
            sum += *data++;
        }
        if (sum != checkSum->CheckSum) {
            return 0;
        }
        gGameData.ReplayPad = cAppMan::TheAppMan->FE3D->ActivePad - 1;
        gGameData.useReplayRoster();
        Unknown498 = 1;
        break;
    }
    }
    return 1;
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", callbackReadFailed__17cFEStateMCOverlay);
#ifdef SKIP_ASM
void cFEStateMCOverlay::callbackReadFailed()
{
    if (!mFileType) {
        gGameData.freeReplayFile();
    }
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", callbackWriteStart__17cFEStateMCOverlay);
#ifdef SKIP_ASM
void cFEStateMCOverlay::callbackWriteStart()
{
    switch (mFileType) {
    case kMCFileType_Replay:
        break;
    case kMCFileType_Settings:
        SettingsWriteStart();
        break;
    }
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", callbackWriteUpdate__17cFEStateMCOverlayi);
#ifdef SKIP_ASM
int cFEStateMCOverlay::callbackWriteUpdate(int)
{
    return 0;
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", callbackWriteFailed__17cFEStateMCOverlay);
#ifdef SKIP_ASM
void cFEStateMCOverlay::callbackWriteFailed()
{
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", callbackWriteEnd__17cFEStateMCOverlay);
#ifdef SKIP_ASM
void cFEStateMCOverlay::callbackWriteEnd()
{
    switch (mFileType) {
    case kMCFileType_Replay:
        break;
    case kMCFileType_Settings:
        gGameData.applyOptions();
        break;
    }
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", updateDeviceDisplay__17cFEStateMCOverlayi);
#ifdef SKIP_ASM
void cFEStateMCOverlay::updateDeviceDisplay(int device)
{
    unsigned short text[0x80];
    MEM_fill(text, 0, sizeof(text));
    cFE3DMenu* menu = static_cast<cFE3DMenu*>(getWidget(this, 0));
    enableButtons(kCommand_Continue | kCommand_Cancel);
    cFE3DWBufferedSingleLineText* entry = static_cast<cFE3DWBufferedSingleLineText*>(menu->List.getByIndex(device));
    cFE3DWidget* button = static_cast<cFE3DWidget*>(getButton(kCommand_Continue));
    if (!mDevices[device].bPluggedIn || !mDevices[device].bValid) {
        entry->setEnabled(0);
        if (device == mSelectedDevice) {
            button->setEnabled(0);
        }
    } else {
        entry->setEnabled(1);
        if (device == mSelectedDevice) {
            button->setEnabled(1);
        }
    }
    GetDeviceDisplayString(device, text, 0x80);
    entry->setUnicodeString(text);
    menu->format();
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", OnHighlightNextDevice__17cFEStateMCOverlay);
#ifdef SKIP_ASM
void cFEStateMCOverlay::OnHighlightNextDevice()
{
    cMCOverlayManager::OnHighlightNextDevice();
    updateDeviceDisplay(mSelectedDevice);
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", OnHighlightPrevDevice__17cFEStateMCOverlay);
#ifdef SKIP_ASM
void cFEStateMCOverlay::OnHighlightPrevDevice()
{
    cMCOverlayManager::OnHighlightPrevDevice();
    updateDeviceDisplay(mSelectedDevice);
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", onDeviceSelected__17cFEStateMCOverlay);
#ifdef SKIP_ASM
void cFEStateMCOverlay::onDeviceSelected()
{
    cFE3DWidget* widget = getWidget(this, 0);
    widget->setVisible(false);
    widget->setFocus(0);
    widget = getWidget(this, 0xB);
    widget->setEnabled(1);
    widget->setVisible(true);
    if (mSave) {
        enableButtons(kCommand_Cancel | kCommand_Save | kCommand_Delete);
    } else {
        enableButtons(kCommand_Cancel | kCommand_Load);
    }
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", SetState__17cFEStateMCOverlayi);
#ifdef SKIP_ASM
void cFEStateMCOverlay::SetState(int state)
{
    unsigned short title[0x30];
    unsigned short text[0x200];
    cFE3DWidget* widget;
    if (mAction == kMCOVAction_DeviceSelect) {
        cMCOverlayManager::SetState(state);
        switch (mState) {
        case kMCOverlay_CheckCardsWait:
        case kMCOverlay_CheckCards:
            GetMessage(text, 0x200);
            showMessage(text);
            break;
        case kMCOverlay_Done:
            startClosingBack();
            finishClosing();
            break;
        }
        return;
    }
    hideDialog();
    hideMessage();
    hideWarning();
    cMCOverlayManager::SetState(state);
    switch (mState) {
    case kMCOverlay_CheckCardsWait:
    case kMCOverlay_CheckCards:
        showDeviceInfo();
        widget = getWidget(this, 0x16);
        widget->setVisible(false);
        GetMessage(text, 0x200);
        showMessage(text);
        break;
    case kMCOverlay_ReadingCard:
        widget = getWidget(this, 0x16);
        widget->setVisible(false);
        clearFileList();
        GetMessage(text, 0x200);
        showMessage(text);
        break;
    case kMCOverlay_PreSaveFile:
    case kMCOverlay_PreSaveFileDelete:
    case kMCOverlay_CreateFile:
    case kMCOverlay_SaveFile:
    case kMCOverlay_SaveProgress:
    case kMCOverlay_SaveClosing:
    case kMCOverlay_LoadStart:
    case kMCOverlay_LoadProgress:
    case kMCOverlay_LoadClosing:
    case kMCOverlay_LoadDoneWait:
        GetMessage(text, 0x200);
        showMessage(text);
        showWarning();
        setFocusedWidget(0);
        break;
    case kMCOverlay_FormatProgress:
    case kMCOverlay_DeleteProgress:
    case kMCOverlay_DeleteDoneWait:
        GetMessage(text, 0x200);
        showMessage(text);
        showWarning();
        break;
    case kMCOverlay_NoCardsError:
    case kMCOverlay_CardInvalid:
    case kMCOverlay_NoFreeBlocks:
        GetMessage(text, 0x200);
        showDialog(text, 0, 3);
        break;
    case kMCOverlay_OverwriteConfirm:
        GetMessage(text, 0x200);
        showDialog(text, 0, 0xC0);
        break;
    case kMCOverlay_SaveTooBig:
        GetMessage(text, 0x200);
        showDialog(text, 0, 4);
        break;
    case kMCOverlay_SaveDone:
        showDialog(kOVSaveDone, 0, 4);
        break;
    case kMCOverlay_LoadDone:
        if (mFileType) {
            showDialog(kOVLoadDone, 0, 0x10);
        }
        break;
    case kMCOverlay_FormatConfirm:
        GetMessage(text, 0x200);
        showDialog(text, 0, 0x22);
        break;
    case kMCOverlay_DeleteConfirm:
        GetMessage(text, 0x200);
        showDialog(text, 0, 0xA);
        break;
    case kMCOverlay_FormatFailed:
    case kMCOverlay_SaveFailed:
    case kMCOverlay_DeleteFailed:
    case kMCOverlay_LoadFailed:
        GetMessage(text, 0x200);
        showDialog(text, 0, 0x10);
        break;
    case kMCOverlay_DeleteDone:
        showDialog(kOVDeleteDone, 0, 0x10);
        break;
    case kMCOverlay_Save:
    case kMCOverlay_Load: {
        cFE3DMenu* menu = static_cast<cFE3DMenu*>(getWidget(this, 0xB));
        for (int i = 0; i < 4; i++) {
            cFE3DWidget* line = static_cast<cFE3DWEntry*>(menu->List.getByIndex(i))->Widget;
            if (mState == kMCOverlay_Load) {
                if (mpMemCard->IsFileSlotDisabled(i)) {
                    copyText(title,
                        LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kOVEmpty));
                } else {
                    mpMemCard->GetTitleString(i, title);
                }
            } else {
                mpMemCard->GetTitleString(i, title);
            }
            static_cast<cFE3DWSingleLineText*>(line)->setUnicodeString(title);
            if (mFileType) {
                break;
            }
        }
        menu->format();
        updateFileButtons();
        menu->setSelectedByIndex(mFileCursor);
        setFocusedWidget(menu);
        showDeviceInfo();
        break;
    }
    case kMCOverlay_Done:
        startClosingBack();
        finishClosing();
        if (Unknown498) {
            gGameData.setSinglePad(cAppMan::TheAppMan->FE3D->ActivePad - 1);
            cAppMan::TheAppMan->FE3D->Leaving = 1;
        } else if (Unknown49C) {
            cPS2GraphicsMan* graphics = static_cast<cPS2GraphicsMan*>(cAppMan::TheAppMan->GraphicsMan);
            tRGB scale = graphics->GetRGBScale();
            float brightness = gGameData.Options.Settings.Brightness + 0.5f;
            // cPS2GraphicsMan::SetFilterBrightness, inlined in retail
            float low = 0.0f;
            float high = 2.0f;
            if (brightness < low) {
                brightness = low;
            } else if (high < brightness) {
                brightness = high;
            }
            graphics->FilterBrightness = brightness;
            graphics->SetRGBScale(tRGB(scale.R, scale.G, scale.B));
            cAppMan::TheAppMan->GraphicsMan->SetTVDisplayFormat(
                static_cast<GMDisplayFormat>(gGameData.Options.Settings.DisplayFormat));
            cAppMan::TheAppMan->FE3D->StateStack.formatStates();
        }
        break;
    }
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", showDialog__17cFEStateMCOverlayibi);
#ifdef SKIP_ASM
void cFEStateMCOverlay::showDialog(int id, bool visible, int flags)
{
    showDialog(LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), id), visible, flags);
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", showDialog__17cFEStateMCOverlayPCUsbi);
#ifdef SKIP_ASM
void cFEStateMCOverlay::showDialog(const unsigned short* text, bool visible, int flags)
{
    t4Vector lineSize;
    t4Vector boxSize;
    t4Vector boxPosition;
    t4Vector firstSize;
    t4Vector secondSize;
    cFE3DWText* line = static_cast<cFE3DWText*>(Unknown2C78->List.getByIndex(0));
    line->setUnicodeString(text);
    line->setAlign(0);
    line->setLineHeight(cAppMan::TheAppMan->MenuFont->MaxCharHeight + 4.0f);
    line->getSize(&lineSize);
    Unknown2C78->getSize(&boxSize);
    boxPosition = Unknown2C78->Position;
    line->setPosition(0.0f, boxPosition.Vector.Y + boxSize.Vector.Y * 0.5f - lineSize.Vector.Y * 0.5f, 0.0f, 1.0f);
    line->format();
    line->setVisible(true);
    Unknown2C78->setEnabled(1);
    Unknown2C78->setVisible(true);
    cFE3DWEntry* first = static_cast<cFE3DWEntry*>(Unknown2C78->List.getByID(0x13));
    first->setVisible(false);
    cFE3DWEntry* second = static_cast<cFE3DWEntry*>(Unknown2C78->List.getByID(0x14));
    second->setVisible(false);
    if (flags & 0x10) {
        first->setLeftIcon(kFEPicture_Cross, 0x155);
        first->setVisible(true);
    }
    if (flags & 1) {
        first->setLeftIcon(kFEPicture_Cross, 0x1BA);
        first->setVisible(true);
    }
    if (flags & 4) {
        first->setLeftIcon(kFEPicture_Cross, 0x155);
        first->setVisible(true);
    }
    if (flags & 8) {
        first->setLeftIcon(kFEPicture_Cross, 0x157);
        first->setVisible(true);
    }
    if (flags & 0x20) {
        first->setLeftIcon(kFEPicture_Triangle, 0x162);
        first->setVisible(true);
    }
    if (flags & 0x40) {
        first->setLeftIcon(kFEPicture_Cross, 0x1D6);
        first->setVisible(true);
    }
    if (flags & 2) {
        if (!first->Visible) {
            first->setLeftIcon(kFEPicture_Triangle, 0x154);
            first->setVisible(true);
        } else {
            if (mState == kMCOverlay_FormatConfirm) {
                second->setLeftIcon(kFEPicture_Cross, 0x154);
            } else {
                second->setLeftIcon(kFEPicture_Triangle, 0x154);
            }
            second->setVisible(true);
        }
    }
    if (flags & 0x80) {
        second->setLeftIcon(kFEPicture_Triangle, 0x188);
        second->setVisible(true);
    }
    first->getSize(&firstSize);
    if (second->Visible) {
        first->setPosition(320.0f - (firstSize.Vector.X + 50.0f), boxPosition.Vector.Y + 225.0f - 60.0f, 0.0f, 1.0f);
        first->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        second->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        second->getSize(&secondSize);
        second->setPosition(370.0f, boxPosition.Vector.Y + 225.0f - 60.0f, 0.0f, 1.0f);
    } else {
        first->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        first->setPosition(320.0f - firstSize.Vector.X * 0.5f, boxPosition.Vector.Y + 225.0f - 60.0f, 0.0f, 1.0f);
    }
    enableFileButtons(0);
    showFileWidgets(visible);
    setFocusedWidget(Unknown2C78);
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", hideDialog__17cFEStateMCOverlay);
#ifdef SKIP_ASM
void cFEStateMCOverlay::hideDialog()
{
    Unknown2C78->setVisible(false);
    Unknown2C78->setFocus(0);
    showFileWidgets(1);
    enableFileButtons(1);
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", showFileWidgets__17cFEStateMCOverlayb);
#ifdef SKIP_ASM
void cFEStateMCOverlay::showFileWidgets(bool visible)
{
    getWidget(this, 0xB)->setVisible(visible);
    getWidget(this, 0x15)->setVisible(visible);
    getWidget(this, 0x16)->setVisible(visible);
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", enableFileButtons__17cFEStateMCOverlayi);
#ifdef SKIP_ASM
void cFEStateMCOverlay::enableFileButtons(int visible)
{
    cFE3DWidget* widget;
    if (visible) {
        widget = static_cast<cFE3DWidget*>(getButton(kCommand_Cancel));
        widget->setEnabled(1);
        if (mSave) {
            widget = static_cast<cFE3DWidget*>(getButton(kCommand_Delete));
            widget->setEnabled(1);
            widget = static_cast<cFE3DWidget*>(getButton(kCommand_Save));
            widget->setEnabled(1);
        } else {
            widget = static_cast<cFE3DWidget*>(getButton(kCommand_Load));
            widget->setEnabled(1);
        }
    } else {
        widget = static_cast<cFE3DWidget*>(getButton(kCommand_Cancel));
        widget->setEnabled(0);
        if (mSave) {
            widget = static_cast<cFE3DWidget*>(getButton(kCommand_Delete));
            widget->setEnabled(0);
            widget = static_cast<cFE3DWidget*>(getButton(kCommand_Save));
            widget->setEnabled(0);
        } else {
            widget = static_cast<cFE3DWidget*>(getButton(kCommand_Load));
            widget->setEnabled(0);
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", showWarning__17cFEStateMCOverlay);
#ifdef SKIP_ASM
void cFEStateMCOverlay::showWarning()
{
    if (mpMemCard->IsRemovable()) {
        setTextByID(Unknown2C80, kOVDontRemoveCard);
    } else {
        setTextByID(Unknown2C80, kOVDontTurnOffPower);
    }
    t4Vector textSize;
    Unknown2C7C->getSize(&textSize);
    float height = textSize.Vector.Y;
    t4Vector textPosition(Unknown2C7C->Position);
    t4Vector position(Unknown2C80->Position);
    t4Vector size;
    Unknown2C80->getSize(&size);
    Unknown2C80->setLineHeight(cAppMan::TheAppMan->MenuFont->MaxCharHeight + 4.0f);
    position.Vector.X = 320.0f - size.Vector.X * 0.5f;
    position.Vector.Y = textPosition.Vector.Y + height + 5.0f;
    cFE3DWText* prompt = Unknown2C80;
    t4Vector offset(position - prompt->Position);
    offset.Vector.W = 1.0f;
    prompt->moveBy(offset);
    Unknown2C80->setVisible(true);
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", hideWarning__17cFEStateMCOverlay);
#ifdef SKIP_ASM
void cFEStateMCOverlay::hideWarning()
{
    Unknown2C80->setVisible(false);
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", showMessage__17cFEStateMCOverlayi);
#ifdef SKIP_ASM
void cFEStateMCOverlay::showMessage(int id)
{
    showMessage(LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), id));
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", showMessage__17cFEStateMCOverlayPCUs);
#ifdef SKIP_ASM
// 88.4%, see doc/problematic_functions.md
void cFEStateMCOverlay::showMessage(const unsigned short* text)
{
    Unknown2C7C->setUnicodeString(text);
    Unknown2C7C->setAlign(0);
    Unknown2C7C->format();
    Unknown2C7C->setVisible(true);
    Unknown2C7C->setLineHeight(cAppMan::TheAppMan->MenuFont->MaxCharHeight + 4.0f);
    if (mAction == kMCOVAction_LoadSave) {
        enableFileButtons(0);
    }
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", hideMessage__17cFEStateMCOverlay);
#ifdef SKIP_ASM
void cFEStateMCOverlay::hideMessage()
{
    Unknown2C7C->setVisible(false);
    if (mAction == kMCOVAction_LoadSave) {
        enableFileButtons(1);
    }
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", OnHighlightNextFile__17cFEStateMCOverlay);
#ifdef SKIP_ASM
void cFEStateMCOverlay::OnHighlightNextFile()
{
    cMCOverlayManager::OnHighlightNextFile();
    updateFileButtons();
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", OnHighlightPrevFile__17cFEStateMCOverlay);
#ifdef SKIP_ASM
void cFEStateMCOverlay::OnHighlightPrevFile()
{
    cMCOverlayManager::OnHighlightPrevFile();
    updateFileButtons();
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", updateFileButtons__17cFEStateMCOverlay);
#ifdef SKIP_ASM
void cFEStateMCOverlay::updateFileButtons()
{
    unsigned short title[0x28];
    cFE3DWidget* second = 0;
    cFE3DWidget* first;
    mpMemCard->GetTitleString(mFileCursor, title);
    if (mSave) {
        first = static_cast<cFE3DWidget*>(getButton(kCommand_Save));
        second = static_cast<cFE3DWidget*>(getButton(kCommand_Delete));
        if (!mpMemCard->IsFormatted() || !mpMemCard->IsEncodingCorrect() || mpMemCard->IsDamaged()) {
            first->setEnabled(1);
            second->setEnabled(0);
            return;
        }
        if (!mpMemCard->IsAvailable()) {
            first->setEnabled(0);
            second->setEnabled(0);
            return;
        }
    } else {
        first = static_cast<cFE3DWidget*>(getButton(kCommand_Load));
        if (!mpMemCard->IsAvailable()) {
            first->setEnabled(0);
            return;
        }
    }
    if (memcmp(title, LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kOVEmpty),
               textLength(LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kOVEmpty)) * 2) ==
               0
        || !mpMemCard->HasFileName(mFileCursor)) {
        if (mSave) {
            first->setEnabled(1);
        } else {
            first->setEnabled(0);
        }
        if (second) {
            second->setEnabled(0);
        }
    } else if (memcmp(title, LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kOVBrokenData),
                      textLength(LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable),
                      kOVBrokenData)) * 2) == 0) {
        first->setEnabled(0);
        if (second) {
            second->setEnabled(1);
        }
    } else {
        first->setEnabled(1);
        if (second) {
            second->setEnabled(1);
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", startDeviceSelect__17cFEStateMCOverlay);
#ifdef SKIP_ASM
void cFEStateMCOverlay::startDeviceSelect()
{
    cMCOverlayManager::startDeviceSelect();
    hideDialog();
    hideMessage();
    hideDeviceInfo();
    cFE3DWidget* widget = getWidget(this, 0);
    widget->setVisible(true);
    setFocusedWidget(widget);
    getWidget(this, 0xB)->setVisible(false);
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", onBack__17cFEStateMCOverlayP11cFE3DWidget);
#ifdef SKIP_ASM
void cFEStateMCOverlay::onBack(cFE3DWidget* widget)
{
    if (mState != kMCOverlay_Save && mState != kMCOverlay_Load) {
        cFE3DState::onBack(widget);
    }
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", SetAction__17cFEStateMCOverlayi);
#ifdef SKIP_ASM
void cFEStateMCOverlay::SetAction(int action)
{
    cMCOverlayManager::SetAction(action);
    if (!mAction) {
        clearFileList();
    }
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", clearFileList__17cFEStateMCOverlay);
#ifdef SKIP_ASM
void cFEStateMCOverlay::clearFileList()
{
    cFE3DMenu* menu = static_cast<cFE3DMenu*>(getWidget(this, 0xB));
    int i = 0;
    do {
        cFE3DWEntry* entry = static_cast<cFE3DWEntry*>(menu->List.getByIndex(i));
        static_cast<cFE3DWSingleLineText*>(entry->Widget)
            ->setUnicodeString(LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kOVEmpty));
        if (mFileType == kMCFileType_Settings) {
            break;
        }
        i++;
    } while (i < 4);
    menu->format();
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", showDeviceInfo__17cFEStateMCOverlay);
#ifdef SKIP_ASM
void cFEStateMCOverlay::showDeviceInfo()
{
    t4Vector size;
    t4Vector position;
    unsigned short text[0x80];
    cFE3DWidget* widget = getWidget(this, 0x15);
    mpMemCard->GetDeviceName(mSelectedDevice, text, 0x80);
    static_cast<cFE3DWSingleLineText*>(widget)->setUnicodeString(text);
    widget->getSize(&size);
    float height = size.y();
    position.x() = 320.0f - size.x() * 0.5f;
    position.y() = getMenuPanel()->Position.y() + 60.0f;
    widget->setPosition(position);
    widget->setVisible(true);
    widget = getWidget(this, 0x16);
    mpMemCard->GetStatus(text);
    static_cast<cFE3DWText*>(widget)->setUnicodeString(text);
    widget->getSize(&size);
    position.x() = 320.0f - size.x() * 0.5f;
    position.y() = getMenuPanel()->Position.y() + 60.0f + height + 7.0f;
    widget->setPosition(position);
    widget->setVisible(true);
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", hideDeviceInfo__17cFEStateMCOverlay);
#ifdef SKIP_ASM
void cFEStateMCOverlay::hideDeviceInfo()
{
    getWidget(this, 0x15)->setVisible(false);
    getWidget(this, 0x16)->setVisible(false);
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", onSelect__17cFEStateMCOverlayP11cFE3DWidget);
#ifdef SKIP_ASM
void cFEStateMCOverlay::onSelect(cFE3DWidget* widget)
{
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", onGainFocus__17cFEStateMCOverlayP10cFE3DState);
#ifdef SKIP_ASM
void cFEStateMCOverlay::onGainFocus(cFE3DState* other)
{
    cFE3DState::onGainFocus(other);
    skipTransition();
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", _GLOBAL_$I$__17cFEStateMCOverlayii);

INCLUDE_ASM("fe/fe3dstatemcoverlay", drawDeviceSelect__17cFEStateMCOverlay);

INCLUDE_ASM("fe/fe3dstatemcoverlay", drawCardWarning__17cFEStateMCOverlay);

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_00293220__17cFEStateMCOverlay);

INCLUDE_ASM("fe/fe3dstatemcoverlay", getStateType__17cFEStateMCOverlay);

INCLUDE_RODATA("fe/fe3dstatemcoverlay", D_003B12B8);

INCLUDE_RODATA("fe/fe3dstatemcoverlay", _vt$17cFEStateMCOverlay);

INCLUDE_RODATA("fe/fe3dstatemcoverlay", _vt$13cFE3DIconText);

INCLUDE_RODATA("fe/fe3dstatemcoverlay", _vt$14cFE3DIconEntry);

INCLUDE_ASM("fe/fe3dstatemcoverlay", __tf17cFEStateMCOverlay);

INCLUDE_ASM("fe/fe3dstatemcoverlay", isEntry__13cFE3DIconText);

INCLUDE_ASM("fe/fe3dstatemcoverlay", unknownSlot41__13cFE3DIconText);

INCLUDE_ASM("fe/fe3dstatemcoverlay", isIcon__13cFE3DIconText);

INCLUDE_ASM("fe/fe3dstatemcoverlay", _$_13cFE3DIconText);

INCLUDE_RODATA("fe/fe3dstatemcoverlay", D_003B1820);

INCLUDE_ASM("fe/fe3dstatemcoverlay", __tf13cFE3DIconText);

INCLUDE_ASM("fe/fe3dstatemcoverlay", unknownSlot40__14cFE3DIconEntry);

INCLUDE_ASM("fe/fe3dstatemcoverlay", isIcon__14cFE3DIconEntry);

INCLUDE_ASM("fe/fe3dstatemcoverlay", _$_14cFE3DIconEntry);

INCLUDE_ASM("fe/fe3dstatemcoverlay", __tf14cFE3DIconEntry);

INCLUDE_ASM("fe/fe3dstatemcoverlay", func_00293388);

int gMemCardPromptShown = 0;
