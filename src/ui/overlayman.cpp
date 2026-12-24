// Descriptive file name (the real one isn't known).
#include "common.h"
#include <stdio.h>
#include <string.h>
// In the order of the type names at the end of retail's .rodata, which is the reverse of the classes' declarations:
// the application, the memory card, the overlays, the riders, the camera, the sound, the lessons and the front end.
#include "bx/appman.h"
#include "object/objunknown346488.h"
#include "main/memcard.h"
#include "ui/overlayman.h"
#include "ui/backdropoverlay.h"
#include "ui/saveoverlay.h"
#include "ui/resultsoverlay.h"
#include "ui/pausemenuoverlay.h"
#include "ui/hudoverlay.h"
#include "ui/popoverlays.h"
#include "ai/ai.h"
#include "ai/player.h"
#include "camera/bxcamera.h"
#include "sound/bxaudio.h"
#include "main/lessonman.h"
#include "main/loadmodules.h"
#include "ui/replayoverlay.h"
#include "fe/fe3dwidgets.h"
#include "fe/fe3dsound.h"
#include "fe/fe3dtextentry.h"
#include "_Unknown/tu_001F8C98.h"
#include "ui/overlayman_callees.h"
#include "math/eamath.h"
#include "render/font.h"
#include "util/menu.h"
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

tARGB D_003381E8(1.0f, 0.0f, 0.0f, 1.0f);
tARGB D_003381F8(1.0f, 1.0f, 0.0f, 0.0f);
float gSelectedTextScale = 1.0f;
float gSelectedTextScaleStep = 0.004f;
float D_00338210 = 0.0f; // nothing reads it
float D_00338214 = 0.0f;
float kNameEntryCellWidth = 23.0f;
float kNameEntryCellHeight = 22.0f;
float D_00338220 = 35.0f;
float kNameEntryTop = 316.0f;
// Descriptive name: The x of the name entry's first column.
static float gNameEntryLeft = D_00338220 + 131.0f; // the x of the first column
#endif

INCLUDE_ASM("ui/overlayman", formatRaceTime__FiPUs);
#ifdef SKIP_ASM
// Writes a time in hundredths of a second as text: a fixed text for 50000, another for a negative time.
void formatRaceTime(int time, unsigned short* out)
{
    if (time == 50000) {
        formatText(out, LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0x15D));
    } else if (time < 0) {
        formatText(out, LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0x18C));
    } else if (time > 359999) {
        widenText(out, "59:59.99");
    } else {
        int seconds = time / 100;
        time %= 100;
        int minutes = seconds / 60;
        seconds -= minutes * 60;
        usprintf(out, "%d:%02d.%02d", minutes, seconds, time);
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
        widenText(out, "59:59.99");
    } else if (time >= 0) {
        int seconds = time / 100;
        time %= 100;
        int minutes = seconds / 60;
        seconds -= minutes * 60;
        usprintf(out, "%d:%02d.%02d", minutes, seconds, time);
    } else {
        time = -time;
        int seconds = time / 100;
        time %= 100;
        int minutes = seconds / 60;
        seconds -= minutes * 60;
        usprintf(out, "-%d:%02d.%02d", minutes, seconds, time);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A6D38__FPCcffffRC5tARGBi);
