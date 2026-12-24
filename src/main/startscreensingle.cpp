#include "common.h"
#ifdef SKIP_ASM
#include "ai/motionstates.h"
#include "bx/appman.h"
#include "main/memcard.h"
#include "sound/bxaudio.h"
#include "render/ps2graphicsman.h"
#include "main/startscreensingle.h"
#endif

#ifdef SKIP_ASM
#include "main/gamedata.h"
#include "main/textids.h"
#include "ui/overlayman_callees.h"
#include "ui/overlaydefaults.h"
#include "ui/overlaycolours.h"
#include "stdio.h"
#include "string.h"
#endif

INCLUDE_ASM("main/startscreensingle", gainFocus__18cStartScreenSingle);
#ifdef SKIP_ASM
void cStartScreenSingle::gainFocus()
{
    cStartScreen::gainFocus();
    Unknown3CC4 = kStart_Begin;
    Unknown14C4 = 0;
    Unknown3CB4 = 0;
    Unknown3CB8 = 0;
    Unknown3CBC = 0;
    Unknown3CC0 = 0;
}
#endif

INCLUDE_RODATA("main/startscreensingle", D_003877C0);

INCLUDE_ASM("main/startscreensingle", unknownSlot5__18cStartScreenSingle);
#ifdef SKIP_ASM
void cStartScreenSingle::unknownSlot5()
{
    Unknown3CA8 += Unknown3CAC;
    if (Unknown3CAC < 0.0f) {
        if (Unknown3CA8 < 0.2f) {
            Unknown3CA8 = 0.2f;
            Unknown3CAC = -Unknown3CAC;
        }
    } else {
        if (Unknown3CA8 > 1.0f) {
            Unknown3CA8 = 1.0f;
            Unknown3CAC = -Unknown3CAC;
        }
    }
    if (Unknown44) {
        return;
    }
    MemCard->Update();
    if (MemCard->CardChanged()) {
        Unknown14C8 = 1;
        MemCard->ClearCardChanged();
    }
    int buttons = getPressed();
    if (Unknown14B8 > 0) {
        Unknown14B8--;
    }
    if (Unknown14C4 > 0) {
        Unknown14C4--;
    }
    if (Unknown3CC4 == kStart_LoadSettings && (!MemCard->IsBusy() || Unknown14C8)) {
        MemCard->SetReadFailed();
    }
    if (!MemCard->IsBusy()) {
        if (Unknown14C8) {
            Unknown14C8 = 0;
            setState(kStart_CheckCard);
            return;
        }
        if (Unknown3CC4 == kStart_FindReplays && Unknown14B8 > 0) {
            MemCard->CheckDevice(0);
            return;
        }
        if (Unknown3CC4 != kStart_CheckCard && Unknown3CC4 != kStart_NoSettingsSpace &&
            Unknown3CC4 != kStart_NoReplaySpace && Unknown3CC4 != kStart_SettingsCorrupt &&
            Unknown3CC4 != kStart_CheckFreeEntries && Unknown3CC4 != kStart_ReplayCorrupt &&
            Unknown3CC4 != kStart_Formatting && Unknown3CC4 != kStart_FormatComplete &&
            Unknown3CC4 != kStart_FormatFailed && MemCard->DidErrorOccur()) {
            if (!MemCard->IsAvailable()) {
                if (MemCard->IsInvalid()) {
                    if (Unknown3CC4 != kStart_InvalidCard) {
                        setState(kStart_InvalidCard);
                        return;
                    }
                } else if (Unknown3CC4 != kStart_NoCard) {
                    setState(kStart_NoCard);
                    return;
                }
            } else if (MemCard->IsDamaged()) {
                setState(kStart_DamagedCard);
            } else if (!MemCard->IsFormatted()) {
                if (Unknown3CC4 != kStart_NotFormatted) {
                    setState(kStart_NotFormatted);
                    return;
                }
            } else if (!MemCard->IsEncodingCorrect()) {
                if (Unknown3CC4 != kStart_WrongEncoding) {
                    setState(kStart_WrongEncoding);
                    return;
                }
            } else if (Unknown3CC4 != kStart_CardError) {
                setState(kStart_CardError);
                return;
            }
        }
    }
    switch (Unknown3CC4) {
    case kStart_Begin:
        setState(kStart_CheckCard);
        break;
    case kStart_CheckCard:
        if (MemCard->IsBusy()) {
            break;
        }
        if (Unknown14B8 > 0) {
            MemCard->CheckDevice(0);
        } else {
            setState(kStart_CardChecked);
        }
        break;
    case kStart_FindSettings:
        if (MemCard->IsBusy()) {
            break;
        }
        Unknown3CB4 = MemCard->GetNumFiles();
        Unknown3CBC = MemCard->SpaceRequired(0x27D4);
        if (Unknown3CB4 <= 0) {
            Unknown14CC = 0;
            if (MemCard->GetFreeSpace() < Unknown3CBC) {
                Unknown14BC = Unknown3CBC;
                setState(kStart_NoSettingsSpace);
            } else {
                setState(kStart_FindReplays);
            }
        } else if (MemCard->IsFileSlotBroken(0)) {
            Unknown14CC = 0;
            setState(kStart_SettingsCorrupt);
        } else {
            Unknown14CC = 1;
            setState(kStart_OpenSettings);
        }
        break;
    case kStart_OpenSettings:
        if (MemCard->IsReadWaiting() == 1) {
            setState(kStart_LoadSettings);
        }
        break;
    case kStart_LoadSettings:
        if (MemCard->IsReadWaiting() == 1) {
            MemCard->SetReadClose();
            if (Options.Settings.Unknown169C) {
                int checksum = Options.Checksum;
                Options.Checksum = 0;
                if (func_002CE04C(&Options, sizeof(Options)) != checksum) {
                    setState(kStart_SettingsCorrupt);
                    break;
                }
                cGameData* table = &gGameData;
                MEM_copy(&table->Options, &Options, sizeof(Options));
                int mode = Options.Settings.SoundMode;
                if (gpBXAudio->SetMode(static_cast<eSOUNDDEF_MODE>(mode)) == 1) {
                    SSXAUDIO_DeInit();
                    SSXAUDIO_Init(mode);
                }
                table->applyOptions();
                Unknown3CB0 = 1;
                cPS2GraphicsMan* graphics = static_cast<cPS2GraphicsMan*>(cAppMan::TheAppMan->GraphicsMan);
                tRGB scale = graphics->GetRGBScale();
                float low = 0.0f;
                float brightness = Options.Settings.Brightness + 0.5f;
                float high = 2.0f;
                if (brightness < low) {
                    brightness = low;
                } else if (high < brightness) {
                    brightness = high;
                }
                graphics->FilterBrightness = brightness;
                graphics->SetRGBScale(tRGB(scale));
                cAppMan::TheAppMan->GraphicsMan->SetTVDisplayFormat(
                    static_cast<GMDisplayFormat>(Options.Settings.DisplayFormat));
            } else {
                gGameData.Options.Settings.Unknown169C = 0;
            }
            setState(kStart_CloseSettings);
        }
        break;
    case kStart_CloseSettings:
        if (!MemCard->IsBusy()) {
            setState(kStart_SettingsLoaded);
        }
        break;
    case kStart_SettingsLoaded:
        if (Unknown14C4 <= 0) {
            setState(kStart_FindReplays);
        }
        break;
    case kStart_FindReplays: {
        if (MemCard->IsBusy() || Unknown14B8 > 0) {
            break;
        }
        bool broken = false;
        Unknown3CB8 = MemCard->GetNumFiles();
        Unknown3CC0 = MemCard->SpaceRequired(0x80000);
        for (int i = 0; i < Unknown3CB8; i++) {
            if (MemCard->IsFileSlotBroken(i)) {
                broken = true;
            }
        }
        if (broken) {
            Unknown14CC = 0;
            setState(kStart_ReplayCorrupt);
        } else if (Unknown3CB8 < 4) {
            Unknown14C0 = MemCard->GetNumFiles();
            int required = Unknown3CC0;
            if (MemCard->GetFreeSpace() < required) {
                Unknown14BC = required;
                setState(kStart_NoReplaySpace);
            } else {
                setState(kStart_CheckFreeEntries);
            }
        } else {
            setState(kStart_CheckFreeEntries);
        }
        break;
    }
    case kStart_RecheckCard:
        if (!MemCard->IsBusy() && Unknown14B8 <= 0) {
            setState(kStart_CardRechecked);
        }
        break;
    case kStart_CardRechecked:
        setState(kStart_CardChecked);
        break;
    case kStart_NotFormatted:
        if (buttons & (PAD_START | PAD_X)) {
            Unknown14B8 = 0;
        }
        if (Unknown14B8 <= 0) {
            setState(kStart_CheckFreeEntries);
        } else if (!MemCard->IsAvailable()) {
            if (MemCard->IsInvalid()) {
                setState(kStart_InvalidCard);
            } else {
                setState(kStart_NoCard);
            }
        } else if (MemCard->IsDamaged()) {
            setState(kStart_DamagedCard);
        }
        break;
    case kStart_Formatting:
        if (MemCard->IsBusy()) {
            break;
        }
        if (Unknown14B8 <= 0) {
            if (!MemCard->DidFormatFail()) {
                setState(kStart_FormatComplete);
            } else {
                setState(kStart_FormatFailed);
            }
        } else if (MemCard->DidFormatFail()) {
            setState(kStart_FormatFailed);
        }
        break;
    case kStart_FormatFailed:
        if (buttons & (PAD_START | PAD_X)) {
            setState(kStart_Done);
        } else if (buttons & PAD_CIRCLE) {
            setState(kStart_CheckCard);
        }
        break;
    case kStart_FormatComplete:
        if (Unknown14B8 <= 0) {
            setState(kStart_Done);
        }
        break;
    case kStart_WrongEncoding:
        if (buttons & (PAD_START | PAD_X)) {
            setState(kStart_Done);
        } else if (buttons & PAD_CIRCLE) {
            setState(kStart_CheckCard);
        } else if (buttons & PAD_SQUARE) {
            setState(kStart_Formatting);
        }
        break;
    case kStart_NoCard:
    case kStart_InvalidCard:
    case kStart_DamagedCard:
        if (buttons & (PAD_START | PAD_X)) {
            Unknown14B8 = 0;
        }
        if (Unknown14B8 <= 0) {
            setState(kStart_CheckFreeEntries);
        } else if (MemCard->IsAvailable()) {
            setState(kStart_RecheckCard);
        }
        break;
    case kStart_SettingsCorrupt:
    case kStart_NoSettingsSpace:
        if (buttons & (PAD_TRIANGLE | PAD_SELECT)) {
            setState(kStart_RecheckCard);
        } else if (buttons & (PAD_START | PAD_X)) {
            setState(kStart_FindReplays);
        }
        break;
    case kStart_ReplayCorrupt:
    case kStart_NoReplaySpace:
        if (buttons & (PAD_TRIANGLE | PAD_SELECT)) {
            setState(kStart_RecheckCard);
        } else if (buttons & (PAD_START | PAD_X)) {
            setState(kStart_CheckFreeEntries);
        }
        break;
    case kStart_CardError:
        if (buttons & (PAD_TRIANGLE | PAD_SELECT)) {
            setState(kStart_RecheckCard);
        } else if (buttons & (PAD_START | PAD_X)) {
            setState(kStart_CheckFreeEntries);
        }
        break;
    case kStart_CheckFreeEntries:
        if (Unknown3CB4 || Unknown3CB8 || MemCard->GetFreeDirEntries() != 1) {
            setState(kStart_Done);
        }
        break;
    case kStart_Done:
        break;
    }
}
#endif

