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
#include "ui/menudrawing.h"
#ifdef SKIP_ASM
#include "fe/fe3dmenu.h"
#include "main/gamedata.h"
#include "main/textids.h"
#include "ui/overlayman_callees.h"
#include "ui/overlaycolours.h"
#include "ui/overlaydefaults.h"
#endif

// Descriptive names: how many replays a card can hold, the lengths of a file's title, of a message and of a device's name,
// and how much of a replay is read at once.
enum { NUM_REPLAY_FILES = 4, MAX_FILE_TITLE = 0x30, MAX_CARD_MESSAGE = 0x200, MAX_DEVICE_NAME = 0x80, MAX_READ_SIZE = 0x4000 };

INCLUDE_ASM("fe/fe3dstatemcoverlay", __17cFEStateMCOverlayii);
#ifdef SKIP_ASM
cFEStateMCOverlay::cFEStateMCOverlay(int fileType, int save)
{
    ReplayLoaded = 0;
    Finished = 0;
    ChecksumPending = false;
    ReadPosition = 0;
    Dialog = 0;
    Message = 0;
    Unknown494 = 0;
    ReplayReady = 0;
    OptionsLoaded = 0;
    ManagerGainState();
    setOptionsAllowed(0);
    if (save) {
        switch (fileType) {
        case kMCFileType_Replay:
            break;
        case kMCFileType_Settings:
            writeSetSize(sizeof(tGameOptions));
            ActionTextID = kOVSaveSettings;
            break;
        }
        writeSetFileType(fileType);
    } else {
        switch (fileType) {
        case kMCFileType_Settings:
            readSetSize(sizeof(tGameOptions));
            ActionTextID = kOVLoadSettings;
            break;
        case kMCFileType_Replay:
            readSetSize(kReplayFileSize);
            ActionTextID = kOVLoadReplay;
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
    // The frame, with every button there may be; they are switched on when needed.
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

    // The cards.
    cFE3DMenu* devices = new ("cFE3DMenu", MEMF_FROMTOP) cFE3DMenu(this, 0, kMenu_Vertical, kAlignLeft, 0);
    devices->Wrap = mWrapItems;
    devices->ID = kMemCard_Devices;
    static_cast<cFE3DWGroup*>(getMenuPanel())->addToEnd(devices);
    int id = kMemCard_FirstDevice;
    for (i = 0; i < mpMemCard->GetMaxDevices(); i++) {
        widget = new ("cFE3DWBufferedSingleLineText", MEMF_FROMTOP)
            cFE3DWBufferedSingleLineText(this, 0, cAppMan::TheAppMan->MenuFont);
        static_cast<cFE3DWSingleLineText*>(widget)->setAsciiString(" ");
        widget->ID = id++;
        widget->setFocusedColour(COLOUR_YELLOW);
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

    // The files on the chosen card, with their numbers: four replays or the one file of options.
    cFE3DMenu* files = new ("cFE3DMenu", MEMF_FROMTOP) cFE3DMenu(this, 0, kMenu_Vertical, mWrapItems, 0);
    files->Wrap = mWrapItems;
    files->ID = kMemCard_Files;
    static_cast<cFE3DWGroup*>(getMenuPanel())->addToEnd(files);
    for (i = 0; i < NUM_REPLAY_FILES; i++) {
        cFE3DWEntry* entry = new ("cFE3DWEntry", MEMF_FROMTOP)
            cFE3DWEntry(this, 0, kAlignTop | kAlignLeft, kAlignTop | kAlignLeft);
        entry->EntryAlignment = kAlignTop;
        entry->WidgetAlignment = kAlignTop | kAlignLeft;
        entry->EntryBox = t4Vector(30.0f, 0.0f, 0.0f, 0.0f);
        widget = new ("cFE3DWBufferedSingleLineText", MEMF_FROMTOP)
            cFE3DWBufferedSingleLineText(this, 0, cAppMan::TheAppMan->MenuFont);
        sprintf(text, "%d", i + 1);
        static_cast<cFE3DWSingleLineText*>(widget)->setAsciiString(text);
        widget->setFocusedColour(COLOUR_YELLOW);
        entry->setEntry(widget);
        widget = new ("cFE3DWBufferedSingleLineText", MEMF_FROMTOP)
            cFE3DWBufferedSingleLineText(this, 0, cAppMan::TheAppMan->MenuFont);
        static_cast<cFE3DWSingleLineText*>(widget)->setAsciiString(" ");
        widget->ID = i + kMemCard_FirstFile;
        widget->setFocusedColour(COLOUR_YELLOW);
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

    // The card's name and what is on it.
    widget = new ("cFE3DWBufferedSingleLineText", MEMF_FROMTOP)
        cFE3DWBufferedSingleLineText(this, 0, cAppMan::TheAppMan->TitleFont);
    strcpy(text, "  ");
    static_cast<cFE3DWSingleLineText*>(widget)->setAsciiString(text);
    widget->ID = kMemCard_DeviceName;
    static_cast<cFE3DWGroup*>(getMenuPanel())->addToEnd(widget);
    widget = new ("cFE3DWText", MEMF_FROMTOP)
        cFE3DWText(this, 0, cAppMan::TheAppMan->MenuFont);
    strcpy(text, "  ");
    setText(widget, text);
    widget->ID = kMemCard_DeviceDetails;
    static_cast<cFE3DWGroup*>(getMenuPanel())->addToEnd(widget);

    // The box for questions: a text and two buttons.
    cFE3DDialog* dialog = new ("cFE3DDialog", MEMF_FROMTOP) cFE3DDialog(this, 0);
    Dialog = dialog;
    addWidgetToEnd(Dialog);
    widget = new ("cFE3DWText", MEMF_FROMTOP)
        cFE3DWText(this, Dialog, cAppMan::TheAppMan->MenuFont);
    widget->ID = kMemCard_DialogText;
    widget->DrawLayer = 1;
    widget->setPosition(t4Vector(0.0f, 50.0f, 0.0f, 0.0f));
    widget->setSize(t4Vector(640.0f, 50.0f, 0.0f, 0.0f));
    setText(widget, "  ");
    Dialog->addToEnd(widget);
    Dialog->DrawLayer = 6;
    Dialog->setVisible(false);
    static_cast<cFE3DDialog*>(Dialog)->placeInMiddle(225.0f);
    position = Dialog->Position;

    cFE3DIconText* icon = new ("cFE3DIconText", MEMF_FROMTOP) cFE3DIconText(this, Dialog, cAppMan::TheAppMan->MenuFont);
    icon->setPosition(270.0f, position.Vector.Y + 225.0f - 60.0f, 0.0f, 1.0f);
    static_cast<cFE3DWSingleLineText*>(icon->Widget)->setAsciiString("ic1");
    icon->ID = kMemCard_FirstButton;
    icon->DrawLayer = 1;
    icon->setColour(COLOUR_WHITE);
    Dialog->addToEnd(icon);
    icon = new ("cFE3DIconText", MEMF_FROMTOP) cFE3DIconText(this, Dialog, cAppMan::TheAppMan->MenuFont);
    icon->setPosition(370.0f, position.Vector.Y + 225.0f - 60.0f, 0.0f, 1.0f);
    static_cast<cFE3DWSingleLineText*>(icon->Widget)->setAsciiString("ic2");
    icon->ID = kMemCard_SecondButton;
    icon->DrawLayer = 1;
    icon->setColour(COLOUR_WHITE);
    Dialog->addToEnd(icon);

    // The message about what goes on, and the warning below it.
    Message = new ("cFE3DWText", MEMF_FROMTOP)
        cFE3DWText(this, 0, cAppMan::TheAppMan->MenuFont);
    setText(Message, "Status message");
    Message->ID = kMemCard_Message;
    Message->setVisible(false);
    Message->DrawLayer = 1;
    cFE3DWText* status = Message;
    if (mSave) {
        status->setPosition(t4Vector(20.0f, 255.0f, 0.0f, 0.0f));
    } else {
        status->setPosition(t4Vector(20.0f, 280.0f, 0.0f, 0.0f));
    }
    Message->setSize(t4Vector(600.0f, 50.0f, 0.0f, 0.0f));
    static_cast<cFE3DWGroup*>(getMenuPanel())->addToEnd(Message);
    Warning = new ("cFE3DWText", MEMF_FROMTOP)
        cFE3DWText(this, 0, cAppMan::TheAppMan->MenuFont);
    Warning->ID = kMemCard_Warning;
    Warning->setVisible(false);
    Warning->DrawLayer = 1;
    cFE3DWText* prompt = Warning;
    prompt->setPosition(t4Vector(0.0f, 325.0f, 0.0f, 0.0f));
    Warning->setSize(t4Vector(640.0f, 50.0f, 0.0f, 0.0f));
    static_cast<cFE3DWGroup*>(getMenuPanel())->addToEnd(Warning);
    finishList();
    if (mAction != kMCOVAction_DeviceSelect) {
        update();
    }
    Unknown494 = 0;
    // The panels stand still here.
    getMenuPanel()->setPosition(0.0f, 0.0f, 0.0f, 1.0f);
    getMenuPanel()->TweenKind = kTween_None;
    getTitlePanel()->setPosition(0.0f, 0.0f, 0.0f, 1.0f);
    getTitlePanel()->TweenKind = kTween_None;
    t4Vector low;
    t4Vector high;
    getBottomPanel()->getExtent(&low, &high);
    getBottomPanel()->setPosition(0.0f, 480.0f - (high.Vector.Y - low.Vector.Y), 0.0f, 1.0f);
    getBottomPanel()->TweenKind = kTween_None;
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
// Returns the button that was pressed on either pad. Where a question is asked, enter and escape on a keyboard count for
// nothing.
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
                return PAD_CIRCLE;
            }
            break;
        case kMCOverlay_FormatConfirm:
            if (isBackKey(first) || isBackKey(second)) {
                if (isEscapeKey(&first->Key) || isEscapeKey(&second->Key)) {
                    return 0;
                }
                return PAD_TRIANGLE;
            }
            if (isSelectKey(first) || isSelectKey(second)) {
                if (isEnterKey(&first->Key) || isEnterKey(&second->Key)) {
                    return 0;
                }
                return PAD_X;
            }
            break;
        }
    }
    if (isSelectKey(first) || isSelectKey(second)) {
        return PAD_X;
    }
    if (isBackKey(first) || isBackKey(second)) {
        return PAD_TRIANGLE;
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

INCLUDE_ASM("fe/fe3dstatemcoverlay", isReplayLoaded__17cFEStateMCOverlay);
#ifdef SKIP_ASM
int cFEStateMCOverlay::isReplayLoaded()
{
    return ReplayLoaded;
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
    if (Warning->Visible) {
        tARGB colour = Warning->Colour;
        colour.A = mFlash;
        Warning->setColour(colour);
    }
    if (mAction == kMCOVAction_LoadSave && mState < kMCOverlay_NoCardsError && mState >= kMCOverlay_CheckCardsWait) {
        if (!isOpen()) {
            getWidget(this, kMemCard_Files)->setVisible(false);
            Dialog->setVisible(false);
            gMemCardPromptShown = 0;
        } else if (!gMemCardPromptShown) {
            getWidget(this, kMemCard_Files)->setVisible(true);
            gMemCardPromptShown = 1;
            mFlash = 1.0f;
            mFlashStep = 0.01667f;
        }
    }
    if (isManagerDone()) {
        Finished = 1;
    } else if (isManagerLoaded() && mFileType != kMCFileType_Settings) {
        ReplayLoaded = 1;
    }
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", callbackLoadStart__17cFEStateMCOverlay);
#ifdef SKIP_ASM
void cFEStateMCOverlay::callbackLoadStart()
{
    if (mFileType == kMCFileType_Replay) {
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
        MEM_fill(&ReadOptions, 0, sizeof(ReadOptions));
        readFile(mFileCursor, reinterpret_cast<char*>(&ReadOptions), sizeof(ReadOptions));
        break;
    case kMCFileType_Replay: {
        void* block = gGameData.ReplayFile;
        ChecksumPending = true;
        ReadPosition = static_cast<char*>(block);
        readFile(mFileCursor, static_cast<char*>(block), sizeof(tRaceRoster));
        break;
    }
    }
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", callbackReadUpdate__17cFEStateMCOverlayi);
#ifdef SKIP_ASM
// Asks for the next piece of a replay. The first piece was the roster, whose checksum has to be right.
int cFEStateMCOverlay::callbackReadUpdate(int remaining)
{
    if (mFileType != kMCFileType_Replay) {
        return 0;
    }
    if (ChecksumPending) {
        tRaceRoster* roster = reinterpret_cast<tRaceRoster*>(ReadPosition);
        ChecksumPending = false;
        int checksum = roster->Checksum;
        roster->Checksum = 0;
        int sum = MEM_checksum(roster, sizeof(tRaceRoster));
        ReadPosition += sizeof(tRaceRoster);
        if (sum != checksum) {
            return 0;
        }
    }
    if (remaining > 0) {
        if (remaining > MAX_READ_SIZE) {
            remaining = MAX_READ_SIZE;
        }
        ReadData(ReadPosition, remaining);
        ReadPosition += remaining;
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
        int checksum = ReadOptions.Checksum;
        ReadOptions.Checksum = 0;
        if (MEM_checksum(&ReadOptions, sizeof(ReadOptions)) != checksum) {
            return 0;
        }
        cGameData* table = &gGameData;
        tGameOptions* options = &table->Options;
        MEM_copy(options, &ReadOptions, sizeof(ReadOptions));
        cAppMan::TheAppMan->FE3D->Sound->setAudioMode(options->Settings.SoundMode);
        table->applyOptions();
        OptionsLoaded = 1;
        break;
    }
    case kMCFileType_Replay: {
        char* data = static_cast<char*>(gGameData.ReplayFile);
        const tWriteCheckSum* checkSum = reinterpret_cast<const tWriteCheckSum*>(data + kReplayFileSize - sizeof(tWriteCheckSum));
        data += sizeof(tRaceRoster);
        int size = checkSum->Size;
        if (size <= 0) {
            return 0;
        }
        int sum = 0xDEADBEEF; // the start value of the checksum that the replay was saved with
        for (int i = 0; i < size; i++) {
            sum += *data++;
        }
        if (sum != checkSum->CheckSum) {
            return 0;
        }
        gGameData.ReplayPad = cAppMan::TheAppMan->FE3D->ActivePad - 1;
        gGameData.useReplayRoster();
        ReplayReady = 1;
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
    if (mFileType == kMCFileType_Replay) {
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
    unsigned short text[MAX_DEVICE_NAME];
    MEM_fill(text, 0, sizeof(text));
    cFE3DMenu* menu = static_cast<cFE3DMenu*>(getWidget(this, kMemCard_Devices));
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
    GetDeviceDisplayString(device, text, MAX_DEVICE_NAME);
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
    cFE3DWidget* widget = getWidget(this, kMemCard_Devices);
    widget->setVisible(false);
    widget->setFocus(0);
    widget = getWidget(this, kMemCard_Files);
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
    unsigned short title[MAX_FILE_TITLE];
    unsigned short text[MAX_CARD_MESSAGE];
    cFE3DWidget* widget;
    // Only choosing a card: there are just messages.
    if (mAction == kMCOVAction_DeviceSelect) {
        cMCOverlayManager::SetState(state);
        switch (mState) {
        case kMCOverlay_CheckCardsWait:
        case kMCOverlay_CheckCards:
            GetMessage(text, MAX_CARD_MESSAGE);
            showMessage(text);
            break;
        case kMCOverlay_Done:
            startClosingBack();
            finishClosing();
            break;
        }
        return;
    }
    // What the new state shows: a message, a question or the files.
    hideDialog();
    hideMessage();
    hideWarning();
    cMCOverlayManager::SetState(state);
    switch (mState) {
    case kMCOverlay_CheckCardsWait:
    case kMCOverlay_CheckCards:
        showDeviceInfo();
        widget = getWidget(this, kMemCard_DeviceDetails);
        widget->setVisible(false);
        GetMessage(text, MAX_CARD_MESSAGE);
        showMessage(text);
        break;
    case kMCOverlay_ReadingCard:
        widget = getWidget(this, kMemCard_DeviceDetails);
        widget->setVisible(false);
        clearFileList();
        GetMessage(text, MAX_CARD_MESSAGE);
        showMessage(text);
        break;
    // The card is in use: a message and a warning.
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
        GetMessage(text, MAX_CARD_MESSAGE);
        showMessage(text);
        showWarning();
        setFocusedWidget(0);
        break;
    case kMCOverlay_FormatProgress:
    case kMCOverlay_DeleteProgress:
    case kMCOverlay_DeleteDoneWait:
        GetMessage(text, MAX_CARD_MESSAGE);
        showMessage(text);
        showWarning();
        break;
    // Questions and errors, with the buttons to answer them.
    case kMCOverlay_NoCardsError:
    case kMCOverlay_CardInvalid:
    case kMCOverlay_NoFreeBlocks:
        GetMessage(text, MAX_CARD_MESSAGE);
        showDialog(text, false, kDialogButton_Retry | kDialogButton_Cancel);
        break;
    case kMCOverlay_OverwriteConfirm:
        GetMessage(text, MAX_CARD_MESSAGE);
        showDialog(text, false, kDialogButton_Yes | kDialogButton_No);
        break;
    case kMCOverlay_SaveTooBig:
        GetMessage(text, MAX_CARD_MESSAGE);
        showDialog(text, false, kDialogButton_Continue);
        break;
    case kMCOverlay_SaveDone:
        showDialog(kOVSaveDone, false, kDialogButton_Continue);
        break;
    case kMCOverlay_LoadDone:
        if (mFileType) {
            showDialog(kOVLoadDone, false, kDialogButton_Acknowledge);
        }
        break;
    case kMCOverlay_FormatConfirm:
        GetMessage(text, MAX_CARD_MESSAGE);
        showDialog(text, false, kDialogButton_Cancel | kDialogButton_Format);
        break;
    case kMCOverlay_DeleteConfirm:
        GetMessage(text, MAX_CARD_MESSAGE);
        showDialog(text, false, kDialogButton_Cancel | kDialogButton_Delete);
        break;
    case kMCOverlay_FormatFailed:
    case kMCOverlay_SaveFailed:
    case kMCOverlay_DeleteFailed:
    case kMCOverlay_LoadFailed:
        GetMessage(text, MAX_CARD_MESSAGE);
        showDialog(text, false, kDialogButton_Acknowledge);
        break;
    case kMCOverlay_DeleteDone:
        showDialog(kOVDeleteDone, false, kDialogButton_Acknowledge);
        break;
    // The files to choose from.
    case kMCOverlay_Save:
    case kMCOverlay_Load: {
        cFE3DMenu* menu = static_cast<cFE3DMenu*>(getWidget(this, kMemCard_Files));
        for (int i = 0; i < NUM_REPLAY_FILES; i++) {
            cFE3DWidget* line = static_cast<cFE3DWEntry*>(menu->List.getByIndex(i))->Widget;
            if (mState == kMCOverlay_Load) {
                if (mpMemCard->IsFileSlotDisabled(i)) {
                    copyText(title,
                        LOCALE_getstr(cAppMan::TheAppMan->TextTable, kOVEmpty));
                } else {
                    mpMemCard->GetTitleString(i, title);
                }
            } else {
                mpMemCard->GetTitleString(i, title);
            }
            static_cast<cFE3DWSingleLineText*>(line)->setUnicodeString(title);
            if (mFileType) { // the options have one file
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
        if (ReplayReady) {
            gGameData.setSinglePad(cAppMan::TheAppMan->FE3D->ActivePad - 1);
            cAppMan::TheAppMan->FE3D->Leaving = 1;
        } else if (OptionsLoaded) {
            cPS2GraphicsMan* graphics = static_cast<cPS2GraphicsMan*>(cAppMan::TheAppMan->GraphicsMan);
            tRGB scale = graphics->GetRGBScale();
            // The loaded options take effect.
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
void cFEStateMCOverlay::showDialog(int textId, bool visible, int buttons)
{
    showDialog(LOCALE_getstr(cAppMan::TheAppMan->TextTable, textId), visible, buttons);
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", showDialog__17cFEStateMCOverlayPCUsbi);
#ifdef SKIP_ASM
void cFEStateMCOverlay::showDialog(const unsigned short* text, bool visible, int buttons)
{
    t4Vector lineSize;
    t4Vector boxSize;
    t4Vector boxPosition;
    t4Vector firstSize;
    t4Vector secondSize;
    cFE3DWText* line = static_cast<cFE3DWText*>(Dialog->List.getByIndex(0));
    line->setUnicodeString(text);
    line->setAlign(0);
    line->setLineHeight(cAppMan::TheAppMan->MenuFont->MaxCharHeight + 4.0f);
    line->getSize(&lineSize);
    Dialog->getSize(&boxSize);
    boxPosition = Dialog->Position;
    line->setPosition(0.0f, boxPosition.Vector.Y + boxSize.Vector.Y * 0.5f - lineSize.Vector.Y * 0.5f, 0.0f, 1.0f);
    line->format();
    line->setVisible(true);
    Dialog->setEnabled(1);
    Dialog->setVisible(true);
    cFE3DWEntry* first = static_cast<cFE3DWEntry*>(Dialog->List.getByID(kMemCard_FirstButton));
    first->setVisible(false);
    cFE3DWEntry* second = static_cast<cFE3DWEntry*>(Dialog->List.getByID(kMemCard_SecondButton));
    second->setVisible(false);
    if (buttons & kDialogButton_Acknowledge) {
        first->setLeftIcon(kFEPicture_Cross, kOVContinue);
        first->setVisible(true);
    }
    if (buttons & kDialogButton_Retry) {
        first->setLeftIcon(kFEPicture_Cross, kOVRetry);
        first->setVisible(true);
    }
    if (buttons & kDialogButton_Continue) {
        first->setLeftIcon(kFEPicture_Cross, kOVContinue);
        first->setVisible(true);
    }
    if (buttons & kDialogButton_Delete) {
        first->setLeftIcon(kFEPicture_Cross, kOVDelete);
        first->setVisible(true);
    }
    if (buttons & kDialogButton_Format) {
        first->setLeftIcon(kFEPicture_Triangle, kOVFormat);
        first->setVisible(true);
    }
    if (buttons & kDialogButton_Yes) {
        first->setLeftIcon(kFEPicture_Cross, kOVYes);
        first->setVisible(true);
    }
    if (buttons & kDialogButton_Cancel) {
        if (!first->Visible) {
            first->setLeftIcon(kFEPicture_Triangle, kOVCancel);
            first->setVisible(true);
        } else {
            if (mState == kMCOverlay_FormatConfirm) {
                second->setLeftIcon(kFEPicture_Cross, kOVCancel);
            } else {
                second->setLeftIcon(kFEPicture_Triangle, kOVCancel);
            }
            second->setVisible(true);
        }
    }
    if (buttons & kDialogButton_No) {
        second->setLeftIcon(kFEPicture_Triangle, kOVNo);
        second->setVisible(true);
    }
    first->getSize(&firstSize);
    if (second->Visible) {
        first->setPosition(320.0f - (firstSize.Vector.X + 50.0f), boxPosition.Vector.Y + 225.0f - 60.0f, 0.0f, 1.0f);
        first->setColour(COLOUR_WHITE);
        second->setColour(COLOUR_WHITE);
        second->getSize(&secondSize);
        second->setPosition(370.0f, boxPosition.Vector.Y + 225.0f - 60.0f, 0.0f, 1.0f);
    } else {
        first->setColour(COLOUR_WHITE);
        first->setPosition(320.0f - firstSize.Vector.X * 0.5f, boxPosition.Vector.Y + 225.0f - 60.0f, 0.0f, 1.0f);
    }
    enableFileButtons(0);
    showFileWidgets(visible);
    setFocusedWidget(Dialog);
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", hideDialog__17cFEStateMCOverlay);
#ifdef SKIP_ASM
void cFEStateMCOverlay::hideDialog()
{
    Dialog->setVisible(false);
    Dialog->setFocus(0);
    showFileWidgets(true);
    enableFileButtons(1);
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", showFileWidgets__17cFEStateMCOverlayb);
#ifdef SKIP_ASM
void cFEStateMCOverlay::showFileWidgets(bool visible)
{
    getWidget(this, kMemCard_Files)->setVisible(visible);
    getWidget(this, kMemCard_DeviceName)->setVisible(visible);
    getWidget(this, kMemCard_DeviceDetails)->setVisible(visible);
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
        setTextByID(Warning, kOVDontRemoveCard);
    } else {
        setTextByID(Warning, kOVDontTurnOffPower);
    }
    t4Vector textSize;
    Message->getSize(&textSize);
    float height = textSize.Vector.Y;
    t4Vector textPosition(Message->Position);
    t4Vector position(Warning->Position);
    t4Vector size;
    Warning->getSize(&size);
    Warning->setLineHeight(cAppMan::TheAppMan->MenuFont->MaxCharHeight + 4.0f);
    position.Vector.X = 320.0f - size.Vector.X * 0.5f;
    position.Vector.Y = textPosition.Vector.Y + height + 5.0f;
    cFE3DWText* prompt = Warning;
    t4Vector offset(position - prompt->Position);
    offset.Vector.W = 1.0f;
    prompt->moveBy(offset);
    Warning->setVisible(true);
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", hideWarning__17cFEStateMCOverlay);
#ifdef SKIP_ASM
void cFEStateMCOverlay::hideWarning()
{
    Warning->setVisible(false);
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", showMessage__17cFEStateMCOverlayi);
#ifdef SKIP_ASM
void cFEStateMCOverlay::showMessage(int id)
{
    showMessage(LOCALE_getstr(cAppMan::TheAppMan->TextTable, id));
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", showMessage__17cFEStateMCOverlayPCUs);
#ifdef SKIP_ASM
// Does not match yet, see doc/problematic_functions.md
void cFEStateMCOverlay::showMessage(const unsigned short* text)
{
    Message->setUnicodeString(text);
    Message->setAlign(0);
    Message->format();
    Message->setVisible(true);
    Message->setLineHeight(cAppMan::TheAppMan->MenuFont->MaxCharHeight + 4.0f);
    if (mAction == kMCOVAction_LoadSave) {
        enableFileButtons(0);
    }
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", hideMessage__17cFEStateMCOverlay);
#ifdef SKIP_ASM
void cFEStateMCOverlay::hideMessage()
{
    Message->setVisible(false);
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
// Enables what can be done with the file under the cursor: save or load it, delete it.
void cFEStateMCOverlay::updateFileButtons()
{
    unsigned short title[0x28];
    cFE3DWidget* deleteButton = 0;
    cFE3DWidget* mainButton;
    mpMemCard->GetTitleString(mFileCursor, title);
    if (mSave) {
        mainButton = static_cast<cFE3DWidget*>(getButton(kCommand_Save));
        deleteButton = static_cast<cFE3DWidget*>(getButton(kCommand_Delete));
        if (!mpMemCard->IsFormatted() || !mpMemCard->IsEncodingCorrect() || mpMemCard->IsDamaged()) {
            mainButton->setEnabled(1);
            deleteButton->setEnabled(0);
            return;
        }
        if (!mpMemCard->IsAvailable()) {
            mainButton->setEnabled(0);
            deleteButton->setEnabled(0);
            return;
        }
    } else {
        mainButton = static_cast<cFE3DWidget*>(getButton(kCommand_Load));
        if (!mpMemCard->IsAvailable()) {
            mainButton->setEnabled(0);
            return;
        }
    }
    // An empty place can only be saved to, a damaged file only deleted.
    if (memcmp(title, LOCALE_getstr(cAppMan::TheAppMan->TextTable, kOVEmpty),
               textLength(LOCALE_getstr(cAppMan::TheAppMan->TextTable, kOVEmpty)) * 2) ==
               0
        || !mpMemCard->HasFileName(mFileCursor)) {
        if (mSave) {
            mainButton->setEnabled(1);
        } else {
            mainButton->setEnabled(0);
        }
        if (deleteButton) {
            deleteButton->setEnabled(0);
        }
    } else if (memcmp(title, LOCALE_getstr(cAppMan::TheAppMan->TextTable, kOVBrokenData),
                      textLength(LOCALE_getstr(cAppMan::TheAppMan->TextTable,
                      kOVBrokenData)) * 2) == 0) {
        mainButton->setEnabled(0);
        if (deleteButton) {
            deleteButton->setEnabled(1);
        }
    } else {
        mainButton->setEnabled(1);
        if (deleteButton) {
            deleteButton->setEnabled(1);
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
    cFE3DWidget* widget = getWidget(this, kMemCard_Devices);
    widget->setVisible(true);
    setFocusedWidget(widget);
    getWidget(this, kMemCard_Files)->setVisible(false);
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
    cFE3DMenu* menu = static_cast<cFE3DMenu*>(getWidget(this, kMemCard_Files));
    int i = 0; // a for loop here doesn't match
    do {
        cFE3DWEntry* entry = static_cast<cFE3DWEntry*>(menu->List.getByIndex(i));
        static_cast<cFE3DWSingleLineText*>(entry->Widget)
            ->setUnicodeString(LOCALE_getstr(cAppMan::TheAppMan->TextTable, kOVEmpty));
        if (mFileType == kMCFileType_Settings) {
            break;
        }
        i++;
    } while (i < NUM_REPLAY_FILES);
    menu->format();
}
#endif

INCLUDE_ASM("fe/fe3dstatemcoverlay", showDeviceInfo__17cFEStateMCOverlay);
#ifdef SKIP_ASM
void cFEStateMCOverlay::showDeviceInfo()
{
    t4Vector size;
    t4Vector position;
    unsigned short text[MAX_DEVICE_NAME];
    cFE3DWidget* widget = getWidget(this, kMemCard_DeviceName);
    mpMemCard->GetDeviceName(mSelectedDevice, text, MAX_DEVICE_NAME);
    static_cast<cFE3DWSingleLineText*>(widget)->setUnicodeString(text);
    widget->getSize(&size);
    float height = size.y();
    position.x() = 320.0f - size.x() * 0.5f;
    position.y() = getMenuPanel()->Position.y() + 60.0f;
    widget->setPosition(position);
    widget->setVisible(true);
    widget = getWidget(this, kMemCard_DeviceDetails);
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
    getWidget(this, kMemCard_DeviceName)->setVisible(false);
    getWidget(this, kMemCard_DeviceDetails)->setVisible(false);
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

INCLUDE_ASM("fe/fe3dstatemcoverlay", isFinished__17cFEStateMCOverlay);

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
