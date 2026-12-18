// Descriptive file name (the real one isn't known).
#include "common.h"
#include <string.h>
#ifdef SKIP_ASM
#pragma implementation "overlayman.h"
#pragma implementation "backdropoverlay.h"
#pragma implementation "saveoverlay.h"
#pragma implementation "resultsoverlay.h"
#endif
#include "ai/ai.h"
#include "ui/overlayman.h"
#include "ui/backdropoverlay.h"
#include "ui/saveoverlay.h"
#include "ui/resultsoverlay.h"
#include "ui/overlayman_callees.h"
#include "sound/bxaudio.h"
#include "render/bxps2tex.h"
#include "render/ps2graphicsman.h"

INCLUDE_ASM("ui/overlayman", func_001A6BA0__FiPUs);
#ifdef SKIP_ASM
// 92.8%, see doc/problematic_functions.md
// Writes a time in hundredths of a second as text: a fixed text for 50000, another for a negative time.
void func_001A6BA0(int time, unsigned short* out)
{
    if (time == 50000) {
        func_0017CE38(out, func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x15D));
    } else if (time < 0) {
        func_0017CE38(out, func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x18C));
    } else if (time > 359999) {
        func_0017CCB8(out, "59:59.99");
    } else {
        int seconds = time / 100;
        int minutes = seconds / 60;
        func_0017CE70(out, "%d:%02d.%02d", minutes, seconds - minutes * 60, time % 100);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A6C90__FiPUs);
