// Descriptive file name (the real one isn't known).
#include "common.h"
#include "math/eamath.h"
#include <stdio.h>
#include <string.h>
#ifdef SKIP_ASM
#pragma implementation "overlayman.h"
#pragma implementation "backdropoverlay.h"
#pragma implementation "saveoverlay.h"
#pragma implementation "resultsoverlay.h"
#endif
#include "ai/ai.h"
#include "ai/player.h"
#include "camera/camera.h"
#include "main/lessonman.h"
#include "main/loadmodules.h"
#include "render/font.h"
#include "ui/overlayman.h"
#include "ui/backdropoverlay.h"
#include "ui/saveoverlay.h"
#include "fe/fe3dwidgets.h"
#include "ui/resultsoverlay.h"
#include "ui/replayoverlay.h"
#include "ui/hudoverlay.h"
#include "_Unknown/tu_001F8C98.h"
#include "ui/overlayman_callees.h"
#include "render/font.h"
#include "util/menu.h"
#include "sound/bxaudio.h"
#include "render/bxps2tex.h"
#include "render/ps2graphicsman.h"
#include "realmem.h"
#include "render/unknown337fe8.h"
#include "ui/overlayrecord.h"

#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "ui/overlaydefaults.h"

// Four more colours the file makes, as main/lessonman does (unused in the code here; descriptive names).
static tRGB OverlayMagenta(1.0f, 0.0f, 1.0f);
static tRGB OverlayPurple(0.5f, 0.0f, 0.5f);
static tRGB OverlayBlue(0.0f, 0.0f, 1.0f);
static tRGB OverlayDarkBlue(0.0f, 0.0f, 0.5f);

extern float D_00338220;

tARGB D_003381E8(1.0f, 0.0f, 0.0f, 1.0f);
tARGB D_003381F8(1.0f, 1.0f, 0.0f, 0.0f);
static float D_003CE788 = D_00338220 + 131.0f; // the x of the first column
#endif

INCLUDE_ASM("ui/overlayman", func_001A6BA0__FiPUs);
#ifdef SKIP_ASM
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
        time %= 100;
        int minutes = seconds / 60;
        seconds -= minutes * 60;
        func_0017CE70(out, "%d:%02d.%02d", minutes, seconds, time);
    }
}
#endif

INCLUDE_RODATA("ui/overlayman", D_0038E200);

INCLUDE_RODATA("ui/overlayman", D_0038E208);

INCLUDE_RODATA("ui/overlayman", D_0038E210);

INCLUDE_RODATA("ui/overlayman", D_0038E218);

INCLUDE_RODATA("ui/overlayman", D_0038E220);

INCLUDE_RODATA("ui/overlayman", D_0038E280);

INCLUDE_RODATA("ui/overlayman", D_0038E290);

