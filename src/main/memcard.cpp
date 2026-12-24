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
    return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), id);
}

bool cMCOverlayManager::mSaveInProgress = false;
#endif

INCLUDE_ASM("main/memcard", __17cMCOverlayManager);
#ifdef SKIP_ASM
cMCOverlayManager::cMCOverlayManager()
{
    mFileType = 1;
    mSave = false;
    SetAction(1);
    mState = 0;
    mFileCursor = 0;
    mProgress = 0;
    mStackDepth = 0;
    mDisplayWaitTicks = 0;
    mDelete = false;
    Unknown10 = 0;
    Unknown14 = 0;
    Unknown18 = 0;
    Unknown1C = 0;
    mSize = 0;
    mLoadedSize = 0;
    mSavedSize = 0;
    mSaved = false;
    mMaxFiles = 0;
    mWrapItems = 0;
    mFlash = 1.0f;
    mFlashStep = 0.01667f;
    Unknown218 = -1;
    MEM_fill(mDevices, 0, sizeof(mDevices));
    mSelectedDevice = 0;
    mCurrCheckDevice = 0;
    MEM_fill(mActiveTitleString, 0, 0x42);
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
    SetAction(1);
    mSave = false;
    if (mFileType == 0) {
        mMaxFiles = 4;
        mpMemCard->SetDataSize(0x80000);
        getProductCode(prefix, 16);
        copyReplayFileName(replayName, 8);
        sprintf(mMatch, "%s-%s*", prefix, replayName);
    } else {
        mMaxFiles = 1;
        mpMemCard->SetDataSize(0x27D4);
        getProductCode(prefix, 16);
        copySettingsFileName(settingsName, 8);
        sprintf(mMatch, "%s-%s*", prefix, settingsName);
    }
}
#endif

