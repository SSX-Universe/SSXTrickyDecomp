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
#include "ui/overlayman_callees.h"
#include "ui/overlaydefaults.h"
#include "ui/overlaycolours.h"
#include "stdio.h"
#include "string.h"
#endif

INCLUDE_ASM("_Unknown/tu_001845A0", gainFocus__18cStartScreenSingle);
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

INCLUDE_RODATA("_Unknown/tu_001845A0", D_003877C0);

INCLUDE_ASM("_Unknown/tu_001845A0", unknownSlot5__18cStartScreenSingle);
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
    Unknown04->Update();
    if (Unknown04->CardChanged()) {
        Unknown14C8 = 1;
        Unknown04->ClearCardChanged();
    }
    int buttons = getPressed();
    if (Unknown14B8 > 0) {
        Unknown14B8--;
    }
    if (Unknown14C4 > 0) {
        Unknown14C4--;
    }
    if (Unknown3CC4 == 6 && (!Unknown04->IsBusy() || Unknown14C8)) {
        Unknown04->SetReadFailed();
    }
    if (!Unknown04->IsBusy()) {
        if (Unknown14C8) {
            Unknown14C8 = 0;
            setState(1);
            return;
        }
        if (Unknown3CC4 == 9 && Unknown14B8 > 0) {
            Unknown04->CheckDevice(0);
            return;
        }
        if (Unknown3CC4 != 1 && Unknown3CC4 != 0x13 && Unknown3CC4 != 0x15 && Unknown3CC4 != 0x12 && Unknown3CC4 != 0x16
            && Unknown3CC4 != 0x14 && Unknown3CC4 != 0xE && Unknown3CC4 != 0xF && Unknown3CC4 != 0x10
            && Unknown04->DidErrorOccur()) {
            if (!Unknown04->IsAvailable()) {
                if (Unknown04->IsInvalid()) {
                    if (Unknown3CC4 != 0x18) {
                        setState(0x18);
                        return;
                    }
                } else if (Unknown3CC4 != 0x17) {
                    setState(0x17);
                    return;
                }
            } else if (Unknown04->IsDamaged()) {
                setState(0x19);
            } else if (!Unknown04->IsFormatted()) {
                if (Unknown3CC4 != 0xD) {
                    setState(0xD);
                    return;
                }
            } else if (!Unknown04->IsEncodingCorrect()) {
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
        if (Unknown04->IsBusy()) {
            break;
        }
        if (Unknown14B8 > 0) {
            Unknown04->CheckDevice(0);
        } else {
            setState(2);
        }
        break;
    case 3:
        if (Unknown04->IsBusy()) {
            break;
        }
        Unknown3CB4 = Unknown04->GetNumFiles();
        Unknown3CBC = Unknown04->SpaceRequired(0x27D4);
        if (Unknown3CB4 <= 0) {
            Unknown14CC = 0;
            if (Unknown04->GetFreeSpace() < Unknown3CBC) {
                Unknown14BC = Unknown3CBC;
                setState(0x13);
            } else {
                setState(9);
            }
        } else if (Unknown04->IsFileSlotBroken(0)) {
            Unknown14CC = 0;
            setState(0x12);
        } else {
            Unknown14CC = 1;
            setState(5);
        }
        break;
    case 5:
        if (Unknown04->IsReadWaiting() == 1) {
            setState(6);
        }
        break;
    case 6:
        if (Unknown04->IsReadWaiting() == 1) {
            Unknown04->SetReadClose();
            if (Options.Unknown169C) {
                int checksum = Options.Unknown27CC;
                Options.Unknown27CC = 0;
                if (func_002CE04C(&Options, sizeof(Options)) != checksum) {
                    setState(0x12);
                    break;
                }
                tAIUnknownTable* table = &D_0032B390;
                MEM_copy(&table->Options, &Options, sizeof(Options));
                int mode = Options.Unknown1668;
                if (gpBXAudio->SetMode(static_cast<eSOUNDDEF_MODE>(mode)) == 1) {
                    SSXAUDIO_DeInit();
                    SSXAUDIO_Init(mode);
                }
                table->applyOptions();
                Unknown3CB0 = 1;
                cPS2GraphicsMan* graphics = static_cast<cPS2GraphicsMan*>(cAppMan::TheAppMan->Unknown724);
                tRGB scale = graphics->GetRGBScale();
                float low = 0.0f;
                float brightness = Options.Unknown16AC + 0.5f;
                float high = 2.0f;
                if (brightness < low) {
                    brightness = low;
                } else if (high < brightness) {
                    brightness = high;
                }
                graphics->FilterBrightness = brightness;
                graphics->SetRGBScale(tRGB(scale));
                cAppMan::TheAppMan->Unknown724->SetTVDisplayFormat(static_cast<GMDisplayFormat>(Options.Unknown167C));
            } else {
                D_0032B390.Options.Unknown169C = 0;
            }
            setState(7);
        }
        break;
    case 7:
        if (!Unknown04->IsBusy()) {
            setState(8);
        }
        break;
    case 8:
        if (Unknown14C4 <= 0) {
            setState(9);
        }
        break;
    case 9: {
        if (Unknown04->IsBusy() || Unknown14B8 > 0) {
            break;
        }
        bool broken = false;
        Unknown3CB8 = Unknown04->GetNumFiles();
        Unknown3CC0 = Unknown04->SpaceRequired(0x80000);
        for (int i = 0; i < Unknown3CB8; i++) {
            if (Unknown04->IsFileSlotBroken(i)) {
                broken = true;
            }
        }
        if (broken) {
            Unknown14CC = 0;
            setState(0x14);
        } else if (Unknown3CB8 < 4) {
            Unknown14C0 = Unknown04->GetNumFiles();
            int required = Unknown3CC0;
            if (Unknown04->GetFreeSpace() < required) {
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
        if (!Unknown04->IsBusy() && Unknown14B8 <= 0) {
            setState(0xC);
        }
        break;
    case 12:
        setState(2);
        break;
    case 13:
        if (buttons & 0x880) {
            Unknown14B8 = 0;
        }
        if (Unknown14B8 <= 0) {
            setState(0x16);
        } else if (!Unknown04->IsAvailable()) {
            if (Unknown04->IsInvalid()) {
                setState(0x18);
            } else {
                setState(0x17);
            }
        } else if (Unknown04->IsDamaged()) {
            setState(0x19);
        }
        break;
    case 14:
        if (Unknown04->IsBusy()) {
            break;
        }
        if (Unknown14B8 <= 0) {
            if (!Unknown04->DidFormatFail()) {
                setState(0xF);
            } else {
                setState(0x10);
            }
        } else if (Unknown04->DidFormatFail()) {
            setState(0x10);
        }
        break;
    case 16:
        if (buttons & 0x880) {
            setState(0x1B);
        } else if (buttons & 0x40) {
            setState(1);
        }
        break;
    case 15:
        if (Unknown14B8 <= 0) {
            setState(0x1B);
        }
        break;
    case 17:
        if (buttons & 0x880) {
            setState(0x1B);
        } else if (buttons & 0x40) {
            setState(1);
        } else if (buttons & 0x10) {
            setState(0xE);
        }
        break;
    case 23:
    case 24:
    case 25:
        if (buttons & 0x880) {
            Unknown14B8 = 0;
        }
        if (Unknown14B8 <= 0) {
            setState(0x16);
        } else if (Unknown04->IsAvailable()) {
            setState(0xB);
        }
        break;
    case 18:
    case 19:
        if (buttons & 0x120) {
            setState(0xB);
        } else if (buttons & 0x880) {
            setState(9);
        }
        break;
    case 20:
    case 21:
        if (buttons & 0x120) {
            setState(0xB);
        } else if (buttons & 0x880) {
            setState(0x16);
        }
        break;
    case 26:
        if (buttons & 0x120) {
            setState(0xB);
        } else if (buttons & 0x880) {
            setState(0x16);
        }
        break;
    case 22:
        if (Unknown3CB4 || Unknown3CB8 || Unknown04->GetFreeDirEntries() != 1) {
            setState(0x1B);
        }
        break;
    case 27:
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001845A0", setState__18cStartScreenSinglei);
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
        if (Unknown04->IsAvailable()) {
            if (Unknown04->IsDamaged()) {
                setState(0x19);
            } else if (Unknown04->IsFormatted()) {
                setState(3);
            } else if (!Unknown04->IsEncodingCorrect()) {
                setState(0x11);
            } else {
                setState(0xD);
            }
        } else if (Unknown04->IsInvalid()) {
            setState(0x18);
        } else {
            setState(0x17);
        }
        break;
    case 3:
        getProductCode(settingsProduct, 0x10);
        func_001D2FC8(type, 8);
        sprintf(dir, "%s-%s*", settingsProduct, type);
        Unknown04->SetDataSize(0x27D4);
        Unknown04->GetDir(dir);
        break;
    case 5:
        MEM_fill(&Options, 0, sizeof(Options));
        Unknown04->StartFileSlotRead(0, reinterpret_cast<char*>(&Options), sizeof(Options));
        break;
    case 8:
        Unknown14C4 = 0x78;
        break;
    case 9:
        getProductCode(replayProduct, 0x10);
        func_001D2FA0(type, 8);
        sprintf(dir, "%s-%s*", replayProduct, type);
        Unknown04->SetDataSize(0x80000);
        Unknown04->GetDir(dir);
        Unknown14B8 = 0x4B;
        break;
    case 1:
    case 11:
        Unknown14B8 = 0x4B;
        Unknown14CC = 0;
        Unknown04->CheckDevice(0);
        break;
    case 14:
        Unknown14B8 = 0xB4;
        Unknown04->Format();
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

INCLUDE_ASM("_Unknown/tu_001845A0", unknownSlot6__18cStartScreenSingle);
#ifdef SKIP_ASM
int cStartScreenSingle::unknownSlot6()
{
    cStartScreen::unknownSlot6();
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001845A0", unknownSlot7__18cStartScreenSingle);
#ifdef SKIP_ASM
void cStartScreenSingle::unknownSlot7()
{
    cUnknown195FF0* box = &Text;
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
        formatText(text, getText(0x178), 1);
        drawText(text, 0, 1);
        break;
    case 6:
    case 7:
    case 8:
        box->setCentred(true);
        drawText(getText(0x147), 0, 1);
        break;
    case 13:
        box->setCentred(true);
        drawText(getText(0x180), 0, 1);
        break;
    case 16:
        if (Unknown04->IsDamaged()) {
            usprintf(text, "%s\\%s", appText(0x166), appText(0xDE3));
        } else if (!Unknown04->IsAvailable()) {
            usprintf(text, "%s\\%s", appText(0x166), appText(0x19A));
        } else {
            copyText(text, appText(0x166));
        }
        drawText(text, 0x22, 0);
        break;
    case 15:
        drawText(getText(0x164), 0, 1);
        break;
    case 23:
    case 24:
    case 25:
        box->setCentred(true);
        drawText(getText(0x17F), 0, 1);
        break;
    case 26:
        box->setCentred(true);
        usprintf(text, "%s\\%s", getText(0x179), getText(0x184));
        drawText(text, 5, 1);
        break;
    case 18:
        box->setCentred(true);
        usprintf(text, "%s\\%s", getText(0x17B), getText(0x184));
        drawText(text, 5, 1);
        break;
    case 19:
        box->setCentred(true);
        formatText(text, getText(0x17D), Unknown14BC);
        usprintf(message, "%s\\%s", text, getText(0x184));
        drawText(message, 5, 1);
        break;
    case 20:
        box->setCentred(true);
        usprintf(text, "%s\\%s", appText(0x181), getText(0x184));
        drawText(text, 5, 1);
        break;
    case 21:
        box->setCentred(true);
        formatText(text, getText(0x17E), Unknown14BC);
        if (Unknown14C0 == 1) {
            usprintf(message, "%s\\%s\\%s", text, getText(0x183), getText(0x184));
        } else {
            formatText(number, getText(0x182), Unknown14C0);
            usprintf(message, "%s\\%s\\%s", text, number, getText(0x184));
        }
        drawText(message, 5, 1);
        break;
    case 22:
        if (!Unknown3CB4 && !Unknown3CB8) {
            Unknown04->GetFreeDirEntries();
        }
        break;
    case 27:
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001845A0", _GLOBAL_$I$gainFocus__18cStartScreenSingle);

INCLUDE_RODATA("_Unknown/tu_001845A0", D_00387950);

INCLUDE_ASM("_Unknown/tu_001845A0", __tf18cStartScreenSingle);

INCLUDE_ASM("_Unknown/tu_001845A0", _$_18cStartScreenSingle);
