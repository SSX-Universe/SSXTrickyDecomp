// 0x001CF040, main/memcard.cpp (w07): matches with the goto into case 1 of the last switch; 99.62% without it.
void cMCOverlayManager::ManagerLoadSaveUpdate()
{
    if (mState == 1) {
        goto draw;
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
    switch (mState) {
    case 0:
        break;
    case 1:
    case 7:
    case 8:
    case 0x12:
    case 0x1C:
    case 0x1F:
    draw:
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