INCLUDE_ASM("main/startscreensingle", setState__18cStartScreenSinglei);
#ifdef SKIP_ASM
void cStartScreenSingle::setState(int state)
{
    char dir[0x40];
    char type[0x10];
    char settingsProduct[0x10];
    char replayProduct[0x10];

    Unknown3CC4 = state;
    switch (state) {
    case kStart_Begin:
        Unknown14C4 = 0xF;
        break;
    case kStart_CardChecked:
        if (MemCard->IsAvailable()) {
            if (MemCard->IsDamaged()) {
                setState(kStart_DamagedCard);
            } else if (MemCard->IsFormatted()) {
                setState(kStart_FindSettings);
            } else if (!MemCard->IsEncodingCorrect()) {
                setState(kStart_WrongEncoding);
            } else {
                setState(kStart_NotFormatted);
            }
        } else if (MemCard->IsInvalid()) {
            setState(kStart_InvalidCard);
        } else {
            setState(kStart_NoCard);
        }
        break;
    case kStart_FindSettings:
        getProductCode(settingsProduct, 0x10);
        copySettingsFileName(type, 8);
        sprintf(dir, "%s-%s*", settingsProduct, type);
        MemCard->SetDataSize(0x27D4);
        MemCard->GetDir(dir);
        break;
    case kStart_OpenSettings:
        MEM_fill(&Options, 0, sizeof(Options));
        MemCard->StartFileSlotRead(0, reinterpret_cast<char*>(&Options), sizeof(Options));
        break;
    case kStart_SettingsLoaded:
        Unknown14C4 = 0x78;
        break;
    case kStart_FindReplays:
        getProductCode(replayProduct, 0x10);
        copyReplayFileName(type, 8);
        sprintf(dir, "%s-%s*", replayProduct, type);
        MemCard->SetDataSize(0x80000);
        MemCard->GetDir(dir);
        Unknown14B8 = 0x4B;
        break;
    case kStart_CheckCard:
    case kStart_RecheckCard:
        Unknown14B8 = 0x4B;
        Unknown14CC = 0;
        MemCard->CheckDevice(0);
        break;
    case kStart_Formatting:
        Unknown14B8 = 0xB4;
        MemCard->Format();
        Unknown3CA8 = 1.0f;
        Unknown3CAC = 0.01667f;
        break;
    case kStart_FormatComplete:
        Unknown14B8 = 0x78;
        break;
    case kStart_NotFormatted:
    case kStart_WrongEncoding:
    case kStart_NoCard:
    case kStart_InvalidCard:
        Unknown14B8 = 0xB4;
        break;
    case kStart_Done:
        Unknown44 = 1;
        break;
    }
}
#endif