INCLUDE_ASM("main/memcard", readFile__17cMCOverlayManageriPci);
#ifdef SKIP_ASM
void cMCOverlayManager::readFile(int file, char* data, int size)
{
    mpMemCard->StartFileSlotRead(file, data, size);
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
    SetAction(1);
    mSave = true;
    if (mFileType == 0) {
        mMaxFiles = 4;
        mpMemCard->SetDataSize(0x80000);
        getProductCode(prefix, 16);
        copyReplayFileName(replayName, 8);
        sprintf(mMatch, "%s-%s*", prefix, replayName);
    } else {
        mMaxFiles = 1;
        mpMemCard->SetDataSize(0x27D4);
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
    if (mFileType == 0) {
        tVenueRecord* record = &gVenueRecords[gGameData.Roster.Course];
        strncpy(name, record->Unknown10, 4);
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
    case 1:
        mpMemCard->CleanUp();
        mSaveInProgress = false;
        SetAction(1);
        break;
    case 2:
        mFileCursor = 0;
        mDisplayWaitTicks = 180;
        mFlash = 1.0f;
        mFlashStep = 0.01667f;
        break;
    case 3:
        mFileCursor = 0;
        mpMemCard->CheckDevice(mSelectedDevice);
        mCheckCard = true;
        break;
    case 6:
        mFileCursor = 0;
        mDelete = false;
        mDisplayWaitTicks = 90;
        mFlash = 1.0f;
        mFlashStep = 0.01667f;
        mpMemCard->GetDir(mMatch);
        break;
    case 11:
        mSaveInProgress = true;
        mpMemCard->Format();
        mFlash = 1.0f;
        mFlashStep = 0.01667f;
        mDisplayWaitTicks = 120;
        break;
    case 13:
        mSaveInProgress = true;
        setTitleString(mFileCursor);
        mProgress = 0.0f;
        mSavedSize = 0;
        break;
    case 14:
        mSaveInProgress = true;
        mpMemCard->DeleteFileSlot(mFileCursor);
        break;
    case 15:
        if (mFileType == 0) {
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
    case 17:
        if (mFileType == 1) {
            mDisplayWaitTicks = 60;
        } else {
            mDisplayWaitTicks = 120;
        }
        callbackWriteStart();
        break;
    case 29:
        mFlash = 1.0f;
        mFlashStep = 0.01667f;
        mDisplayWaitTicks = 120;
        mpMemCard->GetTitleString(mFileCursor, mActiveTitleString);
        mLoadedSize = 131;
        mProgress = 0.0f;
        callbackLoadStart();
        break;
    case 30:
        mDisplayWaitTicks = 120;
        callbackReadStart();
        break;
    case 24:
        mDisplayWaitTicks = 120;
        mSaveInProgress = true;
        mpMemCard->DeleteFileSlot(mFileCursor);
        break;
    case 19:
        mSaveInProgress = false;
        mSaved = true;
        break;
    case 9:
    case 10:
    case 23:
        mFlash = 1.0f;
        mFlashStep = 0.01667f;
        break;
    case 12:
    case 20:
        mSaveInProgress = false;
        break;
    case 31:
        mDisplayWaitTicks = 120;
        break;
    case 33:
    case 34:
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
    case 0:
        break;
    case 1:
        mFlash = 1.0f;
        mFlashStep = 0.01667f;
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
    mFlashStep = 0.01667f;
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
    case 0:
        ManagerLoadSaveUpdate();
        break;
    case 1:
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
        SetAction(0);
        SetState(2);
    }
}
#endif

INCLUDE_ASM("main/memcard", ManagerLoadSaveUpdate__17cMCOverlayManager);
#ifdef SKIP_ASM
// Runs the current state: updates the device, notes what the selected slot can be used for, checks the card again when
// the wait is over, then calls the state's update and draws it (func_001D3A80 and func_001D3A78 are the screen's own).
void cMCOverlayManager::ManagerLoadSaveUpdate()
{
    if (mState == 1) {
        func_001D3A80();
        func_001D3A78();
        return;
    }
    Unknown10 = 0;
    Unknown14 = 0;
    Unknown18 = 0;
    Unknown1C = 0;
    if (mpMemCard->IsBusy() || (mState != 0x14 && mState != 0x22 && mState != 0x1B && mState != 0xC)) {
        mpMemCard->Update();
        if (mState == 7 || mState == 0x1C) {
            Unknown1C = 1;
            Unknown10 = mpMemCard->IsAvailable() && !mpMemCard->IsFileSlotBroken(mFileCursor) &&
                        !mpMemCard->IsFileSlotDisabled(mFileCursor);
            Unknown14 = mpMemCard->IsFormatted() && mpMemCard->IsEncodingCorrect() && !mpMemCard->IsDamaged() &&
                        mpMemCard->HasFileName(mFileCursor) && !mpMemCard->IsFileSlotBroken(mFileCursor) &&
                        !mpMemCard->IsFileSlotDisabled(mFileCursor);
            if (mState == 0x1C) {
                Unknown18 = 0;
            } else {
                Unknown18 = mpMemCard->HasFileName(mFileCursor);
            }
        }
        if (mpMemCard->CardChanged()) {
            mDelete = true;
            mpMemCard->ClearCardChanged();
        }
    }
    if (mCheckCard && !mpMemCard->IsBusy()) {
        mCheckCard = false;
        mCheckDeviceTicks = 5;
    }
    if (mState == 7 || mState == 0x1C || mState == 4 || mState == 0x16 || mState == 0x17 || mState == 9 ||
        mState == 0xA || mState == 0x1B) {
        mCheckDeviceTicks--;
        if (!mCheckCard && mCheckDeviceTicks <= 0) {
            mpMemCard->CheckDevice(mSelectedDevice);
            mCheckCard = true;
        }
    }
    switch (mState) {
    case 2:
        UpdateCheckCardsWait();
        break;
    case 3:
        UpdateCheckCards();
        break;
    case 4:
        UpdateNoCardsError();
        break;
    case 5:
        UpdateCardInvalid();
        break;
    case 6:
        UpdateReadingCard();
        break;
    case 0xA:
        UpdateFormatConfirm();
        break;
    case 0xB:
        UpdateFormatProgress();
        break;
    case 0xC:
        UpdateFormatFailed();
        break;
    case 0x13:
        UpdateSaveDone();
        break;
    case 0x14:
        UpdateSaveFailed();
        break;
    case 0x15:
        UpdateSaveTooBig();
        break;
    case 0x16:
        UpdateNoFreeBlocks();
        break;
    case 0xD:
        UpdatePreSaveFile();
        break;
    case 0xE:
        UpdatePreSaveFileDelete();
        break;
    case 0xF:
        UpdateCreateFile();
        break;
    case 0x10:
        UpdateSaveFile();
        break;
    case 0x11:
        UpdateSaveProgress();
        break;
    case 7:
        UpdateSave();
        break;
    case 0x12:
        UpdateSaveClosing();
        break;
    case 0x20:
        UpdateLoadDoneWait();
        break;
    case 0x21:
        UpdateLoadDone();
        break;
    case 0x22:
        UpdateLoadFailed();
        break;
    case 0x1D:
        UpdateLoadStart();
        break;
    case 0x1E:
        UpdateLoadProgress();
        break;
    case 0x1C:
        UpdateLoad();
        break;
    case 0x1F:
        UpdateLoadClosing();
        break;
    case 0x17:
        UpdateDeleteConfirm();
        break;
    case 0x18:
        UpdateDeleteProgress();
        break;
    case 0x19:
        UpdateDeleteDoneWait();
        break;
    case 0x1A:
        UpdateDeleteDone();
        break;
    case 0x1B:
        UpdateDeleteFailed();
        break;
    case 9:
        UpdateOverwriteConfirm();
        break;
    }
    switch (mState) {
    case 0:
        break;
    case 1:
    case 7:
    case 8:
    case 0x12:
    case 0x1C:
    case 0x1F:
        func_001D3A80();
        func_001D3A78();
        break;
    case 0xB:
    case 0x11:
    case 0x18:
    case 0x1E:
        func_001D3A78();
        break;
    case 2:
    case 3:
    case 6:
        func_001D3A78();
        // fall through
    case 4:
    case 5:
    case 9:
    case 0xA:
    case 0xC:
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x16:
    case 0x17:
    case 0x19:
    case 0x1A:
    case 0x1B:
    case 0x21:
    case 0x22:
        func_001D3A80();
        break;
    }
}
#endif

INCLUDE_ASM("main/memcard", drawManager__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawManager()
{
    if (mAction == 0) {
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
    case 0x2:
        drawCheckCardsWait();
        break;
    case 0x3:
        drawCheckCards();
        break;
    case 0x7:
        drawSaveScreen();
        break;
    case 0x1C:
        drawLoadScreen();
        break;
    case 0x4:
        drawNoCardsError();
        break;
    case 0x5:
        drawCardInvalid();
        break;
    case 0xA:
        drawFormatConfirm();
        break;
    case 0xB:
        drawFormatProgress();
        break;
    case 0xC:
        drawFormatFailed();
        break;
    case 0x14:
        drawSaveFailed();
        break;
    case 0x15:
        drawSaveTooBig();
        break;
    case 0x16:
        drawNoFreeBlocks();
        break;
    case 0xD:
    case 0xE:
    case 0xF:
    case 0x10:
    case 0x11:
    case 0x12:
        drawSaving();
        break;
    case 0x13:
        drawSaveDone();
        break;
    case 0x22:
        drawLoadFailed();
        break;
    case 0x1D:
    case 0x1E:
    case 0x1F:
        drawLoading();
        break;
    case 0x20:
        drawLoading();
        break;
    case 0x21:
        drawLoadDone();
        break;
    case 0x6:
        drawReadingCard();
        break;
    case 0x9:
        drawOverwriteConfirm();
        break;
    case 0x17:
        drawDeleteConfirm();
        break;
    case 0x19:
        drawDeleteDoneWait();
        break;
    case 0x18:
        drawDeleteProgress();
        break;
    case 0x1A:
        drawDeleteDone();
        break;
    case 0x1B:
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
        SetState(3);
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
                SetState(5);
            } else {
                SetState(4);
            }
        } else if (mSave) {
            if (!mpMemCard->IsFormatted() || !mpMemCard->IsEncodingCorrect() || mpMemCard->IsDamaged()) {
                SetState(7);
            } else {
                SetState(6);
            }
        } else {
            if (mpMemCard->IsFormatted() && mpMemCard->IsEncodingCorrect() && !mpMemCard->IsDamaged()) {
                SetState(6);
            } else {
                SetState(0x1C);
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
            SetState(1);
        } else if (gNoCardsRetryPressed) {
            gNoCardsRetryPressed = 0;
            mpMemCard->CleanUp();
            SetState(2);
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
            SetState(5);
        } else if (mState != 4) {
            SetState(4);
        }
    } else if (mpMemCard->IsFormatted() && mpMemCard->IsEncodingCorrect() && !mpMemCard->IsDamaged()) {
        if (proceed) {
            SetState(6);
        }
    } else if (mSave) {
        SetState(7);
    } else {
        SetState(0x1C);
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
            SetState(1);
        } else if (gCardInvalidRetryPressed) {
            gCardInvalidRetryPressed = 0;
            mpMemCard->CleanUp();
            SetState(2);
        } else if (!mpMemCard->IsAvailable()) {
            if (!mpMemCard->IsInvalid()) {
                SetState(4);
            }
        } else if (mpMemCard->IsFormatted() && mpMemCard->IsEncodingCorrect() && !mpMemCard->IsDamaged()) {
            SetState(6);
        } else if (mSave) {
            SetState(7);
        } else {
            SetState(0x1C);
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
            if (mDelete && mpMemCard->IsFormatted() && mpMemCard->IsEncodingCorrect() && !mpMemCard->IsDamaged()) {
                SetState(6);
            } else if (mSave) {
                if (!mpMemCard->IsAvailable() || mpMemCard->IsInvalid()) {
                    SetState(4);
                } else if (mpMemCard->IsFormatted() && mpMemCard->IsEncodingCorrect() && !mpMemCard->IsDamaged() &&
                           mpMemCard->GetNumFiles() == 0 && mpMemCard->SpaceRequired() > mpMemCard->GetFreeSpace()) {
                    SetState(0x16);
                } else {
                    GatherDeviceInfo();
                    SetState(7);
                }
            } else {
                if (!mpMemCard->IsAvailable() || mpMemCard->IsInvalid()) {
                    SetState(4);
                } else {
                    GatherDeviceInfo();
                    SetState(0x1C);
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
            SetState(4);
            return;
        }
        if (gFormatConfirmed) {
            gFormatConfirmed = 0;
            SetState(0xB);
            return;
        }
    }
    int keys = getInput();
    if (keys & PAD_X) {
        onCancel();
        SetState(7);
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
                SetState(0xC);
            } else {
                SetState(0xD);
            }
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateFormatFailed__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateFormatFailed()
{
    if (getInput() & 0x880) {
        onAccept();
        SetState(2);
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
        SetState(6);
    } else if (getInput() & 0x880) {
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
        gSaveTooBigPressed = 0;
        mpMemCard->CleanUp();
        SetState(7);
    }
    if (getInput() & 0x880) {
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
            SetState(2);
        } else if (gNoBlocksBackPressed) {
            gNoBlocksBackPressed = 0;
            SetState(1);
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
        SetState(1);
    } else if (keys & PAD_X) {
        onAccept();
        SetState(1);
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdatePreSaveFile__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdatePreSaveFile()
{
    if (mpMemCard->HasFileName(mFileCursor) || mpMemCard->IsFileSlotBroken(mFileCursor)) {
        SetState(0xE);
    } else {
        SetState(0xF);
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdatePreSaveFileDelete__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdatePreSaveFileDelete()
{
    if (!mpMemCard->IsBusy()) {
        if (mpMemCard->DidErrorOccur()) {
            SetState(0x14);
        } else {
            SetState(0xF);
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
            SetState(0x14);
        } else {
            SetState(0x10);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateSaveFile__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateSaveFile()
{
    mProgress = (float)mSavedSize / (float)mSize;
    SetState(0x11);
}
#endif

INCLUDE_ASM("main/memcard", UpdateSaveProgress__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateSaveProgress()
{
    mProgress = (float)mSavedSize / (float)mSize;
    mDisplayWaitTicks--;
    if (mpMemCard->DidErrorOccur()) {
        SetState(0x14);
        callbackWriteFailed();
    } else if (mpMemCard->IsWriteWaiting() == 1) {
        if (mSavedSize < mSize) {
            if (!callbackWriteUpdate(mSize - mSavedSize)) {
                WriteFailed();
            }
        } else {
            writeClose();
            callbackWriteEnd();
            SetState(0x12);
        }
    } else if (mpMemCard->DidErrorOccur()) {
        callbackWriteFailed();
        SetState(0x14);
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
            SetState(2);
            return;
        }
        if (mpMemCard->IsInvalid()) {
            SetState(5);
            return;
        }
        if (mDelete && mpMemCard->IsFormatted() && mpMemCard->IsEncodingCorrect() && !mpMemCard->IsDamaged()) {
            SetState(6);
            return;
        }
        if (mpMemCard->GetNumFiles() == 0 && mpMemCard->IsFormatted() && mpMemCard->IsEncodingCorrect() &&
            !mpMemCard->IsDamaged() && mpMemCard->SpaceRequired() > mpMemCard->GetFreeSpace()) {
            SetState(0x16);
            return;
        }
        if (gSavePressed) {
            gSavePressed = 0;
            mFlash = 1.0f;
            mFlashStep = 0.01667f;
            if (Unknown10) {
                if (mpMemCard->IsFormatted() && mpMemCard->IsEncodingCorrect() && !mpMemCard->IsDamaged()) {
                    if (!mpMemCard->HasFileName(mFileCursor) &&
                        mpMemCard->SpaceRequired() > mpMemCard->GetFreeSpace()) {
                        SetState(0x15);
                        return;
                    }
                    if (mpMemCard->HasFileName(mFileCursor)) {
                        mpMemCard->GetTitleString(mFileCursor, mActiveTitleString);
                        SetState(9);
                        return;
                    }
                    SetState(0xD);
                } else {
                    SetState(0xA);
                    return;
                }
            }
        } else if (gSaveDeletePressed) {
            gSaveDeletePressed = 0;
            if (Unknown18) {
                mpMemCard->GetTitleString(mFileCursor, mActiveTitleString);
                SetState(0x17);
                return;
            }
        } else if (gSaveBackPressed) {
            gSaveBackPressed = 0;
            SetState(1);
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
    SetState(0);
    SetAction(1);
}
#endif

INCLUDE_ASM("main/memcard", UpdateSaveClosing__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateSaveClosing()
{
    if (!mpMemCard->IsBusy()) {
        if (mDisplayWaitTicks > 0) {
            if (!mpMemCard->IsAvailable()) {
                SetState(4);
            } else {
                mDisplayWaitTicks--;
            }
        } else if (mpMemCard->DidErrorOccur()) {
            SetState(0x14);
        } else {
            SetState(0x13);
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
        SetState(6);
    } else if (getInput() & 0x880) {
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
            SetState(0x22);
            callbackReadFailed();
        } else {
            SetState(0x21);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateLoadDone__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateLoadDone()
{
    if (mFileType == 0) {
        SetState(1);
    } else {
        int keys = getInput();
        if (keys & PAD_START) {
            onAccept();
            SetState(1);
        } else if (keys & PAD_X) {
            onAccept();
            SetState(1);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateLoadStart__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateLoadStart()
{
    if (mpMemCard->DidErrorOccur()) {
        SetState(0x22);
        callbackReadFailed();
    } else {
        SetState(0x1E);
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateLoadProgress__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateLoadProgress()
{
    mProgress = (float)mpMemCard->GetDataSize() / (float)mSize;
    if (mpMemCard->DidErrorOccur()) {
        SetState(0x22);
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
            SetState(0x1F);
        }
    } else if (mpMemCard->DidErrorOccur()) {
        callbackReadFailed();
        SetState(0x22);
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateLoad__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateLoad()
{
    if (!mCheckCard) {
        if (!mpMemCard->IsAvailable()) {
            SetState(2);
            return;
        }
        if (mpMemCard->IsInvalid()) {
            SetState(5);
            return;
        }
        if (mDelete && mpMemCard->IsFormatted() && mpMemCard->IsEncodingCorrect() && !mpMemCard->IsDamaged()) {
            SetState(6);
            return;
        }
        if (gLoadPressed) {
            gLoadPressed = 0;
            if (Unknown14) {
                SetState(0x1D);
                return;
            }
        } else if (gLoadDeletePressed) {
            gLoadDeletePressed = 0;
            if (Unknown18) {
                mpMemCard->GetTitleString(mFileCursor, mActiveTitleString);
                SetState(0x17);
                return;
            }
        } else if (gLoadBackPressed) {
            gLoadBackPressed = 0;
            SetState(1);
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
            SetState(0x22);
            callbackReadFailed();
        } else {
            SetState(0x20);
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
            SetState(4);
            return;
        }
        if (mpMemCard->DidErrorOccur()) {
            getInput();
            SetState(0x1B);
            return;
        }
        if (gDeleteConfirmed) {
            gDeleteConfirmed = 0;
            SetState(0x18);
            return;
        }
        if (gDeleteCancelled) {
            gDeleteCancelled = 0;
            if (mSave) {
                SetState(7);
            } else {
                SetState(0x1C);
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
            SetState(0x1B);
        } else {
            SetState(0x19);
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
        SetState(6);
    } else if (getInput() & 0x880) {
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
                SetState(0x1B);
                return;
            }
            mpMemCard->CheckDevice(mSelectedDevice);
        }
        mDisplayWaitTicks--;
    } else if (!mpMemCard->IsBusy()) {
        if (mpMemCard->DidErrorOccur()) {
            SetState(0x1B);
        } else {
            SetState(0x1A);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateDeleteDone__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateDeleteDone()
{
    if (getInput() & 0x880) {
        onAccept();
        SetState(6);
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateOverwriteConfirm__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateOverwriteConfirm()
{
    if (!mCheckCard) {
        if (!mpMemCard->IsAvailable()) {
            SetState(4);
            return;
        }
        if (mpMemCard->DidErrorOccur()) {
            getInput();
            SetState(0x14);
            return;
        }
        if (gOverwriteConfirmed) {
            gOverwriteConfirmed = 0;
            SetState(0xD);
        }
    }
    int keys = getInput();
    if (keys & PAD_TRIANGLE) {
        onAccept();
        SetState(7);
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
    SetState(0x14);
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
    SetState(0x22);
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
    gGameData.getOptions()->Unknown27D0 = 0x12300003;
    gGameData.getOptions()->Checksum = func_002CE04C(gGameData.getOptions(), 0x27D4);
    copySettingsFileName(settingsName, 0x41);
    getProductCode(prefix, 16);
    sprintf(fileName, "%s-%s%04d", prefix, settingsName, 1);
    WriteFile(fileName, reinterpret_cast<char*>(gGameData.getOptions()), 0x27D4);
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
    mState = 0;
}
#endif

INCLUDE_ASM("main/memcard", isManagerDone__17cMCOverlayManager);
#ifdef SKIP_ASM
bool cMCOverlayManager::isManagerDone()
{
    return mState == 1;
}
#endif

INCLUDE_ASM("main/memcard", isManagerLoaded__17cMCOverlayManager);
#ifdef SKIP_ASM
bool cMCOverlayManager::isManagerLoaded()
{
    return mState == 0x21;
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
    if (mSelectedDevice < Unknown218 - 1) {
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
        mSelectedDevice = Unknown218 - 1;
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
    unsigned short message[256];
    GetMessage(message, 256);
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
    unsigned short message[256];
    GetMessage(message, 256);
    drawQuestion(message, getText(kOVContinue), 0, 1);
}
#endif

INCLUDE_ASM("main/memcard", drawSaveTooBig__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawSaveTooBig()
{
    unsigned short message[256];
    GetMessage(message, 256);
    drawQuestion(message, getText(kOVContinue), 0, 1);
}
#endif

INCLUDE_ASM("main/memcard", drawLoading__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawLoading()
{
    unsigned short message[256];
    GetMessage(message, 256);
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
    unsigned short message[256];
    GetMessage(message, 256);
    drawQuestion(message, getText(kOVContinue), 0, 1);
}
#endif

INCLUDE_ASM("main/memcard", drawCheckCards__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawCheckCards()
{
    unsigned short message[256];
    GetMessage(message, 256);
    drawMessage(message);
}
#endif

INCLUDE_ASM("main/memcard", drawCheckCardsWait__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawCheckCardsWait()
{
    unsigned short message[256];
    GetMessage(message, 256);
    drawMessage(message);
}
#endif

INCLUDE_ASM("main/memcard", drawReadingCard__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawReadingCard()
{
    unsigned short message[256];
    GetMessage(message, 256);
    drawMessage(message);
}
#endif

INCLUDE_ASM("main/memcard", drawOverwriteConfirm__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawOverwriteConfirm()
{
    unsigned short message[256];
    GetMessage(message, 256);
    drawQuestion(message, getText(kOVYes), getText(kOVNo), 1);
}
#endif

INCLUDE_ASM("main/memcard", drawNoCardsError__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawNoCardsError()
{
    unsigned short message[256];
    GetMessage(message, 256);
    drawQuestion(message, getText(kOVRetry), getText(kOVCancel), 1);
}
#endif

INCLUDE_ASM("main/memcard", drawCardInvalid__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawCardInvalid()
{
    unsigned short message[256];
    GetMessage(message, 256);
    drawQuestion(message, getText(kOVRetry), getText(kOVCancel), 1);
}
#endif

INCLUDE_ASM("main/memcard", drawNoFreeBlocks__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawNoFreeBlocks()
{
    unsigned short message[256];
    GetMessage(message, 256);
    drawQuestion(message, getText(kOVRetry), getText(kOVCancel), 1);
}
#endif

INCLUDE_ASM("main/memcard", drawFormatConfirm__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawFormatConfirm()
{
    unsigned short message[256];
    GetMessage(message, 256);
    drawQuestion(message, getText(kOVFormat), getText(kOVCancel), 0);
}
#endif

INCLUDE_ASM("main/memcard", drawFormatProgress__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawFormatProgress()
{
    unsigned short message[256];
    GetMessage(message, 256);
    drawMessage(message);
    drawCardWarning();
}
#endif

INCLUDE_ASM("main/memcard", drawFormatFailed__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawFormatFailed()
{
    unsigned short message[256];
    GetMessage(message, 256);
    drawQuestion(message, getText(kOVContinue), 0, 1);
}
#endif

INCLUDE_ASM("main/memcard", drawDeleteConfirm__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawDeleteConfirm()
{
    unsigned short message[256];
    GetMessage(message, 256);
    drawQuestion(message, getText(kOVYes), getText(kOVNo), 1);
}
#endif

INCLUDE_ASM("main/memcard", drawDeleteDoneWait__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawDeleteDoneWait()
{
    unsigned short message[256];
    GetMessage(message, 256);
    drawMessage(message);
    drawCardWarning();
}
#endif

INCLUDE_ASM("main/memcard", drawDeleteProgress__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::drawDeleteProgress()
{
    unsigned short message[256];
    GetMessage(message, 256);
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
    unsigned short message[256];
    GetMessage(message, 256);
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

void func_001D2F50()
{
}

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
    case 2:
    case 3:
        copyText(pString, getText(kFE_CheckingCard));
        break;
    case 4:
        formatText(pString, getText(kOVNoCardsError), 1);
        break;
    case 5:
        formatText(pString, getText(kOVNoCardsError), 1);
        break;
    case 0xA:
        formatText(pString, getText(kOVFormatCard), mpMemCard->GetDevice() + 1);
        break;
    case 0xB:
        MEM_fill(pString, 0, iNumberOfChars * 2);
        formatText(pString, getText(kOVFormatting), mpMemCard->GetDevice() + 1);
        break;
    case 0xC:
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
    case 0x14:
        if (!mpMemCard->IsAvailable() && !mpMemCard->IsInvalid()) {
            usprintf(pString, "%s\\%s", getText(kOVSaveFailed), getText(kOVPulledOut));
        } else {
            copyText(pString, getText(kOVSaveFailed));
        }
        break;
    case 0x15:
    case 0x16:
        formatText(pString, getText(kOVTooBig), mpMemCard->GetDevice() + 1, mpMemCard->SpaceRequired());
        break;
    case 0xD:
    case 0xE:
    case 0xF:
    case 0x10:
    case 0x11:
    case 0x12:
        formatText(pString, getText(kOvSaveSaving), mActiveTitleString);
        break;
    case 0x22:
        if (!mpMemCard->IsAvailable()) {
            usprintf(pString, "%s\\%s", getText(kOVLoadFailed), getText(kOVPulledOut));
        } else {
            copyText(pString, getText(kOVLoadFailed));
        }
        break;
    case 0x1D:
    case 0x1E:
    case 0x1F:
    case 0x20:
        MEM_fill(pString, 0, iNumberOfChars * 2);
        formatText(pString, getText(kOVMCLoading), mActiveTitleString);
        break;
    case 6:
        if (mpMemCard->IsRemovable()) {
            formatText(pString, getText(kOVReadingCard), mpMemCard->GetDevice() + 1);
        } else {
            copyText(pString, getText(kOVReadingHardDrive));
        }
        break;
    case 9:
        formatText(pString, getText(kOVOverWriteFile), mActiveTitleString);
        break;
    case 0x17:
        formatText(pString, getText(kOVDeleteFile), mActiveTitleString);
        break;
    case 0x18:
    case 0x19:
        MEM_fill(pString, 0, iNumberOfChars * 2);
        formatText(pString, getText(kOVDeleting), mActiveTitleString);
        break;
    case 0x1B:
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
        mpMemCard->GetDeviceName(mCurrCheckDevice, mDevices[mCurrCheckDevice].szName, 0x21);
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