#ifdef SKIP_ASM
// 93.8%, see doc/problematic_functions.md
// Writes a time in hundredths of a second as text, with a minus sign for a negative one.
void func_001A6C90(int time, unsigned short* out)
{
    if (time > 359999) {
        func_0017CCB8(out, "59:59.99");
    } else if (time >= 0) {
        int seconds = time / 100;
        int minutes = seconds / 60;
        func_0017CE70(out, "%d:%02d.%02d", minutes, seconds - minutes * 60, time % 100);
    } else {
        time = -time;
        int seconds = time / 100;
        int minutes = seconds / 60;
        func_0017CE70(out, "-%d:%02d.%02d", minutes, seconds - minutes * 60, time % 100);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A6D38);

INCLUDE_ASM("ui/overlayman", __11cOverlayMani);

INCLUDE_ASM("ui/overlayman", _$_11cOverlayMan);
#ifdef SKIP_ASM
cOverlayMan::~cOverlayMan()
{
    for (int i = 0; i < 19; i++) {
        if (Items[i]) {
            Items[i]->func_001A7E70(-1);
            delete Items[i];
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A7758__11cOverlayMan);
#ifdef SKIP_ASM
void cOverlayMan::func_001A7758()
{
    for (int i = 0; i < 19; i++) {
        Items[i]->func_001A7E70(-1);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A77A8__11cOverlayMan);
#ifdef SKIP_ASM
bool cOverlayMan::func_001A77A8()
{
    for (int i = 0; i < 19; i++) {
        if (Items[i]->func_001C0108()) {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A77F8__11cOverlayMan);
#ifdef SKIP_ASM
bool cOverlayMan::func_001A77F8()
{
    for (int i = 0; i < 19; i++) {
        if (Items[i]->func_001C00E8()) {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A7848__11cOverlayManii);
#ifdef SKIP_ASM
void cOverlayMan::func_001A7848(int index, int arg)
{
    Items[index]->func_001A7DB8(arg);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A7860__11cOverlayManii);
#ifdef SKIP_ASM
void cOverlayMan::func_001A7860(int index, int arg)
{
    Items[index]->func_001A7E70(arg);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A7878__14cScreenOverlayi);
#ifdef SKIP_ASM
// 77.8%, see doc/problematic_functions.md
void cScreenOverlay::func_001A7878(int pad)
{
    D_003381E0 = D_00337C58->Pads->GetPad(pad);
    Flags = pad;
}
#endif

INCLUDE_ASM("ui/overlayman", func_0017DF00__11cOverlayMan);

INCLUDE_ASM("ui/overlayman", update__11cOverlayMan);
#ifdef SKIP_ASM
void cOverlayMan::update()
{
    for (int i = 0; i < 19; i++) {
        if (Items[i]->Flags) {
            Items[i]->func_001A88F8();
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A7B30__11cOverlayMan);
#ifdef SKIP_ASM
void cOverlayMan::func_001A7B30()
{
    for (int i = 0; i < 19; i++) {
        Items[i]->func_001C0190();
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A7B88__11cOverlayMan);
#ifdef SKIP_ASM
void cOverlayMan::func_001A7B88()
{
    for (int i = 0; i < 19; i++) {
        Items[i]->func_001C0180();
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A7BE0__11cOverlayMan);
#ifdef SKIP_ASM
int cOverlayMan::func_001A7BE0()
{
    return Items[9]->func_001C01E0();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A7C10__11cOverlayMan);
#ifdef SKIP_ASM
cScreenOverlay* cOverlayMan::func_001A7C10()
{
    return Items[7]->func_001C01C8();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A7C40__11cOverlayMan);
#ifdef SKIP_ASM
cScreenOverlay* cOverlayMan::func_001A7C40()
{
    return Items[5];
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A7C48__11cOverlayMan);
#ifdef SKIP_ASM
cScreenOverlay* cOverlayMan::func_001A7C48()
{
    return Items[10];
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A7C50__11cOverlayMan);
#ifdef SKIP_ASM
cScreenOverlay* cOverlayMan::func_001A7C50()
{
    return Items[14];
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A7C58__11cOverlayMan);
#ifdef SKIP_ASM
int cOverlayMan::func_001A7C58()
{
    return Items[6]->func_001C01D8();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A7C88__11cOverlayMan);
#ifdef SKIP_ASM
int cOverlayMan::func_001A7C88()
{
    return Items[1]->func_001C01D0();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A7CB8__11cOverlayMan);
#ifdef SKIP_ASM
int cOverlayMan::func_001A7CB8()
{
    return Items[15]->func_001C01C0();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A7CE8__11cOverlayMan);
#ifdef SKIP_ASM
int cOverlayMan::func_001A7CE8()
{
    return Items[17]->func_001C01B8();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A7D18__11cOverlayMan);
#ifdef SKIP_ASM
int cOverlayMan::func_001A7D18()
{
    return Items[3]->func_001C01A8();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A7D48__11cOverlayMan);
#ifdef SKIP_ASM
int cOverlayMan::func_001A7D48()
{
    return Items[16]->func_001C01B0();
}
#endif

INCLUDE_ASM("ui/overlayman", __14cScreenOverlay);
#ifdef SKIP_ASM
cScreenOverlay::cScreenOverlay()
{
    Unknown04 = D_00337C58->Unknown60;
    Unknown00 = D_00337C58->Unknown728;
    Unknown08 = D_00337C58->Unknown5C;
    Flags = 0;
    Unknown18 = 0;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A7DB8__14cScreenOverlayi);
#ifdef SKIP_ASM
// 64.5%, see doc/problematic_functions.md
void cScreenOverlay::func_001A7DB8(int arg)
{
    unsigned int bit = arg < 0 ? 0xFFFFFFFF : 1 << arg;

    if (func_001C0040()) {
        if (!(Flags & bit)) {
            func_001C0050(arg);
        }
    } else if (Flags == 0) {
        func_001C0050(arg);
    }
    Flags |= bit;
    Unknown18 = 1;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A7E70__14cScreenOverlayi);
#ifdef SKIP_ASM
// 94.2%, see doc/problematic_functions.md
void cScreenOverlay::func_001A7E70(int arg)
{
    unsigned int bit = arg < 0 ? 0xFFFFFFFF : 1 << arg;

    if (func_001C0040()) {
        if (Flags & bit) {
            func_001C0048(arg);
        }
        Flags &= ~bit;
    } else if (Flags != 0) {
        Flags &= ~bit;
        if (Flags == 0) {
            func_001C0048(arg);
        }
    }
    Unknown18 = 0;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A7F40);

INCLUDE_ASM("ui/overlayman", func_001A8110);

void func_001A82E0()
{
}

INCLUDE_ASM("ui/overlayman", func_001A82E8__FP14cScreenOverlayiiffff);

INCLUDE_ASM("ui/overlayman", func_001A8628__14cScreenOverlay);
#ifdef SKIP_ASM
void cScreenOverlay::func_001A8628()
{
    D_00343050->func_002138F0();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A8638__14cScreenOverlay);
#ifdef SKIP_ASM
void cScreenOverlay::func_001A8638()
{
    D_00343050->func_00213B38();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A8648__14cScreenOverlay);
#ifdef SKIP_ASM
void cScreenOverlay::func_001A8648()
{
    D_00343050->func_00213D60();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A8658__14cScreenOverlay);
#ifdef SKIP_ASM
void cScreenOverlay::func_001A8658()
{
    D_00343050->func_00213F88();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A8668__14cScreenOverlay);
#ifdef SKIP_ASM
void cScreenOverlay::func_001A8668()
{
    D_00343050->func_002138F0();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A8678__14cScreenOverlay);
#ifdef SKIP_ASM
void cScreenOverlay::func_001A8678()
{
    D_00343050->func_002141D0();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A8688__14cScreenOverlayi);
#ifdef SKIP_ASM
// 82.1%, see doc/problematic_functions.md
// Reads the buttons newly pressed on a pad (the first one with a player when pad is negative).
int cScreenOverlay::func_001A8688(int pad)
{
    if (pad < 0) {
        int i = 0;
        if (D_00337C58->Pads->NumPads > 0) {
            do {
                if (D_00337C58->Unknown730->Unknown1C->func_00110F28(i) && D_00337C58->Pads->func_0017A898(i)) {
                    pad = i;
                    break;
                }
                i++;
            } while (i < D_00337C58->Pads->NumPads);
        }
        if (pad < 0) {
            return 0;
        }
    }
    cPadDevice* device = D_00337C58->Pads->GetPad(pad);
    int pressed = device->Unknown10 & ~device->Unknown0C;
    if (pressed) {
        Unknown1C = 0;
        Unknown20 = 0;
    }
    device->Unknown0C |= device->Unknown10 & pressed;
    D_003381E0 = device;
    return pressed;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A87A0__14cScreenOverlayi);
#ifdef SKIP_ASM
// 83.3%, see doc/problematic_functions.md
// Reads the buttons held on a pad (the first one with a player holding what was held last when pad is negative),
// repeating them after a delay.
int cScreenOverlay::func_001A87A0(int pad)
{
    if (pad < 0) {
        int i = 0;
        if (D_00337C58->Pads->NumPads > 0) {
            do {
                if (D_00337C58->Unknown730->Unknown1C->func_00110F28(i)) {
                    int held = D_00337C58->Pads->GetPad(i)->Unknown10;
                    if (held != 0 && held == Unknown20) {
                        pad = i;
                        break;
                    }
                }
                i++;
            } while (i < D_00337C58->Pads->NumPads);
        }
        if (pad < 0) {
            Unknown1C = 0;
            Unknown20 = 0;
            return 0;
        }
    }
    cPadDevice* device = D_00337C58->Pads->GetPad(pad);
    int buttons = device->Unknown10;
    if (buttons != 0 && buttons == Unknown20) {
        Unknown1C = Unknown1C + 1;
        if (Unknown1C < 61) {
            if (Unknown1C % 12) {
                buttons = 0;
            }
        } else if (Unknown1C & 1) {
            buttons = 0;
        }
    } else {
        Unknown20 = buttons;
        Unknown1C = 0;
    }
    D_003381E0 = device;
    return buttons;
}
#endif

void cScreenOverlay::func_001A88F8()
{
}

INCLUDE_ASM("ui/overlayman", __16cBackdropOverlay);
#ifdef SKIP_ASM
// 92.4%, see doc/problematic_functions.md
cBackdropOverlay::cBackdropOverlay()
{
    Unknown58 = 0.65f;
    Unknown70 = 1.0f;
    Unknown90 = 1;
    Unknown328 = 0;
    Unknown60 = 1;
    Unknown38 = 0.0f;
    Unknown3C = 0.0f;
    Unknown40 = 0.0f;
    Unknown48 = 0.0f;
    Unknown4C = 0.0f;
    Unknown50 = 0.65f;
    Unknown54 = 0.0f;
    Unknown64 = 0.0f;
    Unknown68 = 0.0f;
    Unknown6C = 0.0f;
    Unknown74 = 0.0f;
    Unknown5C = 0.0f;
    Unknown7C = 1;
    Unknown80 = 0.0f;
    Unknown84 = 0.0f;
    Unknown88 = 0.0f;
    Unknown8C = 0.0f;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A89B0__16cBackdropOverlayfi);
#ifdef SKIP_ASM
// 94.8%, see doc/problematic_functions.md
void cBackdropOverlay::func_001A89B0(float value, int bits)
{
    Unknown60 = Unknown60 | bits;
    if (Unknown60 & 2) {
        Unknown50 = 0.0f;
        Unknown54 = 0.034f;
        Unknown58 = value;
    }
    int flags = Unknown60;
    if (flags & 8) {
        Unknown38 = -640.0f;
        Unknown3C = 90.0f;
        Unknown40 = -5.0f;
        Unknown44 = 10.0f;
    } else if (flags & 4) {
        Unknown38 = 640.0f;
        Unknown3C = -90.0f;
        Unknown40 = 5.0f;
        Unknown44 = -10.0f;
    }
    if (flags & 0x10) {
        Unknown48 = -480.0f;
        Unknown4C = 20.0f;
    } else if (flags & 0x20) {
        Unknown48 = 480.0f;
        Unknown4C = -20.0f;
    }
    if (flags & 0x40) {
        Unknown5C = value;
        Unknown2C = 60.0f;
        Unknown30 = 13.0f;
        Unknown34 = 500.0f;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A8AD8__16cBackdropOverlayfi);
#ifdef SKIP_ASM
// 94.7%, see doc/problematic_functions.md
void cBackdropOverlay::func_001A8AD8(float value, int bits)
{
    Unknown78 = value;
    Unknown7C = Unknown7C | bits;
    if (Unknown7C & 2) {
        Unknown70 = 0.0f;
        Unknown74 = 0.034f;
    }
    int flags = Unknown7C;
    if (flags & 8) {
        Unknown64 = -640.0f;
        Unknown68 = 10.0f;
        Unknown6C = 0.0f;
    } else if (flags & 4) {
        Unknown64 = 640.0f;
        Unknown68 = -90.0f;
        Unknown6C = 5.0f;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A8B70__16cBackdropOverlayi);
#ifdef SKIP_ASM
// 92.3%, see doc/problematic_functions.md
void cBackdropOverlay::func_001A8B70(int bits)
{
    Unknown90 = Unknown90 | bits;
    if (Unknown90 & 2) {
        Unknown80 = -850.0f;
        Unknown84 = 25.0f;
    }
    if (Unknown90 & 4) {
        Unknown88 = -680.0f;
        Unknown8C = 16.0f;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A88F8__16cBackdropOverlay);
#ifdef SKIP_ASM
void cBackdropOverlay::func_001A88F8()
{
    Unknown94.func_001F12D0();
    if (Unknown60 != 1) {
        func_001A8C50();
    }
    if (Unknown7C != 1) {
        func_001A8E10();
    }
    if (Unknown90 != 1) {
        func_001A8F28();
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A8C50__16cBackdropOverlay);
#ifdef SKIP_ASM
// 94.1%, see doc/problematic_functions.md
void cBackdropOverlay::func_001A8C50()
{
    int flags = Unknown60;
    if (flags & 2) {
        Unknown50 = Unknown50 + Unknown54;
        if (Unknown50 < 0.0f) {
            Unknown50 = 0.0f;
            Unknown54 = 0.0f;
        }
        if (Unknown58 < Unknown50) {
            Unknown50 = Unknown58;
            Unknown54 = 0.0f;
        }
    }
    Unknown38 = Unknown38 + Unknown3C;
    Unknown3C = Unknown3C + Unknown40;
    if (flags & 8) {
        if (Unknown38 > 0.0f) {
            Unknown38 = 0.0f;
            Unknown3C = 0.0f;
            Unknown40 = 0.0f;
        }
        if (Unknown3C < Unknown44) {
            Unknown3C = Unknown44;
        }
    } else if (flags & 4) {
        if (Unknown38 < 0.0f) {
            Unknown38 = 0.0f;
            Unknown3C = 0.0f;
            Unknown40 = 0.0f;
        }
        if (Unknown44 < Unknown3C) {
            Unknown3C = Unknown44;
        }
    }
    if (flags & 0x10) {
        Unknown48 = Unknown48 + Unknown4C;
        if (Unknown48 > 0.0f) {
            Unknown48 = 0.0f;
            Unknown4C = 0.0f;
        }
    } else if (flags & 0x20) {
        Unknown48 = Unknown48 + Unknown4C;
        if (Unknown48 < 0.0f) {
            Unknown48 = 0.0f;
            Unknown4C = 0.0f;
        }
    }
    if (Unknown5C > 0.0f) {
        Unknown5C = Unknown5C - 1.0f;
        return;
    }
    if (flags & 0x40) {
        Unknown2C = Unknown2C + Unknown30;
        if (Unknown34 < Unknown2C) {
            Unknown2C = Unknown34;
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A8E10__16cBackdropOverlay);
#ifdef SKIP_ASM
// 85.9%, see doc/problematic_functions.md
void cBackdropOverlay::func_001A8E10()
{
    if (Unknown78 > 0.0f) {
        Unknown70 = 0.0f;
        Unknown78 = Unknown78 - 1.0f;
    } else {
        int flags = Unknown7C;
        if (flags & 2) {
            Unknown70 = Unknown70 + Unknown74;
            if (Unknown70 < 0.0f) {
                Unknown70 = 0.0f;
                Unknown74 = 0.0f;
            }
            if (Unknown70 > 1.0f) {
                Unknown70 = 1.0f;
                Unknown74 = 0.0f;
            }
        }
        Unknown64 = Unknown64 + Unknown68;
        Unknown68 = Unknown68 + Unknown6C;
        if (((flags & 8) && Unknown64 > 0.0f) || ((flags & 4) && Unknown64 < 0.0f)) {
            Unknown64 = 0.0f;
            Unknown68 = 0.0f;
            Unknown6C = 0.0f;
        }
    }
    reinterpret_cast<tOverlayTarget*>(Unknown04)->Unknown20 = Unknown64;
    reinterpret_cast<tOverlayTarget*>(Unknown08)->Unknown20 = Unknown64;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A8F28__16cBackdropOverlay);
#ifdef SKIP_ASM
void cBackdropOverlay::func_001A8F28()
{
    int flags = Unknown90;
    if (flags & 2) {
        Unknown80 = Unknown80 + Unknown84;
        if (Unknown80 > 0.0f) {
            Unknown80 = 0.0f;
            Unknown84 = 0.0f;
        }
    }
    if (flags & 4) {
        Unknown88 = Unknown88 + Unknown8C;
        if (Unknown88 > 0.0f) {
            Unknown88 = 0.0f;
            Unknown8C = 0.0f;
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A8FA0);

INCLUDE_ASM("ui/overlayman", func_001A91C8);

void func_001A9920()
{
}

INCLUDE_ASM("ui/overlayman", func_001A9928);

INCLUDE_ASM("ui/overlayman", func_001A9BB8__16cBackdropOverlayfi);

INCLUDE_ASM("ui/overlayman", func_001A9F80);

INCLUDE_ASM("ui/overlayman", func_001AA090);

INCLUDE_ASM("ui/overlayman", func_001AA268);

void cBackdropOverlay::func_001C0050(int arg)
{
}

INCLUDE_ASM("ui/overlayman", func_001AA630);

INCLUDE_ASM("ui/overlayman", func_001AAC08);

INCLUDE_ASM("ui/overlayman", func_001AACB0);

INCLUDE_ASM("ui/overlayman", func_001AAE10__15cResultsOverlayff);
#ifdef SKIP_ASM
// Lays out the 17 positions of D_00338550: the first from x, each next one a step further.
void cResultsOverlay::func_001AAE10(float x, float spacing)
{
    D_003385BC = x;
    float width = reinterpret_cast<tOverlayTarget*>(Unknown04)->Unknown0C * 0.85f;
    D_00338550[0] = x + width + 12.0f;
    float step = width + spacing;
    int i = 1;
    do {
        D_00338550[i] = D_00338550[i - 1] + step;
        i++;
    } while (i <= 16);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AAE88__15cResultsOverlay);
#ifdef SKIP_ASM
void cResultsOverlay::func_001AAE88()
{
    libc__memset(D_0033C5C0, 0, sizeof D_0033C5C0);
    libc__memset(D_003385C0, 0, sizeof D_003385C0);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AAEC0);

INCLUDE_ASM("ui/overlayman", func_001AB028);

INCLUDE_ASM("ui/overlayman", func_001A88F8__15cResultsOverlay);
#ifdef SKIP_ASM
void cResultsOverlay::func_001A88F8()
{
    cBackdropOverlay::func_001A88F8();
    Unknown3C = 0;
    Unknown40++;
    if (Unknown40 < 36) {
        Unknown3C = 1;
    } else if (Unknown40 >= 55) {
        Unknown40 = 0;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AB1A0);

INCLUDE_ASM("ui/overlayman", func_001AB9F8);

INCLUDE_ASM("ui/overlayman", func_001ABC00);

INCLUDE_ASM("ui/overlayman", func_001ABE70);

INCLUDE_ASM("ui/overlayman", func_001AC080);

INCLUDE_ASM("ui/overlayman", func_001AC130);

INCLUDE_ASM("ui/overlayman", func_001AC410);

INCLUDE_ASM("ui/overlayman", func_001AC580);

INCLUDE_ASM("ui/overlayman", func_001AC678);

INCLUDE_ASM("ui/overlayman", func_001AC7E0);

INCLUDE_ASM("ui/overlayman", func_001ACE00);

INCLUDE_ASM("ui/overlayman", func_001AD198);

INCLUDE_ASM("ui/overlayman", func_001AD628);

INCLUDE_ASM("ui/overlayman", func_001ADD28);

INCLUDE_ASM("ui/overlayman", func_001C0050__17cCountdownOverlayi);
#ifdef SKIP_ASM
// 92.3%, see doc/problematic_functions.md
void cCountdownOverlay::func_001C0050(int arg)
{
    Unknown2C = 90;
    float time = D_00337C58->Unknown730->Unknown1C->Unknown08 * (1.0f / 60.0f);
    int count = -static_cast<int>(time);
    Unknown30 = count + 1;
    Unknown34 = 1.0f - time - count;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A88F8__17cCountdownOverlay);
#ifdef SKIP_ASM
// 84.4%, see doc/problematic_functions.md
void cCountdownOverlay::func_001A88F8()
{
    if (D_00337C58->Unknown730->Unknown38->func_001A77F8()) {
        return;
    }
    cAI* ai = D_00337C58->Unknown730->Unknown1C;
    if (ai->CurrentAIState == AIS_Countdown) {
        float time = ai->Unknown08 * (1.0f / 60.0f);
        int count = -static_cast<int>(time);
        Unknown30 = count + 1;
        Unknown34 = 1.0f - time - count;
    } else {
        Unknown2C--;
        if (Unknown2C < 0) {
            D_00337C58->Unknown730->Unknown38->func_001A7860(4, -1);
        } else {
            Unknown30 = 0;
            Unknown34 = 1.0f - Unknown2C / 90.0f;
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001C0060__17cCountdownOverlay);
#ifdef SKIP_ASM
// 82.3%, see doc/problematic_functions.md
void cCountdownOverlay::func_001C0060()
{
    if (D_00337C58->Unknown730->Unknown38->func_001A77F8()) {
        return;
    }
    if (func_0017F158(D_00337C58->Unknown730) == 2) {
        return;
    }
    D_00337C58->Unknown724->func_001E9458(0x13);
    if (Unknown30 == 0) {
        float alpha = 1.0f;
        if (Unknown34 > 0.5f) {
            alpha = 2.0f - (Unknown34 + Unknown34);
        }
        D_00337FE8.A = alpha;
        D_00337FE8.R = 0.2f;
        D_00337FE8.G = 1.0f;
        D_00337FE8.B = 0.2f;
        func_0019D770(Unknown08, func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0xEAF),
                      Unknown34 * 3.5f, 320.0f, 215.0f - (Unknown34 - 1.0f) * 13.0f);
    } else {
        D_00337FE8.A = 1.0f;
        D_00337FE8.R = 0.2f;
        D_00337FE8.G = 1.0f;
        D_00337FE8.B = 0.2f;
        func_001A82E8(this, Unknown30, 0x60, 320.0f, 215.0f, Unknown34, 0.0f);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A88F8__20cPopAsyncLoadOverlay);
#ifdef SKIP_ASM
void cPopAsyncLoadOverlay::func_001A88F8()
{
    Unknown2C++;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001C0060__20cPopAsyncLoadOverlay);
#ifdef SKIP_ASM
// 97.5%, see doc/problematic_functions.md
void cPopAsyncLoadOverlay::func_001C0060()
{
    D_00337C58->Unknown724->func_001E9458(0x13);
    int font = D_00337C58->Unknown60;
    float width = 600.0f - func_0019DC78(reinterpret_cast<tFE3DFont*>(font),
                                         func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x175), 0,
                                         1.0f);
    D_00337FE8.A = 1.0f;
    D_00337FE8.R = 1.0f;
    D_00337FE8.G = 1.0f;
    D_00337FE8.B = 1.0f;
    func_0019D568(font, func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x175), 1.0f, width, 440.0f);
    func_00250D60(Unknown2C * (1.0f / 120.0f) * 3.1415927f);
    D_00337FE8.A = 1.0f;
    D_00337FE8.R = 1.0f;
    D_00337FE8.G = 1.0f;
    D_00337FE8.B = 1.0f;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001C0058__20cPopAsyncLoadOverlay);

INCLUDE_ASM("ui/overlayman", func_001C0050__17cPopFinishOverlayi);
#ifdef SKIP_ASM
// 84.3%, see doc/problematic_functions.md
void cPopFinishOverlay::func_001C0050(int arg)
{
    if (arg < 0) {
        arg = 0;
    }
    Entries[arg].Unknown38 = 0;
    Entries[arg].Unknown04 = 8;
    Entries[arg].Unknown08 = 1;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001C0048__17cPopFinishOverlayi);
#ifdef SKIP_ASM
void cPopFinishOverlay::func_001C0048(int arg)
{
    D_00343050->func_00228D10(0);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A88F8__17cPopFinishOverlay);

INCLUDE_ASM("ui/overlayman", func_001C0060__17cPopFinishOverlay);

INCLUDE_ASM("ui/overlayman", func_001C0058__17cPopFinishOverlay);

INCLUDE_ASM("ui/overlayman", func_001C0060__17cBlackFadeOverlay);

INCLUDE_ASM("ui/overlayman", func_001AF470);

INCLUDE_ASM("ui/overlayman", func_001AF720);

INCLUDE_ASM("ui/overlayman", func_001AF940__Fv);
#ifdef SKIP_ASM
void func_001AF940()
{
    D_00343050->func_00228D10(0);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AF950);

INCLUDE_ASM("ui/overlayman", func_001B0188);

INCLUDE_ASM("ui/overlayman", func_001B07F8);

INCLUDE_ASM("ui/overlayman", func_001B0998);

INCLUDE_ASM("ui/overlayman", func_001B0BB8);

INCLUDE_ASM("ui/overlayman", func_001B1278);

INCLUDE_ASM("ui/overlayman", func_001B16F0);

INCLUDE_ASM("ui/overlayman", func_001B1AA8);

INCLUDE_ASM("ui/overlayman", func_001B1BA8);

INCLUDE_ASM("ui/overlayman", func_001B1CF0);

INCLUDE_ASM("ui/overlayman", func_001B2158);

INCLUDE_ASM("ui/overlayman", func_001B2428);

INCLUDE_ASM("ui/overlayman", func_001B32C0);

INCLUDE_ASM("ui/overlayman", func_001B38F0);

INCLUDE_ASM("ui/overlayman", func_001B3A00);

INCLUDE_ASM("ui/overlayman", func_001B3E30);

INCLUDE_ASM("ui/overlayman", func_001A88F8__20cViewHiScoresOverlay);
#ifdef SKIP_ASM
void cViewHiScoresOverlay::func_001A88F8()
{
    cResultsOverlay::func_001A88F8();
    int buttons = func_001A8688(-1);
    if (buttons != 0 && (buttons & 0x20) != 0) {
        func_001A8668();
        D_00337C58->Unknown730->Unknown38->func_001A7860(0xB, -1);
        D_00337C58->Unknown730->Unknown38->func_001A7848(1, -1);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B3F50);

INCLUDE_ASM("ui/overlayman", func_001B4120);

INCLUDE_ASM("ui/overlayman", func_001B4240__Fv);
#ifdef SKIP_ASM
void func_001B4240()
{
    D_00343050->func_00228D10(0);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B4250);

INCLUDE_ASM("ui/overlayman", func_001B44C0);

INCLUDE_ASM("ui/overlayman", func_001B4890);

INCLUDE_ASM("ui/overlayman", func_001B4950);

INCLUDE_ASM("ui/overlayman", func_001B4D98);

INCLUDE_ASM("ui/overlayman", func_001A88F8__16cNextRaceOverlay);
#ifdef SKIP_ASM
void cNextRaceOverlay::func_001A88F8()
{
    cResultsOverlay::func_001A88F8();
    if (D_00337C58->Unknown730->Unknown1C->Unknown4F8 == 0) {
        Unknown34 = 1;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B58C0);

INCLUDE_ASM("ui/overlayman", func_001B5BF8);

INCLUDE_ASM("ui/overlayman", func_001B5EF8);

INCLUDE_ASM("ui/overlayman", func_001B6458__Fv);
#ifdef SKIP_ASM
void func_001B6458()
{
    D_00343050->func_00228D10(0);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B6468);

INCLUDE_ASM("ui/overlayman", func_001B65F0);

INCLUDE_ASM("ui/overlayman", func_001A88F8__16cUnlockedOverlay);
#ifdef SKIP_ASM
void cUnlockedOverlay::func_001A88F8()
{
    cResultsOverlay::func_001A88F8();
    if (D_00337C58->Unknown730->Unknown1C->Unknown4F8 == 0) {
        Unknown34 = 1;
    }
    int buttons = func_001A8688(-1);
    if (buttons != 0 && (buttons & 0x800) != 0) {
        func_001A8668();
        if (Entries[Unknown38].Unknown00 == 0) {
            D_00337C58->Unknown730->Unknown38->func_001A7860(0xD, -1);
            D_00337C58->Unknown730->Unknown38->func_001A7848(1, -1);
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B6B90);

INCLUDE_ASM("ui/overlayman", func_001B6D60);

INCLUDE_ASM("ui/overlayman", func_001B7068__Fv);
#ifdef SKIP_ASM
void func_001B7068()
{
    D_00343050->func_00228D10(0);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B7078);

INCLUDE_ASM("ui/overlayman", func_001B73E0);

INCLUDE_ASM("ui/overlayman", func_001B7D98);

INCLUDE_ASM("ui/overlayman", func_001B81B8);

INCLUDE_ASM("ui/overlayman", func_001C0060__14cLessonOverlay);
#ifdef SKIP_ASM
void cLessonOverlay::func_001C0060()
{
    func_0014C098(D_00337C58->Unknown730->LessonMan, this);
}
#endif

void cLessonControllerOverlay::func_001C0060()
{
}

INCLUDE_ASM("ui/overlayman", __12cSaveOverlayi);
#ifdef SKIP_ASM
// 91.1%, see doc/problematic_functions.md
cSaveOverlay::cSaveOverlay()
{
    Unknown434 = 0x1C2;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B8658);

INCLUDE_ASM("ui/overlayman", func_001B8718);

INCLUDE_ASM("ui/overlayman", func_001B8BB8);

INCLUDE_ASM("ui/overlayman", func_001B8D08);

INCLUDE_ASM("ui/overlayman", func_001B9530);

INCLUDE_ASM("ui/overlayman", func_001B9968);

INCLUDE_ASM("ui/overlayman", func_001B9B80);

INCLUDE_ASM("ui/overlayman", OnHighlightNextDevice__12cSaveOverlay);
#ifdef SKIP_ASM
void cSaveOverlay::OnHighlightNextDevice()
{
    if (Unknown21C < Unknown218 - 1) {
        func_001A8648();
    }
    cMCOverlayManager::OnHighlightNextDevice();
}
#endif

INCLUDE_ASM("ui/overlayman", OnHighlightPrevDevice__12cSaveOverlay);
#ifdef SKIP_ASM
void cSaveOverlay::OnHighlightPrevDevice()
{
    if (Unknown21C > 0) {
        func_001A8648();
    }
    cMCOverlayManager::OnHighlightPrevDevice();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001D3A58__12cSaveOverlay);
#ifdef SKIP_ASM
void cSaveOverlay::func_001D3A58()
{
    func_001A8668();
}
#endif

INCLUDE_ASM("ui/overlayman", OnHighlightNextFile__12cSaveOverlay);
#ifdef SKIP_ASM
void cSaveOverlay::OnHighlightNextFile()
{
    if (mFileCursor < GetMaxFiles() - 1) {
        func_001A8648();
    }
    cMCOverlayManager::OnHighlightNextFile();
}
#endif

INCLUDE_ASM("ui/overlayman", OnHighlightPrevFile__12cSaveOverlay);
#ifdef SKIP_ASM
void cSaveOverlay::OnHighlightPrevFile()
{
    if (mFileCursor > 0) {
        func_001A8648();
    }
    cMCOverlayManager::OnHighlightPrevFile();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001D3A50__12cSaveOverlay);
#ifdef SKIP_ASM
void cSaveOverlay::func_001D3A50()
{
    func_001A8668();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001D3A48__12cSaveOverlay);
#ifdef SKIP_ASM
void cSaveOverlay::func_001D3A48()
{
    func_001A8658();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001BA208);

INCLUDE_ASM("ui/overlayman", func_001BA2F0__Fv);
#ifdef SKIP_ASM
void func_001BA2F0()
{
    D_00343050->func_00228D10(0);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001BA300);

INCLUDE_ASM("ui/overlayman", func_001BA330);

INCLUDE_ASM("ui/overlayman", func_001BA788);

INCLUDE_ASM("ui/overlayman", func_001D3AF8__25cPointDistributionOverlay);

INCLUDE_ASM("ui/overlayman", func_001BB678);

INCLUDE_ASM("ui/overlayman", func_001BBB30);

INCLUDE_ASM("ui/overlayman", func_001BBF20);

INCLUDE_ASM("ui/overlayman", func_001BC6A0);

INCLUDE_ASM("ui/overlayman", func_001BC6A8);

INCLUDE_ASM("ui/overlayman", func_001BC8A0);

INCLUDE_ASM("ui/overlayman", func_001BCD28);

INCLUDE_ASM("ui/overlayman", func_001D3AF8__23cSelectNextEventOverlay);

INCLUDE_ASM("ui/overlayman", func_001BD190);

INCLUDE_ASM("ui/overlayman", func_001C0050__16cHelpRaceOverlayi);
#ifdef SKIP_ASM
void cHelpRaceOverlay::func_001C0050(int arg)
{
    cBackdropOverlay::func_001C0050(arg);
    func_001AAE88();
    Unknown38 = 0;
    Unknown34 = 0;
    Entries[0].Unknown04 = func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x18D);
    Entries[0].Unknown00 = 0;
}
#endif

void func_001BD308()
{
}

INCLUDE_ASM("ui/overlayman", func_001A88F8__16cHelpRaceOverlay);
#ifdef SKIP_ASM
void cHelpRaceOverlay::func_001A88F8()
{
    cResultsOverlay::func_001A88F8();
    if (D_00337C58->Unknown730->Unknown1C->Unknown4F8 == 0) {
        Unknown34 = 1;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001C0060__16cHelpRaceOverlay);
#ifdef SKIP_ASM
void cHelpRaceOverlay::func_001C0060()
{
    float saved = Unknown50;
    Unknown50 = 0.8f;
    func_001A9BB8(420.0f, 0xE);
    Unknown50 = saved;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001BD3B8);

INCLUDE_ASM("ui/overlayman", func_001BD898);

INCLUDE_ASM("ui/overlayman", func_001BDA18__23cSelectNextEventOverlayRC8t4Vector);

INCLUDE_ASM("ui/overlayman", func_001BDA30__23cSelectNextEventOverlayi);

INCLUDE_ASM("ui/overlayman", func_001BDA38__23cSelectNextEventOverlay);

INCLUDE_ASM("ui/overlayman", func_001BDA40);

INCLUDE_ASM("ui/overlayman", func_001BDC10);

INCLUDE_ASM("ui/overlayman", __tf23cSelectNextEventOverlay);

INCLUDE_ASM("ui/overlayman", func_001BDD88__23cSelectNextVenueOverlayi);

INCLUDE_ASM("ui/overlayman", func_001BDD90__23cSelectNextVenueOverlay);

INCLUDE_ASM("ui/overlayman", _$_23cSelectNextVenueOverlay);
#ifdef SKIP_ASM
// 67.4%, see doc/problematic_functions.md
cSelectNextVenueOverlay::~cSelectNextVenueOverlay()
{
}
#endif

INCLUDE_ASM("ui/overlayman", func_001BDF68);

INCLUDE_ASM("ui/overlayman", __tf23cSelectNextVenueOverlay);

INCLUDE_ASM("ui/overlayman", func_001BE0E0__25cPointDistributionOverlay);

INCLUDE_ASM("ui/overlayman", func_001BE0E8);

INCLUDE_ASM("ui/overlayman", func_001BE2C8);

INCLUDE_ASM("ui/overlayman", __tf25cPointDistributionOverlay);

INCLUDE_ASM("ui/overlayman", _$_24cLessonControllerOverlay);

INCLUDE_ASM("ui/overlayman", __24cLessonControllerOverlay);

INCLUDE_ASM("ui/overlayman", __tf24cLessonControllerOverlay);

INCLUDE_ASM("ui/overlayman", _$_14cLessonOverlay);

INCLUDE_ASM("ui/overlayman", __14cLessonOverlay);

INCLUDE_ASM("ui/overlayman", __tf14cLessonOverlay);

INCLUDE_ASM("ui/overlayman", _$_17cBlackFadeOverlay);

INCLUDE_ASM("ui/overlayman", __17cBlackFadeOverlay);

INCLUDE_ASM("ui/overlayman", __tf17cBlackFadeOverlay);

INCLUDE_ASM("ui/overlayman", func_001C0050__20cPopAsyncLoadOverlayi);

INCLUDE_ASM("ui/overlayman", _$_20cPopAsyncLoadOverlay);

INCLUDE_ASM("ui/overlayman", __20cPopAsyncLoadOverlay);

INCLUDE_ASM("ui/overlayman", __tf20cPopAsyncLoadOverlay);

INCLUDE_ASM("ui/overlayman", func_001C0040__17cPopFinishOverlay);

INCLUDE_ASM("ui/overlayman", func_001C01C8__17cPopFinishOverlay);

INCLUDE_ASM("ui/overlayman", _$_17cPopFinishOverlay);

INCLUDE_ASM("ui/overlayman", __17cPopFinishOverlay);

INCLUDE_ASM("ui/overlayman", __tf17cPopFinishOverlay);

INCLUDE_ASM("ui/overlayman", _$_17cCountdownOverlay);

INCLUDE_ASM("ui/overlayman", __17cCountdownOverlay);

INCLUDE_ASM("ui/overlayman", __tf17cCountdownOverlay);

INCLUDE_ASM("ui/overlayman", func_001D3AE0__17cPauseMenuOverlay);

INCLUDE_ASM("ui/overlayman", callbackWriteEnd__17cPauseMenuOverlay);

INCLUDE_ASM("ui/overlayman", callbackWriteUpdate__17cPauseMenuOverlayi);

INCLUDE_ASM("ui/overlayman", func_001D3AF8__17cPauseMenuOverlay);

INCLUDE_ASM("ui/overlayman", func_001BE848__17cPauseMenuOverlay);

INCLUDE_ASM("ui/overlayman", func_001BE850__17cPauseMenuOverlay);

INCLUDE_ASM("ui/overlayman", func_001BE858);

INCLUDE_ASM("ui/overlayman", __tf17cPauseMenuOverlay);

INCLUDE_ASM("ui/overlayman", func_001BEAB8);

INCLUDE_ASM("ui/overlayman", __tf16cUnlockedOverlay);

INCLUDE_ASM("ui/overlayman", func_001BECD0__16cHelpRaceOverlay);

INCLUDE_ASM("ui/overlayman", func_001BECD8);

INCLUDE_ASM("ui/overlayman", __tf16cHelpRaceOverlay);

INCLUDE_ASM("ui/overlayman", func_001BEF00__16cNextRaceOverlay);

INCLUDE_ASM("ui/overlayman", func_001BEF08);

INCLUDE_ASM("ui/overlayman", __tf16cNextRaceOverlay);

INCLUDE_ASM("ui/overlayman", func_001BF130);

INCLUDE_ASM("ui/overlayman", __tf21cHiScoreRecordOverlay);

INCLUDE_ASM("ui/overlayman", func_001BF348);

INCLUDE_ASM("ui/overlayman", __tf20cViewHiScoresOverlay);

void func_001BF558()
{
}

void func_001BF560()
{
}

INCLUDE_ASM("ui/overlayman", func_001BF568);

INCLUDE_ASM("ui/overlayman", func_001BF570);

INCLUDE_ASM("ui/overlayman", func_001BF578);

INCLUDE_ASM("ui/overlayman", func_001BF580);

INCLUDE_ASM("ui/overlayman", __tf19cRaceResultsOverlay);

INCLUDE_ASM("ui/overlayman", func_001BF918__15cResultsOverlayiiPCcf);
#ifdef SKIP_ASM
void cResultsOverlay::func_001BF918(int group, int index, const char* suffix, float value)
{
    func_0017CE70(D_003385C0[group][index], "%f%s", value, suffix);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001BF980__15cResultsOverlayiif);
#ifdef SKIP_ASM
void cResultsOverlay::func_001BF980(int group, int index, float value)
{
    func_0017CE70(D_003385C0[group][index], "%f", value);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001BF9D8__15cResultsOverlayiiiPCc);
#ifdef SKIP_ASM
void cResultsOverlay::func_001BF9D8(int group, int index, int value, const char* suffix)
{
    func_0017CE70(D_003385C0[group][index], "%d%s", value, suffix);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001BFA08__15cResultsOverlayiii);
#ifdef SKIP_ASM
void cResultsOverlay::func_001BFA08(int group, int index, int value)
{
    func_0017CE70(D_003385C0[group][index], "%d", value);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001BFA30__15cResultsOverlayiiPCUs);

INCLUDE_ASM("ui/overlayman", func_001BFA50__15cResultsOverlayiiPCc);

INCLUDE_ASM("ui/overlayman", func_001BFA70__15cResultsOverlayii);

INCLUDE_ASM("ui/overlayman", func_001BFA90__C15cResultsOverlayii);

INCLUDE_ASM("ui/overlayman", func_001BFAB0__15cResultsOverlayiPCUs);

INCLUDE_ASM("ui/overlayman", func_001BFAC8__15cResultsOverlayiPCc);

INCLUDE_ASM("ui/overlayman", func_001BFAE0__15cResultsOverlayi);

INCLUDE_ASM("ui/overlayman", func_001BFAF8__C15cResultsOverlayi);

INCLUDE_ASM("ui/overlayman", func_001BFB10__15cResultsOverlayPCUs);

INCLUDE_ASM("ui/overlayman", func_001BFB20__15cResultsOverlayPCc);

INCLUDE_ASM("ui/overlayman", func_001BFB30__15cResultsOverlay);

INCLUDE_ASM("ui/overlayman", func_001BFB40__C15cResultsOverlay);

INCLUDE_ASM("ui/overlayman", func_001BFB50__15cResultsOverlayii);

INCLUDE_ASM("ui/overlayman", func_001BFB68__C15cResultsOverlayi);

INCLUDE_ASM("ui/overlayman", func_001BFB80__15cResultsOverlayif);

INCLUDE_ASM("ui/overlayman", func_001BFBB0__C15cResultsOverlayi);

INCLUDE_ASM("ui/overlayman", func_001BFBE0__15cResultsOverlayif);

INCLUDE_ASM("ui/overlayman", func_001BFBF8__C15cResultsOverlayi);

INCLUDE_ASM("ui/overlayman", func_001BFC10__15cResultsOverlayif);

INCLUDE_ASM("ui/overlayman", func_001BFC40__C15cResultsOverlayi);

INCLUDE_ASM("ui/overlayman", func_001BFC70);

INCLUDE_ASM("ui/overlayman", __tf15cResultsOverlay);

INCLUDE_ASM("ui/overlayman", func_001D3B00__12cSaveOverlay);

INCLUDE_ASM("ui/overlayman", func_001BFDE8__12cSaveOverlay);

INCLUDE_ASM("ui/overlayman", func_001BFDF8__12cSaveOverlayi);

INCLUDE_ASM("ui/overlayman", _$_12cSaveOverlay);
// 64.2%, see doc/problematic_functions.md (defined inline in saveoverlay.h)

INCLUDE_ASM("ui/overlayman", __tf12cSaveOverlay);

INCLUDE_ASM("ui/overlayman", func_001BFF68__C16cBackdropOverlay);

INCLUDE_ASM("ui/overlayman", _$_16cBackdropOverlay);

INCLUDE_ASM("ui/overlayman", __tf16cBackdropOverlay);

INCLUDE_ASM("ui/overlayman", func_001C0018__C14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", func_001C0020__14cScreenOverlayi);

INCLUDE_ASM("ui/overlayman", func_001C0040__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", func_001C0048__14cScreenOverlayi);

INCLUDE_ASM("ui/overlayman", func_001C0050__14cScreenOverlayi);

INCLUDE_ASM("ui/overlayman", func_001C0058__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", func_001C0060__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", func_001C0068__14cScreenOverlayiffiff);

INCLUDE_ASM("ui/overlayman", func_001C00D8__C14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", func_001C00E8__C14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", func_001C0108__C14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", func_001C0128__14cScreenOverlayii);

INCLUDE_ASM("ui/overlayman", func_001C0138__14cScreenOverlayP10cPadDevice);

INCLUDE_ASM("ui/overlayman", func_001C0148__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", func_001C0180__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", func_001C0190__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", func_001C01A0__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", func_001C01A8__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", func_001C01B0__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", func_001C01B8__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", func_001C01C0__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", func_001C01C8__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", func_001C01D0__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", func_001C01D8__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", func_001C01E0__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", _$_14cScreenOverlay);
