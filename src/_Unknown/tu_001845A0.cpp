#include "common.h"

#ifdef SKIP_ASM
#pragma implementation "startscreensingle.h"
#include "main/startscreensingle.h"
#include "bx/appman.h"
#include "main/gamedata.h"
#include "render/ps2graphicsman.h"
#include "sound/bxaudio.h"
#include "ui/overlayman_callees.h"
#include "ui/overlaydefaults.h"
#include "ui/overlaycolours.h"
#include "stdio.h"
#include "string.h"
#endif

INCLUDE_ASM("_Unknown/tu_001845A0", func_00182068__18cStartScreenSingle);
#ifdef SKIP_ASM
void cStartScreenSingle::func_00182068()
{
    cStartScreen::func_00182068();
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
    int buttons = func_001834A8();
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
            func_001850E8(1);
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
                        func_001850E8(0x18);
                        return;
                    }
                } else if (Unknown3CC4 != 0x17) {
                    func_001850E8(0x17);
                    return;
                }
            } else if (Unknown04->IsDamaged()) {
                func_001850E8(0x19);
            } else if (!Unknown04->IsFormatted()) {
                if (Unknown3CC4 != 0xD) {
                    func_001850E8(0xD);
                    return;
                }
            } else if (!Unknown04->IsEncodingCorrect()) {
                if (Unknown3CC4 != 0x11) {
                    func_001850E8(0x11);
                    return;
                }
            } else if (Unknown3CC4 != 0x1A) {
                func_001850E8(0x1A);
                return;
            }
        }
    }
    switch (Unknown3CC4) {
    case 0:
        func_001850E8(1);
        break;
    case 1:
        if (Unknown04->IsBusy()) {
            break;
        }
        if (Unknown14B8 > 0) {
            Unknown04->CheckDevice(0);
        } else {
            func_001850E8(2);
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
                func_001850E8(0x13);
            } else {
                func_001850E8(9);
            }
        } else if (Unknown04->IsFileSlotBroken(0)) {
            Unknown14CC = 0;
            func_001850E8(0x12);
        } else {
            Unknown14CC = 1;
            func_001850E8(5);
        }
        break;
    case 5:
        if (Unknown04->IsReadWaiting() == 1) {
            func_001850E8(6);
        }
        break;
    case 6:
        if (Unknown04->IsReadWaiting() == 1) {
            Unknown04->SetReadClose();
            if (Options.Unknown169C) {
                int checksum = Options.Unknown27CC;
                Options.Unknown27CC = 0;
                if (func_002CE04C(&Options, sizeof(Options)) != checksum) {
                    func_001850E8(0x12);
                    break;
                }
                tAIUnknownTable* table = &D_0032B390;
                MEM_copy(&table->Options, &Options, sizeof(Options));
                int mode = Options.Unknown1668;
                if (D_00343050->SetMode(static_cast<eSOUNDDEF_MODE>(mode)) == 1) {
                    SSXAUDIO_DeInit();
                    SSXAUDIO_Init(mode);
                }
                table->func_00161A98();
                Unknown3CB0 = 1;
                cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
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
                D_00337C58->Unknown724->SetTVDisplayFormat(static_cast<GMDisplayFormat>(Options.Unknown167C));
            } else {
                D_0032B390.Options.Unknown169C = 0;
            }
            func_001850E8(7);
        }
        break;
    case 7:
        if (!Unknown04->IsBusy()) {
            func_001850E8(8);
        }
        break;
    case 8:
        if (Unknown14C4 <= 0) {
            func_001850E8(9);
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
            func_001850E8(0x14);
        } else if (Unknown3CB8 < 4) {
            Unknown14C0 = Unknown04->GetNumFiles();
            int required = Unknown3CC0;
            if (Unknown04->GetFreeSpace() < required) {
                Unknown14BC = required;
                func_001850E8(0x15);
            } else {
                func_001850E8(0x16);
            }
        } else {
            func_001850E8(0x16);
        }
        break;
    }
    case 11:
        if (!Unknown04->IsBusy() && Unknown14B8 <= 0) {
            func_001850E8(0xC);
        }
        break;
    case 12:
        func_001850E8(2);
        break;
    case 13:
        if (buttons & 0x880) {
            Unknown14B8 = 0;
        }
        if (Unknown14B8 <= 0) {
            func_001850E8(0x16);
        } else if (!Unknown04->IsAvailable()) {
            if (Unknown04->IsInvalid()) {
                func_001850E8(0x18);
            } else {
                func_001850E8(0x17);
            }
        } else if (Unknown04->IsDamaged()) {
            func_001850E8(0x19);
        }
        break;
    case 14:
        if (Unknown04->IsBusy()) {
            break;
        }
        if (Unknown14B8 <= 0) {
            if (!Unknown04->DidFormatFail()) {
                func_001850E8(0xF);
            } else {
                func_001850E8(0x10);
            }
        } else if (Unknown04->DidFormatFail()) {
            func_001850E8(0x10);
        }
        break;
    case 16:
        if (buttons & 0x880) {
            func_001850E8(0x1B);
        } else if (buttons & 0x40) {
            func_001850E8(1);
        }
        break;
    case 15:
        if (Unknown14B8 <= 0) {
            func_001850E8(0x1B);
        }
        break;
    case 17:
        if (buttons & 0x880) {
            func_001850E8(0x1B);
        } else if (buttons & 0x40) {
            func_001850E8(1);
        } else if (buttons & 0x10) {
            func_001850E8(0xE);
        }
        break;
    case 23:
    case 24:
    case 25:
        if (buttons & 0x880) {
            Unknown14B8 = 0;
        }
        if (Unknown14B8 <= 0) {
            func_001850E8(0x16);
        } else if (Unknown04->IsAvailable()) {
            func_001850E8(0xB);
        }
        break;
    case 18:
    case 19:
        if (buttons & 0x120) {
            func_001850E8(0xB);
        } else if (buttons & 0x880) {
            func_001850E8(9);
        }
        break;
    case 20:
    case 21:
        if (buttons & 0x120) {
            func_001850E8(0xB);
        } else if (buttons & 0x880) {
            func_001850E8(0x16);
        }
        break;
    case 26:
        if (buttons & 0x120) {
            func_001850E8(0xB);
        } else if (buttons & 0x880) {
            func_001850E8(0x16);
        }
        break;
    case 22:
        if (Unknown3CB4 || Unknown3CB8 || Unknown04->GetFreeDirEntries() != 1) {
            func_001850E8(0x1B);
        }
        break;
    case 27:
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001845A0", func_001850E8__18cStartScreenSinglei);
#ifdef SKIP_ASM
void cStartScreenSingle::func_001850E8(int state)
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
                func_001850E8(0x19);
            } else if (Unknown04->IsFormatted()) {
                func_001850E8(3);
            } else if (!Unknown04->IsEncodingCorrect()) {
                func_001850E8(0x11);
            } else {
                func_001850E8(0xD);
            }
        } else if (Unknown04->IsInvalid()) {
            func_001850E8(0x18);
        } else {
            func_001850E8(0x17);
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
// 94.4%, see doc/problematic_functions.md
void cStartScreenSingle::unknownSlot7()
{
    cUnknown195FF0* box = &Text;
    unsigned short number[0x100];
    unsigned short text[0x100];
    unsigned short message[0x100];

    box->func_00195EE8();
    box->func_00196028(&Picture);
    box->Unknown6C = 0;
    box->func_001961F0(1.0f, 1.0f);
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
        box->Unknown20 = 1;
        box->Unknown24 = 0;
        func_0017CE38(text, func_001842A8(0x178), 1);
        func_00183538(text, 0, 1);
        break;
    case 6:
    case 7:
    case 8:
        box->Unknown20 = 1;
        box->Unknown24 = 0;
        func_00183538(func_001842A8(0x147), 0, 1);
        break;
    case 13:
        box->Unknown20 = 1;
        box->Unknown24 = 0;
        func_00183538(func_001842A8(0x180), 0, 1);
        break;
    case 16:
        if (Unknown04->IsDamaged()) {
            func_0017CE70(text, "%s\\%s", appText(0x166), appText(0xDE3));
        } else if (!Unknown04->IsAvailable()) {
            func_0017CE70(text, "%s\\%s", appText(0x166), appText(0x19A));
        } else {
            func_0017CC80(text, appText(0x166));
        }
        func_00183538(text, 0x22, 0);
        break;
    case 15:
        func_00183538(func_001842A8(0x164), 0, 1);
        break;
    case 23:
    case 24:
    case 25:
        box->Unknown20 = 1;
        box->Unknown24 = 0;
        func_00183538(func_001842A8(0x17F), 0, 1);
        break;
    case 26:
        box->Unknown20 = 1;
        box->Unknown24 = 0;
        func_0017CE70(text, "%s\\%s", func_001842A8(0x179), func_001842A8(0x184));
        func_00183538(text, 5, 1);
        break;
    case 18:
        box->Unknown20 = 1;
        box->Unknown24 = 0;
        func_0017CE70(text, "%s\\%s", func_001842A8(0x17B), func_001842A8(0x184));
        func_00183538(text, 5, 1);
        break;
    case 19:
        box->Unknown20 = 1;
        box->Unknown24 = 0;
        func_0017CE38(text, func_001842A8(0x17D), Unknown14BC);
        func_0017CE70(message, "%s\\%s", text, func_001842A8(0x184));
        func_00183538(message, 5, 1);
        break;
    case 20:
        box->Unknown20 = 1;
        box->Unknown24 = 0;
        func_0017CE70(text, "%s\\%s", appText(0x181), func_001842A8(0x184));
        func_00183538(text, 5, 1);
        break;
    case 21:
        box->Unknown20 = 1;
        box->Unknown24 = 0;
        func_0017CE38(text, func_001842A8(0x17E), Unknown14BC);
        if (Unknown14C0 == 1) {
            func_0017CE70(message, "%s\\%s\\%s", text, func_001842A8(0x183), func_001842A8(0x184));
        } else {
            func_0017CE38(number, func_001842A8(0x182), Unknown14C0);
            func_0017CE70(message, "%s\\%s\\%s", text, number, func_001842A8(0x184));
        }
        func_00183538(message, 5, 1);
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

INCLUDE_ASM("_Unknown/tu_001845A0", _GLOBAL_$I$func_00182068__18cStartScreenSingle);

INCLUDE_RODATA("_Unknown/tu_001845A0", D_00387950);

INCLUDE_ASM("_Unknown/tu_001845A0", __tf18cStartScreenSingle);

INCLUDE_ASM("_Unknown/tu_001845A0", _$_18cStartScreenSingle);