INCLUDE_ASM("main/startscreensingle", unknownSlot6__18cStartScreenSingle);
#ifdef SKIP_ASM
int cStartScreenSingle::unknownSlot6()
{
    cStartScreen::unknownSlot6();
    return 0;
}
#endif

INCLUDE_ASM("main/startscreensingle", unknownSlot7__18cStartScreenSingle);
#ifdef SKIP_ASM
void cStartScreenSingle::unknownSlot7()
{
    cTextBlock* box = &Text;
    unsigned short number[0x100];
    unsigned short text[0x100];
    unsigned short message[0x100];

    box->init();
    box->setFont(&Picture);
    box->HasShadow = 0;
    box->setScale(1.0f, 1.0f);
    switch (Unknown3CC4) {
    case kStart_CheckCard:
        if (Unknown14C4 > 0) {
            break;
        }
    case kStart_Begin:
    case kStart_FindSettings:
    case 4:
    case kStart_OpenSettings:
    case kStart_FindReplays:
    case 10:
    case kStart_RecheckCard:
    case kStart_CardRechecked:
        box->setCentred(true);
        formatText(text, getText(kOVMCCheckingCard), 1);
        drawText(text, 0, 1);
        break;
    case kStart_LoadSettings:
    case kStart_CloseSettings:
    case kStart_SettingsLoaded:
        box->setCentred(true);
        drawText(getText(kOVAutoLoading), 0, 1);
        break;
    case kStart_NotFormatted:
        box->setCentred(true);
        drawText(getText(kOVMCNotFormatted), 0, 1);
        break;
    case kStart_FormatFailed:
        if (MemCard->IsDamaged()) {
            usprintf(text, "%s\\%s", appText(kOVFormatFailed), appText(kOVDeviceDamaged));
        } else if (!MemCard->IsAvailable()) {
            usprintf(text, "%s\\%s", appText(kOVFormatFailed), appText(kOVPulledOut));
        } else {
            copyText(text, appText(kOVFormatFailed));
        }
        drawText(text, kPrompt_ContinueNoSave | kPrompt_RetryCircle, 0);
        break;
    case kStart_FormatComplete:
        drawText(getText(kOVFormatComplete), 0, 1);
        break;
    case kStart_NoCard:
    case kStart_InvalidCard:
    case kStart_DamagedCard:
        box->setCentred(true);
        drawText(getText(kOVMCNotDetected), 0, 1);
        break;
    case kStart_CardError:
        box->setCentred(true);
        usprintf(text, "%s\\%s", getText(kOVMCError), getText(kOVMCWantToStart));
        drawText(text, kPrompt_Continue | kPrompt_Retry, 1);
        break;
    case kStart_SettingsCorrupt:
        box->setCentred(true);
        usprintf(text, "%s\\%s", getText(kOVMCGameCorrupt), getText(kOVMCWantToStart));
        drawText(text, kPrompt_Continue | kPrompt_Retry, 1);
        break;
    case kStart_NoSettingsSpace:
        box->setCentred(true);
        formatText(text, getText(kOVMCNoGameSpace), Unknown14BC);
        usprintf(message, "%s\\%s", text, getText(kOVMCWantToStart));
        drawText(message, kPrompt_Continue | kPrompt_Retry, 1);
        break;
    case kStart_ReplayCorrupt:
        box->setCentred(true);
        usprintf(text, "%s\\%s", appText(kOVMCReplayCorrupt), getText(kOVMCWantToStart));
        drawText(text, kPrompt_Continue | kPrompt_Retry, 1);
        break;
    case kStart_NoReplaySpace:
        box->setCentred(true);
        formatText(text, getText(kOVMCNoReplaySpace), Unknown14BC);
        if (Unknown14C0 == 1) {
            usprintf(message, "%s\\%s\\%s", text, getText(kOVMCThereIsAReplay), getText(kOVMCWantToStart));
        } else {
            formatText(number, getText(kOVMCThereAreReplays), Unknown14C0);
            usprintf(message, "%s\\%s\\%s", text, number, getText(kOVMCWantToStart));
        }
        drawText(message, kPrompt_Continue | kPrompt_Retry, 1);
        break;
    case kStart_CheckFreeEntries:
        if (!Unknown3CB4 && !Unknown3CB8) {
            MemCard->GetFreeDirEntries();
        }
        break;
    case kStart_Done:
        break;
    }
}
#endif

INCLUDE_ASM("main/startscreensingle", _GLOBAL_$I$gainFocus__18cStartScreenSingle);

INCLUDE_RODATA("main/startscreensingle", D_00387950);

INCLUDE_ASM("main/startscreensingle", __tf18cStartScreenSingle);

INCLUDE_ASM("main/startscreensingle", _$_18cStartScreenSingle);