#ifdef SKIP_ASM
// Draws a text in lines of at most width, broken at the spaces and centred on x. Flag 1: a text that fits in one
// line is centred too; flag 2: y is the bottom of the text.
void func_001A6D38(const char* text, float x, float y, float width, float scale, const tARGB& colour, int flags)
{
    cFont* font = cAppMan::TheAppMan->Unknown60;
    D_00337FE8.setColour(colour);
    float textWidth = font->textExtent(text, 0, scale);
    if (textWidth <= width) {
        if (flags & 1) {
            x -= textWidth * 0.5f;
        }
        font->textShadowed(scale, x, y, text);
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
        font->textShadowed(scale, x - lineWidth * 0.5f, y, line);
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
    cAppMan::TheAppMan->Unknown728->func_001F4440();
    if (D_0032B390.Roster.Unknown320 == 6) {
        cAppMan::TheAppMan->Unknown728->func_001F99F8(0x2CA, 0);
    } else {
        cAppMan::TheAppMan->Unknown728->func_001F99F8(0x2CB, 0);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", _$_11cOverlayMan);
#ifdef SKIP_ASM
cOverlayMan::~cOverlayMan()
{
    for (int i = 0; i < 19; i++) {
        if (Items[i]) {
            Items[i]->hide(-1);
            delete Items[i];
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", hideAll__11cOverlayMan);
#ifdef SKIP_ASM
void cOverlayMan::hideAll()
{
    for (int i = 0; i < 19; i++) {
        Items[i]->hide(-1);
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

INCLUDE_ASM("ui/overlayman", showOverlay__11cOverlayManii);
#ifdef SKIP_ASM
void cOverlayMan::showOverlay(int index, int arg)
{
    Items[index]->show(arg);
}
#endif

INCLUDE_ASM("ui/overlayman", hideOverlay__11cOverlayManii);
#ifdef SKIP_ASM
void cOverlayMan::hideOverlay(int index, int arg)
{
    Items[index]->hide(arg);
}
#endif

INCLUDE_ASM("ui/overlayman", setPad__11cOverlayMani);
#ifdef SKIP_ASM
void cOverlayMan::setPad(int pad)
{
    cPadDevice* device = cAppMan::TheAppMan->Pads->GetPad(pad);
    Unknown0C = pad;
    gOverlayInputPad = device;
}
#endif

INCLUDE_ASM("ui/overlayman", render__11cOverlayMan);
#ifdef SKIP_ASM
// Draws the overlays, each in two passes.
void cOverlayMan::render()
{
    cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
    int layer = graphics->GetDrawLayer();
    graphics->PushViewport();
    graphics->SetViewportOrthographic(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1000.0f);
    graphics->IdentityView();
    graphics->SetBlendMode(0);
    D_00337FE8.Unknown10 = 0.15f;
    graphics->SetDepthMask(1);
    graphics->SetPixelTest(2, 2, 0.08f);
    for (int i = 0; i < 19; i++) {
        graphics->SetDrawLayer(4);
        Items[i]->func_001A7F40();
    }
    for (int i = 0; i < 19; i++) {
        graphics->SetDrawLayer(9);
        Items[i]->func_001A8110();
    }
    graphics->PopViewport();
    graphics->SetPixelTest(1, 2, 0.08f);
    graphics->SetDepthMask(0);
    graphics->SetDrawLayer(layer);
}
#endif

INCLUDE_ASM("ui/overlayman", update__11cOverlayMan);
#ifdef SKIP_ASM
void cOverlayMan::update()
{
    for (int i = 0; i < 19; i++) {
        if (Items[i]->Flags) {
            Items[i]->updateOverlay();
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A7B30__11cOverlayMan);
#ifdef SKIP_ASM
void cOverlayMan::func_001A7B30()
{
    for (int i = 0; i < 19; i++) {
        Items[i]->saveFlags();
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A7B88__11cOverlayMan);
#ifdef SKIP_ASM
void cOverlayMan::func_001A7B88()
{
    for (int i = 0; i < 19; i++) {
        Items[i]->restoreFlags();
    }
}
#endif

INCLUDE_ASM("ui/overlayman", getReplayOverlay__11cOverlayMan);
#ifdef SKIP_ASM
cReplayOverlay* cOverlayMan::getReplayOverlay()
{
    return Items[9]->getReplayOverlay();
}
#endif

INCLUDE_ASM("ui/overlayman", getPopFinishOverlay__11cOverlayMan);
#ifdef SKIP_ASM
cPopFinishOverlay* cOverlayMan::getPopFinishOverlay()
{
    return Items[7]->getPopFinishOverlay();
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

INCLUDE_ASM("ui/overlayman", getPauseMenuOverlay__11cOverlayMan);
#ifdef SKIP_ASM
cPauseMenuOverlay* cOverlayMan::getPauseMenuOverlay()
{
    return Items[6]->getPauseMenuOverlay();
}
#endif

INCLUDE_ASM("ui/overlayman", getRaceResultsOverlay__11cOverlayMan);
#ifdef SKIP_ASM
cRaceResultsOverlay* cOverlayMan::getRaceResultsOverlay()
{
    return Items[1]->getRaceResultsOverlay();
}
#endif

INCLUDE_ASM("ui/overlayman", getPointDistributionOverlay__11cOverlayMan);
#ifdef SKIP_ASM
cPointDistributionOverlay* cOverlayMan::getPointDistributionOverlay()
{
    return Items[15]->getPointDistributionOverlay();
}
#endif

INCLUDE_ASM("ui/overlayman", getSelectNextEventOverlay__11cOverlayMan);
#ifdef SKIP_ASM
cSelectNextEventOverlay* cOverlayMan::getSelectNextEventOverlay()
{
    return Items[17]->getSelectNextEventOverlay();
}
#endif

INCLUDE_ASM("ui/overlayman", getNextRaceOverlay__11cOverlayMan);
#ifdef SKIP_ASM
cNextRaceOverlay* cOverlayMan::getNextRaceOverlay()
{
    return Items[3]->getNextRaceOverlay();
}
#endif

INCLUDE_ASM("ui/overlayman", getSelectNextVenueOverlay__11cOverlayMan);
#ifdef SKIP_ASM
cSelectNextVenueOverlay* cOverlayMan::getSelectNextVenueOverlay()
{
    return Items[16]->getSelectNextVenueOverlay();
}
#endif

INCLUDE_ASM("ui/overlayman", __14cScreenOverlay);
#ifdef SKIP_ASM
cScreenOverlay::cScreenOverlay()
{
    Unknown04 = cAppMan::TheAppMan->Unknown60;
    Unknown00 = cAppMan::TheAppMan->Unknown728;
    Unknown08 = cAppMan::TheAppMan->Unknown5C;
    Flags = 0;
    Unknown18 = 0;
}
#endif

INCLUDE_ASM("ui/overlayman", show__14cScreenOverlayi);
#ifdef SKIP_ASM
void cScreenOverlay::show(int arg)
{
    unsigned int bit = arg < 0 ? 0xFFFFFFFF : 1 << arg;

    if (func_001C0040()) {
        if (!(bit & Flags)) {
            onShow(arg);
        }
    } else if (Flags == 0) {
        onShow(arg);
    }
    Flags |= bit;
    Unknown18 = 1;
}
#endif

INCLUDE_ASM("ui/overlayman", hide__14cScreenOverlayi);
#ifdef SKIP_ASM
void cScreenOverlay::hide(int arg)
{
    unsigned int bit = arg < 0 ? 0xFFFFFFFF : 1 << arg;

    if (func_001C0040()) {
        if (bit & Flags) {
            onHide(arg);
        }
        Flags &= ~bit;
    } else if (Flags != 0) {
        Flags &= ~bit;
        if (Flags == 0) {
            onHide(arg);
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
        cGame* game = cAppMan::TheAppMan->Unknown730;
        int view = game->CurrentView;
        if (Flags == 0xFFFFFFFF) {
            if (view == game->Unknown298 - 1) {
                cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
                graphics->PushViewport();
                graphics->SetViewportWindow(0.0f, 0.0f, graphics->GetScreenWidth(), graphics->GetScreenHeight());
                graphics->SetViewportOrthographic(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1000.0f);
                renderBack();
                graphics->PopViewport();
            }
        } else if ((Flags >> view) & 1) {
            renderBack();
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A8110__14cScreenOverlay);
#ifdef SKIP_ASM
void cScreenOverlay::func_001A8110()
{
    if (Flags != 0) {
        cGame* game = cAppMan::TheAppMan->Unknown730;
        int view = game->CurrentView;
        if (Flags == 0xFFFFFFFF) {
            if (view == game->Unknown298 - 1) {
                cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
                graphics->PushViewport();
                graphics->SetViewportWindow(0.0f, 0.0f, graphics->GetScreenWidth(), graphics->GetScreenHeight());
                graphics->SetViewportOrthographic(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1000.0f);
                renderFront();
                graphics->PopViewport();
            }
        } else if ((Flags >> view) & 1) {
            renderFront();
        }
    }
}
#endif

void func_001A82E0()
{
}

INCLUDE_ASM("ui/overlayman", drawNumber__FP14cScreenOverlayiiffff);
#ifdef SKIP_ASM
// Draws a number and returns its width. Flags: 8 right-aligned, 4 above y, 0x20 centred on x, 0x40 centred on y;
// 0x80 draws the digits one by one in cells of the same width, each falling from its own height (drop 0: in place).
float drawNumber(cScreenOverlay* overlay, int value, int flags, float x, float y, float scale, float drop)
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
            overlay->Unknown08->textShadowed(scale, x + (digitWidth - textWidth) * 0.5f, top, text);
            x += digitWidth;
        }
    } else {
        sprintf(text, "%d", value);
        overlay->Unknown08->textShadowed(scale, x, y, text);
    }
    return width;
}
#endif

INCLUDE_ASM("ui/overlayman", playSelectSound__14cScreenOverlay);
#ifdef SKIP_ASM
void cScreenOverlay::playSelectSound()
{
    gpBXAudio->PlayMenuSelect();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A8638__14cScreenOverlay);
#ifdef SKIP_ASM
void cScreenOverlay::func_001A8638()
{
    gpBXAudio->func_00213B38();
}
#endif

INCLUDE_ASM("ui/overlayman", playMoveSound__14cScreenOverlay);
#ifdef SKIP_ASM
void cScreenOverlay::playMoveSound()
{
    gpBXAudio->PlayMenuMove();
}
#endif

INCLUDE_ASM("ui/overlayman", playBackSound__14cScreenOverlay);
#ifdef SKIP_ASM
void cScreenOverlay::playBackSound()
{
    gpBXAudio->PlayMenuBack();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A8668__14cScreenOverlay);
#ifdef SKIP_ASM
void cScreenOverlay::func_001A8668()
{
    gpBXAudio->PlayMenuSelect();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A8678__14cScreenOverlay);
#ifdef SKIP_ASM
void cScreenOverlay::func_001A8678()
{
    gpBXAudio->func_002141D0();
}
#endif

INCLUDE_ASM("ui/overlayman", getPressed__14cScreenOverlayi);
#ifdef SKIP_ASM
// Reads the buttons newly pressed on a pad (the first one with a player when pad is negative).
int cScreenOverlay::getPressed(int pad)
{
    if (pad < 0) {
        int i = 0;
        if (cAppMan::TheAppMan->Pads->NumPads > 0) {
            do {
                if (cAppMan::TheAppMan->Unknown730->Unknown1C->isPadInUse(i) && cAppMan::TheAppMan->Pads->getKey(i)) {
                    pad = i;
                    break;
                }
                i++;
            } while (i < cAppMan::TheAppMan->Pads->NumPads);
        }
        if (pad < 0) {
            return 0;
        }
    }
    cPadDevice* device = cAppMan::TheAppMan->Pads->GetPad(pad);
    int pressed = device->Unknown10 & ~device->Unknown0C;
    if (pressed) {
        Unknown1C = 0;
        Unknown20 = 0;
    }
    device->Unknown0C |= device->Unknown10 & pressed;
    gOverlayInputPad = device;
    return pressed;
}
#endif

INCLUDE_ASM("ui/overlayman", getPressedRepeat__14cScreenOverlayi);
#ifdef SKIP_ASM
// Reads the buttons held on a pad, repeating them after a delay. When pad is negative it is the first one with a player
// who holds what was held last, or else the last one with a player who holds anything.
int cScreenOverlay::getPressedRepeat(int pad)
{
    int buttons;
    if (pad < 0) {
        int i = 0;
        if (cAppMan::TheAppMan->Pads->NumPads > 0) {
            do {
                if (cAppMan::TheAppMan->Unknown730->Unknown1C->isPadInUse(i)) {
                    buttons = cAppMan::TheAppMan->Pads->GetPad(i)->Unknown10;
                    if (buttons != 0) {
                        pad = i;
                        if (buttons == Unknown20) {
                            break;
                        }
                    }
                }
                i++;
            } while (i < cAppMan::TheAppMan->Pads->NumPads);
        }
        if (pad < 0) {
            Unknown1C = 0;
            Unknown20 = 0;
            return 0;
        }
    }
    cPadDevice* device = cAppMan::TheAppMan->Pads->GetPad(pad);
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
    gOverlayInputPad = device;
    return buttons;
}
#endif

INCLUDE_ASM("ui/overlayman", updateOverlay__14cScreenOverlay);
#ifdef SKIP_ASM
void cScreenOverlay::updateOverlay()
{
}
#endif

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

INCLUDE_ASM("ui/overlayman", updateOverlay__16cBackdropOverlay);
#ifdef SKIP_ASM
void cBackdropOverlay::updateOverlay()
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
    int layer = cAppMan::TheAppMan->Unknown724->GetDrawLayer();
    if (time <= 20.0f) {
        D_00337FE8.setColour(tARGB(1.0f, 0.1f, 1.0f, 0.1f));
        Unknown04->textShadowed(0.9f, x, y, appText(4));
    } else if (time <= 60.0f) {
        D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        Unknown04->textShadowed(0.9f, x, y, appText(0xDDF));
    } else if (time <= 80.0f) {
        D_00337FE8.setColour(tARGB(1.0f, 1.0f, 0.471f, 0.039f));
        Unknown04->textShadowed(0.9f, x, y, appText(0xDDF));
    } else {
        D_00337FE8.setColour(tARGB(1.0f, 0.9f, 0.1f, 0.1f));
        Unknown04->textShadowed(0.9f, x, y, appText(8));
    }
    cAppMan::TheAppMan->Unknown724->SetDrawLayer(layer);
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
    int layer = cAppMan::TheAppMan->Unknown724->GetDrawLayer();
    cAppMan::TheAppMan->Unknown724->SetTexture(-1, 0);
    D_00337FE8.setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
    cAppMan::TheAppMan->Unknown724->SetDrawLayer(0x10);
    D_00337FE8.drawRect(x, y, 70.0f, 13.0f);
    D_00337FE8.setColour(base);
    float width;
    if (difference >= 0.0f) {
        width = from * 70.0f / 100.0f;
    } else {
        width = to * 70.0f / 100.0f;
    }
    cAppMan::TheAppMan->Unknown724->SetDrawLayer(0x11);
    D_00337FE8.drawRect(x, y, width, 13.0f);
    if (difference >= 0.0f) {
        D_00337FE8.setColour(more);
    } else {
        D_00337FE8.setColour(less);
    }
    D_00337FE8.drawRect(x + width, y, difference * 70.0f / 100.0f, 13.0f);
    if (D_0032B390.countPlayers() == 1) {
        D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        char text[16];
        if (difference > 0.0f) {
            sprintf(text, "+%2.f", difference);
        } else if (difference < 0.0f) {
            sprintf(text, "-%2.f", difference);
        } else {
            sprintf(text, "", difference);
        }
        libc__strcat(text, " =");
        Unknown04->textRight(0.65f, x + 70.0f + 80.0f, y, text);
    }
    D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    char text[16];
    sprintf(text, "%2.f", to);
    libc__strcat(text, "%%");
    if (D_0032B390.countPlayers() == 1) {
        Unknown04->textShadowed(0.65f, x + 70.0f + 85.0f, y, text);
    } else {
        Unknown04->textShadowed(0.65f, x + 70.0f + 7.0f, y, text);
    }
    if (to <= 20.0f) {
        D_00337FE8.setColour(tARGB(1.0f, 0.1f, 1.0f, 0.1f));
        Unknown04->textCentred(0.65f, x + 35.0f, y - 13.0f, appText(4));
    } else if (to <= 60.0f) {
        D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        Unknown04->textCentred(0.65f, x + 35.0f, y - 13.0f, appText(0xDDF));
    } else if (to <= 80.0f) {
        D_00337FE8.setColour(tARGB(1.0f, 1.0f, 0.471f, 0.039f));
        Unknown04->textCentred(0.65f, x + 35.0f, y - 13.0f, appText(0xDDF));
    } else {
        D_00337FE8.setColour(tARGB(1.0f, 0.9f, 0.1f, 0.1f));
        Unknown04->textCentred(0.65f, x + 35.0f, y - 13.0f, appText(8));
    }
    if (D_0032B390.countPlayers() == 1) {
        if (difference < 0.0f) {
            D_00337FE8.setColour(tARGB(1.0f, 0.0f, 1.0f, 0.0f));
            drawPicture(0x2B, x - 20.0f - time, y, 0, 0.6f, 0.6f);
        } else if (difference > 0.0f) {
            D_00337FE8.setColour(tARGB(1.0f, 1.0f, 0.0f, 0.0f));
            drawPicture(0x2C, x + 70.0f + 6.0f + time, y, 0, 0.6f, 0.6f);
        }
    }
    cAppMan::TheAppMan->Unknown724->SetDrawLayer(layer);
}
#endif

void func_001A9920()
{
}

INCLUDE_ASM("ui/overlayman", drawTitle__16cBackdropOverlayPCUsif);
#ifdef SKIP_ASM
void cBackdropOverlay::drawTitle(const unsigned short* text, int layer, float y)
{
    cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
    float scale = 0.79f;
    float inset = -2.0f;
    float shift = 0.0f;
    float scaleX = 0.9f;
    float scaleY = 0.87f;
    graphics->SetDepthMask(0);
    graphics->SetBlendMode(3);
    graphics->SetTextureClamp(1, 0);
    D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    graphics->SetDrawLayer(layer);
    float width = cScreenOverlay::Unknown08->textExtent(text, 0, scale) + inset + 10.0f;
    drawPicture(0x3E, Unknown80 - shift, Unknown88 + y, 0, scaleX, scaleY);
    float edge = static_cast<tOverlayPicture*>(getOverlayPicture(0x3E))->Unknown04 * scaleX;
    drawPicture(0x3F, Unknown80 - shift + edge, Unknown88 + y, 0, width, scaleY);
    drawPicture(0x40, Unknown80 - shift + edge + width, Unknown88 + y, 0, scaleX, scaleY);
    D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    graphics->SetDrawLayer(layer + 2);
    cScreenOverlay::Unknown08->textShadowed(scale, Unknown80 + edge - shift + inset, Unknown88 + y + 7.0f, text);
}
#endif

INCLUDE_ASM("ui/overlayman", drawBackdrop__16cBackdropOverlayfi);
#ifdef SKIP_ASM
void cBackdropOverlay::drawBackdrop(float height, int layer)
{
    if (Unknown60 & 0x40) {
        Unknown34 = height;
    } else {
        Unknown2C = height;
    }
    cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
    D_00337FE8.Unknown10 = 0.15f;
    graphics->SetDepthMask(1);
    graphics->SetPixelTest(2, 2, 0.08f);
    graphics->SetBlendMode(3);
    graphics->SetTextureClamp(1, 0);
    float width = static_cast<tOverlayPicture*>(getOverlayPicture(0x37))->Unknown04;
    float corner = static_cast<tOverlayPicture*>(getOverlayPicture(0x37))->Unknown08;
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
    D_00337FE8.setColour(tARGB(Unknown50, 0.1f, 0.1f, 0.1f));
    D_00337FE8.Colour.A = Unknown50;
    graphics->SetDrawLayer(layer);
    cAppMan::TheAppMan->Unknown724->SetTexture(-1, 0);
    D_00337FE8.drawRect(left, Unknown48 + top + corner - edgeY, 680.0f, Unknown2C - corner - corner + edgeY + edgeY);
    float innerX = left + edgeX;
    float innerWidth = (scaledWidth - edgeX) * 2.0f;
    float innerHeight = corner - edgeY - insetY;
    D_00337FE8.drawRect(innerX, Unknown48 + top + insetY, innerWidth, innerHeight);
    D_00337FE8.drawRect(innerX, Unknown48 + bottom + edgeY, innerWidth, innerHeight);
    D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    graphics->SetDrawLayer(layer + 1);
    drawPicture(0x37, left, Unknown48 + top, 2, scale, 1.0f);
    drawPicture(0x37, middle, Unknown48 + top, 3, scale, 1.0f);
    drawPicture(0x37, left, Unknown48 + bottom, 0, scale, 1.0f);
    drawPicture(0x37, middle, Unknown48 + bottom, 1, scale, 1.0f);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001A9F80__16cBackdropOverlayiffff);
#ifdef SKIP_ASM
// Draws a box: its filling (bit 0) and its frame, a layer above (bit 1).
void cBackdropOverlay::func_001A9F80(int flags, float x, float y, float width, float height)
{
    cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
    graphics->SetBlendMode(3);
    tOverlayPicture* picture = static_cast<tOverlayPicture*>(getOverlayPicture(0x2A));
    if (flags & 1) {
        float scaleY = (height - 0.5f) / picture->Unknown08;
        float scaleX = width / picture->Unknown04;
        drawPicture(0x2A, x, y, 0, scaleX, scaleY);
    }
    if (flags & 2) {
        int layer = graphics->GetDrawLayer();
        graphics->SetDrawLayer(layer + 1);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", setMessage__16cBackdropOverlayPCUsT1T1T1T1);
#ifdef SKIP_ASM
// Opens the dialogue and measures it.
void cBackdropOverlay::setMessage(const unsigned short* line0, const unsigned short* line1, const unsigned short* prompt0,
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

INCLUDE_ASM("ui/overlayman", drawPromptMessage__16cBackdropOverlay);
#ifdef SKIP_ASM
void cBackdropOverlay::drawPromptMessage()
{
    cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
    graphics->SetBlendMode(3);
    graphics->SetTextureClamp(1, 0);
    int layer = graphics->GetDrawLayer();
    graphics->SetDrawLayer(0x12);
    float left = 320.0f - Unknown33C * 0.5f;
    float top = 240.0f - Unknown340 * 0.5f;
    drawBackdrop(165.0f, 0x11);
    graphics->SetDrawLayer(0x13);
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
        Unknown04->textShadowed(1.0f, left + (Unknown33C - width) * 0.5f, y, Unknown328[i]);
        y += 30.0f;
    }
    float x = left + Unknown344;
    if (Unknown330) {
        drawPicture(0x74, x, y, 0, 1.0f, 1.0f);
        x += 23.0f;
        Unknown04->textShadowed(1.0f, x, y + 2.0f, Unknown330);
        x += Unknown04->textExtent(Unknown330, 0, 1.0f) + 40.0f - 23.0f;
    }
    if (Unknown338) {
        drawPicture(0x72, x, y, 0, 1.0f, 1.0f);
        x += 23.0f;
        Unknown04->textShadowed(1.0f, x, y + 2.0f, Unknown338);
        x += Unknown04->textExtent(Unknown338, 0, 1.0f) + 40.0f - 23.0f;
    }
    if (Unknown334) {
        drawPicture(0x73, x, y, 0, 1.0f, 1.0f);
        Unknown04->textShadowed(1.0f, x + 23.0f, y + 2.0f, Unknown334);
        Unknown04->textExtent(Unknown334, 0, 1.0f);
    }
    graphics->SetDrawLayer(layer);
}
#endif

void cBackdropOverlay::onShow(int arg)
{
}

INCLUDE_ASM("ui/overlayman", drawMenu__16cBackdropOverlayffiPCUsfPPCUsiiiiiPb);
#ifdef SKIP_ASM
void cBackdropOverlay::drawMenu(float x, float y, int align, const unsigned short* title, float scale,
                                const unsigned short** texts, int count, int selected, int picture, int arg,
                                int animate, bool* flags)
{
    float left = x;
    float top = y;
    if (animate && flags[selected]) {
        if (gSelectedTextScale > 1.1f || gSelectedTextScale < 0.99f) {
            gSelectedTextScaleStep = -gSelectedTextScaleStep;
        }
        gSelectedTextScale += gSelectedTextScaleStep;
    }
    cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
    graphics->SetBlendMode(3);
    graphics->SetTextureClamp(1, 0);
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
        D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        D_00337FE8.scaleAlpha(Unknown70);
        Unknown04->textShadowed(1.2f, titleX, top, title);
        top += Unknown04->MaxCharHeight * 1.2f + 9.0f;
    }
    if (picture >= 0) {
        D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        D_00337FE8.scaleAlpha(Unknown70);
        float pictureY;
        if (selected >= 0) {
            pictureY = top + lineHeight * selected + Unknown04->MaxCharHeight * scale * 0.5f;
        } else {
            pictureY = top + Unknown04->MaxCharHeight * scale * 0.5f;
        }
        func_0014EED0(getOverlayPicture(picture), left + -16.0f, pictureY, 0x60, 0.9f, 0.9f);
    }
    for (int i = 0; i < count; i++) {
        if (i == selected) {
            D_00337FE8.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
            float height = Unknown04->MaxCharHeight * scale;
            float offset = (height * gSelectedTextScale - height) * 0.5f;
            if (!flags[i]) {
                D_00337FE8.setColour(tARGB(1.0f, 0.4f, 0.4f, 0.4f));
            }
            D_00337FE8.scaleAlpha(Unknown70);
            Unknown04->textShadowed(scale * gSelectedTextScale, left, top - offset, texts[i]);
        } else {
            D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
            if (!flags[i]) {
                D_00337FE8.setColour(tARGB(1.0f, 0.4f, 0.4f, 0.4f));
            }
            D_00337FE8.scaleAlpha(Unknown70);
            Unknown04->textShadowed(scale, left, top, texts[i]);
        }
        top += lineHeight;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", getMessageAnswer__16cBackdropOverlayi);
#ifdef SKIP_ASM
// Reads the buttons of the dialogue: 1-3 for the prompt that closed it, 0 while it is open.
int cBackdropOverlay::getMessageAnswer(int pad)
{
    int buttons = getPressed(-1);
    if (Unknown338 != 0 && (buttons & 0x40)) {
        playBackSound();
        Unknown328[0] = 0;
        return 3;
    }
    if (Unknown334 != 0 && (buttons & 0x120)) {
        playBackSound();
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

INCLUDE_ASM("ui/overlayman", setRowLayout__15cResultsOverlayff);
#ifdef SKIP_ASM
// Lays out the 17 positions of gResultsRowPositions: the first from x, each next one a step further.
void cResultsOverlay::setRowLayout(float x, float spacing)
{
    D_003385BC = x;
    float width = cScreenOverlay::Unknown04->MaxCharHeight * 0.85f;
    gResultsRowPositions[0] = x + width + 12.0f;
    float step = width + spacing;
    int i = 1;
    do {
        gResultsRowPositions[i] = gResultsRowPositions[i - 1] + step;
        i++;
    } while (i <= 16);
}
#endif

INCLUDE_ASM("ui/overlayman", clear__15cResultsOverlay);
#ifdef SKIP_ASM
void cResultsOverlay::clear()
{
    MEM_fill(gResultsHeadings, 0, sizeof gResultsHeadings);
    MEM_fill(gResultsText, 0, sizeof gResultsText);
}
#endif

INCLUDE_ASM("ui/overlayman", drawHeader__15cResultsOverlayf);
#ifdef SKIP_ASM
void cResultsOverlay::drawHeader(float y)
{
    float top = (480.0f - y) * 0.5f + static_cast<tOverlayPicture*>(getOverlayPicture(0x37))->Unknown08;
    drawBackdrop(y, 5);
    cAppMan::TheAppMan->Unknown724->SetDrawLayer(7);
    D_00337FE8.setColour(tARGB(1.0f, 0.537f, 0.773f, 0.827f));
    D_00337FE8.scaleAlpha(Unknown70);
    top += 7.0f;
    cUnknownTextTable* texts = static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50);
    cScreenOverlay::Unknown08->textShadowed(0.78f, 116.0f, top,
                                             LOCALE_getstr(texts, D_0032B390.func_0016B650(D_0032B390.Roster.Unknown31C)));
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AB028__15cResultsOverlay);
#ifdef SKIP_ASM
void cResultsOverlay::func_001AB028()
{
    cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
    graphics->SetDrawLayer(5);
    D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    graphics->SetTexture(-1, 0);
    graphics->SetBlendMode(3);
    if (D_0032B390.Roster.Unknown320 == 3) {
        D_00337FE8.drawRect(286.5f, 155.0f, 3.0f, 260.0f);
    } else {
        D_00337FE8.drawRect(316.5f, 120.0f, 3.0f, 214.0f);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", updateOverlay__15cResultsOverlay);
#ifdef SKIP_ASM
void cResultsOverlay::updateOverlay()
{
    cBackdropOverlay::updateOverlay();
    Unknown3C = 0;
    Unknown40++;
    if (Unknown40 < 36) {
        Unknown3C = 1;
    } else if (Unknown40 >= 55) {
        Unknown40 = 0;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", renderFront__15cResultsOverlay);
#ifdef SKIP_ASM
// 97.2%, see doc/problematic_functions.md
void cResultsOverlay::renderFront()
{
    float top = (480.0f - Unknown2C) * 0.5f + static_cast<tOverlayPicture*>(getOverlayPicture(0x37))->Unknown08;
    cAppMan::TheAppMan->Unknown724->SetDrawLayer(7);
    D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    D_00337FE8.scaleAlpha(Unknown70);
    float titleScale = 1.0f;
    if (Unknown48) {
        titleScale = 0.8f;
    }
    float titleLeft = 116.0f;
    if (cAppMan::TheAppMan->Unknown58 == kLanguageGerman && Unknown48) {
        titleLeft = 76.0f;
    }
    cScreenOverlay::Unknown08->textShadowed(titleScale, titleLeft, top + 7.0f + 23.0f, D_0033C9C0);
    for (int i = 0; i < Unknown08; i++) {
        if (gResultsHeadings[i]) {
            float x;
            if (gResultsColumnAlign[i] == kResultsAlignRight || (i == 0 && Unknown4C)) {
                x = gResultsColumnPositions[i + 1] - cScreenOverlay::Unknown08->textExtent(gResultsHeadings[i], 0, 0.7f);
            } else if (gResultsColumnAlign[i] == kResultsAlignLeft) {
                x = gResultsColumnPositions[i];
            } else if (gResultsColumnAlign[i] == kResultsAlignCentre) {
                x = (gResultsColumnPositions[i + 1] + gResultsColumnPositions[i] -
                     cScreenOverlay::Unknown08->textExtent(gResultsHeadings[i], 0, 0.7f)) * 0.5f;
            }
            D_00337FE8.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
            D_00337FE8.scaleAlpha(Unknown70);
            float shift = 0.0f;
            float scale;
            if (i == 2 && Unknown50) {
                scale = 0.6f;
                shift = 2.0f;
            } else {
                scale = 0.7f;
            }
            cScreenOverlay::Unknown08->textShadowed(scale, x, D_003385BC + -8.0f + shift, gResultsHeadings[i]);
        }
    }
    float scale = 0.85f;
    if (D_0032B390.Roster.Unknown320 == 1 && D_0032B390.Roster.Count == 2) {
        scale = 0.8f;
    }
    for (int row = 0; row < Unknown04; row++) {
        for (int column = 0; column < Unknown08; column++) {
            bool plain = false;
            D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
            D_00337FE8.scaleAlpha(Unknown70);
            if (gResultsRowColours[row] != kResultsColourNone || gResultsColumnColours[column] != kResultsColourNone) {
                tResultsColour colour = gResultsColumnColours[column];
                if (colour < gResultsRowColours[row]) {
                    colour = gResultsRowColours[row];
                }
                switch (colour) {
                case kResultsColourYellow:
                    D_00337FE8.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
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
                    D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
                    D_00337FE8.scaleAlpha(Unknown70);
                    break;
                }
            }
            if (gResultsText[column][row]) {
                cFont* font = cScreenOverlay::Unknown04;
                float x;
                switch (gResultsColumnAlign[column]) {
                case kResultsAlignCentre:
                    x = (gResultsColumnPositions[column + 1] + gResultsColumnPositions[column] -
                         font->textExtent(gResultsText[column][row], 0, scale)) * 0.5f;
                    break;
                case kResultsAlignRight:
                    x = gResultsColumnPositions[column + 1] - font->textExtent(gResultsText[column][row], 0, scale);
                    break;
                case kResultsAlignLeft:
                default:
                    x = gResultsColumnPositions[column];
                    break;
                }
                if (column == 0 && Unknown44 == 1) {
                    font->textShadowed(scale, x, gResultsRowPositions[row], gResultsText[0][row]);
                } else if (plain) {
                    font->textShadowed(scale, x, gResultsRowPositions[row], gResultsText[column][row]);
                } else {
                    font->textShadowed(scale, x, gResultsRowPositions[row], gResultsText[column][row]);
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
        drawMenu(600.0f, (Unknown2C + 480.0f) * 0.5f - 40.0f, 3, 0, 0.73f, texts, Unknown34, Unknown38, 0x74, 1, 1,
                 enabled);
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
    MEM_fill(Pages, 0, sizeof Pages);
    setUpMainPage();
    setUpOptionsPage();
    PageDepth = -1;
    Unknown7F8.Font = reinterpret_cast<cFont*>(cAppMan::TheAppMan->Unknown60);
    D_0032B390.Unknown3704 = false;
    D_0032B390.Unknown3708 = 0;
    D_0032B390.Unknown370C = 0;
}
#endif

INCLUDE_ASM("ui/overlayman", onShow__17cPauseMenuOverlayi);
#ifdef SKIP_ASM
void cPauseMenuOverlay::onShow(int arg)
{
    cBackdropOverlay::onShow(arg);
    pushPage(0);
    func_001A89B0(0x40, 0.0f);
    func_001A89B0(2, 0.88f);
    func_001A8AD8(2, 0.0f);
    func_001A8B70(2, 0.0f);
    Unknown7EC = 1;
    TrickBookPage = reinterpret_cast<tAIUnknownSlotInfo*>(D_0032B390.func_00163F18(cAppMan::TheAppMan->Unknown730->Unknown38->Unknown0C))->getFirstNotDone();
    if (TrickBookPage == -1 || TrickBookPage >= 30) {
        TrickBookPage = getFirstOfPage(5);
    }
    tPauseMenuPage* page = &Pages[1];
    for (int i = 0; i < page->Unknown018; i++) {
        tPauseMenuEntry* entry = &page->Entries[i];
        switch (entry->Unknown00) {
        case 14:
            entry->Unknown08 = static_cast<int>(gpBXAudio->GetCurrSetVolume(0) * 50.0f);
            break;
        case 15:
            entry->Unknown08 = static_cast<int>(gpBXAudio->GetCurrSetVolume(1) * 50.0f);
            break;
        case 16:
            entry->Unknown08 = static_cast<int>(gpBXAudio->GetCurrSetVolume(2) * 50.0f);
            break;
        case 19:
            entry->Unknown08 = static_cast<int>(gpBXAudio->GetCurrSetVolume(4) * 50.0f);
            break;
        case 21:
            entry->Unknown08 = static_cast<int>(gpBXAudio->GetCurrSetVolume(3) * 50.0f);
            break;
        case 13:
            entry->Unknown08 = gpBXAudio->CurrentSong;
            break;
        case 8:
            entry->Unknown08 = static_cast<int>(cAppMan::TheAppMan->func_0017B970() * 50.0f);
            break;
        case 9:
            entry->Unknown08 = func_0017F158(cAppMan::TheAppMan->Unknown730);
            break;
        case 10:
            entry->Unknown08 = cAppMan::TheAppMan->Unknown730->func_0017F190();
            break;
        case 11:
            entry->Unknown08 = getCamera(0)->getViewNumber();
            break;
        case 12:
            entry->Unknown08 = getCamera(1)->getViewNumber();
            break;
        default:
            entry->Unknown08 = 0;
            break;
        }
    }
    TrickBookOpen = 0;
    Unknown430 = 0;
}
#endif

INCLUDE_ASM("ui/overlayman", renderBack__17cPauseMenuOverlay);
#ifdef SKIP_ASM
void cPauseMenuOverlay::renderBack()
{
    tPauseMenuPage* page = Unknown7E0[PageDepth];
    if (Unknown328[0]) {
        drawPromptMessage();
        return;
    }
    if (Unknown430 == 2) {
        return;
    }
    cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
    float base = 100.0f;
    if (PageDepth == 0) {
        base = 95.0f;
    }
    float height = page->Unknown018 * (Unknown04->MaxCharHeight * 0.92f + 4.0f) + base;
    if (TrickBookOpen) {
        height += 120.0f;
    }
    drawBackdrop(height, 0xE);
    graphics->SetDrawLayer(0x10);
    if (page->Unknown118) {
        (this->*page->Unknown118)();
    }
    float y = (height + 480.0f) * 0.5f - 40.0f;
    const unsigned short* prompt = appText(0x1D7);
    bool enabled = true;
    if (cBackdropOverlay::Unknown34 == Unknown2C) {
        drawMenu(600.0f, y, 3, 0, 0.73f, &prompt, 1, -1, 0x73, 1, 0, &enabled);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", renderFront__17cPauseMenuOverlay);
#ifdef SKIP_ASM
void cPauseMenuOverlay::renderFront()
{
    if (Unknown328[0] == 0) {
        if (Unknown430 == 2) {
            func_001CF628();
        } else {
            tPauseMenuPage* page = Unknown7E0[PageDepth];
            if (page->Unknown120) {
                (this->*page->Unknown120)();
            }
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", updateOverlay__17cPauseMenuOverlay);
#ifdef SKIP_ASM
void cPauseMenuOverlay::updateOverlay()
{
    cBackdropOverlay::updateOverlay();
    if (Unknown430 == 2) {
        update();
        if (isManagerDone()) {
            if (isManagerSaved()) {
                D_0032B390.Unknown3704 = true;
                D_0032B390.applyOptions();
                D_0032B390.func_00161840();
                D_0032B390.Unknown3260 = 2;
                cAppMan::TheAppMan->Unknown730->Unknown54 = 1;
            }
            Unknown430 = 0;
            ManagerLoseState();
            return;
        }
    } else if (Unknown328[0] != 0) {
        int result = getMessageAnswer(-1);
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
                D_0032B390.clearNew(D_0032B390.getSlotId(i));
            }
            TitleText = 0x1C4;
            ManagerGainState();
            writeSetSize(0x27D4);
            writeSetFileType(1);
            ManagerStart();
            return;
        }
        if (Unknown7EC != 0) {
            D_0032B390.Unknown3704 = true;
            D_0032B390.applyOptions();
            D_0032B390.func_00161840();
            D_0032B390.Unknown3260 = 2;
            cAppMan::TheAppMan->Unknown730->Unknown54 = 1;
        } else {
            for (int i = 0; i < 4; i++) {
                D_0032B390.clearNew(D_0032B390.getSlotId(i));
            }
            if (cAppMan::TheAppMan->Unknown730->LessonMan != 0) {
                cAppMan::TheAppMan->Unknown730->LessonMan->restart();
            } else {
                cAppMan::TheAppMan->Unknown730->restart();
            }
        }
        popPage();
        return;
    } else {
        tPauseMenuPage* page = Unknown7E0[PageDepth];
        if (page->Unknown110) {
            (this->*page->Unknown110)();
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", pushPage__17cPauseMenuOverlayi);
#ifdef SKIP_ASM
void cPauseMenuOverlay::pushPage(int index)
{
    if (PageDepth >= 0) {
        tPauseMenuPage* page = Unknown7E0[PageDepth];
        if (page->Unknown130) {
            (this->*page->Unknown130)(0);
        }
    }
    PageDepth++;
    Unknown7E0[PageDepth] = &Pages[index];
    if (PageDepth == 0) {
        gpBXAudio->PauseAudio();
        gpBXAudio->func_00215458();
    }
    tPauseMenuPage* page = Unknown7E0[PageDepth];
    page->Unknown014 = 0;
    if (page->Unknown128) {
        (this->*page->Unknown128)();
    }
}
#endif

INCLUDE_ASM("ui/overlayman", popPage__17cPauseMenuOverlay);
#ifdef SKIP_ASM
void cPauseMenuOverlay::popPage()
{
    tPauseMenuPage* page = Unknown7E0[PageDepth];
    if (page->Unknown130) {
        (this->*page->Unknown130)(1);
    }
    PageDepth--;
    if (PageDepth < 0) {
        cAppMan::TheAppMan->Unknown730->Unknown38->hideOverlay(6, -1);
        if (cAppMan::TheAppMan->Unknown730->Unknown54 != 1) {
            gpBXAudio->ResumeAudio();
            return;
        }
    } else {
        gpBXAudio->MUSIC_Pause();
    }
}
#endif

INCLUDE_ASM("ui/overlayman", setUpMainPage__17cPauseMenuOverlay);
#ifdef SKIP_ASM
void cPauseMenuOverlay::setUpMainPage()
{
    tPauseMenuPage* page = &Pages[0];
    page->Unknown10C = appText(0xE63);
    page->Entries[0].Set(1, 0, 0, 0, appText(0x1DB));
    page->Entries[1].Set(4, 0, 0, 0, appText(0x1E0));
    page->Entries[2].Set(5, 0, 0, 0, appText(0x1DD));
    page->Entries[3].Set(7, 0, 0, 0, appText(0x1DE));
    page->Entries[4].Set(6, 0, 0, 0, appText(0x1EF));
    page->Unknown018 = 5;
    page->Unknown110 = &cPauseMenuOverlay::updateMainPage;
    page->Unknown118 = &cPauseMenuOverlay::drawMainPage;
}
#endif

INCLUDE_ASM("ui/overlayman", drawMainPage__17cPauseMenuOverlay);
#ifdef SKIP_ASM
void cPauseMenuOverlay::drawMainPage()
{
    tPauseMenuPage* page = &Pages[0];
    const unsigned short* texts[12];
    bool enabled[12];
    for (int i = 0; i < page->Unknown018; i++) {
        texts[i] = page->Entries[i].Unknown14;
        enabled[i] = true;
    }
    cAppMan::TheAppMan->Unknown724->SetDrawLayer(0x10);
    float top = (480.0f - Unknown2C) * 0.5f;
    if (TrickBookOpen) {
        int id = cAppMan::TheAppMan->Unknown730->Unknown38->Unknown0C;
        tAIUnknownSlotInfo* info = reinterpret_cast<tAIUnknownSlotInfo*>(D_0032B390.func_00163F18(id));
        int level = info->countCompletePages();
        if (level == 6) {
            level = 5;
        }
        int rider = D_0032B390.getRiderId(id);
        drawMenu(233.0f, top + 95.0f, 8, 0, 0.92f, texts, page->Unknown018, page->Unknown014, -1, 1, 0, enabled);
        drawTitle(page->Unknown10C, 0x10, top + -8.0f);
        D_00337FE8.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        Unknown08->textShadowed(0.9f, 40.0f, 242.0f, (gRiderRecords + rider)->Unknown04);
        unsigned short title[16];
        formatText(title, appText(0xE64), level + 1);
        Unknown08->textCentred(0.9f, 320.0f, 242.0f, title);
        D_00337FE8.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        unsigned short number[32];
        formatText(number, appText(0xEA7), TrickBookPage + 1);
        Unknown08->textCentred(0.76f, 550.0f, 245.0f, number);
        D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        char name[0x100];
        gGenTrickName(name, &getTrickDef(rider, TrickBookPage)->Name);
        if (static_cast<unsigned int>(func_002FD260(name)) < 50) {
            Unknown04->textCentred(0.8f, 320.0f, 273.0f, name);
        } else {
            Unknown04->textCentred(0.8f * 0.87f, 320.0f, 275.0f, name);
        }
        cPlayer* player = cAppMan::TheAppMan->Unknown730->Unknown1C->getPlayerByPad(id);
        Unknown7F8.setTrick(player->Unknown870, rider, TrickBookPage);
        Unknown7F8.draw(player->Unknown870, 320.0f, 303.0f);
        D_00337FE8.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        if (getFirstOfPage(level) < TrickBookPage) {
            drawPicture(0x2B, 30.0f, 282.0f, 0, 1.0f, 1.0f);
        }
        if (TrickBookPage < getFirstOfPage(level + 1) - 1) {
            drawPicture(0x2C, 598.0f, 282.0f, 0, 1.0f, 1.0f);
        }
        D_00337FE8.setColour(tARGB(1.0f, 0.9804f, 0.7843f, 0.1686f));
        if (info->isDone(TrickBookPage)) {
            Unknown04->textCentred(0.8f, 320.0f, 330.0f, appText(0xC93));
        }
    } else {
        drawMenu(233.0f, 240.0f, 8, 0, 0.92f, texts, page->Unknown018, page->Unknown014, 0x74, 1, 1, enabled);
        drawTitle(page->Unknown10C, 0x10, top + -8.0f);
    }
}
#endif

INCLUDE_RODATA("ui/overlayman", D_0038E328);

INCLUDE_RODATA("ui/overlayman", D_0038E330);

INCLUDE_ASM("ui/overlayman", updateMainPage__17cPauseMenuOverlay);
#ifdef SKIP_ASM
void cPauseMenuOverlay::updateMainPage()
{
    tPauseMenuPage* page = &Pages[0];
    int buttons = getPressed(-1);
    if (buttons & 0x120) {
        playBackSound();
        if (TrickBookOpen) {
            TrickBookOpen = 0;
            return;
        }
        popPage();
        return;
    }
    if (TrickBookOpen) {
        int level = reinterpret_cast<tAIUnknownSlotInfo*>(D_0032B390.func_00163F18(cAppMan::TheAppMan->Unknown730->Unknown38->Unknown0C))->countCompletePages();
        if (level == 6) {
            level = 5;
        }
        if (buttons & 0x100008) {
            if (getFirstOfPage(level) < TrickBookPage) {
                playMoveSound();
                TrickBookPage--;
            }
        } else if (buttons & 0x80004) {
            if (TrickBookPage < getFirstOfPage(level + 1) - 1) {
                playMoveSound();
                TrickBookPage++;
            }
        }
    } else if (buttons & 0x20001) {
        playMoveSound();
        page->Unknown014--;
        if (page->Unknown014 < 0) {
            page->Unknown014 = page->Unknown018 - 1;
        }
    } else if (buttons & 0x40002) {
        playMoveSound();
        page->Unknown014++;
        if (page->Unknown014 == page->Unknown018) {
            page->Unknown014 = 0;
        }
    } else if (buttons & 0x800) {
        func_001A8668();
        switch (page->Entries[page->Unknown014].Unknown00) {
        case 1:
            popPage();
            break;
        case 4:
            Unknown7EC = 0;
            Unknown430 = 0;
            setMessage(appText(0x146), 0, appText(0x1D6), 0, appText(0x188));
            break;
        case 5:
            pushPage(1);
            break;
        case 6:
            TrickBookOpen = 1;
            break;
        case 7:
            Unknown7EC = 1;
            if (D_0032B390.takeSoundOptions()) {
                Unknown430 = 1;
                setMessage(appText(0x1BC), 0, appText(0x1D6), appText(0x188), appText(0x154));
            } else {
                Unknown430 = 0;
                setMessage(appText(0x146), 0, appText(0x1D6), 0, appText(0x188));
            }
            break;
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", setUpOptionsPage__17cPauseMenuOverlay);
#ifdef SKIP_ASM
void cPauseMenuOverlay::setUpOptionsPage()
{
    tPauseMenuPage* page = &Pages[1];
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
    if (cAppMan::TheAppMan->Unknown730->Unknown298 > 0) {
        Unknown04->textExtent(appText(0x14C), 0, 0.8f);
        Unknown04->textExtent(appText(0x14E), 0, 0.8f);
        Unknown04->textExtent(appText(0x14A), 0, 0.8f);
        Unknown04->textExtent(appText(0x14D), 0, 0.8f);
        page->Entries[line].Set(0xB, 0, 0, 1, textB);
        line++;
        if (cAppMan::TheAppMan->Unknown730->Unknown298 >= 2) {
            page->Entries[line].Set(0xC, 0, 0, 1, textC);
            line++;
        }
    }
    int songs = gpBXAudio->getNumActiveSongs();
    gpBXAudio->MUSIC_SelectSong(0);
    for (int i = 0; i < songs; i++) {
        Unknown04->textExtent(gpBXAudio->SongNames[gpBXAudio->CurrentSong], 0, 0.8f);
        gpBXAudio->MUSIC_NextSong();
    }
    gpBXAudio->MUSIC_SelectSong(0);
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
    page->Unknown110 = &cPauseMenuOverlay::updateOptionsPage;
    page->Unknown118 = &cPauseMenuOverlay::drawOptionsPage;
}
#endif

INCLUDE_RODATA("ui/overlayman", D_0038E380);

INCLUDE_RODATA("ui/overlayman", D_0038E388);

INCLUDE_ASM("ui/overlayman", drawOptionsPage__17cPauseMenuOverlay);
#ifdef SKIP_ASM
void cPauseMenuOverlay::drawOptionsPage()
{
    tPauseMenuPage* page = &Pages[1];
    D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    D_00337FE8.scaleAlpha(Unknown70);
    // The column of the values, for five draws. Retail loads it again for each of two calls in one block, where it shares
    // 135.0f and 0.55f: that points to a variable. 95.7% with 305.0f in every call.
    float x = 305.0f;
    float inset = 3.0f;
    cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
    graphics->SetBlendMode(3);
    graphics->SetTextureClamp(1, 0);
    graphics->SetDrawLayer(0x10);
    drawTitle(page->Unknown10C, 0x10, (480.0f - Unknown2C) * 0.5f - 8.0f);
    float lineHeight = Unknown04->MaxCharHeight * 0.8f + 6.0f;
    float barHeight = static_cast<tOverlayPicture*>(getOverlayPicture(0x56))->Unknown08;
    float barWidth = static_cast<tOverlayPicture*>(getOverlayPicture(0x56))->Unknown04;
    float y = 240.0f - lineHeight * page->Unknown018 * 0.5f;
    for (int i = 0; i < page->Unknown018; i++) {
        tPauseMenuEntry* entry = &page->Entries[i];
        float width = 135.0f;
        if (i == page->Unknown014) {
            D_00337FE8.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        } else {
            D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        }
        D_00337FE8.scaleAlpha(Unknown70);
        Unknown04->textRight(0.8f, 264.0f, y, entry->Unknown14);
        Unknown04->textRight(0.8f, 270.0f, y, ":");
        D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        D_00337FE8.scaleAlpha(Unknown70);
        switch (entry->Unknown00) {
        case 9:
            Unknown04->textShadowed(0.8f, x, y, D_00338230[entry->Unknown08]);
            width = Unknown04->textExtent(D_00338230[entry->Unknown08], 0, 0.8f);
            break;
        case 13: {
            const char* name = gpBXAudio->SongNames[gpBXAudio->CurrentSong];
            Unknown04->textShadowed(0.8f, x, y, name);
            width = Unknown04->textExtent(name, 0, 0.8f);
            break;
        }
        case 11:
        case 12: {
            unsigned short text[32];
            if (entry->Unknown08 == 2) {
                copyText(text, appText(0x14C));
            } else if (entry->Unknown08 == 3) {
                copyText(text, appText(0x14E));
            } else if (entry->Unknown08 == 1) {
                copyText(text, appText(0x14D));
            } else if (entry->Unknown08 == 0) {
                copyText(text, appText(0x14A));
            } else {
                copyText(text, appText(0x14D));
            }
            width = Unknown04->textExtent(text, 0, 0.8f);
            Unknown04->textShadowed(0.8f, x, y, text);
            break;
        }
        }
        if (!entry->Unknown10) {
            float filled = static_cast<float>(entry->Unknown08) / entry->Unknown0C;
            D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
            graphics->SetDrawLayer(0x10);
            drawPicture(0x56, x, y + inset, 0, 135.0f / barWidth, 0.55f);
            graphics->SetDrawLayer(0x11);
            void* bar = getOverlayPicture(0x57);
            drawPictureTiled(bar, x, y + inset, filled * 135.0f, barHeight * 0.55f, 0, filled, 1.0f);
        }
        if (i == page->Unknown014) {
            D_00337FE8.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
            D_00337FE8.scaleAlpha(Unknown70);
            drawPicture(0x2B, 282.0f, y + 1.0f, 0, 0.8f, 0.8f);
            drawPicture(0x2C, width + 305.0f + 5.0f, y + 1.0f, 0, 0.8f, 0.8f);
        }
        y += lineHeight;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", updateOptionsPage__17cPauseMenuOverlay);
#ifdef SKIP_ASM
// The options page: moves between its lines and changes the value of the chosen one.
void cPauseMenuOverlay::updateOptionsPage()
{
    tPauseMenuPage* page = &Pages[1];
    int pressed = getPressed(-1);
    int held = getPressedRepeat(-1);
    if (pressed & 0x20) {
        playBackSound();
        popPage();
        return;
    }
    if (pressed & 0x100) {
        playBackSound();
        while (PageDepth >= 0) {
            popPage();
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
                gpBXAudio->IncCurrVolume(0);
            } else {
                gpBXAudio->DecCurrVolume(0);
            }
            int value = static_cast<int>(gpBXAudio->GetCurrSetVolume(0) * 50.0f);
            if (entry->Unknown08 != value) {
                gpBXAudio->func_00212E98(0);
            }
            entry->Unknown08 = value;
            D_0032B390.getOptions()->Unknown1650 = gpBXAudio->GetCurrSetVolume(0);
            break;
        }
        case 15: {
            if (held & 0x80004) {
                gpBXAudio->IncCurrVolume(1);
            } else {
                gpBXAudio->DecCurrVolume(1);
            }
            int value = static_cast<int>(gpBXAudio->GetCurrSetVolume(1) * 50.0f);
            if (entry->Unknown08 != value) {
                gpBXAudio->func_00212E98(1);
            }
            entry->Unknown08 = value;
            D_0032B390.getOptions()->Unknown1654 = gpBXAudio->GetCurrSetVolume(1);
            break;
        }
        case 16: {
            if (held & 0x80004) {
                gpBXAudio->IncCurrVolume(2);
            } else {
                gpBXAudio->DecCurrVolume(2);
            }
            int value = static_cast<int>(gpBXAudio->GetCurrSetVolume(2) * 50.0f);
            if (entry->Unknown08 != value) {
                gpBXAudio->func_00212E98(2);
            }
            entry->Unknown08 = value;
            D_0032B390.getOptions()->Unknown1658 = gpBXAudio->GetCurrSetVolume(2);
            break;
        }
        case 19: {
            if (held & 0x80004) {
                gpBXAudio->IncCurrVolume(4);
            } else {
                gpBXAudio->DecCurrVolume(4);
            }
            int value = static_cast<int>(gpBXAudio->GetCurrSetVolume(4) * 50.0f);
            if (entry->Unknown08 != value) {
                gpBXAudio->func_00212E98(4);
            }
            entry->Unknown08 = value;
            D_0032B390.getOptions()->Unknown1664 = gpBXAudio->GetCurrSetVolume(4);
            break;
        }
        case 21: {
            if (held & 0x80004) {
                gpBXAudio->IncCurrVolume(3);
            } else {
                gpBXAudio->DecCurrVolume(3);
            }
            int value = static_cast<int>(gpBXAudio->GetCurrSetVolume(3) * 50.0f);
            if (entry->Unknown08 != value) {
                gpBXAudio->func_00212E98(3);
            }
            entry->Unknown08 = value;
            D_0032B390.getOptions()->Unknown1660 = gpBXAudio->GetCurrSetVolume(3);
            break;
        }
        case 13:
            gpBXAudio->PlayMenuMove();
            if (held & 0x80004) {
                gpBXAudio->MUSIC_NextSong();
            } else {
                gpBXAudio->MUSIC_PrevSong();
            }
            gpBXAudio->PlayReplayMusic();
            break;
        case 8:
            cAppMan::TheAppMan->setBrightness(entry->Unknown08 / 50.0f);
            func_001A8668();
            break;
        case 9:
            cAppMan::TheAppMan->Unknown730->func_0017F168(entry->Unknown08);
            func_001A8668();
            break;
        case 10:
            cAppMan::TheAppMan->Unknown730->func_0017F1A0(entry->Unknown08 != 0);
            func_001A8668();
            break;
        case 11:
        case 12: {
            int view = 0;
            if (entry->Unknown00 == 12) {
                view = 1;
            }
            getCamera(view)->changeView(!(held & 0x80004));
            getCamera(view)->update();
            entry->Unknown08 = getCamera(view)->getViewNumber();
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
        playMoveSound();
        page->Unknown014--;
        if (page->Unknown014 < 0) {
            page->Unknown014 = page->Unknown018 - 1;
        }
    } else if (pressed & 0x40002) {
        playMoveSound();
        page->Unknown014++;
        if (page->Unknown014 == page->Unknown018) {
            page->Unknown014 = 0;
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", onShow__17cCountdownOverlayi);
#ifdef SKIP_ASM
void cCountdownOverlay::onShow(int arg)
{
    Unknown2C = 90;
    float time = cAppMan::TheAppMan->Unknown730->Unknown1C->Unknown08 * (1.0f / 60.0f);
    int count = -static_cast<int>(time);
    Unknown30 = count + 1;
    Unknown34 = 1.0f - time - count;
}
#endif

INCLUDE_ASM("ui/overlayman", updateOverlay__17cCountdownOverlay);
#ifdef SKIP_ASM
void cCountdownOverlay::updateOverlay()
{
    if (cAppMan::TheAppMan->Unknown730->Unknown38->func_001A77F8()) {
        return;
    }
    cAI* ai = cAppMan::TheAppMan->Unknown730->Unknown1C;
    if (ai->CurrentAIState == AIS_Countdown) {
        float time = ai->Unknown08 * (1.0f / 60.0f);
        int count = -static_cast<int>(time);
        Unknown30 = count + 1;
        Unknown34 = 1.0f - time - count;
    } else {
        Unknown2C--;
        if (Unknown2C < 0) {
            cAppMan::TheAppMan->Unknown730->Unknown38->hideOverlay(4, -1);
        } else {
            Unknown30 = 0;
            Unknown34 = 1.0f - Unknown2C / 90.0f;
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", renderBack__17cCountdownOverlay);
#ifdef SKIP_ASM
void cCountdownOverlay::renderBack()
{
    if (cAppMan::TheAppMan->Unknown730->Unknown38->func_001A77F8()) {
        return;
    }
    if (func_0017F158(cAppMan::TheAppMan->Unknown730) == 2) {
        return;
    }
    cAppMan::TheAppMan->Unknown724->SetDrawLayer(0x13);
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
        Unknown08->textCentred(scale, 320.0f, y, appText(0xEAF));
    } else {
        D_00337FE8.Colour.A = 1.0f;
        D_00337FE8.Colour.R = 0.2f;
        D_00337FE8.Colour.G = 1.0f;
        D_00337FE8.Colour.B = 0.2f;
        drawNumber(this, Unknown30, 0x60, 320.0f, 215.0f, Unknown34, 0.0f);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", updateOverlay__20cPopAsyncLoadOverlay);
#ifdef SKIP_ASM
void cPopAsyncLoadOverlay::updateOverlay()
{
    Unknown2C++;
}
#endif

INCLUDE_ASM("ui/overlayman", renderBack__20cPopAsyncLoadOverlay);
#ifdef SKIP_ASM
void cPopAsyncLoadOverlay::renderBack()
{
    cAppMan::TheAppMan->Unknown724->SetDrawLayer(0x13);
    cFont* font = cAppMan::TheAppMan->Unknown60;
    float width =
        600.0f - font->textExtent(LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0x175), 0, 1.0f);
    D_00337FE8.Colour.A = 1.0f;
    D_00337FE8.Colour.R = 1.0f;
    D_00337FE8.Colour.G = 1.0f;
    D_00337FE8.Colour.B = 1.0f;
    font->textShadowed(1.0f, width, 440.0f,
                        LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0x175));
    fSin(Unknown2C * (1.0f / 120.0f) * EA::Math::kPi);
    D_00337FE8.Colour.A = 1.0f;
    D_00337FE8.Colour.R = 1.0f;
    D_00337FE8.Colour.G = 1.0f;
    D_00337FE8.Colour.B = 1.0f;
}
#endif

INCLUDE_ASM("ui/overlayman", renderFront__20cPopAsyncLoadOverlay);
#ifdef SKIP_ASM
void cPopAsyncLoadOverlay::renderFront()
{
}
#endif

INCLUDE_ASM("ui/overlayman", onShow__17cPopFinishOverlayi);
#ifdef SKIP_ASM
void cPopFinishOverlay::onShow(int arg)
{
    if (arg < 0) {
        arg = 0;
    }
    Entries[arg].Unknown04 = 8;
    Entries[arg].Unknown08 = true;
    Entries[arg].Unknown38 = 0.0f;
}
#endif

INCLUDE_ASM("ui/overlayman", onHide__17cPopFinishOverlayi);
#ifdef SKIP_ASM
void cPopFinishOverlay::onHide(int arg)
{
    gpBXAudio->ClearAndPurge(0);
}
#endif

INCLUDE_ASM("ui/overlayman", updateOverlay__17cPopFinishOverlay);
#ifdef SKIP_ASM
void cPopFinishOverlay::updateOverlay()
{
    if (cAppMan::TheAppMan->Unknown730->Unknown38->func_001A77F8()) {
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
                    cBoarder* boarder = reinterpret_cast<cBoarder*>(cAppMan::TheAppMan->Unknown730->func_00181D40(i)->Unknown14);
                    int score = boarder->Unknown5820.Unknown74.Unknown7C;
                    if (!(static_cast<float>(boarder->Unknown418) <= 0.0f)) {
                        usprintf(Entries[i].Unknown16, "%d", score);
                        const tAIUnknownRoster* roster = D_0032B390.getRoster();
                        if (roster->Count < 2) {
                            switch (getShowoffMedal(score, roster->Unknown31C)) {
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
                    cBoarder* boarder = reinterpret_cast<cBoarder*>(cAppMan::TheAppMan->Unknown730->func_00181D40(i)->Unknown14);
                    Entries[i].Unknown00 = true;
                    formatRaceTime(boarder->func_0011F2A0(), Entries[i].Unknown16);
                    break;
                }
                case 2:
                case 4: {
                    if (D_0032B390.Roster.Unknown320 == 2 || (D_0032B390.Roster.Unknown320 == 4 && D_0032B390.getHeat() == 2)) {
                        Entries[i].Unknown00 = true;
                    }
                    cBoarder* boarder = reinterpret_cast<cBoarder*>(cAppMan::TheAppMan->Unknown730->func_00181D40(i)->Unknown14);
                    int place = boarder->Unknown110;
                    int medal = getRaceMedal(place);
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
                    formatRaceTime(boarder->func_0011F2A0(), Entries[i].Unknown16);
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

INCLUDE_ASM("ui/overlayman", renderBack__17cPopFinishOverlay);
#ifdef SKIP_ASM
void cPopFinishOverlay::renderBack()
{
    if (cAppMan::TheAppMan->Unknown730->Unknown38->func_001A77F8()) {
        return;
    }
    if (cAppMan::TheAppMan->Unknown730->Unknown38->getReplayOverlay()->Flags) {
        return;
    }
    int view = cAppMan::TheAppMan->Unknown730->CurrentView;
    if (Entries[view].Unknown04 > 0) {
        return;
    }
    Entries[view].Unknown38 += 0.05f;
    if (Entries[view].Unknown38 > 1.0f) {
        Entries[view].Unknown38 = 1.0f;
    }
    cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
    graphics->SetPixelTest(0, 2, 0.0f);
    graphics->SetBlendMode(3);
    graphics->SetDrawLayer(0xD);
    if (Entries[view].Unknown00) {
        D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        D_00337FE8.scaleAlpha(Entries[view].Unknown38);
        if (Entries[view].Unknown10 != -1) {
            float y = 217.0f;
            if (D_0032B390.Options.Unknown16B8 == 3) {
                y = 211.0f;
            }
            drawPicture(Entries[view].Unknown10, 72.0f, y, 0, 1.3f, 1.3f);
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", renderFront__17cPopFinishOverlay);
#ifdef SKIP_ASM
void cPopFinishOverlay::renderFront()
{
    // Descriptive name: the race time of each view.
    static int times[2];
    int view = cAppMan::TheAppMan->Unknown730->CurrentView;
    if (Entries[view].Unknown04 > 0) {
        return;
    }
    tAIUnknownRoster* roster = D_0032B390.getRoster();
    if (roster->Unknown320 == 7 && Entries[view].Unknown0C) {
        D_00337FE8.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        D_00337FE8.scaleAlpha(Entries[view].Unknown38);
        if (Entries[view].Unknown38 != 0.0f) {
            cAppMan::TheAppMan->Unknown724->SetDrawLayer(7);
        }
        Unknown08->textCentred(2.1f, 320.0f, 158.0f, appText(0xE43));
        times[view] = reinterpret_cast<cBoarder*>(cAppMan::TheAppMan->Unknown730->func_00181D40(view)->Unknown14)->getRaceTime();
        unsigned short score[24];
        func_001A6C90(times[view], score);
        D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        D_00337FE8.scaleAlpha(Entries[view].Unknown38);
        Unknown08->textRight(1.05f, 305.0f, 220.0f, score);
        D_0032B390.getRecords(2, roster->Unknown31C);
        int difference = times[view] - roster->Unknown32C;
        unsigned short text[24];
        func_001A6C90(difference, text);
        if (difference >= 0) {
            D_00337FE8.setColour(tARGB(1.0f, 1.0f, 0.0f, 0.0f));
            unsigned short plus[24];
            usprintf(plus, "+%s", text);
            D_00337FE8.scaleAlpha(Entries[view].Unknown38);
            Unknown08->textShadowed(0.90000004f, 335.0f, 223.0f, plus);
        } else {
            D_00337FE8.setColour(tARGB(1.0f, 0.0f, 1.0f, 0.0f));
            D_00337FE8.scaleAlpha(Entries[view].Unknown38);
            Unknown08->textShadowed(0.90000004f, 335.0f, 223.0f, text);
        }
        return;
    }
    if (!Entries[view].Unknown00) {
        D_00337FE8.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        D_00337FE8.scaleAlpha(Entries[view].Unknown38);
        cBoarder* boarder = reinterpret_cast<cBoarder*>(cAppMan::TheAppMan->Unknown730->func_00181D28()->Unknown14);
        if (boarder->Unknown418 <= 0) {
            Unknown08->textCentred(2.1f, 320.0f, 225.0f, appText(0xE5B));
        } else {
            Unknown08->textCentred(2.1f, 320.0f, 225.0f, appText(0xE43));
        }
    } else if (Entries[view].Unknown14[0]) {
        unsigned short text[24];
        D_00337FE8.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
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
        usprintf(text, "%c%s %s", Entries[view].Unknown14[0], appText(suffix), appText(0xE4F));
        float scale = 2.0f;
        if (D_0032B390.Options.Unknown16B8 == 3) {
            scale = 1.76f;
        }
        Unknown08->textShadowed(scale, 175.0f, 225.0f, text);
    }
    if (Entries[view].Unknown16[0]) {
        D_00337FE8.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        D_00337FE8.scaleAlpha(Entries[view].Unknown38);
        Unknown08->textCentred(1.0f, 320.0f, 185.0f, Entries[view].Unknown16);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", renderBack__17cBlackFadeOverlay);
#ifdef SKIP_ASM
// Darkens or lightens the view while its rider asks for it, in a replay only for the riders the replay has.
void cBlackFadeOverlay::renderBack()
{
    cGame* game = cAppMan::TheAppMan->Unknown730;
    tGameView& view = game->Views[game->CurrentView];
    cBoarder* rider = reinterpret_cast<cBoarder*>(view.Unknown14);
    if (rider->Unknown44C > 0.0f) {
        cReplay* replay = game->Unknown40;
        if (!replay || !replay->isPlayback() || replay->isCameraTarget(rider)) {
            cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
            graphics->SetDrawLayer(0xB);
            graphics->SetTexture(-1, 0);
            graphics->SetBlendMode(3);
            D_00337FE8.Colour.A = rider->Unknown44C;
            D_00337FE8.Colour.R = 1.0f;
            D_00337FE8.Colour.G = 1.0f;
            D_00337FE8.Colour.B = 1.0f;
            graphics->SetDepthMask(0);
            D_00337FE8.drawRect(0.0f, 0.0f, 640.0f, 480.0f);
            graphics->SetDepthMask(1);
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
        MEM_fill(gResultsRiders[i].Unknown08, 0, sizeof gResultsRiders[i].Unknown08);
        gResultsRiders[i].Unknown00 = i;
    }
    Unknown44 = 1;
}
#endif

INCLUDE_ASM("ui/overlayman", onShow__19cRaceResultsOverlayi);
#ifdef SKIP_ASM
void cRaceResultsOverlay::onShow(int arg)
{
    cSaveOverlay::onShow(arg);
    clear();
    MEM_fill(Unknown20, 0, sizeof(Unknown20));
    UnknownE8 = 0;
    int i;
    for (i = 0; i < 4; i++) {
        MEM_fill(gResultsRiders[i].Unknown08, 0, sizeof(gResultsRiders[i].Unknown08));
        UnknownD0[i] = -1;
        gResultsRiders[i].Unknown04 = 0;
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
        gResultsRowColours[i] = kResultsColourNone;
    }
    for (i = 0; i < 8; i++) {
        gResultsColumnColours[i] = kResultsColourNone;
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
    gpBXAudio->SayResultsScreen();
}
#endif

INCLUDE_ASM("ui/overlayman", onHide__19cRaceResultsOverlayi);
#ifdef SKIP_ASM
void cRaceResultsOverlay::onHide(int arg)
{
    gpBXAudio->ClearAndPurge(0);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001AF950__19cRaceResultsOverlay);
#ifdef SKIP_ASM
// 95.4%, see doc/problematic_functions.md
void cRaceResultsOverlay::func_001AF950()
{
    setRowLayout(static_cast<tOverlayPicture*>(cBackdropOverlay::getOverlayPicture(0x37))->Unknown08 + 10.0f + 7.0f + 23.0f + 39.0f, 18.0f);
    setColumnX(0, 81.0f);
    setColumnWidth(0, 83.0f);
    setColumnWidth(1, 128.0f);
    setColumnWidth(2, 200.0f);
    setColumnWidth(3, 90.0f);
    cResultsOverlay::Unknown50 = 1;
    setColumnAlign(0, kResultsAlignLeft);
    setColumnAlign(1, kResultsAlignLeft);
    setColumnAlign(2, kResultsAlignLeft);
    setColumnAlign(3, kResultsAlignRight);
    setColumnHeader(0, appText(0xE75));
    setColumnHeader(1, appText(0xE5D));
    setColumnHeader(2, appText(0xE5C));
    setColumnHeader(3, appText(0xE61));
    cResultsOverlay::Unknown08 = 4;
    cResultsOverlay::Unknown04 = D_0032B390.Roster.Count;
    tAIUnknownRoster* roster = D_0032B390.getRoster();
    tAIUnknown3264* results = D_0032B390.getResults();
    int i;
    int type = D_0032B390.getHeat();
    setTitle(D_003384B0[type]);
    if (type == 2) {
        cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(0, appText(0x18D));
        cResultsOverlay::Unknown34++;
        if (!D_0032B390.getPoints(D_0032B390.getSlotId(0))) {
            cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(2, appText(0x191));
            cResultsOverlay::Unknown34++;
        }
        cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(1, appText(0x190));
        cResultsOverlay::Unknown34++;
        cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(4, appText(0x193));
        cResultsOverlay::Unknown34++;
        if (!D_0032B390.getPoints(D_0032B390.getSlotId(0))) {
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
            copyText(Unknown20, appText(0x19C));
        } else {
            if (D_0032B390.getHeat() == 2) {
                if (D_0032B390.getPoints(D_0032B390.getSlotId(0)) > 0) {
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
            copyText(Unknown20, message);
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
        usprintf(text, "%d%s", place, appText(suffix));
        setColumnText(0, i, text);
        if (roster->Entries[entry].Unknown65 == -1) {
            gResultsRowColours[i] = kResultsColourNone;
            setColumnText(1, i, (gRiderRecords + roster->Entries[entry].Unknown38)->Unknown04);
            setColumnText(2, i, "");
            formatRaceTime(results->Unknown18[entry], getColumnText(3, i));
        } else {
            gResultsRowColours[i] = kResultsColourYellow;
            setColumnText(1, i, roster->Entries[entry].Name);
            setColumnText(2, i, "");
            formatRaceTime(results->Unknown18[entry], getColumnText(3, i));
        }
        if (UnknownC4 && roster->Entries[entry].Unknown65 >= 0) {
            Unknown1C = getRaceMedal(i);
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
    float top = static_cast<tOverlayPicture*>(cBackdropOverlay::getOverlayPicture(0x37))->Unknown08 + 10.0f;
    if (D_0032B390.countPlayers() == 1) {
        setRowLayout(top + 7.0f + 23.0f + 39.0f, 18.0f);
    } else {
        setRowLayout(top + 7.0f + 23.0f + 39.0f + 8.0f, 16.0f);
    }
    if (D_0032B390.countPlayers() == 1) {
        setColumnX(0, 81.0f);
        cResultsOverlay::Unknown50 = 1;
        setColumnWidth(0, 83.0f);
        setColumnWidth(1, 128.0f);
        setColumnWidth(2, 200.0f);
        setColumnWidth(3, 90.0f);
        setColumnAlign(0, kResultsAlignLeft);
        setColumnAlign(1, kResultsAlignLeft);
        setColumnAlign(2, kResultsAlignLeft);
        setColumnAlign(3, kResultsAlignRight);
        setColumnHeader(0, appText(0xE75));
        setColumnHeader(1, appText(0xE5D));
        setColumnHeader(2, appText(0xE5C));
        setColumnHeader(3, appText(0xE61));
        cResultsOverlay::Unknown08 = 4;
    } else {
        setColumnX(0, 50.0f);
        cResultsOverlay::Unknown50 = 1;
        setColumnWidth(0, 83.0f);
        setColumnWidth(1, 128.0f);
        setColumnWidth(2, 120.0f);
        setColumnWidth(3, 110.0f);
        setColumnWidth(4, 90.0f);
        setColumnAlign(0, kResultsAlignLeft);
        setColumnAlign(1, kResultsAlignLeft);
        setColumnAlign(2, kResultsAlignLeft);
        setColumnAlign(3, kResultsAlignLeft);
        setColumnAlign(4, kResultsAlignRight);
        setColumnHeader(0, appText(0xE75));
        setColumnHeader(1, appText(0xE5D));
        setColumnHeader(4, appText(0xE61));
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
    setTitle(appText(0xE57));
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
        usprintf(text, "%d%s", place, appText(suffix));
        setColumnText(0, i, text);
        if (roster->Entries[entry].Unknown65 == -1) {
            gResultsRowColours[i] = kResultsColourNone;
        } else {
            gResultsRowColours[i] = kResultsColourYellow;
        }
        setColumnText(1, i, roster->Entries[entry].Name);
        if (D_0032B390.countPlayers() == 1) {
            formatRaceTime(results->Unknown18[entry], getColumnText(3, i));
        } else {
            formatRaceTime(results->Unknown18[entry], getColumnText(4, i));
        }
        if (UnknownC4 && roster->Entries[entry].Unknown65 >= 0) {
            Unknown1C = getRaceMedal(i);
            func_001B1BA8();
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B07F8__19cRaceResultsOverlay);
#ifdef SKIP_ASM
void cRaceResultsOverlay::func_001B07F8()
{
    setRowLayout(static_cast<tOverlayPicture*>(getOverlayPicture(0x37))->Unknown08 + 50.0f + 7.0f + 23.0f + 39.0f, 3.0f);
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
    setTitle(appText(0xE9C));
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B0998__19cRaceResultsOverlayP13tResultsRider);
#ifdef SKIP_ASM
int cRaceResultsOverlay::func_001B0998(tResultsRider* rider)
{
    int group = rider->Unknown04;
    tAIUnknownTable* table = &D_0032B390;
    int entry = table->findEntry(rider->Unknown00);
    int index = table->Roster.Entries[entry].Index;
    tAIUnknown3294* stats = &table->getResults()->Unknown30[index];
    setColumnText(group, 0, appText(0xDC4));
    setColumnText(group, 1, appText(0x1F6));
    setColumnText(group, 2, appText(0x1FB));
    setColumnText(group, 3, appText(0x1FC));
    setColumnText(group, 4, appText(0x1FE));
    setColumnText(group, 5, appText(0x1FA));
    group++;
    setColumnText(group, 0, stats->Unknown7C);
    setColumnText(group, 1, stats->Unknown00 / 180);
    setColumnText(group, 2, stats->Unknown04 / 360);
    setColumnText(group, 3, stats->Unknown08);
    setColumnText(group, 4, stats->Unknown0C);
    formatRaceTime(EA::Math::floatToInt(stats->Unknown5C * 100.0f), getColumnText(group, 5));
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
        gResultsRowColours[i] = kResultsColourNone;
    }
    for (i = 0; i < 8; i++) {
        gResultsColumnColours[i] = kResultsColourNone;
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
        if (D_0032B390.getPoints(D_0032B390.getSlotId(0)) > 0) {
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
        const tAIUnknown3294& stats = *D_0032B390.Unknown3264.getRecord(roster->Entries[D_0032B390.findEntry(i)].Index);
        gGenTrickName(gResultsRiders[i].Unknown08, &stats.Unknown74);
    }
    cResultsOverlay::Unknown08 = roster->Count * 3;
    setTitle(appText(0xE56));
    if (roster->Count == 1) {
        Unknown1C = getShowoffMedal(D_0032B390.Unknown3264.getRecord(0)->Unknown7C, roster->Unknown31C);
        if (roster->Unknown320 == 5) {
            func_001B1BA8();
        }
        setRowLayout(140.0f, 3.0f);
        setColumnX(0, 191.0f);
    } else {
        int best = -1;
        setRowLayout(140.0f, 3.0f);
        setColumnX(0, 20.0f);
        for (i = 0; i < roster->Count; i++) {
            const tAIUnknown3294& stats = *D_0032B390.Unknown3264.getRecord(roster->Entries[D_0032B390.findEntry(i)].Index);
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
                    gResultsColumnColours[1] = kResultsColourYellow;
                    break;
                case 1:
                    gResultsColumnColours[4] = kResultsColourYellow;
                    break;
                }
            }
        } else {
            UnknownE8 = 0;
        }
    }
    gResultsRiders[0].Unknown04 = 0;
    gResultsRiders[1].Unknown04 = 3;
    gResultsRowColours[0] = kResultsColourYellow;
    cResultsOverlay::Unknown04 = func_001B0998(&gResultsRiders[0]);
    if (D_0032B390.countPlayers() == 2) {
        func_001B0998(&gResultsRiders[1]);
    }
    if (roster->Count == 1) {
        setColumnWidth(0, 160.0f);
        setColumnWidth(1, 90.0f);
        setColumnWidth(2, 32.0f);
        setColumnWidth(3, 160.0f);
        setColumnWidth(4, 90.0f);
        setColumnWidth(5, 32.0f);
        setColumnAlign(0, kResultsAlignLeft);
        setColumnAlign(1, kResultsAlignRight);
        setColumnAlign(2, kResultsAlignRight);
        setColumnAlign(3, kResultsAlignLeft);
        setColumnAlign(4, kResultsAlignRight);
        setColumnAlign(5, kResultsAlignRight);
    } else {
        setColumnWidth(0, 140.0f);
        setColumnWidth(1, 113.0f);
        setColumnWidth(2, 32.0f);
        setColumnWidth(3, 140.0f);
        setColumnWidth(4, 113.0f);
        setColumnWidth(5, 32.0f);
        setColumnAlign(0, kResultsAlignLeft);
        setColumnAlign(1, kResultsAlignRight);
        setColumnAlign(2, kResultsAlignRight);
        setColumnAlign(3, kResultsAlignLeft);
        setColumnAlign(4, kResultsAlignRight);
        setColumnAlign(5, kResultsAlignRight);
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
    int entry = D_0032B390.findEntry(rider->Unknown00);
    int index = D_0032B390.Roster.Entries[entry].Index;
    tAIUnknown3264* results = &D_0032B390.Unknown3264;
    tAIUnknown3294* stats = &results->Unknown30[index];
    setColumnText(group, line++, appText(0xDE6));
    setColumnText(group, line++, appText(0x1F8));
    setColumnText(group, line++, appText(0x202));
    setColumnText(group, line++, appText(0x203));
    setColumnText(group, line++, appText(0x1FA));
    setColumnText(group, line++, appText(0x1F7));
    setColumnText(group, line++, appText(0x1FD));
    setColumnText(group, line++, appText(0x1FF));
    setColumnText(group, line++, "");
    setColumnText(group, line++, appText(0x201));
    line = first;
    group++;
    setColumnText(group, line++, stats->Unknown7C);
    char speed[16];
    strcpy(speed, "");
    if (D_0032B390.Options.Unknown1678) {
        sprintf(speed, "%d%s", static_cast<int>(stats->Unknown68 / stats->Unknown6C * 0.621f), " mph");
    } else {
        sprintf(speed, "%d%s", static_cast<int>(stats->Unknown68 / stats->Unknown6C), " km/h");
    }
    setColumnText(group, line++, speed);
    setColumnText(group, line++, stats->Unknown10);
    setColumnText(group, line++, stats->Unknown1C);
    formatRaceTime(EA::Math::floatToInt(stats->Unknown5C * 100.0f), getColumnText(group, line++));
    formatRaceTime(EA::Math::floatToInt(stats->Unknown50 * 100.0f), getColumnText(group, line++));
    formatRaceTime(EA::Math::floatToInt(stats->Unknown54 * 100.0f), getColumnText(group, line++));
    formatRaceTime(EA::Math::floatToInt(stats->Unknown58 * 100.0f), getColumnText(group, line++));
    setColumnText(group, line++, "");
    formatRaceTime(D_0032B390.Unknown3264.Unknown18[D_0032B390.Roster.Entries[entry].Index], getColumnText(group, line++));
    return line;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B16F0__19cRaceResultsOverlay);
#ifdef SKIP_ASM
// 96.7%, see doc/problematic_functions.md
void cRaceResultsOverlay::func_001B16F0()
{
    cResultsOverlay::Unknown44 = 0;
    setRowLayout(static_cast<tOverlayPicture*>(cBackdropOverlay::getOverlayPicture(0x37))->Unknown08 + 10.0f + 7.0f + 23.0f + 39.0f, 3.0f);
    int i;
    int rows = cResultsOverlay::Unknown04;
    for (i = 0; i < rows; i++) {
        gResultsRowColours[i] = kResultsColourNone;
    }
    for (i = 0; i < 8; i++) {
        gResultsColumnColours[i] = kResultsColourNone;
    }
    cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(0, appText(0xDB6));
    cResultsOverlay::Unknown34++;
    cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(2, appText(0x191));
    cResultsOverlay::Unknown34++;
    cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(1, appText(0x190));
    cResultsOverlay::Unknown34++;
    cResultsOverlay::Entries[cResultsOverlay::Unknown34].Set(3, appText(0x18E));
    cResultsOverlay::Unknown34++;
    setTitle(appText(0xE46));
    if (D_0032B390.Roster.Count == 1) {
        setColumnX(0, 192.0f);
        cResultsOverlay::Unknown08 = 2;
    } else {
        setColumnX(0, 70.0f);
        cResultsOverlay::Unknown08 = 5;
    }
    gResultsRiders[0].Unknown04 = 0;
    gResultsRiders[1].Unknown04 = 3;
    if (D_0032B390.Roster.Count == 1) {
        cResultsOverlay::Unknown04 = func_001B1278(&gResultsRiders[0], 1);
        setColumnWidth(0, 160.0f);
        setColumnWidth(1, 90.0f);
        setColumnWidth(2, 40.0f);
        setColumnWidth(3, 160.0f);
        setColumnWidth(4, 90.0f);
    } else {
        cResultsOverlay::Unknown04 = func_001B1278(&gResultsRiders[0], 1);
        func_001B1278(&gResultsRiders[1], 1);
        setColumnWidth(0, 151.0f);
        setColumnWidth(1, 80.0f);
        setColumnWidth(2, 30.0f);
        setColumnWidth(3, 151.0f);
        setColumnWidth(4, 80.0f);
    }
    setColumnAlign(0, kResultsAlignLeft);
    setColumnAlign(1, kResultsAlignRight);
    setColumnAlign(2, kResultsAlignCentre);
    setColumnAlign(3, kResultsAlignLeft);
    setColumnAlign(4, kResultsAlignRight);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B1AA8__19cRaceResultsOverlay);
#ifdef SKIP_ASM
void cRaceResultsOverlay::func_001B1AA8()
{
    Unknown44 = 0;
    setRowLayout(142.0f, 3.0f);
    setColumnX(0, 131.0f);
    setColumnX(1, 400.0f);
    setTitle(appText(0xE47));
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
    int place = D_0032B390.getMedal(roster->Unknown320, roster->Unknown31C);
    if (place == 3) {
        copyText(Unknown20, none);
    } else if (place < Unknown1C) {
        copyText(Unknown20, better);
    } else if (Unknown1C == 0) {
        copyText(Unknown20, best);
    } else {
        copyText(Unknown20, worse);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", renderBack__19cRaceResultsOverlay);
#ifdef SKIP_ASM
void cRaceResultsOverlay::renderBack()
{
    if (cBackdropOverlay::Unknown328[0]) {
        cSaveOverlay::drawPromptMessage();
        return;
    }
    if (Unknown430 == 2) {
        func_001CF628();
        return;
    }
    if (D_0032B390.Roster.Unknown320 == 2) {
        drawHeader(460.0f);
    } else if (D_0032B390.Roster.Unknown320 == 3) {
        drawHeader(460.0f);
    } else if (D_0032B390.Roster.Unknown320 == 5) {
        drawHeader(460.0f);
    } else if (D_0032B390.Roster.Unknown320 == 7) {
        drawHeader(380.0f);
    } else {
        drawHeader(460.0f);
    }
    cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
    if (UnknownC8) {
        if (D_0032B390.Roster.Count == 2) {
            func_001AB028();
            if (UnknownE8) {
                graphics->SetDrawLayer(7);
                D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
                if (cResultsOverlay::Unknown3C) {
                    D_00337FE8.scaleAlpha(cBackdropOverlay::Unknown70);
                } else {
                    D_00337FE8.scaleAlpha(cBackdropOverlay::Unknown70 * 0.3f);
                }
                for (int i = 0; i < UnknownE8; i++) {
                    cSaveOverlay::drawPicture(0x29, D_00390810[UnknownD0[i]], 114.0f, 0, 0.67f, 0.67f);
                }
            }
        }
        if (Unknown1C != 3) {
            graphics->SetDrawLayer(7);
            D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
            if (cResultsOverlay::Unknown3C) {
                D_00337FE8.scaleAlpha(cBackdropOverlay::Unknown70);
            } else {
                D_00337FE8.scaleAlpha(cBackdropOverlay::Unknown70 * 0.3f);
            }
            cSaveOverlay::drawPicture(D_00390828[Unknown1C], 166.0f, 112.0f, 0, 0.67f, 0.67f);
        }
    } else if (UnknownC4) {
        graphics->SetDrawLayer(0xF);
        float y = 130.0f;
        for (int i = 0; i < 3; i++) {
            if (Unknown1C == i) {
                D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
                D_00337FE8.scaleAlpha(cBackdropOverlay::Unknown70);
                if (cResultsOverlay::Unknown3C) {
                    D_00337FE8.scaleAlpha(0.7f);
                }
                cSaveOverlay::drawPicture(D_00390828[i], gResultsColumnPositions[0] - 5.0f, y, 8, 0.55f, 0.55f);
            }
            y += 37.0f;
        }
    } else if (D_0032B390.Roster.Unknown320 == 1 && D_0032B390.Roster.Count == 2) {
        func_001AB028();
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B2158__19cRaceResultsOverlayP13tResultsRiderffffi);
#ifdef SKIP_ASM
void cRaceResultsOverlay::func_001B2158(tResultsRider* rider, float x, float y, float width, float height, int align)
{
    cUnknown195FF0 text;
    const unsigned short* title = appText(0x1F9);
    text.setFont(cScreenOverlay::Unknown04);
    text.init();
    text.setScale(0.83f, 0.83f);
    if (cAppMan::TheAppMan->Unknown58 == kLanguageGerman && cResultsOverlay::Unknown48) {
        text.setScale(0.747f, 0.747f);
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
    D_00337FE8.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
    D_00337FE8.scaleAlpha(cBackdropOverlay::Unknown70);
    if (UnknownC8 && D_0032B390.Roster.Count == 1) {
        cScreenOverlay::Unknown08->textShadowed(0.66f, titleLeft - 25.0f, y, title);
    } else {
        cScreenOverlay::Unknown08->textShadowed(0.66f, titleLeft, y, title);
    }
    text.setRect(left, top, width, height);
    text.addText(rider->Unknown08);
    text.wrapText(0);
    text.draw(-1, 0);
}
#endif

INCLUDE_ASM("ui/overlayman", renderFront__19cRaceResultsOverlay);
#ifdef SKIP_ASM
// 99.4%, see doc/problematic_functions.md
void cRaceResultsOverlay::renderFront()
{
    if (cBackdropOverlay::Unknown328[0]) {
        return;
    }
    if (Unknown430 == 2) {
        func_001CF628();
        return;
    }
    cResultsOverlay::renderFront();
    tAIUnknown3264* results = D_0032B390.getResults();
    tAIUnknownRoster* roster = D_0032B390.getRoster();
    D_00337FE8.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
    D_00337FE8.scaleAlpha(cBackdropOverlay::Unknown70);
    if (UnknownC8) {
        if (roster->Count == 1) {
            cScreenOverlay::Unknown08->textShadowed(0.7f, 226.0f, 122.0f,
                                                     roster->Entries[D_0032B390.findEntry(0)].Name);
            func_001B2158(&gResultsRiders[0], 191.0f, 293.0f, 322.0f, 90.0f, 0);
        } else {
            cScreenOverlay::Unknown08->textShadowed(0.64f, 78.0f, 122.0f,
                                                     roster->Entries[D_0032B390.findEntry(0)].Name);
            cScreenOverlay::Unknown08->textShadowed(0.64f, 363.0f, 122.0f,
                                                     roster->Entries[D_0032B390.findEntry(1)].Name);
            func_001B2158(&gResultsRiders[0], 108.0f, 273.0f, 165.0f, 90.0f, 2);
            func_001B2158(&gResultsRiders[1], 303.0f, 273.0f, 165.0f, 90.0f, 0);
        }
    }
    if (roster->Unknown320 == 1) {
        D_00337FE8.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        D_00337FE8.scaleAlpha(cBackdropOverlay::Unknown70);
        if (roster->Count == 1) {
            cScreenOverlay::Unknown08->textShadowed(0.7f, 192.0f, 122.0f,
                                                     roster->Entries[D_0032B390.findEntry(0)].Name);
        } else {
            cScreenOverlay::Unknown08->textShadowed(0.7f, 70.0f, 122.0f,
                                                     roster->Entries[D_0032B390.findEntry(0)].Name);
            cScreenOverlay::Unknown08->textShadowed(0.7f, 330.0f, 122.0f,
                                                     roster->Entries[D_0032B390.findEntry(1)].Name);
        }
    }
    if (roster->Unknown320 == 4 || roster->Unknown320 == 2) {
        D_00337FE8.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        D_00337FE8.scaleAlpha(cBackdropOverlay::Unknown70);
        if (D_0032B390.countPlayers() == 2) {
            cScreenOverlay::Unknown08->textShadowed(0.65f, gResultsColumnPositions[2] + 35.0f, gResultsRowPositions[0] - 45.0f,
                                                     appText(0xE5C));
            unsigned short text[16];
            formatText(text, appText(0xDDE), roster->Entries[D_0032B390.findEntry(0)].Name);
            cScreenOverlay::Unknown04->textShadowed(0.6f, gResultsColumnPositions[2], gResultsRowPositions[0] - 23.0f, text);
            formatText(text, appText(0xDDE), roster->Entries[D_0032B390.findEntry(1)].Name);
            cScreenOverlay::Unknown04->textShadowed(0.6f, gResultsColumnPositions[3], gResultsRowPositions[0] - 23.0f, text);
        }
        D_00338214 += 1.0f;
        if (D_00338214 > 30.0f) {
            D_00338214 = 0.0f;
        }
        float time = D_00338214 / 2.5f;
        for (int i = 0; i < cResultsOverlay::Unknown04; i++) {
            int entry = results->Unknown00[i];
            if (roster->Entries[entry].Unknown65 == -1) {
                func_001A91C8(gResultsColumnPositions[2], gResultsRowPositions[i] + 3.0f, results->Unknown30[entry].UnknownA4[0], results->Unknown30[entry].UnknownAC[0], time);
                if (D_0032B390.countPlayers() == 2) {
                    func_001A91C8(gResultsColumnPositions[3], gResultsRowPositions[i] + 3.0f, results->Unknown30[entry].UnknownA4[1], results->Unknown30[entry].UnknownAC[1], time);
                }
                D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
                D_00337FE8.scaleAlpha(cBackdropOverlay::Unknown70);
            } else {
                D_00337FE8.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
                D_00337FE8.scaleAlpha(cBackdropOverlay::Unknown70);
            }
        }
    }
    if (roster->Unknown320 == 7) {
        int i = 0;
        D_00337FE8.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        D_00337FE8.scaleAlpha(cBackdropOverlay::Unknown70);
        cScreenOverlay::Unknown08->textShadowed(0.76f, 40.0f, 175.0f, appText(0xE5D));
        cScreenOverlay::Unknown08->textShadowed(0.76f, 200.0f, 175.0f, appText(0xEAE));
        cScreenOverlay::Unknown08->textShadowed(0.76f, 320.0f, 175.0f, appText(0xE61));
        cScreenOverlay::Unknown08->textShadowed(0.76f, 430.0f, 175.0f, appText(0xE9B));
        int differences[2] = { -1, -1 };
        for (; i < D_0032B390.countPlayers(); i++) {
            D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
            D_00337FE8.scaleAlpha(cBackdropOverlay::Unknown70);
            float y = i * 25.0f + 200.0f;
            int entry = D_0032B390.Unknown3264.Unknown00[i];
            cScreenOverlay::Unknown04->textShadowed(0.92f, 40.0f, y, roster->Entries[entry].Name);
            cScreenOverlay::Unknown04->textShadowed(0.92f, 200.0f, y,
                                                     (gRiderRecords + roster->Entries[entry].Unknown38)->Unknown04);
            unsigned short text[24];
            int time = D_0032B390.Unknown3264.Unknown18[entry];
            func_001A6C90(time, text);
            cScreenOverlay::Unknown04->textShadowed(0.92f, 320.0f, y, text);
            differences[i] = time - D_0032B390.Roster.Unknown32C;
            if (differences[i] < 0) {
                D_00337FE8.setColour(tARGB(1.0f, 0.0f, 1.0f, 0.0f));
            } else {
                D_00337FE8.setColour(tARGB(1.0f, 1.0f, 0.0f, 0.0f));
            }
            D_00337FE8.scaleAlpha(cBackdropOverlay::Unknown70);
            unsigned short difference[16];
            func_001A6C90(differences[i], difference);
            cScreenOverlay::Unknown04->textShadowed(0.92f, 430.0f, i * 25.0f + 200.0f, difference);
        }
        cUnknown195FF0 message;
        message.setFont(cScreenOverlay::Unknown04);
        message.init();
        message.setScale(0.8f, 0.8f);
        message.TextColour = tVec4F(1.0f, 0.953f, 0.729f, 0.106f);
        message.AlphaScale = cBackdropOverlay::Unknown70;
        message.setRect(115.0f, 300.0f, 340.0f, 60.0f);
        if (differences[0] < 0 || (D_0032B390.countPlayers() == 2 && differences[1] < 0)) {
            message.addText(appText(0xC76));
            message.wrapText(0);
            message.draw(-1, 0);
        } else {
            message.addText(appText(0xC77));
            message.wrapText(0);
            message.draw(-1, 0);
        }
    }
    if (Unknown20[0]) {
        cUnknown195FF0 message;
        message.setFont(cScreenOverlay::Unknown04);
        message.init();
        message.TextColour = tVec4F(1.0f, 0.953f, 0.729f, 0.106f);
        message.AlphaScale = cBackdropOverlay::Unknown70;
        message.setScale(0.8f, 0.8f);
        if (UnknownC4 || UnknownC8) {
            message.setRect(70.0f, 375.0f, 340.0f, 60.0f);
        } else {
            message.setRect(70.0f, 360.0f, 340.0f, 60.0f);
        }
        message.addText(Unknown20);
        message.wrapText(0);
        message.draw(-1, 0);
    }
}
#endif

INCLUDE_RODATA("ui/overlayman", D_0038E448);

INCLUDE_ASM("ui/overlayman", updateOverlay__19cRaceResultsOverlay);
#ifdef SKIP_ASM
void cRaceResultsOverlay::updateOverlay()
{
    cResultsOverlay::updateOverlay();
    if (cAppMan::TheAppMan->Unknown730->Unknown1C->Unknown4F8) {
        cResultsOverlay::Unknown34 = 0;
    } else {
        cResultsOverlay::Unknown34 = Unknown10;
    }
    if (Unknown430 == 2) {
        update();
        if (isManagerDone()) {
            if (isManagerSaved()) {
                D_0032B390.applyOptions();
                D_0032B390.func_00161840();
                D_0032B390.Unknown3260 = 2;
                cAppMan::TheAppMan->Unknown730->Unknown54 = 1;
            } else {
                Unknown430 = 0;
            }
            ManagerLoseState();
            return;
        }
    } else if (Unknown328[0] != 0) {
        int result = getMessageAnswer(-1);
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
            TitleText = 0x1C4;
            ManagerGainState();
            writeSetSize(0x27D4);
            writeSetFileType(1);
            ManagerStart();
            return;
        }
        D_0032B390.applyOptions();
        D_0032B390.func_00161840();
        D_0032B390.Unknown3260 = 2;
        cAppMan::TheAppMan->Unknown730->Unknown54 = 1;
    } else {
        int buttons = getPressed(-1);
        if (buttons == 0 || cResultsOverlay::Unknown34 <= 0) {
            return;
        }
        if (buttons & 0x800) {
            func_001A8668();
            switch (Entries[cResultsOverlay::Unknown38].Unknown00) {
            case 0:
                cAppMan::TheAppMan->Unknown730->Unknown38->hideOverlay(1, -1);
                if (D_0032B390.Roster.Unknown320 == 1) {
                    D_0032B390.Unknown3818 = kGameMode1;
                    D_0032B390.Unknown381C = D_0032B390.countPlayers();
                    cAppMan::TheAppMan->Unknown730->Unknown38->getSelectNextVenueOverlay()->func_001BDD88(true);
                    cAppMan::TheAppMan->Unknown730->Unknown38->showOverlay(0x10, -1);
                } else if (D_0032B390.Roster.Unknown320 == 5) {
                    if (D_0032B390.getPoints(D_0032B390.getSlotId(0)) > 0) {
                        cAppMan::TheAppMan->Unknown730->Unknown38->getSelectNextEventOverlay()->func_001BDA30(false);
                        cAppMan::TheAppMan->Unknown730->Unknown38->getSelectNextVenueOverlay()->func_001BDD88(false);
                        cAppMan::TheAppMan->Unknown730->Unknown38->showOverlay(0xF, -1);
                    } else {
                        cAppMan::TheAppMan->Unknown730->Unknown38->getSelectNextEventOverlay()->func_001BDA30(true);
                        cAppMan::TheAppMan->Unknown730->Unknown38->getSelectNextVenueOverlay()->func_001BDD88(false);
                        cAppMan::TheAppMan->Unknown730->Unknown38->showOverlay(0x11, -1);
                    }
                } else if (D_0032B390.Roster.Unknown320 == 4) {
                    if (D_0032B390.getHeat() == 2) {
                        if (D_0032B390.getPoints(D_0032B390.getSlotId(0)) > 0) {
                            cAppMan::TheAppMan->Unknown730->Unknown38->getSelectNextVenueOverlay()->func_001BDD88(false);
                            cAppMan::TheAppMan->Unknown730->Unknown38->getSelectNextEventOverlay()->func_001BDA30(false);
                            cAppMan::TheAppMan->Unknown730->Unknown38->showOverlay(0xF, -1);
                        } else {
                            cAppMan::TheAppMan->Unknown730->Unknown38->getSelectNextEventOverlay()->func_001BDA30(true);
                            cAppMan::TheAppMan->Unknown730->Unknown38->getSelectNextVenueOverlay()->func_001BDD88(false);
                            cAppMan::TheAppMan->Unknown730->Unknown38->showOverlay(0x11, -1);
                        }
                    } else {
                        cAppMan::TheAppMan->Unknown730->Unknown1C->func_00113BB0();
                    }
                } else {
                    cAppMan::TheAppMan->Unknown730->Unknown38->getSelectNextEventOverlay()->func_001BDA30(true);
                    cAppMan::TheAppMan->Unknown730->Unknown38->getSelectNextVenueOverlay()->func_001BDD88(false);
                    cAppMan::TheAppMan->Unknown730->Unknown38->showOverlay(0x11, -1);
                }
                break;
            case 1:
                cAppMan::TheAppMan->Unknown730->Unknown1C->func_00113BE0();
                break;
            case 2:
                cAppMan::TheAppMan->Unknown730->Unknown1C->func_00113BC0();
                break;
            case 5:
                cAppMan::TheAppMan->Unknown730->Unknown1C->endRestart();
                break;
            case 3:
                if (D_0032B390.takeSoundOptions()) {
                    Unknown430 = 1;
                    cSaveOverlay::setMessage(appText(0x1BC), 0, appText(0x1D6), appText(0x188), appText(0x154));
                } else {
                    Unknown430 = 0;
                    cSaveOverlay::setMessage(appText(0x146), 0, appText(0x1D6), 0, appText(0x188));
                }
                break;
            case 4:
                cAppMan::TheAppMan->Unknown730->Unknown38->hideOverlay(1, -1);
                cAppMan::TheAppMan->Unknown730->Unknown38->showOverlay(0xB, -1);
                break;
            }
        } else if (buttons & 0x20001) {
            playMoveSound();
            cResultsOverlay::Unknown38--;
            if (cResultsOverlay::Unknown38 < 0) {
                cResultsOverlay::Unknown38 = cResultsOverlay::Unknown34 - 1;
            }
        } else if (buttons & 0x40002) {
            playMoveSound();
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

INCLUDE_ASM("ui/overlayman", onShow__20cViewHiScoresOverlayi);
#ifdef SKIP_ASM
void cViewHiScoresOverlay::onShow(int arg)
{
    cBackdropOverlay::onShow(arg);
    clear();
    cResultsOverlay::Unknown38 = 0;
    cResultsOverlay::Unknown34 = 0;
    setRowLayout(static_cast<tOverlayPicture*>(getOverlayPicture(0x37))->Unknown08 + 10.0f + 7.0f + 23.0f + 39.0f, 3.0f);
    gResultsColumnPositions[0] = 131.0f;
    gResultsColumnPositions[1] = 214.0f;
    gResultsColumnPositions[2] = 342.0f;
    gResultsColumnPositions[3] = 415.0f;
    gResultsColumnPositions[4] = 505.0f;
    gResultsColumnAlign[0] = kResultsAlignLeft;
    gResultsColumnAlign[1] = kResultsAlignLeft;
    gResultsColumnAlign[2] = kResultsAlignLeft;
    gResultsColumnAlign[3] = kResultsAlignRight;
    for (int i = 0; i < 16; i++) {
        gResultsRowColours[i] = kResultsColourNone;
    }
    for (int i = 0; i < 8; i++) {
        gResultsColumnColours[i] = kResultsColourNone;
    }
    tAIUnknownRoster* roster = D_0032B390.getRoster();
    if (roster->Unknown320 != 7) {
        setColumnHeader(0, appText(0xE5F));
        setColumnHeader(1, appText(0xE5D));
        setColumnHeader(2, appText(0x1CD));
        setColumnHeader(3, appText(0xE61));
    }
    int mode = roster->Unknown320;
    cResultsOverlay::Unknown08 = 4;
    tAIUnknownCoursePart* part = 0;
    switch (mode) {
    case 3:
    case 5:
        part = D_0032B390.getRecords(1, D_0032B390.Roster.Unknown31C);
        formatText(D_0033C9C0, D_003384C0[1], part->Count);
        break;
    case 2:
    case 4:
    case 9:
        part = D_0032B390.getRecords(0, D_0032B390.Roster.Unknown31C);
        formatText(D_0033C9C0, D_003384C0[0], part->Count);
        break;
    }
    cResultsOverlay::Unknown04 = part->Count;
    if (part->Unknown6C) {
        setColumnHeader(3, appText(0xE61));
    } else {
        setColumnHeader(3, appText(0xE5E));
    }
    for (int i = 0; i < 8; i++) {
        gResultsColumnColours[i] = kResultsColourNone;
    }
    for (int i = 0; i < part->Count; i++) {
        tAIUnknownCourseEntry* entry = &part->Entries[i];
        gResultsRowColours[i] = kResultsColourNone;
        setColumnText(0, i, i + 1);
        setColumnText(1, i, entry->Unknown00);
        setColumnText(2, i, (gRiderRecords + entry->Unknown0C)->Unknown04);
        if (part->Unknown6C) {
            formatRaceTime(entry->Unknown10, getColumnText(3, i));
        } else {
            setColumnText(3, i, entry->Unknown10);
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", renderBack__20cViewHiScoresOverlay);
#ifdef SKIP_ASM
void cViewHiScoresOverlay::renderBack()
{
    drawHeader(460.0f);
    const unsigned short* text = appText(0x1D7);
    bool flag = true;
    drawMenu(600.0f, 430.0f, 3, 0, 0.73f, &text, 1, -1, 0x73, 1, 1, &flag);
}
#endif

INCLUDE_ASM("ui/overlayman", updateOverlay__20cViewHiScoresOverlay);
#ifdef SKIP_ASM
void cViewHiScoresOverlay::updateOverlay()
{
    cResultsOverlay::updateOverlay();
    int buttons = getPressed(-1);
    if (buttons != 0 && (buttons & 0x20) != 0) {
        func_001A8668();
        cAppMan::TheAppMan->Unknown730->Unknown38->hideOverlay(0xB, -1);
        cAppMan::TheAppMan->Unknown730->Unknown38->showOverlay(1, -1);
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
        widenText(Unknown118[i], "No points");
    }
}
#endif

INCLUDE_ASM("ui/overlayman", onShow__16cNextRaceOverlayi);
#ifdef SKIP_ASM
void cNextRaceOverlay::onShow(int arg)
{
    cBackdropOverlay::onShow(arg);
    clear();
    cResultsOverlay::Unknown38 = 0;
    cResultsOverlay::Unknown34 = 0;
    Entries[0].Set(0, appText(0x18D));
    for (int i = 0; i < 16; i++) {
        gResultsRowColours[i] = kResultsColourNone;
    }
    for (int i = 0; i < 8; i++) {
        gResultsColumnColours[i] = kResultsColourNone;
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
    gpBXAudio->SayNextRace();
}
#endif

INCLUDE_ASM("ui/overlayman", onHide__16cNextRaceOverlayi);
#ifdef SKIP_ASM
void cNextRaceOverlay::onHide(int arg)
{
    gpBXAudio->ClearAndPurge(0);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B4250__16cNextRaceOverlay);
#ifdef SKIP_ASM
void cNextRaceOverlay::func_001B4250()
{
    if (D_0032B390.countPlayers() == 1) {
        setRowLayout(137.0f, 23.0f);
        setColumnX(0, 131.0f);
        setColumnWidth(0, 128.0f);
        setColumnWidth(1, 175.0f);
        setColumnAlign(0, kResultsAlignLeft);
        setColumnAlign(1, kResultsAlignLeft);
        Unknown08 = 2;
    } else {
        setRowLayout(142.0f, 29.0f);
        setColumnX(0, 116.0f);
        setColumnWidth(0, 128.0f);
        setColumnWidth(1, 175.0f);
        setColumnWidth(2, 175.0f);
        setColumnAlign(0, kResultsAlignLeft);
        setColumnAlign(1, kResultsAlignLeft);
        setColumnAlign(2, kResultsAlignLeft);
        Unknown08 = 3;
    }
    Unknown054[0] = 0;
    tAIUnknownRoster* roster = D_0032B390.getRoster();
    if (roster->Unknown320 == 2 || roster->Unknown320 == 9) {
        setTitle(appText(0x207));
        Unknown114 = appText(0x1C5);
    } else {
        int index = D_0032B390.getHeat();
        setTitle(D_00338290[index]);
        Unknown114 = appText(D_00390838[index]);
    }
    int line = 0;
    Unknown04 = roster->Count - D_0032B390.countPlayers();
    for (int i = 0; i < roster->Count; i++) {
        if (roster->Entries[i].Unknown65 == -1) {
            setColumnText(0, line, roster->Entries[i].Name);
            gResultsRowColours[line] = kResultsColourNone;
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
    setColumnX(0, 131.0f);
    setColumnX(1, 410.0f);
    Unknown08 = 1;
    Unknown04 = 0;
    tAIUnknownCourseEntry* entry = D_0032B390.getRecords(1, roster->Unknown31C)->Entries;
    formatText(Unknown054, appText(0xE3F), entry->Unknown10);
    Unknown1D8 = 1;
    Unknown1DC = 50.0f;
    if (roster->Unknown320 == 3) {
        setTitle(appText(0xE67));
        if (D_0032B390.Roster.Count == 1) {
            Unknown114 = appText(0x1C6);
        } else {
            Unknown114 = appText(0x1C7);
            Unknown1D8 = 0;
            Unknown1DC = 148.0f;
        }
    } else {
        setTitle(appText(0xE6E));
        Unknown114 = appText(0x1D4);
    }
    tAIUnknownRoster* roster2 = D_0032B390.getRoster();
    int course = roster2->Unknown31C;
    const unsigned short* format = appText(0x185);
    if (roster2->Unknown320 == 3 && roster2->Unknown31C == 6) {
        sprintf(text, "%d", 800000);
        formatText(Unknown118[0], format, text);
        sprintf(text, "%d", 500000);
        formatText(Unknown118[1], format, text);
        sprintf(text, "%d", 250000);
        formatText(Unknown118[2], format, text);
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
            formatText(Unknown118[i], format, points[i]);
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B4890__16cNextRaceOverlay);
#ifdef SKIP_ASM
void cNextRaceOverlay::func_001B4890()
{
    tAIUnknownCourseEntry* entry = D_0032B390.getRecords(2, D_0032B390.Roster.Unknown31C)->Entries;
    formatRaceTime(entry->Unknown10, Unknown1E0);
    widenText(Unknown208, entry->Unknown00);
    tAIUnknown331EA8* rider = &gRiderRecords[entry->Unknown0C];
    widenText(Unknown230, rider->Unknown04);
    setTitle(appText(0xE96));
    Unknown114 = appText(0xC75);
}
#endif

INCLUDE_ASM("ui/overlayman", renderBack__16cNextRaceOverlay);
#ifdef SKIP_ASM
void cNextRaceOverlay::renderBack()
{
    float saved = cBackdropOverlay::Unknown50;
    int mode = D_0032B390.Roster.Unknown320;
    cBackdropOverlay::Unknown50 = 0.8f;
    if (mode == 5 || mode == 3) {
        drawHeader(460.0f);
        D_00337FE8.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        D_00337FE8.scaleAlpha(Unknown70);
        drawPicture(0x2E, Unknown1DC, 150.0f, 0, 2.0f, 2.0f);
        D_00337FE8.setColour(tARGB(1.0f, 1.0f, 0.471f, 0.039f));
        D_00337FE8.scaleAlpha(Unknown70);
        drawPicture(0x2E, Unknown1DC, 215.0f, 0, 2.0f, 2.0f);
        D_00337FE8.setColour(tARGB(1.0f, 1.0f, 0.0f, 0.0f));
        D_00337FE8.scaleAlpha(Unknown70);
        drawPicture(0x2E, Unknown1DC, 280.0f, 0, 2.0f, 2.0f);
    } else if (mode == 7) {
        drawHeader(410.0f);
    } else {
        drawHeader(460.0f);
    }
    tAIUnknownRoster* roster = D_0032B390.getRoster();
    if (mode == 4 || mode == 2) {
        int line = 0;
        for (int i = 0; i < roster->Count; i++) {
            if (roster->Entries[i].Unknown65 == -1) {
                int time = roster->Entries[i].Unknown20[D_0032B390.findEntry(0)].Unknown0;
                int unknown = roster->Entries[i].Unknown20[D_0032B390.findEntry(0)].Unknown2;
                func_001A8FA0(gResultsColumnPositions[1], gResultsRowPositions[line] + 3.0f, time, unknown);
                if (D_0032B390.countPlayers() == 2) {
                    time = roster->Entries[i].Unknown20[D_0032B390.findEntry(1)].Unknown0;
                    unknown = roster->Entries[i].Unknown20[D_0032B390.findEntry(1)].Unknown2;
                    func_001A8FA0(gResultsColumnPositions[2], gResultsRowPositions[line] + 3.0f, time, unknown);
                }
                line++;
            }
        }
    }
    if (Unknown1D8) {
        D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        D_00337FE8.scaleAlpha(Unknown70);
        float y = 189.0f;
        for (int i = 0; i < 3; i++) {
            drawPicture(D_00390848[i], 426.0f, y, 0, 0.6f, 0.6f);
            y += 40.0f;
        }
    }
    cBackdropOverlay::Unknown50 = saved;
}
#endif

INCLUDE_ASM("ui/overlayman", renderFront__16cNextRaceOverlay);
#ifdef SKIP_ASM
void cNextRaceOverlay::renderFront()
{
    tAIUnknownRoster* roster = D_0032B390.getRoster();
    float top = (480.0f - Unknown2C) * 0.5f + static_cast<tOverlayPicture*>(getOverlayPicture(0x37))->Unknown08;
    int mode = roster->Unknown320;
    if (mode == 7) {
        D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        D_00337FE8.Colour.A = Unknown70;
        cScreenOverlay::Unknown08->textShadowed(0.8f, 117.0f, top + 90.0f,
                                                 reinterpret_cast<const char*>(D_0032B390.getPlayerName(D_0032B390.getSlotId(0))));
        cScreenOverlay::Unknown08->textShadowed(0.85f, 117.0f, top + 120.0f,
                                                 (gRiderRecords + D_0032B390.getRiderId(D_0032B390.getSlotId(0)))->Unknown04);
        if (D_0032B390.countPlayers() == 2) {
            cScreenOverlay::Unknown08->textShadowed(0.8f, 330.0f, top + 90.0f,
                                                     reinterpret_cast<const char*>(D_0032B390.getPlayerName(D_0032B390.getSlotId(1))));
            cScreenOverlay::Unknown08->textShadowed(0.85f, 330.0f, top + 120.0f,
                                                     (gRiderRecords + D_0032B390.getRiderId(D_0032B390.getSlotId(1)))->Unknown04);
        }
        D_00337FE8.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        D_00337FE8.Colour.A = Unknown70;
        if (cAppMan::TheAppMan->Unknown58 == kLanguageGerman) {
            cScreenOverlay::Unknown08->textShadowed(0.75f, 47.0f, top + 170.0f, appText(0xEA2));
        } else {
            cScreenOverlay::Unknown08->textShadowed(0.75f, 117.0f, top + 170.0f, appText(0xEA2));
        }
        cScreenOverlay::Unknown08->textShadowed(0.75f, 345.0f, top + 170.0f, appText(0xEA3));
        cScreenOverlay::Unknown08->textShadowed(0.75f, 480.0f, top + 170.0f, appText(0xEA4));
        D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        D_00337FE8.Colour.A = Unknown70;
        cScreenOverlay::Unknown04->textShadowed(0.92f, 117.0f, top + 200.0f, Unknown1E0);
        cScreenOverlay::Unknown04->textShadowed(0.92f, 345.0f, top + 200.0f, Unknown208);
        cScreenOverlay::Unknown04->textShadowed(0.92f, 480.0f, top + 200.0f, Unknown230);
    }
    if (mode == 4 || mode == 5) {
        cResultsOverlay::Unknown48 = 1;
    }
    if (mode == 4 || mode == 2) {
        D_00337FE8.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        D_00337FE8.scaleAlpha(Unknown70);
        cScreenOverlay::Unknown08->textShadowed(0.76f, gResultsColumnPositions[0], gResultsRowPositions[0] - 48.0f, appText(0xE60));
        if (D_0032B390.countPlayers() == 1) {
            cScreenOverlay::Unknown08->textShadowed(0.76f, gResultsColumnPositions[1], gResultsRowPositions[0] - 48.0f, appText(0xE5C));
            unsigned short text[16];
            formatText(text, appText(0xEB7), roster->Entries[D_0032B390.findEntry(0)].Name);
            cScreenOverlay::Unknown08->textShadowed(0.47f, gResultsColumnPositions[1], gResultsRowPositions[0] - 23.0f, text);
        } else {
            cScreenOverlay::Unknown08->textShadowed(0.76f, gResultsColumnPositions[1] + 65.0f, gResultsRowPositions[0] - 48.0f,
                                                     appText(0xE5C));
            unsigned short text[16];
            formatText(text, appText(0xEB7), roster->Entries[D_0032B390.findEntry(0)].Name);
            cScreenOverlay::Unknown08->textShadowed(0.47f, gResultsColumnPositions[1], gResultsRowPositions[0] - 23.0f, text);
            formatText(text, appText(0xEB7), roster->Entries[D_0032B390.findEntry(1)].Name);
            cScreenOverlay::Unknown08->textShadowed(0.47f, gResultsColumnPositions[2], gResultsRowPositions[0] - 23.0f, text);
        }
    }
    cResultsOverlay::renderFront();
    if (Unknown054[0] && mode != 7) {
        D_00337FE8.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        D_00337FE8.scaleAlpha(Unknown70);
        cScreenOverlay::Unknown08->textShadowed(0.7f, 116.0f, 118.0f, Unknown054);
    }
    cUnknown195FF0 text;
    text.setFont(cScreenOverlay::Unknown04);
    text.init();
    text.setScale(0.88f, 0.88f);
    text.TextColour = tVec4F(1.0f, 0.953f, 0.729f, 0.106f);
    text.AlphaScale = Unknown70;
    if (mode == 5 || mode == 3) {
        text.setRect(116.0f, 346.0f, 380.0f, 100.0f);
    } else if (mode == 7) {
        text.setRect(116.0f, 320.0f, 380.0f, 100.0f);
    } else {
        text.setRect(116.0f, 352.0f, 380.0f, 100.0f);
    }
    text.addText(Unknown114);
    text.wrapText(0);
    text.draw(-1, 0);
    if (mode == 5 || mode == 3) {
        float scale = 0.92f;
        const unsigned short* line0 = appText(0x204);
        const unsigned short* line1 = appText(0x205);
        const unsigned short* line2 = appText(0x206);
        D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        D_00337FE8.scaleAlpha(Unknown70);
        float x = Unknown1DC + 60.0f;
        if (cAppMan::TheAppMan->Unknown58 == kLanguageGerman) {
            scale = 0.828f;
        }
        cScreenOverlay::Unknown04->textShadowed(scale, x, 170.0f, line0);
        cScreenOverlay::Unknown04->textShadowed(scale, x, 235.0f, line1);
        cScreenOverlay::Unknown04->textShadowed(scale, x, 300.0f, line2);
    }
    if (Unknown1D8) {
        D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        D_00337FE8.scaleAlpha(Unknown70);
        float y = 194.0f;
        for (int i = 0; i < 3; i++) {
            cScreenOverlay::Unknown04->textShadowed(0.92f, 486.0f, y, Unknown118[i]);
            y += 40.0f;
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", updateOverlay__16cNextRaceOverlay);
#ifdef SKIP_ASM
void cNextRaceOverlay::updateOverlay()
{
    cResultsOverlay::updateOverlay();
    if (cAppMan::TheAppMan->Unknown730->Unknown1C->Unknown4F8 == 0) {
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
    KindPictures[0] = 0x58;
    KindPictures[1] = 0x59;
    KindPictures[2] = -1;
    KindPictures[3] = 0x5A;
    KindPictures[4] = 0x5B;
    KindPictures[5] = 0x5C;
    KindPictures[6] = 0x5D;
    KindPictures[7] = -1;
    KindPictures[8] = 0x5F;
    KindPictures[9] = 0x5E;
}
#endif

INCLUDE_ASM("ui/overlayman", func_001B5BF8__16cUnlockedOverlayii);
#ifdef SKIP_ASM
// Descriptive name: textTable. The application's text table. Retail reads the table before the call that gives the id; with
// the member read in place, or appText(), it is read after it (func_001B5BF8 falls to about 90%).
inline cUnknownTextTable* textTable()
{
    return static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50);
}

void cUnlockedOverlay::func_001B5BF8(int kind, int slot)
{
    int count = UnlockCounts[slot][kind];
    if (count >= 2) {
        formatText(gResultsText[0][NumLines], D_00338240[kind], count);
        LinePictures[NumLines] = KindPictures[kind];
        NumLines++;
    } else if (count > 0) {
        if (kind == 3) {
            formatText(gResultsText[0][NumLines], D_00338268[kind], UnlockCounts[slot][kind], (gRiderRecords + LastUnlocks[slot][kind])->Unknown04);
            LinePictures[NumLines] = KindPictures[kind];
            NumLines++;
        } else if (kind == 2) {
            if (LastUnlocks[slot][kind] == 6) {
                formatText(gResultsText[0][NumLines], D_00338268[kind], UnlockCounts[slot][kind], LOCALE_getstr(textTable(), D_0032B390.func_0016B650(6)));
                LinePictures[NumLines] = 0x58;
                NumLines++;
            } else if (LastUnlocks[slot][kind] == 7) {
                formatText(gResultsText[0][NumLines], D_00338268[kind], UnlockCounts[slot][kind], LOCALE_getstr(textTable(), D_0032B390.func_0016B650(7)));
                LinePictures[NumLines] = -1;
                NumLines++;
            }
        } else if (kind == 0 || kind == 1) {
            formatText(gResultsText[0][NumLines], D_00338268[kind], UnlockCounts[slot][kind], LOCALE_getstr(textTable(), D_0032B390.func_0016B650(LastUnlocks[slot][kind])));
            LinePictures[NumLines] = KindPictures[kind];
            NumLines++;
        } else if (kind == 5) {
            int rank = reinterpret_cast<tAIUnknownSlotInfo*>(D_0032B390.func_00163F18(D_0032B390.getSlotId(slot)))->countCompletePages();
            formatText(gResultsText[0][NumLines], D_00338268[kind], UnlockCounts[slot][kind], rank);
            LinePictures[NumLines] = KindPictures[kind];
            NumLines++;
        } else {
            formatText(gResultsText[0][NumLines], D_00338268[kind], UnlockCounts[slot][kind]);
            LinePictures[NumLines] = KindPictures[kind];
            NumLines++;
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", onShow__16cUnlockedOverlayi);
#ifdef SKIP_ASM
// 99.4%, see doc/problematic_functions.md
void cUnlockedOverlay::onShow(int arg)
{
    int i;
    clear();
    cResultsOverlay::Unknown38 = 0;
    cResultsOverlay::Unknown34 = 0;
    Entries[0].Set(0, appText(0x18D));
    for (i = 0; i < 16; i++) {
        gResultsRowColours[i] = kResultsColourWhite;
    }
    for (i = 0; i < 8; i++) {
        gResultsColumnColours[i] = kResultsColourWhite;
    }
    setTitle("");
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
        HasUnlocks[i] = 0;
        for (int kind = 0; kind < 10; kind++) {
            UnlockCounts[i][kind] = 0;
            LastUnlocks[i][kind] = 0;
        }
    }
    for (int i = 0; i < 28; i++) {
        LinePictures[i] = -1;
    }
    for (int i = 0; i < count; i++) {
        int slot = D_0032B390.findSlot(entries[i].Unknown00);
        if (slot <= -1) {
            slot = 0;
        }
        if (entries[i].Unknown04 == 9) {
            UnlockCounts[slot][entries[i].Unknown04] = entries[i].Unknown08;
        } else {
            UnlockCounts[slot][entries[i].Unknown04]++;
        }
        LastUnlocks[slot][entries[i].Unknown04] = entries[i].Unknown08;
        HasUnlocks[slot] = true;
    }
    cResultsOverlay::Unknown04 = 0;
    cResultsOverlay::Unknown08 = 1;
    NumLines = 0;
    for (int slot = 0; slot < 4; slot++) {
        if (HasUnlocks[slot]) {
            func_001B5BF8(5, slot);
            func_001B5BF8(9, slot);
            func_001B5BF8(8, slot);
            func_001B5BF8(4, slot);
            func_001B5BF8(3, slot);
            func_001B5BF8(2, slot);
            func_001B5BF8(1, slot);
            func_001B5BF8(0, slot);
            func_001B5BF8(6, slot);
            Unknown1B0[slot] = D_0032B390.getPlayerName(D_0032B390.getSlotId(slot));
            if (UnlockCounts[slot][5] > 0 || UnlockCounts[slot][4] > 0) {
                Unknown1C0[slot] = (gRiderRecords + D_0032B390.getRiderId(D_0032B390.getSlotId(slot)))->Unknown04;
            }
            if (NumLines > cResultsOverlay::Unknown04) {
                cResultsOverlay::Unknown04 = NumLines;
            }
            NumLines = 7;
        }
    }
    setColumnX(0, 156.0f);
    float height = static_cast<tOverlayPicture*>(getOverlayPicture(0x37))->Unknown08 + 10.0f;
    float spacing = 13.0f;
    if (D_0032B390.countPlayers() == 2) {
        spacing = 10.0f;
    }
    setRowLayout(height + 7.0f + 23.0f + 51.0f, spacing);
    setColumnWidth(0, 280.0f);
    setColumnAlign(0, kResultsAlignLeft);
    Unknown94.reset();
    for (int line = 1; line <= cResultsOverlay::Unknown04; line++) {
        const unsigned short* text = gResultsText[0][line - 1];
        int extra = 0x50;
        if (textLength(text) == 0) {
            extra = 0;
        }
        Unknown94.addRecord(line, line, 1, 0, 0, textLength(text) + extra);
    }
    gpBXAudio->SayUnlocked();
}
#endif

INCLUDE_ASM("ui/overlayman", onHide__16cUnlockedOverlayi);
#ifdef SKIP_ASM
void cUnlockedOverlay::onHide(int arg)
{
    gpBXAudio->ClearAndPurge(0);
}
#endif

INCLUDE_ASM("ui/overlayman", renderBack__16cUnlockedOverlay);
#ifdef SKIP_ASM
void cUnlockedOverlay::renderBack()
{
    drawHeader(460.0f);
    if (D_0032B390.countPlayers() != 2) {
        int last = 1;
        int i;
        for (i = 0; i < cResultsOverlay::Unknown04; i++) {
            if (Unknown94.Step == i + 1) {
                if (LinePictures[i] > 0) {
                    tARGB colour;
                    colour.A = 1.0f;
                    colour.R = 1.0f;
                    colour.G = 1.0f;
                    colour.B = 1.0f;
                    last = 0;
                    D_00337FE8.setColour(colour);
                    drawPicture(LinePictures[i], 44.0f, 160.0f, 0, 1.0f, 1.0f);
                }
            }
        }
        if (Unknown94.Step && last && LinePictures[i - 1] > 0) {
            tARGB colour;
            colour.A = 1.0f;
            colour.R = 1.0f;
            colour.G = 1.0f;
            colour.B = 1.0f;
            D_00337FE8.setColour(colour);
            drawPicture(LinePictures[i - 1], 44.0f, 160.0f, 0, 1.0f, 1.0f);
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", renderFront__16cUnlockedOverlay);
#ifdef SKIP_ASM
void cUnlockedOverlay::renderFront()
{
    float y = static_cast<tOverlayPicture*>(getOverlayPicture(0x37))->Unknown08 + 10.0f + 7.0f + 23.0f + 5.0f;
    D_00337FE8.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
    D_00337FE8.scaleAlpha(Unknown70);
    for (int i = 0; i < 4; i++) {
        if (Unknown1B0[i]) {
            unsigned short name[16];
            unsigned short line[200];
            widenText(name, Unknown1B0[i]);
            usprintf(line, "%s%s", appText(0xDF6), name);
            cScreenOverlay::Unknown08->textShadowed(0.656f, 116.0f, y, line);
            cScreenOverlay::Unknown08->textShadowed(0.8f, 116.0f, y + 28.0f, appText(0xDF7));
            y += 148.0f;
        }
    }
    cUnknown19DEC0 typed;
    typed.func_0019E380(reinterpret_cast<cFont*>(cScreenOverlay::Unknown04));
    typed.setSound(1);
    D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    for (int row = 0; row < cResultsOverlay::Unknown04; row++) {
        if (gResultsText[0][row]) {
            typed.func_0019DF90(0, 0.85f, gResultsColumnPositions[0], gResultsRowPositions[row], gResultsText[0][row], Unknown94.getCount(row + 1), 1, 1);
        }
    }
    if (Unknown1A8 || Unknown1AC) {
        cUnknown195FF0 text;
        text.setFont(cScreenOverlay::Unknown04);
        text.init();
        text.TextColour = tVec4F(1.0f, 1.0f, 1.0f, 1.0f);
        text.setScale(0.85f, 0.85f);
        text.setRect(65.0f, 330.0f, 450.0f, 100.0f);
        if (Unknown1A8) {
            text.addText(appText(0xC9C));
        } else {
            text.addText(appText(0xC9D));
        }
        text.draw(-1, 0);
    }
    if (cResultsOverlay::Unknown34 > 0) {
        const unsigned short* texts[12];
        bool enabled[12];
        for (int i = 0; i < cResultsOverlay::Unknown34; i++) {
            texts[i] = Entries[i].Unknown04;
            enabled[i] = true;
        }
        drawMenu(600.0f, (Unknown2C + 480.0f) * 0.5f - 40.0f, 3, 0, 0.73f, texts, cResultsOverlay::Unknown34,
                 cResultsOverlay::Unknown38, 0x74, 1, 1, enabled);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", updateOverlay__16cUnlockedOverlay);
#ifdef SKIP_ASM
void cUnlockedOverlay::updateOverlay()
{
    cResultsOverlay::updateOverlay();
    if (cAppMan::TheAppMan->Unknown730->Unknown1C->Unknown4F8 == 0) {
        Unknown34 = 1;
    }
    int buttons = getPressed(-1);
    if (buttons != 0 && (buttons & 0x800) != 0) {
        func_001A8668();
        if (Entries[Unknown38].Unknown00 == 0) {
            cAppMan::TheAppMan->Unknown730->Unknown38->hideOverlay(0xD, -1);
            cAppMan::TheAppMan->Unknown730->Unknown38->showOverlay(1, -1);
        }
    }
}
#endif

// The characters of the name entry.
// Descriptive name: NAME_ENTRY_CHARACTERS.
#define NAME_ENTRY_CHARACTERS "ABCDEFGHIJKLMNOPQRSTUVWXYZ1234567890 !()de"

INCLUDE_ASM("ui/overlayman", __21cHiScoreRecordOverlayi);
#ifdef SKIP_ASM
// Retail fills the local array from the string and never reads it: strncpy gets the string itself. The array gives the
// number of characters without the string's end.
cHiScoreRecordOverlay::cHiScoreRecordOverlay()
{
    const char characters[] = NAME_ENTRY_CHARACTERS;
    MEM_fill(gNameEntryCharacters, 0, sizeof(characters) - 1);
    strncpy(gNameEntryCharacters[0], NAME_ENTRY_CHARACTERS, sizeof(characters) - 1);
    cResultsOverlay::Unknown44 = 1;
}
#endif

INCLUDE_ASM("ui/overlayman", onShow__21cHiScoreRecordOverlayi);
#ifdef SKIP_ASM
void cHiScoreRecordOverlay::onShow(int arg)
{
    cBackdropOverlay::onShow(arg);
    clear();
    setRowLayout(static_cast<tOverlayPicture*>(getOverlayPicture(0x37))->Unknown08 + 10.0f + 7.0f + 23.0f + 39.0f, 3.0f);
    setColumnX(0, 131.0f);
    setColumnWidth(0, 83.0f);
    setColumnWidth(1, 128.0f);
    setColumnWidth(2, 73.0f);
    setColumnWidth(3, 90.0f);
    setColumnAlign(0, kResultsAlignLeft);
    setColumnAlign(1, kResultsAlignLeft);
    setColumnAlign(2, kResultsAlignLeft);
    setColumnAlign(3, kResultsAlignRight);
    cResultsOverlay::Unknown08 = 4;
    ReplaceName = true;
    cResultsOverlay::Unknown38 = 0;
    cResultsOverlay::Unknown34 = 0;
    for (int i = 0; i < 16; i++) {
        gResultsRowColours[i] = kResultsColourNone;
    }
    for (int i = 0; i < 8; i++) {
        gResultsColumnColours[i] = kResultsColourNone;
    }
    MEM_fill(Name, 0, 0xB);
    tAIUnknownCoursePart* part = 0;
    switch (D_0032B390.Roster.Unknown320) {
    case 3:
    case 5:
        part = D_0032B390.getRecords(1, D_0032B390.Roster.Unknown31C);
        formatText(D_0033C9C0, D_003384C0[1], part->Count);
        break;
    case 2:
    case 4:
    case 9:
        part = D_0032B390.getRecords(0, D_0032B390.Roster.Unknown31C);
        formatText(D_0033C9C0, D_003384C0[0], part->Count);
        break;
    case 7:
        part = D_0032B390.getRecords(2, D_0032B390.Roster.Unknown31C);
        copyText(D_0033C9C0, appText(0xEA1));
        break;
    }
    cResultsOverlay::Unknown04 = part->Count;
    if (D_0032B390.Roster.Unknown320 != 7) {
        setColumnHeader(0, appText(0xE5F));
        setColumnHeader(1, appText(0xE5D));
        setColumnHeader(2, appText(0x1CD));
        setColumnHeader(3, appText(0xE5E));
    }
    Unknown110 = 0;
    func_001B81B8();
}
#endif

INCLUDE_ASM("ui/overlayman", onHide__21cHiScoreRecordOverlayi);
#ifdef SKIP_ASM
void cHiScoreRecordOverlay::onHide(int arg)
{
    gpBXAudio->ClearAndPurge(0);
}
#endif

INCLUDE_ASM("ui/overlayman", renderBack__21cHiScoreRecordOverlay);
#ifdef SKIP_ASM
void cHiScoreRecordOverlay::renderBack()
{
    int mode = D_0032B390.Roster.Unknown320;
    cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
    if (mode == 7) {
        drawHeader(410.0f);
    } else {
        drawHeader(460.0f);
    }
    graphics->SetBlendMode(3);
    graphics->SetDrawLayer(7);
    char text[2];
    text[0] = gNameEntryCharacters[CursorRow][CursorColumn];
    text[1] = 0;
    cScreenOverlay::Unknown04->textExtent(text, 0, 1.0f);
    D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    if (cResultsOverlay::Unknown3C) {
        D_00337FE8.scaleAlpha(Unknown70 * 0.5f);
    } else {
        D_00337FE8.scaleAlpha(Unknown70 * 0.2f);
    }
    drawPicture(0x36, gNameEntryLeft + 1.0f + CursorColumn * kNameEntryCellWidth, kNameEntryTop + CursorRow * kNameEntryCellHeight - 1.0f, 0x20, 1.12f, 1.1f);
    if (mode == 7) {
        graphics->SetTexture(-1, 0);
        D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        D_00337FE8.scaleAlpha(0.3f);
        D_00337FE8.drawRect(213.0f, 287.0f, 200.0f, 25.0f);
    } else {
        int length = func_002FD260(Name);
        Name[length] = '.';
        Name[length + 1] = 0;
        cScreenOverlay::Unknown04->textExtent(Name, 0, 0.85f);
        Name[length] = 0;
        D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 0.0f));
        if (cResultsOverlay::Unknown3C) {
            D_00337FE8.scaleAlpha(Unknown70);
        } else {
            D_00337FE8.scaleAlpha(Unknown70 * 0.4f);
        }
        drawPicture(0x32, gResultsColumnPositions[1] - 15.0f, Unknown054 + 2.0f, 0, 1.2f, 1.2f);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", renderFront__21cHiScoreRecordOverlay);
#ifdef SKIP_ASM
void cHiScoreRecordOverlay::renderFront()
{
    int mode = D_0032B390.Roster.Unknown320;
    cResultsOverlay::renderFront();
    char text[2];
    memset(text, 0, 2);
    D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    D_00337FE8.scaleAlpha(Unknown70);
    float y = kNameEntryTop;
    for (int row = 0; row < 3; row++) {
        float x = gNameEntryLeft;
        for (int column = 0; column < 14; column++) {
            float width;
            text[0] = gNameEntryCharacters[row][column];
            if (text[0] == 0) {
                break;
            }
            if (text[0] == 'e') {
                width = cScreenOverlay::Unknown04->textExtent(appText(0x112), 0, 0.55f);
                cScreenOverlay::Unknown04->text(x - width * 0.5f, y + 4.0f, appText(0x112), 0.55f);
            } else if (text[0] == 'd') {
                drawPicture(0x32, x - 5.0f, y + 3.0f, 1, 1.23f, 1.23f);
            } else {
                width = cScreenOverlay::Unknown04->textExtent(text, 0, 1.0f);
                cScreenOverlay::Unknown04->text(x - width * 0.5f, y, text, 1.0f);
            }
            x += kNameEntryCellWidth;
        }
        y += kNameEntryCellHeight;
    }
    if (mode == 7) {
        tAIUnknownRoster* roster = D_0032B390.getRoster();
        tAIUnknownCoursePart* part = D_0032B390.getRecords(2, roster->Unknown31C);
        cUnknown195FF0 title;
        title.setFont(cScreenOverlay::Unknown08);
        title.init();
        title.TextColour = tVec4F(1.0f, 0.953f, 0.729f, 0.106f);
        title.setUnknown6C(1);
        title.setAlign(1);
        title.AlphaScale = Unknown70;
        title.setScale(0.7f, 0.7f);
        title.setRect(132.0f, 135.0f, 370.0f, 100.0f);
        unsigned short message[0x100];
        formatText(message, appText(0xEA0));
        title.addText(message);
        title.wrapText(0);
        title.draw(-1, 0);
        D_00337FE8.setColour(tARGB(1.0f, 1.0f, 0.471f, 0.039f));
        D_00337FE8.Colour.A = Unknown70;
        cScreenOverlay::Unknown08->textRight(0.65f, 300.0f, 190.0f, appText(0xE9E));
        cScreenOverlay::Unknown08->textRight(0.65f, 300.0f, 210.0f, appText(0xE9D));
        cScreenOverlay::Unknown08->textRight(0.65f, 300.0f, 230.0f, appText(0xE9F));
        D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        D_00337FE8.Colour.A = Unknown70;
        unsigned short time[24];
        formatRaceTime(part->Entries[0].Unknown10, time);
        cScreenOverlay::Unknown04->textRight(0.9f, 400.0f, 190.0f, time);
        unsigned short best[24];
        formatRaceTime(roster->Unknown32C, best);
        cScreenOverlay::Unknown04->textRight(0.9f, 400.0f, 210.0f, best);
        unsigned short difference[24];
        func_001A6C90(part->Entries[0].Unknown10 - roster->Unknown32C, difference);
        D_00337FE8.setColour(tARGB(1.0f, 0.0f, 1.0f, 0.0f));
        D_00337FE8.Colour.A = Unknown70;
        cScreenOverlay::Unknown04->textRight(0.9f, 400.0f, 230.0f, difference);
        D_00337FE8.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        D_00337FE8.Colour.A = Unknown70;
        cScreenOverlay::Unknown08->textCentred(0.7f, 320.0f, 260.0f, appText(0xE21));
        if (Name[0]) {
            cAppMan::TheAppMan->Unknown724->SetDrawLayer(0x13);
            D_00337FE8.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
            D_00337FE8.scaleAlpha(Unknown70);
            cScreenOverlay::Unknown04->textCentred(1.0f, 320.0f, 290.0f, Name);
        }
    } else if (Name[0]) {
        D_00337FE8.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        D_00337FE8.scaleAlpha(Unknown70);
        cScreenOverlay::Unknown04->textShadowed(0.85f, gResultsColumnPositions[1], Unknown054, Name);
    }
    if (cAppMan::TheAppMan->Unknown730->Unknown1C->Unknown4F8 == 0) {
        D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        D_00337FE8.scaleAlpha(Unknown70);
        const unsigned short* prompt = appText(0x113);
        if (CursorRow == 2 && CursorColumn == 13) {
            prompt = appText(0x18D);
        }
        bool enabled = true;
        cScreenOverlay::Unknown04->textExtent(prompt, 0, 0.73f);
        float height = 430.0f;
        if (mode == 7) {
            height = 405.0f;
        }
        drawMenu(600.0f, height, 3, 0, 0.73f, &prompt, 1, -1, 0x74, 1, 0, &enabled);
    }
    D_00337FE8.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
    D_00337FE8.scaleAlpha(Unknown70);
    if (mode != 7) {
        cScreenOverlay::Unknown08->textCentred(0.7f, 320.0f, 256.0f, appText(0xE20));
        cScreenOverlay::Unknown08->textCentred(0.7f, 320.0f, 280.0f, appText(0xE21));
    }
}
#endif

INCLUDE_ASM("ui/overlayman", updateOverlay__21cHiScoreRecordOverlay);
#ifdef SKIP_ASM
void cHiScoreRecordOverlay::updateOverlay()
{
    cResultsOverlay::updateOverlay();
    int buttons = getPressed(cAppMan::TheAppMan->Unknown730->Unknown38->Unknown0C);
    if (buttons == 0) {
        return;
    }
    if (buttons & 0x20001) {
        playMoveSound();
        CursorRow--;
        if (CursorRow < 0) {
            CursorRow = 2;
        }
        while (gNameEntryCharacters[CursorRow][CursorColumn] == 0) {
            CursorRow--;
        }
    }
    if (buttons & 0x40002) {
        playMoveSound();
        CursorRow = (CursorRow + 1) % 3;
        while (gNameEntryCharacters[CursorRow][CursorColumn] == 0) {
            CursorRow = (CursorRow + 1) % 3;
        }
    }
    if (buttons & 0x100008) {
        playMoveSound();
        CursorColumn--;
        if (CursorColumn < 0) {
            CursorColumn = 13;
        }
        while (gNameEntryCharacters[CursorRow][CursorColumn] == 0) {
            CursorColumn--;
        }
    }
    if (buttons & 0x80004) {
        playMoveSound();
        CursorColumn = (CursorColumn + 1) % 14;
        while (gNameEntryCharacters[CursorRow][CursorColumn] == 0) {
            CursorColumn = (CursorColumn + 1) % 14;
        }
    }
    if (buttons & 0x800) {
        char character = gNameEntryCharacters[CursorRow][CursorColumn];
        func_001A8668();
        if (character == 0x64) {
            playBackSound();
            if (ReplaceName) {
                ReplaceName = false;
            }
            if (NameLength > 0) {
                NameLength--;
                Name[NameLength] = 0;
            }
        } else if (character == 0x65) {
            ReplaceName = true;
            if (func_001B81B8() == 0) {
                int unlocked = 0;
                int count = gNumPrizes;
                const tAIUnknown335400* entries = gPrizes;
                for (int i = 0; i < count; i++) {
                    if (entries[i].Unknown04 != 7) {
                        unlocked++;
                    }
                }
                cAppMan::TheAppMan->Unknown730->Unknown38->hideOverlay(2, -1);
                if (unlocked != 0) {
                    cAppMan::TheAppMan->Unknown730->Unknown38->showOverlay(0xD, -1);
                } else {
                    cAppMan::TheAppMan->Unknown730->Unknown38->showOverlay(1, -1);
                }
            }
        } else {
            if (ReplaceName) {
                ReplaceName = false;
                MEM_fill(Name, 0, 0xB);
                NameLength = 0;
            }
            if (NameLength < 9) {
                Name[NameLength] = character;
                NameLength++;
            } else {
                Name[NameLength - 1] = character;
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
        const char* name = D_0032B390.setPlayerName(cAppMan::TheAppMan->Unknown730->Unknown38->Unknown0C, Name);
        libc__strcpy_newlib_(Name, name);
        libc__strcpy_newlib_((D_0032ECA0 + Unknown110 - 1)->Unknown0C->Unknown00, name);
    }
    int mode = D_0032B390.Roster.Unknown320;
    if (record->Unknown00 < 0) {
        return 0;
    }
    MEM_fill(gResultsText, 0, sizeof(gResultsText));
    cAppMan::TheAppMan->Unknown730->Unknown38->setPad(record->Unknown00);
    for (int i = 0; i < record->Unknown08->Count; i++) {
        tAIUnknownCourseEntry* entry = &part->Entries[i];
        setColumnText(0, i, i + 1);
        if (entry == record->Unknown0C) {
            gResultsRowColours[i] = kResultsColourWhite;
            Unknown054 = gResultsRowPositions[i];
            gpBXAudio->SayNewRecord(i);
            if (ReplaceName) {
                libc__strcpy_newlib_(Name, entry->Unknown00);
                const unsigned short* format = appText(0x114);
                formatText(Unknown070, format, Name);
            }
        } else {
            gResultsRowColours[i] = kResultsColourNone;
            setColumnText(1, i, entry->Unknown00);
        }
        setColumnText(2, i, (gRiderRecords + entry->Unknown0C)->Unknown04);
        if (record->Unknown08->Unknown6C) {
            formatRaceTime(entry->Unknown10, gResultsText[3][i]);
        } else {
            setColumnText(3, i, entry->Unknown10);
        }
        if (mode == 7) {
            setColumnText(0, i, "");
            setColumnText(1, i, "");
            setColumnText(2, i, "");
            setColumnText(3, i, "");
        }
    }
    if (record->Unknown08->Unknown6C) {
        setColumnHeader(3, appText(0xE61));
    } else {
        setColumnHeader(3, appText(0xE5E));
    }
    if (mode == 7) {
        setColumnHeader(3, "");
    }
    CursorRow = 2;
    CursorColumn = 0xD;
    NameLength = func_002FD260(Name);
    Unknown110++;
    return 1;
}
#endif

INCLUDE_ASM("ui/overlayman", renderBack__14cLessonOverlay);
#ifdef SKIP_ASM
void cLessonOverlay::renderBack()
{
    cAppMan::TheAppMan->Unknown730->LessonMan->drawOverlay(this);
}
#endif

INCLUDE_ASM("ui/overlayman", renderBack__24cLessonControllerOverlay);
#ifdef SKIP_ASM
void cLessonControllerOverlay::renderBack()
{
}
#endif

INCLUDE_ASM("ui/overlayman", __12cSaveOverlayi);
#ifdef SKIP_ASM
cSaveOverlay::cSaveOverlay()
{
    TitleText = 0x1C2;
}
#endif

INCLUDE_ASM("ui/overlayman", drawRect__12cSaveOverlayRC5tARGBffff);
#ifdef SKIP_ASM
void cSaveOverlay::drawRect(const tARGB& colour, float x, float y, float width, float height)
{
    cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
    graphics->SetBlendMode(0);
    graphics->SetTexture(-1, 0);
    D_00337FE8.setColour(colour);
    D_00337FE8.drawRect(x, y, width, height);
}
#endif

INCLUDE_ASM("ui/overlayman", drawSaving__12cSaveOverlay);
#ifdef SKIP_ASM
void cSaveOverlay::drawSaving()
{
    cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
    graphics->SetBlendMode(3);
    graphics->SetTexture(-1, 0);
    D_00337FE8.Colour.A = 1.0f;
    D_00337FE8.Colour.R = 1.0f;
    D_00337FE8.Colour.G = 1.0f;
    D_00337FE8.Colour.B = 1.0f;
    drawBackdrop(290.0f, 0xE);
    float height = static_cast<tOverlayPicture*>(getOverlayPicture(0x2A))->Unknown08 * 0.8f;
    float top = 240.0f - height * 0.5f;
    graphics->SetDrawLayer(0xF);
    D_00337FE8.Colour.A = 1.0f;
    D_00337FE8.Colour.R = 1.0f;
    D_00337FE8.Colour.G = 1.0f;
    D_00337FE8.Colour.B = 1.0f;
    float bottom = top + height;
    float left = 104.0f;
    float step = 412.0f / 15.0f;
    func_001A9F80(1, left, top, 412.0f, height);
    graphics->SetDrawLayer(0x10);
    graphics->SetTexture(-1, 0);
    D_00337FE8.setColour(1.0f, 0.0f, 0.0f, 0.0f);
    float x = left + step;
    for (int i = 0; i < 14; i++, x += step) {
        D_00337FE8.drawLine(x, top + 0.5f, x, bottom - 1.0f);
    }
    graphics->SetDrawLayer(0x11);
    if (mProgress > 0.0f) {
        float filled = step * 14.0f * mProgress + step; // named: the match needs it
        D_00337FE8.setColour(0.8f, 0.0f, 0.9f, 0.0f);
        func_001A9F80(1, left - 1.0f, top, filled, height);
    }
    graphics->SetDrawLayer(0x12);
    D_00337FE8.Colour.A = 1.0f;
    D_00337FE8.Colour.R = 1.0f;
    D_00337FE8.Colour.G = 1.0f;
    D_00337FE8.Colour.B = 1.0f;
    func_001A9F80(2, 104.0f, top - 0.5f, 412.0f, height);
    cFont* font = cAppMan::TheAppMan->Unknown60;
    unsigned short message[0x100];
    cUnknown195FF0 text;
    formatText(message, appText(0x1C3), mActiveTitleString);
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
    text.setFont(font);
    text.setRect(left, 144.0f, boxWidth, font->MaxCharHeight);
    text.addText(message);
    text.setAlign(1);
    text.draw(-1, 0);
    func_001D3A88();
}
#endif

INCLUDE_ASM("ui/overlayman", func_001D3A88__12cSaveOverlay);
#ifdef SKIP_ASM
void cSaveOverlay::func_001D3A88()
{
    const unsigned short* message;
    if (mpMemCard->IsRemovable()) {
        message = LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0x15E);
    } else {
        message = LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0xDEB);
    }
    cAppMan::TheAppMan->Unknown724->SetDrawLayer(0x13);
    cUnknown195FF0 text;
    text.setFont(cAppMan::TheAppMan->Unknown60);
    text.setAlign(1);
    text.setRect(128.0f, 312.0f, 384.0f, 96.0f);
    text.addText(message);
    text.TextColour = tVec4F(mFlash, 1.0f, 1.0f, 1.0f);
    text.draw(-1, 0);
}
#endif

INCLUDE_ASM("ui/overlayman", drawSaveScreen__12cSaveOverlay);
#ifdef SKIP_ASM
// y, step and x are each set again for the second part of the screen, as retail shows: 86.4 (the first line) and 288.0
// are both in f24, 36.0 and -2.0 in f26, 448.0 and 420.0 in f25, each kept across calls, and 420.0 is loaded only before
// the last text that uses 448.0. With a variable for each value: 99.5% (step), 99.6% (y), 96.8% (x, one more saved register).
void cSaveOverlay::drawSaveScreen()
{
    drawBackdrop(420.0f, 5);
    drawTitle(appText(TitleText), 0xE, 25.0f);
    tARGB on(1.0f, 1.0f, 1.0f, 1.0f);
    tARGB off(0.5f, 1.0f, 1.0f, 1.0f);
    tARGB selected(1.0f, 1.0f, 0.8203125f, 0.0f);
    tARGB bar(0.7f, 0.15625f, 0.29296875f, 0.78125f);
    if (mState != 7) {
        on = tARGB(1.0f, 0.4f, 0.4f, 0.4f);
        selected = tARGB(0.4f, 1.0f, 0.8203125f, 0.0f);
        bar = tARGB(0.4f, 0.15625f, 0.29296875f, 0.78125f);
    }
    cFont* font = cAppMan::TheAppMan->Unknown60;
    cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
    float y = 480.0f * 0.18f;
    float step = 36.0f; // from one line to the next
    graphics->SetDrawLayer(0xB);
    graphics->SetBlendMode(3);
    graphics->SetTextureClamp(1, 0);
    graphics->SetTexture(-1, 0);
    graphics->SetDrawLayer(0xD);
    D_00337FE8.setColour(on);
    unsigned short line[0x80];
    mpMemCard->GetDeviceName(mSelectedDevice, line, 0x80);
    float width = font->textExtent(line, 0, 1.0f);
    font->textShadowed(1.0f, 320.0f - width * 0.5f, y, line);
    cUnknown195FF0 text;
    text.setFont(font);
    mpMemCard->GetStatus(line);
    width = font->textExtent(line, 0, 1.0f);
    float height = font->MaxCharHeight;
    y = height + y;
    text.setRect(320.0f - width * 0.5f, y + 7.0f, width, height * 3.0f);
    text.addText(line);
    text.setAlign(1);
    text.draw(-1, 0);
    graphics->SetDrawLayer(0xE);
    y = 168.0f;
    for (int i = 0; i < mpMemCard->GetMaxFiles(); i++) {
        unsigned short title[0x100];
        mpMemCard->GetTitleString(i, title);
        if (i == mFileCursor && textLength(title)) {
            graphics->SetDrawLayer(0xA);
            graphics->SetTexture(-1, 0);
            D_00337FE8.setColour(bar);
            D_00337FE8.drawRect(192.0f, y - 480.0f * 0.022f, 640.0f * 0.58f, 36.0f);
            graphics->SetDrawLayer(0xE);
            D_00337FE8.setColour(selected);
        }
        D_00337FE8.setColour(on);
        usprintf(line, "%d", i + 1);
        font->textShadowed(1.0f, 640.0f * 0.32f, y, line);
        font->textShadowed(1.0f, 640.0f * 0.37f, y, title);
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
    D_00337FE8.setColour(cMCOverlayManager::Unknown10 ? on : off);
    font->textShadowed(1.0f, x, chooseY, choose);
    chooseY += step;
    D_00337FE8.setColour(cMCOverlayManager::Unknown1C ? on : off);
    font->textShadowed(1.0f, x, backY, back);
    backY += step;
    D_00337FE8.setColour(cMCOverlayManager::Unknown18 ? on : off);
    font->textShadowed(1.0f, x, eraseY, erase);
    eraseY += step;
    x = 420.0f;
    D_00337FE8.setColour(cMCOverlayManager::Unknown10 ? on : off);
    drawPicture(0x74, x, chooseY, 0, 1.0f, 1.0f);
    D_00337FE8.setColour(on);
    drawPicture(0x73, x, backY, 0, 1.0f, 1.0f);
    D_00337FE8.setColour(cMCOverlayManager::Unknown18 ? on : off);
    drawPicture(0x72, x, eraseY, 0, 1.0f, 1.0f);
    if (mState != 7) {
        graphics->SetBlendMode(3);
        graphics->SetTexture(-1, 0);
        D_00337FE8.setColour(0.8f, 0.0f, 0.0f, 0.0f);
        D_00337FE8.drawRect(0.0f, 0.0f, 640.0f, 480.0f);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", drawQuestion__12cSaveOverlayPCUsT1T1i);
#ifdef SKIP_ASM
// 98.9%, see doc/problematic_functions.md
void cSaveOverlay::drawQuestion(const unsigned short* title, const unsigned short* yes, const unsigned short* no, int flag)
{
    drawBackdrop(300.0f, 0x10);
    cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
    graphics->SetDrawLayer(0x12);
    cFont* font = cAppMan::TheAppMan->Unknown60;
    cUnknown195FF0 text;
    text.setFont(font);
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
    text.setRect(0.0f, 204.0f, width, 120.0f);
    if (title) {
        text.addText(title);
        text.setLineHeight(text.Unknown14 + 4.0f);
    }
    text.setAlign(1);
    text.getNumLines();
    D_00337FE8.Colour.A = 1.0f;
    D_00337FE8.Colour.R = 1.0f;
    D_00337FE8.Colour.G = 1.0f;
    D_00337FE8.Colour.B = 1.0f;
    graphics->SetDrawLayer(0x13);
    graphics->SetBlendMode(2);
    text.draw(-1, 0);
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
        drawPicture(yesPicture, itemX, y, 0, 1.0f, 1.0f);
        D_00337FE8.Colour.A = 1.0f;
        D_00337FE8.Colour.R = 1.0f;
        D_00337FE8.Colour.G = 1.0f;
        D_00337FE8.Colour.B = 1.0f;
        font->textShadowed(1.0f, itemX + 24.0f, 296.0f, yes);
        itemX = x + right;
        drawPicture(noPicture, itemX, y, 0, 1.0f, 1.0f);
        D_00337FE8.Colour.A = 1.0f;
        D_00337FE8.Colour.R = 1.0f;
        D_00337FE8.Colour.G = 1.0f;
        D_00337FE8.Colour.B = 1.0f;
        font->textShadowed(1.0f, itemX + 24.0f, 296.0f, no);
    } else if (yes || no) {
        const unsigned short* prompt = no;
        if (yes) {
            prompt = yes;
        }
        itemX = centre - (font->textExtent(prompt, 0, 1.0f) + 24.0f) * 0.5f;
        drawPicture(yesPicture, itemX, y, 0, 1.0f, 1.0f);
        D_00337FE8.Colour.A = 1.0f;
        D_00337FE8.Colour.R = 1.0f;
        D_00337FE8.Colour.G = 1.0f;
        D_00337FE8.Colour.B = 1.0f;
        font->textShadowed(1.0f, itemX + 24.0f, y + 1.0f, prompt);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", drawMessage__12cSaveOverlayPCUs);
#ifdef SKIP_ASM
void cSaveOverlay::drawMessage(const unsigned short* message)
{
    float width = 0.0f;
    drawBackdrop(300.0f, 0x10);
    cAppMan::TheAppMan->Unknown724->SetDrawLayer(0x12);
    cFont* font = cAppMan::TheAppMan->Unknown60;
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
    text.setFont(font);
    text.setRect(left, top, boxWidth, height);
    text.setAlign(1);
    if (message) {
        text.addText(message);
        text.setLineHeight(text.Unknown14 + 4.0f);
    }
    text.getNumLines();
    D_00337FE8.Colour.A = 1.0f;
    D_00337FE8.Colour.R = 1.0f;
    D_00337FE8.Colour.G = 1.0f;
    D_00337FE8.Colour.B = 1.0f;
    text.draw(-1, 0);
}
#endif

INCLUDE_ASM("ui/overlayman", drawDeviceSelect__12cSaveOverlay);
#ifdef SKIP_ASM
void cSaveOverlay::drawDeviceSelect()
{
    unsigned short name[0x100];
    tARGB bar(0.7f, 0.15625f, 0.29296875f, 0.78125f);
    drawBackdrop(380.0f, 5);
    float y = 96.0f;
    cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
    cFont* font = cAppMan::TheAppMan->Unknown60;
    graphics->SetDrawLayer(0xB);
    graphics->SetBlendMode(3);
    graphics->SetTextureClamp(1, 0);
    graphics->SetTexture(-1, 0);
    font->text(640.0f * 0.06f, 480.0f * 0.04f, appText(TitleText), 1.3f);
    for (int i = 0; i < mpMemCard->GetMaxDevices(); i++) {
        if (i == mSelectedDevice) {
            graphics->SetDrawLayer(0xA);
            graphics->SetTexture(-1, 0);
            D_00337FE8.setColour(bar);
            // a bar in the middle of the screen
            D_00337FE8.drawRect((640.0f - 640.0f * 0.82f) * 0.5f, y - 3.0f, 640.0f * 0.82f, 480.0f * 0.06f);
            graphics->SetDrawLayer(0xE);
            D_00337FE8.setColour(tARGB(0.7f, 0.15625f, 0.29296875f, 0.78125f));
        }
        GetDeviceDisplayString(i, name, 0x100);
        if (mDevices[i].bPluggedIn && mDevices[i].bValid) {
            D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        } else {
            D_00337FE8.setColour(tARGB(1.0f, 0.5f, 0.5f, 0.5f));
        }
        font->textShadowed(1.1f, 96.0f, y, name);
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
    if (mDevices[mSelectedDevice].bPluggedIn && mDevices[mSelectedDevice].bValid) {
        D_00337FE8.setColour(on);
    } else {
        D_00337FE8.setColour(off);
    }
    font->textShadowed(1.0f, x, chooseY, choose);
    D_00337FE8.setColour(on);
    font->textShadowed(1.0f, x, backY, back);
    x -= 28.0f;
    chooseY += -2.0f;
    backY += -2.0f;
    if (mDevices[mSelectedDevice].bPluggedIn && mDevices[mSelectedDevice].bValid) {
        D_00337FE8.setColour(on);
    } else {
        D_00337FE8.setColour(off);
    }
    drawPicture(0x74, x, chooseY, 0, 1.0f, 1.0f);
    D_00337FE8.setColour(on);
    drawPicture(0x73, x, backY, 0, 1.0f, 1.0f);
}
#endif

INCLUDE_ASM("ui/overlayman", OnHighlightNextDevice__12cSaveOverlay);
#ifdef SKIP_ASM
void cSaveOverlay::OnHighlightNextDevice()
{
    if (mSelectedDevice < Unknown218 - 1) {
        playMoveSound();
    }
    cMCOverlayManager::OnHighlightNextDevice();
}
#endif

INCLUDE_ASM("ui/overlayman", OnHighlightPrevDevice__12cSaveOverlay);
#ifdef SKIP_ASM
void cSaveOverlay::OnHighlightPrevDevice()
{
    if (mSelectedDevice > 0) {
        playMoveSound();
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
        playMoveSound();
    }
    cMCOverlayManager::OnHighlightNextFile();
}
#endif

INCLUDE_ASM("ui/overlayman", OnHighlightPrevFile__12cSaveOverlay);
#ifdef SKIP_ASM
void cSaveOverlay::OnHighlightPrevFile()
{
    if (mFileCursor > 0) {
        playMoveSound();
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
    playBackSound();
}
#endif

INCLUDE_ASM("ui/overlayman", onShow__25cPointDistributionOverlayi);
#ifdef SKIP_ASM
void cPointDistributionOverlay::onShow(int arg)
{
    cBackdropOverlay::onShow(arg);
    D_0033D6B0[0] = 0x25;
    D_0033D6B0[1] = 0x27;
    D_0033D6B0[2] = 0x28;
    D_0033D6B0[3] = 0x29;
    int points = D_0032B390.getPoints(D_0032B390.getSlotId(0));
    Unknown430 = 0;
    Unknown444 = 0;
    TimeLeft = 0.0f;
    Unknown438 = points;
    Unknown43C = points;
    D_0032B390.func_00163F10("");
    D_0032B390.Unknown0004 = 0;
    if (D_0032B390.Unknown370C == 1) {
        gpBXAudio->SayPointDistribution(D_0032B390.getRank(D_0032B390.getSlotId(0)));
    }
}
#endif

INCLUDE_ASM("ui/overlayman", onHide__25cPointDistributionOverlayi);
#ifdef SKIP_ASM
void cPointDistributionOverlay::onHide(int arg)
{
    gpBXAudio->ClearAndPurge(0);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001BA300__25cPointDistributionOverlay);
#ifdef SKIP_ASM
int cPointDistributionOverlay::func_001BA300()
{
    if (D_0032B390.Unknown370C == 1) {
        Unknown444 = 1;
        TimeLeft = 5.0f;
    }
    return Unknown444;
}
#endif

INCLUDE_ASM("ui/overlayman", updateOverlay__25cPointDistributionOverlay);
#ifdef SKIP_ASM
void cPointDistributionOverlay::updateOverlay()
{
    int done = 0;
    cBackdropOverlay::updateOverlay();
    if (Unknown430 == 2) {
        update();
        if (!isManagerDone()) {
            return;
        }
        if (isManagerSaved()) {
            D_0032B390.applyOptions();
            done = func_001BA300() == 0;
        }
        Unknown430 = 0;
        ManagerLoseState();
    }
    if (Unknown444) {
        if (TimeLeft > 0.0f && !Unknown328[0]) {
            TimeLeft -= 1.0f / 60.0f;
        }
        if (TimeLeft <= 0.0f) {
            done = 1;
        }
    } else if (Unknown328[0]) {
        int result = getMessageAnswer(-1);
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
            TitleText = 0x1C4;
            ManagerGainState();
            writeSetSize(0x27D4);
            writeSetFileType(1);
            ManagerStart();
        }
    } else {
        int buttons = getPressed(-1);
        if (buttons) {
            if (buttons & 0x20001) {
                func_001A8638();
                SelectedStat--;
                if (SelectedStat < 0) {
                    SelectedStat = 3;
                }
            }
            if (buttons & 0x40002) {
                func_001A8638();
                SelectedStat++;
                if (SelectedStat >= 4) {
                    SelectedStat = 0;
                }
            }
            if (buttons & 0x100008) {
                if (D_0032B390.lowerStat(D_0032B390.getSlotId(0), SelectedStat)) {
                    func_001A8638();
                } else {
                    func_001A8678();
                }
            }
            if (buttons & 0x80004) {
                if (D_0032B390.raiseStat(D_0032B390.getSlotId(0), SelectedStat)) {
                    func_001A8638();
                } else {
                    func_001A8678();
                }
            }
            if ((buttons & 0x800) && !D_0032B390.getPoints(D_0032B390.getSlotId(0))) {
                Unknown430 = 1;
                setMessage(appText(0x1C1), 0, appText(0x1D6), appText(0x188), appText(0x154));
            }
        }
    }
    if (done) {
        cAppMan::TheAppMan->Unknown730->Unknown38->hideOverlay(0xF, -1);
        if (D_0032B390.Unknown370C == 1) {
            D_0032B390.getRank(D_0032B390.getSlotId(0));
            tAIUnknown331EA8* rider = &gRiderRecords[D_0032B390.getRiderId(D_0032B390.getSlotId(0))];
            cAppMan::TheAppMan->Unknown730->Unknown1C->func_00113BB0();
            D_0032B390.Unknown3260 = 0x30;
            cAppMan::TheAppMan->Unknown730->Unknown54 = 1;
            char path[64];
            sprintf(path, "data/video/rr_%s.mpc", rider->Prefix);
            D_0032B390.func_00163F10(path);
            D_0032B390.Unknown0004 = 1;
        } else {
            cAppMan::TheAppMan->Unknown730->Unknown38->showOverlay(0x11, -1);
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", renderFront__25cPointDistributionOverlay);
#ifdef SKIP_ASM
void cPointDistributionOverlay::renderFront()
{
    if (Unknown328[0]) {
        drawPromptMessage();
        return;
    }
    if (Unknown430 == 2) {
        func_001CF628();
        return;
    }
    if (Unknown444) {
        drawBackdrop(300.0f, 12);
        cAppMan::TheAppMan->Unknown724->SetDrawLayer(0xF);
        int level = D_0032B390.getRankTextId(D_0032B390.getSlotId(0));
        D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        cScreenOverlay::Unknown04->textCentred(0.9f, 320.0f, 165.0f, appText(0xD25));
        cScreenOverlay::Unknown04->textCentred(0.9f, 320.0f, 200.0f, appText(0xD26));
        D_00337FE8.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        cScreenOverlay::Unknown04->textCentred(1.2f, 320.0f, 230.0f, appText(level + 1));
        D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        cScreenOverlay::Unknown04->textCentred(0.9f, 320.0f, 265.0f, appText(0xD27));
        D_00337FE8.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        cScreenOverlay::Unknown04->textCentred(1.2f, 320.0f, 295.0f, appText(level));
        D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        cScreenOverlay::Unknown04->textRight(0.87f, 600.0f, 323.0f, appText(0x175));
        return;
    }
    cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
    drawBackdrop(460.0f, 12);
    D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    cScreenOverlay::Unknown08->textShadowed(0.77f, 115.0f, 48.0f, appText(0xEA6));
    graphics->SetDrawLayer(0xF);
    cFE3DProgressBar bar(0, 0);
    bar.func_002B3818(0x44);
    bar.func_002B3808(0x42);
    bar.func_002B3810(0x43);
    bar.setStartColour(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
    bar.setEndColour(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
    bar.func_002B38A8(tVec4F(1.0f, 1.0f, 0.0f, 0.0f));
    float height = 10.0f;
    int points = D_0032B390.getPoints(D_0032B390.getSlotId(0));
    static int firstPoints = points;
    bar.setWidth(Unknown438 * 6.0f);
    bar.setHeight(height);
    bar.func_002B37E8(Unknown438, 1.0f);
    bar.setMaximum(Unknown438);
    bar.setValue(points);
    bar.setPosition(335.0f, 244.0f, 0.0f, 1.0f);
    bar.renderText();
    D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    cScreenOverlay::Unknown04->textRight(0.88f, 328.0f, 240.0f, appText(0xC7B));
    tRiderStat stats[4];
    D_0032B390.getStats(D_0032B390.getSlotId(0), stats);
    float y = 270.0f;
    for (int i = 0; i < 4; i++) {
        const unsigned short* title = appText(D_0033D6B0[i]);
        if (SelectedStat == i) {
            D_00337FE8.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
            drawPicture(0x2B, 182.0f, y - 3.0f, 0, 0.68f, 0.68f);
            drawPicture(0x2C, 455.0f, y - 3.0f, 0, 0.68f, 0.68f);
        } else {
            D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        }
        cScreenOverlay::Unknown04->textRight(0.88f, 177.0f, y - 5.0f, title);
        bar.setWidth(stats[i].Total * 5.0f);
        bar.setHeight(10.0f);
        bar.func_002B37E8(stats[i].Total, 1.0f);
        bar.setMaximum(stats[i].Total);
        bar.setValue(stats[i].Unknown04);
        bar.setUpperLimit(static_cast<float>(stats[i].Unknown04) + static_cast<float>(stats[i].BoardBonus));
        bar.setPosition(200.0f, y, 0.0f, 1.0f);
        char text[16];
        sprintf(text, "%d/%d", stats[i].Unknown04 + stats[i].BoardBonus, stats[i].Total);
        cScreenOverlay::Unknown04->textShadowed(0.88f, 470.0f, y - 5.0f, text);
        bar.renderText();
        y += 19.0f;
    }
    char name[32];
    tAIUnknown331EA8* rider = &gRiderRecords[D_0032B390.getRiderId(D_0032B390.getSlotId(0))];
    libc__strcpy_newlib_(name, rider->Unknown04);
    D_00337FE8.setColour(tARGB(1.0f, 1.0f, 0.471f, 0.039f));
    cScreenOverlay::Unknown08->textCentred(1.3f, 320.0f, 113.0f, name);
    D_00337FE8.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
    cScreenOverlay::Unknown08->textCentred(0.88f, 320.0f, 75.0f, appText(0xE50));
    cUnknown195FF0 help;
    help.setFont(cScreenOverlay::Unknown04);
    help.init();
    help.TextColour = tVec4F(1.0f, 1.0f, 1.0f, 1.0f);
    help.setUnknown6C(1);
    help.AlphaScale = Unknown70;
    help.setScale(0.9f, 0.9f);
    help.setRect(130.0f, 165.0f, 400.0f, 100.0f);
    help.addText(appText(0xC78));
    help.wrapText(0);
    help.draw(-1, 0);
    if (points == 0) {
        const unsigned short* prompt = appText(0x113);
        bool enabled = true;
        drawMenu(600.0f, 430.0f, 3, 0, 0.73f, &prompt, 1, 0, 0x74, 1, 0, &enabled);
    } else {
        appText(0x197);
        cUnknown195FF0 left;
        left.setFont(cScreenOverlay::Unknown04);
        left.init();
        left.TextColour = tVec4F(1.0f, 1.0f, 1.0f, 1.0f);
        left.AlphaScale = Unknown70;
        left.setScale(0.8f, 0.8f);
        left.setRect(115.0f, 370.0f, 400.0f, 50.0f);
        left.addText(appText(0xC79));
        help.setAlign(1); // the first text's, as in retail
        left.wrapText(0);
        left.draw(-1, 0);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", callbackWriteStart__25cPointDistributionOverlay);
#ifdef SKIP_ASM
void cPointDistributionOverlay::callbackWriteStart()
{
    SettingsWriteStart();
}
#endif

INCLUDE_ASM("ui/overlayman", onShow__23cSelectNextVenueOverlayi);
#ifdef SKIP_ASM
// 91.4%, see doc/problematic_functions.md
void cSelectNextVenueOverlay::onShow(int arg)
{
    // Descriptive name: the texts of the venue lines.
    static unsigned short texts[13][0x28];
    cBackdropOverlay::onShow(arg);
    SelectedLine = 0;
    int kind = D_0032B390.Unknown3818;
    if (kind == 1) {
        NumVenues = D_0037ED28;
        NumLines = D_0037ED28 + 2;
        for (int i = 0; i < D_0037ED28; i++) {
            Venues[i] = getVenue(i);
        }
    } else if (kind == 4 || kind == 2 || kind == 7) {
        NumVenues = D_0037ED20;
        NumLines = D_0037ED20 + 2;
        for (int i = 0; i < D_0037ED20; i++) {
            Venues[i] = getRaceVenue(i);
        }
    } else {
        NumVenues = D_0037ED24;
        NumLines = D_0037ED24 + 2;
        for (int i = 0; i < D_0037ED24; i++) {
            Venues[i] = getShowoffVenue(i);
        }
    }
    if (kind == 3) {
        NumLines++;
        NumVenues++;
        Venues[D_0037ED24] = kVenuePipedream;
    }
    for (int i = 0; i < NumVenues; i++) {
        switch (Venues[i]) {
        case 0:
            VenuePictures[i] = 0x45;
            break;
        case 1:
            VenuePictures[i] = 0x46;
            break;
        case 2:
            VenuePictures[i] = 0x47;
            break;
        case 3:
            VenuePictures[i] = 0x48;
            break;
        case 4:
            VenuePictures[i] = 0x49;
            break;
        case 5:
            VenuePictures[i] = 0x4A;
            break;
        case 6:
            VenuePictures[i] = 0x4B;
            break;
        case 7:
            VenuePictures[i] = 0x4C;
            break;
        case 8:
            VenuePictures[i] = 0x4D;
            break;
        case 9:
            VenuePictures[i] = 0x4E;
            break;
        case 10:
            VenuePictures[i] = 0x4F;
            break;
        case 11:
            VenuePictures[i] = 0x50;
            break;
        }
    }
    for (int i = 0; i < NumLines; i++) {
        LineTexts[i] = texts[i];
    }
    for (int i = 0; i < NumVenues; i++) {
        VenueEnabled[i] = D_0032B390.isCourseOpen(kind, Venues[i]);
    }
    Unknown564 = 640.0f;
    Unknown560 = (480.0f - NumLines * (Unknown04->MaxCharHeight * 0.73f)) * 0.5f;
    float width = 0.0f;
    for (int i = 0; i < NumVenues; i++) {
        const tAIUnknownRecord* record = &gVenueRecords[Venues[i]];
        widenText(LineTexts[i], record->Unknown04);
        float length = static_cast<unsigned int>(func_002FD260(record->Unknown04));
        if (width < length) {
            width = length;
        }
    }
    widenText(LineTexts[NumLines - 2], "");
    copyText(LineTexts[NumLines - 1], appText(0x18F));
    Unknown564 -= width * 0.5f;
}
#endif

INCLUDE_ASM("ui/overlayman", updateOverlay__23cSelectNextVenueOverlay);
#ifdef SKIP_ASM
void cSelectNextVenueOverlay::updateOverlay()
{
    int leave = 0;
    cBackdropOverlay::updateOverlay();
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
        int result = getMessageAnswer(-1);
        if (result == 0) {
            return;
        }
        if (result == 2) {
            Unknown430 = 0;
        } else if (result == 1 && Unknown430 == 1) {
            Unknown430 = 2;
            TitleText = 0x1C4;
            ManagerGainState();
            writeSetSize(0x27D4);
            writeSetFileType(1);
            ManagerStart();
        } else {
            leave = 1;
        }
    } else {
        int buttons = getPressed(-1);
        if (buttons & 0x20001) {
            playMoveSound();
            SelectedLine--;
            if (SelectedLine < 0) {
                SelectedLine = NumLines - 1;
            }
            if (SelectedLine == NumLines - 2) {
                SelectedLine = NumLines - 3;
            }
        }
        if (buttons & 0x40002) {
            playMoveSound();
            SelectedLine++;
            if (SelectedLine >= NumLines) {
                SelectedLine = 0;
            }
            if (SelectedLine == NumLines - 2) {
                SelectedLine = NumLines - 1;
            }
        }
        if ((buttons & 0x800) && SelectedLine == NumLines - 1) {
            if (D_0032B390.takeSoundOptions()) {
                Unknown430 = 1;
                setMessage(appText(0x1BC), 0, appText(0x1D6), appText(0x188), appText(0x154));
            } else {
                setMessage(appText(0x146), 0, appText(0x1D6), 0, appText(0x188));
            }
        } else if ((buttons & 0x800) && SelectedLine < NumLines - 2 && VenueEnabled[SelectedLine]) {
            D_0032B390.Unknown3814 = Venues[SelectedLine];
            D_0032B390.Unknown3260 = 4;
            D_0032B390.resetRivalRace();
            cAppMan::TheAppMan->Unknown730->Unknown38->hideOverlay(0x10, -1);
            cAppMan::TheAppMan->Unknown730->Unknown54 = 1;
            D_0032B390.Unknown3708 = 1;
        } else if (buttons & 0x20) {
            cAppMan::TheAppMan->Unknown730->Unknown38->hideOverlay(0x10, -1);
            if (Unknown55C) {
                cAppMan::TheAppMan->Unknown730->Unknown38->showOverlay(1, -1);
            } else {
                cAppMan::TheAppMan->Unknown730->Unknown38->showOverlay(0x11, -1);
            }
        }
    }
    if (leave) {
        cAppMan::TheAppMan->Unknown730->Unknown38->hideOverlay(0x10, -1);
        D_0032B390.applyOptions();
        cAppMan::TheAppMan->Unknown730->Unknown1C->func_00113BB0();
        D_0032B390.Unknown3260 = 2;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", renderFront__23cSelectNextVenueOverlay);
#ifdef SKIP_ASM
void cSelectNextVenueOverlay::renderFront()
{
    if (Unknown328[0]) {
        drawPromptMessage();
        return;
    }
    if (Unknown430 == 2) {
        func_001CF628();
        return;
    }
    cAppMan::TheAppMan->Unknown724->SetDrawLayer(0x10);
    drawBackdrop(460.0f, 0xE);
    float top = static_cast<tOverlayPicture*>(getOverlayPicture(0x37))->Unknown08 + 10.0f;
    D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    D_00337FE8.scaleAlpha(Unknown70);
    top += 7.0f;
    Unknown08->textShadowed(1.0f, 116.0f, top, appText(0xE4E));
    cUnknown195FF0 text;
    text.setFont(Unknown08);
    text.init();
    text.TextColour = tVec4F(1.0f, 0.953f, 0.729f, 0.106f);
    text.AlphaScale = Unknown70;
    text.setScale(0.62f, 0.62f);
    text.setRect(134.0f, top + 40.0f, 390.0f, 150.0f);
    int mode = D_0032B390.Unknown3818;
    unsigned short message[200];
    if (mode == 4) {
        usprintf(message, "%s %s %s", appText(0xE76), appText(0xEA9), appText(0xE77));
    } else if (mode == 5) {
        usprintf(message, "%s %s %s", appText(0xE76), appText(0xEAA), appText(0xE77));
    } else if (mode == 1) {
        usprintf(message, "%s %s %s", appText(0xE76), appText(0xE7B), appText(0xE77));
    } else if (mode == 2) {
        usprintf(message, "%s %s %s", appText(0xE76), appText(0xEAB), appText(0xE77));
    } else if (mode == 3) {
        usprintf(message, "%s %s %s", appText(0xE76), appText(0xEAC), appText(0xE77));
    } else {
        usprintf(message, "%s %s %s", appText(0xE76), appText(0xEAD), appText(0xE77));
    }
    text.addText(message);
    text.draw(-1, 0);
    float y = 170.0f;
    drawMenu(320.0f, y, 4, 0, 0.92f, const_cast<const unsigned short**>(LineTexts), NumLines, SelectedLine, 0x74, 1,
             1, VenueEnabled);
    if (SelectedLine < NumVenues) {
        int picture = VenuePictures[SelectedLine];
        if (VenueEnabled[SelectedLine]) {
            drawPicture(picture, 116.0f, y, 0, 1.0f, 1.0f);
        }
    }
    const unsigned short* prompt = appText(0x1D7);
    bool enabled = true;
    drawMenu(600.0f - Unknown04->textExtent(appText(0x1D7), 0, 0.73f), 430.0f, 2, 0, 0.73f, &prompt, 1, -1, 0x73, 1,
             0, &enabled);
    if (mode == 4 || mode == 5) {
        D_00337FE8.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        Unknown04->textShadowed(0.9f, 450.0f, 148.0f, appText(0x156));
        for (int i = 0; i < NumVenues; i++) {
            unsigned short medal[16];
            switch (D_0032B390.getMedal(D_0032B390.Unknown3818, Venues[i])) {
            case 0:
                copyText(medal, appText(0x12F));
                break;
            case 1:
                copyText(medal, appText(0x135));
                break;
            case 2:
                copyText(medal, appText(0x12C));
                break;
            default:
                copyText(medal, appText(0x132));
                break;
            }
            D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
            if (!VenueEnabled[i]) {
                D_00337FE8.setColour(tARGB(1.0f, 0.4f, 0.4f, 0.4f));
            }
            Unknown04->textShadowed(0.92f, 450.0f, (Unknown04->MaxCharHeight * 0.92f + 4.0f) * i + 170.0f, medal);
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", callbackWriteStart__23cSelectNextVenueOverlay);
#ifdef SKIP_ASM
void cSelectNextVenueOverlay::callbackWriteStart()
{
    SettingsWriteStart();
}
#endif

INCLUDE_ASM("ui/overlayman", onShow__23cSelectNextEventOverlayi);
#ifdef SKIP_ASM
void cSelectNextEventOverlay::onShow(int arg)
{
    cBackdropOverlay::onShow(arg);
    LineTexts[0] = appText(0x19B);
    LineTexts[1] = appText(0x1C9);
    LineTexts[2] = appText(0xC7A);
    LineTexts[3] = appText(0x1C8);
    LineTexts[4] = appText(0x18F);
    int mode = D_0032B390.Roster.Unknown320;
    LineEnabled[0] = 1;
    LineEnabled[1] = 1;
    LineEnabled[2] = 1;
    LineEnabled[3] = 1;
    LineEnabled[4] = 1;
    if (mode == 4 || mode == 5) {
        LineEnabled[2] = 0;
    }
    if (mode == 7) {
        SelectedLine = 2;
    } else if (mode == 3 || mode == 5) {
        SelectedLine = 1;
    } else {
        SelectedLine = 0;
    }
    Unknown470 = 1.0f;
    Unknown46C = 320.0f;
    Unknown468 = (480.0f - (Unknown04->MaxCharHeight + 4.0f) * 5.0f) * 0.5f;
    float width = 0.0f;
    for (int i = 0; i < 5; i++) {
        float textWidth = Unknown04->textExtent(LineTexts[i], 0, Unknown470);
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

INCLUDE_ASM("ui/overlayman", updateOverlay__23cSelectNextEventOverlay);
#ifdef SKIP_ASM
void cSelectNextEventOverlay::updateOverlay()
{
    int leave = 0;
    cBackdropOverlay::updateOverlay();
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
        int result = getMessageAnswer(-1);
        if (result == 0) {
            return;
        }
        if (result == 2) {
            Unknown430 = 0;
        } else if (result == 1 && Unknown430 == 1) {
            Unknown430 = 2;
            TitleText = 0x1C4;
            ManagerGainState();
            writeSetSize(0x27D4);
            writeSetFileType(1);
            ManagerStart();
        } else {
            leave = 1;
        }
    } else {
        int buttons = getPressed(-1);
        if (buttons) {
            if (buttons & 0x20001) {
                playMoveSound();
                SelectedLine--;
                if (SelectedLine < 0) {
                    SelectedLine = 4;
                }
            } else if (buttons & 0x40002) {
                playMoveSound();
                SelectedLine++;
                if (SelectedLine >= 5) {
                    SelectedLine = 0;
                }
            } else if (buttons & 0x800) {
                switch (SelectedLine) {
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
                        D_0032B390.Unknown381C = D_0032B390.countPlayers();
                    } else {
                        D_0032B390.Unknown3818 = kGameMode3;
                        D_0032B390.Unknown381C = D_0032B390.countPlayers();
                    }
                    leave = 1;
                    break;
                case 2:
                    if (LineEnabled[2]) {
                        func_001A8668();
                        leave = 1;
                        D_0032B390.Unknown3818 = kGameMode7;
                        D_0032B390.Unknown381C = D_0032B390.countPlayers();
                    }
                    break;
                case 3:
                    func_001A8668();
                    setMessage(appText(0x169), 0, appText(0x1D6), 0, appText(0x188));
                    break;
                case 4:
                    func_001A8668();
                    if (D_0032B390.takeSoundOptions()) {
                        Unknown430 = 1;
                        setMessage(appText(0x1BC), 0, appText(0x1D6), appText(0x188), appText(0x154));
                    } else {
                        setMessage(appText(0x146), 0, appText(0x1D6), 0, appText(0x188));
                    }
                    break;
                }
            } else if (buttons & 0x20) {
                if (Unknown464) {
                    playBackSound();
                    cAppMan::TheAppMan->Unknown730->Unknown38->hideOverlay(0x11, -1);
                    cAppMan::TheAppMan->Unknown730->Unknown38->showOverlay(1, -1);
                }
            }
        }
    }
    if (leave) {
        cAppMan::TheAppMan->Unknown730->Unknown38->hideOverlay(0x11, -1);
        if (SelectedLine == 3) {
            D_0032B390.applyOptions();
            cAppMan::TheAppMan->Unknown730->Unknown1C->func_00113BB0();
            D_0032B390.Unknown3260 = 0x10;
        } else if (SelectedLine == 4) {
            D_0032B390.applyOptions();
            cAppMan::TheAppMan->Unknown730->Unknown1C->func_00113BB0();
            D_0032B390.Unknown3260 = 2;
        } else {
            cAppMan::TheAppMan->Unknown730->Unknown38->showOverlay(0x10, -1);
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", renderFront__23cSelectNextEventOverlay);
#ifdef SKIP_ASM
void cSelectNextEventOverlay::renderFront()
{
    if (Unknown328[0]) {
        drawPromptMessage();
        return;
    }
    if (Unknown430 == 2) {
        func_001CF628();
        return;
    }
    cAppMan::TheAppMan->Unknown724->SetDrawLayer(0x10);
    drawBackdrop(300.0f, 0xE);
    float top = static_cast<tOverlayPicture*>(getOverlayPicture(0x37))->Unknown08 + 90.0f;
    D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    D_00337FE8.scaleAlpha(Unknown70);
    top += 7.0f;
    Unknown08->textShadowed(1.0f, 116.0f, top, appText(0xE49));
    cUnknown195FF0 text;
    text.setFont(Unknown08);
    text.init();
    text.TextColour = tVec4F(1.0f, 0.953f, 0.729f, 0.106f);
    text.AlphaScale = Unknown70;
    text.setScale(0.62f, 0.62f);
    text.setRect(134.0f, top + 32.0f, 390.0f, 150.0f);
    unsigned short message[200];
    int mode = D_0032B390.Roster.Unknown320;
    if (mode == 4 || mode == 5) {
        usprintf(message, "%s %s %s", appText(0xE76), appText(0xE79), appText(0xE78));
    } else if (mode == 1) {
        usprintf(message, "%s %s %s", appText(0xE76), appText(0xE7B), appText(0xE78));
    } else {
        usprintf(message, "%s %s %s", appText(0xE76), appText(0xE7A), appText(0xE78));
    }
    text.addText(message);
    text.draw(-1, 0);
    const unsigned short* prompt = appText(0x1D7);
    bool enabled = true;
    float x = 600.0f - Unknown04->textExtent(appText(0x1D7), 0, 0.73f);
    if (Unknown464) {
        drawMenu(x, 350.0f, 2, 0, 0.73f, &prompt, 1, -1, 0x73, 1, 0, &enabled);
    }
    drawMenu(320.0f, 240.0f, 4, 0, 0.92f, LineTexts, 5, SelectedLine, 0x74, 1, 1, LineEnabled);
}
#endif

INCLUDE_ASM("ui/overlayman", callbackWriteStart__23cSelectNextEventOverlay);
#ifdef SKIP_ASM
void cSelectNextEventOverlay::callbackWriteStart()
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

INCLUDE_ASM("ui/overlayman", onShow__16cHelpRaceOverlayi);
#ifdef SKIP_ASM
void cHelpRaceOverlay::onShow(int arg)
{
    cBackdropOverlay::onShow(arg);
    clear();
    Unknown38 = 0;
    Unknown34 = 0;
    Entries[0].Unknown04 = LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0x18D);
    Entries[0].Unknown00 = 0;
}
#endif

void cHelpRaceOverlay::onHide(int arg)
{
}

INCLUDE_ASM("ui/overlayman", updateOverlay__16cHelpRaceOverlay);
#ifdef SKIP_ASM
void cHelpRaceOverlay::updateOverlay()
{
    cResultsOverlay::updateOverlay();
    if (cAppMan::TheAppMan->Unknown730->Unknown1C->Unknown4F8 == 0) {
        Unknown34 = 1;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", renderBack__16cHelpRaceOverlay);
#ifdef SKIP_ASM
void cHelpRaceOverlay::renderBack()
{
    float saved = cBackdropOverlay::Unknown50;
    cBackdropOverlay::Unknown50 = 0.8f;
    drawBackdrop(420.0f, 0xE);
    cBackdropOverlay::Unknown50 = saved;
}
#endif

INCLUDE_ASM("ui/overlayman", renderFront__16cHelpRaceOverlay);
#ifdef SKIP_ASM
void cHelpRaceOverlay::renderFront()
{
    float left = 160.0f;
    getOverlayPicture(0x37);
    cAppMan::TheAppMan->Unknown724->SetDrawLayer(0x11);
    if (cAppMan::TheAppMan->Unknown58 == kLanguageGerman) {
        left = 115.0f;
    } else if (cAppMan::TheAppMan->Unknown58 == kLanguageFrench) {
        left = 115.0f;
    }
    D_00337FE8.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
    D_00337FE8.Colour.A = Unknown70;
    cScreenOverlay::Unknown08->textCentred(0.91f, 320.0f, 105.0f, appText(0xEBD));
    D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    D_00337FE8.Colour.A = Unknown70;
    cScreenOverlay::Unknown04->textShadowed(0.9f, left, 170.0f, appText(0xDED));
    cScreenOverlay::Unknown04->textShadowed(0.9f, left, 220.0f, appText(0xDEE));
    cScreenOverlay::Unknown04->textShadowed(0.9f, left, 270.0f, appText(0xDEF));
    float width = cScreenOverlay::Unknown04->textExtent(appText(0xDEF), 0, 0.9f);
    cScreenOverlay::Unknown04->textShadowed(0.9f, left + width + 44.0f, 270.0f, appText(0xDF0));
    cScreenOverlay::Unknown04->textShadowed(0.9f, left, 320.0f, appText(0xDF1));
    float lastWidth = cScreenOverlay::Unknown04->textExtent(appText(0xDF1), 0, 0.9f);
    cAppMan::TheAppMan->Unknown724->SetTexture(-1, 0);
    D_00337FE8.drawRect(left - 18.0f, 175.0f, 7.0f, 7.0f);
    D_00337FE8.drawRect(left - 18.0f, 225.0f, 7.0f, 7.0f);
    D_00337FE8.drawRect(left - 18.0f, 275.0f, 7.0f, 7.0f);
    D_00337FE8.drawRect(left - 18.0f, 325.0f, 7.0f, 7.0f);
    float bottom = (Unknown2C + 480.0f) * 0.5f - 40.0f;
    const unsigned short* prompt = appText(0x155);
    bool enabled = true;
    drawMenu(600.0f, bottom, 3, 0, 0.73f, &prompt, 1, 0, 0x74, 1, 1, &enabled);
    D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    D_00337FE8.Colour.A = Unknown70;
    drawPicture(0x71, left + 8.0f + width, 262.0f, 0, 1.0f, 1.0f);
    drawPicture(0x75, left + 10.0f + lastWidth, 320.0f, 0, 1.0f, 1.0f);
}
#endif

INCLUDE_ASM("ui/overlayman", _GLOBAL_$I$D_003381E8);

INCLUDE_ASM("ui/overlayman", func_001BDA18__14cUnknown337FE8RC5tARGB);
#ifdef SKIP_ASM
void cUnknown337FE8::func_001BDA18(const tARGB& colour)
{
    func_0014F5F0(colour.A, colour.R, colour.G, colour.B);
}
#endif

INCLUDE_ASM("ui/overlayman", func_001BDA30__23cSelectNextEventOverlayb);

INCLUDE_ASM("ui/overlayman", getSelectNextEventOverlay__23cSelectNextEventOverlay);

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

INCLUDE_ASM("ui/overlayman", getSelectNextVenueOverlay__23cSelectNextVenueOverlay);

INCLUDE_ASM("ui/overlayman", _$_23cSelectNextVenueOverlay);

INCLUDE_ASM("ui/overlayman", __23cSelectNextVenueOverlayi);

INCLUDE_RODATA("ui/overlayman", D_00390378);

INCLUDE_ASM("ui/overlayman", __tf23cSelectNextVenueOverlay);

INCLUDE_ASM("ui/overlayman", getPointDistributionOverlay__25cPointDistributionOverlay);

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

INCLUDE_ASM("ui/overlayman", onShow__20cPopAsyncLoadOverlayi);

INCLUDE_ASM("ui/overlayman", _$_20cPopAsyncLoadOverlay);

INCLUDE_ASM("ui/overlayman", __20cPopAsyncLoadOverlay);

INCLUDE_ASM("ui/overlayman", __tf20cPopAsyncLoadOverlay);

INCLUDE_ASM("ui/overlayman", func_001C0040__17cPopFinishOverlay);

INCLUDE_ASM("ui/overlayman", getPopFinishOverlay__17cPopFinishOverlay);

INCLUDE_ASM("ui/overlayman", _$_17cPopFinishOverlay);

INCLUDE_ASM("ui/overlayman", __17cPopFinishOverlay);

INCLUDE_ASM("ui/overlayman", __tf17cPopFinishOverlay);

INCLUDE_ASM("ui/overlayman", _$_17cCountdownOverlay);

INCLUDE_ASM("ui/overlayman", __17cCountdownOverlay);

INCLUDE_ASM("ui/overlayman", __tf17cCountdownOverlay);

INCLUDE_ASM("ui/overlayman", func_001D3AE0__17cPauseMenuOverlay);

INCLUDE_ASM("ui/overlayman", callbackWriteEnd__17cPauseMenuOverlay);

INCLUDE_ASM("ui/overlayman", callbackWriteUpdate__17cPauseMenuOverlayi);

INCLUDE_ASM("ui/overlayman", callbackWriteStart__17cPauseMenuOverlay);

INCLUDE_ASM("ui/overlayman", func_001BE848__17cPauseMenuOverlay);

INCLUDE_ASM("ui/overlayman", getPauseMenuOverlay__17cPauseMenuOverlay);

INCLUDE_ASM("ui/overlayman", _$_17cPauseMenuOverlay);

INCLUDE_ASM("ui/overlayman", __tf17cPauseMenuOverlay);

INCLUDE_ASM("ui/overlayman", _$_16cUnlockedOverlay);

INCLUDE_ASM("ui/overlayman", __tf16cUnlockedOverlay);

INCLUDE_ASM("ui/overlayman", getHelpRaceOverlay__16cHelpRaceOverlay);

INCLUDE_ASM("ui/overlayman", _$_16cHelpRaceOverlay);

INCLUDE_RODATA("ui/overlayman", D_00390488);

INCLUDE_ASM("ui/overlayman", __tf16cHelpRaceOverlay);

INCLUDE_ASM("ui/overlayman", getNextRaceOverlay__16cNextRaceOverlay);

INCLUDE_ASM("ui/overlayman", _$_16cNextRaceOverlay);

INCLUDE_ASM("ui/overlayman", __tf16cNextRaceOverlay);

INCLUDE_ASM("ui/overlayman", _$_21cHiScoreRecordOverlay);

INCLUDE_ASM("ui/overlayman", __tf21cHiScoreRecordOverlay);

INCLUDE_ASM("ui/overlayman", _$_20cViewHiScoresOverlay);

INCLUDE_ASM("ui/overlayman", __tf20cViewHiScoresOverlay);

INCLUDE_ASM("ui/overlayman", func_001D3AE0__19cRaceResultsOverlay);

INCLUDE_ASM("ui/overlayman", callbackWriteEnd__19cRaceResultsOverlay);

INCLUDE_ASM("ui/overlayman", callbackWriteUpdate__19cRaceResultsOverlayi);

INCLUDE_ASM("ui/overlayman", callbackWriteStart__19cRaceResultsOverlay);

INCLUDE_ASM("ui/overlayman", getRaceResultsOverlay__19cRaceResultsOverlay);

INCLUDE_ASM("ui/overlayman", _$_19cRaceResultsOverlay);

INCLUDE_ASM("ui/overlayman", __tf19cRaceResultsOverlay);

INCLUDE_ASM("ui/overlayman", setColumnText__15cResultsOverlayiiPCcf);

INCLUDE_ASM("ui/overlayman", setColumnText__15cResultsOverlayiif);

INCLUDE_ASM("ui/overlayman", setColumnText__15cResultsOverlayiiiPCc);

INCLUDE_ASM("ui/overlayman", setColumnText__15cResultsOverlayiii);

INCLUDE_ASM("ui/overlayman", setColumnText__15cResultsOverlayiiPCUs);

INCLUDE_ASM("ui/overlayman", setColumnText__15cResultsOverlayiiPCc);

INCLUDE_ASM("ui/overlayman", getColumnText__15cResultsOverlayii);

INCLUDE_ASM("ui/overlayman", getColumnText__C15cResultsOverlayii);

INCLUDE_ASM("ui/overlayman", setColumnHeader__15cResultsOverlayiPCUs);

INCLUDE_ASM("ui/overlayman", setColumnHeader__15cResultsOverlayiPCc);

INCLUDE_ASM("ui/overlayman", getColumnHeader__15cResultsOverlayi);

INCLUDE_ASM("ui/overlayman", getColumnHeader__C15cResultsOverlayi);

INCLUDE_ASM("ui/overlayman", setTitle__15cResultsOverlayPCUs);

INCLUDE_ASM("ui/overlayman", setTitle__15cResultsOverlayPCc);

INCLUDE_ASM("ui/overlayman", getTitle__15cResultsOverlay);

INCLUDE_ASM("ui/overlayman", getTitle__C15cResultsOverlay);

INCLUDE_ASM("ui/overlayman", setColumnAlign__15cResultsOverlayi13tResultsAlign);

INCLUDE_ASM("ui/overlayman", getColumnAlign__C15cResultsOverlayi);

INCLUDE_ASM("ui/overlayman", setColumnWidth__15cResultsOverlayif);

INCLUDE_ASM("ui/overlayman", getColumnWidth__C15cResultsOverlayi);

INCLUDE_ASM("ui/overlayman", setColumnX__15cResultsOverlayif);

INCLUDE_ASM("ui/overlayman", getColumnX__C15cResultsOverlayi);

INCLUDE_ASM("ui/overlayman", func_001BFC10__15cResultsOverlayif);

INCLUDE_ASM("ui/overlayman", func_001BFC40__C15cResultsOverlayi);

INCLUDE_ASM("ui/overlayman", _$_15cResultsOverlay);

INCLUDE_RODATA("ui/overlayman", D_00390508);

INCLUDE_ASM("ui/overlayman", __tf15cResultsOverlay);

INCLUDE_ASM("ui/overlayman", getInput__12cSaveOverlay);

INCLUDE_ASM("ui/overlayman", isManagerActive__12cSaveOverlay);

INCLUDE_ASM("ui/overlayman", func_001BFDF8__12cSaveOverlayi);

INCLUDE_ASM("ui/overlayman", _$_12cSaveOverlay);
// Defined inline in saveoverlay.h.

INCLUDE_RODATA("ui/overlayman", D_00390530);

INCLUDE_ASM("ui/overlayman", __tf12cSaveOverlay);

INCLUDE_ASM("ui/overlayman", hasMessage__C16cBackdropOverlay);

INCLUDE_ASM("ui/overlayman", _$_16cBackdropOverlay);

INCLUDE_RODATA("ui/overlayman", D_00390548);

INCLUDE_ASM("ui/overlayman", __tf16cBackdropOverlay);

INCLUDE_ASM("ui/overlayman", func_001C0018__C14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", getOverlayPicture__14cScreenOverlayi);

INCLUDE_ASM("ui/overlayman", func_001C0040__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", onHide__14cScreenOverlayi);

INCLUDE_ASM("ui/overlayman", onShow__14cScreenOverlayi);

INCLUDE_ASM("ui/overlayman", renderFront__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", renderBack__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", drawPicture__14cScreenOverlayiffiff);

INCLUDE_ASM("ui/overlayman", isShown__C14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", func_001C00E8__C14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", func_001C0108__C14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", func_001C0128__14cScreenOverlaybb);

INCLUDE_ASM("ui/overlayman", func_001C0138__14cScreenOverlayP10cPadDevice);

INCLUDE_ASM("ui/overlayman", func_001C0148__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", restoreFlags__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", saveFlags__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", getHelpRaceOverlay__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", getNextRaceOverlay__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", getSelectNextVenueOverlay__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", getSelectNextEventOverlay__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", getPointDistributionOverlay__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", getPopFinishOverlay__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", getRaceResultsOverlay__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", getPauseMenuOverlay__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", getReplayOverlay__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", _$_14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", __tf14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", func_001C0250__11cOverlayMani);

INCLUDE_ASM("ui/overlayman", func_001C0258__11cOverlayMan);

INCLUDE_ASM("ui/overlayman", __tf11cOverlayMan);

INCLUDE_ASM("ui/overlayman", func_001C02B0__FPvffiff);
#ifdef SKIP_ASM
// The same code as func_00155040.
void func_001C02B0(void* record, float a, float b, int arg, float c, float d)
{
    tOverlayRecord* entry = static_cast<tOverlayRecord*>(record);
    drawPictureSized(record, a, b, entry->ScaleX * c, entry->ScaleY * d, arg);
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
    int offset = reinterpret_cast<int>(block) - gBlockMan.Start;
    int inPool = 0;
    if (offset > 0) {
        inPool = offset < gBlockMan.Size;
    }
    if (inPool) {
        func_0023D420(&gBlockMan, block);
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

// The file's variables without values. GCC writes these behind everything else, in the order of their first declarations
// (ui/saveoverlay.h, ui/resultsoverlay.h, ui/hudoverlay.h, ui/popoverlays.h): retail has them behind the guard of a
// static of renderFront__25cPointDistributionOverlay (0x00338228). Only ui/hudoverlay.cpp uses gHUDLayouts, but it lies
// between two of this file's variables, so it's defined here.
const unsigned short* D_00338230[4];
const unsigned short* D_00338240[10];
const unsigned short* D_00338268[10];
const unsigned short* D_00338290[3];
char gNameEntryCharacters[3][14];
tResultsRider gResultsRiders[4];
const unsigned short* D_003384B0[3];
const unsigned short* D_003384C0[3];
tResultsAlign gResultsColumnAlign[8];
tResultsColour gResultsColumnColours[8];
tResultsColour gResultsRowColours[16];
float gResultsRowPositions[17];
float gResultsColumnPositions[9];
float D_003385BC;
unsigned short gResultsText[8][16][64];
unsigned short gResultsHeadings[8][64];
unsigned short D_0033C9C0[64];
tHUDTable gHUDLayouts[3];
int D_0033D6B0[4];
