#include "common.h"
#include "main/memcard.h"
#include "realmem.h"
#include <stdio.h>
#include <string.h>
#include "bx/appman.h"
#include "ui/overlayman_callees.h"
#include "main/gamedata.h"
#include "ai/ai.h"
#include "fe/fe3dstates_title.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "ui/overlaydefaults.h"
#include "realmem.h"
#endif

#ifdef SKIP_ASM
// The locale text with this id.
static inline const unsigned short* getText(int id)
{
    return func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), id);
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
    Unknown21C = 0;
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
        func_001D2FA0(replayName, 8);
        sprintf(mMatch, "%s-%s*", prefix, replayName);
    } else {
        mMaxFiles = 1;
        mpMemCard->SetDataSize(0x27D4);
        getProductCode(prefix, 16);
        func_001D2FC8(settingsName, 8);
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
        func_001D2FA0(replayName, 8);
        sprintf(mMatch, "%s-%s*", prefix, replayName);
    } else {
        mMaxFiles = 1;
        mpMemCard->SetDataSize(0x27D4);
        getProductCode(prefix, 16);
        func_001D2FC8(settingsName, 8);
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
        tAIUnknownRecord* record = &D_00332F28[D_0032DE88];
        strncpy(name, record->Unknown10, 4);
        name[4] = 0;
        func_0017CC80(title, getText(0x1CC));
        func_0017CE38(fullTitle, title, file + 1, name);
    } else {
        func_0017CC80(fullTitle, getText(0x1CB));
    }
    mpMemCard->SetTitleString(fullTitle);
    func_0017CC80(mActiveTitleString, fullTitle);
}
#endif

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
        mpMemCard->CheckDevice(Unknown21C);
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
            func_001D2FA0(fileType, 8);
            sprintf(mFileName, "%s-%s%04d", productCode, fileType, mFileCursor + 1);
            mpMemCard->SetFileSlotInfo("data/icon/replay", 0);
        } else {
            char productCode[16];
            char fileType[8];
            getProductCode(productCode, 16);
            func_001D2FC8(fileType, 8);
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
        func_001D3AF8();
        break;
    case 29:
        mFlash = 1.0f;
        mFlashStep = 0.01667f;
        mDisplayWaitTicks = 120;
        mpMemCard->GetTitleString(mFileCursor, mActiveTitleString);
        mLoadedSize = 131;
        mProgress = 0.0f;
        func_001D3AD8();
        break;
    case 30:
        mDisplayWaitTicks = 120;
        func_001D3AD0();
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
        func_001D3A58();
        SetAction(0);
        SetState(2);
    }
}
#endif

INCLUDE_ASM("main/memcard", ManagerLoadSaveUpdate__17cMCOverlayManager);
#ifdef SKIP_ASM
// 99.6%, see doc/problematic_functions.md
// Runs the current state: updates the device, notes what the selected slot can be used for, checks the card again when
// the wait is over, then calls the state's update and draws it (func_001D3A80 and func_001D3A78 are the screen's own).
void cMCOverlayManager::ManagerLoadSaveUpdate()
{
    if (mState != 1) {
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
                mpMemCard->CheckDevice(Unknown21C);
                mCheckCard = true;
            }
        }
        switch (mState) {
        case 2:
            func_001CF8D0();
            break;
        case 3:
            UpdateCheckCards();
            break;
        case 4:
            func_001CFAA8();
            break;
        case 5:
            func_001CFCF8();
            break;
        case 6:
            UpdateReadingCard();
            break;
        case 0xA:
            func_001D0150();
            break;
        case 0xB:
            UpdateFormatProgress();
            break;
        case 0xC:
            func_001D02E8();
            break;
        case 0x13:
            func_001D05F8();
            break;
        case 0x14:
            func_001D0358();
            break;
        case 0x15:
            func_001D0420();
            break;
        case 0x16:
            func_001D04D8();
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
            func_001D0A38();
            break;
        case 0x12:
            func_001D0F20();
            break;
        case 0x20:
            func_001D10B8();
            break;
        case 0x21:
            func_001D11B0();
            break;
        case 0x22:
            func_001D0FF0();
            break;
        case 0x1D:
            func_001D1268();
            break;
        case 0x1E:
            UpdateLoadProgress();
            break;
        case 0x1C:
            func_001D1498();
            break;
        case 0x1F:
            func_001D1720();
            break;
        case 0x17:
            func_001D17C8();
            break;
        case 0x18:
            UpdateDeleteProgress();
            break;
        case 0x19:
            UpdateDeleteDoneWait();
            break;
        case 0x1A:
            func_001D1BC0();
            break;
        case 0x1B:
            func_001D1A10();
            break;
        case 9:
            func_001D1C30();
            break;
        }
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
        // fall through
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

