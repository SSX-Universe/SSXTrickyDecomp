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

// Descriptive names: the buttons that go on without the card's data, and those that look at the card again.
enum { kContinueButtons = PAD_START | PAD_X, kRetryButtons = PAD_TRIANGLE | PAD_SELECT };
#endif

INCLUDE_ASM("main/startscreensingle", gainFocus__18cStartScreenSingle);
#ifdef SKIP_ASM
void cStartScreenSingle::gainFocus()
{
    cStartScreen::gainFocus();
    State = kStart_Begin;
    MessageTimer = 0;
    NumSettingsFiles = 0;
    NumReplayFiles = 0;
    SettingsSpace = 0;
    ReplaySpace = 0;
}
#endif

INCLUDE_RODATA("main/startscreensingle", D_003877C0);

INCLUDE_ASM("main/startscreensingle", update__18cStartScreenSingle);
#ifdef SKIP_ASM
void cStartScreenSingle::update()
{
    // The warning's alpha goes up and down between 0.2 and 1.
    WarningAlpha += WarningAlphaStep;
    if (WarningAlphaStep < 0.0f) {
        if (WarningAlpha < 0.2f) {
            WarningAlpha = 0.2f;
            WarningAlphaStep = -WarningAlphaStep;
        }
    } else {
        if (WarningAlpha > 1.0f) {
            WarningAlpha = 1.0f;
            WarningAlphaStep = -WarningAlphaStep;
        }
    }
    if (IsDone) {
        return;
    }
    MemCard->Update();
    if (MemCard->CardChanged()) {
        HasCardChanged = 1;
        MemCard->ClearCardChanged();
    }
    int buttons = getPressed();
    if (StateTimer > 0) {
        StateTimer--;
    }
    if (MessageTimer > 0) {
        MessageTimer--;
    }
    if (State == kStart_LoadSettings && (!MemCard->IsBusy() || HasCardChanged)) {
        MemCard->SetReadFailed();
    }
    if (!MemCard->IsBusy()) {
        if (HasCardChanged) {
            HasCardChanged = 0;
            setState(kStart_CheckCard);
            return;
        }
        if (State == kStart_FindReplays && StateTimer > 0) {
            MemCard->CheckDevice(0);
            return;
        }
        // An error of the card shows its message, but for the states that deal with it on their own.
        if (State != kStart_CheckCard && State != kStart_NoSettingsSpace &&
            State != kStart_NoReplaySpace && State != kStart_SettingsCorrupt &&
            State != kStart_CheckFreeEntries && State != kStart_ReplayCorrupt &&
            State != kStart_Formatting && State != kStart_FormatComplete &&
            State != kStart_FormatFailed && MemCard->DidErrorOccur()) {
            if (!MemCard->IsAvailable()) {
                if (MemCard->IsInvalid()) {
                    if (State != kStart_InvalidCard) {
                        setState(kStart_InvalidCard);
                        return;
                    }
                } else if (State != kStart_NoCard) {
                    setState(kStart_NoCard);
                    return;
                }
            } else if (MemCard->IsDamaged()) {
                setState(kStart_DamagedCard);
            } else if (!MemCard->IsFormatted()) {
                if (State != kStart_NotFormatted) {
                    setState(kStart_NotFormatted);
                    return;
                }
            } else if (!MemCard->IsEncodingCorrect()) {
                if (State != kStart_WrongEncoding) {
                    setState(kStart_WrongEncoding);
                    return;
                }
            } else if (State != kStart_CardError) {
                setState(kStart_CardError);
                return;
            }
        }
    }
    // What each state waits for, and where it goes on.
    switch (State) {
    case kStart_Begin:
        setState(kStart_CheckCard);
        break;
    case kStart_CheckCard:
        if (MemCard->IsBusy()) {
            break;
        }
        if (StateTimer > 0) {
            MemCard->CheckDevice(0);
        } else {
            setState(kStart_CardChecked);
        }
        break;
    case kStart_FindSettings:
        if (MemCard->IsBusy()) {
            break;
        }
        NumSettingsFiles = MemCard->GetNumFiles();
        SettingsSpace = MemCard->SpaceRequired(sizeof(tGameOptions));
        if (NumSettingsFiles <= 0) {
            HasSettingsFile = 0;
            if (MemCard->GetFreeSpace() < SettingsSpace) {
                SpaceNeeded = SettingsSpace;
                setState(kStart_NoSettingsSpace);
            } else {
                setState(kStart_FindReplays);
            }
        } else if (MemCard->IsFileSlotBroken(0)) {
            HasSettingsFile = 0;
            setState(kStart_SettingsCorrupt);
        } else {
            HasSettingsFile = 1;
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
            if (Options.Settings.AutoLoad) {
                int checksum = Options.Checksum;
                Options.Checksum = 0;
                if (MEM_checksum(&Options, sizeof(Options)) != checksum) {
                    setState(kStart_SettingsCorrupt);
                    break;
                }
                // The settings are good: takes them over, starts the sound again if its mode needs that, and sets the picture.
                cGameData* gameData = &gGameData;
                MEM_copy(&gameData->Options, &Options, sizeof(Options));
                int mode = Options.Settings.SoundMode;
                if (gpBXAudio->SetMode(static_cast<eSOUNDDEF_MODE>(mode)) == keSOUNDMANAGER_SETMODE_RESTART) {
                    SSXAUDIO_DeInit();
                    SSXAUDIO_Init(mode);
                }
                gameData->applyOptions();
                HasLoadedSettings = 1;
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
                gGameData.Options.Settings.AutoLoad = 0;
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
        if (MessageTimer <= 0) {
            setState(kStart_FindReplays);
        }
        break;
    case kStart_FindReplays: {
        if (MemCard->IsBusy() || StateTimer > 0) {
            break;
        }
        bool broken = false;
        NumReplayFiles = MemCard->GetNumFiles();
        ReplaySpace = MemCard->SpaceRequired(kReplayFileSize);
        for (int i = 0; i < NumReplayFiles; i++) {
            if (MemCard->IsFileSlotBroken(i)) {
                broken = true;
            }
        }
        if (broken) {
            HasSettingsFile = 0;
            setState(kStart_ReplayCorrupt);
        } else if (NumReplayFiles < 4) {
            NumReplays = MemCard->GetNumFiles();
            int required = ReplaySpace;
            if (MemCard->GetFreeSpace() < required) {
                SpaceNeeded = required;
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
        if (!MemCard->IsBusy() && StateTimer <= 0) {
            setState(kStart_CardRechecked);
        }
        break;
    case kStart_CardRechecked:
        setState(kStart_CardChecked);
        break;
    case kStart_NotFormatted:
        if (buttons & kContinueButtons) {
            StateTimer = 0;
        }
        if (StateTimer <= 0) {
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
        if (StateTimer <= 0) {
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
        if (buttons & kContinueButtons) {
            setState(kStart_Done);
        } else if (buttons & PAD_CIRCLE) {
            setState(kStart_CheckCard);
        }
        break;
    case kStart_FormatComplete:
        if (StateTimer <= 0) {
            setState(kStart_Done);
        }
        break;
    case kStart_WrongEncoding:
        if (buttons & kContinueButtons) {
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
        if (buttons & kContinueButtons) {
            StateTimer = 0;
        }
        if (StateTimer <= 0) {
            setState(kStart_CheckFreeEntries);
        } else if (MemCard->IsAvailable()) {
            setState(kStart_RecheckCard);
        }
        break;
    case kStart_SettingsCorrupt:
    case kStart_NoSettingsSpace:
        if (buttons & kRetryButtons) {
            setState(kStart_RecheckCard);
        } else if (buttons & kContinueButtons) {
            setState(kStart_FindReplays);
        }
        break;
    case kStart_ReplayCorrupt:
    case kStart_NoReplaySpace:
        if (buttons & kRetryButtons) {
            setState(kStart_RecheckCard);
        } else if (buttons & kContinueButtons) {
            setState(kStart_CheckFreeEntries);
        }
        break;
    case kStart_CardError:
        if (buttons & kRetryButtons) {
            setState(kStart_RecheckCard);
        } else if (buttons & kContinueButtons) {
            setState(kStart_CheckFreeEntries);
        }
        break;
    case kStart_CheckFreeEntries:
        if (NumSettingsFiles || NumReplayFiles || MemCard->GetFreeDirEntries() != 1) {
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
    char pattern[64];
    char type[16];
    char settingsProduct[16];
    char replayProduct[16];

    State = state;
    switch (state) {
    case kStart_Begin:
        MessageTimer = 15;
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
        getProductCode(settingsProduct, 16);
        copySettingsFileName(type, 8);
        sprintf(pattern, "%s-%s*", settingsProduct, type);
        MemCard->SetDataSize(sizeof(tGameOptions));
        MemCard->GetDir(pattern);
        break;
    case kStart_OpenSettings:
        MEM_fill(&Options, 0, sizeof(Options));
        MemCard->StartFileSlotRead(0, reinterpret_cast<char*>(&Options), sizeof(Options));
        break;
    case kStart_SettingsLoaded:
        MessageTimer = 120;
        break;
    case kStart_FindReplays:
        getProductCode(replayProduct, 16);
        copyReplayFileName(type, 8);
        sprintf(pattern, "%s-%s*", replayProduct, type);
        MemCard->SetDataSize(kReplayFileSize);
        MemCard->GetDir(pattern);
        StateTimer = 75;
        break;
    case kStart_CheckCard:
    case kStart_RecheckCard:
        StateTimer = 75;
        HasSettingsFile = 0;
        MemCard->CheckDevice(0);
        break;
    case kStart_Formatting:
        StateTimer = 180;
        MemCard->Format();
        WarningAlpha = 1.0f;
        WarningAlphaStep = kFlashStep;
        break;
    case kStart_FormatComplete:
        StateTimer = 120;
        break;
    case kStart_NotFormatted:
    case kStart_WrongEncoding:
    case kStart_NoCard:
    case kStart_InvalidCard:
        StateTimer = 180;
        break;
    case kStart_Done:
        IsDone = 1;
        break;
    }
}
#endif

INCLUDE_ASM("main/startscreensingle", render__18cStartScreenSingle);
#ifdef SKIP_ASM
int cStartScreenSingle::render()
{
    cStartScreen::render();
    return 0;
}
#endif

INCLUDE_ASM("main/startscreensingle", renderMessage__18cStartScreenSingle);
#ifdef SKIP_ASM
void cStartScreenSingle::renderMessage()
{
    cTextBlock* box = &Text;
    unsigned short number[256];
    unsigned short text[256];
    unsigned short message[256];

    box->init();
    box->setFont(&Font);
    box->HasShadow = 0;
    box->setScale(1.0f, 1.0f);
    switch (State) {
    case kStart_CheckCard:
        if (MessageTimer > 0) {
            break;
        }
        // Otherwise as the states below.
    case kStart_Begin:
    case kStart_FindSettings:
    case 4: // not set by anything
    case kStart_OpenSettings:
    case kStart_FindReplays:
    case 10: // not set by anything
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
        drawText(text, kStartButton_ContinueNoSave | kStartButton_RetryCircle, 0);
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
        drawText(text, kStartButton_Continue | kStartButton_Retry, 1);
        break;
    case kStart_SettingsCorrupt:
        box->setCentred(true);
        usprintf(text, "%s\\%s", getText(kOVMCGameCorrupt), getText(kOVMCWantToStart));
        drawText(text, kStartButton_Continue | kStartButton_Retry, 1);
        break;
    case kStart_NoSettingsSpace:
        box->setCentred(true);
        formatText(text, getText(kOVMCNoGameSpace), SpaceNeeded);
        usprintf(message, "%s\\%s", text, getText(kOVMCWantToStart));
        drawText(message, kStartButton_Continue | kStartButton_Retry, 1);
        break;
    case kStart_ReplayCorrupt:
        box->setCentred(true);
        usprintf(text, "%s\\%s", appText(kOVMCReplayCorrupt), getText(kOVMCWantToStart));
        drawText(text, kStartButton_Continue | kStartButton_Retry, 1);
        break;
    case kStart_NoReplaySpace:
        box->setCentred(true);
        formatText(text, getText(kOVMCNoReplaySpace), SpaceNeeded);
        if (NumReplays == 1) {
            usprintf(message, "%s\\%s\\%s", text, getText(kOVMCThereIsAReplay), getText(kOVMCWantToStart));
        } else {
            formatText(number, getText(kOVMCThereAreReplays), NumReplays);
            usprintf(message, "%s\\%s\\%s", text, number, getText(kOVMCWantToStart));
        }
        drawText(message, kStartButton_Continue | kStartButton_Retry, 1);
        break;
    case kStart_CheckFreeEntries:
        if (!NumSettingsFiles && !NumReplayFiles) {
            MemCard->GetFreeDirEntries(); // the original asks and doesn't use the answer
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