INCLUDE_ASM("ui/overlayman", func_001A6C90__FiPUs);
#ifdef SKIP_ASM
// Writes a time in hundredths of a second as text, with a minus sign for a negative one.
void func_001A6C90(int time, unsigned short* out)
{
    if (time > 359999) {
        func_0017CCB8(out, "59:59.99");
    } else if (time >= 0) {
        int seconds = time / 100;
        time %= 100;
        int minutes = seconds / 60;
        seconds -= minutes * 60;
        func_0017CE70(out, "%d:%02d.%02d", minutes, seconds, time);
    } else {
        time = -time;
        int seconds = time / 100;
        time %= 100;
        int minutes = seconds / 60;
        seconds -= minutes * 60;
        func_0017CE70(out, "-%d:%02d.%02d", minutes, seconds, time);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A6D38__FPCcffffRC5tARGBi);
#ifdef SKIP_ASM
// Draws a text in lines of at most width, broken at the spaces and centred on x. Flag 1: a text that fits in one
// line is centred too; flag 2: y is the bottom of the text.
void func_001A6D38(const char* text, float x, float y, float width, float scale, const tARGB& colour, int flags)
{
    cFont* font = D_00337C58->Unknown60;
    D_00337FE8.func_0014EEE8(colour);
    float textWidth = font->textExtent(text, 0, scale);
    if (textWidth <= width) {
        if (flags & 1) {
            x -= textWidth * 0.5f;
        }
        font->func_0019D3F0(scale, x, y, text);
        return;
    }
    char* ends[12];
    char buffer[112];
    libc__strcpy_newlib_(buffer, text);
    char* current = buffer;
    char* line = buffer;
    char* space = buffer;
    char** end = ends;
    float height = 0.0f;
    float lineHeight = font->MaxCharHeight * scale + 4.0f;
    while (true) {
        if (*current == ' ' || *current == 0) {
            int lineWidth;
            if (*current == 0) {
                lineWidth = font->textExtent(line, 0, scale);
            } else {
                *current = 0;
                lineWidth = font->textExtent(line, 0, scale);
                *current = ' ';
            }
            if (lineWidth > width) {
                height += lineHeight;
                *end = space;
                line = space + 1;
                end++;
            }
            if (*current == 0) {
                *end = current;
                if (flags & 2) {
                    y -= height;
                }
                break;
            }
            space = current;
        }
        current++;
    }
    line = buffer;
    end = ends;
    while (true) {
        **end = 0;
        float lineWidth = font->textExtent(line, 0, scale);
        font->func_0019D3F0(scale, x - lineWidth * 0.5f, y, line);
        if (*end == current) {
            break;
        }
        **end = ' ';
        y += lineHeight;
        line = *end + 1;
        end++;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", __11cOverlayMani);
#ifdef SKIP_ASM
// Makes the 19 overlays and loads the race's textures; mode 6 has a file of its own.
cOverlayMan::cOverlayMan(int bucket)
    : cBxObjNode(bucket)
{
    Items[0] = new ("Overlays", 0) cHUDOverlay;
    Items[0]->func_001C0128(false, false);
    Items[1] = new ("Overlays", 0) cRaceResultsOverlay;
    Items[1]->func_001C0128(true, false);
    Items[2] = new ("Overlays", 0) cHiScoreRecordOverlay;
    Items[2]->func_001C0128(true, false);
    Items[3] = new ("Overlays", 0) cNextRaceOverlay;
    Items[3]->func_001C0128(false, false);
    Items[4] = new ("Overlays", 0) cCountdownOverlay;
    Items[4]->func_001C0128(false, false);
    Items[5] = new ("Overlays", 0) cReplayControlOverlay;
    Items[5]->func_001C0128(false, false);
    Items[6] = new ("Overlays", 0) cPauseMenuOverlay;
    Items[6]->func_001C0128(true, true);
    Items[7] = new ("Overlays", 0) cPopFinishOverlay;
    Items[7]->func_001C0128(false, false);
    Items[8] = new ("Overlays", 0) cPopAsyncLoadOverlay;
    Items[8]->func_001C0128(false, false);
    Items[9] = new ("Overlays", 0) cReplayOverlay;
    Items[9]->func_001C0128(false, true);
    Items[10] = new ("Overlays", 0) cLessonOverlay;
    Items[10]->func_001C0128(true, false);
    Items[11] = new ("Overlays", 0) cViewHiScoresOverlay;
    Items[11]->func_001C0128(true, false);
    Items[12] = new ("Overlays", 0) cBlackFadeOverlay;
    Items[12]->func_001C0128(false, false);
    Items[13] = new ("Overlays", 0) cUnlockedOverlay;
    Items[13]->func_001C0128(true, false);
    Items[14] = new ("Overlays", 0) cLessonControllerOverlay;
    Items[14]->func_001C0128(false, false);
    Items[15] = new ("Overlays", 0) cPointDistributionOverlay;
    Items[15]->func_001C0128(true, false);
    Items[16] = new ("Overlays", 0) cSelectNextVenueOverlay;
    Items[16]->func_001C0128(true, false);
    Items[17] = new ("Overlays", 0) cSelectNextEventOverlay;
    Items[17]->func_001C0128(true, false);
    Items[18] = new ("Overlays", 0) cHelpRaceOverlay;
    Items[18]->func_001C0128(false, false);
    D_00337C58->Unknown728->func_001F4440();
    if (D_0032B390.Roster.Unknown320 == 6) {
        D_00337C58->Unknown728->func_001F99F8(0x2CA, 0);
    } else {
        D_00337C58->Unknown728->func_001F99F8(0x2CB, 0);
    }
}
#endif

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

INCLUDE_ASM("ui/overlayman", func_001A7878__11cOverlayMani);
#ifdef SKIP_ASM
void cOverlayMan::func_001A7878(int pad)
{
    cPadDevice* device = D_00337C58->Pads->GetPad(pad);
    Unknown0C = pad;
    D_003381E0 = device;
}
#endif

INCLUDE_ASM("ui/overlayman", func_0017DF00__11cOverlayMan);
#ifdef SKIP_ASM
// Draws the overlays, each in two passes.
void cOverlayMan::func_0017DF00()
{
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    int layer = graphics->func_001E9448();
    graphics->PushViewport();
    graphics->SetViewportOrthographic(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1000.0f);
    graphics->IdentityView();
    graphics->func_001E9418(0);
    D_00337FE8.Unknown10 = 0.15f;
    graphics->func_001E94E8(1);
    graphics->func_001E9478(2, 2, 0.08f);
    for (int i = 0; i < 19; i++) {
        graphics->func_001E9458(4);
        Items[i]->func_001A7F40();
    }
    for (int i = 0; i < 19; i++) {
        graphics->func_001E9458(9);
        Items[i]->func_001A8110();
    }
    graphics->PopViewport();
    graphics->func_001E9478(1, 2, 0.08f);
    graphics->func_001E94E8(0);
    graphics->func_001E9458(layer);
}
#endif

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
cReplayOverlay* cOverlayMan::func_001A7BE0()
{
    return Items[9]->func_001C01E0();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A7C10__11cOverlayMan);
#ifdef SKIP_ASM
cPopFinishOverlay* cOverlayMan::func_001A7C10()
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
cPauseMenuOverlay* cOverlayMan::func_001A7C58()
{
    return Items[6]->func_001C01D8();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A7C88__11cOverlayMan);
#ifdef SKIP_ASM
cRaceResultsOverlay* cOverlayMan::func_001A7C88()
{
    return Items[1]->func_001C01D0();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A7CB8__11cOverlayMan);
#ifdef SKIP_ASM
cPointDistributionOverlay* cOverlayMan::func_001A7CB8()
{
    return Items[15]->func_001C01C0();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A7CE8__11cOverlayMan);
#ifdef SKIP_ASM
cSelectNextEventOverlay* cOverlayMan::func_001A7CE8()
{
    return Items[17]->func_001C01B8();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A7D18__11cOverlayMan);
#ifdef SKIP_ASM
cNextRaceOverlay* cOverlayMan::func_001A7D18()
{
    return Items[3]->func_001C01A8();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A7D48__11cOverlayMan);
#ifdef SKIP_ASM
cSelectNextVenueOverlay* cOverlayMan::func_001A7D48()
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
void cScreenOverlay::func_001A7DB8(int arg)
{
    unsigned int bit = arg < 0 ? 0xFFFFFFFF : 1 << arg;

    if (func_001C0040()) {
        if (!(bit & Flags)) {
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
void cScreenOverlay::func_001A7E70(int arg)
{
    unsigned int bit = arg < 0 ? 0xFFFFFFFF : 1 << arg;

    if (func_001C0040()) {
        if (bit & Flags) {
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

INCLUDE_ASM("ui/overlayman", func_001A7F40__14cScreenOverlay);
#ifdef SKIP_ASM
void cScreenOverlay::func_001A7F40()
{
    if (Flags != 0) {
        cGame* game = D_00337C58->Unknown730;
        int view = game->CurrentView;
        if (Flags == 0xFFFFFFFF) {
            if (view == game->Unknown298 - 1) {
                cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
                graphics->PushViewport();
                graphics->SetViewportWindow(0.0f, 0.0f, graphics->GetScreenWidth(), graphics->GetScreenHeight());
                graphics->SetViewportOrthographic(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1000.0f);
                func_001C0060();
                graphics->PopViewport();
            }
        } else if ((Flags >> view) & 1) {
            func_001C0060();
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A8110__14cScreenOverlay);
#ifdef SKIP_ASM
void cScreenOverlay::func_001A8110()
{
    if (Flags != 0) {
        cGame* game = D_00337C58->Unknown730;
        int view = game->CurrentView;
        if (Flags == 0xFFFFFFFF) {
            if (view == game->Unknown298 - 1) {
                cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
                graphics->PushViewport();
                graphics->SetViewportWindow(0.0f, 0.0f, graphics->GetScreenWidth(), graphics->GetScreenHeight());
                graphics->SetViewportOrthographic(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1000.0f);
                func_001C0058();
                graphics->PopViewport();
            }
        } else if ((Flags >> view) & 1) {
            func_001C0058();
        }
    }
}
#endif

void func_001A82E0()
{
}

INCLUDE_ASM("ui/overlayman", func_001A82E8__FP14cScreenOverlayiiffff);
#ifdef SKIP_ASM
// Draws a number and returns its width. Flags: 8 right-aligned, 4 above y, 0x20 centred on x, 0x40 centred on y;
// 0x80 draws the digits one by one in cells of the same width, each falling from its own height (drop 0: in place).
float func_001A82E8(cScreenOverlay* overlay, int value, int flags, float x, float y, float scale, float drop)
{
    float width = 0.0f;
    float height = 0.0f;
    float digitWidth = 0.0f;
    int count = 0;
    int digits[12];
    tRect extent;
    char text[16];
    char number[16];
    extent.W = 0;
    extent.H = 0;
    if (flags & 0x80) {
        do {
            int digit = value % 10;
            value /= 10;
            sprintf(text, "%d", digit);
            overlay->Unknown08->textExtent(text, &extent, scale);
            if (digitWidth < extent.W) {
                digitWidth = extent.W;
            }
            if (height < extent.H) {
                height = extent.H;
            }
            digits[count] = digit;
            count++;
        } while (value > 0);
        width = count * digitWidth;
    } else {
        sprintf(number, "%d", value);
        overlay->Unknown08->textExtent(number, &extent, scale);
        width = extent.W;
        height = extent.H;
    }
    if (flags & 0x60) {
        if (flags & 0x20) {
            x -= width * 0.5f;
        }
        if (flags & 0x40) {
            y -= height * 0.5f;
        }
    } else {
        if (flags & 8) {
            x -= width;
        }
        if (flags & 4) {
            y -= height;
        }
    }
    if (flags & 0x80) {
        for (int i = 0; i < count; i++) {
            int digit = digits[count - i - 1];
            float distance = (i ^ digit) + 2.0f;
            if (distance > 4.0f) {
                distance *= 0.5f;
            }
            float top = y + distance * 200.0f * drop;
            sprintf(text, "%d", digit);
            float textWidth = overlay->Unknown08->textExtent(text, 0, scale);
            overlay->Unknown08->func_0019D3F0(scale, x + (digitWidth - textWidth) * 0.5f, top, text);
            x += digitWidth;
        }
    } else {
        sprintf(text, "%d", value);
        overlay->Unknown08->func_0019D3F0(scale, x, y, text);
    }
    return width;
}
#endif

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
// Reads the buttons held on a pad, repeating them after a delay. When pad is negative it is the first one with a player
// who holds what was held last, or else the last one with a player who holds anything.
int cScreenOverlay::func_001A87A0(int pad)
{
    int buttons;
    if (pad < 0) {
        int i = 0;
        if (D_00337C58->Pads->NumPads > 0) {
            do {
                if (D_00337C58->Unknown730->Unknown1C->func_00110F28(i)) {
                    buttons = D_00337C58->Pads->GetPad(i)->Unknown10;
                    if (buttons != 0) {
                        pad = i;
                        if (buttons == Unknown20) {
                            break;
                        }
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
    buttons = device->Unknown10;
    if (buttons != 0 && buttons == Unknown20) {
        Unknown1C = Unknown1C + 1;
        if (Unknown1C > 60) {
            if (Unknown1C & 1) {
                buttons = 0;
            }
        } else if (Unknown1C % 12) {
            buttons = 0;
        }
    } else {
        Unknown1C = 0;
        Unknown20 = buttons;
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
cBackdropOverlay::cBackdropOverlay()
{
    Unknown328[0] = 0;
    Unknown60 = 1;
    Unknown38 = 0.0f;
    Unknown3C = 0.0f;
    Unknown40 = 0.0f;
    Unknown48 = 0.0f;
    Unknown4C = 0.0f;
    Unknown50 = 0.65f;
    Unknown54 = 0.0f;
    Unknown58 = 0.65f;
    Unknown64 = 0.0f;
    Unknown68 = 0.0f;
    Unknown6C = 0.0f;
    Unknown70 = 1.0f;
    Unknown74 = 0.0f;
    Unknown5C = 0.0f;
    Unknown7C = 1;
    Unknown80 = 0.0f;
    Unknown84 = 0.0f;
    Unknown88 = 0.0f;
    Unknown8C = 0.0f;
    Unknown90 = 1;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A89B0__16cBackdropOverlayif);
#ifdef SKIP_ASM
void cBackdropOverlay::func_001A89B0(int bits, float value)
{
    Unknown60 = Unknown60 | bits;
    if (Unknown60 & 2) {
        Unknown50 = 0.0f;
        Unknown54 = 0.034f;
        Unknown58 = value;
    }
    if (Unknown60 & 8) {
        Unknown38 = -640.0f;
        Unknown3C = 90.0f;
        Unknown40 = -5.0f;
        Unknown44 = 10.0f;
    } else if (Unknown60 & 4) {
        Unknown38 = 640.0f;
        Unknown3C = -90.0f;
        Unknown40 = 5.0f;
        Unknown44 = -10.0f;
    }
    if (Unknown60 & 0x10) {
        Unknown48 = -480.0f;
        Unknown4C = 20.0f;
    } else if (Unknown60 & 0x20) {
        Unknown48 = 480.0f;
        Unknown4C = -20.0f;
    }
    if (Unknown60 & 0x40) {
        Unknown2C = 60.0f;
        Unknown30 = 13.0f;
        Unknown34 = 500.0f;
        Unknown5C = value;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A8AD8__16cBackdropOverlayif);
#ifdef SKIP_ASM
void cBackdropOverlay::func_001A8AD8(int bits, float value)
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

INCLUDE_ASM("ui/overlayman", func_001A8B70__16cBackdropOverlayif);
#ifdef SKIP_ASM
void cBackdropOverlay::func_001A8B70(int bits, float unknown)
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
void cBackdropOverlay::func_001A8C50()
{
    if (Unknown60 & 2) {
        Unknown50 = Unknown50 + Unknown54;
        if (Unknown50 < 0.0f) {
            Unknown50 = 0.0f;
            Unknown54 = 0.0f;
        }
        if (Unknown50 > Unknown58) {
            Unknown50 = Unknown58;
            Unknown54 = 0.0f;
        }
    }
    Unknown38 = Unknown38 + Unknown3C;
    Unknown3C = Unknown3C + Unknown40;
    if (Unknown60 & 8) {
        if (Unknown38 > 0.0f) {
            Unknown38 = 0.0f;
            Unknown3C = 0.0f;
            Unknown40 = 0.0f;
        }
        if (Unknown3C < Unknown44) {
            Unknown3C = Unknown44;
        }
    } else if (Unknown60 & 4) {
        if (Unknown38 < 0.0f) {
            Unknown38 = 0.0f;
            Unknown3C = 0.0f;
            Unknown40 = 0.0f;
        }
        if (Unknown3C > Unknown44) {
            Unknown3C = Unknown44;
        }
    }
    if (Unknown60 & 0x10) {
        Unknown48 = Unknown48 + Unknown4C;
        if (Unknown48 > 0.0f) {
            Unknown48 = 0.0f;
            Unknown4C = 0.0f;
        }
    } else if (Unknown60 & 0x20) {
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
    if (Unknown60 & 0x40) {
        Unknown2C = Unknown2C + Unknown30;
        if (Unknown2C > Unknown34) {
            Unknown2C = Unknown34;
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A8E10__16cBackdropOverlay);
#ifdef SKIP_ASM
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
        if ((flags & 8) && Unknown64 > 0.0f) {
            Unknown64 = 0.0f;
            Unknown68 = 0.0f;
            Unknown6C = 0.0f;
        } else if ((flags & 4) && Unknown64 < 0.0f) {
            Unknown64 = 0.0f;
            Unknown68 = 0.0f;
            Unknown6C = 0.0f;
        }
    }
    Unknown04->Unknown20 = Unknown64;
    Unknown08->Unknown20 = Unknown64;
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

INCLUDE_ASM("ui/overlayman", func_001A8FA0__16cBackdropOverlayffff);
#ifdef SKIP_ASM
void cBackdropOverlay::func_001A8FA0(float x, float y, float time, float unknown)
{
    int layer = D_00337C58->Unknown724->func_001E9448();
    if (time <= 20.0f) {
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.1f, 1.0f, 0.1f));
        Unknown04->func_0019D568(0.9f, x, y, appText(4));
    } else if (time <= 60.0f) {
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        Unknown04->func_0019D568(0.9f, x, y, appText(0xDDF));
    } else if (time <= 80.0f) {
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 0.471f, 0.039f));
        Unknown04->func_0019D568(0.9f, x, y, appText(0xDDF));
    } else {
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.9f, 0.1f, 0.1f));
        Unknown04->func_0019D568(0.9f, x, y, appText(8));
    }
    D_00337C58->Unknown724->func_001E9458(layer);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A91C8__16cBackdropOverlayfffff);
#ifdef SKIP_ASM
// Draws a percentage bar for a change from one value to another, with the new value and a word for it.
void cBackdropOverlay::func_001A91C8(float x, float y, float from, float to, float time)
{
    float difference = to - from;
    tARGB base(1.0f, 0.0f, 0.0f, 0.8f);
    tARGB more(1.0f, 0.7f, 0.1f, 0.1f);
    tARGB less(1.0f, 0.1f, 0.7f, 0.1f);
    int layer = D_00337C58->Unknown724->func_001E9448();
    D_00337C58->Unknown724->SetTexture(-1, 0);
    D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
    D_00337C58->Unknown724->func_001E9458(0x10);
    D_00337FE8.func_0019B108(x, y, 70.0f, 13.0f);
    D_00337FE8.func_0014EEE8(base);
    float width;
    if (difference >= 0.0f) {
        width = from * 70.0f / 100.0f;
    } else {
        width = to * 70.0f / 100.0f;
    }
    D_00337C58->Unknown724->func_001E9458(0x11);
    D_00337FE8.func_0019B108(x, y, width, 13.0f);
    if (difference >= 0.0f) {
        D_00337FE8.func_0014EEE8(more);
    } else {
        D_00337FE8.func_0014EEE8(less);
    }
    D_00337FE8.func_0019B108(x + width, y, difference * 70.0f / 100.0f, 13.0f);
    if (D_0032B390.func_00164288() == 1) {
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        char text[16];
        if (difference > 0.0f) {
            sprintf(text, "+%2.f", difference);
        } else if (difference < 0.0f) {
            sprintf(text, "-%2.f", difference);
        } else {
            sprintf(text, "", difference);
        }
        libc__strcat(text, " =");
        Unknown04->func_0019D800(0.65f, x + 70.0f + 80.0f, y, text);
    }
    D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    char text[16];
    sprintf(text, "%2.f", to);
    libc__strcat(text, "%%");
    if (D_0032B390.func_00164288() == 1) {
        Unknown04->func_0019D3F0(0.65f, x + 70.0f + 85.0f, y, text);
    } else {
        Unknown04->func_0019D3F0(0.65f, x + 70.0f + 7.0f, y, text);
    }
    if (to <= 20.0f) {
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.1f, 1.0f, 0.1f));
        Unknown04->func_0019D770(0.65f, x + 35.0f, y - 13.0f, appText(4));
    } else if (to <= 60.0f) {
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        Unknown04->func_0019D770(0.65f, x + 35.0f, y - 13.0f, appText(0xDDF));
    } else if (to <= 80.0f) {
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 0.471f, 0.039f));
        Unknown04->func_0019D770(0.65f, x + 35.0f, y - 13.0f, appText(0xDDF));
    } else {
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.9f, 0.1f, 0.1f));
        Unknown04->func_0019D770(0.65f, x + 35.0f, y - 13.0f, appText(8));
    }
    if (D_0032B390.func_00164288() == 1) {
        if (difference < 0.0f) {
            D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.0f, 1.0f, 0.0f));
            func_001C0068(0x2B, x - 20.0f - time, y, 0, 0.6f, 0.6f);
        } else if (difference > 0.0f) {
            D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 0.0f, 0.0f));
            func_001C0068(0x2C, x + 70.0f + 6.0f + time, y, 0, 0.6f, 0.6f);
        }
    }
    D_00337C58->Unknown724->func_001E9458(layer);
}
#endif

void func_001A9920()
{
}

INCLUDE_ASM("ui/overlayman", func_001A9928__16cBackdropOverlayPCUsif);
#ifdef SKIP_ASM
void cBackdropOverlay::func_001A9928(const unsigned short* text, int layer, float y)
{
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    float scale = 0.79f;
    float inset = -2.0f;
    float shift = 0.0f;
    float scaleX = 0.9f;
    float scaleY = 0.87f;
    graphics->func_001E94E8(0);
    graphics->func_001E9418(3);
    graphics->func_001E9338(1, 0);
    D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    graphics->func_001E9458(layer);
    float width = cScreenOverlay::Unknown08->textExtent(text, 0, scale) + inset + 10.0f;
    func_001C0068(0x3E, Unknown80 - shift, Unknown88 + y, 0, scaleX, scaleY);
    float edge = static_cast<tOverlayPicture*>(func_001C0020(0x3E))->Unknown04 * scaleX;
    func_001C0068(0x3F, Unknown80 - shift + edge, Unknown88 + y, 0, width, scaleY);
    func_001C0068(0x40, Unknown80 - shift + edge + width, Unknown88 + y, 0, scaleX, scaleY);
    D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    graphics->func_001E9458(layer + 2);
    cScreenOverlay::Unknown08->func_0019D568(scale, Unknown80 + edge - shift + inset, Unknown88 + y + 7.0f, text);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A9BB8__16cBackdropOverlayfi);
#ifdef SKIP_ASM
void cBackdropOverlay::func_001A9BB8(float height, int layer)
{
    if (Unknown60 & 0x40) {
        Unknown34 = height;
    } else {
        Unknown2C = height;
    }
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    D_00337FE8.Unknown10 = 0.15f;
    graphics->func_001E94E8(1);
    graphics->func_001E9478(2, 2, 0.08f);
    graphics->func_001E9418(3);
    graphics->func_001E9338(1, 0);
    float width = static_cast<tOverlayPicture*>(func_001C0020(0x37))->Unknown04;
    float corner = static_cast<tOverlayPicture*>(func_001C0020(0x37))->Unknown08;
    float scale = 340.0f / width;
    float scaledWidth = scale * width;
    float half = Unknown2C * 0.5f;
    float left = Unknown38 - 20.0f;
    float middle = Unknown38 + 320.0f;
    float top = 240.0f - half;
    float bottom = half + 240.0f - corner;
    float edgeY = corner * 0.21f;
    float insetY = corner * 0.26f;
    float edgeX = scaledWidth * 0.455f;
    D_00337FE8.func_0014EEE8(tARGB(Unknown50, 0.1f, 0.1f, 0.1f));
    D_00337FE8.Colour.A = Unknown50;
    graphics->func_001E9458(layer);
    D_00337C58->Unknown724->SetTexture(-1, 0);
    D_00337FE8.func_0019B108(left, Unknown48 + top + corner - edgeY, 680.0f, Unknown2C - corner - corner + edgeY + edgeY);
    float innerX = left + edgeX;
    float innerWidth = (scaledWidth - edgeX) * 2.0f;
    float innerHeight = corner - edgeY - insetY;
    D_00337FE8.func_0019B108(innerX, Unknown48 + top + insetY, innerWidth, innerHeight);
    D_00337FE8.func_0019B108(innerX, Unknown48 + bottom + edgeY, innerWidth, innerHeight);
    D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    graphics->func_001E9458(layer + 1);
    func_001C0068(0x37, left, Unknown48 + top, 2, scale, 1.0f);
    func_001C0068(0x37, middle, Unknown48 + top, 3, scale, 1.0f);
    func_001C0068(0x37, left, Unknown48 + bottom, 0, scale, 1.0f);
    func_001C0068(0x37, middle, Unknown48 + bottom, 1, scale, 1.0f);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A9F80__16cBackdropOverlayiffff);
#ifdef SKIP_ASM
// Draws a box: its filling (bit 0) and its frame, a layer above (bit 1).
void cBackdropOverlay::func_001A9F80(int flags, float x, float y, float width, float height)
{
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    graphics->func_001E9418(3);
    tOverlayPicture* picture = static_cast<tOverlayPicture*>(func_001C0020(0x2A));
    if (flags & 1) {
        float scaleY = (height - 0.5f) / picture->Unknown08;
        float scaleX = width / picture->Unknown04;
        func_001C0068(0x2A, x, y, 0, scaleX, scaleY);
    }
    if (flags & 2) {
        int layer = graphics->func_001E9448();
        graphics->func_001E9458(layer + 1);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AA090__16cBackdropOverlayPCUsT1T1T1T1);
#ifdef SKIP_ASM
// Opens the dialogue and measures it.
void cBackdropOverlay::func_001AA090(const unsigned short* line0, const unsigned short* line1, const unsigned short* prompt0,
                                     const unsigned short* prompt1, const unsigned short* prompt2)
{
    Unknown328[0] = line0;
    Unknown328[1] = line1;
    Unknown330 = prompt0;
    Unknown334 = prompt2;
    Unknown338 = prompt1;
    int width0 = line0 != 0 ? Unknown04->textExtent(line0, 0, 1.0f) : 0;
    int width1 = line1 != 0 ? Unknown04->textExtent(line1, 0, 1.0f) : 0;
    int prompts = prompt0 != 0 ? Unknown04->textExtent(prompt0, 0, 1.0f) + 40 : 0;
    prompts += prompt1 != 0 ? Unknown04->textExtent(prompt1, 0, 1.0f) + 40 : 0;
    int total = prompts + (prompt2 != 0 ? Unknown04->textExtent(prompt2, 0, 1.0f) + 40 : 0);
    int width = width1 < width0 ? width0 : width1;
    if (total >= width) {
        width = total;
    }
    Unknown33C = width + 0.0f + 0.0f;
    Unknown340 = 70.0f;
    if (line0 != 0) {
        Unknown340 = 100.0f;
    }
    if (line1 != 0) {
        Unknown340 += 30.0f;
    }
    Unknown344 = (Unknown33C - total) * 0.5f;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AA268__16cBackdropOverlay);
#ifdef SKIP_ASM
void cBackdropOverlay::func_001AA268()
{
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    graphics->func_001E9418(3);
    graphics->func_001E9338(1, 0);
    int layer = graphics->func_001E9448();
    graphics->func_001E9458(0x12);
    float left = 320.0f - Unknown33C * 0.5f;
    float top = 240.0f - Unknown340 * 0.5f;
    func_001A9BB8(165.0f, 0x11);
    graphics->func_001E9458(0x13);
    D_00337FE8.Colour.A = 1.0f;
    D_00337FE8.Colour.R = 1.0f;
    D_00337FE8.Colour.G = 1.0f;
    D_00337FE8.Colour.B = 1.0f;
    float y = top + 20.0f;
    for (int i = 0; i < 2; i++) {
        if (!Unknown328[i]) {
            break;
        }
        float width = Unknown04->textExtent(Unknown328[i], 0, 1.0f);
        Unknown04->func_0019D568(1.0f, left + (Unknown33C - width) * 0.5f, y, Unknown328[i]);
        y += 30.0f;
    }
    float x = left + Unknown344;
    if (Unknown330) {
        func_001C0068(0x74, x, y, 0, 1.0f, 1.0f);
        x += 23.0f;
        Unknown04->func_0019D568(1.0f, x, y + 2.0f, Unknown330);
        x += Unknown04->textExtent(Unknown330, 0, 1.0f) + 40.0f - 23.0f;
    }
    if (Unknown338) {
        func_001C0068(0x72, x, y, 0, 1.0f, 1.0f);
        x += 23.0f;
        Unknown04->func_0019D568(1.0f, x, y + 2.0f, Unknown338);
        x += Unknown04->textExtent(Unknown338, 0, 1.0f) + 40.0f - 23.0f;
    }
    if (Unknown334) {
        func_001C0068(0x73, x, y, 0, 1.0f, 1.0f);
        Unknown04->func_0019D568(1.0f, x + 23.0f, y + 2.0f, Unknown334);
        Unknown04->textExtent(Unknown334, 0, 1.0f);
    }
    graphics->func_001E9458(layer);
}
#endif

void cBackdropOverlay::func_001C0050(int arg)
{
}

INCLUDE_ASM("ui/overlayman", func_001AA630__16cBackdropOverlayiffPCUsfPPCUsiiiiiPb);
#ifdef SKIP_ASM
void cBackdropOverlay::func_001AA630(int align, float x, float y, const unsigned short* title, float scale,
                                     const unsigned short** texts, int count, int selected, int picture, int arg,
                                     int animate, bool* flags)
{
    float left = x;
    float top = y;
    if (animate && flags[selected]) {
        if (D_00338208 > 1.1f || D_00338208 < 0.99f) {
            D_0033820C = -D_0033820C;
        }
        D_00338208 += D_0033820C;
    }
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    graphics->func_001E9418(3);
    graphics->func_001E9338(1, 0);
    float lineHeight = Unknown04->MaxCharHeight * scale + 4.0f;
    if (align & 0xA) {
        float total = count * lineHeight;
        if (title) {
            total += lineHeight * 1.2f + 9.0f;
        }
        if (align & 2) {
            top = y - total;
        } else {
            top = y - total * 0.5f;
        }
    }
    float width = 0.0f;
    if (title || (align & 5)) {
        for (int i = 0; i < count; i++) {
            float textWidth = Unknown04->textExtent(texts[i], 0, scale);
            if (width < textWidth) {
                width = textWidth;
            }
        }
        if (align & 1) {
            left = x - width;
        } else if (align & 4) {
            left = x - width * 0.5f;
        }
    }
    if (title) {
        float titleX = left + width * 0.5f;
        titleX -= Unknown04->textExtent(title, 0, 1.2f) * 0.5f;
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        D_00337FE8.scaleAlpha(Unknown70);
        Unknown04->func_0019D568(1.2f, titleX, top, title);
        top += Unknown04->MaxCharHeight * 1.2f + 9.0f;
    }
    if (picture >= 0) {
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        D_00337FE8.scaleAlpha(Unknown70);
        float pictureY;
        if (selected >= 0) {
            pictureY = top + lineHeight * selected + Unknown04->MaxCharHeight * scale * 0.5f;
        } else {
            pictureY = top + Unknown04->MaxCharHeight * scale * 0.5f;
        }
        func_0014EED0(func_001C0020(picture), left + -16.0f, pictureY, 0x60, 0.9f, 0.9f);
    }
    for (int i = 0; i < count; i++) {
        if (i == selected) {
            D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
            float height = Unknown04->MaxCharHeight * scale;
            float offset = (height * D_00338208 - height) * 0.5f;
            if (!flags[i]) {
                D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.4f, 0.4f, 0.4f));
            }
            D_00337FE8.scaleAlpha(Unknown70);
            Unknown04->func_0019D568(scale * D_00338208, left, top - offset, texts[i]);
        } else {
            D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
            if (!flags[i]) {
                D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.4f, 0.4f, 0.4f));
            }
            D_00337FE8.scaleAlpha(Unknown70);
            Unknown04->func_0019D568(scale, left, top, texts[i]);
        }
        top += lineHeight;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AAC08__16cBackdropOverlayi);
#ifdef SKIP_ASM
// Reads the buttons of the dialogue: 1-3 for the prompt that closed it, 0 while it is open.
int cBackdropOverlay::func_001AAC08(int pad)
{
    int buttons = func_001A8688(-1);
    if (Unknown338 != 0 && (buttons & 0x40)) {
        func_001A8658();
        Unknown328[0] = 0;
        return 3;
    }
    if (Unknown334 != 0 && (buttons & 0x120)) {
        func_001A8658();
        Unknown328[0] = 0;
        return 2;
    }
    if (Unknown330 != 0 && (buttons & 0x800)) {
        func_001A8668();
        Unknown328[0] = 0;
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("ui/overlayman", __15cResultsOverlayi);
#ifdef SKIP_ASM
cResultsOverlay::cResultsOverlay()
{
    D_003384C0[0] = appText(0xE1E);
    D_003384C0[1] = appText(0xE1F);
    D_003384C0[2] = appText(0xE1E);
    Unknown3C = 0;
    Unknown40 = 0;
    Unknown44 = 0;
    Unknown48 = 0;
    Unknown4C = 0;
    Unknown50 = 0;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AAE10__15cResultsOverlayff);
#ifdef SKIP_ASM
// Lays out the 17 positions of D_00338550: the first from x, each next one a step further.
void cResultsOverlay::func_001AAE10(float x, float spacing)
{
    D_003385BC = x;
    float width = cScreenOverlay::Unknown04->MaxCharHeight * 0.85f;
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
    MEM_fill(D_0033C5C0, 0, sizeof D_0033C5C0);
    MEM_fill(D_003385C0, 0, sizeof D_003385C0);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AAEC0__15cResultsOverlayf);
#ifdef SKIP_ASM
void cResultsOverlay::func_001AAEC0(float y)
{
    float top = (480.0f - y) * 0.5f + static_cast<tOverlayPicture*>(func_001C0020(0x37))->Unknown08;
    func_001A9BB8(y, 5);
    D_00337C58->Unknown724->func_001E9458(7);
    D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.537f, 0.773f, 0.827f));
    D_00337FE8.scaleAlpha(Unknown70);
    top += 7.0f;
    cUnknownTextTable* texts = static_cast<cUnknownTextTable*>(D_00337C58->Unknown50);
    cScreenOverlay::Unknown08->func_0019D568(0.78f, 116.0f, top,
                                             func_002C5160(texts, D_0032B390.func_0016B650(D_0032B390.Roster.Unknown31C)));
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AB028__15cResultsOverlay);
#ifdef SKIP_ASM
void cResultsOverlay::func_001AB028()
{
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    graphics->func_001E9458(5);
    D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    graphics->SetTexture(-1, 0);
    graphics->func_001E9418(3);
    if (D_0032B390.Roster.Unknown320 == 3) {
        D_00337FE8.func_0019B108(286.5f, 155.0f, 3.0f, 260.0f);
    } else {
        D_00337FE8.func_0019B108(316.5f, 120.0f, 3.0f, 214.0f);
    }
}
#endif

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

INCLUDE_ASM("ui/overlayman", func_001C0058__15cResultsOverlay);
#ifdef SKIP_ASM
// 97.2%, see doc/problematic_functions.md
void cResultsOverlay::func_001C0058()
{
    float top = (480.0f - Unknown2C) * 0.5f + static_cast<tOverlayPicture*>(func_001C0020(0x37))->Unknown08;
    D_00337C58->Unknown724->func_001E9458(7);
    D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    D_00337FE8.scaleAlpha(Unknown70);
    float titleScale = 1.0f;
    if (Unknown48) {
        titleScale = 0.8f;
    }
    float titleLeft = 116.0f;
    if (D_00337C58->Unknown58 == kLanguageGerman && Unknown48) {
        titleLeft = 76.0f;
    }
    cScreenOverlay::Unknown08->func_0019D568(titleScale, titleLeft, top + 7.0f + 23.0f, D_0033C9C0);
    for (int i = 0; i < Unknown08; i++) {
        if (D_0033C5C0[i]) {
            float x;
            if (D_003384D0[i] == kResultsAlignRight || (i == 0 && Unknown4C)) {
                x = D_00338598[i + 1] - cScreenOverlay::Unknown08->textExtent(D_0033C5C0[i], 0, 0.7f);
            } else if (D_003384D0[i] == kResultsAlignLeft) {
                x = D_00338598[i];
            } else if (D_003384D0[i] == kResultsAlignCentre) {
                x = (D_00338598[i + 1] + D_00338598[i] -
                     cScreenOverlay::Unknown08->textExtent(D_0033C5C0[i], 0, 0.7f)) * 0.5f;
            }
            D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
            D_00337FE8.scaleAlpha(Unknown70);
            float shift = 0.0f;
            float scale;
            if (i == 2 && Unknown50) {
                scale = 0.6f;
                shift = 2.0f;
            } else {
                scale = 0.7f;
            }
            cScreenOverlay::Unknown08->func_0019D568(scale, x, D_003385BC + -8.0f + shift, D_0033C5C0[i]);
        }
    }
    float scale = 0.85f;
    if (D_0032B390.Roster.Unknown320 == 1 && D_0032B390.Roster.Count == 2) {
        scale = 0.8f;
    }
    for (int row = 0; row < Unknown04; row++) {
        for (int column = 0; column < Unknown08; column++) {
            bool plain = false;
            D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
            D_00337FE8.scaleAlpha(Unknown70);
            if (D_00338510[row] != kResultsColourNone || D_003384F0[column] != kResultsColourNone) {
                tResultsColour colour = D_003384F0[column];
                if (colour < D_00338510[row]) {
                    colour = D_00338510[row];
                }
                switch (colour) {
                case kResultsColourYellow:
                    D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
                    D_00337FE8.scaleAlpha(Unknown70);
                    break;
                case kResultsColourOrange:
                    D_00337FE8.Colour.A = 1.0f;
                    D_00337FE8.Colour.R = 1.0f;
                    D_00337FE8.Colour.G = 0.5f;
                    D_00337FE8.Colour.B = 0.0f;
                    D_00337FE8.scaleAlpha(Unknown70);
                    break;
                case kResultsColourWhite:
                    plain = true;
                    D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
                    D_00337FE8.scaleAlpha(Unknown70);
                    break;
                }
            }
            if (D_003385C0[column][row]) {
                cFont* font = cScreenOverlay::Unknown04;
                float x;
                switch (D_003384D0[column]) {
                case kResultsAlignCentre:
                    x = (D_00338598[column + 1] + D_00338598[column] -
                         font->textExtent(D_003385C0[column][row], 0, scale)) * 0.5f;
                    break;
                case kResultsAlignRight:
                    x = D_00338598[column + 1] - font->textExtent(D_003385C0[column][row], 0, scale);
                    break;
                case kResultsAlignLeft:
                default:
                    x = D_00338598[column];
                    break;
                }
                if (column == 0 && Unknown44 == 1) {
                    font->func_0019D568(scale, x, D_00338550[row], D_003385C0[0][row]);
                } else if (plain) {
                    font->func_0019D568(scale, x, D_00338550[row], D_003385C0[column][row]);
                } else {
                    font->func_0019D568(scale, x, D_00338550[row], D_003385C0[column][row]);
                }
            }
        }
    }
    if (Unknown34 > 0) {
        const unsigned short* texts[12];
        bool enabled[12];
        for (int i = 0; i < Unknown34; i++) {
            texts[i] = Entries[i].Unknown04;
            enabled[i] = true;
        }
        func_001AA630(3, 600.0f, (Unknown2C + 480.0f) * 0.5f - 40.0f, 0, 0.73f, texts, Unknown34, Unknown38, 0x74, 1, 1, enabled);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", __17cPauseMenuOverlayi);
#ifdef SKIP_ASM
cPauseMenuOverlay::cPauseMenuOverlay()
{
    D_00338230[0] = appText(0x1D8);
    D_00338230[1] = appText(0x1DA);
    D_00338230[2] = appText(0x1D9);
    MEM_fill(Unknown438, 0, sizeof Unknown438);
    func_001AC678();
    func_001AD198();
    Unknown7E8 = -1;
    Unknown7F8.Font = reinterpret_cast<cFont*>(D_00337C58->Unknown60);
    D_0032B390.Unknown3704 = false;
    D_0032B390.Unknown3708 = 0;
    D_0032B390.Unknown370C = 0;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001C0050__17cPauseMenuOverlayi);
#ifdef SKIP_ASM
void cPauseMenuOverlay::func_001C0050(int arg)
{
    cBackdropOverlay::func_001C0050(arg);
    func_001AC410(0);
    func_001A89B0(0x40, 0.0f);
    func_001A89B0(2, 0.88f);
    func_001A8AD8(2, 0.0f);
    func_001A8B70(2, 0.0f);
    Unknown7EC = 1;
    Unknown7F4 = reinterpret_cast<tAIUnknownSlotInfo*>(D_0032B390.func_00163F18(D_00337C58->Unknown730->Unknown38->Unknown0C))->func_001641F8();
    if (Unknown7F4 == -1 || Unknown7F4 >= 30) {
        Unknown7F4 = func_00164110(5);
    }
    tPauseMenuPage* page = &Unknown438[1];
    for (int i = 0; i < page->Unknown018; i++) {
        tPauseMenuEntry* entry = &page->Entries[i];
        switch (entry->Unknown00) {
        case 14:
            entry->Unknown08 = static_cast<int>(D_00343050->GetCurrSetVolume(0) * 50.0f);
            break;
        case 15:
            entry->Unknown08 = static_cast<int>(D_00343050->GetCurrSetVolume(1) * 50.0f);
            break;
        case 16:
            entry->Unknown08 = static_cast<int>(D_00343050->GetCurrSetVolume(2) * 50.0f);
            break;
        case 19:
            entry->Unknown08 = static_cast<int>(D_00343050->GetCurrSetVolume(4) * 50.0f);
            break;
        case 21:
            entry->Unknown08 = static_cast<int>(D_00343050->GetCurrSetVolume(3) * 50.0f);
            break;
        case 13:
            entry->Unknown08 = D_00343050->CurrentSong;
            break;
        case 8:
            entry->Unknown08 = static_cast<int>(D_00337C58->func_0017B970() * 50.0f);
            break;
        case 9:
            entry->Unknown08 = func_0017F158(D_00337C58->Unknown730);
            break;
        case 10:
            entry->Unknown08 = D_00337C58->Unknown730->func_0017F190();
            break;
        case 11:
            entry->Unknown08 = func_00181470(0)->func_00173E08();
            break;
        case 12:
            entry->Unknown08 = func_00181470(1)->func_00173E08();
            break;
        default:
            entry->Unknown08 = 0;
            break;
        }
    }
    Unknown7F0 = 0;
    Unknown430 = 0;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001C0060__17cPauseMenuOverlay);
#ifdef SKIP_ASM
void cPauseMenuOverlay::func_001C0060()
{
    tPauseMenuPage* page = Unknown7E0[Unknown7E8];
    if (Unknown328[0]) {
        func_001AA268();
        return;
    }
    if (Unknown430 == 2) {
        return;
    }
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    float base = 100.0f;
    if (Unknown7E8 == 0) {
        base = 95.0f;
    }
    float height = page->Unknown018 * (Unknown04->MaxCharHeight * 0.92f + 4.0f) + base;
    if (Unknown7F0) {
        height += 120.0f;
    }
    func_001A9BB8(height, 0xE);
    graphics->func_001E9458(0x10);
    if (page->Unknown118) {
        (this->*page->Unknown118)();
    }
    float y = (height + 480.0f) * 0.5f - 40.0f;
    const unsigned short* prompt = appText(0x1D7);
    bool enabled = true;
    if (cBackdropOverlay::Unknown34 == Unknown2C) {
        func_001AA630(3, 600.0f, y, 0, 0.73f, &prompt, 1, -1, 0x73, 1, 0, &enabled);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001C0058__17cPauseMenuOverlay);
#ifdef SKIP_ASM
void cPauseMenuOverlay::func_001C0058()
{
    if (Unknown328[0] == 0) {
        if (Unknown430 == 2) {
            func_001CF628();
        } else {
            tPauseMenuPage* page = Unknown7E0[Unknown7E8];
            if (page->Unknown120) {
                (this->*page->Unknown120)();
            }
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A88F8__17cPauseMenuOverlay);
#ifdef SKIP_ASM
void cPauseMenuOverlay::func_001A88F8()
{
    cBackdropOverlay::func_001A88F8();
    if (Unknown430 == 2) {
        update();
        if (isManagerDone()) {
            if (isManagerSaved()) {
                D_0032B390.Unknown3704 = true;
                D_0032B390.func_00161A98();
                D_0032B390.func_00161840();
                D_0032B390.Unknown3260 = 2;
                D_00337C58->Unknown730->Unknown54 = 1;
            }
            Unknown430 = 0;
            ManagerLoseState();
            return;
        }
    } else if (Unknown328[0] != 0) {
        int result = func_001AAC08(-1);
        if (result == 0) {
            return;
        }
        if (result == 3 && Unknown430 != 1) {
            return;
        }
        if (result == 2) {
            Unknown430 = 0;
            return;
        }
        if (result == 1 && Unknown430 == 1) {
            Unknown430 = 2;
            for (int i = 0; i < 4; i++) {
                D_0032B390.func_00165400(D_0032B390.func_00166580(i));
            }
            Unknown434 = 0x1C4;
            ManagerGainState();
            writeSetSize(0x27D4);
            writeSetFileType(1);
            ManagerStart();
            return;
        }
        if (Unknown7EC != 0) {
            D_0032B390.Unknown3704 = true;
            D_0032B390.func_00161A98();
            D_0032B390.func_00161840();
            D_0032B390.Unknown3260 = 2;
            D_00337C58->Unknown730->Unknown54 = 1;
        } else {
            for (int i = 0; i < 4; i++) {
                D_0032B390.func_00165400(D_0032B390.func_00166580(i));
            }
            if (D_00337C58->Unknown730->LessonMan != 0) {
                D_00337C58->Unknown730->LessonMan->func_0014B638();
            } else {
                D_00337C58->Unknown730->func_00180A10();
            }
        }
        func_001AC580();
        return;
    } else {
        tPauseMenuPage* page = Unknown7E0[Unknown7E8];
        if (page->Unknown110) {
            (this->*page->Unknown110)();
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AC410__17cPauseMenuOverlayi);
#ifdef SKIP_ASM
void cPauseMenuOverlay::func_001AC410(int index)
{
    if (Unknown7E8 >= 0) {
        tPauseMenuPage* page = Unknown7E0[Unknown7E8];
        if (page->Unknown130) {
            (this->*page->Unknown130)(0);
        }
    }
    Unknown7E8++;
    Unknown7E0[Unknown7E8] = &Unknown438[index];
    if (Unknown7E8 == 0) {
        D_00343050->PauseAudio();
        D_00343050->func_00215458();
    }
    tPauseMenuPage* page = Unknown7E0[Unknown7E8];
    page->Unknown014 = 0;
    if (page->Unknown128) {
        (this->*page->Unknown128)();
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AC580__17cPauseMenuOverlay);
#ifdef SKIP_ASM
void cPauseMenuOverlay::func_001AC580()
{
    tPauseMenuPage* page = Unknown7E0[Unknown7E8];
    if (page->Unknown130) {
        (this->*page->Unknown130)(1);
    }
    Unknown7E8--;
    if (Unknown7E8 < 0) {
        D_00337C58->Unknown730->Unknown38->func_001A7860(6, -1);
        if (D_00337C58->Unknown730->Unknown54 != 1) {
            D_00343050->ResumeAudio();
            return;
        }
    } else {
        D_00343050->func_00225240();
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AC678__17cPauseMenuOverlay);
#ifdef SKIP_ASM
void cPauseMenuOverlay::func_001AC678()
{
    tPauseMenuPage* page = &Unknown438[0];
    page->Unknown10C = appText(0xE63);
    page->Entries[0].Set(1, 0, 0, 0, appText(0x1DB));
    page->Entries[1].Set(4, 0, 0, 0, appText(0x1E0));
    page->Entries[2].Set(5, 0, 0, 0, appText(0x1DD));
    page->Entries[3].Set(7, 0, 0, 0, appText(0x1DE));
    page->Entries[4].Set(6, 0, 0, 0, appText(0x1EF));
    page->Unknown018 = 5;
    page->Unknown110 = &cPauseMenuOverlay::func_001ACE00;
    page->Unknown118 = &cPauseMenuOverlay::func_001AC7E0;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AC7E0__17cPauseMenuOverlay);
#ifdef SKIP_ASM
void cPauseMenuOverlay::func_001AC7E0()
{
    tPauseMenuPage* page = &Unknown438[0];
    const unsigned short* texts[12];
    bool enabled[12];
    for (int i = 0; i < page->Unknown018; i++) {
        texts[i] = page->Entries[i].Unknown14;
        enabled[i] = true;
    }
    D_00337C58->Unknown724->func_001E9458(0x10);
    float top = (480.0f - Unknown2C) * 0.5f;
    if (Unknown7F0) {
        int id = D_00337C58->Unknown730->Unknown38->Unknown0C;
        tAIUnknownSlotInfo* info = reinterpret_cast<tAIUnknownSlotInfo*>(D_0032B390.func_00163F18(id));
        int level = info->func_00164060();
        if (level == 6) {
            level = 5;
        }
        int rider = D_0032B390.func_00164330(id);
        func_001AA630(8, 233.0f, top + 95.0f, 0, 0.92f, texts, page->Unknown018, page->Unknown014, -1, 1, 0, enabled);
        func_001A9928(page->Unknown10C, 0x10, top + -8.0f);
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        Unknown08->func_0019D3F0(0.9f, 40.0f, 242.0f, (D_00331EA8 + rider)->Unknown04);
        unsigned short title[16];
        func_0017CE38(title, appText(0xE64), level + 1);
        Unknown08->func_0019D770(0.9f, 320.0f, 242.0f, title);
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        unsigned short number[32];
        func_0017CE38(number, appText(0xEA7), Unknown7F4 + 1);
        Unknown08->func_0019D770(0.76f, 550.0f, 245.0f, number);
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        char name[0x100];
        gGenTrickName(name, &func_00154638(rider, Unknown7F4)->Name);
        if (static_cast<unsigned int>(func_002FD260(name)) < 50) {
            Unknown04->func_0019D6E0(0.8f, 320.0f, 273.0f, name);
        } else {
            Unknown04->func_0019D6E0(0.8f * 0.87f, 320.0f, 275.0f, name);
        }
        cPlayer* player = D_00337C58->Unknown730->Unknown1C->func_001148E8(id);
        Unknown7F8.func_00154688(player->Unknown870, rider, Unknown7F4);
        Unknown7F8.func_00154B18(player->Unknown870, 320.0f, 303.0f);
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        if (func_00164110(level) < Unknown7F4) {
            func_001C0068(0x2B, 30.0f, 282.0f, 0, 1.0f, 1.0f);
        }
        if (Unknown7F4 < func_00164110(level + 1) - 1) {
            func_001C0068(0x2C, 598.0f, 282.0f, 0, 1.0f, 1.0f);
        }
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.9804f, 0.7843f, 0.1686f));
        if (info->func_00164258(Unknown7F4)) {
            Unknown04->func_0019D770(0.8f, 320.0f, 330.0f, appText(0xC93));
        }
    } else {
        func_001AA630(8, 233.0f, 240.0f, 0, 0.92f, texts, page->Unknown018, page->Unknown014, 0x74, 1, 1, enabled);
        func_001A9928(page->Unknown10C, 0x10, top + -8.0f);
    }
}
#endif

INCLUDE_RODATA("ui/overlayman", D_0038E328);

INCLUDE_RODATA("ui/overlayman", D_0038E330);

INCLUDE_ASM("ui/overlayman", func_001ACE00__17cPauseMenuOverlay);
#ifdef SKIP_ASM
void cPauseMenuOverlay::func_001ACE00()
{
    tPauseMenuPage* page = &Unknown438[0];
    int buttons = func_001A8688(-1);
    if (buttons & 0x120) {
        func_001A8658();
        if (Unknown7F0) {
            Unknown7F0 = 0;
            return;
        }
        func_001AC580();
        return;
    }
    if (Unknown7F0) {
        int level = reinterpret_cast<tAIUnknownSlotInfo*>(D_0032B390.func_00163F18(D_00337C58->Unknown730->Unknown38->Unknown0C))->func_00164060();
        if (level == 6) {
            level = 5;
        }
        if (buttons & 0x100008) {
            if (func_00164110(level) < Unknown7F4) {
                func_001A8648();
                Unknown7F4--;
            }
        } else if (buttons & 0x80004) {
            if (Unknown7F4 < func_00164110(level + 1) - 1) {
                func_001A8648();
                Unknown7F4++;
            }
        }
    } else if (buttons & 0x20001) {
        func_001A8648();
        page->Unknown014--;
        if (page->Unknown014 < 0) {
            page->Unknown014 = page->Unknown018 - 1;
        }
    } else if (buttons & 0x40002) {
        func_001A8648();
        page->Unknown014++;
        if (page->Unknown014 == page->Unknown018) {
            page->Unknown014 = 0;
        }
    } else if (buttons & 0x800) {
        func_001A8668();
        switch (page->Entries[page->Unknown014].Unknown00) {
        case 1:
            func_001AC580();
            break;
        case 4:
            Unknown7EC = 0;
            Unknown430 = 0;
            func_001AA090(appText(0x146), 0, appText(0x1D6), 0, appText(0x188));
            break;
        case 5:
            func_001AC410(1);
            break;
        case 6:
            Unknown7F0 = 1;
            break;
        case 7:
            Unknown7EC = 1;
            if (D_0032B390.func_00161928()) {
                Unknown430 = 1;
                func_001AA090(appText(0x1BC), 0, appText(0x1D6), appText(0x188), appText(0x154));
            } else {
                Unknown430 = 0;
                func_001AA090(appText(0x146), 0, appText(0x1D6), 0, appText(0x188));
            }
            break;
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AD198__17cPauseMenuOverlay);
#ifdef SKIP_ASM
void cPauseMenuOverlay::func_001AD198()
{
    tPauseMenuPage* page = &Unknown438[1];
    const unsigned short* title = appText(0xEB9);
    const unsigned short* text8 = appText(0x1E3);
    appText(0x1E5);
    const unsigned short* text9 = appText(0x1E4);
    const unsigned short* textB = appText(0x1E1);
    const unsigned short* textC = appText(0x1E2);
    const unsigned short* textD = appText(0x1E9);
    const unsigned short* textE = appText(0x1E6);
    const unsigned short* text10 = appText(0x1EA);
    const unsigned short* text13 = appText(0x1E8);
    const unsigned short* textF = appText(0x1E7);
    const unsigned short* text15 = appText(0xC99);
    page->Unknown10C = title;
    int line = 0;
    page->Entries[line].Set(8, 0, 0x32, 0, text8);
    line++;
    page->Entries[line].Set(9, 0, 3, 1, text9);
    line++;
    if (D_00337C58->Unknown730->Unknown298 > 0) {
        Unknown04->textExtent(appText(0x14C), 0, 0.8f);
        Unknown04->textExtent(appText(0x14E), 0, 0.8f);
        Unknown04->textExtent(appText(0x14A), 0, 0.8f);
        Unknown04->textExtent(appText(0x14D), 0, 0.8f);
        page->Entries[line].Set(0xB, 0, 0, 1, textB);
        line++;
        if (D_00337C58->Unknown730->Unknown298 >= 2) {
            page->Entries[line].Set(0xC, 0, 0, 1, textC);
            line++;
        }
    }
    int songs = D_00343050->func_00225588();
    D_00343050->func_002255C0(0);
    for (int i = 0; i < songs; i++) {
        Unknown04->textExtent(D_00343050->SongNames[D_00343050->CurrentSong], 0, 0.8f);
        D_00343050->func_00225660();
    }
    D_00343050->func_002255C0(0);
    page->Entries[line].Set(0xD, 0, songs, 1, textD);
    line++;
    page->Entries[line].Set(0xE, 0, 0x32, 0, textE);
    line++;
    page->Entries[line].Set(0x10, 0, 0x32, 0, text10);
    line++;
    page->Entries[line].Set(0x13, 0, 0x32, 0, text13);
    line++;
    page->Entries[line].Set(0xF, 0, 0x32, 0, textF);
    line++;
    page->Entries[line].Set(0x15, 0, 0x32, 0, text15);
    line++;
    page->Unknown018 = line;
    page->Unknown110 = &cPauseMenuOverlay::func_001ADD28;
    page->Unknown118 = &cPauseMenuOverlay::func_001AD628;
}
#endif

INCLUDE_RODATA("ui/overlayman", D_0038E380);

INCLUDE_RODATA("ui/overlayman", D_0038E388);

INCLUDE_ASM("ui/overlayman", func_001AD628__17cPauseMenuOverlay);
#ifdef SKIP_ASM
void cPauseMenuOverlay::func_001AD628()
{
    tPauseMenuPage* page = &Unknown438[1];
    D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    D_00337FE8.scaleAlpha(Unknown70);
    // The column of the values, for five draws. Retail loads it again for each of two calls in one block, where it shares
    // 135.0f and 0.55f: that points to a variable. 95.7% with 305.0f in every call.
    float x = 305.0f;
    float inset = 3.0f;
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    graphics->func_001E9418(3);
    graphics->func_001E9338(1, 0);
    graphics->func_001E9458(0x10);
    func_001A9928(page->Unknown10C, 0x10, (480.0f - Unknown2C) * 0.5f - 8.0f);
    float lineHeight = Unknown04->MaxCharHeight * 0.8f + 6.0f;
    float barHeight = static_cast<tOverlayPicture*>(func_001C0020(0x56))->Unknown08;
    float barWidth = static_cast<tOverlayPicture*>(func_001C0020(0x56))->Unknown04;
    float y = 240.0f - lineHeight * page->Unknown018 * 0.5f;
    for (int i = 0; i < page->Unknown018; i++) {
        tPauseMenuEntry* entry = &page->Entries[i];
        float width = 135.0f;
        if (i == page->Unknown014) {
            D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        } else {
            D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        }
        D_00337FE8.scaleAlpha(Unknown70);
        Unknown04->func_0019D868(0.8f, 264.0f, y, entry->Unknown14);
        Unknown04->func_0019D800(0.8f, 270.0f, y, ":");
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        D_00337FE8.scaleAlpha(Unknown70);
        switch (entry->Unknown00) {
        case 9:
            Unknown04->func_0019D568(0.8f, x, y, D_00338230[entry->Unknown08]);
            width = Unknown04->textExtent(D_00338230[entry->Unknown08], 0, 0.8f);
            break;
        case 13: {
            const char* name = D_00343050->SongNames[D_00343050->CurrentSong];
            Unknown04->func_0019D3F0(0.8f, x, y, name);
            width = Unknown04->textExtent(name, 0, 0.8f);
            break;
        }
        case 11:
        case 12: {
            unsigned short text[32];
            if (entry->Unknown08 == 2) {
                func_0017CC80(text, appText(0x14C));
            } else if (entry->Unknown08 == 3) {
                func_0017CC80(text, appText(0x14E));
            } else if (entry->Unknown08 == 1) {
                func_0017CC80(text, appText(0x14D));
            } else if (entry->Unknown08 == 0) {
                func_0017CC80(text, appText(0x14A));
            } else {
                func_0017CC80(text, appText(0x14D));
            }
            width = Unknown04->textExtent(text, 0, 0.8f);
            Unknown04->func_0019D568(0.8f, x, y, text);
            break;
        }
        }
        if (!entry->Unknown10) {
            float filled = static_cast<float>(entry->Unknown08) / entry->Unknown0C;
            D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
            graphics->func_001E9458(0x10);
            func_001C0068(0x56, x, y + inset, 0, 135.0f / barWidth, 0.55f);
            graphics->func_001E9458(0x11);
            void* bar = func_001C0020(0x57);
            func_001FC728(bar, x, y + inset, filled * 135.0f, barHeight * 0.55f, 0, filled, 1.0f);
        }
        if (i == page->Unknown014) {
            D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
            D_00337FE8.scaleAlpha(Unknown70);
            func_001C0068(0x2B, 282.0f, y + 1.0f, 0, 0.8f, 0.8f);
            func_001C0068(0x2C, width + 305.0f + 5.0f, y + 1.0f, 0, 0.8f, 0.8f);
        }
        y += lineHeight;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001ADD28__17cPauseMenuOverlay);
#ifdef SKIP_ASM
// The options page: moves between its lines and changes the value of the chosen one.
void cPauseMenuOverlay::func_001ADD28()
{
    tPauseMenuPage* page = &Unknown438[1];
    int pressed = func_001A8688(-1);
    int held = func_001A87A0(-1);
    if (pressed & 0x20) {
        func_001A8658();
        func_001AC580();
        return;
    }
    if (pressed & 0x100) {
        func_001A8658();
        while (Unknown7E8 >= 0) {
            func_001AC580();
        }
    } else if (held & 0x18000C) {
        tPauseMenuEntry* entry = &page->Entries[page->Unknown014];
        if (entry->Unknown0C > 0) {
            if (entry->Unknown10) {
                if (held & 0x80004) {
                    if (entry->Unknown08 < entry->Unknown0C - 1) {
                        entry->Unknown08++;
                    } else {
                        entry->Unknown08 = 0;
                    }
                } else if (entry->Unknown08 > 0) {
                    entry->Unknown08--;
                } else {
                    entry->Unknown08 = entry->Unknown0C - 1;
                }
            } else if (held & 0x80004) {
                if (entry->Unknown08 < entry->Unknown0C) {
                    entry->Unknown08++;
                }
            } else if (entry->Unknown08 > 0) {
                entry->Unknown08--;
            }
        }
        switch (entry->Unknown00) {
        case 14: {
            if (held & 0x80004) {
                D_00343050->IncCurrVolume(0);
            } else {
                D_00343050->DecCurrVolume(0);
            }
            int value = static_cast<int>(D_00343050->GetCurrSetVolume(0) * 50.0f);
            if (entry->Unknown08 != value) {
                D_00343050->func_00212E98(0);
            }
            entry->Unknown08 = value;
            D_0032B390.getOptions()->Unknown1650 = D_00343050->GetCurrSetVolume(0);
            break;
        }
        case 15: {
            if (held & 0x80004) {
                D_00343050->IncCurrVolume(1);
            } else {
                D_00343050->DecCurrVolume(1);
            }
            int value = static_cast<int>(D_00343050->GetCurrSetVolume(1) * 50.0f);
            if (entry->Unknown08 != value) {
                D_00343050->func_00212E98(1);
            }
            entry->Unknown08 = value;
            D_0032B390.getOptions()->Unknown1654 = D_00343050->GetCurrSetVolume(1);
            break;
        }
        case 16: {
            if (held & 0x80004) {
                D_00343050->IncCurrVolume(2);
            } else {
                D_00343050->DecCurrVolume(2);
            }
            int value = static_cast<int>(D_00343050->GetCurrSetVolume(2) * 50.0f);
            if (entry->Unknown08 != value) {
                D_00343050->func_00212E98(2);
            }
            entry->Unknown08 = value;
            D_0032B390.getOptions()->Unknown1658 = D_00343050->GetCurrSetVolume(2);
            break;
        }
        case 19: {
            if (held & 0x80004) {
                D_00343050->IncCurrVolume(4);
            } else {
                D_00343050->DecCurrVolume(4);
            }
            int value = static_cast<int>(D_00343050->GetCurrSetVolume(4) * 50.0f);
            if (entry->Unknown08 != value) {
                D_00343050->func_00212E98(4);
            }
            entry->Unknown08 = value;
            D_0032B390.getOptions()->Unknown1664 = D_00343050->GetCurrSetVolume(4);
            break;
        }
        case 21: {
            if (held & 0x80004) {
                D_00343050->IncCurrVolume(3);
            } else {
                D_00343050->DecCurrVolume(3);
            }
            int value = static_cast<int>(D_00343050->GetCurrSetVolume(3) * 50.0f);
            if (entry->Unknown08 != value) {
                D_00343050->func_00212E98(3);
            }
            entry->Unknown08 = value;
            D_0032B390.getOptions()->Unknown1660 = D_00343050->GetCurrSetVolume(3);
            break;
        }
        case 13:
            D_00343050->func_00213D60();
            if (held & 0x80004) {
                D_00343050->func_00225660();
            } else {
                D_00343050->func_00225618();
            }
            D_00343050->func_00215220();
            break;
        case 8:
            D_00337C58->func_0017B980(entry->Unknown08 / 50.0f);
            func_001A8668();
            break;
        case 9:
            D_00337C58->Unknown730->func_0017F168(entry->Unknown08);
            func_001A8668();
            break;
        case 10:
            D_00337C58->Unknown730->func_0017F1A0(entry->Unknown08 != 0);
            func_001A8668();
            break;
        case 11:
        case 12: {
            int view = 0;
            if (entry->Unknown00 == 12) {
                view = 1;
            }
            func_00181470(view)->func_00173E70(!(held & 0x80004));
            func_00181470(view)->func_00177078();
            entry->Unknown08 = func_00181470(view)->func_00173E08();
            if (entry->Unknown00 == 11) {
                D_0032B390.Options.Unknown16A0[0] = entry->Unknown08;
            } else if (entry->Unknown00 == 12) {
                D_0032B390.Options.Unknown16A0[1] = entry->Unknown08;
            }
            func_001A8668();
            break;
        }
        default:
            func_001A8668();
            break;
        }
    } else if (pressed & 0x20001) {
        func_001A8648();
        page->Unknown014--;
        if (page->Unknown014 < 0) {
            page->Unknown014 = page->Unknown018 - 1;
        }
    } else if (pressed & 0x40002) {
        func_001A8648();
        page->Unknown014++;
        if (page->Unknown014 == page->Unknown018) {
            page->Unknown014 = 0;
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001C0050__17cCountdownOverlayi);
#ifdef SKIP_ASM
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
        D_00337FE8.Colour.A = alpha;
        D_00337FE8.Colour.R = 0.2f;
        D_00337FE8.Colour.G = 1.0f;
        D_00337FE8.Colour.B = 0.2f;
        float y = 215.0f - (Unknown34 - 1.0f) * 13.0f;
        float scale = Unknown34 * 3.5f;
        Unknown08->func_0019D770(scale, 320.0f, y, appText(0xEAF));
    } else {
        D_00337FE8.Colour.A = 1.0f;
        D_00337FE8.Colour.R = 0.2f;
        D_00337FE8.Colour.G = 1.0f;
        D_00337FE8.Colour.B = 0.2f;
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
void cPopAsyncLoadOverlay::func_001C0060()
{
    D_00337C58->Unknown724->func_001E9458(0x13);
    cFont* font = D_00337C58->Unknown60;
    float width =
        600.0f - font->textExtent(func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x175), 0, 1.0f);
    D_00337FE8.Colour.A = 1.0f;
    D_00337FE8.Colour.R = 1.0f;
    D_00337FE8.Colour.G = 1.0f;
    D_00337FE8.Colour.B = 1.0f;
    font->func_0019D568(1.0f, width, 440.0f,
                        func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x175));
    func_00250D60(Unknown2C * (1.0f / 120.0f) * EA::Math::kPi);
    D_00337FE8.Colour.A = 1.0f;
    D_00337FE8.Colour.R = 1.0f;
    D_00337FE8.Colour.G = 1.0f;
    D_00337FE8.Colour.B = 1.0f;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001C0058__20cPopAsyncLoadOverlay);

INCLUDE_ASM("ui/overlayman", func_001C0050__17cPopFinishOverlayi);
#ifdef SKIP_ASM
void cPopFinishOverlay::func_001C0050(int arg)
{
    if (arg < 0) {
        arg = 0;
    }
    Entries[arg].Unknown04 = 8;
    Entries[arg].Unknown08 = true;
    Entries[arg].Unknown38 = 0.0f;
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
#ifdef SKIP_ASM
void cPopFinishOverlay::func_001A88F8()
{
    if (D_00337C58->Unknown730->Unknown38->func_001A77F8()) {
        return;
    }
    for (int i = 0; i < 2; i++) {
        if (Entries[i].Unknown08) {
            Entries[i].Unknown04--;
            if (Entries[i].Unknown04 == 0) {
                Entries[i].Unknown08 = false;
                Entries[i].Unknown00 = false;
                Entries[i].Unknown0C = false;
                Entries[i].Unknown16[0] = 0;
                switch (D_0032B390.Roster.Unknown320) {
                case 3:
                case 5: {
                    cBoarder* boarder = reinterpret_cast<cBoarder*>(D_00337C58->Unknown730->func_00181D40(i)->Unknown14);
                    int score = boarder->Unknown5820.Unknown74.Unknown7C;
                    if (!(static_cast<float>(boarder->Unknown418) <= 0.0f)) {
                        func_0017CE70(Entries[i].Unknown16, "%d", score);
                        const tAIUnknownRoster* roster = D_0032B390.getRoster();
                        if (roster->Count < 2) {
                            switch (func_0016BAA8(score, roster->Unknown31C)) {
                            case 0:
                                Entries[i].Unknown14[0] = '1';
                                Entries[i].Unknown10 = 0x29;
                                Entries[i].Unknown00 = true;
                                break;
                            case 1:
                                Entries[i].Unknown14[0] = '2';
                                Entries[i].Unknown10 = 0x28;
                                Entries[i].Unknown00 = true;
                                break;
                            case 2:
                                Entries[i].Unknown14[0] = '3';
                                Entries[i].Unknown10 = 0x27;
                                Entries[i].Unknown00 = true;
                                break;
                            default:
                                Entries[i].Unknown14[0] = 0;
                                Entries[i].Unknown10 = -1;
                                break;
                            }
                        }
                    }
                    break;
                }
                case 9: {
                    cBoarder* boarder = reinterpret_cast<cBoarder*>(D_00337C58->Unknown730->func_00181D40(i)->Unknown14);
                    Entries[i].Unknown00 = true;
                    func_001A6BA0(boarder->func_0011F2A0(), Entries[i].Unknown16);
                    break;
                }
                case 2:
                case 4: {
                    if (D_0032B390.Roster.Unknown320 == 2 || (D_0032B390.Roster.Unknown320 == 4 && D_0032B390.func_001635B0() == 2)) {
                        Entries[i].Unknown00 = true;
                    }
                    cBoarder* boarder = reinterpret_cast<cBoarder*>(D_00337C58->Unknown730->func_00181D40(i)->Unknown14);
                    int place = boarder->Unknown110;
                    int medal = func_0016BB58(place);
                    Entries[i].Unknown14[0] = place + '1';
                    switch (medal) {
                    case 0:
                        Entries[i].Unknown10 = 0x29;
                        break;
                    case 1:
                        Entries[i].Unknown10 = 0x28;
                        break;
                    case 2:
                        Entries[i].Unknown10 = 0x27;
                        break;
                    default:
                        Entries[i].Unknown10 = -1;
                        break;
                    }
                    func_001A6BA0(boarder->func_0011F2A0(), Entries[i].Unknown16);
                    break;
                }
                case 7:
                    Entries[i].Unknown00 = false;
                    Entries[i].Unknown0C = true;
                    break;
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001C0060__17cPopFinishOverlay);
#ifdef SKIP_ASM
void cPopFinishOverlay::func_001C0060()
{
    if (D_00337C58->Unknown730->Unknown38->func_001A77F8()) {
        return;
    }
    if (D_00337C58->Unknown730->Unknown38->func_001A7BE0()->Flags) {
        return;
    }
    int view = D_00337C58->Unknown730->CurrentView;
    if (Entries[view].Unknown04 > 0) {
        return;
    }
    Entries[view].Unknown38 += 0.05f;
    if (Entries[view].Unknown38 > 1.0f) {
        Entries[view].Unknown38 = 1.0f;
    }
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    graphics->func_001E9478(0, 2, 0.0f);
    graphics->func_001E9418(3);
    graphics->func_001E9458(0xD);
    if (Entries[view].Unknown00) {
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        D_00337FE8.scaleAlpha(Entries[view].Unknown38);
        if (Entries[view].Unknown10 != -1) {
            float y = 217.0f;
            if (D_0032B390.Options.Unknown16B8 == 3) {
                y = 211.0f;
            }
            func_001C0068(Entries[view].Unknown10, 72.0f, y, 0, 1.3f, 1.3f);
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001C0058__17cPopFinishOverlay);
#ifdef SKIP_ASM
void cPopFinishOverlay::func_001C0058()
{
    int view = D_00337C58->Unknown730->CurrentView;
    if (Entries[view].Unknown04 > 0) {
        return;
    }
    tAIUnknownRoster* roster = D_0032B390.getRoster();
    if (roster->Unknown320 == 7 && Entries[view].Unknown0C) {
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        D_00337FE8.scaleAlpha(Entries[view].Unknown38);
        if (Entries[view].Unknown38 != 0.0f) {
            D_00337C58->Unknown724->func_001E9458(7);
        }
        Unknown08->func_0019D770(2.1f, 320.0f, 158.0f, appText(0xE43));
        D_003CE368[view] = reinterpret_cast<cBoarder*>(D_00337C58->Unknown730->func_00181D40(view)->Unknown14)->func_0011EA28();
        unsigned short score[24];
        func_001A6C90(D_003CE368[view], score);
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        D_00337FE8.scaleAlpha(Entries[view].Unknown38);
        Unknown08->func_0019D868(1.05f, 305.0f, 220.0f, score);
        D_0032B390.func_00163468(2, roster->Unknown31C);
        int difference = D_003CE368[view] - roster->Unknown32C;
        unsigned short text[24];
        func_001A6C90(difference, text);
        if (difference >= 0) {
            D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 0.0f, 0.0f));
            unsigned short plus[24];
            func_0017CE70(plus, "+%s", text);
            D_00337FE8.scaleAlpha(Entries[view].Unknown38);
            Unknown08->func_0019D568(0.90000004f, 335.0f, 223.0f, plus);
        } else {
            D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.0f, 1.0f, 0.0f));
            D_00337FE8.scaleAlpha(Entries[view].Unknown38);
            Unknown08->func_0019D568(0.90000004f, 335.0f, 223.0f, text);
        }
        return;
    }
    if (!Entries[view].Unknown00) {
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        D_00337FE8.scaleAlpha(Entries[view].Unknown38);
        cBoarder* boarder = reinterpret_cast<cBoarder*>(D_00337C58->Unknown730->func_00181D28()->Unknown14);
        if (boarder->Unknown418 <= 0) {
            Unknown08->func_0019D770(2.1f, 320.0f, 225.0f, appText(0xE5B));
        } else {
            Unknown08->func_0019D770(2.1f, 320.0f, 225.0f, appText(0xE43));
        }
    } else if (Entries[view].Unknown14[0]) {
        unsigned short text[24];
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        D_00337FE8.scaleAlpha(Entries[view].Unknown38);
        int suffix;
        switch (Entries[view].Unknown14[0]) {
        case '1':
            suffix = 0xE44;
            break;
        case '2':
            suffix = 0xE54;
            break;
        case '3':
            suffix = 0xE58;
            break;
        default:
            suffix = 0xE45;
            break;
        }
        func_0017CE70(text, "%c%s %s", Entries[view].Unknown14[0], appText(suffix), appText(0xE4F));
        float scale = 2.0f;
        if (D_0032B390.Options.Unknown16B8 == 3) {
            scale = 1.76f;
        }
        Unknown08->func_0019D568(scale, 175.0f, 225.0f, text);
    }
    if (Entries[view].Unknown16[0]) {
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        D_00337FE8.scaleAlpha(Entries[view].Unknown38);
        Unknown08->func_0019D770(1.0f, 320.0f, 185.0f, Entries[view].Unknown16);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001C0060__17cBlackFadeOverlay);
#ifdef SKIP_ASM
// Darkens or lightens the view while its rider asks for it, in a replay only for the riders the replay has.
void cBlackFadeOverlay::func_001C0060()
{
    cGame* game = D_00337C58->Unknown730;
    tGameView& view = game->Views[game->CurrentView];
    cBoarder* rider = reinterpret_cast<cBoarder*>(view.Unknown14);
    if (rider->Unknown44C > 0.0f) {
        cReplay* replay = game->Unknown40;
        if (!replay || !replay->isPlayback() || replay->func_00193CE0(rider)) {
            cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
            graphics->func_001E9458(0xB);
            graphics->SetTexture(-1, 0);
            graphics->func_001E9418(3);
            D_00337FE8.Colour.A = rider->Unknown44C;
            D_00337FE8.Colour.R = 1.0f;
            D_00337FE8.Colour.G = 1.0f;
            D_00337FE8.Colour.B = 1.0f;
            graphics->func_001E94E8(0);
            D_00337FE8.func_0019B108(0.0f, 0.0f, 640.0f, 480.0f);
            graphics->func_001E94E8(1);
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", __19cRaceResultsOverlayi);
#ifdef SKIP_ASM
cRaceResultsOverlay::cRaceResultsOverlay()
{
    D_003384B0[0] = appText(0xE52);
    D_003384B0[1] = appText(0xE55);
    D_003384B0[2] = appText(0xE42);
    for (int i = 0; i < 4; i++) {
        MEM_fill(D_003382D0[i].Unknown08, 0, sizeof D_003382D0[i].Unknown08);
        D_003382D0[i].Unknown00 = i;
    }
    Unknown44 = 1;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001C0050__19cRaceResultsOverlayi);
#ifdef SKIP_ASM
void cRaceResultsOverlay::func_001C0050(int arg)
{
    cSaveOverlay::func_001C0050(arg);
    func_001AAE88();
    MEM_fill(Unknown20, 0, sizeof(Unknown20));
    UnknownE8 = 0;
    int i;
    for (i = 0; i < 4; i++) {
        MEM_fill(D_003382D0[i].Unknown08, 0, sizeof(D_003382D0[i].Unknown08));
        UnknownD0[i] = -1;
        D_003382D0[i].Unknown04 = 0;
    }
    int mode = D_0032B390.Roster.Unknown320;
    cResultsOverlay::Unknown38 = 0;
    cResultsOverlay::Unknown34 = 0;
    Unknown10 = 0;
    Unknown08 = 0;
    Unknown0C = 0;
    if (mode == 4) {
        Unknown08 = D_0032B390.func_001618C0();
    } else {
        Unknown0C = D_0032B390.func_001618E0();
    }
    Unknown1C = 3;
    UnknownC8 = false;
    UnknownC4 = 0;
    for (i = 0; i < 16; i++) {
        D_00338510[i] = kResultsColourNone;
    }
    for (i = 0; i < 8; i++) {
        D_003384F0[i] = kResultsColourNone;
    }
    switch (D_0032B390.Roster.Unknown320) {
    case 4:
        func_001AF950();
        break;
    case 2:
    case 9:
        func_001B0188();
        break;
    case 7:
        func_001B07F8();
        break;
    case 3:
    case 5:
        func_001B0BB8();
        break;
    case 1:
        func_001B16F0();
        break;
    case 6:
        func_001B1AA8();
        break;
    }
    Unknown10 = cResultsOverlay::Unknown34;
    Unknown430 = 0;
    D_00343050->func_00231C50();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001C0048__19cRaceResultsOverlayi);
#ifdef SKIP_ASM
void cRaceResultsOverlay::func_001C0048(int arg)
{
    D_00343050->func_00228D10(0);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AF950__19cRaceResultsOverlay);
#ifdef SKIP_ASM
// 95.4%, see doc/problematic_functions.md
void cRaceResultsOverlay::func_001AF950()
{
    func_001AAE10(static_cast<tOverlayPicture*>(cBackdropOverlay::func_001C0020(0x37))->Unknown08 + 10.0f + 7.0f + 23.0f + 39.0f, 18.0f);
    func_001BFBE0(0, 81.0f);
    func_001BFB80(0, 83.0f);
    func_001BFB80(1, 128.0f);
    func_001BFB80(2, 200.0f);
    func_001BFB80(3, 90.0f);
    cResultsOverlay::Unknown50 = 1;
    func_001BFB50(0, kResultsAlignLeft);
    func_001BFB50(1, kResultsAlignLeft);
    func_001BFB50(2, kResultsAlignLeft);
    func_001BFB50(3, kResultsAlignRight);
    func_001BFAB0(0, appText(0xE75));
    func_001BFAB0(1, appText(0xE5D));
    func_001BFAB0(2, appText(0xE5C));
    func_001BFAB0(3, appText(0xE61));
    cResultsOverlay::Unknown08 = 4;
    cResultsOverlay::Unknown04 = D_0032B390.Roster.Count;
    tAIUnknownRoster* roster = D_0032B390.getRoster();
    tAIUnknown3264* results = D_0032B390.getResults();
    int i;
    int type = D_0032B390.func_001635B0();
    func_001BFB10(D_003384B0[type]);
    if (type == 2) {
        cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(0, appText(0x18D));
        cResultsOverlay::Unknown34++;
        if (!D_0032B390.func_00164368(D_0032B390.func_00166580(0))) {
            cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(2, appText(0x191));
            cResultsOverlay::Unknown34++;
        }
        cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(1, appText(0x190));
        cResultsOverlay::Unknown34++;
        cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(4, appText(0x193));
        cResultsOverlay::Unknown34++;
        if (!D_0032B390.func_00164368(D_0032B390.func_00166580(0))) {
            cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(3, appText(0x18E));
            cResultsOverlay::Unknown34++;
        }
        UnknownC4 = 1;
        func_001BFC10(0, 37.0f);
        func_001BFC10(1, 37.0f);
        func_001BFC10(2, 37.0f);
        func_001BFC10(3, 37.0f);
        func_001BFC10(4, 37.0f);
        func_001BFC10(5, 37.0f);
    } else {
        int lost = 1;
        for (i = 0; i < roster->Count / 2; i++) {
            if (roster->Entries[results->Unknown00[i]].Unknown65 >= 0) {
                lost = 0;
                break;
            }
        }
        const unsigned short* message;
        if (type == 0) {
            message = appText(0x19F);
        } else {
            message = appText(0x19E);
        }
        if (lost) {
            func_0017CC80(Unknown20, appText(0x19C));
        } else {
            if (D_0032B390.func_001635B0() == 2) {
                if (D_0032B390.func_00164368(D_0032B390.func_00166580(0)) > 0) {
                    cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(0, appText(0x18D));
                    cResultsOverlay::Unknown34++;
                } else {
                    cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(0, appText(0xDB5));
                    cResultsOverlay::Unknown34++;
                }
            } else {
                cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(0, appText(0xDB7));
                cResultsOverlay::Unknown34++;
            }
            func_0017CC80(Unknown20, message);
        }
        cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(2, appText(0x191));
        cResultsOverlay::Unknown34++;
        cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(1, appText(0x190));
        cResultsOverlay::Unknown34++;
        cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(4, appText(0x193));
        cResultsOverlay::Unknown34++;
        cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(3, appText(0x18E));
        cResultsOverlay::Unknown34++;
    }
    for (i = 0; i < roster->Count; i++) {
        int entry = results->Unknown00[i];
        int place = i + 1;
        int suffix;
        switch (place) {
        case 1:
            suffix = 0xE44;
            break;
        case 2:
            suffix = 0xE54;
            break;
        case 3:
            suffix = 0xE58;
            break;
        default:
            suffix = 0xE45;
            break;
        }
        unsigned short text[24];
        func_0017CE70(text, "%d%s", place, appText(suffix));
        func_001BFA30(0, i, text);
        if (roster->Entries[entry].Unknown65 == -1) {
            D_00338510[i] = kResultsColourNone;
            func_001BFA50(1, i, (D_00331EA8 + roster->Entries[entry].Unknown38)->Unknown04);
            func_001BFA50(2, i, "");
            func_001A6BA0(results->Unknown18[entry], func_001BFA70(3, i));
        } else {
            D_00338510[i] = kResultsColourYellow;
            func_001BFA50(1, i, roster->Entries[entry].Name);
            func_001BFA50(2, i, "");
            func_001A6BA0(results->Unknown18[entry], func_001BFA70(3, i));
        }
        if (UnknownC4 && roster->Entries[entry].Unknown65 >= 0) {
            Unknown1C = func_0016BB58(i);
            func_001B1BA8();
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B0188__19cRaceResultsOverlay);
#ifdef SKIP_ASM
void cRaceResultsOverlay::func_001B0188()
{
    tAIUnknownRoster* roster = D_0032B390.getRoster();
    tAIUnknown3264* results = D_0032B390.getResults();
    float top = static_cast<tOverlayPicture*>(cBackdropOverlay::func_001C0020(0x37))->Unknown08 + 10.0f;
    if (D_0032B390.func_00164288() == 1) {
        func_001AAE10(top + 7.0f + 23.0f + 39.0f, 18.0f);
    } else {
        func_001AAE10(top + 7.0f + 23.0f + 39.0f + 8.0f, 16.0f);
    }
    if (D_0032B390.func_00164288() == 1) {
        func_001BFBE0(0, 81.0f);
        cResultsOverlay::Unknown50 = 1;
        func_001BFB80(0, 83.0f);
        func_001BFB80(1, 128.0f);
        func_001BFB80(2, 200.0f);
        func_001BFB80(3, 90.0f);
        func_001BFB50(0, kResultsAlignLeft);
        func_001BFB50(1, kResultsAlignLeft);
        func_001BFB50(2, kResultsAlignLeft);
        func_001BFB50(3, kResultsAlignRight);
        func_001BFAB0(0, appText(0xE75));
        func_001BFAB0(1, appText(0xE5D));
        func_001BFAB0(2, appText(0xE5C));
        func_001BFAB0(3, appText(0xE61));
        cResultsOverlay::Unknown08 = 4;
    } else {
        func_001BFBE0(0, 50.0f);
        cResultsOverlay::Unknown50 = 1;
        func_001BFB80(0, 83.0f);
        func_001BFB80(1, 128.0f);
        func_001BFB80(2, 120.0f);
        func_001BFB80(3, 110.0f);
        func_001BFB80(4, 90.0f);
        func_001BFB50(0, kResultsAlignLeft);
        func_001BFB50(1, kResultsAlignLeft);
        func_001BFB50(2, kResultsAlignLeft);
        func_001BFB50(3, kResultsAlignLeft);
        func_001BFB50(4, kResultsAlignRight);
        func_001BFAB0(0, appText(0xE75));
        func_001BFAB0(1, appText(0xE5D));
        func_001BFAB0(4, appText(0xE61));
        cResultsOverlay::Unknown08 = 5;
    }
    cResultsOverlay::Unknown04 = roster->Count;
    cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(0, appText(0xDB5));
    cResultsOverlay::Unknown34++;
    cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(2, appText(0x191));
    cResultsOverlay::Unknown34++;
    cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(1, appText(0x190));
    cResultsOverlay::Unknown34++;
    cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(4, appText(0x193));
    cResultsOverlay::Unknown34++;
    cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(3, appText(0x18E));
    cResultsOverlay::Unknown34++;
    func_001BFB10(appText(0xE57));
    int i;
    for (i = 0; i < roster->Count; i++) {
        int entry = results->Unknown00[i];
        int place = i + 1;
        int suffix;
        switch (place) {
        case 1:
            suffix = 0xE44;
            break;
        case 2:
            suffix = 0xE54;
            break;
        case 3:
            suffix = 0xE58;
            break;
        default:
            suffix = 0xE45;
            break;
        }
        unsigned short text[24];
        func_0017CE70(text, "%d%s", place, appText(suffix));
        func_001BFA30(0, i, text);
        if (roster->Entries[entry].Unknown65 == -1) {
            D_00338510[i] = kResultsColourNone;
        } else {
            D_00338510[i] = kResultsColourYellow;
        }
        func_001BFA50(1, i, roster->Entries[entry].Name);
        if (D_0032B390.func_00164288() == 1) {
            func_001A6BA0(results->Unknown18[entry], func_001BFA70(3, i));
        } else {
            func_001A6BA0(results->Unknown18[entry], func_001BFA70(4, i));
        }
        if (UnknownC4 && roster->Entries[entry].Unknown65 >= 0) {
            Unknown1C = func_0016BB58(i);
            func_001B1BA8();
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B07F8__19cRaceResultsOverlay);
#ifdef SKIP_ASM
void cRaceResultsOverlay::func_001B07F8()
{
    func_001AAE10(static_cast<tOverlayPicture*>(func_001C0020(0x37))->Unknown08 + 50.0f + 7.0f + 23.0f + 39.0f, 3.0f);
    cResultsOverlay::Unknown08 = 0;
    cResultsOverlay::Unknown04 = 0;
    Entries[cResultsOverlay::Unknown34].Set(0, appText(0xDB5));
    cResultsOverlay::Unknown34++;
    Entries[cResultsOverlay::Unknown34].Set(2, appText(0x191));
    cResultsOverlay::Unknown34++;
    Entries[cResultsOverlay::Unknown34].Set(1, appText(0x190));
    cResultsOverlay::Unknown34++;
    Entries[cResultsOverlay::Unknown34].Set(3, appText(0x18E));
    cResultsOverlay::Unknown34++;
    func_001BFB10(appText(0xE9C));
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B0998__19cRaceResultsOverlayP13tResultsRider);
#ifdef SKIP_ASM
int cRaceResultsOverlay::func_001B0998(tResultsRider* rider)
{
    int group = rider->Unknown04;
    tAIUnknownTable* table = &D_0032B390;
    int entry = table->func_00166598(rider->Unknown00);
    int index = table->Roster.Entries[entry].Index;
    tAIUnknown3294* stats = &table->getResults()->Unknown30[index];
    func_001BFA30(group, 0, appText(0xDC4));
    func_001BFA30(group, 1, appText(0x1F6));
    func_001BFA30(group, 2, appText(0x1FB));
    func_001BFA30(group, 3, appText(0x1FC));
    func_001BFA30(group, 4, appText(0x1FE));
    func_001BFA30(group, 5, appText(0x1FA));
    group++;
    func_001BFA08(group, 0, stats->Unknown7C);
    func_001BFA08(group, 1, stats->Unknown00 / 180);
    func_001BFA08(group, 2, stats->Unknown04 / 360);
    func_001BFA08(group, 3, stats->Unknown08);
    func_001BFA08(group, 4, stats->Unknown0C);
    func_001A6BA0(EA::Math::floatToInt(stats->Unknown5C * 100.0f), func_001BFA70(group, 5));
    return 6;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B0BB8__19cRaceResultsOverlay);
#ifdef SKIP_ASM
// 96.0%, see doc/problematic_functions.md
void cRaceResultsOverlay::func_001B0BB8()
{
    tAIUnknownRoster* roster = D_0032B390.getRoster();
    cResultsOverlay::Unknown44 = 0;
    Unknown14 = 363.0f;
    Unknown18 = 320.0f;
    UnknownC8 = true;
    int i;
    for (i = 0; i < 16; i++) {
        D_00338510[i] = kResultsColourNone;
    }
    for (i = 0; i < 8; i++) {
        D_003384F0[i] = kResultsColourNone;
    }
    if (Unknown0C) {
        cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(0, appText(0x18D));
        cResultsOverlay::Unknown34++;
        cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(1, appText(0x190));
        cResultsOverlay::Unknown34++;
        cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(4, appText(0x193));
        cResultsOverlay::Unknown34++;
    } else if (roster->Unknown320 == 3) {
        cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(0, appText(0xDB5));
        cResultsOverlay::Unknown34++;
        cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(2, appText(0x191));
        cResultsOverlay::Unknown34++;
        cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(1, appText(0x190));
        cResultsOverlay::Unknown34++;
        cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(4, appText(0x193));
        cResultsOverlay::Unknown34++;
        cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(3, appText(0x18E));
        cResultsOverlay::Unknown34++;
    } else {
        if (D_0032B390.func_00164368(D_0032B390.func_00166580(0)) > 0) {
            cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(0, appText(0x18D));
            cResultsOverlay::Unknown34++;
        } else {
            cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(0, appText(0xDB5));
            cResultsOverlay::Unknown34++;
            cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(2, appText(0x191));
            cResultsOverlay::Unknown34++;
        }
        cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(1, appText(0x190));
        cResultsOverlay::Unknown34++;
        cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(4, appText(0x193));
        cResultsOverlay::Unknown34++;
    }
    for (i = 0; i < roster->Count; i++) {
        const tAIUnknown3294& stats = *D_0032B390.Unknown3264.getRecord(roster->Entries[D_0032B390.func_00166598(i)].Index);
        gGenTrickName(D_003382D0[i].Unknown08, &stats.Unknown74);
    }
    cResultsOverlay::Unknown08 = roster->Count * 3;
    func_001BFB10(appText(0xE56));
    if (roster->Count == 1) {
        Unknown1C = func_0016BAA8(D_0032B390.Unknown3264.getRecord(0)->Unknown7C, roster->Unknown31C);
        if (roster->Unknown320 == 5) {
            func_001B1BA8();
        }
        func_001AAE10(140.0f, 3.0f);
        func_001BFBE0(0, 191.0f);
    } else {
        int best = -1;
        func_001AAE10(140.0f, 3.0f);
        func_001BFBE0(0, 20.0f);
        for (i = 0; i < roster->Count; i++) {
            const tAIUnknown3294& stats = *D_0032B390.Unknown3264.getRecord(roster->Entries[D_0032B390.func_00166598(i)].Index);
            if (stats.Unknown7C > best) {
                UnknownD0[0] = i;
                UnknownE8 = 1;
                best = stats.Unknown7C;
            } else if (stats.Unknown7C == best) {
                UnknownD0[UnknownE8] = i;
                UnknownE8++;
            }
        }
        if (UnknownE8 != roster->Count) {
            for (i = 0; i < UnknownE8; i++) {
                switch (UnknownD0[i]) {
                case 0:
                    D_003384F0[1] = kResultsColourYellow;
                    break;
                case 1:
                    D_003384F0[4] = kResultsColourYellow;
                    break;
                }
            }
        } else {
            UnknownE8 = 0;
        }
    }
    D_003382D0[0].Unknown04 = 0;
    D_003382D0[1].Unknown04 = 3;
    D_00338510[0] = kResultsColourYellow;
    cResultsOverlay::Unknown04 = func_001B0998(&D_003382D0[0]);
    if (D_0032B390.func_00164288() == 2) {
        func_001B0998(&D_003382D0[1]);
    }
    if (roster->Count == 1) {
        func_001BFB80(0, 160.0f);
        func_001BFB80(1, 90.0f);
        func_001BFB80(2, 32.0f);
        func_001BFB80(3, 160.0f);
        func_001BFB80(4, 90.0f);
        func_001BFB80(5, 32.0f);
        func_001BFB50(0, kResultsAlignLeft);
        func_001BFB50(1, kResultsAlignRight);
        func_001BFB50(2, kResultsAlignRight);
        func_001BFB50(3, kResultsAlignLeft);
        func_001BFB50(4, kResultsAlignRight);
        func_001BFB50(5, kResultsAlignRight);
    } else {
        func_001BFB80(0, 140.0f);
        func_001BFB80(1, 113.0f);
        func_001BFB80(2, 32.0f);
        func_001BFB80(3, 140.0f);
        func_001BFB80(4, 113.0f);
        func_001BFB80(5, 32.0f);
        func_001BFB50(0, kResultsAlignLeft);
        func_001BFB50(1, kResultsAlignRight);
        func_001BFB50(2, kResultsAlignRight);
        func_001BFB50(3, kResultsAlignLeft);
        func_001BFB50(4, kResultsAlignRight);
        func_001BFB50(5, kResultsAlignRight);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B1278__19cRaceResultsOverlayP13tResultsRideri);
#ifdef SKIP_ASM
// 84.9%, see doc/problematic_functions.md
int cRaceResultsOverlay::func_001B1278(tResultsRider* rider, int line)
{
    int group = rider->Unknown04;
    int first = line;
    int entry = D_0032B390.func_00166598(rider->Unknown00);
    int index = D_0032B390.Roster.Entries[entry].Index;
    tAIUnknown3264* results = &D_0032B390.Unknown3264;
    tAIUnknown3294* stats = &results->Unknown30[index];
    func_001BFA30(group, line++, appText(0xDE6));
    func_001BFA30(group, line++, appText(0x1F8));
    func_001BFA30(group, line++, appText(0x202));
    func_001BFA30(group, line++, appText(0x203));
    func_001BFA30(group, line++, appText(0x1FA));
    func_001BFA30(group, line++, appText(0x1F7));
    func_001BFA30(group, line++, appText(0x1FD));
    func_001BFA30(group, line++, appText(0x1FF));
    func_001BFA50(group, line++, "");
    func_001BFA30(group, line++, appText(0x201));
    line = first;
    group++;
    func_001BFA08(group, line++, stats->Unknown7C);
    char speed[16];
    strcpy(speed, "");
    if (D_0032B390.Options.Unknown1678) {
        sprintf(speed, "%d%s", static_cast<int>(stats->Unknown68 / stats->Unknown6C * 0.621f), " mph");
    } else {
        sprintf(speed, "%d%s", static_cast<int>(stats->Unknown68 / stats->Unknown6C), " km/h");
    }
    func_001BFA50(group, line++, speed);
    func_001BFA08(group, line++, stats->Unknown10);
    func_001BFA08(group, line++, stats->Unknown1C);
    func_001A6BA0(EA::Math::floatToInt(stats->Unknown5C * 100.0f), func_001BFA70(group, line++));
    func_001A6BA0(EA::Math::floatToInt(stats->Unknown50 * 100.0f), func_001BFA70(group, line++));
    func_001A6BA0(EA::Math::floatToInt(stats->Unknown54 * 100.0f), func_001BFA70(group, line++));
    func_001A6BA0(EA::Math::floatToInt(stats->Unknown58 * 100.0f), func_001BFA70(group, line++));
    func_001BFA50(group, line++, "");
    func_001A6BA0(D_0032B390.Unknown3264.Unknown18[D_0032B390.Roster.Entries[entry].Index], func_001BFA70(group, line++));
    return line;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B16F0__19cRaceResultsOverlay);
#ifdef SKIP_ASM
// 96.7%, see doc/problematic_functions.md
void cRaceResultsOverlay::func_001B16F0()
{
    cResultsOverlay::Unknown44 = 0;
    func_001AAE10(static_cast<tOverlayPicture*>(cBackdropOverlay::func_001C0020(0x37))->Unknown08 + 10.0f + 7.0f + 23.0f + 39.0f, 3.0f);
    int i;
    int rows = cResultsOverlay::Unknown04;
    for (i = 0; i < rows; i++) {
        D_00338510[i] = kResultsColourNone;
    }
    for (i = 0; i < 8; i++) {
        D_003384F0[i] = kResultsColourNone;
    }
    cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(0, appText(0xDB6));
    cResultsOverlay::Unknown34++;
    cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(2, appText(0x191));
    cResultsOverlay::Unknown34++;
    cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(1, appText(0x190));
    cResultsOverlay::Unknown34++;
    cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(3, appText(0x18E));
    cResultsOverlay::Unknown34++;
    func_001BFB10(appText(0xE46));
    if (D_0032B390.Roster.Count == 1) {
        func_001BFBE0(0, 192.0f);
        cResultsOverlay::Unknown08 = 2;
    } else {
        func_001BFBE0(0, 70.0f);
        cResultsOverlay::Unknown08 = 5;
    }
    D_003382D0[0].Unknown04 = 0;
    D_003382D0[1].Unknown04 = 3;
    if (D_0032B390.Roster.Count == 1) {
        cResultsOverlay::Unknown04 = func_001B1278(&D_003382D0[0], 1);
        func_001BFB80(0, 160.0f);
        func_001BFB80(1, 90.0f);
        func_001BFB80(2, 40.0f);
        func_001BFB80(3, 160.0f);
        func_001BFB80(4, 90.0f);
    } else {
        cResultsOverlay::Unknown04 = func_001B1278(&D_003382D0[0], 1);
        func_001B1278(&D_003382D0[1], 1);
        func_001BFB80(0, 151.0f);
        func_001BFB80(1, 80.0f);
        func_001BFB80(2, 30.0f);
        func_001BFB80(3, 151.0f);
        func_001BFB80(4, 80.0f);
    }
    func_001BFB50(0, kResultsAlignLeft);
    func_001BFB50(1, kResultsAlignRight);
    func_001BFB50(2, kResultsAlignCentre);
    func_001BFB50(3, kResultsAlignLeft);
    func_001BFB50(4, kResultsAlignRight);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B1AA8__19cRaceResultsOverlay);
#ifdef SKIP_ASM
void cRaceResultsOverlay::func_001B1AA8()
{
    Unknown44 = 0;
    func_001AAE10(142.0f, 3.0f);
    func_001BFBE0(0, 131.0f);
    func_001BFBE0(1, 400.0f);
    func_001BFB10(appText(0xE47));
    cResultsOverlay::Unknown08 = 1;
    cResultsOverlay::Unknown04 = 0;
    cResultsOverlay::Unknown34 = 0;
    Entries[0].Set(2, appText(0x191));
    cResultsOverlay::Unknown34++;
    Entries[cResultsOverlay::Unknown34].Set(3, appText(0x18E));
    cResultsOverlay::Unknown34++;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B1BA8__19cRaceResultsOverlay);
#ifdef SKIP_ASM
// Sets the text for the medal the rider has now against the one before the race (Unknown1C).
void cRaceResultsOverlay::func_001B1BA8()
{
    const unsigned short* better = appText(0x248);
    const unsigned short* worse = appText(0x246);
    const unsigned short* best = appText(0x247);
    const unsigned short* none = appText(0x249);
    tAIUnknownRoster* roster = D_0032B390.getRoster();
    int place = D_0032B390.func_00163E28(roster->Unknown320, roster->Unknown31C);
    if (place == 3) {
        func_0017CC80(Unknown20, none);
    } else if (place < Unknown1C) {
        func_0017CC80(Unknown20, better);
    } else if (Unknown1C == 0) {
        func_0017CC80(Unknown20, best);
    } else {
        func_0017CC80(Unknown20, worse);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001C0060__19cRaceResultsOverlay);
#ifdef SKIP_ASM
void cRaceResultsOverlay::func_001C0060()
{
    if (cBackdropOverlay::Unknown328[0]) {
        cSaveOverlay::func_001AA268();
        return;
    }
    if (Unknown430 == 2) {
        func_001CF628();
        return;
    }
    if (D_0032B390.Roster.Unknown320 == 2) {
        func_001AAEC0(460.0f);
    } else if (D_0032B390.Roster.Unknown320 == 3) {
        func_001AAEC0(460.0f);
    } else if (D_0032B390.Roster.Unknown320 == 5) {
        func_001AAEC0(460.0f);
    } else if (D_0032B390.Roster.Unknown320 == 7) {
        func_001AAEC0(380.0f);
    } else {
        func_001AAEC0(460.0f);
    }
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    if (UnknownC8) {
        if (D_0032B390.Roster.Count == 2) {
            func_001AB028();
            if (UnknownE8) {
                graphics->func_001E9458(7);
                D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
                if (cResultsOverlay::Unknown3C) {
                    D_00337FE8.scaleAlpha(cBackdropOverlay::Unknown70);
                } else {
                    D_00337FE8.scaleAlpha(cBackdropOverlay::Unknown70 * 0.3f);
                }
                for (int i = 0; i < UnknownE8; i++) {
                    cSaveOverlay::func_001C0068(0x29, D_00390810[UnknownD0[i]], 114.0f, 0, 0.67f, 0.67f);
                }
            }
        }
        if (Unknown1C != 3) {
            graphics->func_001E9458(7);
            D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
            if (cResultsOverlay::Unknown3C) {
                D_00337FE8.scaleAlpha(cBackdropOverlay::Unknown70);
            } else {
                D_00337FE8.scaleAlpha(cBackdropOverlay::Unknown70 * 0.3f);
            }
            cSaveOverlay::func_001C0068(D_00390828[Unknown1C], 166.0f, 112.0f, 0, 0.67f, 0.67f);
        }
    } else if (UnknownC4) {
        graphics->func_001E9458(0xF);
        float y = 130.0f;
        for (int i = 0; i < 3; i++) {
            if (Unknown1C == i) {
                D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
                D_00337FE8.scaleAlpha(cBackdropOverlay::Unknown70);
                if (cResultsOverlay::Unknown3C) {
                    D_00337FE8.scaleAlpha(0.7f);
                }
                cSaveOverlay::func_001C0068(D_00390828[i], D_00338598[0] - 5.0f, y, 8, 0.55f, 0.55f);
            }
            y += 37.0f;
        }
    } else if (D_0032B390.Roster.Unknown320 == 1 && D_0032B390.Roster.Count == 2) {
        func_001AB028();
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B2158__19cRaceResultsOverlayP13tResultsRideriffff);
#ifdef SKIP_ASM
void cRaceResultsOverlay::func_001B2158(tResultsRider* rider, int align, float x, float y, float width, float height)
{
    cUnknown195FF0 text;
    const unsigned short* title = appText(0x1F9);
    text.func_00196028(cScreenOverlay::Unknown04);
    text.func_00195EE8();
    text.func_001961F0(0.83f, 0.83f);
    if (D_00337C58->Unknown58 == kLanguageGerman && cResultsOverlay::Unknown48) {
        text.func_001961F0(0.747f, 0.747f);
    }
    float left;
    float titleLeft;
    if (align != 0) {
        if (align != 1) {
            titleLeft = x + width - cScreenOverlay::Unknown08->textExtent(title, 0, 0.66f);
            left = x;
            text.setAlign(2);
        }
    } else {
        left = x;
        text.setAlign(0);
        titleLeft = left;
    }
    float top = y + cScreenOverlay::Unknown08->MaxCharHeight * 0.66f + 6.0f;
    D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
    D_00337FE8.scaleAlpha(cBackdropOverlay::Unknown70);
    if (UnknownC8 && D_0032B390.Roster.Count == 1) {
        cScreenOverlay::Unknown08->func_0019D568(0.66f, titleLeft - 25.0f, y, title);
    } else {
        cScreenOverlay::Unknown08->func_0019D568(0.66f, titleLeft, y, title);
    }
    text.func_00196070(left, top, width, height);
    text.func_00196128(rider->Unknown08);
    text.func_00196218(0);
    text.func_001957D8(-1, 0);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001C0058__19cRaceResultsOverlay);
#ifdef SKIP_ASM
// 99.0%, see doc/problematic_functions.md
void cRaceResultsOverlay::func_001C0058()
{
    if (cBackdropOverlay::Unknown328[0]) {
        return;
    }
    if (Unknown430 == 2) {
        func_001CF628();
        return;
    }
    cResultsOverlay::func_001C0058();
    tAIUnknown3264* results = D_0032B390.getResults();
    tAIUnknownRoster* roster = D_0032B390.getRoster();
    D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
    D_00337FE8.scaleAlpha(cBackdropOverlay::Unknown70);
    if (UnknownC8) {
        if (roster->Count == 1) {
            cScreenOverlay::Unknown08->func_0019D3F0(0.7f, 226.0f, 122.0f,
                                                     roster->Entries[D_0032B390.func_00166598(0)].Name);
            func_001B2158(&D_003382D0[0], 0, 191.0f, 293.0f, 322.0f, 90.0f);
        } else {
            cScreenOverlay::Unknown08->func_0019D3F0(0.64f, 78.0f, 122.0f,
                                                     roster->Entries[D_0032B390.func_00166598(0)].Name);
            cScreenOverlay::Unknown08->func_0019D3F0(0.64f, 363.0f, 122.0f,
                                                     roster->Entries[D_0032B390.func_00166598(1)].Name);
            func_001B2158(&D_003382D0[0], 2, 108.0f, 273.0f, 165.0f, 90.0f);
            func_001B2158(&D_003382D0[1], 0, 303.0f, 273.0f, 165.0f, 90.0f);
        }
    }
    if (roster->Unknown320 == 1) {
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        D_00337FE8.scaleAlpha(cBackdropOverlay::Unknown70);
        if (roster->Count == 1) {
            cScreenOverlay::Unknown08->func_0019D3F0(0.7f, 192.0f, 122.0f,
                                                     roster->Entries[D_0032B390.func_00166598(0)].Name);
        } else {
            cScreenOverlay::Unknown08->func_0019D3F0(0.7f, 70.0f, 122.0f,
                                                     roster->Entries[D_0032B390.func_00166598(0)].Name);
            cScreenOverlay::Unknown08->func_0019D3F0(0.7f, 330.0f, 122.0f,
                                                     roster->Entries[D_0032B390.func_00166598(1)].Name);
        }
    }
    if (roster->Unknown320 == 4 || roster->Unknown320 == 2) {
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        D_00337FE8.scaleAlpha(cBackdropOverlay::Unknown70);
        if (D_0032B390.func_00164288() == 2) {
            cScreenOverlay::Unknown08->func_0019D568(0.65f, D_00338598[2] + 35.0f, D_00338550[0] - 45.0f,
                                                     appText(0xE5C));
            unsigned short text[16];
            func_0017CE38(text, appText(0xDDE), roster->Entries[D_0032B390.func_00166598(0)].Name);
            cScreenOverlay::Unknown04->func_0019D568(0.6f, D_00338598[2], D_00338550[0] - 23.0f, text);
            func_0017CE38(text, appText(0xDDE), roster->Entries[D_0032B390.func_00166598(1)].Name);
            cScreenOverlay::Unknown04->func_0019D568(0.6f, D_00338598[3], D_00338550[0] - 23.0f, text);
        }
        D_00338214 += 1.0f;
        if (D_00338214 > 30.0f) {
            D_00338214 = 0.0f;
        }
        float time = D_00338214 / 2.5f;
        for (int i = 0; i < cResultsOverlay::Unknown04; i++) {
            int entry = results->Unknown00[i];
            if (roster->Entries[entry].Unknown65 == -1) {
                func_001A91C8(D_00338598[2], D_00338550[i] + 3.0f, results->Unknown30[entry].UnknownA4[0], results->Unknown30[entry].UnknownAC[0], time);
                if (D_0032B390.func_00164288() == 2) {
                    func_001A91C8(D_00338598[3], D_00338550[i] + 3.0f, results->Unknown30[entry].UnknownA4[1], results->Unknown30[entry].UnknownAC[1], time);
                }
                D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
                D_00337FE8.scaleAlpha(cBackdropOverlay::Unknown70);
            } else {
                D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
                D_00337FE8.scaleAlpha(cBackdropOverlay::Unknown70);
            }
        }
    }
    if (roster->Unknown320 == 7) {
        int i = 0;
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        D_00337FE8.scaleAlpha(cBackdropOverlay::Unknown70);
        cScreenOverlay::Unknown08->func_0019D568(0.76f, 40.0f, 175.0f, appText(0xE5D));
        cScreenOverlay::Unknown08->func_0019D568(0.76f, 200.0f, 175.0f, appText(0xEAE));
        cScreenOverlay::Unknown08->func_0019D568(0.76f, 320.0f, 175.0f, appText(0xE61));
        cScreenOverlay::Unknown08->func_0019D568(0.76f, 430.0f, 175.0f, appText(0xE9B));
        int differences[2] = { -1, -1 };
        for (; i < D_0032B390.func_00164288(); i++) {
            D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
            D_00337FE8.scaleAlpha(cBackdropOverlay::Unknown70);
            float y = i * 25.0f + 200.0f;
            int entry = D_0032B390.Unknown3264.Unknown00[i];
            cScreenOverlay::Unknown04->func_0019D3F0(0.92f, 40.0f, y, roster->Entries[entry].Name);
            cScreenOverlay::Unknown04->func_0019D3F0(0.92f, 200.0f, y,
                                                     (D_00331EA8 + roster->Entries[entry].Unknown38)->Unknown04);
            unsigned short text[24];
            int time = D_0032B390.Unknown3264.Unknown18[entry];
            func_001A6C90(time, text);
            cScreenOverlay::Unknown04->func_0019D568(0.92f, 320.0f, y, text);
            differences[i] = time - D_0032B390.Roster.Unknown32C;
            if (differences[i] < 0) {
                D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.0f, 1.0f, 0.0f));
            } else {
                D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 0.0f, 0.0f));
            }
            D_00337FE8.scaleAlpha(cBackdropOverlay::Unknown70);
            unsigned short difference[16];
            func_001A6C90(differences[i], difference);
            cScreenOverlay::Unknown04->func_0019D568(0.92f, 430.0f, i * 25.0f + 200.0f, difference);
        }
        cUnknown195FF0 message;
        message.func_00196028(cScreenOverlay::Unknown04);
        message.func_00195EE8();
        message.func_001961F0(0.8f, 0.8f);
        message.Unknown3C = tVec4F(1.0f, 0.953f, 0.729f, 0.106f);
        message.Unknown38 = cBackdropOverlay::Unknown70;
        message.func_00196070(115.0f, 300.0f, 340.0f, 60.0f);
        if (differences[0] < 0 || (D_0032B390.func_00164288() == 2 && differences[1] < 0)) {
            message.func_00196088(appText(0xC76));
            message.func_00196218(0);
            message.func_001957D8(-1, 0);
        } else {
            message.func_00196088(appText(0xC77));
            message.func_00196218(0);
            message.func_001957D8(-1, 0);
        }
    }
    if (Unknown20[0]) {
        cUnknown195FF0 message;
        message.func_00196028(cScreenOverlay::Unknown04);
        message.func_00195EE8();
        message.Unknown3C = tVec4F(1.0f, 0.953f, 0.729f, 0.106f);
        message.Unknown38 = cBackdropOverlay::Unknown70;
        message.func_001961F0(0.8f, 0.8f);
        if (UnknownC4 || UnknownC8) {
            message.func_00196070(70.0f, 375.0f, 340.0f, 60.0f);
        } else {
            message.func_00196070(70.0f, 360.0f, 340.0f, 60.0f);
        }
        message.func_00196088(Unknown20);
        message.func_00196218(0);
        message.func_001957D8(-1, 0);
    }
}
#endif

INCLUDE_RODATA("ui/overlayman", D_0038E448);

INCLUDE_ASM("ui/overlayman", func_001A88F8__19cRaceResultsOverlay);
#ifdef SKIP_ASM
void cRaceResultsOverlay::func_001A88F8()
{
    cResultsOverlay::func_001A88F8();
    if (D_00337C58->Unknown730->Unknown1C->Unknown4F8) {
        cResultsOverlay::Unknown34 = 0;
    } else {
        cResultsOverlay::Unknown34 = Unknown10;
    }
    if (Unknown430 == 2) {
        update();
        if (isManagerDone()) {
            if (isManagerSaved()) {
                D_0032B390.func_00161A98();
                D_0032B390.func_00161840();
                D_0032B390.Unknown3260 = 2;
                D_00337C58->Unknown730->Unknown54 = 1;
            } else {
                Unknown430 = 0;
            }
            ManagerLoseState();
            return;
        }
    } else if (Unknown328[0] != 0) {
        int result = func_001AAC08(-1);
        if (result == 0 || (result == 3 && Unknown430 != 1)) {
            cResultsOverlay::Unknown38 = 0;
            return;
        }
        if (result == 2) {
            Unknown430 = 0;
            cResultsOverlay::Unknown38 = 0;
            return;
        }
        if (result == 1 && Unknown430 == 1) {
            Unknown430 = 2;
            Unknown434 = 0x1C4;
            ManagerGainState();
            writeSetSize(0x27D4);
            writeSetFileType(1);
            ManagerStart();
            return;
        }
        D_0032B390.func_00161A98();
        D_0032B390.func_00161840();
        D_0032B390.Unknown3260 = 2;
        D_00337C58->Unknown730->Unknown54 = 1;
    } else {
        int buttons = func_001A8688(-1);
        if (buttons == 0 || cResultsOverlay::Unknown34 <= 0) {
            return;
        }
        if (buttons & 0x800) {
            func_001A8668();
            switch (Entries[cResultsOverlay::Unknown38].Unknown00) {
            case 0:
                D_00337C58->Unknown730->Unknown38->func_001A7860(1, -1);
                if (D_0032B390.Roster.Unknown320 == 1) {
                    D_0032B390.Unknown3818 = kGameMode1;
                    D_0032B390.Unknown381C = D_0032B390.func_00164288();
                    D_00337C58->Unknown730->Unknown38->func_001A7D48()->func_001BDD88(true);
                    D_00337C58->Unknown730->Unknown38->func_001A7848(0x10, -1);
                } else if (D_0032B390.Roster.Unknown320 == 5) {
                    if (D_0032B390.func_00164368(D_0032B390.func_00166580(0)) > 0) {
                        D_00337C58->Unknown730->Unknown38->func_001A7CE8()->func_001BDA30(false);
                        D_00337C58->Unknown730->Unknown38->func_001A7D48()->func_001BDD88(false);
                        D_00337C58->Unknown730->Unknown38->func_001A7848(0xF, -1);
                    } else {
                        D_00337C58->Unknown730->Unknown38->func_001A7CE8()->func_001BDA30(true);
                        D_00337C58->Unknown730->Unknown38->func_001A7D48()->func_001BDD88(false);
                        D_00337C58->Unknown730->Unknown38->func_001A7848(0x11, -1);
                    }
                } else if (D_0032B390.Roster.Unknown320 == 4) {
                    if (D_0032B390.func_001635B0() == 2) {
                        if (D_0032B390.func_00164368(D_0032B390.func_00166580(0)) > 0) {
                            D_00337C58->Unknown730->Unknown38->func_001A7D48()->func_001BDD88(false);
                            D_00337C58->Unknown730->Unknown38->func_001A7CE8()->func_001BDA30(false);
                            D_00337C58->Unknown730->Unknown38->func_001A7848(0xF, -1);
                        } else {
                            D_00337C58->Unknown730->Unknown38->func_001A7CE8()->func_001BDA30(true);
                            D_00337C58->Unknown730->Unknown38->func_001A7D48()->func_001BDD88(false);
                            D_00337C58->Unknown730->Unknown38->func_001A7848(0x11, -1);
                        }
                    } else {
                        D_00337C58->Unknown730->Unknown1C->func_00113BB0();
                    }
                } else {
                    D_00337C58->Unknown730->Unknown38->func_001A7CE8()->func_001BDA30(true);
                    D_00337C58->Unknown730->Unknown38->func_001A7D48()->func_001BDD88(false);
                    D_00337C58->Unknown730->Unknown38->func_001A7848(0x11, -1);
                }
                break;
            case 1:
                D_00337C58->Unknown730->Unknown1C->func_00113BE0();
                break;
            case 2:
                D_00337C58->Unknown730->Unknown1C->func_00113BC0();
                break;
            case 5:
                D_00337C58->Unknown730->Unknown1C->func_00113BD0();
                break;
            case 3:
                if (D_0032B390.func_00161928()) {
                    Unknown430 = 1;
                    cSaveOverlay::func_001AA090(appText(0x1BC), 0, appText(0x1D6), appText(0x188), appText(0x154));
                } else {
                    Unknown430 = 0;
                    cSaveOverlay::func_001AA090(appText(0x146), 0, appText(0x1D6), 0, appText(0x188));
                }
                break;
            case 4:
                D_00337C58->Unknown730->Unknown38->func_001A7860(1, -1);
                D_00337C58->Unknown730->Unknown38->func_001A7848(0xB, -1);
                break;
            }
        } else if (buttons & 0x20001) {
            func_001A8648();
            cResultsOverlay::Unknown38--;
            if (cResultsOverlay::Unknown38 < 0) {
                cResultsOverlay::Unknown38 = cResultsOverlay::Unknown34 - 1;
            }
        } else if (buttons & 0x40002) {
            func_001A8648();
            cResultsOverlay::Unknown38 = (cResultsOverlay::Unknown38 + 1) % cResultsOverlay::Unknown34;
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", __20cViewHiScoresOverlayi);
#ifdef SKIP_ASM
cViewHiScoresOverlay::cViewHiScoresOverlay()
{
    Unknown44 = 1;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001C0050__20cViewHiScoresOverlayi);
#ifdef SKIP_ASM
void cViewHiScoresOverlay::func_001C0050(int arg)
{
    cBackdropOverlay::func_001C0050(arg);
    func_001AAE88();
    cResultsOverlay::Unknown38 = 0;
    cResultsOverlay::Unknown34 = 0;
    func_001AAE10(static_cast<tOverlayPicture*>(func_001C0020(0x37))->Unknown08 + 10.0f + 7.0f + 23.0f + 39.0f, 3.0f);
    D_00338598[0] = 131.0f;
    D_00338598[1] = 214.0f;
    D_00338598[2] = 342.0f;
    D_00338598[3] = 415.0f;
    D_00338598[4] = 505.0f;
    D_003384D0[0] = kResultsAlignLeft;
    D_003384D0[1] = kResultsAlignLeft;
    D_003384D0[2] = kResultsAlignLeft;
    D_003384D0[3] = kResultsAlignRight;
    for (int i = 0; i < 16; i++) {
        D_00338510[i] = kResultsColourNone;
    }
    for (int i = 0; i < 8; i++) {
        D_003384F0[i] = kResultsColourNone;
    }
    tAIUnknownRoster* roster = D_0032B390.getRoster();
    if (roster->Unknown320 != 7) {
        func_001BFAB0(0, appText(0xE5F));
        func_001BFAB0(1, appText(0xE5D));
        func_001BFAB0(2, appText(0x1CD));
        func_001BFAB0(3, appText(0xE61));
    }
    int mode = roster->Unknown320;
    cResultsOverlay::Unknown08 = 4;
    tAIUnknownCoursePart* part = 0;
    switch (mode) {
    case 3:
    case 5:
        part = D_0032B390.func_00163468(1, D_0032B390.Roster.Unknown31C);
        func_0017CE38(D_0033C9C0, D_003384C0[1], part->Count);
        break;
    case 2:
    case 4:
    case 9:
        part = D_0032B390.func_00163468(0, D_0032B390.Roster.Unknown31C);
        func_0017CE38(D_0033C9C0, D_003384C0[0], part->Count);
        break;
    }
    cResultsOverlay::Unknown04 = part->Count;
    if (part->Unknown6C) {
        func_001BFAB0(3, appText(0xE61));
    } else {
        func_001BFAB0(3, appText(0xE5E));
    }
    for (int i = 0; i < 8; i++) {
        D_003384F0[i] = kResultsColourNone;
    }
    for (int i = 0; i < part->Count; i++) {
        tAIUnknownCourseEntry* entry = &part->Entries[i];
        D_00338510[i] = kResultsColourNone;
        func_001BFA08(0, i, i + 1);
        func_001BFA50(1, i, entry->Unknown00);
        func_001BFA50(2, i, (D_00331EA8 + entry->Unknown0C)->Unknown04);
        if (part->Unknown6C) {
            func_001A6BA0(entry->Unknown10, func_001BFA70(3, i));
        } else {
            func_001BFA08(3, i, entry->Unknown10);
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001C0060__20cViewHiScoresOverlay);
#ifdef SKIP_ASM
void cViewHiScoresOverlay::func_001C0060()
{
    func_001AAEC0(460.0f);
    const unsigned short* text = appText(0x1D7);
    bool flag = true;
    func_001AA630(3, 600.0f, 430.0f, 0, 0.73f, &text, 1, -1, 0x73, 1, 1, &flag);
}
#endif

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

INCLUDE_ASM("ui/overlayman", __16cNextRaceOverlayi);
#ifdef SKIP_ASM
cNextRaceOverlay::cNextRaceOverlay()
{
    D_00338290[0] = appText(0xE4B);
    D_00338290[1] = appText(0xE4C);
    D_00338290[2] = appText(0xE4A);
    Unknown1D8 = 0;
    for (int i = 0; i < 3; i++) {
        func_0017CCB8(Unknown118[i], "No points");
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001C0050__16cNextRaceOverlayi);
#ifdef SKIP_ASM
void cNextRaceOverlay::func_001C0050(int arg)
{
    cBackdropOverlay::func_001C0050(arg);
    func_001AAE88();
    cResultsOverlay::Unknown38 = 0;
    cResultsOverlay::Unknown34 = 0;
    Entries[0].Set(0, appText(0x18D));
    for (int i = 0; i < 16; i++) {
        D_00338510[i] = kResultsColourNone;
    }
    for (int i = 0; i < 8; i++) {
        D_003384F0[i] = kResultsColourNone;
    }
    Unknown1D8 = 0;
    switch (D_0032B390.Roster.Unknown320) {
    case 2:
    case 4:
    case 9:
        func_001B4250();
        break;
    case 3:
    case 5:
        func_001B44C0();
        break;
    case 7:
        func_001B4890();
        break;
    }
    D_00343050->func_00231FF8();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001C0048__16cNextRaceOverlayi);
#ifdef SKIP_ASM
void cNextRaceOverlay::func_001C0048(int arg)
{
    D_00343050->func_00228D10(0);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B4250__16cNextRaceOverlay);
#ifdef SKIP_ASM
void cNextRaceOverlay::func_001B4250()
{
    if (D_0032B390.func_00164288() == 1) {
        func_001AAE10(137.0f, 23.0f);
        func_001BFBE0(0, 131.0f);
        func_001BFB80(0, 128.0f);
        func_001BFB80(1, 175.0f);
        func_001BFB50(0, kResultsAlignLeft);
        func_001BFB50(1, kResultsAlignLeft);
        Unknown08 = 2;
    } else {
        func_001AAE10(142.0f, 29.0f);
        func_001BFBE0(0, 116.0f);
        func_001BFB80(0, 128.0f);
        func_001BFB80(1, 175.0f);
        func_001BFB80(2, 175.0f);
        func_001BFB50(0, kResultsAlignLeft);
        func_001BFB50(1, kResultsAlignLeft);
        func_001BFB50(2, kResultsAlignLeft);
        Unknown08 = 3;
    }
    Unknown054[0] = 0;
    tAIUnknownRoster* roster = D_0032B390.getRoster();
    if (roster->Unknown320 == 2 || roster->Unknown320 == 9) {
        func_001BFB10(appText(0x207));
        Unknown114 = appText(0x1C5);
    } else {
        int index = D_0032B390.func_001635B0();
        func_001BFB10(D_00338290[index]);
        Unknown114 = appText(D_00390838[index]);
    }
    int line = 0;
    Unknown04 = roster->Count - D_0032B390.func_00164288();
    for (int i = 0; i < roster->Count; i++) {
        if (roster->Entries[i].Unknown65 == -1) {
            func_001BFA50(0, line, roster->Entries[i].Name);
            D_00338510[line] = kResultsColourNone;
            line++;
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B44C0__16cNextRaceOverlay);
#ifdef SKIP_ASM
void cNextRaceOverlay::func_001B44C0()
{
    const char* points[3];
    char text[0x10];
    tAIUnknownRoster* roster = D_0032B390.getRoster();
    func_001BFBE0(0, 131.0f);
    func_001BFBE0(1, 410.0f);
    Unknown08 = 1;
    Unknown04 = 0;
    tAIUnknownCourseEntry* entry = D_0032B390.func_00163468(1, roster->Unknown31C)->Entries;
    func_0017CE38(Unknown054, appText(0xE3F), entry->Unknown10);
    Unknown1D8 = 1;
    Unknown1DC = 50.0f;
    if (roster->Unknown320 == 3) {
        func_001BFB10(appText(0xE67));
        if (D_0032B390.Roster.Count == 1) {
            Unknown114 = appText(0x1C6);
        } else {
            Unknown114 = appText(0x1C7);
            Unknown1D8 = 0;
            Unknown1DC = 148.0f;
        }
    } else {
        func_001BFB10(appText(0xE6E));
        Unknown114 = appText(0x1D4);
    }
    tAIUnknownRoster* roster2 = D_0032B390.getRoster();
    int course = roster2->Unknown31C;
    const unsigned short* format = appText(0x185);
    if (roster2->Unknown320 == 3 && roster2->Unknown31C == 6) {
        sprintf(text, "%d", 800000);
        func_0017CE38(Unknown118[0], format, text);
        sprintf(text, "%d", 500000);
        func_0017CE38(Unknown118[1], format, text);
        sprintf(text, "%d", 250000);
        func_0017CE38(Unknown118[2], format, text);
    } else {
        if (course == 0) {
            points[0] = "55000";
            points[1] = "40000";
            points[2] = "25000";
        }
        if (course == 1) {
            points[0] = "95000";
            points[1] = "65000";
            points[2] = "35000";
        }
        if (course == 2) {
            points[0] = "225000";
            points[1] = "150000";
            points[2] = "75000";
        }
        if (course == 3) {
            points[0] = "225000";
            points[1] = "150000";
            points[2] = "75000";
        }
        if (course == 4) {
            points[0] = "275000";
            points[1] = "175000";
            points[2] = "125000";
        }
        if (course == 8) {
            points[0] = "350000";
            points[1] = "225000";
            points[2] = "100000";
        }
        if (course == 5) {
            points[0] = "175000";
            points[1] = "115000";
            points[2] = "75000";
        }
        if (course == 11) {
            points[0] = "500000";
            points[1] = "300000";
            points[2] = "150000";
        }
        for (int i = 0; i < 3; i++) {
            func_0017CE38(Unknown118[i], format, points[i]);
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B4890__16cNextRaceOverlay);
#ifdef SKIP_ASM
void cNextRaceOverlay::func_001B4890()
{
    tAIUnknownCourseEntry* entry = D_0032B390.func_00163468(2, D_0032B390.Roster.Unknown31C)->Entries;
    func_001A6BA0(entry->Unknown10, Unknown1E0);
    func_0017CCB8(Unknown208, entry->Unknown00);
    tAIUnknown331EA8* rider = &D_00331EA8[entry->Unknown0C];
    func_0017CCB8(Unknown230, rider->Unknown04);
    func_001BFB10(appText(0xE96));
    Unknown114 = appText(0xC75);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001C0060__16cNextRaceOverlay);
#ifdef SKIP_ASM
void cNextRaceOverlay::func_001C0060()
{
    float saved = cBackdropOverlay::Unknown50;
    int mode = D_0032B390.Roster.Unknown320;
    cBackdropOverlay::Unknown50 = 0.8f;
    if (mode == 5 || mode == 3) {
        func_001AAEC0(460.0f);
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        D_00337FE8.scaleAlpha(Unknown70);
        func_001C0068(0x2E, Unknown1DC, 150.0f, 0, 2.0f, 2.0f);
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 0.471f, 0.039f));
        D_00337FE8.scaleAlpha(Unknown70);
        func_001C0068(0x2E, Unknown1DC, 215.0f, 0, 2.0f, 2.0f);
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 0.0f, 0.0f));
        D_00337FE8.scaleAlpha(Unknown70);
        func_001C0068(0x2E, Unknown1DC, 280.0f, 0, 2.0f, 2.0f);
    } else if (mode == 7) {
        func_001AAEC0(410.0f);
    } else {
        func_001AAEC0(460.0f);
    }
    tAIUnknownRoster* roster = D_0032B390.getRoster();
    if (mode == 4 || mode == 2) {
        int line = 0;
        for (int i = 0; i < roster->Count; i++) {
            if (roster->Entries[i].Unknown65 == -1) {
                int time = roster->Entries[i].Unknown20[D_0032B390.func_00166598(0)].Unknown0;
                int unknown = roster->Entries[i].Unknown20[D_0032B390.func_00166598(0)].Unknown2;
                func_001A8FA0(D_00338598[1], D_00338550[line] + 3.0f, time, unknown);
                if (D_0032B390.func_00164288() == 2) {
                    time = roster->Entries[i].Unknown20[D_0032B390.func_00166598(1)].Unknown0;
                    unknown = roster->Entries[i].Unknown20[D_0032B390.func_00166598(1)].Unknown2;
                    func_001A8FA0(D_00338598[2], D_00338550[line] + 3.0f, time, unknown);
                }
                line++;
            }
        }
    }
    if (Unknown1D8) {
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        D_00337FE8.scaleAlpha(Unknown70);
        float y = 189.0f;
        for (int i = 0; i < 3; i++) {
            func_001C0068(D_00390848[i], 426.0f, y, 0, 0.6f, 0.6f);
            y += 40.0f;
        }
    }
    cBackdropOverlay::Unknown50 = saved;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001C0058__16cNextRaceOverlay);
#ifdef SKIP_ASM
void cNextRaceOverlay::func_001C0058()
{
    tAIUnknownRoster* roster = D_0032B390.getRoster();
    float top = (480.0f - Unknown2C) * 0.5f + static_cast<tOverlayPicture*>(func_001C0020(0x37))->Unknown08;
    int mode = roster->Unknown320;
    if (mode == 7) {
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        D_00337FE8.Colour.A = Unknown70;
        cScreenOverlay::Unknown08->func_0019D3F0(0.8f, 117.0f, top + 90.0f,
                                                 reinterpret_cast<const char*>(D_0032B390.func_00164918(D_0032B390.func_00166580(0))));
        cScreenOverlay::Unknown08->func_0019D3F0(0.85f, 117.0f, top + 120.0f,
                                                 (D_00331EA8 + D_0032B390.func_00164330(D_0032B390.func_00166580(0)))->Unknown04);
        if (D_0032B390.func_00164288() == 2) {
            cScreenOverlay::Unknown08->func_0019D3F0(0.8f, 330.0f, top + 90.0f,
                                                     reinterpret_cast<const char*>(D_0032B390.func_00164918(D_0032B390.func_00166580(1))));
            cScreenOverlay::Unknown08->func_0019D3F0(0.85f, 330.0f, top + 120.0f,
                                                     (D_00331EA8 + D_0032B390.func_00164330(D_0032B390.func_00166580(1)))->Unknown04);
        }
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        D_00337FE8.Colour.A = Unknown70;
        if (D_00337C58->Unknown58 == kLanguageGerman) {
            cScreenOverlay::Unknown08->func_0019D568(0.75f, 47.0f, top + 170.0f, appText(0xEA2));
        } else {
            cScreenOverlay::Unknown08->func_0019D568(0.75f, 117.0f, top + 170.0f, appText(0xEA2));
        }
        cScreenOverlay::Unknown08->func_0019D568(0.75f, 345.0f, top + 170.0f, appText(0xEA3));
        cScreenOverlay::Unknown08->func_0019D568(0.75f, 480.0f, top + 170.0f, appText(0xEA4));
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        D_00337FE8.Colour.A = Unknown70;
        cScreenOverlay::Unknown04->func_0019D568(0.92f, 117.0f, top + 200.0f, Unknown1E0);
        cScreenOverlay::Unknown04->func_0019D568(0.92f, 345.0f, top + 200.0f, Unknown208);
        cScreenOverlay::Unknown04->func_0019D568(0.92f, 480.0f, top + 200.0f, Unknown230);
    }
    if (mode == 4 || mode == 5) {
        cResultsOverlay::Unknown48 = 1;
    }
    if (mode == 4 || mode == 2) {
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        D_00337FE8.scaleAlpha(Unknown70);
        cScreenOverlay::Unknown08->func_0019D568(0.76f, D_00338598[0], D_00338550[0] - 48.0f, appText(0xE60));
        if (D_0032B390.func_00164288() == 1) {
            cScreenOverlay::Unknown08->func_0019D568(0.76f, D_00338598[1], D_00338550[0] - 48.0f, appText(0xE5C));
            unsigned short text[16];
            func_0017CE38(text, appText(0xEB7), roster->Entries[D_0032B390.func_00166598(0)].Name);
            cScreenOverlay::Unknown08->func_0019D568(0.47f, D_00338598[1], D_00338550[0] - 23.0f, text);
        } else {
            cScreenOverlay::Unknown08->func_0019D568(0.76f, D_00338598[1] + 65.0f, D_00338550[0] - 48.0f,
                                                     appText(0xE5C));
            unsigned short text[16];
            func_0017CE38(text, appText(0xEB7), roster->Entries[D_0032B390.func_00166598(0)].Name);
            cScreenOverlay::Unknown08->func_0019D568(0.47f, D_00338598[1], D_00338550[0] - 23.0f, text);
            func_0017CE38(text, appText(0xEB7), roster->Entries[D_0032B390.func_00166598(1)].Name);
            cScreenOverlay::Unknown08->func_0019D568(0.47f, D_00338598[2], D_00338550[0] - 23.0f, text);
        }
    }
    cResultsOverlay::func_001C0058();
    if (Unknown054[0] && mode != 7) {
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        D_00337FE8.scaleAlpha(Unknown70);
        cScreenOverlay::Unknown08->func_0019D568(0.7f, 116.0f, 118.0f, Unknown054);
    }
    cUnknown195FF0 text;
    text.func_00196028(cScreenOverlay::Unknown04);
    text.func_00195EE8();
    text.func_001961F0(0.88f, 0.88f);
    text.Unknown3C = tVec4F(1.0f, 0.953f, 0.729f, 0.106f);
    text.Unknown38 = Unknown70;
    if (mode == 5 || mode == 3) {
        text.func_00196070(116.0f, 346.0f, 380.0f, 100.0f);
    } else if (mode == 7) {
        text.func_00196070(116.0f, 320.0f, 380.0f, 100.0f);
    } else {
        text.func_00196070(116.0f, 352.0f, 380.0f, 100.0f);
    }
    text.func_00196088(Unknown114);
    text.func_00196218(0);
    text.func_001957D8(-1, 0);
    if (mode == 5 || mode == 3) {
        float scale = 0.92f;
        const unsigned short* line0 = appText(0x204);
        const unsigned short* line1 = appText(0x205);
        const unsigned short* line2 = appText(0x206);
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        D_00337FE8.scaleAlpha(Unknown70);
        float x = Unknown1DC + 60.0f;
        if (D_00337C58->Unknown58 == kLanguageGerman) {
            scale = 0.828f;
        }
        cScreenOverlay::Unknown04->func_0019D568(scale, x, 170.0f, line0);
        cScreenOverlay::Unknown04->func_0019D568(scale, x, 235.0f, line1);
        cScreenOverlay::Unknown04->func_0019D568(scale, x, 300.0f, line2);
    }
    if (Unknown1D8) {
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        D_00337FE8.scaleAlpha(Unknown70);
        float y = 194.0f;
        for (int i = 0; i < 3; i++) {
            cScreenOverlay::Unknown04->func_0019D568(0.92f, 486.0f, y, Unknown118[i]);
            y += 40.0f;
        }
    }
}
#endif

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

INCLUDE_ASM("ui/overlayman", __16cUnlockedOverlayi);
#ifdef SKIP_ASM
cUnlockedOverlay::cUnlockedOverlay()
{
    D_00338268[0] = appText(0x23B);
    D_00338268[1] = appText(0x23D);
    D_00338268[2] = appText(0x237);
    D_00338268[3] = appText(0x235);
    D_00338268[4] = appText(0x233);
    D_00338268[5] = appText(0x239);
    D_00338268[6] = appText(0xDB3);
    D_00338268[7] = appText(0xE1E);
    D_00338268[8] = appText(0x22A);
    D_00338268[9] = appText(0x23F);
    D_00338240[0] = appText(0x23A);
    D_00338240[1] = appText(0x23C);
    D_00338240[2] = appText(0x236);
    D_00338240[3] = appText(0x234);
    D_00338240[4] = appText(0x232);
    D_00338240[5] = appText(0x238);
    D_00338240[6] = appText(0xDB4);
    D_00338240[7] = appText(0xE1F);
    D_00338240[8] = appText(0x22A);
    D_00338240[9] = appText(0x23E);
    Unknown1D0[0] = 0x58;
    Unknown1D0[1] = 0x59;
    Unknown1D0[2] = -1;
    Unknown1D0[3] = 0x5A;
    Unknown1D0[4] = 0x5B;
    Unknown1D0[5] = 0x5C;
    Unknown1D0[6] = 0x5D;
    Unknown1D0[7] = -1;
    Unknown1D0[8] = 0x5F;
    Unknown1D0[9] = 0x5E;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B5BF8__16cUnlockedOverlayii);
#ifdef SKIP_ASM
// Descriptive name: textTable. The application's text table. Retail reads the table before the call that gives the id; with
// the member read in place, or appText(), it is read after it (func_001B5BF8 falls to about 90%).
inline cUnknownTextTable* textTable()
{
    return static_cast<cUnknownTextTable*>(D_00337C58->Unknown50);
}

void cUnlockedOverlay::func_001B5BF8(int kind, int slot)
{
    int count = Unknown054[slot][kind];
    if (count >= 2) {
        func_0017CE38(D_003385C0[0][Unknown1A4], D_00338240[kind], count);
        Unknown1F8[Unknown1A4] = Unknown1D0[kind];
        Unknown1A4++;
    } else if (count > 0) {
        if (kind == 3) {
            func_0017CE38(D_003385C0[0][Unknown1A4], D_00338268[kind], Unknown054[slot][kind], (D_00331EA8 + Unknown0F4[slot][kind])->Unknown04);
            Unknown1F8[Unknown1A4] = Unknown1D0[kind];
            Unknown1A4++;
        } else if (kind == 2) {
            if (Unknown0F4[slot][kind] == 6) {
                func_0017CE38(D_003385C0[0][Unknown1A4], D_00338268[kind], Unknown054[slot][kind], func_002C5160(textTable(), D_0032B390.func_0016B650(6)));
                Unknown1F8[Unknown1A4] = 0x58;
                Unknown1A4++;
            } else if (Unknown0F4[slot][kind] == 7) {
                func_0017CE38(D_003385C0[0][Unknown1A4], D_00338268[kind], Unknown054[slot][kind], func_002C5160(textTable(), D_0032B390.func_0016B650(7)));
                Unknown1F8[Unknown1A4] = -1;
                Unknown1A4++;
            }
        } else if (kind == 0 || kind == 1) {
            func_0017CE38(D_003385C0[0][Unknown1A4], D_00338268[kind], Unknown054[slot][kind], func_002C5160(textTable(), D_0032B390.func_0016B650(Unknown0F4[slot][kind])));
            Unknown1F8[Unknown1A4] = Unknown1D0[kind];
            Unknown1A4++;
        } else if (kind == 5) {
            int rank = reinterpret_cast<tAIUnknownSlotInfo*>(D_0032B390.func_00163F18(D_0032B390.func_00166580(slot)))->func_00164060();
            func_0017CE38(D_003385C0[0][Unknown1A4], D_00338268[kind], Unknown054[slot][kind], rank);
            Unknown1F8[Unknown1A4] = Unknown1D0[kind];
            Unknown1A4++;
        } else {
            func_0017CE38(D_003385C0[0][Unknown1A4], D_00338268[kind], Unknown054[slot][kind]);
            Unknown1F8[Unknown1A4] = Unknown1D0[kind];
            Unknown1A4++;
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001C0050__16cUnlockedOverlayi);
#ifdef SKIP_ASM
// 99.4%, see doc/problematic_functions.md
void cUnlockedOverlay::func_001C0050(int arg)
{
    int i;
    func_001AAE88();
    cResultsOverlay::Unknown38 = 0;
    cResultsOverlay::Unknown34 = 0;
    Entries[0].Set(0, appText(0x18D));
    for (i = 0; i < 16; i++) {
        D_00338510[i] = kResultsColourWhite;
    }
    for (i = 0; i < 8; i++) {
        D_003384F0[i] = kResultsColourWhite;
    }
    func_001BFB20("");
    Unknown1A8 = 0;
    Unknown1AC = 0;
    if (D_0032B390.Roster.Unknown320 == 4) {
        Unknown1A8 = D_0032B390.func_001618C0();
    } else {
        Unknown1AC = D_0032B390.func_001618E0();
    }
    const tAIUnknown335400* entries;
    int count = getPrizes(entries);
    for (i = 0; i < 4; i++) {
        Unknown1B0[i] = 0;
        Unknown1C0[i] = 0;
        Unknown194[i] = 0;
        for (int kind = 0; kind < 10; kind++) {
            Unknown054[i][kind] = 0;
            Unknown0F4[i][kind] = 0;
        }
    }
    for (int i = 0; i < 28; i++) {
        Unknown1F8[i] = -1;
    }
    for (int i = 0; i < count; i++) {
        int slot = D_0032B390.func_00166550(entries[i].Unknown00);
        if (slot <= -1) {
            slot = 0;
        }
        if (entries[i].Unknown04 == 9) {
            Unknown054[slot][entries[i].Unknown04] = entries[i].Unknown08;
        } else {
            Unknown054[slot][entries[i].Unknown04]++;
        }
        Unknown0F4[slot][entries[i].Unknown04] = entries[i].Unknown08;
        Unknown194[slot] = true;
    }
    cResultsOverlay::Unknown04 = 0;
    cResultsOverlay::Unknown08 = 1;
    Unknown1A4 = 0;
    for (int slot = 0; slot < 4; slot++) {
        if (Unknown194[slot]) {
            func_001B5BF8(5, slot);
            func_001B5BF8(9, slot);
            func_001B5BF8(8, slot);
            func_001B5BF8(4, slot);
            func_001B5BF8(3, slot);
            func_001B5BF8(2, slot);
            func_001B5BF8(1, slot);
            func_001B5BF8(0, slot);
            func_001B5BF8(6, slot);
            Unknown1B0[slot] = D_0032B390.func_00164918(D_0032B390.func_00166580(slot));
            if (Unknown054[slot][5] > 0 || Unknown054[slot][4] > 0) {
                Unknown1C0[slot] = (D_00331EA8 + D_0032B390.func_00164330(D_0032B390.func_00166580(slot)))->Unknown04;
            }
            if (Unknown1A4 > cResultsOverlay::Unknown04) {
                cResultsOverlay::Unknown04 = Unknown1A4;
            }
            Unknown1A4 = 7;
        }
    }
    func_001BFBE0(0, 156.0f);
    float height = static_cast<tOverlayPicture*>(func_001C0020(0x37))->Unknown08 + 10.0f;
    float spacing = 13.0f;
    if (D_0032B390.func_00164288() == 2) {
        spacing = 10.0f;
    }
    func_001AAE10(height + 7.0f + 23.0f + 51.0f, spacing);
    func_001BFB80(0, 280.0f);
    func_001BFB50(0, kResultsAlignLeft);
    Unknown94.func_001F1258();
    for (int line = 1; line <= cResultsOverlay::Unknown04; line++) {
        const unsigned short* text = D_003385C0[0][line - 1];
        int extra = 0x50;
        if (func_0017CC48(text) == 0) {
            extra = 0;
        }
        Unknown94.func_001F11C0(line, line, 1, 0, 0, func_0017CC48(text) + extra);
    }
    D_00343050->func_00232330();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001C0048__16cUnlockedOverlayi);
#ifdef SKIP_ASM
void cUnlockedOverlay::func_001C0048(int arg)
{
    D_00343050->func_00228D10(0);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001C0060__16cUnlockedOverlay);
#ifdef SKIP_ASM
void cUnlockedOverlay::func_001C0060()
{
    func_001AAEC0(460.0f);
    if (D_0032B390.func_00164288() != 2) {
        int last = 1;
        int i;
        for (i = 0; i < cResultsOverlay::Unknown04; i++) {
            if (Unknown94.Step == i + 1) {
                if (Unknown1F8[i] > 0) {
                    tARGB colour;
                    colour.A = 1.0f;
                    colour.R = 1.0f;
                    colour.G = 1.0f;
                    colour.B = 1.0f;
                    last = 0;
                    D_00337FE8.func_0014EEE8(colour);
                    func_001C0068(Unknown1F8[i], 44.0f, 160.0f, 0, 1.0f, 1.0f);
                }
            }
        }
        if (Unknown94.Step && last && Unknown1F8[i - 1] > 0) {
            tARGB colour;
            colour.A = 1.0f;
            colour.R = 1.0f;
            colour.G = 1.0f;
            colour.B = 1.0f;
            D_00337FE8.func_0014EEE8(colour);
            func_001C0068(Unknown1F8[i - 1], 44.0f, 160.0f, 0, 1.0f, 1.0f);
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001C0058__16cUnlockedOverlay);
#ifdef SKIP_ASM
void cUnlockedOverlay::func_001C0058()
{
    float y = static_cast<tOverlayPicture*>(func_001C0020(0x37))->Unknown08 + 10.0f + 7.0f + 23.0f + 5.0f;
    D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
    D_00337FE8.scaleAlpha(Unknown70);
    for (int i = 0; i < 4; i++) {
        if (Unknown1B0[i]) {
            unsigned short name[16];
            unsigned short line[200];
            func_0017CCB8(name, Unknown1B0[i]);
            func_0017CE70(line, "%s%s", appText(0xDF6), name);
            cScreenOverlay::Unknown08->func_0019D568(0.656f, 116.0f, y, line);
            cScreenOverlay::Unknown08->func_0019D568(0.8f, 116.0f, y + 28.0f, appText(0xDF7));
            y += 148.0f;
        }
    }
    cUnknown19DEC0 typed;
    typed.func_0019E380(reinterpret_cast<cFont*>(cScreenOverlay::Unknown04));
    typed.setSound(1);
    D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    for (int row = 0; row < cResultsOverlay::Unknown04; row++) {
        if (D_003385C0[0][row]) {
            typed.func_0019DF90(0, 0.85f, D_00338598[0], D_00338550[row], D_003385C0[0][row], Unknown94.func_001F1448(row + 1), 1, 1);
        }
    }
    if (Unknown1A8 || Unknown1AC) {
        cUnknown195FF0 text;
        text.func_00196028(cScreenOverlay::Unknown04);
        text.func_00195EE8();
        text.Unknown3C = tVec4F(1.0f, 1.0f, 1.0f, 1.0f);
        text.func_001961F0(0.85f, 0.85f);
        text.func_00196070(65.0f, 330.0f, 450.0f, 100.0f);
        if (Unknown1A8) {
            text.func_00196088(appText(0xC9C));
        } else {
            text.func_00196088(appText(0xC9D));
        }
        text.func_001957D8(-1, 0);
    }
    if (cResultsOverlay::Unknown34 > 0) {
        const unsigned short* texts[12];
        bool enabled[12];
        for (int i = 0; i < cResultsOverlay::Unknown34; i++) {
            texts[i] = Entries[i].Unknown04;
            enabled[i] = true;
        }
        func_001AA630(3, 600.0f, (Unknown2C + 480.0f) * 0.5f - 40.0f, 0, 0.73f, texts, cResultsOverlay::Unknown34,
                      cResultsOverlay::Unknown38, 0x74, 1, 1, enabled);
    }
}
#endif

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

INCLUDE_ASM("ui/overlayman", __21cHiScoreRecordOverlayi);
#ifdef SKIP_ASM
// 93.5%, see doc/problematic_functions.md
cHiScoreRecordOverlay::cHiScoreRecordOverlay()
{
    const char characters[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ1234567890 !()de";
    MEM_fill(D_003382A0, 0, sizeof(D_003382A0));
    strncpy(D_003382A0[0], characters, sizeof(D_003382A0));
    cResultsOverlay::Unknown44 = 1;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001C0050__21cHiScoreRecordOverlayi);
#ifdef SKIP_ASM
void cHiScoreRecordOverlay::func_001C0050(int arg)
{
    cBackdropOverlay::func_001C0050(arg);
    func_001AAE88();
    func_001AAE10(static_cast<tOverlayPicture*>(func_001C0020(0x37))->Unknown08 + 10.0f + 7.0f + 23.0f + 39.0f, 3.0f);
    func_001BFBE0(0, 131.0f);
    func_001BFB80(0, 83.0f);
    func_001BFB80(1, 128.0f);
    func_001BFB80(2, 73.0f);
    func_001BFB80(3, 90.0f);
    func_001BFB50(0, kResultsAlignLeft);
    func_001BFB50(1, kResultsAlignLeft);
    func_001BFB50(2, kResultsAlignLeft);
    func_001BFB50(3, kResultsAlignRight);
    cResultsOverlay::Unknown08 = 4;
    Unknown114 = true;
    cResultsOverlay::Unknown38 = 0;
    cResultsOverlay::Unknown34 = 0;
    for (int i = 0; i < 16; i++) {
        D_00338510[i] = kResultsColourNone;
    }
    for (int i = 0; i < 8; i++) {
        D_003384F0[i] = kResultsColourNone;
    }
    MEM_fill(Unknown064, 0, 0xB);
    tAIUnknownCoursePart* part = 0;
    switch (D_0032B390.Roster.Unknown320) {
    case 3:
    case 5:
        part = D_0032B390.func_00163468(1, D_0032B390.Roster.Unknown31C);
        func_0017CE38(D_0033C9C0, D_003384C0[1], part->Count);
        break;
    case 2:
    case 4:
    case 9:
        part = D_0032B390.func_00163468(0, D_0032B390.Roster.Unknown31C);
        func_0017CE38(D_0033C9C0, D_003384C0[0], part->Count);
        break;
    case 7:
        part = D_0032B390.func_00163468(2, D_0032B390.Roster.Unknown31C);
        func_0017CC80(D_0033C9C0, appText(0xEA1));
        break;
    }
    cResultsOverlay::Unknown04 = part->Count;
    if (D_0032B390.Roster.Unknown320 != 7) {
        func_001BFAB0(0, appText(0xE5F));
        func_001BFAB0(1, appText(0xE5D));
        func_001BFAB0(2, appText(0x1CD));
        func_001BFAB0(3, appText(0xE5E));
    }
    Unknown110 = 0;
    func_001B81B8();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001C0048__21cHiScoreRecordOverlayi);
#ifdef SKIP_ASM
void cHiScoreRecordOverlay::func_001C0048(int arg)
{
    D_00343050->func_00228D10(0);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001C0060__21cHiScoreRecordOverlay);
#ifdef SKIP_ASM
void cHiScoreRecordOverlay::func_001C0060()
{
    int mode = D_0032B390.Roster.Unknown320;
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    if (mode == 7) {
        func_001AAEC0(410.0f);
    } else {
        func_001AAEC0(460.0f);
    }
    graphics->func_001E9418(3);
    graphics->func_001E9458(7);
    char text[2];
    text[0] = D_003382A0[Unknown058][Unknown05C];
    text[1] = 0;
    cScreenOverlay::Unknown04->textExtent(text, 0, 1.0f);
    D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    if (cResultsOverlay::Unknown3C) {
        D_00337FE8.scaleAlpha(Unknown70 * 0.5f);
    } else {
        D_00337FE8.scaleAlpha(Unknown70 * 0.2f);
    }
    func_001C0068(0x36, D_003CE788 + 1.0f + Unknown05C * D_00338218, D_00338224 + Unknown058 * D_0033821C - 1.0f, 0x20, 1.12f, 1.1f);
    if (mode == 7) {
        graphics->SetTexture(-1, 0);
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        D_00337FE8.scaleAlpha(0.3f);
        D_00337FE8.func_0019B108(213.0f, 287.0f, 200.0f, 25.0f);
    } else {
        int length = func_002FD260(Unknown064);
        Unknown064[length] = '.';
        Unknown064[length + 1] = 0;
        cScreenOverlay::Unknown04->textExtent(Unknown064, 0, 0.85f);
        Unknown064[length] = 0;
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 0.0f));
        if (cResultsOverlay::Unknown3C) {
            D_00337FE8.scaleAlpha(Unknown70);
        } else {
            D_00337FE8.scaleAlpha(Unknown70 * 0.4f);
        }
        func_001C0068(0x32, D_00338598[1] - 15.0f, Unknown054 + 2.0f, 0, 1.2f, 1.2f);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001C0058__21cHiScoreRecordOverlay);
#ifdef SKIP_ASM
void cHiScoreRecordOverlay::func_001C0058()
{
    int mode = D_0032B390.Roster.Unknown320;
    cResultsOverlay::func_001C0058();
    char text[2];
    memset(text, 0, 2);
    D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    D_00337FE8.scaleAlpha(Unknown70);
    float y = D_00338224;
    for (int row = 0; row < 3; row++) {
        float x = D_003CE788;
        for (int column = 0; column < 14; column++) {
            float width;
            text[0] = D_003382A0[row][column];
            if (text[0] == 0) {
                break;
            }
            if (text[0] == 'e') {
                width = cScreenOverlay::Unknown04->textExtent(appText(0x112), 0, 0.55f);
                cScreenOverlay::Unknown04->text(x - width * 0.5f, y + 4.0f, appText(0x112), 0.55f);
            } else if (text[0] == 'd') {
                func_001C0068(0x32, x - 5.0f, y + 3.0f, 1, 1.23f, 1.23f);
            } else {
                width = cScreenOverlay::Unknown04->textExtent(text, 0, 1.0f);
                cScreenOverlay::Unknown04->text(x - width * 0.5f, y, text, 1.0f);
            }
            x += D_00338218;
        }
        y += D_0033821C;
    }
    if (mode == 7) {
        tAIUnknownRoster* roster = D_0032B390.getRoster();
        tAIUnknownCoursePart* part = D_0032B390.func_00163468(2, roster->Unknown31C);
        cUnknown195FF0 title;
        title.func_00196028(cScreenOverlay::Unknown08);
        title.func_00195EE8();
        title.Unknown3C = tVec4F(1.0f, 0.953f, 0.729f, 0.106f);
        title.setUnknown6C(1);
        title.setAlign(1);
        title.Unknown38 = Unknown70;
        title.func_001961F0(0.7f, 0.7f);
        title.func_00196070(132.0f, 135.0f, 370.0f, 100.0f);
        unsigned short message[0x100];
        func_0017CE38(message, appText(0xEA0));
        title.func_00196088(message);
        title.func_00196218(0);
        title.func_001957D8(-1, 0);
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 0.471f, 0.039f));
        D_00337FE8.Colour.A = Unknown70;
        cScreenOverlay::Unknown08->func_0019D868(0.65f, 300.0f, 190.0f, appText(0xE9E));
        cScreenOverlay::Unknown08->func_0019D868(0.65f, 300.0f, 210.0f, appText(0xE9D));
        cScreenOverlay::Unknown08->func_0019D868(0.65f, 300.0f, 230.0f, appText(0xE9F));
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        D_00337FE8.Colour.A = Unknown70;
        unsigned short time[24];
        func_001A6BA0(part->Entries[0].Unknown10, time);
        cScreenOverlay::Unknown04->func_0019D868(0.9f, 400.0f, 190.0f, time);
        unsigned short best[24];
        func_001A6BA0(roster->Unknown32C, best);
        cScreenOverlay::Unknown04->func_0019D868(0.9f, 400.0f, 210.0f, best);
        unsigned short difference[24];
        func_001A6C90(part->Entries[0].Unknown10 - roster->Unknown32C, difference);
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.0f, 1.0f, 0.0f));
        D_00337FE8.Colour.A = Unknown70;
        cScreenOverlay::Unknown04->func_0019D868(0.9f, 400.0f, 230.0f, difference);
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        D_00337FE8.Colour.A = Unknown70;
        cScreenOverlay::Unknown08->func_0019D770(0.7f, 320.0f, 260.0f, appText(0xE21));
        if (Unknown064[0]) {
            D_00337C58->Unknown724->func_001E9458(0x13);
            D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
            D_00337FE8.scaleAlpha(Unknown70);
            cScreenOverlay::Unknown04->func_0019D6E0(1.0f, 320.0f, 290.0f, Unknown064);
        }
    } else if (Unknown064[0]) {
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        D_00337FE8.scaleAlpha(Unknown70);
        cScreenOverlay::Unknown04->func_0019D3F0(0.85f, D_00338598[1], Unknown054, Unknown064);
    }
    if (D_00337C58->Unknown730->Unknown1C->Unknown4F8 == 0) {
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        D_00337FE8.scaleAlpha(Unknown70);
        const unsigned short* prompt = appText(0x113);
        if (Unknown058 == 2 && Unknown05C == 13) {
            prompt = appText(0x18D);
        }
        bool enabled = true;
        cScreenOverlay::Unknown04->textExtent(prompt, 0, 0.73f);
        float height = 430.0f;
        if (mode == 7) {
            height = 405.0f;
        }
        func_001AA630(3, 600.0f, height, 0, 0.73f, &prompt, 1, -1, 0x74, 1, 0, &enabled);
    }
    D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
    D_00337FE8.scaleAlpha(Unknown70);
    if (mode != 7) {
        cScreenOverlay::Unknown08->func_0019D770(0.7f, 320.0f, 256.0f, appText(0xE20));
        cScreenOverlay::Unknown08->func_0019D770(0.7f, 320.0f, 280.0f, appText(0xE21));
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A88F8__21cHiScoreRecordOverlay);
#ifdef SKIP_ASM
void cHiScoreRecordOverlay::func_001A88F8()
{
    cResultsOverlay::func_001A88F8();
    int buttons = func_001A8688(D_00337C58->Unknown730->Unknown38->Unknown0C);
    if (buttons == 0) {
        return;
    }
    if (buttons & 0x20001) {
        func_001A8648();
        Unknown058--;
        if (Unknown058 < 0) {
            Unknown058 = 2;
        }
        while (D_003382A0[Unknown058][Unknown05C] == 0) {
            Unknown058--;
        }
    }
    if (buttons & 0x40002) {
        func_001A8648();
        Unknown058 = (Unknown058 + 1) % 3;
        while (D_003382A0[Unknown058][Unknown05C] == 0) {
            Unknown058 = (Unknown058 + 1) % 3;
        }
    }
    if (buttons & 0x100008) {
        func_001A8648();
        Unknown05C--;
        if (Unknown05C < 0) {
            Unknown05C = 13;
        }
        while (D_003382A0[Unknown058][Unknown05C] == 0) {
            Unknown05C--;
        }
    }
    if (buttons & 0x80004) {
        func_001A8648();
        Unknown05C = (Unknown05C + 1) % 14;
        while (D_003382A0[Unknown058][Unknown05C] == 0) {
            Unknown05C = (Unknown05C + 1) % 14;
        }
    }
    if (buttons & 0x800) {
        char character = D_003382A0[Unknown058][Unknown05C];
        func_001A8668();
        if (character == 0x64) {
            func_001A8658();
            if (Unknown114) {
                Unknown114 = false;
            }
            if (Unknown060 > 0) {
                Unknown060--;
                Unknown064[Unknown060] = 0;
            }
        } else if (character == 0x65) {
            Unknown114 = true;
            if (func_001B81B8() == 0) {
                int unlocked = 0;
                int count = D_003353F8;
                const tAIUnknown335400* entries = D_00335400;
                for (int i = 0; i < count; i++) {
                    if (entries[i].Unknown04 != 7) {
                        unlocked++;
                    }
                }
                D_00337C58->Unknown730->Unknown38->func_001A7860(2, -1);
                if (unlocked != 0) {
                    D_00337C58->Unknown730->Unknown38->func_001A7848(0xD, -1);
                } else {
                    D_00337C58->Unknown730->Unknown38->func_001A7848(1, -1);
                }
            }
        } else {
            if (Unknown114) {
                Unknown114 = false;
                MEM_fill(Unknown064, 0, 0xB);
                Unknown060 = 0;
            }
            if (Unknown060 < 9) {
                Unknown064[Unknown060] = character;
                Unknown060++;
            } else {
                Unknown064[Unknown060 - 1] = character;
            }
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B81B8__21cHiScoreRecordOverlay);
#ifdef SKIP_ASM
// 96.5%, see doc/problematic_functions.md
int cHiScoreRecordOverlay::func_001B81B8()
{
    tHiScoreRecord* record = &D_0032ECA0[Unknown110];
    tAIUnknownCoursePart* part = record->Unknown08;
    if (Unknown110 > 0) {
        const char* name = D_0032B390.func_00164968(D_00337C58->Unknown730->Unknown38->Unknown0C, Unknown064);
        libc__strcpy_newlib_(Unknown064, name);
        libc__strcpy_newlib_((D_0032ECA0 + Unknown110 - 1)->Unknown0C->Unknown00, name);
    }
    int mode = D_0032B390.Roster.Unknown320;
    if (record->Unknown00 < 0) {
        return 0;
    }
    MEM_fill(D_003385C0, 0, sizeof(D_003385C0));
    D_00337C58->Unknown730->Unknown38->func_001A7878(record->Unknown00);
    for (int i = 0; i < record->Unknown08->Count; i++) {
        tAIUnknownCourseEntry* entry = &part->Entries[i];
        func_001BFA08(0, i, i + 1);
        if (entry == record->Unknown0C) {
            D_00338510[i] = kResultsColourWhite;
            Unknown054 = D_00338550[i];
            D_00343050->func_00232240(i);
            if (Unknown114) {
                libc__strcpy_newlib_(Unknown064, entry->Unknown00);
                const unsigned short* format = appText(0x114);
                func_0017CE38(Unknown070, format, Unknown064);
            }
        } else {
            D_00338510[i] = kResultsColourNone;
            func_001BFA50(1, i, entry->Unknown00);
        }
        func_001BFA50(2, i, (D_00331EA8 + entry->Unknown0C)->Unknown04);
        if (record->Unknown08->Unknown6C) {
            func_001A6BA0(entry->Unknown10, D_003385C0[3][i]);
        } else {
            func_001BFA08(3, i, entry->Unknown10);
        }
        if (mode == 7) {
            func_001BFA50(0, i, "");
            func_001BFA50(1, i, "");
            func_001BFA50(2, i, "");
            func_001BFA50(3, i, "");
        }
    }
    if (record->Unknown08->Unknown6C) {
        func_001BFAB0(3, appText(0xE61));
    } else {
        func_001BFAB0(3, appText(0xE5E));
    }
    if (mode == 7) {
        func_001BFAC8(3, "");
    }
    Unknown058 = 2;
    Unknown05C = 0xD;
    Unknown060 = func_002FD260(Unknown064);
    Unknown110++;
    return 1;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001C0060__14cLessonOverlay);
#ifdef SKIP_ASM
void cLessonOverlay::func_001C0060()
{
    D_00337C58->Unknown730->LessonMan->func_0014C098(this);
}
#endif

void cLessonControllerOverlay::func_001C0060()
{
}

INCLUDE_ASM("ui/overlayman", __12cSaveOverlayi);
#ifdef SKIP_ASM
cSaveOverlay::cSaveOverlay()
{
    Unknown434 = 0x1C2;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B8658__12cSaveOverlayRC5tARGBffff);
#ifdef SKIP_ASM
void cSaveOverlay::func_001B8658(const tARGB& colour, float x, float y, float width, float height)
{
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    graphics->func_001E9418(0);
    graphics->SetTexture(-1, 0);
    D_00337FE8.func_0014EEE8(colour);
    D_00337FE8.func_0019B108(x, y, width, height);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001D22C8__12cSaveOverlay);
#ifdef SKIP_ASM
void cSaveOverlay::func_001D22C8()
{
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    graphics->func_001E9418(3);
    graphics->SetTexture(-1, 0);
    D_00337FE8.Colour.A = 1.0f;
    D_00337FE8.Colour.R = 1.0f;
    D_00337FE8.Colour.G = 1.0f;
    D_00337FE8.Colour.B = 1.0f;
    func_001A9BB8(290.0f, 0xE);
    float height = static_cast<tOverlayPicture*>(func_001C0020(0x2A))->Unknown08 * 0.8f;
    float top = 240.0f - height * 0.5f;
    graphics->func_001E9458(0xF);
    D_00337FE8.Colour.A = 1.0f;
    D_00337FE8.Colour.R = 1.0f;
    D_00337FE8.Colour.G = 1.0f;
    D_00337FE8.Colour.B = 1.0f;
    float bottom = top + height;
    float left = 104.0f;
    float step = 412.0f / 15.0f;
    func_001A9F80(1, left, top, 412.0f, height);
    graphics->func_001E9458(0x10);
    graphics->SetTexture(-1, 0);
    D_00337FE8.setColour(1.0f, 0.0f, 0.0f, 0.0f);
    float x = left + step;
    for (int i = 0; i < 14; i++, x += step) {
        D_00337FE8.func_0019C1E8(x, top + 0.5f, x, bottom - 1.0f);
    }
    graphics->func_001E9458(0x11);
    if (mProgress > 0.0f) {
        float filled = step * 14.0f * mProgress + step; // named: the match needs it
        D_00337FE8.setColour(0.8f, 0.0f, 0.9f, 0.0f);
        func_001A9F80(1, left - 1.0f, top, filled, height);
    }
    graphics->func_001E9458(0x12);
    D_00337FE8.Colour.A = 1.0f;
    D_00337FE8.Colour.R = 1.0f;
    D_00337FE8.Colour.G = 1.0f;
    D_00337FE8.Colour.B = 1.0f;
    func_001A9F80(2, 104.0f, top - 0.5f, 412.0f, height);
    cFont* font = D_00337C58->Unknown60;
    unsigned short message[0x100];
    cUnknown195FF0 text;
    func_0017CE38(message, appText(0x1C3), mActiveTitleString);
    float width = font->textExtent(message, 0, 1.0f);
    if (width < 200.0f) {
        width = 200.0f;
    } else if (width > 384.0f) {
        if (width > 512.0f) {
            width = 384.0f;
        } else {
            width = 320.0f;
        }
    }
    D_00337FE8.Colour.A = 1.0f;
    D_00337FE8.Colour.R = 1.0f;
    D_00337FE8.Colour.G = 1.0f;
    D_00337FE8.Colour.B = 1.0f;
    float boxWidth = width + 10.0f;
    left = 320.0f - boxWidth * 0.5f;
    text.func_00196028(font);
    text.func_00196070(left, 144.0f, boxWidth, font->MaxCharHeight);
    text.func_00196088(message);
    text.setAlign(1);
    text.func_001957D8(-1, 0);
    func_001D3A88();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001D3A88__12cSaveOverlay);
#ifdef SKIP_ASM
void cSaveOverlay::func_001D3A88()
{
    const unsigned short* message;
    if (mpMemCard->IsRemovable()) {
        message = func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x15E);
    } else {
        message = func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0xDEB);
    }
    D_00337C58->Unknown724->func_001E9458(0x13);
    cUnknown195FF0 text;
    text.func_00196028(D_00337C58->Unknown60);
    text.setAlign(1);
    text.func_00196070(128.0f, 312.0f, 384.0f, 96.0f);
    text.func_00196088(message);
    text.Unknown3C = tVec4F(mFlash, 1.0f, 1.0f, 1.0f);
    text.func_001957D8(-1, 0);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001D3AA0__12cSaveOverlay);
#ifdef SKIP_ASM
// y, step and x are each set again for the second part of the screen, as retail shows: 86.4 (the first line) and 288.0
// are both in f24, 36.0 and -2.0 in f26, 448.0 and 420.0 in f25, each kept across calls, and 420.0 is loaded only before
// the last text that uses 448.0. With a variable for each value: 99.5% (step), 99.6% (y), 96.8% (x, one more saved register).
void cSaveOverlay::func_001D3AA0()
{
    func_001A9BB8(420.0f, 5);
    func_001A9928(appText(Unknown434), 0xE, 25.0f);
    tARGB on(1.0f, 1.0f, 1.0f, 1.0f);
    tARGB off(0.5f, 1.0f, 1.0f, 1.0f);
    tARGB selected(1.0f, 1.0f, 0.8203125f, 0.0f);
    tARGB bar(0.7f, 0.15625f, 0.29296875f, 0.78125f);
    if (mState != 7) {
        on = tARGB(1.0f, 0.4f, 0.4f, 0.4f);
        selected = tARGB(0.4f, 1.0f, 0.8203125f, 0.0f);
        bar = tARGB(0.4f, 0.15625f, 0.29296875f, 0.78125f);
    }
    cFont* font = D_00337C58->Unknown60;
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    float y = 480.0f * 0.18f;
    float step = 36.0f; // from one line to the next
    graphics->func_001E9458(0xB);
    graphics->func_001E9418(3);
    graphics->func_001E9338(1, 0);
    graphics->SetTexture(-1, 0);
    graphics->func_001E9458(0xD);
    D_00337FE8.func_0014EEE8(on);
    unsigned short line[0x80];
    mpMemCard->GetDeviceName(Unknown21C, line, 0x80);
    float width = font->textExtent(line, 0, 1.0f);
    font->func_0019D568(1.0f, 320.0f - width * 0.5f, y, line);
    cUnknown195FF0 text;
    text.func_00196028(font);
    mpMemCard->GetStatus(line);
    width = font->textExtent(line, 0, 1.0f);
    float height = font->MaxCharHeight;
    y = height + y;
    text.func_00196070(320.0f - width * 0.5f, y + 7.0f, width, height * 3.0f);
    text.func_00196088(line);
    text.setAlign(1);
    text.func_001957D8(-1, 0);
    graphics->func_001E9458(0xE);
    y = 168.0f;
    for (int i = 0; i < mpMemCard->GetMaxFiles(); i++) {
        unsigned short title[0x100];
        mpMemCard->GetTitleString(i, title);
        if (i == mFileCursor && func_0017CC48(title)) {
            graphics->func_001E9458(0xA);
            graphics->SetTexture(-1, 0);
            D_00337FE8.func_0014EEE8(bar);
            D_00337FE8.func_0019B108(192.0f, y - 480.0f * 0.022f, 640.0f * 0.58f, 36.0f);
            graphics->func_001E9458(0xE);
            D_00337FE8.func_0014EEE8(selected);
        }
        D_00337FE8.func_0014EEE8(on);
        func_0017CE70(line, "%d", i + 1);
        font->func_0019D568(1.0f, 640.0f * 0.32f, y, line);
        font->func_0019D568(1.0f, 640.0f * 0.37f, y, title);
        if (mFileType == 1) {
            break;
        }
        y += step;
    }
    y = 288.0f;
    step = -2.0f; // from a text to its picture
    float x = 448.0f;
    const unsigned short* choose = appText(0x1BB);
    const unsigned short* back = appText(0x154);
    const unsigned short* erase = appText(0x157);
    graphics->SetTexture(-1, 0);
    float row = font->MaxCharHeight + 10.0f;
    float chooseY = row + row + y;
    float backY = row * 3.0f + y;
    float eraseY = row * 4.0f + y;
    D_00337FE8.func_0014EEE8(cMCOverlayManager::Unknown10 ? on : off);
    font->func_0019D568(1.0f, x, chooseY, choose);
    chooseY += step;
    D_00337FE8.func_0014EEE8(cMCOverlayManager::Unknown1C ? on : off);
    font->func_0019D568(1.0f, x, backY, back);
    backY += step;
    D_00337FE8.func_0014EEE8(cMCOverlayManager::Unknown18 ? on : off);
    font->func_0019D568(1.0f, x, eraseY, erase);
    eraseY += step;
    x = 420.0f;
    D_00337FE8.func_0014EEE8(cMCOverlayManager::Unknown10 ? on : off);
    func_001C0068(0x74, x, chooseY, 0, 1.0f, 1.0f);
    D_00337FE8.func_0014EEE8(on);
    func_001C0068(0x73, x, backY, 0, 1.0f, 1.0f);
    D_00337FE8.func_0014EEE8(cMCOverlayManager::Unknown18 ? on : off);
    func_001C0068(0x72, x, eraseY, 0, 1.0f, 1.0f);
    if (mState != 7) {
        graphics->func_001E9418(3);
        graphics->SetTexture(-1, 0);
        D_00337FE8.setColour(0.8f, 0.0f, 0.0f, 0.0f);
        D_00337FE8.func_0019B108(0.0f, 0.0f, 640.0f, 480.0f);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001D3AB0__12cSaveOverlayPCUsT1T1i);
#ifdef SKIP_ASM
// 98.9%, see doc/problematic_functions.md
void cSaveOverlay::func_001D3AB0(const unsigned short* title, const unsigned short* yes, const unsigned short* no, int flag)
{
    func_001A9BB8(300.0f, 0x10);
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    graphics->func_001E9458(0x12);
    cFont* font = D_00337C58->Unknown60;
    cUnknown195FF0 text;
    text.func_00196028(font);
    float textWidth = font->textExtent(title, 0, 1.0f);
    if (textWidth < 200.0f) {
        textWidth = 200.0f;
    } else if (textWidth > 384.0f) {
        if (textWidth > 512.0f) {
            textWidth = 384.0f;
        } else {
            textWidth = 320.0f;
        }
    }
    float width = 640.0f; // the text's width isn't used
    float centre = 320.0f;
    text.func_00196070(0.0f, 204.0f, width, 120.0f);
    if (title) {
        text.func_00196088(title);
        text.func_001961E8(text.Unknown14 + 4.0f);
    }
    text.setAlign(1);
    text.func_001964A0();
    D_00337FE8.Colour.A = 1.0f;
    D_00337FE8.Colour.R = 1.0f;
    D_00337FE8.Colour.G = 1.0f;
    D_00337FE8.Colour.B = 1.0f;
    graphics->func_001E9458(0x13);
    graphics->func_001E9418(2);
    text.func_001957D8(-1, 0);
    int yesPicture;
    int noPicture;
    if (flag) {
        yesPicture = 0x74;
        noPicture = 0x73;
    } else {
        yesPicture = 0x73;
        noPicture = 0x74;
    }
    float y = 295.0f;
    float itemX;
    if (yes && no) {
        float noWidth = font->textExtent(no, 0, 1.0f);
        float right = width * 0.13f;
        float left = width * 0.27f;
        float x = centre - (centre + right + 24.0f + noWidth - (centre - left)) * 0.5f - (centre - left) + centre;
        itemX = x - left;
        func_001C0068(yesPicture, itemX, y, 0, 1.0f, 1.0f);
        D_00337FE8.Colour.A = 1.0f;
        D_00337FE8.Colour.R = 1.0f;
        D_00337FE8.Colour.G = 1.0f;
        D_00337FE8.Colour.B = 1.0f;
        font->func_0019D568(1.0f, itemX + 24.0f, 296.0f, yes);
        itemX = x + right;
        func_001C0068(noPicture, itemX, y, 0, 1.0f, 1.0f);
        D_00337FE8.Colour.A = 1.0f;
        D_00337FE8.Colour.R = 1.0f;
        D_00337FE8.Colour.G = 1.0f;
        D_00337FE8.Colour.B = 1.0f;
        font->func_0019D568(1.0f, itemX + 24.0f, 296.0f, no);
    } else if (yes || no) {
        const unsigned short* prompt = no;
        if (yes) {
            prompt = yes;
        }
        itemX = centre - (font->textExtent(prompt, 0, 1.0f) + 24.0f) * 0.5f;
        func_001C0068(yesPicture, itemX, y, 0, 1.0f, 1.0f);
        D_00337FE8.Colour.A = 1.0f;
        D_00337FE8.Colour.R = 1.0f;
        D_00337FE8.Colour.G = 1.0f;
        D_00337FE8.Colour.B = 1.0f;
        font->func_0019D568(1.0f, itemX + 24.0f, y + 1.0f, prompt);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001D3AA8__12cSaveOverlayPCUs);
#ifdef SKIP_ASM
void cSaveOverlay::func_001D3AA8(const unsigned short* message)
{
    float width = 0.0f;
    func_001A9BB8(300.0f, 0x10);
    D_00337C58->Unknown724->func_001E9458(0x12);
    cFont* font = D_00337C58->Unknown60;
    if (message) {
        width += font->textExtent(message, 0, 1.0f);
    }
    if (width < 200.0f) {
        width = 200.0f;
    } else if (width > 384.0f) {
        if (width > 512.0f) {
            width = 384.0f;
        } else {
            width = 320.0f;
        }
    }
    float height = font->MaxCharHeight;
    float boxWidth = width + 10.0f;
    float top = static_cast<int>(240.0f - height * 0.5f);
    float left = 320.0f - boxWidth * 0.5f;
    cUnknown195FF0 text;
    text.func_00196028(font);
    text.func_00196070(left, top, boxWidth, height);
    text.setAlign(1);
    if (message) {
        text.func_00196088(message);
        text.func_001961E8(text.Unknown14 + 4.0f);
    }
    text.func_001964A0();
    D_00337FE8.Colour.A = 1.0f;
    D_00337FE8.Colour.R = 1.0f;
    D_00337FE8.Colour.G = 1.0f;
    D_00337FE8.Colour.B = 1.0f;
    text.func_001957D8(-1, 0);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001D3A90__12cSaveOverlay);
#ifdef SKIP_ASM
void cSaveOverlay::func_001D3A90()
{
    unsigned short name[0x100];
    tARGB bar(0.7f, 0.15625f, 0.29296875f, 0.78125f);
    func_001A9BB8(380.0f, 5);
    float y = 96.0f;
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    cFont* font = D_00337C58->Unknown60;
    graphics->func_001E9458(0xB);
    graphics->func_001E9418(3);
    graphics->func_001E9338(1, 0);
    graphics->SetTexture(-1, 0);
    font->text(640.0f * 0.06f, 480.0f * 0.04f, appText(Unknown434), 1.3f);
    for (int i = 0; i < mpMemCard->GetMaxDevices(); i++) {
        if (i == Unknown21C) {
            graphics->func_001E9458(0xA);
            graphics->SetTexture(-1, 0);
            D_00337FE8.func_0014EEE8(bar);
            // a bar in the middle of the screen
            D_00337FE8.func_0019B108((640.0f - 640.0f * 0.82f) * 0.5f, y - 3.0f, 640.0f * 0.82f, 480.0f * 0.06f);
            graphics->func_001E9458(0xE);
            D_00337FE8.func_0014EEE8(tARGB(0.7f, 0.15625f, 0.29296875f, 0.78125f));
        }
        GetDeviceDisplayString(i, name, 0x100);
        if (mDevices[i].bPluggedIn && mDevices[i].bValid) {
            D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        } else {
            D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.5f, 0.5f, 0.5f));
        }
        font->func_0019D568(1.1f, 96.0f, y, name);
        y += 480.0f * 0.055f;
    }
    tARGB on(1.0f, 1.0f, 1.0f, 1.0f);
    tARGB off(0.5f, 1.0f, 1.0f, 1.0f);
    y = 288.0f;
    float x = 512.0f;
    const unsigned short* choose = appText(0x155);
    const unsigned short* back = appText(0x154);
    float height = font->MaxCharHeight + 4.0f;
    float backY = height * 3.0f + y;
    float chooseY = height + height + y;
    if (mDevices[Unknown21C].bPluggedIn && mDevices[Unknown21C].bValid) {
        D_00337FE8.func_0014EEE8(on);
    } else {
        D_00337FE8.func_0014EEE8(off);
    }
    font->func_0019D568(1.0f, x, chooseY, choose);
    D_00337FE8.func_0014EEE8(on);
    font->func_0019D568(1.0f, x, backY, back);
    x -= 28.0f;
    chooseY += -2.0f;
    backY += -2.0f;
    if (mDevices[Unknown21C].bPluggedIn && mDevices[Unknown21C].bValid) {
        D_00337FE8.func_0014EEE8(on);
    } else {
        D_00337FE8.func_0014EEE8(off);
    }
    func_001C0068(0x74, x, chooseY, 0, 1.0f, 1.0f);
    D_00337FE8.func_0014EEE8(on);
    func_001C0068(0x73, x, backY, 0, 1.0f, 1.0f);
}
#endif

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

INCLUDE_ASM("ui/overlayman", func_001C0050__25cPointDistributionOverlayi);
#ifdef SKIP_ASM
void cPointDistributionOverlay::func_001C0050(int arg)
{
    cBackdropOverlay::func_001C0050(arg);
    D_0033D6B0[0] = 0x25;
    D_0033D6B0[1] = 0x27;
    D_0033D6B0[2] = 0x28;
    D_0033D6B0[3] = 0x29;
    int points = D_0032B390.func_00164368(D_0032B390.func_00166580(0));
    Unknown430 = 0;
    Unknown444 = 0;
    Unknown448 = 0.0f;
    Unknown438 = points;
    Unknown43C = points;
    D_0032B390.func_00163F10("");
    D_0032B390.Unknown0004 = 0;
    if (D_0032B390.Unknown370C == 1) {
        D_00343050->func_002314E0(D_0032B390.func_00164840(D_0032B390.func_00166580(0)));
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001C0048__25cPointDistributionOverlayi);
#ifdef SKIP_ASM
void cPointDistributionOverlay::func_001C0048(int arg)
{
    D_00343050->func_00228D10(0);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001BA300__25cPointDistributionOverlay);
#ifdef SKIP_ASM
int cPointDistributionOverlay::func_001BA300()
{
    if (D_0032B390.Unknown370C == 1) {
        Unknown444 = 1;
        Unknown448 = 5.0f;
    }
    return Unknown444;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A88F8__25cPointDistributionOverlay);
#ifdef SKIP_ASM
void cPointDistributionOverlay::func_001A88F8()
{
    int done = 0;
    cBackdropOverlay::func_001A88F8();
    if (Unknown430 == 2) {
        update();
        if (!isManagerDone()) {
            return;
        }
        if (isManagerSaved()) {
            D_0032B390.func_00161A98();
            done = func_001BA300() == 0;
        }
        Unknown430 = 0;
        ManagerLoseState();
    }
    if (Unknown444) {
        if (Unknown448 > 0.0f && !Unknown328[0]) {
            Unknown448 -= 1.0f / 60.0f;
        }
        if (Unknown448 <= 0.0f) {
            done = 1;
        }
    } else if (Unknown328[0]) {
        int result = func_001AAC08(-1);
        if (result == 2) {
            return;
        }
        if (result == 0) {
            return;
        }
        if (result == 3) {
            Unknown430 = 0;
            if (func_001BA300() == 0) {
                done = 1;
            }
        } else if (result == 1 && Unknown430 == 1) {
            Unknown430 = 2;
            Unknown434 = 0x1C4;
            ManagerGainState();
            writeSetSize(0x27D4);
            writeSetFileType(1);
            ManagerStart();
        }
    } else {
        int buttons = func_001A8688(-1);
        if (buttons) {
            if (buttons & 0x20001) {
                func_001A8638();
                Unknown440--;
                if (Unknown440 < 0) {
                    Unknown440 = 3;
                }
            }
            if (buttons & 0x40002) {
                func_001A8638();
                Unknown440++;
                if (Unknown440 >= 4) {
                    Unknown440 = 0;
                }
            }
            if (buttons & 0x100008) {
                if (D_0032B390.func_001644E8(D_0032B390.func_00166580(0), Unknown440)) {
                    func_001A8638();
                } else {
                    func_001A8678();
                }
            }
            if (buttons & 0x80004) {
                if (D_0032B390.func_00164398(D_0032B390.func_00166580(0), Unknown440)) {
                    func_001A8638();
                } else {
                    func_001A8678();
                }
            }
            if ((buttons & 0x800) && !D_0032B390.func_00164368(D_0032B390.func_00166580(0))) {
                Unknown430 = 1;
                func_001AA090(appText(0x1C1), 0, appText(0x1D6), appText(0x188), appText(0x154));
            }
        }
    }
    if (done) {
        D_00337C58->Unknown730->Unknown38->func_001A7860(0xF, -1);
        if (D_0032B390.Unknown370C == 1) {
            D_0032B390.func_00164840(D_0032B390.func_00166580(0));
            tAIUnknown331EA8* rider = &D_00331EA8[D_0032B390.func_00164330(D_0032B390.func_00166580(0))];
            D_00337C58->Unknown730->Unknown1C->func_00113BB0();
            D_0032B390.Unknown3260 = 0x30;
            D_00337C58->Unknown730->Unknown54 = 1;
            char path[64];
            sprintf(path, "data/video/rr_%s.mpc", rider->Prefix);
            D_0032B390.func_00163F10(path);
            D_0032B390.Unknown0004 = 1;
        } else {
            D_00337C58->Unknown730->Unknown38->func_001A7848(0x11, -1);
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001C0058__25cPointDistributionOverlay);
#ifdef SKIP_ASM
void cPointDistributionOverlay::func_001C0058()
{
    if (Unknown328[0]) {
        func_001AA268();
        return;
    }
    if (Unknown430 == 2) {
        func_001CF628();
        return;
    }
    if (Unknown444) {
        func_001A9BB8(300.0f, 12);
        D_00337C58->Unknown724->func_001E9458(0xF);
        int level = D_0032B390.func_00164730(D_0032B390.func_00166580(0));
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        cScreenOverlay::Unknown04->func_0019D770(0.9f, 320.0f, 165.0f, appText(0xD25));
        cScreenOverlay::Unknown04->func_0019D770(0.9f, 320.0f, 200.0f, appText(0xD26));
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        cScreenOverlay::Unknown04->func_0019D770(1.2f, 320.0f, 230.0f, appText(level + 1));
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        cScreenOverlay::Unknown04->func_0019D770(0.9f, 320.0f, 265.0f, appText(0xD27));
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        cScreenOverlay::Unknown04->func_0019D770(1.2f, 320.0f, 295.0f, appText(level));
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        cScreenOverlay::Unknown04->func_0019D868(0.87f, 600.0f, 323.0f, appText(0x175));
        return;
    }
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    func_001A9BB8(460.0f, 12);
    D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    cScreenOverlay::Unknown08->func_0019D568(0.77f, 115.0f, 48.0f, appText(0xEA6));
    graphics->func_001E9458(0xF);
    cFE3DProgressBar bar(0, 0);
    bar.func_002B3818(0x44);
    bar.func_002B3808(0x42);
    bar.func_002B3810(0x43);
    bar.func_002B3920(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
    bar.func_002B38F8(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
    bar.func_002B38A8(tVec4F(1.0f, 1.0f, 0.0f, 0.0f));
    float height = 10.0f;
    int points = D_0032B390.func_00164368(D_0032B390.func_00166580(0));
    static int firstPoints = points;
    bar.func_002B3860(Unknown438 * 6.0f);
    bar.func_002B3820(height);
    bar.func_002B37E8(Unknown438, 1.0f);
    bar.func_002B3970(Unknown438);
    bar.func_002B3950(points);
    bar.func_002ACB70(335.0f, 244.0f, 0.0f, 1.0f);
    bar.unknownSlot11();
    D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    cScreenOverlay::Unknown04->func_0019D868(0.88f, 328.0f, 240.0f, appText(0xC7B));
    tRiderStat stats[4];
    D_0032B390.func_00164638(D_0032B390.func_00166580(0), stats);
    float y = 270.0f;
    for (int i = 0; i < 4; i++) {
        const unsigned short* title = appText(D_0033D6B0[i]);
        if (Unknown440 == i) {
            D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
            func_001C0068(0x2B, 182.0f, y - 3.0f, 0, 0.68f, 0.68f);
            func_001C0068(0x2C, 455.0f, y - 3.0f, 0, 0.68f, 0.68f);
        } else {
            D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        }
        cScreenOverlay::Unknown04->func_0019D868(0.88f, 177.0f, y - 5.0f, title);
        bar.func_002B3860(stats[i].Total * 5.0f);
        bar.func_002B3820(10.0f);
        bar.func_002B37E8(stats[i].Total, 1.0f);
        bar.func_002B3970(stats[i].Total);
        bar.func_002B3950(stats[i].Unknown04);
        bar.func_002B3960(static_cast<float>(stats[i].Unknown04) + static_cast<float>(stats[i].BoardBonus));
        bar.func_002ACB70(200.0f, y, 0.0f, 1.0f);
        char text[16];
        sprintf(text, "%d/%d", stats[i].Unknown04 + stats[i].BoardBonus, stats[i].Total);
        cScreenOverlay::Unknown04->func_0019D3F0(0.88f, 470.0f, y - 5.0f, text);
        bar.unknownSlot11();
        y += 19.0f;
    }
    char name[32];
    tAIUnknown331EA8* rider = &D_00331EA8[D_0032B390.func_00164330(D_0032B390.func_00166580(0))];
    libc__strcpy_newlib_(name, rider->Unknown04);
    D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 0.471f, 0.039f));
    cScreenOverlay::Unknown08->func_0019D6E0(1.3f, 320.0f, 113.0f, name);
    D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
    cScreenOverlay::Unknown08->func_0019D770(0.88f, 320.0f, 75.0f, appText(0xE50));
    cUnknown195FF0 help;
    help.func_00196028(cScreenOverlay::Unknown04);
    help.func_00195EE8();
    help.Unknown3C = tVec4F(1.0f, 1.0f, 1.0f, 1.0f);
    help.setUnknown6C(1);
    help.Unknown38 = Unknown70;
    help.func_001961F0(0.9f, 0.9f);
    help.func_00196070(130.0f, 165.0f, 400.0f, 100.0f);
    help.func_00196088(appText(0xC78));
    help.func_00196218(0);
    help.func_001957D8(-1, 0);
    if (points == 0) {
        const unsigned short* prompt = appText(0x113);
        bool enabled = true;
        func_001AA630(3, 600.0f, 430.0f, 0, 0.73f, &prompt, 1, 0, 0x74, 1, 0, &enabled);
    } else {
        appText(0x197);
        cUnknown195FF0 left;
        left.func_00196028(cScreenOverlay::Unknown04);
        left.func_00195EE8();
        left.Unknown3C = tVec4F(1.0f, 1.0f, 1.0f, 1.0f);
        left.Unknown38 = Unknown70;
        left.func_001961F0(0.8f, 0.8f);
        left.func_00196070(115.0f, 370.0f, 400.0f, 50.0f);
        left.func_00196088(appText(0xC79));
        help.setAlign(1); // the first text's, as in retail
        left.func_00196218(0);
        left.func_001957D8(-1, 0);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001D3AF8__25cPointDistributionOverlay);
#ifdef SKIP_ASM
void cPointDistributionOverlay::func_001D3AF8()
{
    SettingsWriteStart();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001C0050__23cSelectNextVenueOverlayi);
#ifdef SKIP_ASM
// 92.9%, see doc/problematic_functions.md
void cSelectNextVenueOverlay::func_001C0050(int arg)
{
    cBackdropOverlay::func_001C0050(arg);
    Unknown558 = 0;
    int kind = D_0032B390.Unknown3818;
    if (kind == 1) {
        Unknown43C = D_0037ED28;
        Unknown438 = D_0037ED28 + 2;
        for (int i = 0; i < D_0037ED28; i++) {
            Unknown440[i] = func_0016B9F0(i);
        }
    } else if (kind == 4 || kind == 2 || kind == 7) {
        Unknown43C = D_0037ED20;
        Unknown438 = D_0037ED20 + 2;
        for (int i = 0; i < D_0037ED20; i++) {
            Unknown440[i] = func_0016B9A0(i);
        }
    } else {
        Unknown43C = D_0037ED24;
        Unknown438 = D_0037ED24 + 2;
        for (int i = 0; i < D_0037ED24; i++) {
            Unknown440[i] = func_0016B9C8(i);
        }
    }
    if (kind == 3) {
        Unknown438++;
        Unknown43C++;
        Unknown440[D_0037ED24] = kVenuePipedream;
    }
    for (int i = 0; i < Unknown43C; i++) {
        switch (Unknown440[i]) {
        case 0:
            Unknown4EC[i] = 0x45;
            break;
        case 1:
            Unknown4EC[i] = 0x46;
            break;
        case 2:
            Unknown4EC[i] = 0x47;
            break;
        case 3:
            Unknown4EC[i] = 0x48;
            break;
        case 4:
            Unknown4EC[i] = 0x49;
            break;
        case 5:
            Unknown4EC[i] = 0x4A;
            break;
        case 6:
            Unknown4EC[i] = 0x4B;
            break;
        case 7:
            Unknown4EC[i] = 0x4C;
            break;
        case 8:
            Unknown4EC[i] = 0x4D;
            break;
        case 9:
            Unknown4EC[i] = 0x4E;
            break;
        case 10:
            Unknown4EC[i] = 0x4F;
            break;
        case 11:
            Unknown4EC[i] = 0x50;
            break;
        }
    }
    for (int i = 0; i < Unknown438; i++) {
        Unknown474[i] = D_003CE378[i];
    }
    for (int i = 0; i < Unknown43C; i++) {
        Unknown4B0[i] = D_0032B390.func_00163BB8(kind, Unknown440[i]);
    }
    Unknown564 = 640.0f;
    Unknown560 = (480.0f - Unknown438 * (Unknown04->MaxCharHeight * 0.73f)) * 0.5f;
    float width = 0.0f;
    for (int i = 0; i < Unknown43C; i++) {
        const tAIUnknownRecord* record = &D_00332F28[Unknown440[i]];
        func_0017CCB8(Unknown474[i], record->Unknown04);
        float length = static_cast<unsigned int>(func_002FD260(record->Unknown04));
        if (width < length) {
            width = length;
        }
    }
    func_0017CCB8(Unknown474[Unknown438 - 2], "");
    func_0017CC80(Unknown474[Unknown438 - 1], appText(0x18F));
    Unknown564 -= width * 0.5f;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A88F8__23cSelectNextVenueOverlay);
#ifdef SKIP_ASM
void cSelectNextVenueOverlay::func_001A88F8()
{
    int leave = 0;
    cBackdropOverlay::func_001A88F8();
    if (Unknown430 == 2) {
        update();
        if (!isManagerDone()) {
            return;
        }
        leave = isManagerSaved() != 0;
        Unknown430 = 0;
        ManagerLoseState();
    }
    if (Unknown328[0] != 0) {
        int result = func_001AAC08(-1);
        if (result == 0) {
            return;
        }
        if (result == 2) {
            Unknown430 = 0;
        } else if (result == 1 && Unknown430 == 1) {
            Unknown430 = 2;
            Unknown434 = 0x1C4;
            ManagerGainState();
            writeSetSize(0x27D4);
            writeSetFileType(1);
            ManagerStart();
        } else {
            leave = 1;
        }
    } else {
        int buttons = func_001A8688(-1);
        if (buttons & 0x20001) {
            func_001A8648();
            Unknown558--;
            if (Unknown558 < 0) {
                Unknown558 = Unknown438 - 1;
            }
            if (Unknown558 == Unknown438 - 2) {
                Unknown558 = Unknown438 - 3;
            }
        }
        if (buttons & 0x40002) {
            func_001A8648();
            Unknown558++;
            if (Unknown558 >= Unknown438) {
                Unknown558 = 0;
            }
            if (Unknown558 == Unknown438 - 2) {
                Unknown558 = Unknown438 - 1;
            }
        }
        if ((buttons & 0x800) && Unknown558 == Unknown438 - 1) {
            if (D_0032B390.func_00161928()) {
                Unknown430 = 1;
                func_001AA090(appText(0x1BC), 0, appText(0x1D6), appText(0x188), appText(0x154));
            } else {
                func_001AA090(appText(0x146), 0, appText(0x1D6), 0, appText(0x188));
            }
        } else if ((buttons & 0x800) && Unknown558 < Unknown438 - 2 && Unknown4B0[Unknown558]) {
            D_0032B390.Unknown3814 = Unknown440[Unknown558];
            D_0032B390.Unknown3260 = 4;
            D_0032B390.func_00161838();
            D_00337C58->Unknown730->Unknown38->func_001A7860(0x10, -1);
            D_00337C58->Unknown730->Unknown54 = 1;
            D_0032B390.Unknown3708 = 1;
        } else if (buttons & 0x20) {
            D_00337C58->Unknown730->Unknown38->func_001A7860(0x10, -1);
            if (Unknown55C) {
                D_00337C58->Unknown730->Unknown38->func_001A7848(1, -1);
            } else {
                D_00337C58->Unknown730->Unknown38->func_001A7848(0x11, -1);
            }
        }
    }
    if (leave) {
        D_00337C58->Unknown730->Unknown38->func_001A7860(0x10, -1);
        D_0032B390.func_00161A98();
        D_00337C58->Unknown730->Unknown1C->func_00113BB0();
        D_0032B390.Unknown3260 = 2;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001C0058__23cSelectNextVenueOverlay);
#ifdef SKIP_ASM
// 98.2%, see doc/problematic_functions.md
void cSelectNextVenueOverlay::func_001C0058()
{
    if (Unknown328[0]) {
        func_001AA268();
        return;
    }
    if (Unknown430 == 2) {
        func_001CF628();
        return;
    }
    D_00337C58->Unknown724->func_001E9458(0x10);
    func_001A9BB8(460.0f, 0xE);
    float top = static_cast<tOverlayPicture*>(func_001C0020(0x37))->Unknown08 + 10.0f;
    D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    D_00337FE8.scaleAlpha(Unknown70);
    top += 7.0f;
    Unknown08->func_0019D568(1.0f, 116.0f, top, appText(0xE4E));
    cUnknown195FF0 text;
    text.func_00196028(Unknown08);
    text.func_00195EE8();
    text.Unknown3C = tVec4F(1.0f, 0.953f, 0.729f, 0.106f);
    text.Unknown38 = Unknown70;
    text.func_001961F0(0.62f, 0.62f);
    text.func_00196070(134.0f, top + 40.0f, 390.0f, 150.0f);
    int mode = D_0032B390.Unknown3818;
    unsigned short message[200];
    if (mode == 4) {
        func_0017CE70(message, "%s %s %s", appText(0xE76), appText(0xEA9), appText(0xE77));
    } else if (mode == 5) {
        func_0017CE70(message, "%s %s %s", appText(0xE76), appText(0xEAA), appText(0xE77));
    } else if (mode == 1) {
        func_0017CE70(message, "%s %s %s", appText(0xE76), appText(0xE7B), appText(0xE77));
    } else if (mode == 2) {
        func_0017CE70(message, "%s %s %s", appText(0xE76), appText(0xEAB), appText(0xE77));
    } else if (mode == 3) {
        func_0017CE70(message, "%s %s %s", appText(0xE76), appText(0xEAC), appText(0xE77));
    } else {
        func_0017CE70(message, "%s %s %s", appText(0xE76), appText(0xEAD), appText(0xE77));
    }
    text.func_00196088(message);
    text.func_001957D8(-1, 0);
    float y = 170.0f;
    func_001AA630(4, 320.0f, y, 0, 0.92f, const_cast<const unsigned short**>(Unknown474), Unknown438, Unknown558, 0x74, 1, 1, Unknown4B0);
    if (Unknown558 < Unknown43C && Unknown4B0[Unknown558]) {
        func_001C0068(Unknown4EC[Unknown558], 116.0f, y, 0, 1.0f, 1.0f);
    }
    const unsigned short* prompt = appText(0x1D7);
    bool enabled = true;
    func_001AA630(2, 600.0f - Unknown04->textExtent(appText(0x1D7), 0, 0.73f), 430.0f, 0, 0.73f, &prompt, 1, -1, 0x73,
                  1, 0, &enabled);
    if (mode == 4 || mode == 5) {
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        Unknown04->func_0019D568(0.9f, 450.0f, 148.0f, appText(0x156));
        for (int i = 0; i < Unknown43C; i++) {
            unsigned short medal[16];
            switch (D_0032B390.func_00163E28(D_0032B390.Unknown3818, Unknown440[i])) {
            case 0:
                func_0017CC80(medal, appText(0x12F));
                break;
            case 1:
                func_0017CC80(medal, appText(0x135));
                break;
            case 2:
                func_0017CC80(medal, appText(0x12C));
                break;
            default:
                func_0017CC80(medal, appText(0x132));
                break;
            }
            D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
            if (!Unknown4B0[i]) {
                D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.4f, 0.4f, 0.4f));
            }
            Unknown04->func_0019D568(0.92f, 450.0f, (Unknown04->MaxCharHeight * 0.92f + 4.0f) * i + 170.0f, medal);
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001D3AF8__23cSelectNextVenueOverlay);
#ifdef SKIP_ASM
void cSelectNextVenueOverlay::func_001D3AF8()
{
    SettingsWriteStart();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001C0050__23cSelectNextEventOverlayi);
#ifdef SKIP_ASM
void cSelectNextEventOverlay::func_001C0050(int arg)
{
    cBackdropOverlay::func_001C0050(arg);
    Unknown438[0] = appText(0x19B);
    Unknown438[1] = appText(0x1C9);
    Unknown438[2] = appText(0xC7A);
    Unknown438[3] = appText(0x1C8);
    Unknown438[4] = appText(0x18F);
    int mode = D_0032B390.Roster.Unknown320;
    Unknown44C[0] = 1;
    Unknown44C[1] = 1;
    Unknown44C[2] = 1;
    Unknown44C[3] = 1;
    Unknown44C[4] = 1;
    if (mode == 4 || mode == 5) {
        Unknown44C[2] = 0;
    }
    if (mode == 7) {
        Unknown460 = 2;
    } else if (mode == 3 || mode == 5) {
        Unknown460 = 1;
    } else {
        Unknown460 = 0;
    }
    Unknown470 = 1.0f;
    Unknown46C = 320.0f;
    Unknown468 = (480.0f - (Unknown04->MaxCharHeight + 4.0f) * 5.0f) * 0.5f;
    float width = 0.0f;
    for (int i = 0; i < 5; i++) {
        float textWidth = Unknown04->textExtent(Unknown438[i], 0, Unknown470);
        if (width < textWidth) {
            width = textWidth;
        }
    }
    Unknown46C -= width * 0.5f;
    D_0032B390.func_00163F10("");
    D_0032B390.Unknown0004 = 0;
}
#endif

INCLUDE_RODATA("ui/overlayman", D_0038E5F0);

INCLUDE_ASM("ui/overlayman", func_001A88F8__23cSelectNextEventOverlay);
#ifdef SKIP_ASM
void cSelectNextEventOverlay::func_001A88F8()
{
    int leave = 0;
    cBackdropOverlay::func_001A88F8();
    if (Unknown430 == 2) {
        update();
        if (!isManagerDone()) {
            return;
        }
        leave = isManagerSaved() != 0;
        Unknown430 = 0;
        ManagerLoseState();
    }
    if (Unknown328[0] != 0) {
        int result = func_001AAC08(-1);
        if (result == 0) {
            return;
        }
        if (result == 2) {
            Unknown430 = 0;
        } else if (result == 1 && Unknown430 == 1) {
            Unknown430 = 2;
            Unknown434 = 0x1C4;
            ManagerGainState();
            writeSetSize(0x27D4);
            writeSetFileType(1);
            ManagerStart();
        } else {
            leave = 1;
        }
    } else {
        int buttons = func_001A8688(-1);
        if (buttons) {
            if (buttons & 0x20001) {
                func_001A8648();
                Unknown460--;
                if (Unknown460 < 0) {
                    Unknown460 = 4;
                }
            } else if (buttons & 0x40002) {
                func_001A8648();
                Unknown460++;
                if (Unknown460 >= 5) {
                    Unknown460 = 0;
                }
            } else if (buttons & 0x800) {
                switch (Unknown460) {
                case 0:
                    func_001A8668();
                    if (D_0032B390.getRoster()->Unknown320 == 4 || D_0032B390.getRoster()->Unknown320 == 5) {
                        D_0032B390.Unknown3818 = kGameMode4;
                        D_0032B390.Unknown381C = D_0032B390.Options.Unknown16B0;
                    } else {
                        D_0032B390.Unknown3818 = kGameMode2;
                        D_0032B390.Unknown381C = D_0032B390.Options.Unknown16B0;
                    }
                    leave = 1;
                    break;
                case 1:
                    func_001A8668();
                    if (D_0032B390.getRoster()->Unknown320 == 4 || D_0032B390.getRoster()->Unknown320 == 5) {
                        D_0032B390.Unknown3818 = kGameMode5;
                        D_0032B390.Unknown381C = D_0032B390.func_00164288();
                    } else {
                        D_0032B390.Unknown3818 = kGameMode3;
                        D_0032B390.Unknown381C = D_0032B390.func_00164288();
                    }
                    leave = 1;
                    break;
                case 2:
                    if (Unknown44C[2]) {
                        func_001A8668();
                        leave = 1;
                        D_0032B390.Unknown3818 = kGameMode7;
                        D_0032B390.Unknown381C = D_0032B390.func_00164288();
                    }
                    break;
                case 3:
                    func_001A8668();
                    func_001AA090(appText(0x169), 0, appText(0x1D6), 0, appText(0x188));
                    break;
                case 4:
                    func_001A8668();
                    if (D_0032B390.func_00161928()) {
                        Unknown430 = 1;
                        func_001AA090(appText(0x1BC), 0, appText(0x1D6), appText(0x188), appText(0x154));
                    } else {
                        func_001AA090(appText(0x146), 0, appText(0x1D6), 0, appText(0x188));
                    }
                    break;
                }
            } else if (buttons & 0x20) {
                if (Unknown464) {
                    func_001A8658();
                    D_00337C58->Unknown730->Unknown38->func_001A7860(0x11, -1);
                    D_00337C58->Unknown730->Unknown38->func_001A7848(1, -1);
                }
            }
        }
    }
    if (leave) {
        D_00337C58->Unknown730->Unknown38->func_001A7860(0x11, -1);
        if (Unknown460 == 3) {
            D_0032B390.func_00161A98();
            D_00337C58->Unknown730->Unknown1C->func_00113BB0();
            D_0032B390.Unknown3260 = 0x10;
        } else if (Unknown460 == 4) {
            D_0032B390.func_00161A98();
            D_00337C58->Unknown730->Unknown1C->func_00113BB0();
            D_0032B390.Unknown3260 = 2;
        } else {
            D_00337C58->Unknown730->Unknown38->func_001A7848(0x10, -1);
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001C0058__23cSelectNextEventOverlay);
#ifdef SKIP_ASM
void cSelectNextEventOverlay::func_001C0058()
{
    if (Unknown328[0]) {
        func_001AA268();
        return;
    }
    if (Unknown430 == 2) {
        func_001CF628();
        return;
    }
    D_00337C58->Unknown724->func_001E9458(0x10);
    func_001A9BB8(300.0f, 0xE);
    float top = static_cast<tOverlayPicture*>(func_001C0020(0x37))->Unknown08 + 90.0f;
    D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    D_00337FE8.scaleAlpha(Unknown70);
    top += 7.0f;
    Unknown08->func_0019D568(1.0f, 116.0f, top, appText(0xE49));
    cUnknown195FF0 text;
    text.func_00196028(Unknown08);
    text.func_00195EE8();
    text.Unknown3C = tVec4F(1.0f, 0.953f, 0.729f, 0.106f);
    text.Unknown38 = Unknown70;
    text.func_001961F0(0.62f, 0.62f);
    text.func_00196070(134.0f, top + 32.0f, 390.0f, 150.0f);
    unsigned short message[200];
    int mode = D_0032B390.Roster.Unknown320;
    if (mode == 4 || mode == 5) {
        func_0017CE70(message, "%s %s %s", appText(0xE76), appText(0xE79), appText(0xE78));
    } else if (mode == 1) {
        func_0017CE70(message, "%s %s %s", appText(0xE76), appText(0xE7B), appText(0xE78));
    } else {
        func_0017CE70(message, "%s %s %s", appText(0xE76), appText(0xE7A), appText(0xE78));
    }
    text.func_00196088(message);
    text.func_001957D8(-1, 0);
    const unsigned short* prompt = appText(0x1D7);
    bool enabled = true;
    float x = 600.0f - Unknown04->textExtent(appText(0x1D7), 0, 0.73f);
    if (Unknown464) {
        func_001AA630(2, x, 350.0f, 0, 0.73f, &prompt, 1, -1, 0x73, 1, 0, &enabled);
    }
    func_001AA630(4, 320.0f, 240.0f, 0, 0.92f, Unknown438, 5, Unknown460, 0x74, 1, 1, Unknown44C);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001D3AF8__23cSelectNextEventOverlay);
#ifdef SKIP_ASM
void cSelectNextEventOverlay::func_001D3AF8()
{
    SettingsWriteStart();
}
#endif

INCLUDE_ASM("ui/overlayman", __16cHelpRaceOverlayi);
#ifdef SKIP_ASM
cHelpRaceOverlay::cHelpRaceOverlay()
{
}
#endif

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

void cHelpRaceOverlay::func_001C0048(int arg)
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
    float saved = cBackdropOverlay::Unknown50;
    cBackdropOverlay::Unknown50 = 0.8f;
    func_001A9BB8(420.0f, 0xE);
    cBackdropOverlay::Unknown50 = saved;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001C0058__16cHelpRaceOverlay);
#ifdef SKIP_ASM
void cHelpRaceOverlay::func_001C0058()
{
    float left = 160.0f;
    func_001C0020(0x37);
    D_00337C58->Unknown724->func_001E9458(0x11);
    if (D_00337C58->Unknown58 == kLanguageGerman) {
        left = 115.0f;
    } else if (D_00337C58->Unknown58 == kLanguageFrench) {
        left = 115.0f;
    }
    D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
    D_00337FE8.Colour.A = Unknown70;
    cScreenOverlay::Unknown08->func_0019D770(0.91f, 320.0f, 105.0f, appText(0xEBD));
    D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    D_00337FE8.Colour.A = Unknown70;
    cScreenOverlay::Unknown04->func_0019D568(0.9f, left, 170.0f, appText(0xDED));
    cScreenOverlay::Unknown04->func_0019D568(0.9f, left, 220.0f, appText(0xDEE));
    cScreenOverlay::Unknown04->func_0019D568(0.9f, left, 270.0f, appText(0xDEF));
    float width = cScreenOverlay::Unknown04->textExtent(appText(0xDEF), 0, 0.9f);
    cScreenOverlay::Unknown04->func_0019D568(0.9f, left + width + 44.0f, 270.0f, appText(0xDF0));
    cScreenOverlay::Unknown04->func_0019D568(0.9f, left, 320.0f, appText(0xDF1));
    float lastWidth = cScreenOverlay::Unknown04->textExtent(appText(0xDF1), 0, 0.9f);
    D_00337C58->Unknown724->SetTexture(-1, 0);
    D_00337FE8.func_0019B108(left - 18.0f, 175.0f, 7.0f, 7.0f);
    D_00337FE8.func_0019B108(left - 18.0f, 225.0f, 7.0f, 7.0f);
    D_00337FE8.func_0019B108(left - 18.0f, 275.0f, 7.0f, 7.0f);
    D_00337FE8.func_0019B108(left - 18.0f, 325.0f, 7.0f, 7.0f);
    float bottom = (Unknown2C + 480.0f) * 0.5f - 40.0f;
    const unsigned short* prompt = appText(0x155);
    bool enabled = true;
    func_001AA630(3, 600.0f, bottom, 0, 0.73f, &prompt, 1, 0, 0x74, 1, 1, &enabled);
    D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    D_00337FE8.Colour.A = Unknown70;
    func_001C0068(0x71, left + 8.0f + width, 262.0f, 0, 1.0f, 1.0f);
    func_001C0068(0x75, left + 10.0f + lastWidth, 320.0f, 0, 1.0f, 1.0f);
}
#endif

INCLUDE_ASM("ui/overlayman", _GLOBAL_$I$_$_14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", func_001BDA18__14cUnknown337FE8RC5tARGB);
#ifdef SKIP_ASM
void cUnknown337FE8::func_001BDA18(const tARGB& colour)
{
    func_0014F5F0(colour.A, colour.R, colour.G, colour.B);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001BDA30__23cSelectNextEventOverlayb);

INCLUDE_ASM("ui/overlayman", func_001C01B8__23cSelectNextEventOverlay);

INCLUDE_ASM("ui/overlayman", _$_23cSelectNextEventOverlay);

INCLUDE_ASM("ui/overlayman", __23cSelectNextEventOverlayi);

INCLUDE_RODATA("ui/overlayman", D_0038E618);

INCLUDE_RODATA("ui/overlayman", _vt$23cSelectNextEventOverlay);

INCLUDE_RODATA("ui/overlayman", D_0038E878);

INCLUDE_RODATA("ui/overlayman", D_0038E910);

INCLUDE_RODATA("ui/overlayman", D_0038EAD8);

INCLUDE_RODATA("ui/overlayman", _vt$25cPointDistributionOverlay);

INCLUDE_RODATA("ui/overlayman", _vt$24cLessonControllerOverlay);

INCLUDE_RODATA("ui/overlayman", _vt$14cLessonOverlay);

INCLUDE_RODATA("ui/overlayman", _vt$17cBlackFadeOverlay);

INCLUDE_RODATA("ui/overlayman", _vt$20cPopAsyncLoadOverlay);

INCLUDE_RODATA("ui/overlayman", _vt$17cPopFinishOverlay);

INCLUDE_RODATA("ui/overlayman", _vt$17cCountdownOverlay);

INCLUDE_RODATA("ui/overlayman", _vt$17cPauseMenuOverlay$16cBackdropOverlay);

INCLUDE_RODATA("ui/overlayman", _vt$17cPauseMenuOverlay);

INCLUDE_RODATA("ui/overlayman", D_0038F328);

INCLUDE_RODATA("ui/overlayman", D_0038F3C0);

INCLUDE_RODATA("ui/overlayman", D_0038F458);

INCLUDE_RODATA("ui/overlayman", D_0038F4F0);

INCLUDE_RODATA("ui/overlayman", D_0038F588);

INCLUDE_RODATA("ui/overlayman", D_0038F620);

INCLUDE_RODATA("ui/overlayman", D_0038F7E8);

INCLUDE_RODATA("ui/overlayman", D_0038F880);

INCLUDE_RODATA("ui/overlayman", _vt$12cSaveOverlay$16cBackdropOverlay);

INCLUDE_RODATA("ui/overlayman", _vt$12cSaveOverlay);

INCLUDE_RODATA("ui/overlayman", _vt$16cBackdropOverlay);

INCLUDE_RODATA("ui/overlayman", _vt$14cScreenOverlay);

INCLUDE_RODATA("ui/overlayman", _vt$11cOverlayMan);

INCLUDE_RODATA("ui/overlayman", D_00390038);

INCLUDE_ASM("ui/overlayman", __tf23cSelectNextEventOverlay);

INCLUDE_ASM("ui/overlayman", func_001BDD88__23cSelectNextVenueOverlayb);

INCLUDE_ASM("ui/overlayman", func_001C01B0__23cSelectNextVenueOverlay);

INCLUDE_ASM("ui/overlayman", _$_23cSelectNextVenueOverlay);

INCLUDE_ASM("ui/overlayman", __23cSelectNextVenueOverlayi);

INCLUDE_RODATA("ui/overlayman", D_00390378);

INCLUDE_ASM("ui/overlayman", __tf23cSelectNextVenueOverlay);

INCLUDE_ASM("ui/overlayman", func_001C01C0__25cPointDistributionOverlay);

INCLUDE_ASM("ui/overlayman", _$_25cPointDistributionOverlay);

INCLUDE_ASM("ui/overlayman", __25cPointDistributionOverlayi);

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

INCLUDE_ASM("ui/overlayman", func_001C01D8__17cPauseMenuOverlay);

INCLUDE_ASM("ui/overlayman", _$_17cPauseMenuOverlay);

INCLUDE_ASM("ui/overlayman", __tf17cPauseMenuOverlay);

INCLUDE_ASM("ui/overlayman", _$_16cUnlockedOverlay);

INCLUDE_ASM("ui/overlayman", __tf16cUnlockedOverlay);

INCLUDE_ASM("ui/overlayman", func_001C01A0__16cHelpRaceOverlay);

INCLUDE_ASM("ui/overlayman", _$_16cHelpRaceOverlay);

INCLUDE_RODATA("ui/overlayman", D_00390488);

INCLUDE_ASM("ui/overlayman", __tf16cHelpRaceOverlay);

INCLUDE_ASM("ui/overlayman", func_001C01A8__16cNextRaceOverlay);

INCLUDE_ASM("ui/overlayman", _$_16cNextRaceOverlay);

INCLUDE_ASM("ui/overlayman", __tf16cNextRaceOverlay);

INCLUDE_ASM("ui/overlayman", _$_21cHiScoreRecordOverlay);

INCLUDE_ASM("ui/overlayman", __tf21cHiScoreRecordOverlay);

INCLUDE_ASM("ui/overlayman", _$_20cViewHiScoresOverlay);

INCLUDE_ASM("ui/overlayman", __tf20cViewHiScoresOverlay);

INCLUDE_ASM("ui/overlayman", func_001D3AE0__19cRaceResultsOverlay);

INCLUDE_ASM("ui/overlayman", callbackWriteEnd__19cRaceResultsOverlay);

INCLUDE_ASM("ui/overlayman", callbackWriteUpdate__19cRaceResultsOverlayi);

INCLUDE_ASM("ui/overlayman", func_001D3AF8__19cRaceResultsOverlay);

INCLUDE_ASM("ui/overlayman", func_001C01D0__19cRaceResultsOverlay);

INCLUDE_ASM("ui/overlayman", _$_19cRaceResultsOverlay);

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

INCLUDE_ASM("ui/overlayman", func_001BFB50__15cResultsOverlayi13tResultsAlign);

INCLUDE_ASM("ui/overlayman", func_001BFB68__C15cResultsOverlayi);

INCLUDE_ASM("ui/overlayman", func_001BFB80__15cResultsOverlayif);

INCLUDE_ASM("ui/overlayman", func_001BFBB0__C15cResultsOverlayi);

INCLUDE_ASM("ui/overlayman", func_001BFBE0__15cResultsOverlayif);

INCLUDE_ASM("ui/overlayman", func_001BFBF8__C15cResultsOverlayi);

INCLUDE_ASM("ui/overlayman", func_001BFC10__15cResultsOverlayif);

INCLUDE_ASM("ui/overlayman", func_001BFC40__C15cResultsOverlayi);

INCLUDE_ASM("ui/overlayman", _$_15cResultsOverlay);

INCLUDE_RODATA("ui/overlayman", D_00390508);

INCLUDE_ASM("ui/overlayman", __tf15cResultsOverlay);

INCLUDE_ASM("ui/overlayman", func_001D3B00__12cSaveOverlay);

INCLUDE_ASM("ui/overlayman", func_001BFDE8__12cSaveOverlay);

INCLUDE_ASM("ui/overlayman", func_001BFDF8__12cSaveOverlayi);

INCLUDE_ASM("ui/overlayman", _$_12cSaveOverlay);
// Defined inline in saveoverlay.h.

INCLUDE_RODATA("ui/overlayman", D_00390530);

INCLUDE_ASM("ui/overlayman", __tf12cSaveOverlay);

INCLUDE_ASM("ui/overlayman", func_001BFF68__C16cBackdropOverlay);

INCLUDE_ASM("ui/overlayman", _$_16cBackdropOverlay);

INCLUDE_RODATA("ui/overlayman", D_00390548);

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

INCLUDE_ASM("ui/overlayman", func_001C0128__14cScreenOverlaybb);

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

INCLUDE_ASM("ui/overlayman", __tf14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", func_001C0250__11cOverlayMani);
#ifdef SKIP_ASM
void cOverlayMan::func_001C0250(int value)
{
    Unknown0C = value;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001C0258__11cOverlayMan);
#ifdef SKIP_ASM
int cOverlayMan::func_001C0258()
{
    return Unknown0C;
}
#endif

INCLUDE_ASM("ui/overlayman", __tf11cOverlayMan);

INCLUDE_ASM("ui/overlayman", func_001C02B0__FPvffiff);
#ifdef SKIP_ASM
// The same code as func_00155040.
void func_001C02B0(void* record, float a, float b, int arg, float c, float d)
{
    tOverlayRecord* entry = static_cast<tOverlayRecord*>(record);
    func_001FC178(record, a, b, entry->ScaleX * c, entry->ScaleY * d, arg);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001C02C8__FPvi);
#ifdef SKIP_ASM
// The deleting destructor of an object that has nothing else to destroy.
void func_001C02C8(void* object, int flags)
{
    if (flags & 1) {
        operator delete(object);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001C02E8__FPv);
#ifdef SKIP_ASM
// The same code as operator delete, once more.
void func_001C02E8(void* block)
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

INCLUDE_ASM("ui/overlayman", func_001C0328__14cUnknown337FE8ffff);
#ifdef SKIP_ASM
void cUnknown337FE8::func_001C0328(float a, float r, float g, float b)
{
    Colour.A = a;
    Colour.R = r;
    Colour.G = g;
    Colour.B = b;
}
#endif

// The x of the marker of each place.
extern const float D_00390810[6] = {
    20.0f, 305.0f, 0.0f, 0.0f, 0.0f, 0.0f,
};

// The picture of each medal.
extern const int D_00390828[3] = {
    0x29, 0x28, 0x27,
};

// Text ids.
extern const int D_00390838[3] = {
    0x1D2, 0x1D3, 0x1D1,
};

// The pictures of the medals.
extern const int D_00390848[3] = {
    0x29, 0x28, 0x27,
};

INCLUDE_RODATA("ui/overlayman", D_00390858);