INCLUDE_ASM("main/memcard", func_001CF628__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001CF628()
{
    if (mAction == 0) {
        func_001CF6E8();
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001CF648__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001CF648()
{
    if (mDisplayWaitTicks > 0) {
        func_001D2CF0();
    } else {
        func_001D3A90();
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001CF698__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001CF698()
{
    if (mSave) {
        func_001D3AA0();
    } else {
        func_001D3A98();
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001CF6E8__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001CF6E8()
{
    switch (mState) {
    case 0x2:
        func_001D2648();
        break;
    case 0x3:
        func_001D2600();
        break;
    case 0x7:
        func_001D3AA0();
        break;
    case 0x1C:
        func_001D3A98();
        break;
    case 0x4:
        func_001D2770();
        break;
    case 0x5:
        func_001D2808();
        break;
    case 0xA:
        func_001D2938();
        break;
    case 0xB:
        func_001D29D0();
        break;
    case 0xC:
        func_001D2A28();
        break;
    case 0x14:
        func_001D23B0();
        break;
    case 0x15:
        func_001D2428();
        break;
    case 0x16:
        func_001D28A0();
        break;
    case 0xD:
    case 0xE:
    case 0xF:
    case 0x10:
    case 0x11:
    case 0x12:
        func_001D22C8();
        break;
    case 0x13:
        func_001D2320();
        break;
    case 0x22:
        func_001D2588();
        break;
    case 0x1D:
    case 0x1E:
    case 0x1F:
        func_001D24A0();
        break;
    case 0x20:
        func_001D24A0();
        break;
    case 0x21:
        func_001D24F8();
        break;
    case 0x6:
        func_001D2690();
        break;
    case 0x9:
        func_001D26D8();
        break;
    case 0x17:
        func_001D2AA0();
        break;
    case 0x19:
        func_001D2B38();
        break;
    case 0x18:
        func_001D2B90();
        break;
    case 0x1A:
        func_001D2BE8();
        break;
    case 0x1B:
        func_001D2C78();
        break;
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001CF8D0__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001CF8D0()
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

INCLUDE_ASM("main/memcard", func_001CFAA8__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001CFAA8()
{
    if (!mpMemCard->IsBusy()) {
        if (D_0033EFC0) {
            D_0033EFC0 = 0;
            SetState(1);
        } else if (D_0033EFC4) {
            D_0033EFC4 = 0;
            mpMemCard->CleanUp();
            SetState(2);
        } else {
            CheckForCard(true);
        }
    }
    int keys = func_001D3B00();
    if (keys & 0x20) {
        D_0033EFC0 = 1;
        func_001D3A48();
    } else if (keys & 0x800) {
        D_0033EFC4 = 1;
        func_001D3A50();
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

INCLUDE_ASM("main/memcard", func_001CFCF8__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001CFCF8()
{
    if (!mpMemCard->IsBusy()) {
        if (D_0033EFC8) {
            D_0033EFC8 = 0;
            SetState(1);
        } else if (D_0033EFCC) {
            D_0033EFCC = 0;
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
    int keys = func_001D3B00();
    if (keys & 0x20) {
        func_001D3A48();
        D_0033EFC8 = 1;
    } else if (keys & 0x800) {
        func_001D3A50();
        D_0033EFCC = 1;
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

INCLUDE_ASM("main/memcard", func_001D0150__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D0150()
{
    if (!mCheckCard) {
        if (!mpMemCard->IsAvailable()) {
            SetState(4);
            return;
        }
        if (D_0033EFD0) {
            D_0033EFD0 = 0;
            SetState(0xB);
            return;
        }
    }
    int keys = func_001D3B00();
    if (keys & 0x800) {
        func_001D3A48();
        SetState(7);
    } else if (keys & 0x20) {
        func_001D3A50();
        D_0033EFD0 = 1;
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

INCLUDE_ASM("main/memcard", func_001D02E8__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D02E8()
{
    if (func_001D3B00() & 0x880) {
        func_001D3A50();
        SetState(2);
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001D0358__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D0358()
{
    if (!mpMemCard->IsBusy() && D_0033EFD4) {
        D_0033EFD4 = 0;
        mpMemCard->CleanUp();
        SetState(6);
    } else if (func_001D3B00() & 0x880) {
        func_001D3A50();
        D_0033EFD4 = 1;
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001D0420__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D0420()
{
    if (!mpMemCard->IsBusy()) {
        D_0033EFD8 = 0;
        mpMemCard->CleanUp();
        SetState(7);
    }
    if (func_001D3B00() & 0x880) {
        func_001D3A50();
        D_0033EFD8 = 1;
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001D04D8__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D04D8()
{
    if (!mpMemCard->IsBusy()) {
        if (D_0033EFE0) {
            D_0033EFE0 = 0;
            mpMemCard->CleanUp();
            SetState(2);
        } else if (D_0033EFDC) {
            D_0033EFDC = 0;
            SetState(1);
        } else {
            CheckForCard(false);
        }
    }
    int keys = func_001D3B00();
    if (keys & 0x800) {
        func_001D3A50();
        D_0033EFE0 = 1;
    } else if (keys & 0x20) {
        func_001D3A48();
        D_0033EFDC = 1;
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001D05F8__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D05F8()
{
    int keys = func_001D3B00();
    if (keys & 0x80) {
        func_001D3A50();
        SetState(1);
    } else if (keys & 0x800) {
        func_001D3A50();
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
        func_001D3AE0();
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
        func_001D3AE0();
        SetState(0x14);
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001D0A38__17cMCOverlayManager);
#ifdef SKIP_ASM
// The save slot list's update: leaves it when the card can't be used, then acts on the last button press (save to the
// slot, delete it, go back) and reads the next one.
void cMCOverlayManager::func_001D0A38()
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
        if (D_0033EFE4) {
            D_0033EFE4 = 0;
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
        } else if (D_0033EFE8) {
            D_0033EFE8 = 0;
            if (Unknown18) {
                mpMemCard->GetTitleString(mFileCursor, mActiveTitleString);
                SetState(0x17);
                return;
            }
        } else if (D_0033EFEC) {
            D_0033EFEC = 0;
            SetState(1);
            return;
        }
    }
    int buttons = func_001D3B00();
    if (buttons & 0x20) {
        func_001D3A48();
        D_0033EFEC = 1;
    } else if (buttons & 0x800) {
        func_001D3A50();
        D_0033EFE4 = 1;
    } else if (buttons & 0x40) {
        func_001D3A50();
        D_0033EFE8 = 1;
    } else if (buttons & 0x20001) {
        OnHighlightPrevFile();
    } else if (buttons & 0x40002) {
        OnHighlightNextFile();
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001D0EC8__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D0EC8()
{
    cleanUp();
    mCurrCheckDevice = 0;
    SetState(0);
    SetAction(1);
}
#endif

INCLUDE_ASM("main/memcard", func_001D0F20__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D0F20()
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

INCLUDE_ASM("main/memcard", func_001D0FF0__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D0FF0()
{
    if (!mpMemCard->IsBusy() && D_0033EFF0) {
        D_0033EFF0 = 0;
        mpMemCard->CleanUp();
        SetState(6);
    } else if (func_001D3B00() & 0x880) {
        func_001D3A50();
        D_0033EFF0 = 1;
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001D10B8__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D10B8()
{
    if (mDisplayWaitTicks > 0) {
        if (!mpMemCard->IsBusy()) {
            mpMemCard->CheckDevice(Unknown21C);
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

INCLUDE_ASM("main/memcard", func_001D11B0__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D11B0()
{
    if (mFileType == 0) {
        SetState(1);
    } else {
        int keys = func_001D3B00();
        if (keys & 0x80) {
            func_001D3A50();
            SetState(1);
        } else if (keys & 0x800) {
            func_001D3A50();
            SetState(1);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001D1268__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D1268()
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

INCLUDE_ASM("main/memcard", func_001D1498__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D1498()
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
        if (D_0033EFF4) {
            D_0033EFF4 = 0;
            if (Unknown14) {
                SetState(0x1D);
                return;
            }
        } else if (D_0033EFF8) {
            D_0033EFF8 = 0;
            if (Unknown18) {
                mpMemCard->GetTitleString(mFileCursor, mActiveTitleString);
                SetState(0x17);
                return;
            }
        } else if (D_0033EFFC) {
            D_0033EFFC = 0;
            SetState(1);
        }
    }
    int keys = func_001D3B00();
    if (keys & 0x20) {
        func_001D3A48();
        D_0033EFFC = 1;
    } else if (keys & 0x800) {
        func_001D3A50();
        D_0033EFF4 = 1;
    } else if (keys & 0x40) {
        func_001D3A50();
        D_0033EFF8 = 1;
    } else if (keys & 0x20001) {
        OnHighlightPrevFile();
    } else if (keys & 0x40002) {
        OnHighlightNextFile();
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001D1720__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D1720()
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

INCLUDE_ASM("main/memcard", func_001D17C8__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D17C8()
{
    if (!mpMemCard->IsBusy()) {
        if (!mpMemCard->IsAvailable()) {
            SetState(4);
            return;
        }
        if (mpMemCard->DidErrorOccur()) {
            func_001D3B00();
            SetState(0x1B);
            return;
        }
        if (D_0033F000) {
            D_0033F000 = 0;
            SetState(0x18);
            return;
        }
        if (D_0033F004) {
            D_0033F004 = 0;
            if (mSave) {
                SetState(7);
            } else {
                SetState(0x1C);
            }
        }
    }
    int keys = func_001D3B00();
    if (keys & 0x20) {
        func_001D3A48();
        D_0033F004 = 1;
    } else if (keys & 0x800) {
        func_001D3A50();
        D_0033F000 = 1;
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

INCLUDE_ASM("main/memcard", func_001D1A10__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D1A10()
{
    if (!mpMemCard->IsBusy() && D_0033F008) {
        D_0033F008 = 0;
        SetState(6);
    } else if (func_001D3B00() & 0x880) {
        func_001D3A50();
        D_0033F008 = 1;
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
            mpMemCard->CheckDevice(Unknown21C);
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

INCLUDE_ASM("main/memcard", func_001D1BC0__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D1BC0()
{
    if (func_001D3B00() & 0x880) {
        func_001D3A50();
        SetState(6);
    }
}
#endif

INCLUDE_ASM("main/memcard", func_001D1C30__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D1C30()
{
    if (!mCheckCard) {
        if (!mpMemCard->IsAvailable()) {
            SetState(4);
            return;
        }
        if (mpMemCard->DidErrorOccur()) {
            func_001D3B00();
            SetState(0x14);
            return;
        }
        if (D_0033F00C) {
            D_0033F00C = 0;
            SetState(0xD);
        }
    }
    int keys = func_001D3B00();
    if (keys & 0x20) {
        func_001D3A50();
        SetState(7);
    } else if (keys & 0x800) {
        func_001D3A48();
        D_0033F00C = 1;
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
    func_001D3AE0();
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
    D_0032B390.func_00161928();
    D_0032B390.getOptions()->Unknown27CC = 0;
    D_0032B390.getOptions()->Unknown27D0 = 0x12300003;
    D_0032B390.getOptions()->Unknown27CC = func_002CE04C(D_0032B390.getOptions(), 0x27D4);
    func_001D2FC8(settingsName, 0x41);
    getProductCode(prefix, 16);
    sprintf(fileName, "%s-%s%04d", prefix, settingsName, 1);
    WriteFile(fileName, reinterpret_cast<char*>(D_0032B390.getOptions()), 0x27D4);
}
#endif

INCLUDE_ASM("main/memcard", ManagerStart__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::ManagerStart()
{
    mCheckAllowed = true;
    mSaved = false;
    Unknown21C = 0;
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
    if (Unknown21C < Unknown218 - 1) {
        Unknown21C++;
    } else if (mWrapItems) {
        Unknown21C = 0;
    }
}
#endif

INCLUDE_ASM("main/memcard", OnHighlightPrevDevice__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::OnHighlightPrevDevice()
{
    if (Unknown21C > 0) {
        Unknown21C--;
    } else if (mWrapItems) {
        Unknown21C = Unknown218 - 1;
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

INCLUDE_ASM("main/memcard", func_001D22C8__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D22C8()
{
    unsigned short message[256];
    GetMessage(message, 256);
    func_001D3AA8(message);
    func_001D3A88();
}
#endif

INCLUDE_ASM("main/memcard", func_001D2320__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D2320()
{
    func_001D3AB0(getText(0x1BF), getText(0x155), 0, 1);
}
#endif

INCLUDE_ASM("main/memcard", func_001D23B0__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D23B0()
{
    unsigned short message[256];
    GetMessage(message, 256);
    func_001D3AB0(message, getText(0x155), 0, 1);
}
#endif

INCLUDE_ASM("main/memcard", func_001D2428__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D2428()
{
    unsigned short message[256];
    GetMessage(message, 256);
    func_001D3AB0(message, getText(0x155), 0, 1);
}
#endif

INCLUDE_ASM("main/memcard", func_001D24A0__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D24A0()
{
    unsigned short message[256];
    GetMessage(message, 256);
    func_001D3AA8(message);
    func_001D3A88();
}
#endif

INCLUDE_ASM("main/memcard", func_001D24F8__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D24F8()
{
    func_001D3AB0(getText(0x173), getText(0x155), 0, 1);
}
#endif

INCLUDE_ASM("main/memcard", func_001D2588__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D2588()
{
    unsigned short message[256];
    GetMessage(message, 256);
    func_001D3AB0(message, getText(0x155), 0, 1);
}
#endif

INCLUDE_ASM("main/memcard", func_001D2600__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D2600()
{
    unsigned short message[256];
    GetMessage(message, 256);
    func_001D3AA8(message);
}
#endif

INCLUDE_ASM("main/memcard", func_001D2648__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D2648()
{
    unsigned short message[256];
    GetMessage(message, 256);
    func_001D3AA8(message);
}
#endif

INCLUDE_ASM("main/memcard", func_001D2690__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D2690()
{
    unsigned short message[256];
    GetMessage(message, 256);
    func_001D3AA8(message);
}
#endif

INCLUDE_ASM("main/memcard", func_001D26D8__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D26D8()
{
    unsigned short message[256];
    GetMessage(message, 256);
    func_001D3AB0(message, getText(0x1D6), getText(0x188), 1);
}
#endif

INCLUDE_ASM("main/memcard", func_001D2770__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D2770()
{
    unsigned short message[256];
    GetMessage(message, 256);
    func_001D3AB0(message, getText(0x1BA), getText(0x154), 1);
}
#endif

INCLUDE_ASM("main/memcard", func_001D2808__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D2808()
{
    unsigned short message[256];
    GetMessage(message, 256);
    func_001D3AB0(message, getText(0x1BA), getText(0x154), 1);
}
#endif

INCLUDE_ASM("main/memcard", func_001D28A0__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D28A0()
{
    unsigned short message[256];
    GetMessage(message, 256);
    func_001D3AB0(message, getText(0x1BA), getText(0x154), 1);
}
#endif

INCLUDE_ASM("main/memcard", func_001D2938__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D2938()
{
    unsigned short message[256];
    GetMessage(message, 256);
    func_001D3AB0(message, getText(0x162), getText(0x154), 0);
}
#endif

INCLUDE_ASM("main/memcard", func_001D29D0__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D29D0()
{
    unsigned short message[256];
    GetMessage(message, 256);
    func_001D3AA8(message);
    func_001D3A88();
}
#endif

INCLUDE_ASM("main/memcard", func_001D2A28__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D2A28()
{
    unsigned short message[256];
    GetMessage(message, 256);
    func_001D3AB0(message, getText(0x155), 0, 1);
}
#endif

INCLUDE_ASM("main/memcard", func_001D2AA0__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D2AA0()
{
    unsigned short message[256];
    GetMessage(message, 256);
    func_001D3AB0(message, getText(0x1D6), getText(0x188), 1);
}
#endif

INCLUDE_ASM("main/memcard", func_001D2B38__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D2B38()
{
    unsigned short message[256];
    GetMessage(message, 256);
    func_001D3AA8(message);
    func_001D3A88();
}
#endif

INCLUDE_ASM("main/memcard", func_001D2B90__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D2B90()
{
    unsigned short message[256];
    GetMessage(message, 256);
    func_001D3AA8(message);
    func_001D3A88();
}
#endif

INCLUDE_ASM("main/memcard", func_001D2BE8__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D2BE8()
{
    func_001D3AB0(getText(0x158), getText(0x155), 0, 1);
}
#endif

INCLUDE_ASM("main/memcard", func_001D2C78__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D2C78()
{
    unsigned short message[256];
    GetMessage(message, 256);
    func_001D3AB0(message, getText(0x155), 0, 1);
}
#endif

INCLUDE_ASM("main/memcard", func_001D2CF0__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::func_001D2CF0()
{
    func_001D3AA8(getText(0x1A2));
}
#endif

INCLUDE_ASM("main/memcard", GetDeviceDisplayString__17cMCOverlayManageriPUsi);
#ifdef SKIP_ASM
void cMCOverlayManager::GetDeviceDisplayString(int device, unsigned short* pString, int size)
{
    if (mDevices[device].bPluggedIn) {
        if (!mDevices[device].bValid) {
            func_0017CC80(pString, getText(0x16E));
        } else if (!mDevices[device].bFormatted) {
            func_0017CC80(pString, getText(0x180));
        } else if (mDevices[device].bCorrectEncoding) {
            if (func_0017CC48(mDevices[device].szName) == 0) {
                func_0017CE70(pString, "%s %d %s", getText(0x186), mDevices[device].iFreeSpace, getText(0x17A));
            } else {
                func_0017CE70(pString, "%s %d %s", mDevices[device].szName, mDevices[device].iFreeSpace, getText(0x17A));
            }
        }
    } else {
        func_0017CC80(pString, getText(0x16E));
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

INCLUDE_ASM("main/memcard", func_001D2FA0__FPci);
#ifdef SKIP_ASM
void func_001D2FA0(char* dest, int size)
{
    __builtin_strcpy(dest, "REP");
}
#endif

void func_001D2FC0()
{
}

INCLUDE_ASM("main/memcard", func_001D2FC8__FPci);
#ifdef SKIP_ASM
void func_001D2FC8(char* dest, int size)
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
        func_0017CC80(pString, getText(0x40));
        break;
    case 4:
        func_0017CE38(pString, getText(0x18A), 1);
        break;
    case 5:
        func_0017CE38(pString, getText(0x18A), 1);
        break;
    case 0xA:
        func_0017CE38(pString, getText(0x163), mpMemCard->GetDevice() + 1);
        break;
    case 0xB:
        MEM_fill(pString, 0, iNumberOfChars * 2);
        func_0017CE38(pString, getText(0x168), mpMemCard->GetDevice() + 1);
        break;
    case 0xC:
        if (!mpMemCard->IsAvailable()) {
            if (mpMemCard->IsInvalid()) {
                func_0017CE38(pString, getText(0x166), mpMemCard->GetDevice() + 1);
            } else {
                func_0017CE70(pString, "%s\\%s", getText(0x166), getText(0x19A));
            }
        } else if (mpMemCard->IsDamaged()) {
            func_0017CE70(pString, "%s\\%s", getText(0x166), getText(0xDE3));
        } else {
            func_0017CC80(pString, getText(0x166));
        }
        break;
    case 0x14:
        if (!mpMemCard->IsAvailable() && !mpMemCard->IsInvalid()) {
            func_0017CE70(pString, "%s\\%s", getText(0x1C0), getText(0x19A));
        } else {
            func_0017CC80(pString, getText(0x1C0));
        }
        break;
    case 0x15:
    case 0x16:
        func_0017CE38(pString, getText(0x1CE), mpMemCard->GetDevice() + 1, mpMemCard->SpaceRequired());
        break;
    case 0xD:
    case 0xE:
    case 0xF:
    case 0x10:
    case 0x11:
    case 0x12:
        func_0017CE38(pString, getText(0x1C3), mActiveTitleString);
        break;
    case 0x22:
        if (!mpMemCard->IsAvailable()) {
            func_0017CE70(pString, "%s\\%s", getText(0x174), getText(0x19A));
        } else {
            func_0017CC80(pString, getText(0x174));
        }
        break;
    case 0x1D:
    case 0x1E:
    case 0x1F:
    case 0x20:
        MEM_fill(pString, 0, iNumberOfChars * 2);
        func_0017CE38(pString, getText(0x17C), mActiveTitleString);
        break;
    case 6:
        if (mpMemCard->IsRemovable()) {
            func_0017CE38(pString, getText(0x1A0), mpMemCard->GetDevice() + 1);
        } else {
            func_0017CC80(pString, getText(0x1A1));
        }
        break;
    case 9:
        func_0017CE38(pString, getText(0x194), mActiveTitleString);
        break;
    case 0x17:
        func_0017CE38(pString, getText(0x15A), mActiveTitleString);
        break;
    case 0x18:
    case 0x19:
        MEM_fill(pString, 0, iNumberOfChars * 2);
        func_0017CE38(pString, getText(0x15C), mActiveTitleString);
        break;
    case 0x1B:
        if (!mpMemCard->IsAvailable()) {
            func_0017CE70(pString, "%s\\%s", getText(0x159), getText(0x19A));
        } else {
            func_0017CE38(pString, getText(0x159), mpMemCard->GetDevice() + 1);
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

void cMCOverlayManager::func_001D3A48()
{
}

void cMCOverlayManager::func_001D3A50()
{
}

void cMCOverlayManager::func_001D3A58()
{
}

void cMCOverlayManager::func_001D3A60()
{
}

void cMCOverlayManager::func_001D3A68()
{
}

void cMCOverlayManager::func_001D3A70(int)
{
}

void cMCOverlayManager::func_001D3A78()
{
}

void cMCOverlayManager::func_001D3A80()
{
}

void cMCOverlayManager::func_001D3A88()
{
}

void cMCOverlayManager::func_001D3A90()
{
}

void cMCOverlayManager::func_001D3A98()
{
}

void cMCOverlayManager::func_001D3AA0()
{
}

void cMCOverlayManager::func_001D3AA8(const unsigned short* text)
{
}

void cMCOverlayManager::func_001D3AB0(const unsigned short* title, const unsigned short* text, const unsigned short* other, int flag)
{
}

void cMCOverlayManager::callbackReadFailed()
{
}

INCLUDE_ASM("main/memcard", callbackReadEnd__17cMCOverlayManager);
#ifdef SKIP_ASM
int cMCOverlayManager::callbackReadEnd()
{
    return 0;
}
#endif

INCLUDE_ASM("main/memcard", callbackReadUpdate__17cMCOverlayManageri);
#ifdef SKIP_ASM
int cMCOverlayManager::callbackReadUpdate(int remaining)
{
    return 0;
}
#endif

void cMCOverlayManager::func_001D3AD0()
{
}

void cMCOverlayManager::func_001D3AD8()
{
}

void cMCOverlayManager::func_001D3AE0()
{
}

void cMCOverlayManager::callbackWriteEnd()
{
}

INCLUDE_ASM("main/memcard", callbackWriteUpdate__17cMCOverlayManageri);
#ifdef SKIP_ASM
int cMCOverlayManager::callbackWriteUpdate(int remaining)
{
    return 0;
}
#endif

void cMCOverlayManager::func_001D3AF8()
{
}

INCLUDE_ASM("main/memcard", func_001D3B00__17cMCOverlayManager);
#ifdef SKIP_ASM
int cMCOverlayManager::func_001D3B00()
{
    return 0;
}
#endif

INCLUDE_RODATA("main/memcard", _vt$17cMCOverlayManager);

INCLUDE_ASM("main/memcard", __tf17cMCOverlayManager);

INCLUDE_ASM("main/memcard", func_001D3B48__FPv);
#ifdef SKIP_ASM
// The same code as operator delete, once more.
void func_001D3B48(void* block)
{
    int offset = reinterpret_cast<int>(block) - D_00345E48.Start;
    int inPool = 0;
    if (offset > 0) {
        inPool = offset < D_00345E48.Size;
    }
    if (inPool) {
        func_0023D420(&D_00345E48, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

// The unit's .data, at the end of the file (doc/data_sections.md).
#include "render/lightman.h"
#include "main/memcard.h"

cLightMan* cLightMan::TheLightMan = 0;
#ifndef SKIP_ASM
// The C++ build defines it above the functions: the static initialiser is named after it.
bool cMCOverlayManager::mSaveInProgress = false;
#endif
int D_0033EFC0 = 0;
int D_0033EFC4 = 0;
int D_0033EFC8 = 0;
int D_0033EFCC = 0;
int D_0033EFD0 = 0;
int D_0033EFD4 = 0;
int D_0033EFD8 = 0;
int D_0033EFDC = 0;
int D_0033EFE0 = 0;
int D_0033EFE4 = 0;
int D_0033EFE8 = 0;
int D_0033EFEC = 0;
int D_0033EFF0 = 0;
int D_0033EFF4 = 0;
int D_0033EFF8 = 0;
int D_0033EFFC = 0;
int D_0033F000 = 0;
int D_0033F004 = 0;
int D_0033F008 = 0;
int D_0033F00C = 0;
