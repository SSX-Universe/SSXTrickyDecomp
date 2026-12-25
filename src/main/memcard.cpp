#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#include "bx/appman.h"
#include "ai/boarder.h"
#include "ui/resultsoverlay.h"
#include "main/memcard.h"
#endif
#include "realmem.h"
#include <stdio.h>
#include <string.h>
#include "ui/overlayman_callees.h"
#include "main/gamedata.h"
#include "main/textids.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "ui/overlaydefaults.h"
#include "realmem.h"
#endif

#ifdef SKIP_ASM
// The locale text with this id.
static inline const unsigned short* getText(int id)
{
    return LOCALE_getstr(cAppMan::TheAppMan->TextTable, id);
}

bool cMCOverlayManager::mSaveInProgress = false;
#endif

#ifdef SKIP_ASM
// Descriptive name: what an update adds to mFlash, about 1/60.
static const float kFlashStep = 0.01667f;
// Descriptive name: the length of the texts that GetMessage writes.
enum { kMaxMessageLength = 256 };

// Descriptive name: whether the card's files can be read.
#define IS_READABLE(card) ((card)->IsFormatted() && (card)->IsEncodingCorrect() && !(card)->IsDamaged())
#endif

INCLUDE_ASM("main/memcard", __17cMCOverlayManager);
#ifdef SKIP_ASM
cMCOverlayManager::cMCOverlayManager()
{
    mFileType = kMCFileType_Settings;
    mSave = false;
    SetAction(kMCOVAction_DeviceSelect);
    mState = kMCOverlay_Idle;
    mFileCursor = 0;
    mProgress = 0;
    mStackDepth = 0;
    mDisplayWaitTicks = 0;
    mCardChanged = false;
    mCanSaveTo = 0;
    mCanLoadFrom = 0;
    mCanDelete = 0;
    mCanCancel = 0;
    mSize = 0;
    mLoadedSize = 0;
    mSavedSize = 0;
    mSaved = false;
    mMaxFiles = 0;
    mWrapItems = 0;
    mFlash = 1.0f;
    mFlashStep = kFlashStep;
    mNumDevices = -1;
    MEM_fill(mDevices, 0, sizeof(mDevices));
    mSelectedDevice = 0;
    mCurrCheckDevice = 0;
    MEM_fill(mActiveTitleString, 0, 33 * sizeof(mActiveTitleString[0])); // only the first 33 of its 64 characters
    mCheckAllowed = false;
    mCheckDeviceTicks = 5;
    mCheckCard = false;
    mpMemCard = 0;
    mSaveInProgress = false;
}
#endif

INCLUDE_ASM("main/memcard", _$_17cMCOverlayManager);
#ifdef SKIP_ASM
cMCOverlayManager::~cMCOverlayManager()
{
    mSaveInProgress = false;
}
#endif

INCLUDE_ASM("main/memcard", readSetFileType__17cMCOverlayManageri);
#ifdef SKIP_ASM
void cMCOverlayManager::readSetFileType(int filetype)
{
    char prefix[16];
    char replayName[16];
    char settingsName[16];
    mFileType = filetype;
    SetAction(kMCOVAction_DeviceSelect);
    mSave = false;
    if (mFileType == kMCFileType_Replay) {
        mMaxFiles = 4;
        mpMemCard->SetDataSize(kReplayFileSize);
        getProductCode(prefix, 16);
        copyReplayFileName(replayName, 8);
        sprintf(mMatch, "%s-%s*", prefix, replayName);
    } else {
        mMaxFiles = 1;
        mpMemCard->SetDataSize(sizeof(tGameOptions));
        getProductCode(prefix, 16);
        copySettingsFileName(settingsName, 8);
        sprintf(mMatch, "%s-%s*", prefix, settingsName);
    }
}
#endif

INCLUDE_ASM("main/memcard", readFile__17cMCOverlayManageriPci);
#ifdef SKIP_ASM
void cMCOverlayManager::readFile(int slot, char* data, int size)
{
    mpMemCard->StartFileSlotRead(slot, data, size);
    mLoadedSize = size;
}
#endif

