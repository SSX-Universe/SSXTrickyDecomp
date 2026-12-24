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
    Unknown3CC4 = 0;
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
    if (Unknown3CC4 == 6 && (!MemCard->IsBusy() || Unknown14C8)) {
        MemCard->SetReadFailed();
    }
    if (!MemCard->IsBusy()) {
        if (Unknown14C8) {
            Unknown14C8 = 0;
            setState(1);
            return;
        }
        if (Unknown3CC4 == 9 && Unknown14B8 > 0) {
            MemCard->CheckDevice(0);
            return;
        }
        if (Unknown3CC4 != 1 && Unknown3CC4 != 0x13 && Unknown3CC4 != 0x15 && Unknown3CC4 != 0x12 && Unknown3CC4 != 0x16
            && Unknown3CC4 != 0x14 && Unknown3CC4 != 0xE && Unknown3CC4 != 0xF && Unknown3CC4 != 0x10
            && MemCard->DidErrorOccur()) {
            if (!MemCard->IsAvailable()) {
                if (MemCard->IsInvalid()) {
                    if (Unknown3CC4 != 0x18) {
                        setState(0x18);
                        return;
                    }
                } else if (Unknown3CC4 != 0x17) {
                    setState(0x17);
                    return;
                }
            } else if (MemCard->IsDamaged()) {
                setState(0x19);
            } else if (!MemCard->IsFormatted()) {
                if (Unknown3CC4 != 0xD) {
                    setState(0xD);
                    return;
                }
            } else if (!MemCard->IsEncodingCorrect()) {
                if (Unknown3CC4 != 0x11) {
                    setState(0x11);
                    return;
                }
            } else if (Unknown3CC4 != 0x1A) {
                setState(0x1A);
                return;
            }
        }
    }
    switch (Unknown3CC4) {
    case 0:
        setState(1);
        break;
    case 1:
        if (MemCard->IsBusy()) {
            break;
        }
        if (Unknown14B8 > 0) {
            MemCard->CheckDevice(0);
        } else {
            setState(2);
        }
        break;
    case 3:
        if (MemCard->IsBusy()) {
            break;
        }
        Unknown3CB4 = MemCard->GetNumFiles();
        Unknown3CBC = MemCard->SpaceRequired(0x27D4);
        if (Unknown3CB4 <= 0) {
            Unknown14CC = 0;
            if (MemCard->GetFreeSpace() < Unknown3CBC) {
                Unknown14BC = Unknown3CBC;
                setState(0x13);
            } else {
                setState(9);
            }
        } else if (MemCard->IsFileSlotBroken(0)) {
            Unknown14CC = 0;
            setState(0x12);
        } else {
            Unknown14CC = 1;
            setState(5);
        }
        break;
    case 5:
        if (MemCard->IsReadWaiting() == 1) {
            setState(6);
        }
        break;
    case 6:
        if (MemCard->IsReadWaiting() == 1) {
            MemCard->SetReadClose();
            if (Options.Settings.Unknown169C) {
                int checksum = Options.Checksum;
                Options.Checksum = 0;
                if (func_002CE04C(&Options, sizeof(Options)) != checksum) {
                    setState(0x12);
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
            setState(7);
        }
        break;
    case 7:
        if (!MemCard->IsBusy()) {
            setState(8);
        }
        break;
    case 8:
        if (Unknown14C4 <= 0) {
            setState(9);
        }
        break;
    case 9: {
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
            setState(0x14);
        } else if (Unknown3CB8 < 4) {
            Unknown14C0 = MemCard->GetNumFiles();
            int required = Unknown3CC0;
            if (MemCard->GetFreeSpace() < required) {
                Unknown14BC = required;
                setState(0x15);
            } else {
                setState(0x16);
            }
        } else {
            setState(0x16);
        }
        break;
    }
    case 11:
        if (!MemCard->IsBusy() && Unknown14B8 <= 0) {
            setState(0xC);
        }
        break;
    case 12:
        setState(2);
        break;
    case 13:
        if (buttons & (PAD_START | PAD_X)) {
            Unknown14B8 = 0;
        }
        if (Unknown14B8 <= 0) {
            setState(0x16);
        } else if (!MemCard->IsAvailable()) {
            if (MemCard->IsInvalid()) {
                setState(0x18);
            } else {
                setState(0x17);
            }
        } else if (MemCard->IsDamaged()) {
            setState(0x19);
        }
        break;
    case 14:
        if (MemCard->IsBusy()) {
            break;
        }
        if (Unknown14B8 <= 0) {
            if (!MemCard->DidFormatFail()) {
                setState(0xF);
            } else {
                setState(0x10);
            }
        } else if (MemCard->DidFormatFail()) {
            setState(0x10);
        }
        break;
    case 16:
        if (buttons & (PAD_START | PAD_X)) {
            setState(0x1B);
        } else if (buttons & PAD_CIRCLE) {
            setState(1);
        }
        break;
    case 15:
        if (Unknown14B8 <= 0) {
            setState(0x1B);
        }
        break;
    case 17:
        if (buttons & (PAD_START | PAD_X)) {
            setState(0x1B);
        } else if (buttons & PAD_CIRCLE) {
            setState(1);
        } else if (buttons & PAD_SQUARE) {
            setState(0xE);
        }
        break;
    case 23:
    case 24:
    case 25:
        if (buttons & (PAD_START | PAD_X)) {
            Unknown14B8 = 0;
        }
        if (Unknown14B8 <= 0) {
            setState(0x16);
        } else if (MemCard->IsAvailable()) {
            setState(0xB);
        }
        break;
    case 18:
    case 19:
        if (buttons & (PAD_TRIANGLE | PAD_SELECT)) {
            setState(0xB);
        } else if (buttons & (PAD_START | PAD_X)) {
            setState(9);
        }
        break;
    case 20:
    case 21:
        if (buttons & (PAD_TRIANGLE | PAD_SELECT)) {
            setState(0xB);
        } else if (buttons & (PAD_START | PAD_X)) {
            setState(0x16);
        }
        break;
    case 26:
        if (buttons & (PAD_TRIANGLE | PAD_SELECT)) {
            setState(0xB);
        } else if (buttons & (PAD_START | PAD_X)) {
            setState(0x16);
        }
        break;
    case 22:
        if (Unknown3CB4 || Unknown3CB8 || MemCard->GetFreeDirEntries() != 1) {
            setState(0x1B);
        }
        break;
    case 27:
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
    case 0:
        Unknown14C4 = 0xF;
        break;
    case 2:
        if (MemCard->IsAvailable()) {
            if (MemCard->IsDamaged()) {
                setState(0x19);
            } else if (MemCard->IsFormatted()) {
                setState(3);
            } else if (!MemCard->IsEncodingCorrect()) {
                setState(0x11);
            } else {
                setState(0xD);
            }
        } else if (MemCard->IsInvalid()) {
            setState(0x18);
        } else {
            setState(0x17);
        }
        break;
    case 3:
        getProductCode(settingsProduct, 0x10);
        copySettingsFileName(type, 8);
        sprintf(dir, "%s-%s*", settingsProduct, type);
        MemCard->SetDataSize(0x27D4);
        MemCard->GetDir(dir);
        break;
    case 5:
        MEM_fill(&Options, 0, sizeof(Options));
        MemCard->StartFileSlotRead(0, reinterpret_cast<char*>(&Options), sizeof(Options));
        break;
    case 8:
        Unknown14C4 = 0x78;
        break;
    case 9:
        getProductCode(replayProduct, 0x10);
        copyReplayFileName(type, 8);
        sprintf(dir, "%s-%s*", replayProduct, type);
        MemCard->SetDataSize(0x80000);
        MemCard->GetDir(dir);
        Unknown14B8 = 0x4B;
        break;
    case 1:
    case 11:
        Unknown14B8 = 0x4B;
        Unknown14CC = 0;
        MemCard->CheckDevice(0);
        break;
    case 14:
        Unknown14B8 = 0xB4;
        MemCard->Format();
        Unknown3CA8 = 1.0f;
        Unknown3CAC = 0.01667f;
        break;
    case 15:
        Unknown14B8 = 0x78;
        break;
    case 13:
    case 17:
    case 23:
    case 24:
        Unknown14B8 = 0xB4;
        break;
    case 27:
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
    case 1:
        if (Unknown14C4 > 0) {
            break;
        }
    case 0:
    case 3:
    case 4:
    case 5:
    case 9:
    case 10:
    case 11:
    case 12:
        box->setCentred(true);
        formatText(text, getText(kOVMCCheckingCard), 1);
        drawText(text, 0, 1);
        break;
    case 6:
    case 7:
    case 8:
        box->setCentred(true);
        drawText(getText(kOVAutoLoading), 0, 1);
        break;
    case 13:
        box->setCentred(true);
        drawText(getText(kOVMCNotFormatted), 0, 1);
        break;
    case 16:
        if (MemCard->IsDamaged()) {
            usprintf(text, "%s\\%s", appText(kOVFormatFailed), appText(kOVDeviceDamaged));
        } else if (!MemCard->IsAvailable()) {
            usprintf(text, "%s\\%s", appText(kOVFormatFailed), appText(kOVPulledOut));
        } else {
            copyText(text, appText(kOVFormatFailed));
        }
        drawText(text, 0x22, 0);
        break;
    case 15:
        drawText(getText(kOVFormatComplete), 0, 1);
        break;
    case 23:
    case 24:
    case 25:
        box->setCentred(true);
        drawText(getText(kOVMCNotDetected), 0, 1);
        break;
    case 26:
        box->setCentred(true);
        usprintf(text, "%s\\%s", getText(kOVMCError), getText(kOVMCWantToStart));
        drawText(text, 5, 1);
        break;
    case 18:
        box->setCentred(true);
        usprintf(text, "%s\\%s", getText(kOVMCGameCorrupt), getText(kOVMCWantToStart));
        drawText(text, 5, 1);
        break;
    case 19:
        box->setCentred(true);
        formatText(text, getText(kOVMCNoGameSpace), Unknown14BC);
        usprintf(message, "%s\\%s", text, getText(kOVMCWantToStart));
        drawText(message, 5, 1);
        break;
    case 20:
        box->setCentred(true);
        usprintf(text, "%s\\%s", appText(kOVMCReplayCorrupt), getText(kOVMCWantToStart));
        drawText(text, 5, 1);
        break;
    case 21:
        box->setCentred(true);
        formatText(text, getText(kOVMCNoReplaySpace), Unknown14BC);
        if (Unknown14C0 == 1) {
            usprintf(message, "%s\\%s\\%s", text, getText(kOVMCThereIsAReplay), getText(kOVMCWantToStart));
        } else {
            formatText(number, getText(kOVMCThereAreReplays), Unknown14C0);
            usprintf(message, "%s\\%s\\%s", text, number, getText(kOVMCWantToStart));
        }
        drawText(message, 5, 1);
        break;
    case 22:
        if (!Unknown3CB4 && !Unknown3CB8) {
            MemCard->GetFreeDirEntries();
        }
        break;
    case 27:
        break;
    }
}
#endif

INCLUDE_ASM("main/startscreensingle", _GLOBAL_$I$gainFocus__18cStartScreenSingle);

INCLUDE_RODATA("main/startscreensingle", D_00387950);

INCLUDE_ASM("main/startscreensingle", __tf18cStartScreenSingle);

INCLUDE_ASM("main/startscreensingle", _$_18cStartScreenSingle);