INCLUDE_ASM("main/memcard", readClose__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::readClose()
{
    mpMemCard->SetReadClose();
}
#endif

INCLUDE_ASM("main/memcard", readSetSize__17cMCOverlayManageri);
#ifdef SKIP_ASM
void cMCOverlayManager::readSetSize(int size)
{
    mpMemCard->SetDataSize(size);
    mSize = size;
}
#endif

INCLUDE_ASM("main/memcard", writeSetFileType__17cMCOverlayManageri);
#ifdef SKIP_ASM
void cMCOverlayManager::writeSetFileType(int filetype)
{
    char prefix[16];
    char replayName[16];
    char settingsName[16];
    mFileType = filetype;
    SetAction(kMCOVAction_DeviceSelect);
    mSave = true;
    if (mFileType == kMCFileType_Replay) {
        mMaxFiles = 4;
        mpMemCard->SetDataSize(kReplayFileSize);
        getProductCode(prefix, 16);
        copyReplayFileName(replayName, 8);
        sprintf(mMatch, "%s-%s*", prefix, replayName);
    } else {
        mMaxFiles = 1;
        mpMemCard->SetDataSize(sizeof(tGameOptions));
        getProductCode(prefix, 16);
        copySettingsFileName(settingsName, 8);
        sprintf(mMatch, "%s-%s*", prefix, settingsName);
    }
}
#endif

INCLUDE_ASM("main/memcard", writeClose__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::writeClose()
{
    mpMemCard->SetWriteClose();
}
#endif

INCLUDE_ASM("main/memcard", writeSetSize__17cMCOverlayManageri);
#ifdef SKIP_ASM
void cMCOverlayManager::writeSetSize(int size)
{
    mpMemCard->SetDataSize(size);
    mSize = size;
}
#endif

INCLUDE_ASM("main/memcard", setTitleString__17cMCOverlayManageri);
#ifdef SKIP_ASM
void cMCOverlayManager::setTitleString(int file)
{
    unsigned short fullTitle[0x80];
    unsigned short title[0x80];
    char name[8];
    if (mFileType == kMCFileType_Replay) {
        tVenueRecord* record = &gVenueRecords[gGameData.Roster.Course];
        strncpy(name, record->ShortName, 4);
        name[4] = 0;
        copyText(title, getText(kOVSSXReplay));
        formatText(fullTitle, title, file + 1, name);
    } else {
        copyText(fullTitle, getText(kOVGameOptions));
    }
    mpMemCard->SetTitleString(fullTitle);
    copyText(mActiveTitleString, fullTitle);
}
#endif

INCLUDE_RODATA("main/memcard", D_00391ED0);

INCLUDE_RODATA("main/memcard", D_00391EF0);

INCLUDE_RODATA("main/memcard", D_00391EF8);

INCLUDE_ASM("main/memcard", SetState__17cMCOverlayManageri);
#ifdef SKIP_ASM
void cMCOverlayManager::SetState(int state)
{
    switch (state) {
    case kMCOverlay_Done:
        mpMemCard->CleanUp();
        mSaveInProgress = false;
        SetAction(kMCOVAction_DeviceSelect);
        break;
    case kMCOverlay_CheckCardsWait:
        mFileCursor = 0;
        mDisplayWaitTicks = 180;
        mFlash = 1.0f;
        mFlashStep = kFlashStep;
        break;
    case kMCOverlay_CheckCards:
        mFileCursor = 0;
        mpMemCard->CheckDevice(mSelectedDevice);
        mCheckCard = true;
        break;
    case kMCOverlay_ReadingCard:
        mFileCursor = 0;
        mCardChanged = false;
        mDisplayWaitTicks = 90;
        mFlash = 1.0f;
        mFlashStep = kFlashStep;
        mpMemCard->GetDir(mMatch);
        break;
    case kMCOverlay_FormatProgress:
        mSaveInProgress = true;
        mpMemCard->Format();
        mFlash = 1.0f;
        mFlashStep = kFlashStep;
        mDisplayWaitTicks = 120;
        break;
    case kMCOverlay_PreSaveFile:
        mSaveInProgress = true;
        setTitleString(mFileCursor);
        mProgress = 0.0f;
        mSavedSize = 0;
        break;
    case kMCOverlay_PreSaveFileDelete:
        mSaveInProgress = true;
        mpMemCard->DeleteFileSlot(mFileCursor);
        break;
    case kMCOverlay_CreateFile:
        if (mFileType == kMCFileType_Replay) {
            char productCode[16];
            char fileType[8];
            getProductCode(productCode, 16);
            copyReplayFileName(fileType, 8);
            sprintf(mFileName, "%s-%s%04d", productCode, fileType, mFileCursor + 1);
            mpMemCard->SetFileSlotInfo("data/icon/replay", 0);
        } else {
            char productCode[16];
            char fileType[8];
            getProductCode(productCode, 16);
            copySettingsFileName(fileType, 8);
            sprintf(mFileName, "%s-%s%04d", productCode, fileType, 1);
            mpMemCard->SetFileSlotInfo("data/icon/settings", 0);
        }
        mSaveInProgress = true;
        mpMemCard->CreateFileSlot(mFileName);
        break;
    case kMCOverlay_SaveProgress:
        if (mFileType == kMCFileType_Settings) {
            mDisplayWaitTicks = 60;
        } else {
            mDisplayWaitTicks = 120;
        }
        callbackWriteStart();
        break;
    case kMCOverlay_LoadStart:
        mFlash = 1.0f;
        mFlashStep = kFlashStep;
        mDisplayWaitTicks = 120;
        mpMemCard->GetTitleString(mFileCursor, mActiveTitleString);
        mLoadedSize = 131; // what it stands for isn't known; readFile sets the real size
        mProgress = 0.0f;
        callbackLoadStart();
        break;
    case kMCOverlay_LoadProgress:
        mDisplayWaitTicks = 120;
        callbackReadStart();
        break;
    case kMCOverlay_DeleteProgress:
        mDisplayWaitTicks = 120;
        mSaveInProgress = true;
        mpMemCard->DeleteFileSlot(mFileCursor);
        break;
    case kMCOverlay_SaveDone:
        mSaveInProgress = false;
        mSaved = true;
        break;
    case kMCOverlay_OverwriteConfirm:
    case kMCOverlay_FormatConfirm:
    case kMCOverlay_DeleteConfirm:
        mFlash = 1.0f;
        mFlashStep = kFlashStep;
        break;
    case kMCOverlay_FormatFailed:
    case kMCOverlay_SaveFailed:
        mSaveInProgress = false;
        break;
    case kMCOverlay_LoadClosing:
        mDisplayWaitTicks = 120;
        break;
    case kMCOverlay_LoadDone:
    case kMCOverlay_LoadFailed:
        mDisplayWaitTicks = 0;
        break;
    }
    mState = state;
}
#endif

INCLUDE_ASM("main/memcard", SetAction__17cMCOverlayManageri);
#ifdef SKIP_ASM
void cMCOverlayManager::SetAction(int action)
{
    mAction = action;
    switch (action) {
    case kMCOVAction_LoadSave:
        break;
    case kMCOVAction_DeviceSelect:
        mFlash = 1.0f;
        mFlashStep = kFlashStep;
        mDisplayWaitTicks = 60;
        break;
    }
}
#endif

INCLUDE_ASM("main/memcard", ManagerGainState__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::ManagerGainState()
{
    mpMemCard = cMemCard::CreateInstance();
    mFlash = 1.0f;
    mStackDepth = 0;
    mFlashStep = kFlashStep;
}
#endif

INCLUDE_ASM("main/memcard", ManagerLoseState__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::ManagerLoseState()
{
    cMemCard::DeleteInstance(mpMemCard);
    mpMemCard = 0;
}
#endif

INCLUDE_ASM("main/memcard", update__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::update()
{
    mFlash += mFlashStep;
    if (mFlashStep < 0.0f) {
        if (mFlash < 0.2f) {
            mFlash = 0.2f;
            mFlashStep = -mFlashStep;
        }
    } else if (mFlash > 1.0f) {
        mFlash = 1.0f;
        mFlashStep = -mFlashStep;
    }
    switch (mAction) {
    case kMCOVAction_LoadSave:
        ManagerLoadSaveUpdate();
        break;
    case kMCOVAction_DeviceSelect:
        managerDeviceSelectUpdate();
        break;
    }
}
#endif

INCLUDE_ASM("main/memcard", managerDeviceSelectUpdate__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::managerDeviceSelectUpdate()
{
    mpMemCard->Update();
    if (mCheckCard) {
        if (mpMemCard->IsBusy()) {
            return;
        }
        mCheckCard = false;
    }
    if (!mpMemCard->IsBusy()) {
        onDeviceSelected();
        SetAction(kMCOVAction_LoadSave);
        SetState(kMCOverlay_CheckCardsWait);
    }
}
#endif

INCLUDE_ASM("main/memcard", ManagerLoadSaveUpdate__17cMCOverlayManager);
#ifdef SKIP_ASM
// Runs the current state: updates the device, notes what the selected slot can be used for, checks the card again when
// the wait is over, then calls the state's update. func_001D3A80 and func_001D3A78 are empty here and in every screen.
void cMCOverlayManager::ManagerLoadSaveUpdate()
{
    if (mState == kMCOverlay_Done) {
        func_001D3A80();
        func_001D3A78();
        return;
    }
    mCanSaveTo = 0;
    mCanLoadFrom = 0;
    mCanDelete = 0;
    mCanCancel = 0;
    if (mpMemCard->IsBusy() || (mState != kMCOverlay_SaveFailed && mState != kMCOverlay_LoadFailed &&
                                mState != kMCOverlay_DeleteFailed && mState != kMCOverlay_FormatFailed)) {
        mpMemCard->Update();
        if (mState == kMCOverlay_Save || mState == kMCOverlay_Load) {
            mCanCancel = 1;
            mCanSaveTo = mpMemCard->IsAvailable() && !mpMemCard->IsFileSlotBroken(mFileCursor) &&
                         !mpMemCard->IsFileSlotDisabled(mFileCursor);
            mCanLoadFrom = IS_READABLE(mpMemCard) &&
                            mpMemCard->HasFileName(mFileCursor) && !mpMemCard->IsFileSlotBroken(mFileCursor) &&
                            !mpMemCard->IsFileSlotDisabled(mFileCursor);
            if (mState == kMCOverlay_Load) {
                mCanDelete = 0;
            } else {
                mCanDelete = mpMemCard->HasFileName(mFileCursor);
            }
        }
        if (mpMemCard->CardChanged()) {
            mCardChanged = true;
            mpMemCard->ClearCardChanged();
        }
    }
    if (mCheckCard && !mpMemCard->IsBusy()) {
        mCheckCard = false;
        mCheckDeviceTicks = 5;
    }
    if (mState == kMCOverlay_Save || mState == kMCOverlay_Load || mState == kMCOverlay_NoCardsError ||
        mState == kMCOverlay_NoFreeBlocks || mState == kMCOverlay_DeleteConfirm ||
        mState == kMCOverlay_OverwriteConfirm || mState == kMCOverlay_FormatConfirm ||
        mState == kMCOverlay_DeleteFailed) {
        mCheckDeviceTicks--;
        if (!mCheckCard && mCheckDeviceTicks <= 0) {
            mpMemCard->CheckDevice(mSelectedDevice);
            mCheckCard = true;
        }
    }
    switch (mState) {
    case kMCOverlay_CheckCardsWait:
        UpdateCheckCardsWait();
        break;
    case kMCOverlay_CheckCards:
        UpdateCheckCards();
        break;
    case kMCOverlay_NoCardsError:
        UpdateNoCardsError();
        break;
    case kMCOverlay_CardInvalid:
        UpdateCardInvalid();
        break;
    case kMCOverlay_ReadingCard:
        UpdateReadingCard();
        break;
    case kMCOverlay_FormatConfirm:
        UpdateFormatConfirm();
        break;
    case kMCOverlay_FormatProgress:
        UpdateFormatProgress();
        break;
    case kMCOverlay_FormatFailed:
        UpdateFormatFailed();
        break;
    case kMCOverlay_SaveDone:
        UpdateSaveDone();
        break;
    case kMCOverlay_SaveFailed:
        UpdateSaveFailed();
        break;
    case kMCOverlay_SaveTooBig:
        UpdateSaveTooBig();
        break;
    case kMCOverlay_NoFreeBlocks:
        UpdateNoFreeBlocks();
        break;
    case kMCOverlay_PreSaveFile:
        UpdatePreSaveFile();
        break;
    case kMCOverlay_PreSaveFileDelete:
        UpdatePreSaveFileDelete();
        break;
    case kMCOverlay_CreateFile:
        UpdateCreateFile();
        break;
    case kMCOverlay_SaveFile:
        UpdateSaveFile();
        break;
    case kMCOverlay_SaveProgress:
        UpdateSaveProgress();
        break;
    case kMCOverlay_Save:
        UpdateSave();
        break;
    case kMCOverlay_SaveClosing:
        UpdateSaveClosing();
        break;
    case kMCOverlay_LoadDoneWait:
        UpdateLoadDoneWait();
        break;
    case kMCOverlay_LoadDone:
        UpdateLoadDone();
        break;
    case kMCOverlay_LoadFailed:
        UpdateLoadFailed();
        break;
    case kMCOverlay_LoadStart:
        UpdateLoadStart();
        break;
    case kMCOverlay_LoadProgress:
        UpdateLoadProgress();
        break;
    case kMCOverlay_Load:
        UpdateLoad();
        break;
    case kMCOverlay_LoadClosing:
        UpdateLoadClosing();
        break;
    case kMCOverlay_DeleteConfirm:
        UpdateDeleteConfirm();
        break;
    case kMCOverlay_DeleteProgress:
        UpdateDeleteProgress();
        break;
    case kMCOverlay_DeleteDoneWait:
        UpdateDeleteDoneWait();
        break;
    case kMCOverlay_DeleteDone:
        UpdateDeleteDone();
        break;
    case kMCOverlay_DeleteFailed:
        UpdateDeleteFailed();
        break;
    case kMCOverlay_OverwriteConfirm:
        UpdateOverwriteConfirm();
        break;
    }
    switch (mState) {
    case kMCOverlay_Idle:
        break;
    case kMCOverlay_Done:
    case kMCOverlay_Save:
    case kMCOverlay_Cancel:
    case kMCOverlay_SaveClosing:
    case kMCOverlay_Load:
    case kMCOverlay_LoadClosing:
        func_001D3A80();
        func_001D3A78();
        break;
    case kMCOverlay_FormatProgress:
    case kMCOverlay_SaveProgress:
    case kMCOverlay_DeleteProgress:
    case kMCOverlay_LoadProgress:
        func_001D3A78();
        break;
    case kMCOverlay_CheckCardsWait:
    case kMCOverlay_CheckCards:
    case kMCOverlay_ReadingCard:
        func_001D3A78();
        // fall through
    case kMCOverlay_NoCardsError:
    case kMCOverlay_CardInvalid:
    case kMCOverlay_OverwriteConfirm:
    case kMCOverlay_FormatConfirm:
    case kMCOverlay_FormatFailed:
    case kMCOverlay_SaveDone:
    case kMCOverlay_SaveFailed:
    case kMCOverlay_SaveTooBig:
    case kMCOverlay_NoFreeBlocks:
    case kMCOverlay_DeleteConfirm:
    case kMCOverlay_DeleteDoneWait:
    case kMCOverlay_DeleteDone:
    case kMCOverlay_DeleteFailed:
    case kMCOverlay_LoadDone:
    case kMCOverlay_LoadFailed:
        func_001D3A80();
        break;
    }
}
#endif

INCLUDE_ASM("main/memcard", drawManager__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawManager()
{
    if (mAction == kMCOVAction_LoadSave) {
        drawManagerState();
    }
}
#endif

INCLUDE_ASM("main/memcard", drawDeviceScreen__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawDeviceScreen()
{
    if (mDisplayWaitTicks > 0) {
        drawDeviceWait();
    } else {
        drawDeviceSelect();
    }
}
#endif

INCLUDE_ASM("main/memcard", drawFileScreen__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawFileScreen()
{
    if (mSave) {
        drawSaveScreen();
    } else {
        drawLoadScreen();
    }
}
#endif

INCLUDE_ASM("main/memcard", drawManagerState__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawManagerState()
{
    switch (mState) {
    case kMCOverlay_CheckCardsWait:
        drawCheckCardsWait();
        break;
    case kMCOverlay_CheckCards:
        drawCheckCards();
        break;
    case kMCOverlay_Save:
        drawSaveScreen();
        break;
    case kMCOverlay_Load:
        drawLoadScreen();
        break;
    case kMCOverlay_NoCardsError:
        drawNoCardsError();
        break;
    case kMCOverlay_CardInvalid:
        drawCardInvalid();
        break;
    case kMCOverlay_FormatConfirm:
        drawFormatConfirm();
        break;
    case kMCOverlay_FormatProgress:
        drawFormatProgress();
        break;
    case kMCOverlay_FormatFailed:
        drawFormatFailed();
        break;
    case kMCOverlay_SaveFailed:
        drawSaveFailed();
        break;
    case kMCOverlay_SaveTooBig:
        drawSaveTooBig();
        break;
    case kMCOverlay_NoFreeBlocks:
        drawNoFreeBlocks();
        break;
    case kMCOverlay_PreSaveFile:
    case kMCOverlay_PreSaveFileDelete:
    case kMCOverlay_CreateFile:
    case kMCOverlay_SaveFile:
    case kMCOverlay_SaveProgress:
    case kMCOverlay_SaveClosing:
        drawSaving();
        break;
    case kMCOverlay_SaveDone:
        drawSaveDone();
        break;
    case kMCOverlay_LoadFailed:
        drawLoadFailed();
        break;
    case kMCOverlay_LoadStart:
    case kMCOverlay_LoadProgress:
    case kMCOverlay_LoadClosing:
        drawLoading();
        break;
    case kMCOverlay_LoadDoneWait:
        drawLoading();
        break;
    case kMCOverlay_LoadDone:
        drawLoadDone();
        break;
    case kMCOverlay_ReadingCard:
        drawReadingCard();
        break;
    case kMCOverlay_OverwriteConfirm:
        drawOverwriteConfirm();
        break;
    case kMCOverlay_DeleteConfirm:
        drawDeleteConfirm();
        break;
    case kMCOverlay_DeleteDoneWait:
        drawDeleteDoneWait();
        break;
    case kMCOverlay_DeleteProgress:
        drawDeleteProgress();
        break;
    case kMCOverlay_DeleteDone:
        drawDeleteDone();
        break;
    case kMCOverlay_DeleteFailed:
        drawDeleteFailed();
        break;
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateCheckCardsWait__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateCheckCardsWait()
{
    if (mDisplayWaitTicks-- <= 0) {
        SetState(kMCOverlay_CheckCards);
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateCheckCards__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateCheckCards()
{
    if (!mpMemCard->IsBusy()) {
        if (!mpMemCard->IsAvailable()) {
            if (mpMemCard->IsInvalid()) {
                SetState(kMCOverlay_CardInvalid);
            } else {
                SetState(kMCOverlay_NoCardsError);
            }
        } else if (mSave) {
            if (!IS_READABLE(mpMemCard)) {
                SetState(kMCOverlay_Save);
            } else {
                SetState(kMCOverlay_ReadingCard);
            }
        } else {
            if (IS_READABLE(mpMemCard)) {
                SetState(kMCOverlay_ReadingCard);
            } else {
                SetState(kMCOverlay_Load);
            }
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateNoCardsError__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateNoCardsError()
{
    if (!mpMemCard->IsBusy()) {
        if (gNoCardsBackPressed) {
            gNoCardsBackPressed = 0;
            SetState(kMCOverlay_Done);
        } else if (gNoCardsRetryPressed) {
            gNoCardsRetryPressed = 0;
            mpMemCard->CleanUp();
            SetState(kMCOverlay_CheckCardsWait);
        } else {
            CheckForCard(true);
        }
    }
    int keys = getInput();
    if (keys & PAD_TRIANGLE) {
        gNoCardsBackPressed = 1;
        onCancel();
    } else if (keys & PAD_X) {
        gNoCardsRetryPressed = 1;
        onAccept();
    }
}
#endif

INCLUDE_ASM("main/memcard", CheckForCard__17cMCOverlayManagerb);
#ifdef SKIP_ASM
void cMCOverlayManager::CheckForCard(bool proceed)
{
    if (!mpMemCard->IsAvailable()) {
        if (mpMemCard->IsInvalid()) {
            SetState(kMCOverlay_CardInvalid);
        } else if (mState != kMCOverlay_NoCardsError) {
            SetState(kMCOverlay_NoCardsError);
        }
    } else if (IS_READABLE(mpMemCard)) {
        if (proceed) {
            SetState(kMCOverlay_ReadingCard);
        }
    } else if (mSave) {
        SetState(kMCOverlay_Save);
    } else {
        SetState(kMCOverlay_Load);
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateCardInvalid__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateCardInvalid()
{
    if (!mpMemCard->IsBusy()) {
        if (gCardInvalidBackPressed) {
            gCardInvalidBackPressed = 0;
            SetState(kMCOverlay_Done);
        } else if (gCardInvalidRetryPressed) {
            gCardInvalidRetryPressed = 0;
            mpMemCard->CleanUp();
            SetState(kMCOverlay_CheckCardsWait);
        } else if (!mpMemCard->IsAvailable()) {
            if (!mpMemCard->IsInvalid()) {
                SetState(kMCOverlay_NoCardsError);
            }
        } else if (IS_READABLE(mpMemCard)) {
            SetState(kMCOverlay_ReadingCard);
        } else if (mSave) {
            SetState(kMCOverlay_Save);
        } else {
            SetState(kMCOverlay_Load);
        }
    }
    int keys = getInput();
    if (keys & PAD_TRIANGLE) {
        onCancel();
        gCardInvalidBackPressed = 1;
    } else if (keys & PAD_X) {
        onAccept();
        gCardInvalidRetryPressed = 1;
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateReadingCard__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateReadingCard()
{
    if (mDisplayWaitTicks-- <= 0) {
        if (!mpMemCard->IsBusy()) {
            if (mCardChanged && IS_READABLE(mpMemCard)) {
                SetState(kMCOverlay_ReadingCard);
            } else if (mSave) {
                if (!mpMemCard->IsAvailable() || mpMemCard->IsInvalid()) {
                    SetState(kMCOverlay_NoCardsError);
                } else if (IS_READABLE(mpMemCard) &&
                           mpMemCard->GetNumFiles() == 0 && mpMemCard->SpaceRequired() > mpMemCard->GetFreeSpace()) {
                    SetState(kMCOverlay_NoFreeBlocks);
                } else {
                    GatherDeviceInfo();
                    SetState(kMCOverlay_Save);
                }
            } else {
                if (!mpMemCard->IsAvailable() || mpMemCard->IsInvalid()) {
                    SetState(kMCOverlay_NoCardsError);
                } else {
                    GatherDeviceInfo();
                    SetState(kMCOverlay_Load);
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateFormatConfirm__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateFormatConfirm()
{
    if (!mCheckCard) {
        if (!mpMemCard->IsAvailable()) {
            SetState(kMCOverlay_NoCardsError);
            return;
        }
        if (gFormatConfirmed) {
            gFormatConfirmed = 0;
            SetState(kMCOverlay_FormatProgress);
            return;
        }
    }
    int keys = getInput();
    if (keys & PAD_X) {
        onCancel();
        SetState(kMCOverlay_Save);
    } else if (keys & PAD_TRIANGLE) {
        onAccept();
        gFormatConfirmed = 1;
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateFormatProgress__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateFormatProgress()
{
    if (mDisplayWaitTicks-- <= 0) {
        if (!mpMemCard->IsBusy()) {
            if (mpMemCard->DidFormatFail()) {
                SetState(kMCOverlay_FormatFailed);
            } else {
                SetState(kMCOverlay_PreSaveFile);
            }
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateFormatFailed__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateFormatFailed()
{
    if (getInput() & (PAD_X | PAD_START)) {
        onAccept();
        SetState(kMCOverlay_CheckCardsWait);
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateSaveFailed__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateSaveFailed()
{
    if (!mpMemCard->IsBusy() && gSaveFailedPressed) {
        gSaveFailedPressed = 0;
        mpMemCard->CleanUp();
        SetState(kMCOverlay_ReadingCard);
    } else if (getInput() & (PAD_X | PAD_START)) {
        onAccept();
        gSaveFailedPressed = 1;
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateSaveTooBig__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateSaveTooBig()
{
    if (!mpMemCard->IsBusy()) {
        // Nothing tests whether a button was pressed, so the message goes as soon as the card is free.
        gSaveTooBigPressed = 0;
        mpMemCard->CleanUp();
        SetState(kMCOverlay_Save);
    }
    if (getInput() & (PAD_X | PAD_START)) {
        onAccept();
        gSaveTooBigPressed = 1;
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateNoFreeBlocks__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateNoFreeBlocks()
{
    if (!mpMemCard->IsBusy()) {
        if (gNoBlocksRetryPressed) {
            gNoBlocksRetryPressed = 0;
            mpMemCard->CleanUp();
            SetState(kMCOverlay_CheckCardsWait);
        } else if (gNoBlocksBackPressed) {
            gNoBlocksBackPressed = 0;
            SetState(kMCOverlay_Done);
        } else {
            CheckForCard(false);
        }
    }
    int keys = getInput();
    if (keys & PAD_X) {
        onAccept();
        gNoBlocksRetryPressed = 1;
    } else if (keys & PAD_TRIANGLE) {
        onCancel();
        gNoBlocksBackPressed = 1;
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateSaveDone__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateSaveDone()
{
    int keys = getInput();
    if (keys & PAD_START) {
        onAccept();
        SetState(kMCOverlay_Done);
    } else if (keys & PAD_X) {
        onAccept();
        SetState(kMCOverlay_Done);
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdatePreSaveFile__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdatePreSaveFile()
{
    if (mpMemCard->HasFileName(mFileCursor) || mpMemCard->IsFileSlotBroken(mFileCursor)) {
        SetState(kMCOverlay_PreSaveFileDelete);
    } else {
        SetState(kMCOverlay_CreateFile);
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdatePreSaveFileDelete__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdatePreSaveFileDelete()
{
    if (!mpMemCard->IsBusy()) {
        if (mpMemCard->DidErrorOccur()) {
            SetState(kMCOverlay_SaveFailed);
        } else {
            SetState(kMCOverlay_CreateFile);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateCreateFile__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateCreateFile()
{
    if (!mpMemCard->IsBusy()) {
        if (mpMemCard->DidErrorOccur()) {
            SetState(kMCOverlay_SaveFailed);
        } else {
            SetState(kMCOverlay_SaveFile);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateSaveFile__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateSaveFile()
{
    mProgress = static_cast<float>(mSavedSize) / static_cast<float>(mSize);
    SetState(kMCOverlay_SaveProgress);
}
#endif

INCLUDE_ASM("main/memcard", UpdateSaveProgress__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateSaveProgress()
{
    mProgress = static_cast<float>(mSavedSize) / static_cast<float>(mSize);
    mDisplayWaitTicks--;
    if (mpMemCard->DidErrorOccur()) {
        SetState(kMCOverlay_SaveFailed);
        callbackWriteFailed();
    } else if (mpMemCard->IsWriteWaiting() == 1) {
        if (mSavedSize < mSize) {
            if (!callbackWriteUpdate(mSize - mSavedSize)) {
                WriteFailed();
            }
        } else {
            writeClose();
            callbackWriteEnd();
            SetState(kMCOverlay_SaveClosing);
        }
    } else if (mpMemCard->DidErrorOccur()) {
        callbackWriteFailed();
        SetState(kMCOverlay_SaveFailed);
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateSave__17cMCOverlayManager);
#ifdef SKIP_ASM
// The save slot list's update: leaves it when the card can't be used, then acts on the last button press (save to the
// slot, delete it, go back) and reads the next one.
void cMCOverlayManager::UpdateSave()
{
    if (!mCheckCard) {
        if (!mpMemCard->IsAvailable()) {
            SetState(kMCOverlay_CheckCardsWait);
            return;
        }
        if (mpMemCard->IsInvalid()) {
            SetState(kMCOverlay_CardInvalid);
            return;
        }
        if (mCardChanged && IS_READABLE(mpMemCard)) {
            SetState(kMCOverlay_ReadingCard);
            return;
        }
        if (mpMemCard->GetNumFiles() == 0 && IS_READABLE(mpMemCard) && mpMemCard->SpaceRequired() > mpMemCard->GetFreeSpace()) {
            SetState(kMCOverlay_NoFreeBlocks);
            return;
        }
        if (gSavePressed) {
            gSavePressed = 0;
            mFlash = 1.0f;
            mFlashStep = kFlashStep;
            if (mCanSaveTo) {
                if (IS_READABLE(mpMemCard)) {
                    if (!mpMemCard->HasFileName(mFileCursor) &&
                        mpMemCard->SpaceRequired() > mpMemCard->GetFreeSpace()) {
                        SetState(kMCOverlay_SaveTooBig);
                        return;
                    }
                    if (mpMemCard->HasFileName(mFileCursor)) {
                        mpMemCard->GetTitleString(mFileCursor, mActiveTitleString);
                        SetState(kMCOverlay_OverwriteConfirm);
                        return;
                    }
                    SetState(kMCOverlay_PreSaveFile);
                } else {
                    SetState(kMCOverlay_FormatConfirm);
                    return;
                }
            }
        } else if (gSaveDeletePressed) {
            gSaveDeletePressed = 0;
            if (mCanDelete) {
                mpMemCard->GetTitleString(mFileCursor, mActiveTitleString);
                SetState(kMCOverlay_DeleteConfirm);
                return;
            }
        } else if (gSaveBackPressed) {
            gSaveBackPressed = 0;
            SetState(kMCOverlay_Done);
            return;
        }
    }
    int buttons = getInput();
    if (buttons & PAD_TRIANGLE) {
        onCancel();
        gSaveBackPressed = 1;
    } else if (buttons & PAD_X) {
        onAccept();
        gSavePressed = 1;
    } else if (buttons & PAD_CIRCLE) {
        onAccept();
        gSaveDeletePressed = 1;
    } else if (buttons & PAD_UP) {
        OnHighlightPrevFile();
    } else if (buttons & PAD_DOWN) {
        OnHighlightNextFile();
    }
}
#endif

INCLUDE_ASM("main/memcard", startDeviceSelect__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::startDeviceSelect()
{
    cleanUp();
    mCurrCheckDevice = 0;
    SetState(kMCOverlay_Idle);
    SetAction(kMCOVAction_DeviceSelect);
}
#endif

INCLUDE_ASM("main/memcard", UpdateSaveClosing__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateSaveClosing()
{
    if (!mpMemCard->IsBusy()) {
        if (mDisplayWaitTicks > 0) {
            if (!mpMemCard->IsAvailable()) {
                SetState(kMCOverlay_NoCardsError);
            } else {
                mDisplayWaitTicks--;
            }
        } else if (mpMemCard->DidErrorOccur()) {
            SetState(kMCOverlay_SaveFailed);
        } else {
            SetState(kMCOverlay_SaveDone);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateLoadFailed__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateLoadFailed()
{
    if (!mpMemCard->IsBusy() && gLoadFailedPressed) {
        gLoadFailedPressed = 0;
        mpMemCard->CleanUp();
        SetState(kMCOverlay_ReadingCard);
    } else if (getInput() & (PAD_X | PAD_START)) {
        onAccept();
        gLoadFailedPressed = 1;
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateLoadDoneWait__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateLoadDoneWait()
{
    if (mDisplayWaitTicks > 0) {
        if (!mpMemCard->IsBusy()) {
            mpMemCard->CheckDevice(mSelectedDevice);
        }
        mDisplayWaitTicks--;
    } else if (!mpMemCard->IsBusy()) {
        if (mpMemCard->DidErrorOccur()) {
            SetState(kMCOverlay_LoadFailed);
            callbackReadFailed();
        } else {
            SetState(kMCOverlay_LoadDone);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateLoadDone__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateLoadDone()
{
    if (mFileType == kMCFileType_Replay) {
        SetState(kMCOverlay_Done);
    } else {
        int keys = getInput();
        if (keys & PAD_START) {
            onAccept();
            SetState(kMCOverlay_Done);
        } else if (keys & PAD_X) {
            onAccept();
            SetState(kMCOverlay_Done);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateLoadStart__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateLoadStart()
{
    if (mpMemCard->DidErrorOccur()) {
        SetState(kMCOverlay_LoadFailed);
        callbackReadFailed();
    } else {
        SetState(kMCOverlay_LoadProgress);
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateLoadProgress__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateLoadProgress()
{
    mProgress = static_cast<float>(mpMemCard->GetDataSize()) / static_cast<float>(mSize);
    if (mpMemCard->DidErrorOccur()) {
        SetState(kMCOverlay_LoadFailed);
        callbackReadFailed();
    } else if (mpMemCard->IsReadWaiting() == 1) {
        if (mLoadedSize < mSize) {
            if (!callbackReadUpdate(mSize - mLoadedSize)) {
                ReadFailed();
            }
        } else if (!callbackReadEnd()) {
            ReadFailed();
        } else {
            readClose();
            SetState(kMCOverlay_LoadClosing);
        }
    } else if (mpMemCard->DidErrorOccur()) {
        callbackReadFailed();
        SetState(kMCOverlay_LoadFailed);
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateLoad__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateLoad()
{
    if (!mCheckCard) {
        if (!mpMemCard->IsAvailable()) {
            SetState(kMCOverlay_CheckCardsWait);
            return;
        }
        if (mpMemCard->IsInvalid()) {
            SetState(kMCOverlay_CardInvalid);
            return;
        }
        if (mCardChanged && IS_READABLE(mpMemCard)) {
            SetState(kMCOverlay_ReadingCard);
            return;
        }
        if (gLoadPressed) {
            gLoadPressed = 0;
            if (mCanLoadFrom) {
                SetState(kMCOverlay_LoadStart);
                return;
            }
        } else if (gLoadDeletePressed) {
            gLoadDeletePressed = 0;
            if (mCanDelete) {
                mpMemCard->GetTitleString(mFileCursor, mActiveTitleString);
                SetState(kMCOverlay_DeleteConfirm);
                return;
            }
        } else if (gLoadBackPressed) {
            gLoadBackPressed = 0;
            SetState(kMCOverlay_Done);
        }
    }
    int keys = getInput();
    if (keys & PAD_TRIANGLE) {
        onCancel();
        gLoadBackPressed = 1;
    } else if (keys & PAD_X) {
        onAccept();
        gLoadPressed = 1;
    } else if (keys & PAD_CIRCLE) {
        onAccept();
        gLoadDeletePressed = 1;
    } else if (keys & PAD_UP) {
        OnHighlightPrevFile();
    } else if (keys & PAD_DOWN) {
        OnHighlightNextFile();
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateLoadClosing__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateLoadClosing()
{
    if (!mpMemCard->IsBusy()) {
        if (mpMemCard->DidErrorOccur()) {
            SetState(kMCOverlay_LoadFailed);
            callbackReadFailed();
        } else {
            SetState(kMCOverlay_LoadDoneWait);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateDeleteConfirm__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateDeleteConfirm()
{
    if (!mpMemCard->IsBusy()) {
        if (!mpMemCard->IsAvailable()) {
            SetState(kMCOverlay_NoCardsError);
            return;
        }
        if (mpMemCard->DidErrorOccur()) {
            getInput(); // the original doesn't use the buttons
            SetState(kMCOverlay_DeleteFailed);
            return;
        }
        if (gDeleteConfirmed) {
            gDeleteConfirmed = 0;
            SetState(kMCOverlay_DeleteProgress);
            return;
        }
        if (gDeleteCancelled) {
            gDeleteCancelled = 0;
            if (mSave) {
                SetState(kMCOverlay_Save);
            } else {
                SetState(kMCOverlay_Load);
            }
        }
    }
    int keys = getInput();
    if (keys & PAD_TRIANGLE) {
        onCancel();
        gDeleteCancelled = 1;
    } else if (keys & PAD_X) {
        onAccept();
        gDeleteConfirmed = 1;
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateDeleteProgress__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateDeleteProgress()
{
    if (!mpMemCard->IsBusy()) {
        if (mpMemCard->DidErrorOccur()) {
            SetState(kMCOverlay_DeleteFailed);
        } else {
            SetState(kMCOverlay_DeleteDoneWait);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateDeleteFailed__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateDeleteFailed()
{
    if (!mpMemCard->IsBusy() && gDeleteFailedPressed) {
        gDeleteFailedPressed = 0;
        SetState(kMCOverlay_ReadingCard);
    } else if (getInput() & (PAD_X | PAD_START)) {
        onAccept();
        gDeleteFailedPressed = 1;
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateDeleteDoneWait__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateDeleteDoneWait()
{
    if (mDisplayWaitTicks > 0) {
        if (!mpMemCard->IsBusy()) {
            if (mpMemCard->DidErrorOccur()) {
                SetState(kMCOverlay_DeleteFailed);
                return;
            }
            mpMemCard->CheckDevice(mSelectedDevice);
        }
        mDisplayWaitTicks--;
    } else if (!mpMemCard->IsBusy()) {
        if (mpMemCard->DidErrorOccur()) {
            SetState(kMCOverlay_DeleteFailed);
        } else {
            SetState(kMCOverlay_DeleteDone);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateDeleteDone__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateDeleteDone()
{
    if (getInput() & (PAD_X | PAD_START)) {
        onAccept();
        SetState(kMCOverlay_ReadingCard);
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateOverwriteConfirm__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateOverwriteConfirm()
{
    if (!mCheckCard) {
        if (!mpMemCard->IsAvailable()) {
            SetState(kMCOverlay_NoCardsError);
            return;
        }
        if (mpMemCard->DidErrorOccur()) {
            getInput(); // the original doesn't use the buttons
            SetState(kMCOverlay_SaveFailed);
            return;
        }
        if (gOverwriteConfirmed) {
            gOverwriteConfirmed = 0;
            SetState(kMCOverlay_PreSaveFile);
        }
    }
    // The original mixes up the two sounds: going back has that of accepting, overwriting that of going back.
    int keys = getInput();
    if (keys & PAD_TRIANGLE) {
        onAccept();
        SetState(kMCOverlay_Save);
    } else if (keys & PAD_X) {
        onCancel();
        gOverwriteConfirmed = 1;
    }
}
#endif

INCLUDE_ASM("main/memcard", WriteFile__17cMCOverlayManagerPCcPci);
#ifdef SKIP_ASM
void cMCOverlayManager::WriteFile(const char* name, char* data, int size)
{
    mSaveInProgress = true;
    mpMemCard->StartFileSlotWrite(name, data, size);
    mSavedSize = size;
}
#endif

INCLUDE_ASM("main/memcard", WriteFile__17cMCOverlayManagerPCUsPci);
#ifdef SKIP_ASM
void cMCOverlayManager::WriteFile(const unsigned short* name, char* data, int size)
{
    mSaveInProgress = true;
    mpMemCard->StartFileSlotWrite(name, data, size);
    mSavedSize = size;
}
#endif

INCLUDE_ASM("main/memcard", WriteFile__17cMCOverlayManageriPci);
#ifdef SKIP_ASM
void cMCOverlayManager::WriteFile(int slot, char* data, int size)
{
    mSaveInProgress = true;
    mpMemCard->StartFileSlotWrite(slot, data, size);
    mSavedSize = size;
}
#endif

INCLUDE_ASM("main/memcard", cleanUp__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::cleanUp()
{
    mpMemCard->CleanUp();
}
#endif

INCLUDE_ASM("main/memcard", GetMaxFiles__17cMCOverlayManager);
#ifdef SKIP_ASM
int cMCOverlayManager::GetMaxFiles()
{
    return mMaxFiles < mpMemCard->GetMaxFiles() ? mMaxFiles : mpMemCard->GetMaxFiles();
}
#endif

INCLUDE_ASM("main/memcard", WriteData__17cMCOverlayManagerPci);
#ifdef SKIP_ASM
void cMCOverlayManager::WriteData(char* data, int size)
{
    mSaveInProgress = true;
    mSavedSize += size;
    mpMemCard->WriteData(data, size);
}
#endif

INCLUDE_ASM("main/memcard", WriteFailed__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::WriteFailed()
{
    mSaveInProgress = false;
    mpMemCard->SetWriteFailed();
    SetState(kMCOverlay_SaveFailed);
    callbackWriteFailed();
}
#endif

INCLUDE_ASM("main/memcard", ReadData__17cMCOverlayManagerPci);
#ifdef SKIP_ASM
void cMCOverlayManager::ReadData(char* data, int size)
{
    mLoadedSize += size;
    mpMemCard->ReadData(data, size);
}
#endif

INCLUDE_ASM("main/memcard", ReadFailed__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::ReadFailed()
{
    mpMemCard->SetReadFailed();
    SetState(kMCOverlay_LoadFailed);
    callbackReadFailed();
}
#endif

INCLUDE_ASM("main/memcard", SettingsWriteStart__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::SettingsWriteStart()
{
    char fileName[0x41];
    char settingsName[0x41];
    char prefix[16];
    mSaveInProgress = true;
    gGameData.takeSoundOptions();
    gGameData.getOptions()->Checksum = 0;
    gGameData.getOptions()->SaveVersion = kOptionsSaveVersion;
    gGameData.getOptions()->Checksum = MEM_checksum(gGameData.getOptions(), sizeof(tGameOptions));
    copySettingsFileName(settingsName, 0x41);
    getProductCode(prefix, 16);
    sprintf(fileName, "%s-%s%04d", prefix, settingsName, 1);
    WriteFile(fileName, reinterpret_cast<char*>(gGameData.getOptions()), sizeof(tGameOptions));
}
#endif

INCLUDE_ASM("main/memcard", ManagerStart__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::ManagerStart()
{
    mCheckAllowed = true;
    mSaved = false;
    mSelectedDevice = 0;
    mpMemCard->CheckDevice(0);
    mCheckCard = true;
    mState = kMCOverlay_Idle;
}
#endif

INCLUDE_ASM("main/memcard", isManagerDone__17cMCOverlayManager);
#ifdef SKIP_ASM
bool cMCOverlayManager::isManagerDone()
{
    return mState == kMCOverlay_Done;
}
#endif

INCLUDE_ASM("main/memcard", isManagerLoaded__17cMCOverlayManager);
#ifdef SKIP_ASM
bool cMCOverlayManager::isManagerLoaded()
{
    return mState == kMCOverlay_LoadDone;
}
#endif

INCLUDE_ASM("main/memcard", isManagerSaved__17cMCOverlayManager);
#ifdef SKIP_ASM
bool cMCOverlayManager::isManagerSaved()
{
    return mSaved;
}
#endif

INCLUDE_ASM("main/memcard", OnHighlightNextDevice__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::OnHighlightNextDevice()
{
    if (mSelectedDevice < mNumDevices - 1) {
        mSelectedDevice++;
    } else if (mWrapItems) {
        mSelectedDevice = 0;
    }
}
#endif

INCLUDE_ASM("main/memcard", OnHighlightPrevDevice__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::OnHighlightPrevDevice()
{
    if (mSelectedDevice > 0) {
        mSelectedDevice--;
    } else if (mWrapItems) {
        mSelectedDevice = mNumDevices - 1;
    }
}
#endif

INCLUDE_ASM("main/memcard", OnHighlightPrevFile__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::OnHighlightPrevFile()
{
    if (mFileCursor > 0) {
        mFileCursor--;
    } else if (mWrapItems) {
        mFileCursor = GetMaxFiles() - 1;
    }
}
#endif

INCLUDE_ASM("main/memcard", OnHighlightNextFile__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::OnHighlightNextFile()
{
    if (mFileCursor < GetMaxFiles() - 1) {
        mFileCursor++;
    } else if (mWrapItems) {
        mFileCursor = 0;
    }
}
#endif

INCLUDE_ASM("main/memcard", drawSaving__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawSaving()
{
    unsigned short message[kMaxMessageLength];
    GetMessage(message, kMaxMessageLength);
    drawMessage(message);
    drawCardWarning();
}
#endif

INCLUDE_ASM("main/memcard", drawSaveDone__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawSaveDone()
{
    drawQuestion(getText(kOVSaveDone), getText(kOVContinue), 0, 1);
}
#endif

INCLUDE_ASM("main/memcard", drawSaveFailed__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawSaveFailed()
{
    unsigned short message[kMaxMessageLength];
    GetMessage(message, kMaxMessageLength);
    drawQuestion(message, getText(kOVContinue), 0, 1);
}
#endif

INCLUDE_ASM("main/memcard", drawSaveTooBig__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawSaveTooBig()
{
    unsigned short message[kMaxMessageLength];
    GetMessage(message, kMaxMessageLength);
    drawQuestion(message, getText(kOVContinue), 0, 1);
}
#endif

INCLUDE_ASM("main/memcard", drawLoading__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawLoading()
{
    unsigned short message[kMaxMessageLength];
    GetMessage(message, kMaxMessageLength);
    drawMessage(message);
    drawCardWarning();
}
#endif

INCLUDE_ASM("main/memcard", drawLoadDone__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawLoadDone()
{
    drawQuestion(getText(kOVLoadDone), getText(kOVContinue), 0, 1);
}
#endif

INCLUDE_ASM("main/memcard", drawLoadFailed__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawLoadFailed()
{
    unsigned short message[kMaxMessageLength];
    GetMessage(message, kMaxMessageLength);
    drawQuestion(message, getText(kOVContinue), 0, 1);
}
#endif

INCLUDE_ASM("main/memcard", drawCheckCards__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawCheckCards()
{
    unsigned short message[kMaxMessageLength];
    GetMessage(message, kMaxMessageLength);
    drawMessage(message);
}
#endif

INCLUDE_ASM("main/memcard", drawCheckCardsWait__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawCheckCardsWait()
{
    unsigned short message[kMaxMessageLength];
    GetMessage(message, kMaxMessageLength);
    drawMessage(message);
}
#endif

INCLUDE_ASM("main/memcard", drawReadingCard__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawReadingCard()
{
    unsigned short message[kMaxMessageLength];
    GetMessage(message, kMaxMessageLength);
    drawMessage(message);
}
#endif

INCLUDE_ASM("main/memcard", drawOverwriteConfirm__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawOverwriteConfirm()
{
    unsigned short message[kMaxMessageLength];
    GetMessage(message, kMaxMessageLength);
    drawQuestion(message, getText(kOVYes), getText(kOVNo), 1);
}
#endif

INCLUDE_ASM("main/memcard", drawNoCardsError__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawNoCardsError()
{
    unsigned short message[kMaxMessageLength];
    GetMessage(message, kMaxMessageLength);
    drawQuestion(message, getText(kOVRetry), getText(kOVCancel), 1);
}
#endif

INCLUDE_ASM("main/memcard", drawCardInvalid__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawCardInvalid()
{
    unsigned short message[kMaxMessageLength];
    GetMessage(message, kMaxMessageLength);
    drawQuestion(message, getText(kOVRetry), getText(kOVCancel), 1);
}
#endif

INCLUDE_ASM("main/memcard", drawNoFreeBlocks__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawNoFreeBlocks()
{
    unsigned short message[kMaxMessageLength];
    GetMessage(message, kMaxMessageLength);
    drawQuestion(message, getText(kOVRetry), getText(kOVCancel), 1);
}
#endif

INCLUDE_ASM("main/memcard", drawFormatConfirm__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawFormatConfirm()
{
    unsigned short message[kMaxMessageLength];
    GetMessage(message, kMaxMessageLength);
    drawQuestion(message, getText(kOVFormat), getText(kOVCancel), 0);
}
#endif

INCLUDE_ASM("main/memcard", drawFormatProgress__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawFormatProgress()
{
    unsigned short message[kMaxMessageLength];
    GetMessage(message, kMaxMessageLength);
    drawMessage(message);
    drawCardWarning();
}
#endif

INCLUDE_ASM("main/memcard", drawFormatFailed__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawFormatFailed()
{
    unsigned short message[kMaxMessageLength];
    GetMessage(message, kMaxMessageLength);
    drawQuestion(message, getText(kOVContinue), 0, 1);
}
#endif

INCLUDE_ASM("main/memcard", drawDeleteConfirm__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawDeleteConfirm()
{
    unsigned short message[kMaxMessageLength];
    GetMessage(message, kMaxMessageLength);
    drawQuestion(message, getText(kOVYes), getText(kOVNo), 1);
}
#endif

INCLUDE_ASM("main/memcard", drawDeleteDoneWait__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawDeleteDoneWait()
{
    unsigned short message[kMaxMessageLength];
    GetMessage(message, kMaxMessageLength);
    drawMessage(message);
    drawCardWarning();
}
#endif

INCLUDE_ASM("main/memcard", drawDeleteProgress__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawDeleteProgress()
{
    unsigned short message[kMaxMessageLength];
    GetMessage(message, kMaxMessageLength);
    drawMessage(message);
    drawCardWarning();
}
#endif

INCLUDE_ASM("main/memcard", drawDeleteDone__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawDeleteDone()
{
    drawQuestion(getText(kOVDeleteDone), getText(kOVContinue), 0, 1);
}
#endif

INCLUDE_ASM("main/memcard", drawDeleteFailed__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawDeleteFailed()
{
    unsigned short message[kMaxMessageLength];
    GetMessage(message, kMaxMessageLength);
    drawQuestion(message, getText(kOVContinue), 0, 1);
}
#endif

INCLUDE_ASM("main/memcard", drawDeviceWait__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawDeviceWait()
{
    drawMessage(getText(kOVQueryingDevices));
}
#endif

INCLUDE_ASM("main/memcard", GetDeviceDisplayString__17cMCOverlayManageriPUsi);
#ifdef SKIP_ASM
void cMCOverlayManager::GetDeviceDisplayString(int device, unsigned short* pString, int size)
{
    if (mDevices[device].bPluggedIn) {
        if (!mDevices[device].bValid) {
            copyText(pString, getText(kOVInvalidCard));
        } else if (!mDevices[device].bFormatted) {
            copyText(pString, getText(kOVMCNotFormatted));
        } else if (mDevices[device].bCorrectEncoding) {
            if (textLength(mDevices[device].szName) == 0) {
                usprintf(pString, "%s %d %s", getText(kOVMemDevice), mDevices[device].iFreeSpace, getText(kOVMCFree));
            } else {
                usprintf(pString, "%s %d %s", mDevices[device].szName, mDevices[device].iFreeSpace, getText(kOVMCFree));
            }
        }
    } else {
        copyText(pString, getText(kOVInvalidCard));
    }
}
#endif

// Empty; nothing calls it.
void func_001D2F50()
{
}

// Empty; nothing calls it.
void func_001D2F58()
{
}

INCLUDE_ASM("main/memcard", getProductCode__FPci);
#ifdef SKIP_ASM
void getProductCode(char* dest, int size)
{
    __builtin_strcpy(dest, "BASLUS-20326");
}
#endif

// Empty; nothing calls it.
void func_001D2F98()
{
}

INCLUDE_ASM("main/memcard", copyReplayFileName__FPci);
#ifdef SKIP_ASM
void copyReplayFileName(char* dest, int size)
{
    __builtin_strcpy(dest, "REP");
}
#endif

// Empty; nothing calls it.
void func_001D2FC0()
{
}

INCLUDE_ASM("main/memcard", copySettingsFileName__FPci);
#ifdef SKIP_ASM
void copySettingsFileName(char* dest, int size)
{
    __builtin_strcpy(dest, "SET");
}
#endif

INCLUDE_ASM("main/memcard", GetMessage__17cMCOverlayManagerPUsi);
#ifdef SKIP_ASM
// Writes the current state's message; pString holds iNumberOfChars characters.
void cMCOverlayManager::GetMessage(unsigned short* pString, int iNumberOfChars)
{
    switch (mState) {
    case kMCOverlay_CheckCardsWait:
    case kMCOverlay_CheckCards:
        copyText(pString, getText(kFE_CheckingCard));
        break;
    case kMCOverlay_NoCardsError:
        formatText(pString, getText(kOVNoCardsError), 1);
        break;
    case kMCOverlay_CardInvalid:
        formatText(pString, getText(kOVNoCardsError), 1);
        break;
    case kMCOverlay_FormatConfirm:
        formatText(pString, getText(kOVFormatCard), mpMemCard->GetDevice() + 1);
        break;
    case kMCOverlay_FormatProgress:
        MEM_fill(pString, 0, iNumberOfChars * sizeof(*pString));
        formatText(pString, getText(kOVFormatting), mpMemCard->GetDevice() + 1);
        break;
    case kMCOverlay_FormatFailed:
        if (!mpMemCard->IsAvailable()) {
            if (mpMemCard->IsInvalid()) {
                formatText(pString, getText(kOVFormatFailed), mpMemCard->GetDevice() + 1);
            } else {
                usprintf(pString, "%s\\%s", getText(kOVFormatFailed), getText(kOVPulledOut));
            }
        } else if (mpMemCard->IsDamaged()) {
            usprintf(pString, "%s\\%s", getText(kOVFormatFailed), getText(kOVDeviceDamaged));
        } else {
            copyText(pString, getText(kOVFormatFailed));
        }
        break;
    case kMCOverlay_SaveFailed:
        if (!mpMemCard->IsAvailable() && !mpMemCard->IsInvalid()) {
            usprintf(pString, "%s\\%s", getText(kOVSaveFailed), getText(kOVPulledOut));
        } else {
            copyText(pString, getText(kOVSaveFailed));
        }
        break;
    case kMCOverlay_SaveTooBig:
    case kMCOverlay_NoFreeBlocks:
        formatText(pString, getText(kOVTooBig), mpMemCard->GetDevice() + 1, mpMemCard->SpaceRequired());
        break;
    case kMCOverlay_PreSaveFile:
    case kMCOverlay_PreSaveFileDelete:
    case kMCOverlay_CreateFile:
    case kMCOverlay_SaveFile:
    case kMCOverlay_SaveProgress:
    case kMCOverlay_SaveClosing:
        formatText(pString, getText(kOvSaveSaving), mActiveTitleString);
        break;
    case kMCOverlay_LoadFailed:
        if (!mpMemCard->IsAvailable()) {
            usprintf(pString, "%s\\%s", getText(kOVLoadFailed), getText(kOVPulledOut));
        } else {
            copyText(pString, getText(kOVLoadFailed));
        }
        break;
    case kMCOverlay_LoadStart:
    case kMCOverlay_LoadProgress:
    case kMCOverlay_LoadClosing:
    case kMCOverlay_LoadDoneWait:
        MEM_fill(pString, 0, iNumberOfChars * sizeof(*pString));
        formatText(pString, getText(kOVMCLoading), mActiveTitleString);
        break;
    case kMCOverlay_ReadingCard:
        if (mpMemCard->IsRemovable()) {
            formatText(pString, getText(kOVReadingCard), mpMemCard->GetDevice() + 1);
        } else {
            copyText(pString, getText(kOVReadingHardDrive));
        }
        break;
    case kMCOverlay_OverwriteConfirm:
        formatText(pString, getText(kOVOverWriteFile), mActiveTitleString);
        break;
    case kMCOverlay_DeleteConfirm:
        formatText(pString, getText(kOVDeleteFile), mActiveTitleString);
        break;
    case kMCOverlay_DeleteProgress:
    case kMCOverlay_DeleteDoneWait:
        MEM_fill(pString, 0, iNumberOfChars * sizeof(*pString));
        formatText(pString, getText(kOVDeleting), mActiveTitleString);
        break;
    case kMCOverlay_DeleteFailed:
        if (!mpMemCard->IsAvailable()) {
            usprintf(pString, "%s\\%s", getText(kOVDeleteFailed), getText(kOVPulledOut));
        } else {
            formatText(pString, getText(kOVDeleteFailed), mpMemCard->GetDevice() + 1);
        }
        break;
    }
}
#endif

INCLUDE_ASM("main/memcard", GatherDeviceInfo__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::GatherDeviceInfo()
{
    mDevices[mCurrCheckDevice].bValid = true;
    mDevices[mCurrCheckDevice].bFormatted = true;
    mDevices[mCurrCheckDevice].bCorrectEncoding = true;
    mDevices[mCurrCheckDevice].bPluggedIn = true;
    MEM_fill(mDevices[mCurrCheckDevice].szName, 0, sizeof(mDevices[mCurrCheckDevice].szName));
    if (mpMemCard->IsInvalid()) {
        mDevices[mCurrCheckDevice].bValid = false;
    } else if (!mpMemCard->IsFormatted()) {
        mDevices[mCurrCheckDevice].bFormatted = false;
    } else if (!mpMemCard->IsEncodingCorrect()) {
        mDevices[mCurrCheckDevice].bCorrectEncoding = false;
    } else {
        mDevices[mCurrCheckDevice].iFreeSpace = mpMemCard->GetFreeSpace();
        mpMemCard->GetDeviceName(mCurrCheckDevice, mDevices[mCurrCheckDevice].szName, kDeviceNameSize);
    }
}
#endif

INCLUDE_ASM("main/memcard", isSaveInProgress__17cMCOverlayManager);
#ifdef SKIP_ASM
bool cMCOverlayManager::isSaveInProgress()
{
    return static_cast<int>(mSaveInProgress) != 0;
}
#endif

INCLUDE_ASM("main/memcard", _GLOBAL_$I$_17cMCOverlayManager$mSaveInProgress);

INCLUDE_ASM("main/memcard", onCancel__17cMCOverlayManager);

INCLUDE_ASM("main/memcard", onAccept__17cMCOverlayManager);

INCLUDE_ASM("main/memcard", onDeviceSelected__17cMCOverlayManager);

INCLUDE_ASM("main/memcard", func_001D3A60__17cMCOverlayManager);

INCLUDE_ASM("main/memcard", func_001D3A68__17cMCOverlayManager);

INCLUDE_ASM("main/memcard", updateDeviceDisplay__17cMCOverlayManageri);

INCLUDE_ASM("main/memcard", func_001D3A78__17cMCOverlayManager);

INCLUDE_ASM("main/memcard", func_001D3A80__17cMCOverlayManager);

INCLUDE_ASM("main/memcard", drawCardWarning__17cMCOverlayManager);

INCLUDE_ASM("main/memcard", drawDeviceSelect__17cMCOverlayManager);

INCLUDE_ASM("main/memcard", drawLoadScreen__17cMCOverlayManager);

INCLUDE_ASM("main/memcard", drawSaveScreen__17cMCOverlayManager);

INCLUDE_ASM("main/memcard", drawMessage__17cMCOverlayManagerPCUs);

INCLUDE_ASM("main/memcard", drawQuestion__17cMCOverlayManagerPCUsT1T1i);

INCLUDE_ASM("main/memcard", callbackReadFailed__17cMCOverlayManager);

INCLUDE_ASM("main/memcard", callbackReadEnd__17cMCOverlayManager);

INCLUDE_ASM("main/memcard", callbackReadUpdate__17cMCOverlayManageri);

INCLUDE_ASM("main/memcard", callbackReadStart__17cMCOverlayManager);

INCLUDE_ASM("main/memcard", callbackLoadStart__17cMCOverlayManager);

INCLUDE_ASM("main/memcard", callbackWriteFailed__17cMCOverlayManager);

INCLUDE_ASM("main/memcard", callbackWriteEnd__17cMCOverlayManager);

INCLUDE_ASM("main/memcard", callbackWriteUpdate__17cMCOverlayManageri);

INCLUDE_ASM("main/memcard", callbackWriteStart__17cMCOverlayManager);

INCLUDE_ASM("main/memcard", getInput__17cMCOverlayManager);

INCLUDE_RODATA("main/memcard", _vt$17cMCOverlayManager);

INCLUDE_ASM("main/memcard", __tf17cMCOverlayManager);

INCLUDE_ASM("main/memcard", func_001D3B48__FPv);
// The unit's .data, at the end of the file (doc/data_sections.md).
#include "render/lightman.h"
#include "main/memcard.h"

#ifndef SKIP_ASM
// The C++ build defines it above the functions: the static initialiser is named after it.
bool cMCOverlayManager::mSaveInProgress = false;
#endif
int gNoCardsBackPressed = 0;
int gNoCardsRetryPressed = 0;
int gCardInvalidBackPressed = 0;
int gCardInvalidRetryPressed = 0;
int gFormatConfirmed = 0;
int gSaveFailedPressed = 0;
int gSaveTooBigPressed = 0;
int gNoBlocksBackPressed = 0;
int gNoBlocksRetryPressed = 0;
int gSavePressed = 0;
int gSaveDeletePressed = 0;
int gSaveBackPressed = 0;
int gLoadFailedPressed = 0;
int gLoadPressed = 0;
int gLoadDeletePressed = 0;
int gLoadBackPressed = 0;
int gDeleteConfirmed = 0;
int gDeleteCancelled = 0;
int gDeleteFailedPressed = 0;
int gOverwriteConfirmed = 0;
