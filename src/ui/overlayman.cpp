// Descriptive file name (the real one isn't known).
#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#endif
#include <stdio.h>
#include <string.h>
// Keep the order of the includes (doc/decomp_workflow.md).
#include "ui/textblock.h"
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
#include "main/textids.h"
#include "ui/replayoverlay.h"
#include "fe/fe3dwidgets.h"
#include "fe/fe3dsound.h"
#include "fe/fe3dtextentry.h"
#include "render/pictureman.h"
#include "render/picturefiles.h"
#include "ui/overlayman_callees.h"
#include "math/eamath.h"
#include "render/font.h"
#include "util/menu.h"
#include "render/bxps2tex.h"
#include "render/graphicsman.h"
#include "render/drawlayers.h"
#include "realmem.h"
#include "render/2drender.h"
#include "ui/overlayrecord.h"
#include "ui/medalpoints.h"
#include "ui/menudrawing.h"

#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "ui/overlaydefaults.h"

// Descriptive name: adds a line to the menu below a results table. Two statements: always use it inside braces.
#define ADD_MENU_LINE(id, textId)                                  \
    cResultsOverlay::Entries[NumEntries].Set(id, appText(textId)); \
    NumEntries++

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
float gResultsAnimFrame = 0.0f;
float kNameEntryCellWidth = 23.0f;
float kNameEntryCellHeight = 22.0f;
float D_00338220 = 35.0f;
float kNameEntryTop = 316.0f;
// Descriptive name: the x of the name entry's first column.
static float gNameEntryLeft = D_00338220 + 131.0f;
#endif

INCLUDE_ASM("ui/overlayman", formatRaceTime__FiPUs);
#ifdef SKIP_ASM
// Writes a time in hundredths of a second as text: "did not finish" for kDidNotFinishTime, "n/a" for a negative one.
void formatRaceTime(int time, unsigned short* out)
{
    if (time == kDidNotFinishTime) {
        formatText(out, LOCALE_getstr(cAppMan::TheAppMan->TextTable, kOvDidNotFinish));
    } else if (time < 0) {
        formatText(out,
            LOCALE_getstr(cAppMan::TheAppMan->TextTable, kOvNotApplicable));
    } else if (time > kLongestShownTime) {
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

INCLUDE_ASM("ui/overlayman", formatSignedTime__FiPUs);
#ifdef SKIP_ASM
// Descriptive name: writes a time in hundredths of a second as text, with a minus sign for a negative one.
void formatSignedTime(int time, unsigned short* out)
{
    if (time > kLongestShownTime) {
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

INCLUDE_ASM("ui/overlayman", drawWrappedText__FPCcffffRC5tARGBi);
#ifdef SKIP_ASM
// Draws a text in lines of at most width, broken at the spaces and centred on x (tWrappedTextFlags).
void drawWrappedText(const char* text, float x, float y, float width, float scale, const tARGB& colour, int flags)
{
    cFont* font = cAppMan::TheAppMan->MenuFont;
    gShapeRenderer.setColour(colour);
    float textWidth = font->textExtent(text, 0, scale);
    if (textWidth <= width) {
        if (flags & WRAPPED_CENTRE_SHORT) {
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
    // Find the space each line ends at: the last one before the line gets too wide.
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
                if (flags & WRAPPED_UP_TO_Y) {
                    y -= height;
                }
                break;
            }
            space = current;
        }
        current++;
    }
    // Draw the lines, with the text cut at each end for as long.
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
// Makes the overlays and loads the race's textures; the lessons have a file of their own.
cOverlayMan::cOverlayMan(int bucket)
    : cBxObjNode(bucket)
{
    Items[kOverlayHUD] = new ("Overlays", 0) cHUDOverlay;
    Items[kOverlayHUD]->setBlocking(false, false);
    Items[kOverlayRaceResults] = new ("Overlays", 0) cRaceResultsOverlay;
    Items[kOverlayRaceResults]->setBlocking(true, false);
    Items[kOverlayHiScoreRecord] = new ("Overlays", 0) cHiScoreRecordOverlay;
    Items[kOverlayHiScoreRecord]->setBlocking(true, false);
    Items[kOverlayNextRace] = new ("Overlays", 0) cNextRaceOverlay;
    Items[kOverlayNextRace]->setBlocking(false, false);
    Items[kOverlayCountdown] = new ("Overlays", 0) cCountdownOverlay;
    Items[kOverlayCountdown]->setBlocking(false, false);
    Items[kOverlayReplayControl] = new ("Overlays", 0) cReplayControlOverlay;
    Items[kOverlayReplayControl]->setBlocking(false, false);
    Items[kOverlayPauseMenu] = new ("Overlays", 0) cPauseMenuOverlay;
    Items[kOverlayPauseMenu]->setBlocking(true, true);
    Items[kOverlayPopFinish] = new ("Overlays", 0) cPopFinishOverlay;
    Items[kOverlayPopFinish]->setBlocking(false, false);
    Items[kOverlayPopAsyncLoad] = new ("Overlays", 0) cPopAsyncLoadOverlay;
    Items[kOverlayPopAsyncLoad]->setBlocking(false, false);
    Items[kOverlayReplay] = new ("Overlays", 0) cReplayOverlay;
    Items[kOverlayReplay]->setBlocking(false, true);
    Items[kOverlayLesson] = new ("Overlays", 0) cLessonOverlay;
    Items[kOverlayLesson]->setBlocking(true, false);
    Items[kOverlayViewHiScores] = new ("Overlays", 0) cViewHiScoresOverlay;
    Items[kOverlayViewHiScores]->setBlocking(true, false);
    Items[kOverlayBlackFade] = new ("Overlays", 0) cBlackFadeOverlay;
    Items[kOverlayBlackFade]->setBlocking(false, false);
    Items[kOverlayUnlocked] = new ("Overlays", 0) cUnlockedOverlay;
    Items[kOverlayUnlocked]->setBlocking(true, false);
    Items[kOverlayLessonController] = new ("Overlays", 0) cLessonControllerOverlay;
    Items[kOverlayLessonController]->setBlocking(false, false);
    Items[kOverlayPointDistribution] = new ("Overlays", 0) cPointDistributionOverlay;
    Items[kOverlayPointDistribution]->setBlocking(true, false);
    Items[kOverlaySelectNextVenue] = new ("Overlays", 0) cSelectNextVenueOverlay;
    Items[kOverlaySelectNextVenue]->setBlocking(true, false);
    Items[kOverlaySelectNextEvent] = new ("Overlays", 0) cSelectNextEventOverlay;
    Items[kOverlaySelectNextEvent]->setBlocking(true, false);
    Items[kOverlayHelpRace] = new ("Overlays", 0) cHelpRaceOverlay;
    Items[kOverlayHelpRace]->setBlocking(false, false);
    cAppMan::TheAppMan->Pictures->placeOverlayPictures();
    if (gGameData.Roster.Mode == kGameModeLesson) {
        cAppMan::TheAppMan->Pictures->loadOverlayPictures(kPictureFile_LessonOverlay, 0);
    } else {
        cAppMan::TheAppMan->Pictures->loadOverlayPictures(kPictureFile_GameOverlay, 0);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", _$_11cOverlayMan);
#ifdef SKIP_ASM
cOverlayMan::~cOverlayMan()
{
    for (int i = 0; i < kNumOverlays; i++) {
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
    for (int i = 0; i < kNumOverlays; i++) {
        Items[i]->hide(-1);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", isInputBlocked__11cOverlayMan);
#ifdef SKIP_ASM
bool cOverlayMan::isInputBlocked()
{
    for (int i = 0; i < kNumOverlays; i++) {
        if (Items[i]->blocksInput()) {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("ui/overlayman", isGamePaused__11cOverlayMan);
#ifdef SKIP_ASM
bool cOverlayMan::isGamePaused()
{
    for (int i = 0; i < kNumOverlays; i++) {
        if (Items[i]->pausesGame()) {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("ui/overlayman", showOverlay__11cOverlayManii);
#ifdef SKIP_ASM
void cOverlayMan::showOverlay(int overlay, int view)
{
    Items[overlay]->show(view);
}
#endif

INCLUDE_ASM("ui/overlayman", hideOverlay__11cOverlayManii);
#ifdef SKIP_ASM
void cOverlayMan::hideOverlay(int overlay, int view)
{
    Items[overlay]->hide(view);
}
#endif

INCLUDE_ASM("ui/overlayman", setPad__11cOverlayMani);
#ifdef SKIP_ASM
void cOverlayMan::setPad(int pad)
{
    cPadDevice* device = cAppMan::TheAppMan->Pads->GetPad(pad);
    ActivePad = pad;
    gOverlayInputPad = device;
}
#endif

INCLUDE_ASM("ui/overlayman", render__11cOverlayMan);
#ifdef SKIP_ASM
// Draws the overlays, each in two passes.
void cOverlayMan::render()
{
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    int layer = graphics->GetDrawLayer();
    graphics->PushViewport();
    graphics->SetViewportOrthographic(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1000.0f);
    graphics->IdentityView();
    graphics->SetBlendMode(GM_BLEND_OPAQUE);
    gShapeRenderer.Depth = 0.15f;
    graphics->SetDepthMask(1);
    graphics->SetPixelTest(GM_DEPTHTEST_ALWAYS, GM_ALPHATEST_GREATER, 0.08f);
    for (int i = 0; i < kNumOverlays; i++) {
        graphics->SetDrawLayer(OVERLAY_LAYER_BACK);
        Items[i]->renderBackForView();
    }
    for (int i = 0; i < kNumOverlays; i++) {
        graphics->SetDrawLayer(OVERLAY_LAYER_FRONT);
        Items[i]->renderFrontForView();
    }
    graphics->PopViewport();
    graphics->SetPixelTest(GM_DEPTHTEST_GEQUAL, GM_ALPHATEST_GREATER, 0.08f);
    graphics->SetDepthMask(0);
    graphics->SetDrawLayer(layer);
}
#endif

INCLUDE_ASM("ui/overlayman", update__11cOverlayMan);
#ifdef SKIP_ASM
void cOverlayMan::update()
{
    for (int i = 0; i < kNumOverlays; i++) {
        if (Items[i]->Flags) {
            Items[i]->updateOverlay();
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", saveAllFlags__11cOverlayMan);
#ifdef SKIP_ASM
void cOverlayMan::saveAllFlags()
{
    for (int i = 0; i < kNumOverlays; i++) {
        Items[i]->saveFlags();
    }
}
#endif

INCLUDE_ASM("ui/overlayman", restoreAllFlags__11cOverlayMan);
#ifdef SKIP_ASM
void cOverlayMan::restoreAllFlags()
{
    for (int i = 0; i < kNumOverlays; i++) {
        Items[i]->restoreFlags();
    }
}
#endif

INCLUDE_ASM("ui/overlayman", getReplayOverlay__11cOverlayMan);
#ifdef SKIP_ASM
cReplayOverlay* cOverlayMan::getReplayOverlay()
{
    return Items[kOverlayReplay]->getReplayOverlay();
}
#endif

INCLUDE_ASM("ui/overlayman", getPopFinishOverlay__11cOverlayMan);
#ifdef SKIP_ASM
cPopFinishOverlay* cOverlayMan::getPopFinishOverlay()
{
    return Items[kOverlayPopFinish]->getPopFinishOverlay();
}
#endif

INCLUDE_ASM("ui/overlayman", getReplayControlOverlay__11cOverlayMan);
#ifdef SKIP_ASM
cScreenOverlay* cOverlayMan::getReplayControlOverlay()
{
    return Items[kOverlayReplayControl];
}
#endif

INCLUDE_ASM("ui/overlayman", getLessonOverlay__11cOverlayMan);
#ifdef SKIP_ASM
cScreenOverlay* cOverlayMan::getLessonOverlay()
{
    return Items[kOverlayLesson];
}
#endif

INCLUDE_ASM("ui/overlayman", getLessonControllerOverlay__11cOverlayMan);
#ifdef SKIP_ASM
cScreenOverlay* cOverlayMan::getLessonControllerOverlay()
{
    return Items[kOverlayLessonController];
}
#endif

INCLUDE_ASM("ui/overlayman", getPauseMenuOverlay__11cOverlayMan);
#ifdef SKIP_ASM
cPauseMenuOverlay* cOverlayMan::getPauseMenuOverlay()
{
    return Items[kOverlayPauseMenu]->getPauseMenuOverlay();
}
#endif

INCLUDE_ASM("ui/overlayman", getRaceResultsOverlay__11cOverlayMan);
#ifdef SKIP_ASM
cRaceResultsOverlay* cOverlayMan::getRaceResultsOverlay()
{
    return Items[kOverlayRaceResults]->getRaceResultsOverlay();
}
#endif

INCLUDE_ASM("ui/overlayman", getPointDistributionOverlay__11cOverlayMan);
#ifdef SKIP_ASM
cPointDistributionOverlay* cOverlayMan::getPointDistributionOverlay()
{
    return Items[kOverlayPointDistribution]->getPointDistributionOverlay();
}
#endif

INCLUDE_ASM("ui/overlayman", getSelectNextEventOverlay__11cOverlayMan);
#ifdef SKIP_ASM
cSelectNextEventOverlay* cOverlayMan::getSelectNextEventOverlay()
{
    return Items[kOverlaySelectNextEvent]->getSelectNextEventOverlay();
}
#endif

INCLUDE_ASM("ui/overlayman", getNextRaceOverlay__11cOverlayMan);
#ifdef SKIP_ASM
cNextRaceOverlay* cOverlayMan::getNextRaceOverlay()
{
    return Items[kOverlayNextRace]->getNextRaceOverlay();
}
#endif

INCLUDE_ASM("ui/overlayman", getSelectNextVenueOverlay__11cOverlayMan);
#ifdef SKIP_ASM
cSelectNextVenueOverlay* cOverlayMan::getSelectNextVenueOverlay()
{
    return Items[kOverlaySelectNextVenue]->getSelectNextVenueOverlay();
}
#endif

INCLUDE_ASM("ui/overlayman", __14cScreenOverlay);
#ifdef SKIP_ASM
cScreenOverlay::cScreenOverlay()
{
    MenuFont = cAppMan::TheAppMan->MenuFont;
    Pictures = cAppMan::TheAppMan->Pictures;
    TitleFont = cAppMan::TheAppMan->TitleFont;
    Flags = 0;
    WasShown = 0;
}
#endif

INCLUDE_ASM("ui/overlayman", show__14cScreenOverlayi);
#ifdef SKIP_ASM
void cScreenOverlay::show(int view)
{
    unsigned int bit = view < 0 ? 0xFFFFFFFF : 1 << view;

    if (isPerView()) {
        if (!(bit & Flags)) {
            onShow(view);
        }
    } else if (Flags == 0) {
        onShow(view);
    }
    Flags |= bit;
    WasShown = 1;
}
#endif

INCLUDE_ASM("ui/overlayman", hide__14cScreenOverlayi);
#ifdef SKIP_ASM
void cScreenOverlay::hide(int view)
{
    unsigned int bit = view < 0 ? 0xFFFFFFFF : 1 << view;

    if (isPerView()) {
        if (bit & Flags) {
            onHide(view);
        }
        Flags &= ~bit;
    } else if (Flags != 0) {
        Flags &= ~bit;
        if (Flags == 0) {
            onHide(view);
        }
    }
    WasShown = 0;
}
#endif

INCLUDE_ASM("ui/overlayman", renderBackForView__14cScreenOverlay);
#ifdef SKIP_ASM
void cScreenOverlay::renderBackForView()
{
    if (Flags != 0) {
        cGame* game = cAppMan::TheAppMan->Game;
        int view = game->CurrentView;
        if (Flags == 0xFFFFFFFF) {
            if (view == game->NumViews - 1) {
                cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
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

INCLUDE_ASM("ui/overlayman", renderFrontForView__14cScreenOverlay);
#ifdef SKIP_ASM
void cScreenOverlay::renderFrontForView()
{
    if (Flags != 0) {
        cGame* game = cAppMan::TheAppMan->Game;
        int view = game->CurrentView;
        if (Flags == 0xFFFFFFFF) {
            if (view == game->NumViews - 1) {
                cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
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

// Empty; nothing calls it.
void func_001A82E0()
{
}

INCLUDE_ASM("ui/overlayman", drawNumber__FP14cScreenOverlayiiffff);
#ifdef SKIP_ASM
// Descriptive name: beside the ePictureFlags, a bit of drawNumber's flags.
enum { NUMBER_FALLING_DIGITS = 0x80 };

// Draws a number and returns its width. The flags place it like a picture (ePictureFlags). With NUMBER_FALLING_DIGITS
// the digits are drawn one by one in cells of the same width, each falling from its own height (drop 0: in place).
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
    // The size of the number. Digits that fall are kept one by one, the last first, all as wide as the widest.
    if (flags & NUMBER_FALLING_DIGITS) {
        do {
            int digit = value % 10;
            value /= 10;
            sprintf(text, "%d", digit);
            overlay->TitleFont->textExtent(text, &extent, scale);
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
        overlay->TitleFont->textExtent(number, &extent, scale);
        width = extent.W;
        height = extent.H;
    }
    // Where it stands to x and y.
    if (flags & PICTURE_CENTRED) {
        if (flags & PICTURE_CENTRED_X) {
            x -= width * 0.5f;
        }
        if (flags & PICTURE_CENTRED_Y) {
            y -= height * 0.5f;
        }
    } else {
        if (flags & PICTURE_FROM_RIGHT) {
            x -= width;
        }
        if (flags & PICTURE_FROM_BOTTOM) {
            y -= height;
        }
    }
    if (flags & NUMBER_FALLING_DIGITS) {
        for (int i = 0; i < count; i++) {
            int digit = digits[count - i - 1];
            // How far it falls depends on the digit and its place.
            float distance = (i ^ digit) + 2.0f;
            if (distance > 4.0f) {
                distance *= 0.5f;
            }
            float top = y + distance * 200.0f * drop;
            sprintf(text, "%d", digit);
            float textWidth = overlay->TitleFont->textExtent(text, 0, scale);
            overlay->TitleFont->textShadowed(scale, x + (digitWidth - textWidth) * 0.5f, top, text);
            x += digitWidth;
        }
    } else {
        sprintf(text, "%d", value);
        overlay->TitleFont->textShadowed(scale, x, y, text);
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

INCLUDE_ASM("ui/overlayman", playPointSound__14cScreenOverlay);
#ifdef SKIP_ASM
void cScreenOverlay::playPointSound()
{
    gpBXAudio->PlayPointMove();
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

INCLUDE_ASM("ui/overlayman", playConfirmSound__14cScreenOverlay);
#ifdef SKIP_ASM
void cScreenOverlay::playConfirmSound()
{
    gpBXAudio->PlayMenuSelect();
}
#endif

INCLUDE_ASM("ui/overlayman", playRefusedSound__14cScreenOverlay);
#ifdef SKIP_ASM
void cScreenOverlay::playRefusedSound()
{
    gpBXAudio->PlayPointRefused();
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
                if (cAppMan::TheAppMan->Game->AI->isPadInUse(i) && cAppMan::TheAppMan->Pads->getKey(i)) {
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
    int pressed = device->Buttons & ~device->LastButtons;
    if (pressed) {
        HeldFrames = 0;
        HeldButtons = 0;
    }
    device->LastButtons |= device->Buttons & pressed;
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
                if (cAppMan::TheAppMan->Game->AI->isPadInUse(i)) {
                    buttons = cAppMan::TheAppMan->Pads->GetPad(i)->Buttons;
                    if (buttons != 0) {
                        pad = i;
                        if (buttons == HeldButtons) {
                            break;
                        }
                    }
                }
                i++;
            } while (i < cAppMan::TheAppMan->Pads->NumPads);
        }
        if (pad < 0) {
            HeldFrames = 0;
            HeldButtons = 0;
            return 0;
        }
    }
    cPadDevice* device = cAppMan::TheAppMan->Pads->GetPad(pad);
    buttons = device->Buttons;
    // Every 12th frame counts at first, after a second every other one.
    if (buttons != 0 && buttons == HeldButtons) {
        HeldFrames += 1;
        if (HeldFrames > 60) {
            if (HeldFrames & 1) {
                buttons = 0;
            }
        } else if (HeldFrames % 12) {
            buttons = 0;
        }
    } else {
        HeldFrames = 0;
        HeldButtons = buttons;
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
    MessageLines[0] = 0;
    PanelFlags = MOVE_NONE;
    PanelX = 0.0f;
    PanelStepX = 0.0f;
    PanelStepChangeX = 0.0f;
    PanelY = 0.0f;
    PanelStepY = 0.0f;
    PanelAlpha = 0.65f;
    PanelAlphaStep = 0.0f;
    PanelFullAlpha = 0.65f;
    TextX = 0.0f;
    TextStepX = 0.0f;
    TextStepChangeX = 0.0f;
    TextAlpha = 1.0f;
    TextAlphaStep = 0.0f;
    PanelDelay = 0.0f;
    TextFlags = MOVE_NONE;
    TitleX = 0.0f;
    TitleStepX = 0.0f;
    TitleY = 0.0f;
    TitleStepY = 0.0f;
    TitleFlags = TITLE_MOVE_NONE;
}
#endif

INCLUDE_ASM("ui/overlayman", startPanelMove__16cBackdropOverlayif);
#ifdef SKIP_ASM
// Starts the ways in that are asked for. The number is the full alpha with MOVE_FADE and the delay with MOVE_GROW.
void cBackdropOverlay::startPanelMove(int moves, float alphaOrDelay)
{
    PanelFlags = PanelFlags | moves;
    if (PanelFlags & MOVE_FADE) {
        PanelAlpha = 0.0f;
        PanelAlphaStep = 0.034f;
        PanelFullAlpha = alphaOrDelay;
    }
    if (PanelFlags & MOVE_FROM_LEFT) {
        PanelX = -640.0f;
        PanelStepX = 90.0f;
        PanelStepChangeX = -5.0f;
        PanelLastStepX = 10.0f;
    } else if (PanelFlags & MOVE_FROM_RIGHT) {
        PanelX = 640.0f;
        PanelStepX = -90.0f;
        PanelStepChangeX = 5.0f;
        PanelLastStepX = -10.0f;
    }
    if (PanelFlags & MOVE_FROM_TOP) {
        PanelY = -480.0f;
        PanelStepY = 20.0f;
    } else if (PanelFlags & MOVE_FROM_BOTTOM) {
        PanelY = 480.0f;
        PanelStepY = -20.0f;
    }
    if (PanelFlags & MOVE_GROW) {
        PanelHeight = 60.0f;
        PanelHeightStep = 13.0f;
        PanelFullHeight = 500.0f;
        PanelDelay = alphaOrDelay;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", startTextMove__16cBackdropOverlayif);
#ifdef SKIP_ASM
void cBackdropOverlay::startTextMove(int moves, float delay)
{
    TextDelay = delay;
    TextFlags = TextFlags | moves;
    if (TextFlags & MOVE_FADE) {
        TextAlpha = 0.0f;
        TextAlphaStep = 0.034f;
    }
    int flags = TextFlags;
    if (flags & MOVE_FROM_LEFT) {
        TextX = -640.0f;
        TextStepX = 10.0f;
        TextStepChangeX = 0.0f;
    } else if (flags & MOVE_FROM_RIGHT) {
        TextX = 640.0f;
        TextStepX = -90.0f;
        TextStepChangeX = 5.0f;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", startTitleMove__16cBackdropOverlayif);
#ifdef SKIP_ASM
void cBackdropOverlay::startTitleMove(int moves, float unused)
{
    TitleFlags = TitleFlags | moves;
    if (TitleFlags & TITLE_MOVE_FROM_LEFT) {
        TitleX = -850.0f;
        TitleStepX = 25.0f;
    }
    if (TitleFlags & TITLE_MOVE_FROM_TOP) {
        TitleY = -680.0f;
        TitleStepY = 16.0f;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", updateOverlay__16cBackdropOverlay);
#ifdef SKIP_ASM
void cBackdropOverlay::updateOverlay()
{
    Timeline.update();
    if (PanelFlags != MOVE_NONE) {
        updatePanelMove();
    }
    if (TextFlags != MOVE_NONE) {
        updateTextMove();
    }
    if (TitleFlags != TITLE_MOVE_NONE) {
        updateTitleMove();
    }
}
#endif

INCLUDE_ASM("ui/overlayman", updatePanelMove__16cBackdropOverlay);
#ifdef SKIP_ASM
void cBackdropOverlay::updatePanelMove()
{
    if (PanelFlags & MOVE_FADE) {
        PanelAlpha += PanelAlphaStep;
        if (PanelAlpha < 0.0f) {
            PanelAlpha = 0.0f;
            PanelAlphaStep = 0.0f;
        }
        if (PanelAlpha > PanelFullAlpha) {
            PanelAlpha = PanelFullAlpha;
            PanelAlphaStep = 0.0f;
        }
    }
    // From the sides the panel slows down as it comes in.
    PanelX += PanelStepX;
    PanelStepX += PanelStepChangeX;
    if (PanelFlags & MOVE_FROM_LEFT) {
        if (PanelX > 0.0f) {
            PanelX = 0.0f;
            PanelStepX = 0.0f;
            PanelStepChangeX = 0.0f;
        }
        if (PanelStepX < PanelLastStepX) {
            PanelStepX = PanelLastStepX;
        }
    } else if (PanelFlags & MOVE_FROM_RIGHT) {
        if (PanelX < 0.0f) {
            PanelX = 0.0f;
            PanelStepX = 0.0f;
            PanelStepChangeX = 0.0f;
        }
        if (PanelStepX > PanelLastStepX) {
            PanelStepX = PanelLastStepX;
        }
    }
    if (PanelFlags & MOVE_FROM_TOP) {
        PanelY += PanelStepY;
        if (PanelY > 0.0f) {
            PanelY = 0.0f;
            PanelStepY = 0.0f;
        }
    } else if (PanelFlags & MOVE_FROM_BOTTOM) {
        PanelY += PanelStepY;
        if (PanelY < 0.0f) {
            PanelY = 0.0f;
            PanelStepY = 0.0f;
        }
    }
    // It grows only after its delay.
    if (PanelDelay > 0.0f) {
        PanelDelay -= 1.0f;
        return;
    }
    if (PanelFlags & MOVE_GROW) {
        PanelHeight += PanelHeightStep;
        if (PanelHeight > PanelFullHeight) {
            PanelHeight = PanelFullHeight;
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", updateTextMove__16cBackdropOverlay);
#ifdef SKIP_ASM
void cBackdropOverlay::updateTextMove()
{
    if (TextDelay > 0.0f) {
        TextAlpha = 0.0f;
        TextDelay -= 1.0f;
    } else {
        int flags = TextFlags;
        if (flags & MOVE_FADE) {
            TextAlpha += TextAlphaStep;
            if (TextAlpha < 0.0f) {
                TextAlpha = 0.0f;
                TextAlphaStep = 0.0f;
            }
            if (TextAlpha > 1.0f) {
                TextAlpha = 1.0f;
                TextAlphaStep = 0.0f;
            }
        }
        // It slides in until it is at its place.
        TextX += TextStepX;
        TextStepX += TextStepChangeX;
        if ((flags & MOVE_FROM_LEFT) && TextX > 0.0f) {
            TextX = 0.0f;
            TextStepX = 0.0f;
            TextStepChangeX = 0.0f;
        } else if ((flags & MOVE_FROM_RIGHT) && TextX < 0.0f) {
            TextX = 0.0f;
            TextStepX = 0.0f;
            TextStepChangeX = 0.0f;
        }
    }
    // Both fonts draw everything moved by it.
    MenuFont->ShiftX = TextX;
    TitleFont->ShiftX = TextX;
}
#endif

INCLUDE_ASM("ui/overlayman", updateTitleMove__16cBackdropOverlay);
#ifdef SKIP_ASM
void cBackdropOverlay::updateTitleMove()
{
    int flags = TitleFlags;
    if (flags & TITLE_MOVE_FROM_LEFT) {
        TitleX += TitleStepX;
        if (TitleX > 0.0f) {
            TitleX = 0.0f;
            TitleStepX = 0.0f;
        }
    }
    if (flags & TITLE_MOVE_FROM_TOP) {
        TitleY += TitleStepY;
        if (TitleY > 0.0f) {
            TitleY = 0.0f;
            TitleStepY = 0.0f;
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", drawAnger__16cBackdropOverlayffff);
#ifdef SKIP_ASM
void cBackdropOverlay::drawAnger(float x, float y, float anger, float limit)
{
    int layer = cAppMan::TheAppMan->GraphicsMan->GetDrawLayer();
    if (anger <= 20.0f) {
        gShapeRenderer.setColour(tARGB(1.0f, 0.1f, 1.0f, 0.1f));
        MenuFont->textShadowed(0.9f, x, y, appText(kAggression_Level2_c));
    } else if (anger <= 60.0f) {
        gShapeRenderer.setColour(COLOUR_WHITE);
        MenuFont->textShadowed(0.9f, x, y, appText(kOvAggressionNeutral));
    } else if (anger <= 80.0f) {
        gShapeRenderer.setColour(tARGB(1.0f, 1.0f, 0.471f, 0.039f));
        MenuFont->textShadowed(0.9f, x, y, appText(kOvAggressionNeutral));
    } else {
        gShapeRenderer.setColour(tARGB(1.0f, 0.9f, 0.1f, 0.1f));
        MenuFont->textShadowed(0.9f, x, y, appText(kAggression_Level4_c));
    }
    cAppMan::TheAppMan->GraphicsMan->SetDrawLayer(layer);
}
#endif

INCLUDE_ASM("ui/overlayman", drawChangeBar__16cBackdropOverlayfffff);
#ifdef SKIP_ASM
// Draws a percentage bar for a change from one value to another, with the new value and a word for it.
void cBackdropOverlay::drawChangeBar(float x, float y, float from, float to, float time)
{
    float difference = to - from;
    tARGB base(1.0f, 0.0f, 0.0f, 0.8f);
    tARGB more(1.0f, 0.7f, 0.1f, 0.1f);
    tARGB less(1.0f, 0.1f, 0.7f, 0.1f);
    int layer = cAppMan::TheAppMan->GraphicsMan->GetDrawLayer();
    cAppMan::TheAppMan->GraphicsMan->SetTexture(-1, 0);
    gShapeRenderer.setColour(COLOUR_BLACK);
    cAppMan::TheAppMan->GraphicsMan->SetDrawLayer(RESULTS_LAYER_CHANGE_BAR_BACK);
    gShapeRenderer.drawRect(x, y, 70.0f, 13.0f);
    gShapeRenderer.setColour(base);
    // The part both values have, then the difference: red for more, green for less.
    float width;
    if (difference >= 0.0f) {
        width = from * 70.0f / 100.0f;
    } else {
        width = to * 70.0f / 100.0f;
    }
    cAppMan::TheAppMan->GraphicsMan->SetDrawLayer(RESULTS_LAYER_CHANGE_BAR);
    gShapeRenderer.drawRect(x, y, width, 13.0f);
    if (difference >= 0.0f) {
        gShapeRenderer.setColour(more);
    } else {
        gShapeRenderer.setColour(less);
    }
    gShapeRenderer.drawRect(x + width, y, difference * 70.0f / 100.0f, 13.0f);
    if (gGameData.countPlayers() == 1) {
        gShapeRenderer.setColour(COLOUR_WHITE);
        char text[16];
        if (difference > 0.0f) {
            sprintf(text, "+%2.f", difference);
        } else if (difference < 0.0f) {
            sprintf(text, "-%2.f", difference);
        } else {
            sprintf(text, "", difference);
        }
        libc__strcat(text, " =");
        MenuFont->textRight(0.65f, x + 70.0f + 80.0f, y, text);
    }
    gShapeRenderer.setColour(COLOUR_WHITE);
    char text[16];
    sprintf(text, "%2.f", to);
    libc__strcat(text, "%%");
    if (gGameData.countPlayers() == 1) {
        MenuFont->textShadowed(0.65f, x + 70.0f + 85.0f, y, text);
    } else {
        MenuFont->textShadowed(0.65f, x + 70.0f + 7.0f, y, text);
    }
    // The word for the new value.
    if (to <= 20.0f) {
        gShapeRenderer.setColour(tARGB(1.0f, 0.1f, 1.0f, 0.1f));
        MenuFont->textCentred(0.65f, x + 35.0f, y - 13.0f, appText(kAggression_Level2_c));
    } else if (to <= 60.0f) {
        gShapeRenderer.setColour(COLOUR_WHITE);
        MenuFont->textCentred(0.65f, x + 35.0f, y - 13.0f, appText(kOvAggressionNeutral));
    } else if (to <= 80.0f) {
        gShapeRenderer.setColour(tARGB(1.0f, 1.0f, 0.471f, 0.039f));
        MenuFont->textCentred(0.65f, x + 35.0f, y - 13.0f, appText(kOvAggressionNeutral));
    } else {
        gShapeRenderer.setColour(tARGB(1.0f, 0.9f, 0.1f, 0.1f));
        MenuFont->textCentred(0.65f, x + 35.0f, y - 13.0f, appText(kAggression_Level4_c));
    }
    if (gGameData.countPlayers() == 1) {
        // An arrow to the side it changes to.
        if (difference < 0.0f) {
            gShapeRenderer.setColour(COLOUR_GREEN);
            drawPicture(PICTURE_ARROW_LEFT, x - 20.0f - time, y, 0, 0.6f, 0.6f);
        } else if (difference > 0.0f) {
            gShapeRenderer.setColour(COLOUR_RED);
            drawPicture(PICTURE_ARROW_RIGHT, x + 70.0f + 6.0f + time, y, 0, 0.6f, 0.6f);
        }
    }
    cAppMan::TheAppMan->GraphicsMan->SetDrawLayer(layer);
}
#endif

// Empty; nothing calls it.
void func_001A9920()
{
}

INCLUDE_ASM("ui/overlayman", drawTitle__16cBackdropOverlayPCUsif);
#ifdef SKIP_ASM
void cBackdropOverlay::drawTitle(const unsigned short* text, int layer, float y)
{
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    float scale = 0.79f;
    float inset = -2.0f;
    float shift = 0.0f;
    float scaleX = 0.9f;
    float scaleY = 0.87f;
    graphics->SetDepthMask(0);
    graphics->SetBlendMode(GM_BLEND_ALPHA);
    graphics->SetTextureClamp(GM_CLAMP_EDGE, 0);
    gShapeRenderer.setColour(COLOUR_WHITE);
    graphics->SetDrawLayer(layer);
    float width = TitleFont->textExtent(text, 0, scale) + inset + 10.0f;
    drawPicture(PICTURE_TITLE_LEFT, TitleX - shift, TitleY + y, 0, scaleX, scaleY);
    float edge = getOverlayPicture(PICTURE_TITLE_LEFT)->Width * scaleX;
    drawPicture(PICTURE_TITLE_MIDDLE, TitleX - shift + edge, TitleY + y, 0, width, scaleY);
    drawPicture(PICTURE_TITLE_RIGHT, TitleX - shift + edge + width, TitleY + y, 0, scaleX, scaleY);
    gShapeRenderer.setColour(COLOUR_WHITE);
    graphics->SetDrawLayer(layer + 2);
    TitleFont->textShadowed(scale, TitleX + edge - shift + inset, TitleY + y + 7.0f, text);
}
#endif

INCLUDE_ASM("ui/overlayman", drawBackdrop__16cBackdropOverlayfi);
#ifdef SKIP_ASM
void cBackdropOverlay::drawBackdrop(float height, int layer)
{
    if (PanelFlags & MOVE_GROW) {
        PanelFullHeight = height;
    } else {
        PanelHeight = height;
    }
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    gShapeRenderer.Depth = 0.15f;
    graphics->SetDepthMask(1);
    graphics->SetPixelTest(GM_DEPTHTEST_ALWAYS, GM_ALPHATEST_GREATER, 0.08f);
    graphics->SetBlendMode(GM_BLEND_ALPHA);
    graphics->SetTextureClamp(GM_CLAMP_EDGE, 0);
    // A corner's picture is half as wide as the panel, so that the four meet in the middle.
    float width = getOverlayPicture(PICTURE_PANEL_CORNER)->Width;
    float corner = getOverlayPicture(PICTURE_PANEL_CORNER)->Height;
    float scale = 340.0f / width;
    float scaledWidth = scale * width;
    float half = PanelHeight * 0.5f;
    float left = PanelX - 20.0f;
    float middle = PanelX + 320.0f;
    float top = 240.0f - half;
    float bottom = half + 240.0f - corner;
    float edgeY = corner * 0.21f;
    float insetY = corner * 0.26f;
    float edgeX = scaledWidth * 0.455f;
    gShapeRenderer.setColour(tARGB(PanelAlpha, 0.1f, 0.1f, 0.1f));
    gShapeRenderer.Colour.A = PanelAlpha;
    graphics->SetDrawLayer(layer);
    // The dark filling: the middle, and a narrower strip above and below it, between the round corners.
    cAppMan::TheAppMan->GraphicsMan->SetTexture(-1, 0);
    gShapeRenderer.drawRect(left, PanelY + top + corner - edgeY, 680.0f,
        PanelHeight - corner - corner + edgeY + edgeY);
    float innerX = left + edgeX;
    float innerWidth = (scaledWidth - edgeX) * 2.0f;
    float innerHeight = corner - edgeY - insetY;
    gShapeRenderer.drawRect(innerX, PanelY + top + insetY, innerWidth, innerHeight);
    gShapeRenderer.drawRect(innerX, PanelY + bottom + edgeY, innerWidth, innerHeight);
    // The four corners above it, all from one picture.
    gShapeRenderer.setColour(COLOUR_WHITE);
    graphics->SetDrawLayer(layer + 1);
    drawPicture(PICTURE_PANEL_CORNER, left, PanelY + top, PICTURE_UPSIDE_DOWN, scale, 1.0f);
    drawPicture(PICTURE_PANEL_CORNER, middle, PanelY + top, PICTURE_MIRRORED | PICTURE_UPSIDE_DOWN, scale, 1.0f);
    drawPicture(PICTURE_PANEL_CORNER, left, PanelY + bottom, 0, scale, 1.0f);
    drawPicture(PICTURE_PANEL_CORNER, middle, PanelY + bottom, PICTURE_MIRRORED, scale, 1.0f);
}
#endif

INCLUDE_ASM("ui/overlayman", drawBox__16cBackdropOverlayiffff);
#ifdef SKIP_ASM
// Draws the filling of a box. For the frame only the draw layer goes up, nothing is drawn.
void cBackdropOverlay::drawBox(int parts, float x, float y, float width, float height)
{
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    graphics->SetBlendMode(GM_BLEND_ALPHA);
    tOverlayPicture* picture = static_cast<tOverlayPicture*>(getOverlayPicture(PICTURE_BOX_FILLING));
    if (parts & BOX_FILLING) {
        float scaleY = (height - 0.5f) / picture->Height;
        float scaleX = width / picture->Width;
        drawPicture(PICTURE_BOX_FILLING, x, y, 0, scaleX, scaleY);
    }
    if (parts & BOX_FRAME) {
        int layer = graphics->GetDrawLayer();
        graphics->SetDrawLayer(layer + 1);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", setMessage__16cBackdropOverlayPCUsT1T1T1T1);
#ifdef SKIP_ASM
// Opens the dialogue and measures it.
void cBackdropOverlay::setMessage(const unsigned short* line0, const unsigned short* line1,
                                  const unsigned short* prompt0, const unsigned short* prompt1,
                                  const unsigned short* prompt2)
{
    MessageLines[0] = line0;
    MessageLines[1] = line1;
    AcceptPrompt = prompt0;
    CancelPrompt = prompt2;
    RefusePrompt = prompt1;
    int width0 = line0 != 0 ? MenuFont->textExtent(line0, 0, 1.0f) : 0;
    int width1 = line1 != 0 ? MenuFont->textExtent(line1, 0, 1.0f) : 0;
    int prompts = prompt0 != 0 ? MenuFont->textExtent(prompt0, 0, 1.0f) + 40 : 0;
    prompts += prompt1 != 0 ? MenuFont->textExtent(prompt1, 0, 1.0f) + 40 : 0;
    int total = prompts + (prompt2 != 0 ? MenuFont->textExtent(prompt2, 0, 1.0f) + 40 : 0);
    int width = width1 < width0 ? width0 : width1;
    if (total >= width) {
        width = total;
    }
    MessageWidth = width + 0.0f + 0.0f;
    MessageHeight = 70.0f;
    if (line0 != 0) {
        MessageHeight = 100.0f;
    }
    if (line1 != 0) {
        MessageHeight += 30.0f;
    }
    PromptsLeft = (MessageWidth - total) * 0.5f;
}
#endif

INCLUDE_ASM("ui/overlayman", drawPromptMessage__16cBackdropOverlay);
#ifdef SKIP_ASM
void cBackdropOverlay::drawPromptMessage()
{
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    graphics->SetBlendMode(GM_BLEND_ALPHA);
    graphics->SetTextureClamp(GM_CLAMP_EDGE, 0);
    int layer = graphics->GetDrawLayer();
    graphics->SetDrawLayer(0x12); // nothing is drawn in it: drawBackdrop sets its own
    float left = 320.0f - MessageWidth * 0.5f;
    float top = 240.0f - MessageHeight * 0.5f;
    drawBackdrop(165.0f, PROMPT_LAYER_PANEL);
    graphics->SetDrawLayer(DRAW_LAYER_TOP);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    // The message's lines.
    float y = top + 20.0f;
    for (int i = 0; i < 2; i++) {
        if (!MessageLines[i]) {
            break;
        }
        float width = MenuFont->textExtent(MessageLines[i], 0, 1.0f);
        MenuFont->textShadowed(1.0f, left + (MessageWidth - width) * 0.5f, y, MessageLines[i]);
        y += 30.0f;
    }
    // The answers side by side, each behind its button.
    float x = left + PromptsLeft;
    if (AcceptPrompt) {
        drawPicture(PICTURE_X, x, y, 0, 1.0f, 1.0f);
        x += 23.0f;
        MenuFont->textShadowed(1.0f, x, y + 2.0f, AcceptPrompt);
        x += MenuFont->textExtent(AcceptPrompt, 0, 1.0f) + 40.0f - 23.0f;
    }
    if (RefusePrompt) {
        drawPicture(PICTURE_CIRCLE, x, y, 0, 1.0f, 1.0f);
        x += 23.0f;
        MenuFont->textShadowed(1.0f, x, y + 2.0f, RefusePrompt);
        x += MenuFont->textExtent(RefusePrompt, 0, 1.0f) + 40.0f - 23.0f;
    }
    if (CancelPrompt) {
        drawPicture(PICTURE_TRIANGLE, x, y, 0, 1.0f, 1.0f);
        MenuFont->textShadowed(1.0f, x + 23.0f, y + 2.0f, CancelPrompt);
        MenuFont->textExtent(CancelPrompt, 0, 1.0f);
    }
    graphics->SetDrawLayer(layer);
}
#endif

void cBackdropOverlay::onShow(int view)
{
}

INCLUDE_ASM("ui/overlayman", drawMenu__16cBackdropOverlayffiPCUsfPPCUsiiiiiPb);
#ifdef SKIP_ASM
void cBackdropOverlay::drawMenu(float x, float y, int align, const unsigned short* title, float scale,
                                const unsigned short** texts, int count, int selected, int picture, int unused,
                                int animate, bool* enabled)
{
    float left = x;
    float top = y;
    // The selected text grows and shrinks a little with each frame.
    if (animate && enabled[selected]) {
        if (gSelectedTextScale > 1.1f || gSelectedTextScale < 0.99f) {
            gSelectedTextScaleStep = -gSelectedTextScaleStep;
        }
        gSelectedTextScale += gSelectedTextScaleStep;
    }
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    graphics->SetBlendMode(GM_BLEND_ALPHA);
    graphics->SetTextureClamp(GM_CLAMP_EDGE, 0);
    float lineHeight = MenuFont->MaxCharHeight * scale + 4.0f;
    // Where the menu stands to x and y.
    if (align & (MENU_UP_TO_Y | MENU_CENTRED_Y)) {
        float total = count * lineHeight;
        if (title) {
            total += lineHeight * 1.2f + 9.0f;
        }
        if (align & MENU_UP_TO_Y) {
            top = y - total;
        } else {
            top = y - total * 0.5f;
        }
    }
    float width = 0.0f;
    if (title || (align & (MENU_UP_TO_X | MENU_CENTRED_X))) {
        for (int i = 0; i < count; i++) {
            float textWidth = MenuFont->textExtent(texts[i], 0, scale);
            if (width < textWidth) {
                width = textWidth;
            }
        }
        if (align & MENU_UP_TO_X) {
            left = x - width;
        } else if (align & MENU_CENTRED_X) {
            left = x - width * 0.5f;
        }
    }
    // The title above the lines, the button's picture beside the selected one.
    if (title) {
        float titleX = left + width * 0.5f;
        titleX -= MenuFont->textExtent(title, 0, 1.2f) * 0.5f;
        gShapeRenderer.setColour(COLOUR_WHITE);
        gShapeRenderer.scaleAlpha(TextAlpha);
        MenuFont->textShadowed(1.2f, titleX, top, title);
        top += MenuFont->MaxCharHeight * 1.2f + 9.0f;
    }
    if (picture >= 0) {
        gShapeRenderer.setColour(COLOUR_WHITE);
        gShapeRenderer.scaleAlpha(TextAlpha);
        float pictureY;
        if (selected >= 0) {
            pictureY = top + lineHeight * selected + MenuFont->MaxCharHeight * scale * 0.5f;
        } else {
            pictureY = top + MenuFont->MaxCharHeight * scale * 0.5f;
        }
        drawPictureScaled(getOverlayPicture(picture), left + -16.0f, pictureY, PICTURE_CENTRED, 0.9f, 0.9f);
    }
    // The lines: the selected one yellow, those that can't be chosen grey.
    for (int i = 0; i < count; i++) {
        if (i == selected) {
            gShapeRenderer.setColour(COLOUR_YELLOW);
            float height = MenuFont->MaxCharHeight * scale;
            float offset = (height * gSelectedTextScale - height) * 0.5f;
            if (!enabled[i]) {
                gShapeRenderer.setColour(tARGB(1.0f, 0.4f, 0.4f, 0.4f));
            }
            gShapeRenderer.scaleAlpha(TextAlpha);
            MenuFont->textShadowed(scale * gSelectedTextScale, left, top - offset, texts[i]);
        } else {
            gShapeRenderer.setColour(COLOUR_WHITE);
            if (!enabled[i]) {
                gShapeRenderer.setColour(tARGB(1.0f, 0.4f, 0.4f, 0.4f));
            }
            gShapeRenderer.scaleAlpha(TextAlpha);
            MenuFont->textShadowed(scale, left, top, texts[i]);
        }
        top += lineHeight;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", getMessageAnswer__16cBackdropOverlayi);
#ifdef SKIP_ASM
// Closes the message when one of its prompts is chosen.
int cBackdropOverlay::getMessageAnswer(int pad)
{
    int buttons = getPressed(-1);
    if (RefusePrompt != 0 && (buttons & PAD_CIRCLE)) {
        playBackSound();
        MessageLines[0] = 0;
        return ANSWER_REFUSE;
    }
    if (CancelPrompt != 0 && (buttons & (PAD_TRIANGLE | PAD_SELECT))) {
        playBackSound();
        MessageLines[0] = 0;
        return ANSWER_CANCEL;
    }
    if (AcceptPrompt != 0 && (buttons & PAD_X)) {
        playConfirmSound();
        MessageLines[0] = 0;
        return ANSWER_ACCEPT;
    }
    return ANSWER_NONE;
}
#endif

INCLUDE_ASM("ui/overlayman", __15cResultsOverlayi);
#ifdef SKIP_ASM
cResultsOverlay::cResultsOverlay()
{
    gHiScoreTitles[0] = appText(kHSCatMultiRaceTime);
    gHiScoreTitles[1] = appText(kHSCatTrickPoints);
    gHiScoreTitles[2] = appText(kHSCatMultiRaceTime);
    BlinkOn = 0;
    BlinkTicks = 0;
    FirstColumnIsPlace = 0;
    SmallTitle = 0;
    FirstHeadingRight = 0;
    SmallThirdHeading = 0;
}
#endif

INCLUDE_ASM("ui/overlayman", setRowLayout__15cResultsOverlayff);
#ifdef SKIP_ASM
// Lays out the 17 positions of gResultsRowPositions: the first below y, each next one a step further down.
void cResultsOverlay::setRowLayout(float y, float spacing)
{
    gResultsHeadingY = y;
    float height = MenuFont->MaxCharHeight * 0.85f;
    gResultsRowPositions[0] = y + height + 12.0f;
    float step = height + spacing;
    for (int i = 1; i <= 16; i++) {
        gResultsRowPositions[i] = gResultsRowPositions[i - 1] + step;
    }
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
    float top = (480.0f - y) * 0.5f + getOverlayPicture(PICTURE_PANEL_CORNER)->Height;
    drawBackdrop(y, RESULTS_LAYER_PANEL);
    cAppMan::TheAppMan->GraphicsMan->SetDrawLayer(RESULTS_LAYER_TEXT);
    gShapeRenderer.setColour(tARGB(1.0f, 0.537f, 0.773f, 0.827f));
    gShapeRenderer.scaleAlpha(TextAlpha);
    top += 7.0f;
    const void* texts = cAppMan::TheAppMan->TextTable;
    TitleFont->textShadowed(0.78f, 116.0f, top,
        LOCALE_getstr(texts, gGameData.getTrackNameId(gGameData.Roster.Course)));
}
#endif

INCLUDE_ASM("ui/overlayman", drawColumnDivider__15cResultsOverlay);
#ifdef SKIP_ASM
void cResultsOverlay::drawColumnDivider()
{
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    graphics->SetDrawLayer(RESULTS_LAYER_DIVIDER);
    gShapeRenderer.setColour(COLOUR_WHITE);
    graphics->SetTexture(-1, 0);
    graphics->SetBlendMode(GM_BLEND_ALPHA);
    if (gGameData.Roster.Mode == kGameModePracticeShowoff) {
        gShapeRenderer.drawRect(286.5f, 155.0f, 3.0f, 260.0f);
    } else {
        gShapeRenderer.drawRect(316.5f, 120.0f, 3.0f, 214.0f);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", updateOverlay__15cResultsOverlay);
#ifdef SKIP_ASM
void cResultsOverlay::updateOverlay()
{
    cBackdropOverlay::updateOverlay();
    BlinkOn = 0;
    BlinkTicks++;
    if (BlinkTicks < 36) {
        BlinkOn = 1;
    } else if (BlinkTicks >= 55) {
        BlinkTicks = 0;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", renderFront__15cResultsOverlay);
#ifdef SKIP_ASM
// Does not match yet, see doc/problematic_functions.md
void cResultsOverlay::renderFront()
{
    float top = (480.0f - PanelHeight) * 0.5f + getOverlayPicture(PICTURE_PANEL_CORNER)->Height;
    cAppMan::TheAppMan->GraphicsMan->SetDrawLayer(RESULTS_LAYER_TEXT);
    gShapeRenderer.setColour(COLOUR_WHITE);
    gShapeRenderer.scaleAlpha(TextAlpha);
    float titleScale = 1.0f;
    if (SmallTitle) {
        titleScale = 0.8f;
    }
    float titleLeft = 116.0f;
    if (cAppMan::TheAppMan->Language == kLanguageGerman && SmallTitle) {
        titleLeft = 76.0f;
    }
    TitleFont->textShadowed(titleScale, titleLeft, top + 7.0f + 23.0f, gResultsTitle);
    // The headings of the columns.
    for (int i = 0; i < NumColumns; i++) {
        if (gResultsHeadings[i]) {
            float x;
            if (gResultsColumnAlign[i] == kResultsAlignRight || (i == 0 && FirstHeadingRight)) {
                x = gResultsColumnPositions[i + 1] - TitleFont->textExtent(gResultsHeadings[i], 0, 0.7f);
            } else if (gResultsColumnAlign[i] == kResultsAlignLeft) {
                x = gResultsColumnPositions[i];
            } else if (gResultsColumnAlign[i] == kResultsAlignCentre) {
                x = (gResultsColumnPositions[i + 1] + gResultsColumnPositions[i] -
                     TitleFont->textExtent(gResultsHeadings[i], 0, 0.7f)) * 0.5f;
            }
            gShapeRenderer.setColour(COLOUR_YELLOW);
            gShapeRenderer.scaleAlpha(TextAlpha);
            float shift = 0.0f;
            float scale;
            if (i == 2 && SmallThirdHeading) {
                scale = 0.6f;
                shift = 2.0f;
            } else {
                scale = 0.7f;
            }
            TitleFont->textShadowed(scale, x, gResultsHeadingY + -8.0f + shift, gResultsHeadings[i]);
        }
    }
    float scale = 0.85f;
    if (gGameData.Roster.Mode == kGameModePracticeFreeride && gGameData.Roster.Count == 2) {
        scale = 0.8f;
    }
    // The table. Of a row's and a column's colour the higher one counts.
    for (int row = 0; row < NumRows; row++) {
        for (int column = 0; column < NumColumns; column++) {
            bool plain = false;
            gShapeRenderer.setColour(COLOUR_WHITE);
            gShapeRenderer.scaleAlpha(TextAlpha);
            if (gResultsRowColours[row] != kResultsColourNone || gResultsColumnColours[column] != kResultsColourNone) {
                tResultsColour colour = gResultsColumnColours[column];
                if (colour < gResultsRowColours[row]) {
                    colour = gResultsRowColours[row];
                }
                switch (colour) {
                case kResultsColourYellow:
                    gShapeRenderer.setColour(COLOUR_YELLOW);
                    gShapeRenderer.scaleAlpha(TextAlpha);
                    break;
                case kResultsColourOrange:
                    gShapeRenderer.setColour(1.0f, 1.0f, 0.5f, 0.0f);
                    gShapeRenderer.scaleAlpha(TextAlpha);
                    break;
                case kResultsColourWhite:
                    plain = true;
                    gShapeRenderer.setColour(COLOUR_WHITE);
                    gShapeRenderer.scaleAlpha(TextAlpha);
                    break;
                }
            }
            if (gResultsText[column][row]) {
                cFont* font = MenuFont;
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
                if (column == 0 && FirstColumnIsPlace == 1) {
                    font->textShadowed(scale, x, gResultsRowPositions[row], gResultsText[0][row]);
                } else if (plain) {
                    font->textShadowed(scale, x, gResultsRowPositions[row], gResultsText[column][row]);
                } else {
                    font->textShadowed(scale, x, gResultsRowPositions[row], gResultsText[column][row]);
                }
            }
        }
    }
    // The menu in the lower right corner.
    if (NumEntries > 0) {
        const unsigned short* texts[12];
        bool enabled[12];
        for (int i = 0; i < NumEntries; i++) {
            texts[i] = Entries[i].Text;
            enabled[i] = true;
        }
        drawMenu(600.0f, (PanelHeight + 480.0f) * 0.5f - 40.0f, MENU_UP_TO_X | MENU_UP_TO_Y, 0, 0.73f, texts,
            NumEntries, SelectedEntry, PICTURE_X, 1, 1, enabled);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", __17cPauseMenuOverlayi);
#ifdef SKIP_ASM
cPauseMenuOverlay::cPauseMenuOverlay()
{
    gPauseOptionTexts[0] = appText(kPauseHUDDetailHi);
    gPauseOptionTexts[1] = appText(kPauseHUDDetailMed);
    gPauseOptionTexts[2] = appText(kPauseHUDDetailLow);
    MEM_fill(Pages, 0, sizeof Pages);
    setUpMainPage();
    setUpOptionsPage();
    PageDepth = -1;
    TrickInfo.Font = reinterpret_cast<cFont*>(cAppMan::TheAppMan->MenuFont);
    gGameData.HasQuit = false;
    gGameData.HasNextEvent = 0;
    gGameData.HasNewRank = 0;
}
#endif

INCLUDE_ASM("ui/overlayman", onShow__17cPauseMenuOverlayi);
#ifdef SKIP_ASM
void cPauseMenuOverlay::onShow(int view)
{
    cBackdropOverlay::onShow(view);
    pushPage(kPausePage_Main);
    startPanelMove(MOVE_GROW, 0.0f);
    startPanelMove(MOVE_FADE, 0.88f);
    startTextMove(MOVE_FADE, 0.0f);
    startTitleMove(TITLE_MOVE_FROM_LEFT, 0.0f);
    IsQuitting = 1;
    TrickBookPage =
        reinterpret_cast<tTrickBook*>(
            gGameData.getTrickBook(cAppMan::TheAppMan->Game->OverlayMan->ActivePad))->getFirstNotDone();
    // Past the 30 tricks of the six pages it opens at the last page.
    if (TrickBookPage == -1 || TrickBookPage >= 30) {
        TrickBookPage = getFirstOfPage(5);
    }
    tPauseMenuPage* page = &Pages[kPausePage_Options];
    // The options show what is set now. A full volume or brightness is 50 on its bar.
    for (int i = 0; i < page->NumLines; i++) {
        tPauseMenuEntry* entry = &page->Entries[i];
        switch (entry->Id) {
        case PAUSE_MASTER_VOLUME:
            entry->Value = static_cast<int>(gpBXAudio->GetCurrSetVolume(keVolumeControl_Master) * 50.0f);
            break;
        case PAUSE_MUSIC_VOLUME:
            entry->Value = static_cast<int>(gpBXAudio->GetCurrSetVolume(keVolumeControl_Music) * 50.0f);
            break;
        case PAUSE_SPEECH_VOLUME:
            entry->Value = static_cast<int>(gpBXAudio->GetCurrSetVolume(keVolumeControl_PA) * 50.0f);
            break;
        case PAUSE_SFX_VOLUME:
            entry->Value = static_cast<int>(gpBXAudio->GetCurrSetVolume(keVolumeControl_SFX) * 50.0f);
            break;
        case PAUSE_CHARACTER_SPEECH:
            entry->Value = static_cast<int>(gpBXAudio->GetCurrSetVolume(keVolumeControl_Character) * 50.0f);
            break;
        case PAUSE_SONG:
            entry->Value = gpBXAudio->CurrentSong;
            break;
        case PAUSE_BRIGHTNESS:
            entry->Value = static_cast<int>(cAppMan::TheAppMan->getBrightness() * 50.0f);
            break;
        case PAUSE_HUD_DETAIL:
            entry->Value = getHUDDetail(cAppMan::TheAppMan->Game);
            break;
        case PAUSE_SPLIT_SCREEN:
            entry->Value = cAppMan::TheAppMan->Game->getSplitMode();
            break;
        case PAUSE_CAMERA_1:
            entry->Value = getCamera(0)->getViewNumber();
            break;
        case PAUSE_CAMERA_2:
            entry->Value = getCamera(1)->getViewNumber();
            break;
        default:
            entry->Value = 0;
            break;
        }
    }
    TrickBookOpen = 0;
    SaveState = SAVE_NONE;
}
#endif

INCLUDE_ASM("ui/overlayman", renderBack__17cPauseMenuOverlay);
#ifdef SKIP_ASM
void cPauseMenuOverlay::renderBack()
{
    tPauseMenuPage* page = OpenPages[PageDepth];
    if (MessageLines[0]) {
        drawPromptMessage();
        return;
    }
    if (SaveState == SAVE_RUNNING) {
        return;
    }
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    float base = 100.0f;
    if (PageDepth == 0) {
        base = 95.0f;
    }
    float height = page->NumLines * (MenuFont->MaxCharHeight * 0.92f + 4.0f) + base;
    if (TrickBookOpen) {
        height += 120.0f;
    }
    drawBackdrop(height, MENU_LAYER_PANEL);
    graphics->SetDrawLayer(MENU_LAYER_CONTENTS);
    if (page->DrawBack) {
        (this->*page->DrawBack)();
    }
    float y = (height + 480.0f) * 0.5f - 40.0f;
    const unsigned short* prompt = appText(kPauseBack);
    bool enabled = true;
    if (cBackdropOverlay::PanelFullHeight == PanelHeight) {
        drawMenu(600.0f, y, MENU_UP_TO_X | MENU_UP_TO_Y, 0, 0.73f, &prompt, 1, -1, PICTURE_TRIANGLE, 1, 0, &enabled);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", renderFront__17cPauseMenuOverlay);
#ifdef SKIP_ASM
void cPauseMenuOverlay::renderFront()
{
    if (MessageLines[0] == 0) {
        if (SaveState == SAVE_RUNNING) {
            drawManager();
        } else {
            tPauseMenuPage* page = OpenPages[PageDepth];
            if (page->DrawFront) {
                (this->*page->DrawFront)();
            }
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", updateOverlay__17cPauseMenuOverlay);
#ifdef SKIP_ASM
// Descriptive name: starts to save the game's settings on a memory card.
#define START_SAVING_SETTINGS()             \
    TitleText = kOVSaveSettings;            \
    ManagerGainState();                     \
    writeSetSize(sizeof(tGameOptions));     \
    writeSetFileType(kMCFileType_Settings); \
    ManagerStart()

void cPauseMenuOverlay::updateOverlay()
{
    cBackdropOverlay::updateOverlay();
    // The settings are being saved before the race is left.
    if (SaveState == SAVE_RUNNING) {
        update();
        if (isManagerDone()) {
            if (isManagerSaved()) {
                gGameData.HasQuit = true;
                gGameData.applyOptions();
                gGameData.clearAllNew();
                gGameData.NextScreen = NEXT_FRONT_END;
                cAppMan::TheAppMan->Game->IsLeaving = 1;
            }
            SaveState = SAVE_NONE;
            ManagerLoseState();
            return;
        }
    } else if (MessageLines[0] != 0) {
        int result = getMessageAnswer(-1);
        if (result == ANSWER_NONE) {
            return;
        }
        if (result == ANSWER_REFUSE && SaveState != SAVE_ASKED) {
            return;
        }
        if (result == ANSWER_CANCEL) {
            SaveState = SAVE_NONE;
            return;
        }
        if (result == ANSWER_ACCEPT && SaveState == SAVE_ASKED) {
            SaveState = SAVE_RUNNING;
            for (int i = 0; i < 4; i++) {
                gGameData.clearNew(gGameData.getSlotId(i));
            }
            START_SAVING_SETTINGS();
            return;
        }
        // The question was answered with yes: quit or restart.
        if (IsQuitting != 0) {
            gGameData.HasQuit = true;
            gGameData.applyOptions();
            gGameData.clearAllNew();
            gGameData.NextScreen = NEXT_FRONT_END;
            cAppMan::TheAppMan->Game->IsLeaving = 1;
        } else {
            for (int i = 0; i < 4; i++) {
                gGameData.clearNew(gGameData.getSlotId(i));
            }
            if (cAppMan::TheAppMan->Game->LessonMan != 0) {
                cAppMan::TheAppMan->Game->LessonMan->restart();
            } else {
                cAppMan::TheAppMan->Game->restart();
            }
        }
        popPage();
        return;
    } else {
        tPauseMenuPage* page = OpenPages[PageDepth];
        if (page->Update) {
            (this->*page->Update)();
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", pushPage__17cPauseMenuOverlayi);
#ifdef SKIP_ASM
void cPauseMenuOverlay::pushPage(int index)
{
    if (PageDepth >= 0) {
        tPauseMenuPage* page = OpenPages[PageDepth];
        if (page->Close) {
            (this->*page->Close)(0);
        }
    }
    PageDepth++;
    OpenPages[PageDepth] = &Pages[index];
    if (PageDepth == 0) {
        gpBXAudio->PauseAudio();
        gpBXAudio->PlayPauseSound();
    }
    tPauseMenuPage* page = OpenPages[PageDepth];
    page->SelectedLine = 0;
    if (page->Open) {
        (this->*page->Open)();
    }
}
#endif

INCLUDE_ASM("ui/overlayman", popPage__17cPauseMenuOverlay);
#ifdef SKIP_ASM
void cPauseMenuOverlay::popPage()
{
    tPauseMenuPage* page = OpenPages[PageDepth];
    if (page->Close) {
        (this->*page->Close)(1);
    }
    PageDepth--;
    if (PageDepth < 0) {
        cAppMan::TheAppMan->Game->OverlayMan->hideOverlay(kOverlayPauseMenu, -1);
        if (cAppMan::TheAppMan->Game->IsLeaving != 1) {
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
    tPauseMenuPage* page = &Pages[kPausePage_Main];
    page->Title = appText(kPauseMainTitle);
    page->Entries[0].Set(PAUSE_CONTINUE, 0, 0, false, appText(kPauseMainContinue));
    page->Entries[1].Set(PAUSE_RESTART, 0, 0, false, appText(kPauseMainRestart));
    page->Entries[2].Set(PAUSE_OPTIONS, 0, 0, false, appText(kPauseMainOptions));
    page->Entries[3].Set(PAUSE_QUIT, 0, 0, false, appText(kPauseMainQuit));
    page->Entries[4].Set(PAUSE_TRICK_BOOK, 0, 0, false, appText(kPauseTrickBook));
    page->NumLines = 5;
    page->Update = &cPauseMenuOverlay::updateMainPage;
    page->DrawBack = &cPauseMenuOverlay::drawMainPage;
}
#endif

INCLUDE_ASM("ui/overlayman", drawMainPage__17cPauseMenuOverlay);
#ifdef SKIP_ASM
void cPauseMenuOverlay::drawMainPage()
{
    tPauseMenuPage* page = &Pages[kPausePage_Main];
    const unsigned short* texts[12];
    bool enabled[12];
    for (int i = 0; i < page->NumLines; i++) {
        texts[i] = page->Entries[i].Text;
        enabled[i] = true;
    }
    cAppMan::TheAppMan->GraphicsMan->SetDrawLayer(MENU_LAYER_CONTENTS);
    float top = (480.0f - PanelHeight) * 0.5f;
    if (TrickBookOpen) {
        int id = cAppMan::TheAppMan->Game->OverlayMan->ActivePad;
        tTrickBook* info = gGameData.getTrickBook(id);
        int level = info->countCompletePages();
        // With all six pages done the last one stays open.
        if (level == 6) {
            level = 5;
        }
        int rider = gGameData.getRiderId(id);
        drawMenu(233.0f, top + 95.0f, MENU_CENTRED_Y, 0, 0.92f, texts, page->NumLines, page->SelectedLine, -1, 1, 0,
            enabled);
        drawTitle(page->Title, MENU_LAYER_CONTENTS, top + -8.0f);
        // The rider, the page and the number of the trick.
        gShapeRenderer.setColour(COLOUR_YELLOW);
        TitleFont->textShadowed(0.9f, 40.0f, 242.0f, riderRecord(rider).Name);
        unsigned short title[16];
        formatText(title, appText(kPauseTrickChapter), level + 1);
        TitleFont->textCentred(0.9f, 320.0f, 242.0f, title);
        gShapeRenderer.setColour(COLOUR_YELLOW);
        unsigned short number[32];
        formatText(number, appText(kTT_whichtrick), TrickBookPage + 1);
        TitleFont->textCentred(0.76f, 550.0f, 245.0f, number);
        gShapeRenderer.setColour(COLOUR_WHITE);
        // The trick's name, a little smaller if it is long, and the buttons for it.
        char name[0x100];
        gGenTrickName(name, &getTrickDef(rider, TrickBookPage)->Name);
        if (static_cast<unsigned int>(libc__strlen(name)) < 50) {
            MenuFont->textCentred(0.8f, 320.0f, 273.0f, name);
        } else {
            MenuFont->textCentred(0.8f * 0.87f, 320.0f, 275.0f, name);
        }
        cPlayer* player = cAppMan::TheAppMan->Game->AI->getPlayerByPad(id);
        TrickInfo.setTrick(player->Input, rider, TrickBookPage);
        TrickInfo.draw(player->Input, 320.0f, 303.0f);
        gShapeRenderer.setColour(COLOUR_YELLOW);
        if (getFirstOfPage(level) < TrickBookPage) {
            drawPicture(PICTURE_ARROW_LEFT, 30.0f, 282.0f, 0, 1.0f, 1.0f);
        }
        if (TrickBookPage < getFirstOfPage(level + 1) - 1) {
            drawPicture(PICTURE_ARROW_RIGHT, 598.0f, 282.0f, 0, 1.0f, 1.0f);
        }
        gShapeRenderer.setColour(tARGB(1.0f, 0.9804f, 0.7843f, 0.1686f));
        if (info->isDone(TrickBookPage)) {
            MenuFont->textCentred(0.8f, 320.0f, 330.0f, appText(kTT_completedtrick));
        }
    } else {
        drawMenu(233.0f, 240.0f, MENU_CENTRED_Y, 0, 0.92f, texts, page->NumLines, page->SelectedLine, PICTURE_X, 1, 1,
            enabled);
        drawTitle(page->Title, MENU_LAYER_CONTENTS, top + -8.0f);
    }
}
#endif

INCLUDE_RODATA("ui/overlayman", D_0038E328);

INCLUDE_RODATA("ui/overlayman", D_0038E330);

INCLUDE_ASM("ui/overlayman", updateMainPage__17cPauseMenuOverlay);
#ifdef SKIP_ASM
void cPauseMenuOverlay::updateMainPage()
{
    tPauseMenuPage* page = &Pages[kPausePage_Main];
    int buttons = getPressed(-1);
    if (buttons & (PAD_TRIANGLE | PAD_SELECT)) {
        playBackSound();
        if (TrickBookOpen) {
            TrickBookOpen = 0;
            return;
        }
        popPage();
        return;
    }
    if (TrickBookOpen) {
        int level =
            reinterpret_cast<tTrickBook*>(
                gGameData.getTrickBook(cAppMan::TheAppMan->Game->OverlayMan->ActivePad))->countCompletePages();
        // With all six pages done the last one stays open.
        if (level == 6) {
            level = 5;
        }
        // The tricks of the page the rider is at can be looked at.
        if (buttons & PAD_LEFT) {
            if (getFirstOfPage(level) < TrickBookPage) {
                playMoveSound();
                TrickBookPage--;
            }
        } else if (buttons & PAD_RIGHT) {
            if (TrickBookPage < getFirstOfPage(level + 1) - 1) {
                playMoveSound();
                TrickBookPage++;
            }
        }
    } else if (buttons & PAD_UP) {
        playMoveSound();
        page->SelectedLine--;
        if (page->SelectedLine < 0) {
            page->SelectedLine = page->NumLines - 1;
        }
    } else if (buttons & PAD_DOWN) {
        playMoveSound();
        page->SelectedLine++;
        if (page->SelectedLine == page->NumLines) {
            page->SelectedLine = 0;
        }
    } else if (buttons & PAD_X) {
        playConfirmSound();
        switch (page->Entries[page->SelectedLine].Id) {
        case PAUSE_CONTINUE:
            popPage();
            break;
        case PAUSE_RESTART:
            IsQuitting = 0;
            SaveState = SAVE_NONE;
            setMessage(appText(kOVAreYouSure), 0, appText(kOVYes), 0, appText(kOVNo));
            break;
        case PAUSE_OPTIONS:
            pushPage(kPausePage_Options);
            break;
        case PAUSE_TRICK_BOOK:
            TrickBookOpen = 1;
            break;
        case PAUSE_QUIT:
            IsQuitting = 1;
            if (gGameData.takeSoundOptions()) {
                SaveState = SAVE_ASKED;
                setMessage(appText(kOVSaveBeforeExit), 0, appText(kOVYes), appText(kOVNo), appText(kOVCancel));
            } else {
                SaveState = SAVE_NONE;
                setMessage(appText(kOVAreYouSure), 0, appText(kOVYes), 0, appText(kOVNo));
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
    tPauseMenuPage* page = &Pages[kPausePage_Options];
    const unsigned short* title = appText(kOVOptionsMenuTitle);
    const unsigned short* brightness = appText(kPauseOptBrightness);
    appText(kPauseOptLanguage); // there is no line for it
    const unsigned short* hudDetail = appText(kPauseOptHUDDetail);
    const unsigned short* camera1 = appText(kPauseOpt1PCameraToggle);
    const unsigned short* camera2 = appText(kPauseOpt2PCameraToggle);
    const unsigned short* song = appText(kPauseOptSongName);
    const unsigned short* masterVolume = appText(kPauseOptMasterVolume);
    const unsigned short* speechVolume = appText(kPauseOptSpeechVolume);
    const unsigned short* sfxVolume = appText(kPauseOptSFXVolume);
    const unsigned short* musicVolume = appText(kPauseOptMusicVolume);
    const unsigned short* characterSpeech = appText(kPauseOptCharSpeech);
    page->Title = title;
    int line = 0;
    page->Entries[line].Set(PAUSE_BRIGHTNESS, 0, 50, false, brightness);
    line++;
    page->Entries[line].Set(PAUSE_HUD_DETAIL, 0, 3, true, hudDetail);
    line++;
    if (cAppMan::TheAppMan->Game->NumViews > 0) {
        // The original measures the texts of the views, and the songs' names below, and doesn't use the widths.
        MenuFont->textExtent(appText(kOVCameraChaseFar), 0, 0.8f);
        MenuFont->textExtent(appText(kOVCameraChaseOverHead), 0, 0.8f);
        MenuFont->textExtent(appText(kOVCameraBoard), 0, 0.8f);
        MenuFont->textExtent(appText(kOVCameraChaseNear), 0, 0.8f);
        page->Entries[line].Set(PAUSE_CAMERA_1, 0, 0, true, camera1);
        line++;
        if (cAppMan::TheAppMan->Game->NumViews >= 2) {
            page->Entries[line].Set(PAUSE_CAMERA_2, 0, 0, true, camera2);
            line++;
        }
    }
    int songs = gpBXAudio->getNumActiveSongs();
    gpBXAudio->MUSIC_SelectSong(0);
    for (int i = 0; i < songs; i++) {
        MenuFont->textExtent(gpBXAudio->SongNames[gpBXAudio->CurrentSong], 0, 0.8f);
        gpBXAudio->MUSIC_NextSong();
    }
    gpBXAudio->MUSIC_SelectSong(0);
    page->Entries[line].Set(PAUSE_SONG, 0, songs, true, song);
    line++;
    page->Entries[line].Set(PAUSE_MASTER_VOLUME, 0, 50, false, masterVolume);
    line++;
    page->Entries[line].Set(PAUSE_SPEECH_VOLUME, 0, 50, false, speechVolume);
    line++;
    page->Entries[line].Set(PAUSE_SFX_VOLUME, 0, 50, false, sfxVolume);
    line++;
    page->Entries[line].Set(PAUSE_MUSIC_VOLUME, 0, 50, false, musicVolume);
    line++;
    page->Entries[line].Set(PAUSE_CHARACTER_SPEECH, 0, 50, false, characterSpeech);
    line++;
    page->NumLines = line;
    page->Update = &cPauseMenuOverlay::updateOptionsPage;
    page->DrawBack = &cPauseMenuOverlay::drawOptionsPage;
}
#endif

INCLUDE_RODATA("ui/overlayman", D_0038E380);

INCLUDE_RODATA("ui/overlayman", D_0038E388);

INCLUDE_ASM("ui/overlayman", drawOptionsPage__17cPauseMenuOverlay);
#ifdef SKIP_ASM
void cPauseMenuOverlay::drawOptionsPage()
{
    tPauseMenuPage* page = &Pages[kPausePage_Options];
    gShapeRenderer.setColour(COLOUR_WHITE);
    gShapeRenderer.scaleAlpha(TextAlpha);
    // The column of the values.
    float x = 305.0f;
    float inset = 3.0f;
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    graphics->SetBlendMode(GM_BLEND_ALPHA);
    graphics->SetTextureClamp(GM_CLAMP_EDGE, 0);
    graphics->SetDrawLayer(MENU_LAYER_CONTENTS);
    drawTitle(page->Title, MENU_LAYER_CONTENTS, (480.0f - PanelHeight) * 0.5f - 8.0f);
    float lineHeight = MenuFont->MaxCharHeight * 0.8f + 6.0f;
    float barHeight = getOverlayPicture(PICTURE_BAR_EMPTY)->Height;
    float barWidth = getOverlayPicture(PICTURE_BAR_EMPTY)->Width;
    float y = 240.0f - lineHeight * page->NumLines * 0.5f;
    for (int i = 0; i < page->NumLines; i++) {
        tPauseMenuEntry* entry = &page->Entries[i];
        float width = 135.0f;
        if (i == page->SelectedLine) {
            gShapeRenderer.setColour(COLOUR_YELLOW);
        } else {
            gShapeRenderer.setColour(COLOUR_WHITE);
        }
        gShapeRenderer.scaleAlpha(TextAlpha);
        MenuFont->textRight(0.8f, 264.0f, y, entry->Text);
        MenuFont->textRight(0.8f, 270.0f, y, ":");
        gShapeRenderer.setColour(COLOUR_WHITE);
        gShapeRenderer.scaleAlpha(TextAlpha);
        switch (entry->Id) {
        case PAUSE_HUD_DETAIL:
            MenuFont->textShadowed(0.8f, x, y, gPauseOptionTexts[entry->Value]);
            width = MenuFont->textExtent(gPauseOptionTexts[entry->Value], 0, 0.8f);
            break;
        case PAUSE_SONG: {
            const char* name = gpBXAudio->SongNames[gpBXAudio->CurrentSong];
            MenuFont->textShadowed(0.8f, x, y, name);
            width = MenuFont->textExtent(name, 0, 0.8f);
            break;
        }
        case PAUSE_CAMERA_1:
        case PAUSE_CAMERA_2: {
            unsigned short text[32];
            if (entry->Value == kCameraView_ChaseFar) {
                copyText(text, appText(kOVCameraChaseFar));
            } else if (entry->Value == kCameraView_ChaseOverHead) {
                copyText(text, appText(kOVCameraChaseOverHead));
            } else if (entry->Value == kCameraView_ChaseNear) {
                copyText(text, appText(kOVCameraChaseNear));
            } else if (entry->Value == kCameraView_Board) {
                copyText(text, appText(kOVCameraBoard));
            } else {
                copyText(text, appText(kOVCameraChaseNear));
            }
            width = MenuFont->textExtent(text, 0, 0.8f);
            MenuFont->textShadowed(0.8f, x, y, text);
            break;
        }
        }
        // a bar for a value that isn't one of several texts
        if (!entry->IsChoice) {
            float filled = static_cast<float>(entry->Value) / entry->NumValues;
            gShapeRenderer.setColour(COLOUR_WHITE);
            graphics->SetDrawLayer(MENU_LAYER_BAR_EMPTY);
            drawPicture(PICTURE_BAR_EMPTY, x, y + inset, 0, 135.0f / barWidth, 0.55f);
            graphics->SetDrawLayer(MENU_LAYER_BAR_FILLED);
            void* bar = getOverlayPicture(PICTURE_BAR_FILLED);
            drawPictureTiled(bar, x, y + inset, filled * 135.0f, barHeight * 0.55f, 0, filled, 1.0f);
        }
        // the arrows on both sides of the selected line's value
        if (i == page->SelectedLine) {
            gShapeRenderer.setColour(COLOUR_YELLOW);
            gShapeRenderer.scaleAlpha(TextAlpha);
            drawPicture(PICTURE_ARROW_LEFT, 282.0f, y + 1.0f, 0, 0.8f, 0.8f);
            drawPicture(PICTURE_ARROW_RIGHT, width + 305.0f + 5.0f, y + 1.0f, 0, 0.8f, 0.8f);
        }
        y += lineHeight;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", updateOptionsPage__17cPauseMenuOverlay);
#ifdef SKIP_ASM
// The options page: moves between its lines and changes the value of the chosen one.
// Descriptive name: a volume's line of the options page: turns the volume up or down, with a tick when the bar moves, and
// keeps it in the player's settings. A full volume is 50 on the bar.
#define CHANGE_VOLUME(control, setting, value, entry, held)                         \
    if (held & PAD_RIGHT) {                                                         \
        gpBXAudio->IncCurrVolume(control);                                          \
    } else {                                                                        \
        gpBXAudio->DecCurrVolume(control);                                          \
    }                                                                               \
    value = static_cast<int>(gpBXAudio->GetCurrSetVolume(control) * 50.0f);         \
    if (entry->Value != value) {                                                    \
        gpBXAudio->PlayVolumeTick(control);                                         \
    }                                                                               \
    entry->Value = value;                                                           \
    gGameData.getOptions()->Settings.setting = gpBXAudio->GetCurrSetVolume(control)

void cPauseMenuOverlay::updateOptionsPage()
{
    tPauseMenuPage* page = &Pages[kPausePage_Options];
    int pressed = getPressed(-1);
    int held = getPressedRepeat(-1);
    // Triangle goes back a page, select closes the whole menu.
    if (pressed & PAD_TRIANGLE) {
        playBackSound();
        popPage();
        return;
    }
    if (pressed & PAD_SELECT) {
        playBackSound();
        while (PageDepth >= 0) {
            popPage();
        }
    } else if (held & (PAD_RIGHT | PAD_LEFT)) {
        tPauseMenuEntry* entry = &page->Entries[page->SelectedLine];
        if (entry->NumValues > 0) {
            // A choice goes round, a bar stops at its ends.
            if (entry->IsChoice) {
                if (held & PAD_RIGHT) {
                    if (entry->Value < entry->NumValues - 1) {
                        entry->Value++;
                    } else {
                        entry->Value = 0;
                    }
                } else if (entry->Value > 0) {
                    entry->Value--;
                } else {
                    entry->Value = entry->NumValues - 1;
                }
            } else if (held & PAD_RIGHT) {
                if (entry->Value < entry->NumValues) {
                    entry->Value++;
                }
            } else if (entry->Value > 0) {
                entry->Value--;
            }
        }
        // What the new value changes takes effect at once.
        switch (entry->Id) {
        case PAUSE_MASTER_VOLUME: {
            int value;
            CHANGE_VOLUME(keVolumeControl_Master, MasterVolume, value, entry, held);
            break;
        }
        case PAUSE_MUSIC_VOLUME: {
            int value;
            CHANGE_VOLUME(keVolumeControl_Music, MusicVolume, value, entry, held);
            break;
        }
        case PAUSE_SPEECH_VOLUME: {
            int value;
            CHANGE_VOLUME(keVolumeControl_PA, PAVolume, value, entry, held);
            break;
        }
        case PAUSE_SFX_VOLUME: {
            int value;
            CHANGE_VOLUME(keVolumeControl_SFX, SFXVolume, value, entry, held);
            break;
        }
        case PAUSE_CHARACTER_SPEECH: {
            int value;
            CHANGE_VOLUME(keVolumeControl_Character, CharVolume, value, entry, held);
            break;
        }
        case PAUSE_SONG:
            gpBXAudio->PlayMenuMove();
            if (held & PAD_RIGHT) {
                gpBXAudio->MUSIC_NextSong();
            } else {
                gpBXAudio->MUSIC_PrevSong();
            }
            gpBXAudio->PlayReplayMusic();
            break;
        case PAUSE_BRIGHTNESS:
            cAppMan::TheAppMan->setBrightness(entry->Value / 50.0f);
            playConfirmSound();
            break;
        case PAUSE_HUD_DETAIL:
            cAppMan::TheAppMan->Game->setHUDDetail(entry->Value);
            playConfirmSound();
            break;
        case PAUSE_SPLIT_SCREEN:
            cAppMan::TheAppMan->Game->setSplitMode(entry->Value != 0);
            playConfirmSound();
            break;
        case PAUSE_CAMERA_1:
        case PAUSE_CAMERA_2: {
            int view = 0;
            if (entry->Id == PAUSE_CAMERA_2) {
                view = 1;
            }
            getCamera(view)->changeView(!(held & PAD_RIGHT));
            getCamera(view)->update();
            entry->Value = getCamera(view)->getViewNumber();
            if (entry->Id == PAUSE_CAMERA_1) {
                gGameData.Options.Settings.Cameras[0] = entry->Value;
            } else if (entry->Id == PAUSE_CAMERA_2) {
                gGameData.Options.Settings.Cameras[1] = entry->Value;
            }
            playConfirmSound();
            break;
        }
        default:
            playConfirmSound();
            break;
        }
    } else if (pressed & PAD_UP) {
        playMoveSound();
        page->SelectedLine--;
        if (page->SelectedLine < 0) {
            page->SelectedLine = page->NumLines - 1;
        }
    } else if (pressed & PAD_DOWN) {
        playMoveSound();
        page->SelectedLine++;
        if (page->SelectedLine == page->NumLines) {
            page->SelectedLine = 0;
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", onShow__17cCountdownOverlayi);
#ifdef SKIP_ASM
void cCountdownOverlay::onShow(int view)
{
    GoFrames = 90;
    float time = cAppMan::TheAppMan->Game->AI->EventTimer * (1.0f / 60.0f);
    int count = -static_cast<int>(time);
    Number = count + 1;
    Progress = 1.0f - time - count;
}
#endif

INCLUDE_ASM("ui/overlayman", updateOverlay__17cCountdownOverlay);
#ifdef SKIP_ASM
void cCountdownOverlay::updateOverlay()
{
    if (cAppMan::TheAppMan->Game->OverlayMan->isGamePaused()) {
        return;
    }
    cAI* ai = cAppMan::TheAppMan->Game->AI;
    if (ai->CurrentAIState == AIS_Countdown) {
        float time = ai->EventTimer * (1.0f / 60.0f);
        int count = -static_cast<int>(time);
        Number = count + 1;
        Progress = 1.0f - time - count;
    } else {
        GoFrames--;
        if (GoFrames < 0) {
            cAppMan::TheAppMan->Game->OverlayMan->hideOverlay(kOverlayCountdown, -1);
        } else {
            Number = 0;
            Progress = 1.0f - GoFrames / 90.0f;
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", renderBack__17cCountdownOverlay);
#ifdef SKIP_ASM
void cCountdownOverlay::renderBack()
{
    if (cAppMan::TheAppMan->Game->OverlayMan->isGamePaused()) {
        return;
    }
    if (getHUDDetail(cAppMan::TheAppMan->Game) == HUD_DETAIL_LOW) {
        return;
    }
    cAppMan::TheAppMan->GraphicsMan->SetDrawLayer(DRAW_LAYER_TOP);
    if (Number == 0) {
        float alpha = 1.0f;
        if (Progress > 0.5f) {
            alpha = 2.0f - (Progress + Progress);
        }
        gShapeRenderer.setColour(alpha, 0.2f, 1.0f, 0.2f);
        float y = 215.0f - (Progress - 1.0f) * 13.0f;
        float scale = Progress * 3.5f;
        TitleFont->textCentred(scale, 320.0f, y, appText(kGO));
    } else {
        gShapeRenderer.setColour(1.0f, 0.2f, 1.0f, 0.2f);
        drawNumber(this, Number, PICTURE_CENTRED, 320.0f, 215.0f, Progress, 0.0f);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", updateOverlay__20cPopAsyncLoadOverlay);
#ifdef SKIP_ASM
void cPopAsyncLoadOverlay::updateOverlay()
{
    Frames++;
}
#endif

INCLUDE_ASM("ui/overlayman", renderBack__20cPopAsyncLoadOverlay);
#ifdef SKIP_ASM
void cPopAsyncLoadOverlay::renderBack()
{
    cAppMan::TheAppMan->GraphicsMan->SetDrawLayer(DRAW_LAYER_TOP);
    cFont* font = cAppMan::TheAppMan->MenuFont;
    float width = 600.0f -
        font->textExtent(LOCALE_getstr(cAppMan::TheAppMan->TextTable, kOVLoading), 0,
        1.0f);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    font->textShadowed(1.0f, width, 440.0f,
                       LOCALE_getstr(cAppMan::TheAppMan->TextTable, kOVLoading));
    fSin(Frames * (1.0f / 120.0f) * EA::Math::kPi);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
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
void cPopFinishOverlay::onShow(int view)
{
    if (view < 0) {
        view = 0;
    }
    Entries[view].Delay = 8;
    Entries[view].IsWaiting = true;
    Entries[view].Alpha = 0.0f;
}
#endif

INCLUDE_ASM("ui/overlayman", onHide__17cPopFinishOverlayi);
#ifdef SKIP_ASM
void cPopFinishOverlay::onHide(int view)
{
    gpBXAudio->ClearAndPurge(SPEECH_NARRATOR);
}
#endif

INCLUDE_ASM("ui/overlayman", updateOverlay__17cPopFinishOverlay);
#ifdef SKIP_ASM
void cPopFinishOverlay::updateOverlay()
{
    if (cAppMan::TheAppMan->Game->OverlayMan->isGamePaused()) {
        return;
    }
    for (int i = 0; i < 2; i++) {
        if (Entries[i].IsWaiting) {
            // When the wait is over, fill in what this view shows.
            Entries[i].Delay--;
            if (Entries[i].Delay == 0) {
                Entries[i].IsWaiting = false;
                Entries[i].ShowsPlace = false;
                Entries[i].ShowsTime = false;
                Entries[i].ResultText[0] = 0;
                switch (gGameData.Roster.Mode) {
                case kGameModePracticeShowoff:
                case kGameModeCircuitShowoff: {
                    cBoarder* boarder =
                        reinterpret_cast<cBoarder*>(cAppMan::TheAppMan->Game->getView(i)->Boarder);
                    // One player alone gets a medal for the points. The place in the text is that of the medal.
                    int score = boarder->RiderMetrix.Totals.TotalPoints;
                    if (!(static_cast<float>(boarder->FinishTime) <= 0.0f)) {
                        usprintf(Entries[i].ResultText, "%d", score);
                        const tRaceRoster* roster = gGameData.getRoster();
                        if (roster->Count < 2) {
                            switch (getShowoffMedal(score, roster->Course)) {
                            case kMedalGold:
                                Entries[i].Place[0] = '1';
                                Entries[i].MedalPicture = PICTURE_MEDAL_GOLD;
                                Entries[i].ShowsPlace = true;
                                break;
                            case kMedalSilver:
                                Entries[i].Place[0] = '2';
                                Entries[i].MedalPicture = PICTURE_MEDAL_SILVER;
                                Entries[i].ShowsPlace = true;
                                break;
                            case kMedalBronze:
                                Entries[i].Place[0] = '3';
                                Entries[i].MedalPicture = PICTURE_MEDAL_BRONZE;
                                Entries[i].ShowsPlace = true;
                                break;
                            default:
                                Entries[i].Place[0] = 0;
                                Entries[i].MedalPicture = -1;
                                break;
                            }
                        }
                    }
                    break;
                }
                case kGameModeTest: {
                    cBoarder* boarder =
                        reinterpret_cast<cBoarder*>(cAppMan::TheAppMan->Game->getView(i)->Boarder);
                    Entries[i].ShowsPlace = true;
                    formatRaceTime(boarder->estimateFinishTime(), Entries[i].ResultText);
                    break;
                }
                case kGameModePracticeRace:
                case kGameModeCircuitRace: {
                    // The heats before the final show no place.
                    if (gGameData.Roster.Mode == kGameModePracticeRace ||
                        (gGameData.Roster.Mode == kGameModeCircuitRace && gGameData.getHeat() == kHeat_Final)) {
                        Entries[i].ShowsPlace = true;
                    }
                    cBoarder* boarder =
                        reinterpret_cast<cBoarder*>(cAppMan::TheAppMan->Game->getView(i)->Boarder);
                    int place = boarder->RaceRanking;
                    int medal = getRaceMedal(place);
                    Entries[i].Place[0] = place + '1';
                    switch (medal) {
                    case kMedalGold:
                        Entries[i].MedalPicture = PICTURE_MEDAL_GOLD;
                        break;
                    case kMedalSilver:
                        Entries[i].MedalPicture = PICTURE_MEDAL_SILVER;
                        break;
                    case kMedalBronze:
                        Entries[i].MedalPicture = PICTURE_MEDAL_BRONZE;
                        break;
                    default:
                        Entries[i].MedalPicture = -1;
                        break;
                    }
                    formatRaceTime(boarder->estimateFinishTime(), Entries[i].ResultText);
                    break;
                }
                case kGameModePracticeTimedRace:
                    Entries[i].ShowsPlace = false;
                    Entries[i].ShowsTime = true;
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
    if (cAppMan::TheAppMan->Game->OverlayMan->isGamePaused()) {
        return;
    }
    if (cAppMan::TheAppMan->Game->OverlayMan->getReplayOverlay()->Flags) {
        return;
    }
    int view = cAppMan::TheAppMan->Game->CurrentView;
    if (Entries[view].Delay > 0) {
        return;
    }
    Entries[view].Alpha += 0.05f;
    if (Entries[view].Alpha > 1.0f) {
        Entries[view].Alpha = 1.0f;
    }
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    graphics->SetPixelTest(GM_DEPTHTEST_GREATER, GM_ALPHATEST_GREATER, 0.0f);
    graphics->SetBlendMode(GM_BLEND_ALPHA);
    graphics->SetDrawLayer(FINISH_LAYER_MEDAL);
    if (Entries[view].ShowsPlace) {
        gShapeRenderer.setColour(COLOUR_WHITE);
        gShapeRenderer.scaleAlpha(Entries[view].Alpha);
        if (Entries[view].MedalPicture != -1) {
            float y = 217.0f;
            if (gGameData.Options.Settings.Language == kLanguageFrench) {
                y = 211.0f;
            }
            drawPicture(Entries[view].MedalPicture, 72.0f, y, 0, 1.3f, 1.3f);
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", renderFront__17cPopFinishOverlay);
#ifdef SKIP_ASM
// Descriptive name: picks the text that follows the number of a place (st, nd, rd, th). first is the value of the
// first place.
#define PICK_PLACE_SUFFIX(suffix, place, first)                                                                        \
    switch (place) {                                                                                                   \
    case (first):                                                                                                      \
        suffix = kOvFirst;                                                                                             \
        break;                                                                                                         \
    case (first) + 1:                                                                                                  \
        suffix = kOvSecond;                                                                                            \
        break;                                                                                                         \
    case (first) + 2:                                                                                                  \
        suffix = kOvThird;                                                                                             \
        break;                                                                                                         \
    default:                                                                                                           \
        suffix = kOvFourth;                                                                                            \
        break;                                                                                                         \
    }

void cPopFinishOverlay::renderFront()
{
    // Descriptive name: the race time of each view.
    static int times[2];
    int view = cAppMan::TheAppMan->Game->CurrentView;
    if (Entries[view].Delay > 0) {
        return;
    }
    tRaceRoster* roster = gGameData.getRoster();
    // A timed race: the time, and how far it is from the one to beat.
    if (roster->Mode == kGameModePracticeTimedRace && Entries[view].ShowsTime) {
        gShapeRenderer.setColour(COLOUR_YELLOW);
        gShapeRenderer.scaleAlpha(Entries[view].Alpha);
        if (Entries[view].Alpha != 0.0f) {
            cAppMan::TheAppMan->GraphicsMan->SetDrawLayer(FINISH_LAYER_TIME);
        }
        TitleFont->textCentred(2.1f, 320.0f, 158.0f, appText(kOvFinish));
        times[view] =
            reinterpret_cast<cBoarder*>(cAppMan::TheAppMan->Game->getView(view)->Boarder)->getRaceTime();
        unsigned short score[24];
        formatSignedTime(times[view], score);
        gShapeRenderer.setColour(COLOUR_WHITE);
        gShapeRenderer.scaleAlpha(Entries[view].Alpha);
        TitleFont->textRight(1.05f, 305.0f, 220.0f, score);
        gGameData.getRecords(kRecordList_TimedRace, roster->Course); // the original looks this up and doesn't use it
        int difference = times[view] - roster->TimeToBeat;
        unsigned short text[24];
        formatSignedTime(difference, text);
        if (difference >= 0) {
            gShapeRenderer.setColour(COLOUR_RED);
            unsigned short plus[24];
            usprintf(plus, "+%s", text);
            gShapeRenderer.scaleAlpha(Entries[view].Alpha);
            TitleFont->textShadowed(0.90000004f, 335.0f, 223.0f, plus);
        } else {
            gShapeRenderer.setColour(COLOUR_GREEN);
            gShapeRenderer.scaleAlpha(Entries[view].Alpha);
            TitleFont->textShadowed(0.90000004f, 335.0f, 223.0f, text);
        }
        return;
    }
    // Else the place, or that the race is over or its time is up.
    if (!Entries[view].ShowsPlace) {
        gShapeRenderer.setColour(COLOUR_YELLOW);
        gShapeRenderer.scaleAlpha(Entries[view].Alpha);
        cBoarder* boarder = reinterpret_cast<cBoarder*>(cAppMan::TheAppMan->Game->getCurrentView()->Boarder);
        if (boarder->FinishTime <= 0) {
            TitleFont->textCentred(2.1f, 320.0f, 225.0f, appText(kOvTimeUp));
        } else {
            TitleFont->textCentred(2.1f, 320.0f, 225.0f, appText(kOvFinish));
        }
    } else if (Entries[view].Place[0]) {
        unsigned short text[24];
        gShapeRenderer.setColour(COLOUR_YELLOW);
        gShapeRenderer.scaleAlpha(Entries[view].Alpha);
        int suffix;
        PICK_PLACE_SUFFIX(suffix, Entries[view].Place[0], '1');
        usprintf(text, "%c%s %s", Entries[view].Place[0], appText(suffix), appText(kOvPlace));
        float scale = 2.0f;
        if (gGameData.Options.Settings.Language == kLanguageFrench) {
            scale = 1.76f;
        }
        TitleFont->textShadowed(scale, 175.0f, 225.0f, text);
    }
    // The time or the points.
    if (Entries[view].ResultText[0]) {
        gShapeRenderer.setColour(COLOUR_YELLOW);
        gShapeRenderer.scaleAlpha(Entries[view].Alpha);
        TitleFont->textCentred(1.0f, 320.0f, 185.0f, Entries[view].ResultText);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", renderBack__17cBlackFadeOverlay);
#ifdef SKIP_ASM
// Darkens or lightens the view while its rider asks for it, in a replay only for the riders the replay has.
void cBlackFadeOverlay::renderBack()
{
    cGame* game = cAppMan::TheAppMan->Game;
    tGameView& view = game->Views[game->CurrentView];
    cBoarder* rider = reinterpret_cast<cBoarder*>(view.Boarder);
    if (rider->FadeAlpha > 0.0f) {
        cReplay* replay = game->Replay;
        if (!replay || !replay->isPlayback() || replay->isCameraTarget(rider)) {
            cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
            graphics->SetDrawLayer(FADE_LAYER);
            graphics->SetTexture(-1, 0);
            graphics->SetBlendMode(GM_BLEND_ALPHA);
            gShapeRenderer.setColour(rider->FadeAlpha, 1.0f, 1.0f, 1.0f);
            graphics->SetDepthMask(0);
            gShapeRenderer.drawRect(0.0f, 0.0f, 640.0f, 480.0f);
            graphics->SetDepthMask(1);
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", __19cRaceResultsOverlayi);
#ifdef SKIP_ASM
cRaceResultsOverlay::cRaceResultsOverlay()
{
    gRaceResultsTitles[kHeat_QuarterFinal] = appText(kOvQuarterFinalResults);
    gRaceResultsTitles[kHeat_SemiFinal] = appText(kOvSemiFinalResults);
    gRaceResultsTitles[kHeat_Final] = appText(kOvFinalResults);
    for (int i = 0; i < 4; i++) {
        MEM_fill(gResultsRiders[i].TrickName, 0, sizeof gResultsRiders[i].TrickName);
        gResultsRiders[i].Slot = i;
    }
    FirstColumnIsPlace = 1;
}
#endif

INCLUDE_ASM("ui/overlayman", onShow__19cRaceResultsOverlayi);
#ifdef SKIP_ASM
void cRaceResultsOverlay::onShow(int view)
{
    cSaveOverlay::onShow(view);
    clear();
    // Nothing of the last results stays.
    MEM_fill(Message, 0, sizeof(Message));
    NumWinners = 0;
    int i;
    for (i = 0; i < 4; i++) {
        MEM_fill(gResultsRiders[i].TrickName, 0, sizeof(gResultsRiders[i].TrickName));
        Winners[i] = -1;
        gResultsRiders[i].Column = 0;
    }
    int mode = gGameData.Roster.Mode;
    SelectedEntry = 0;
    NumEntries = 0;
    NumUsableEntries = 0;
    // Whether the rider's world circuit is done with this event.
    CircuitRacesDone = 0;
    CircuitShowoffsDone = 0;
    if (mode == kGameModeCircuitRace) {
        CircuitRacesDone = gGameData.hasOpenedUntracked();
    } else {
        CircuitShowoffsDone = gGameData.hasOpenedPipedream();
    }
    Medal = kMedalNone;
    IsShowoff = false;
    ShowsMedalList = 0;
    for (i = 0; i < 16; i++) {
        gResultsRowColours[i] = kResultsColourNone;
    }
    for (i = 0; i < 8; i++) {
        gResultsColumnColours[i] = kResultsColourNone;
    }
    // Each kind of event fills in its own page.
    switch (gGameData.Roster.Mode) {
    case kGameModeCircuitRace:
        setupCircuitRaceResults();
        break;
    case kGameModePracticeRace:
    case kGameModeTest:
        setupRaceResults();
        break;
    case kGameModePracticeTimedRace:
        setupTimedRaceResults();
        break;
    case kGameModePracticeShowoff:
    case kGameModeCircuitShowoff:
        setupShowoffResults();
        break;
    case kGameModePracticeFreeride:
        setupFreerideResults();
        break;
    case kGameModeLesson:
        setupLessonResults();
        break;
    }
    NumUsableEntries = NumEntries;
    SaveState = SAVE_NONE;
    gpBXAudio->SayResultsScreen();
}
#endif

INCLUDE_ASM("ui/overlayman", onHide__19cRaceResultsOverlayi);
#ifdef SKIP_ASM
void cRaceResultsOverlay::onHide(int view)
{
    gpBXAudio->ClearAndPurge(SPEECH_NARRATOR);
}
#endif

INCLUDE_ASM("ui/overlayman", setupCircuitRaceResults__19cRaceResultsOverlay);
#ifdef SKIP_ASM
// Does not match yet, see doc/problematic_functions.md
void cRaceResultsOverlay::setupCircuitRaceResults()
{
    setRowLayout(cBackdropOverlay::getOverlayPicture(PICTURE_PANEL_CORNER)->Height + 10.0f + 7.0f + 23.0f + 39.0f,
        18.0f);
    setColumnX(0, 81.0f);
    setColumnWidth(0, 83.0f);
    setColumnWidth(1, 128.0f);
    setColumnWidth(2, 200.0f);
    setColumnWidth(3, 90.0f);
    SmallThirdHeading = 1;
    setColumnAlign(0, kResultsAlignLeft);
    setColumnAlign(1, kResultsAlignLeft);
    setColumnAlign(2, kResultsAlignLeft);
    setColumnAlign(3, kResultsAlignRight);
    setColumnHeader(0, appText(kOvTitlePlace));
    setColumnHeader(1, appText(kOvTitleName));
    setColumnHeader(2, appText(kOvTitleAggression));
    setColumnHeader(3, appText(kOvTitleTime));
    NumColumns = 4;
    NumRows = gGameData.Roster.Count;
    tRaceRoster* roster = gGameData.getRoster();
    tRaceResults* results = gGameData.getResults();
    int i;
    int heat = gGameData.getHeat();
    setTitle(gRaceResultsTitles[heat]);
    if (heat == kHeat_Final) {
        ADD_MENU_LINE(RESULTS_CONTINUE, kOvOptionContinue);
        if (!gGameData.getPoints(gGameData.getSlotId(0))) {
            ADD_MENU_LINE(RESULTS_RESTART, kOvOptionRestart);
        }
        ADD_MENU_LINE(RESULTS_REPLAY, kOvOptionReplay);
        ADD_MENU_LINE(RESULTS_HI_SCORES, kOvOptionViewHiScores);
        if (!gGameData.getPoints(gGameData.getSlotId(0))) {
            ADD_MENU_LINE(RESULTS_QUIT, kOvOptionQuitToMain);
        }
        ShowsMedalList = 1;
        setRowHeight(0, 37.0f);
        setRowHeight(1, 37.0f);
        setRowHeight(2, 37.0f);
        setRowHeight(3, 37.0f);
        setRowHeight(4, 37.0f);
        setRowHeight(5, 37.0f);
    } else {
        // A heat: the first half of the riders goes on to the next one. Is a player among them?
        int lost = 1;
        for (i = 0; i < roster->Count / 2; i++) {
            if (roster->Entries[results->Order[i]].SlotId >= 0) {
                lost = 0;
                break;
            }
        }
        const unsigned short* message;
        if (heat == kHeat_QuarterFinal) {
            message = appText(kOvRaceQualifiedSemi);
        } else {
            message = appText(kOvRaceQualifiedFinal);
        }
        if (lost) {
            copyText(Message, appText(kOvRaceEliminated));
        } else {
            if (gGameData.getHeat() == kHeat_Final) {
                if (gGameData.getPoints(gGameData.getSlotId(0)) > 0) {
                    ADD_MENU_LINE(RESULTS_CONTINUE, kOvOptionContinue);
                } else {
                    ADD_MENU_LINE(RESULTS_CONTINUE, kOvOptionNextEvent);
                }
            } else {
                ADD_MENU_LINE(RESULTS_CONTINUE, kOvOptionNextHeat);
            }
            copyText(Message, message);
        }
        ADD_MENU_LINE(RESULTS_RESTART, kOvOptionRestart);
        ADD_MENU_LINE(RESULTS_REPLAY, kOvOptionReplay);
        ADD_MENU_LINE(RESULTS_HI_SCORES, kOvOptionViewHiScores);
        ADD_MENU_LINE(RESULTS_QUIT, kOvOptionQuitToMain);
    }
    // The table: place, name and time. The players' rows are yellow.
    for (i = 0; i < roster->Count; i++) {
        int entry = results->Order[i];
        int place = i + 1;
        int suffix;
        PICK_PLACE_SUFFIX(suffix, place, 1);
        unsigned short text[24];
        usprintf(text, "%d%s", place, appText(suffix));
        setColumnText(0, i, text);
        if (roster->Entries[entry].SlotId == -1) {
            gResultsRowColours[i] = kResultsColourNone;
            setColumnText(1, i, (gRiderRecords + roster->Entries[entry].Rider)->Name);
            setColumnText(2, i, "");
            formatRaceTime(results->FinishTimes[entry], getColumnText(3, i));
        } else {
            gResultsRowColours[i] = kResultsColourYellow;
            setColumnText(1, i, roster->Entries[entry].Name);
            setColumnText(2, i, "");
            formatRaceTime(results->FinishTimes[entry], getColumnText(3, i));
        }
        if (ShowsMedalList && roster->Entries[entry].SlotId >= 0) {
            Medal = getRaceMedal(i);
            setMedalText();
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", setupRaceResults__19cRaceResultsOverlay);
#ifdef SKIP_ASM
void cRaceResultsOverlay::setupRaceResults()
{
    tRaceRoster* roster = gGameData.getRoster();
    tRaceResults* results = gGameData.getResults();
    float top = cBackdropOverlay::getOverlayPicture(PICTURE_PANEL_CORNER)->Height + 10.0f;
    if (gGameData.countPlayers() == 1) {
        setRowLayout(top + 7.0f + 23.0f + 39.0f, 18.0f);
    } else {
        setRowLayout(top + 7.0f + 23.0f + 39.0f + 8.0f, 16.0f);
    }
    // Place, name, aggression and time. With two players each has a column of the aggression.
    if (gGameData.countPlayers() == 1) {
        setColumnX(0, 81.0f);
        SmallThirdHeading = 1;
        setColumnWidth(0, 83.0f);
        setColumnWidth(1, 128.0f);
        setColumnWidth(2, 200.0f);
        setColumnWidth(3, 90.0f);
        setColumnAlign(0, kResultsAlignLeft);
        setColumnAlign(1, kResultsAlignLeft);
        setColumnAlign(2, kResultsAlignLeft);
        setColumnAlign(3, kResultsAlignRight);
        setColumnHeader(0, appText(kOvTitlePlace));
        setColumnHeader(1, appText(kOvTitleName));
        setColumnHeader(2, appText(kOvTitleAggression));
        setColumnHeader(3, appText(kOvTitleTime));
        NumColumns = 4;
    } else {
        setColumnX(0, 50.0f);
        SmallThirdHeading = 1;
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
        setColumnHeader(0, appText(kOvTitlePlace));
        setColumnHeader(1, appText(kOvTitleName));
        setColumnHeader(4, appText(kOvTitleTime));
        NumColumns = 5;
    }
    NumRows = roster->Count;
    // The menu below the table.
    ADD_MENU_LINE(RESULTS_CONTINUE, kOvOptionNextEvent);
    ADD_MENU_LINE(RESULTS_RESTART, kOvOptionRestart);
    ADD_MENU_LINE(RESULTS_REPLAY, kOvOptionReplay);
    ADD_MENU_LINE(RESULTS_HI_SCORES, kOvOptionViewHiScores);
    ADD_MENU_LINE(RESULTS_QUIT, kOvOptionQuitToMain);
    setTitle(appText(kOvSingleEventResults));
    int i;
    // The table: place, name and time. The players' rows are yellow.
    for (i = 0; i < roster->Count; i++) {
        int entry = results->Order[i];
        int place = i + 1;
        int suffix;
        PICK_PLACE_SUFFIX(suffix, place, 1);
        unsigned short text[24];
        usprintf(text, "%d%s", place, appText(suffix));
        setColumnText(0, i, text);
        if (roster->Entries[entry].SlotId == -1) {
            gResultsRowColours[i] = kResultsColourNone;
        } else {
            gResultsRowColours[i] = kResultsColourYellow;
        }
        setColumnText(1, i, roster->Entries[entry].Name);
        if (gGameData.countPlayers() == 1) {
            formatRaceTime(results->FinishTimes[entry], getColumnText(3, i));
        } else {
            formatRaceTime(results->FinishTimes[entry], getColumnText(4, i));
        }
        if (ShowsMedalList && roster->Entries[entry].SlotId >= 0) {
            Medal = getRaceMedal(i);
            setMedalText();
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", setupTimedRaceResults__19cRaceResultsOverlay);
#ifdef SKIP_ASM
void cRaceResultsOverlay::setupTimedRaceResults()
{
    setRowLayout(getOverlayPicture(PICTURE_PANEL_CORNER)->Height + 50.0f + 7.0f + 23.0f + 39.0f, 3.0f);
    NumColumns = 0;
    NumRows = 0;
    ADD_MENU_LINE(RESULTS_CONTINUE, kOvOptionNextEvent);
    ADD_MENU_LINE(RESULTS_RESTART, kOvOptionRestart);
    ADD_MENU_LINE(RESULTS_REPLAY, kOvOptionReplay);
    ADD_MENU_LINE(RESULTS_QUIT, kOvOptionQuitToMain);
    setTitle(appText(kOvTimeChallengeResults));
}
#endif

INCLUDE_ASM("ui/overlayman", setShowoffStats__19cRaceResultsOverlayP13tResultsRider);
#ifdef SKIP_ASM
int cRaceResultsOverlay::setShowoffStats(tResultsRider* rider)
{
    int group = rider->Column;
    cGameData* table = &gGameData;
    int entry = table->findEntry(rider->Slot);
    int index = table->Roster.Entries[entry].Index;
    tRiderResult* stats = &table->getResults()->Records[index];
    // The names in the rider's first column, the values in the one beside it.
    setColumnText(group, 0, appText(kResultScore));
    setColumnText(group, 1, appText(kResult180s));
    setColumnText(group, 2, appText(kResultFlips));
    setColumnText(group, 3, appText(kResultGrabs));
    setColumnText(group, 4, appText(kResultRails));
    setColumnText(group, 5, appText(kResultBiggestAir));
    group++;
    setColumnText(group, 0, stats->TotalPoints);
    setColumnText(group, 1, stats->SpinDegs / 180);
    setColumnText(group, 2, stats->FlipDegs / 360);
    setColumnText(group, 3, stats->NumGrabs);
    setColumnText(group, 4, stats->NumRails);
    formatRaceTime(EA::Math::floatToInt(stats->BiggestAirTime * 100.0f), getColumnText(group, 5));
    return 6;
}
#endif

INCLUDE_ASM("ui/overlayman", setupShowoffResults__19cRaceResultsOverlay);
#ifdef SKIP_ASM
// Does not match yet, see doc/problematic_functions.md
void cRaceResultsOverlay::setupShowoffResults()
{
    tRaceRoster* roster = gGameData.getRoster();
    cResultsOverlay::FirstColumnIsPlace = 0;
    Unknown14 = 363.0f;
    Unknown18 = 320.0f;
    IsShowoff = true;
    int i;
    for (i = 0; i < 16; i++) {
        gResultsRowColours[i] = kResultsColourNone;
    }
    for (i = 0; i < 8; i++) {
        gResultsColumnColours[i] = kResultsColourNone;
    }
    // The menu.
    if (CircuitShowoffsDone) {
        ADD_MENU_LINE(RESULTS_CONTINUE, kOvOptionContinue);
        ADD_MENU_LINE(RESULTS_REPLAY, kOvOptionReplay);
        ADD_MENU_LINE(RESULTS_HI_SCORES, kOvOptionViewHiScores);
    } else if (roster->Mode == kGameModePracticeShowoff) {
        ADD_MENU_LINE(RESULTS_CONTINUE, kOvOptionNextEvent);
        ADD_MENU_LINE(RESULTS_RESTART, kOvOptionRestart);
        ADD_MENU_LINE(RESULTS_REPLAY, kOvOptionReplay);
        ADD_MENU_LINE(RESULTS_HI_SCORES, kOvOptionViewHiScores);
        ADD_MENU_LINE(RESULTS_QUIT, kOvOptionQuitToMain);
    } else {
        if (gGameData.getPoints(gGameData.getSlotId(0)) > 0) {
            ADD_MENU_LINE(RESULTS_CONTINUE, kOvOptionContinue);
        } else {
            ADD_MENU_LINE(RESULTS_CONTINUE, kOvOptionNextEvent);
            ADD_MENU_LINE(RESULTS_RESTART, kOvOptionRestart);
        }
        ADD_MENU_LINE(RESULTS_REPLAY, kOvOptionReplay);
        ADD_MENU_LINE(RESULTS_HI_SCORES, kOvOptionViewHiScores);
    }
    for (i = 0; i < roster->Count; i++) {
        const tRiderResult& stats = *gGameData.Results.getRecord(roster->Entries[gGameData.findEntry(i)].Index);
        gGenTrickName(gResultsRiders[i].TrickName, &stats.BestTrick);
    }
    NumColumns = roster->Count * 3;
    setTitle(appText(kOvShowoffResults));
    if (roster->Count == 1) {
        Medal = getShowoffMedal(gGameData.Results.getRecord(0)->TotalPoints, roster->Course);
        if (roster->Mode == kGameModeCircuitShowoff) {
            setMedalText();
        }
        setRowLayout(140.0f, 3.0f);
        setColumnX(0, 191.0f);
    } else {
        // The number of who has the most points is yellow, unless all have the same.
        int best = -1;
        setRowLayout(140.0f, 3.0f);
        setColumnX(0, 20.0f);
        for (i = 0; i < roster->Count; i++) {
            const tRiderResult& stats =
                *gGameData.Results.getRecord(roster->Entries[gGameData.findEntry(i)].Index);
            if (stats.TotalPoints > best) {
                Winners[0] = i;
                NumWinners = 1;
                best = stats.TotalPoints;
            } else if (stats.TotalPoints == best) {
                Winners[NumWinners] = i;
                NumWinners++;
            }
        }
        if (NumWinners != roster->Count) {
            for (i = 0; i < NumWinners; i++) {
                switch (Winners[i]) {
                case 0:
                    gResultsColumnColours[1] = kResultsColourYellow;
                    break;
                case 1:
                    gResultsColumnColours[4] = kResultsColourYellow;
                    break;
                }
            }
        } else {
            NumWinners = 0;
        }
    }
    gResultsRiders[0].Column = 0;
    gResultsRiders[1].Column = 3;
    gResultsRowColours[0] = kResultsColourYellow;
    NumRows = setShowoffStats(&gResultsRiders[0]);
    if (gGameData.countPlayers() == 2) {
        setShowoffStats(&gResultsRiders[1]);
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

INCLUDE_ASM("ui/overlayman", setFreerideStats__19cRaceResultsOverlayP13tResultsRideri);
#ifdef SKIP_ASM
// Does not match yet, see doc/problematic_functions.md
int cRaceResultsOverlay::setFreerideStats(tResultsRider* rider, int line)
{
    int group = rider->Column;
    int first = line;
    int entry = gGameData.findEntry(rider->Slot);
    tRiderResult* stats = gGameData.Results.getRecord(gGameData.Roster.Entries[entry].Index);
    // The names in the rider's first column, the values in the one beside it.
    setColumnText(group, line++, appText(kResultsStylePoints));
    setColumnText(group, line++, appText(kResultAvgSpeed));
    setColumnText(group, line++, appText(kResultTricksLanded));
    setColumnText(group, line++, appText(kResultWipeouts));
    setColumnText(group, line++, appText(kResultBiggestAir));
    setColumnText(group, line++, appText(kResultAirTime));
    setColumnText(group, line++, appText(kResultGrabTime));
    setColumnText(group, line++, appText(kResultRailTime));
    setColumnText(group, line++, "");
    setColumnText(group, line++, appText(kResultTotalTime));
    line = first;
    group++;
    setColumnText(group, line++, stats->TotalPoints);
    char speed[16];
    strcpy(speed, "");
    if (gGameData.Options.Settings.UseMph) {
        sprintf(speed, "%d%s", static_cast<int>(stats->SumSpeedKmh / stats->SumTick * 0.621f), " mph");
    } else {
        sprintf(speed, "%d%s", static_cast<int>(stats->SumSpeedKmh / stats->SumTick), " km/h");
    }
    setColumnText(group, line++, speed);
    setColumnText(group, line++, stats->NumTricksLanded);
    setColumnText(group, line++, stats->NumWipeouts);
    formatRaceTime(EA::Math::floatToInt(stats->BiggestAirTime * 100.0f), getColumnText(group, line++));
    formatRaceTime(EA::Math::floatToInt(stats->AirTime * 100.0f), getColumnText(group, line++));
    formatRaceTime(EA::Math::floatToInt(stats->GrabTime * 100.0f), getColumnText(group, line++));
    formatRaceTime(EA::Math::floatToInt(stats->RailTime * 100.0f), getColumnText(group, line++));
    setColumnText(group, line++, "");
    formatRaceTime(gGameData.Results.FinishTimes[gGameData.Roster.Entries[entry].Index],
        getColumnText(group, line++));
    return line;
}
#endif

INCLUDE_ASM("ui/overlayman", setupFreerideResults__19cRaceResultsOverlay);
#ifdef SKIP_ASM
void cRaceResultsOverlay::setupFreerideResults()
{
    cResultsOverlay::FirstColumnIsPlace = 0;
    setRowLayout(cBackdropOverlay::getOverlayPicture(PICTURE_PANEL_CORNER)->Height + 10.0f + 7.0f + 23.0f + 39.0f,
        3.0f);
    int i;
    tRaceRoster* roster = gGameData.getRoster();
    int rows = NumRows;
    for (i = 0; i < rows; i++) {
        gResultsRowColours[i] = kResultsColourNone;
    }
    for (i = 0; i < 8; i++) {
        gResultsColumnColours[i] = kResultsColourNone;
    }
    ADD_MENU_LINE(RESULTS_CONTINUE, kOvOptionNextVenue);
    ADD_MENU_LINE(RESULTS_RESTART, kOvOptionRestart);
    ADD_MENU_LINE(RESULTS_REPLAY, kOvOptionReplay);
    ADD_MENU_LINE(RESULTS_QUIT, kOvOptionQuitToMain);
    setTitle(appText(kOvFreerideResults));
    // Each player has a column of names and one of numbers; two players have an empty one between them.
    if (roster->Count == 1) {
        setColumnX(0, 192.0f);
        NumColumns = 2;
    } else {
        setColumnX(0, 70.0f);
        NumColumns = 5;
    }
    gResultsRiders[0].Column = 0;
    gResultsRiders[1].Column = 3;
    if (roster->Count == 1) {
        NumRows = setFreerideStats(&gResultsRiders[0], 1);
        setColumnWidth(0, 160.0f);
        setColumnWidth(1, 90.0f);
        setColumnWidth(2, 40.0f);
        setColumnWidth(3, 160.0f);
        setColumnWidth(4, 90.0f);
    } else {
        NumRows = setFreerideStats(&gResultsRiders[0], 1);
        setFreerideStats(&gResultsRiders[1], 1);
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

INCLUDE_ASM("ui/overlayman", setupLessonResults__19cRaceResultsOverlay);
#ifdef SKIP_ASM
void cRaceResultsOverlay::setupLessonResults()
{
    FirstColumnIsPlace = 0;
    setRowLayout(142.0f, 3.0f);
    setColumnX(0, 131.0f);
    setColumnX(1, 400.0f);
    setTitle(appText(kOvLessonResults));
    NumColumns = 1;
    NumRows = 0;
    NumEntries = 0;
    Entries[0].Set(RESULTS_RESTART, appText(kOvOptionRestart));
    NumEntries++;
    ADD_MENU_LINE(RESULTS_QUIT, kOvOptionQuitToMain);
}
#endif

INCLUDE_ASM("ui/overlayman", setMedalText__19cRaceResultsOverlay);
#ifdef SKIP_ASM
// Says how the medal just won compares with the best one that the rider holds for this event.
void cRaceResultsOverlay::setMedalText()
{
    const unsigned short* heldIsBetter = appText(kWonLesserMedal);
    const unsigned short* won = appText(kWonFirstMedal);
    const unsigned short* wonGold = appText(kWonGoldMedal);
    const unsigned short* none = appText(kWonNoMedal);
    tRaceRoster* roster = gGameData.getRoster();
    int held = gGameData.getMedal(roster->Mode, roster->Course);
    if (held == kMedalNone) {
        copyText(Message, none);
    } else if (held < Medal) {
        copyText(Message, heldIsBetter);
    } else if (Medal == kMedalGold) {
        copyText(Message, wonGold);
    } else {
        copyText(Message, won);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", renderBack__19cRaceResultsOverlay);
#ifdef SKIP_ASM
void cRaceResultsOverlay::renderBack()
{
    if (cBackdropOverlay::MessageLines[0]) {
        cSaveOverlay::drawPromptMessage();
        return;
    }
    if (SaveState == SAVE_RUNNING) {
        drawManager();
        return;
    }
    if (gGameData.Roster.Mode == kGameModePracticeRace) {
        drawHeader(460.0f);
    } else if (gGameData.Roster.Mode == kGameModePracticeShowoff) {
        drawHeader(460.0f);
    } else if (gGameData.Roster.Mode == kGameModeCircuitShowoff) {
        drawHeader(460.0f);
    } else if (gGameData.Roster.Mode == kGameModePracticeTimedRace) {
        drawHeader(380.0f);
    } else {
        drawHeader(460.0f);
    }
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    if (IsShowoff) {
        if (gGameData.Roster.Count == 2) {
            drawColumnDivider();
            // A blinking medal over the column of each winner.
            if (NumWinners) {
                graphics->SetDrawLayer(RESULTS_LAYER_MEDAL);
                gShapeRenderer.setColour(COLOUR_WHITE);
                if (BlinkOn) {
                    gShapeRenderer.scaleAlpha(cBackdropOverlay::TextAlpha);
                } else {
                    gShapeRenderer.scaleAlpha(cBackdropOverlay::TextAlpha * 0.3f);
                }
                for (int i = 0; i < NumWinners; i++) {
                    cSaveOverlay::drawPicture(PICTURE_MEDAL_GOLD, kPlaceMarkerPositions[Winners[i]], 114.0f, 0, 0.67f,
                        0.67f);
                }
            }
        }
        // The medal won blinks.
        if (Medal != kMedalNone) {
            graphics->SetDrawLayer(RESULTS_LAYER_MEDAL);
            gShapeRenderer.setColour(COLOUR_WHITE);
            if (BlinkOn) {
                gShapeRenderer.scaleAlpha(cBackdropOverlay::TextAlpha);
            } else {
                gShapeRenderer.scaleAlpha(cBackdropOverlay::TextAlpha * 0.3f);
            }
            cSaveOverlay::drawPicture(kMedalPictures[Medal], 166.0f, 112.0f, 0, 0.67f, 0.67f);
        }
    } else if (ShowsMedalList) {
        // The medal won blinks beside its row of the table.
        graphics->SetDrawLayer(RESULTS_LAYER_LIST_MEDAL);
        float y = 130.0f;
        for (int i = 0; i < 3; i++) {
            if (Medal == i) {
                gShapeRenderer.setColour(COLOUR_WHITE);
                gShapeRenderer.scaleAlpha(cBackdropOverlay::TextAlpha);
                if (BlinkOn) {
                    gShapeRenderer.scaleAlpha(0.7f);
                }
                cSaveOverlay::drawPicture(kMedalPictures[i], gResultsColumnPositions[0] - 5.0f, y, PICTURE_FROM_RIGHT,
                                          0.55f, 0.55f);
            }
            y += 37.0f;
        }
    } else if (gGameData.Roster.Mode == kGameModePracticeFreeride && gGameData.Roster.Count == 2) {
        drawColumnDivider();
    }
}
#endif

INCLUDE_ASM("ui/overlayman", drawBestTrick__19cRaceResultsOverlayP13tResultsRiderffffi);
#ifdef SKIP_ASM
void cRaceResultsOverlay::drawBestTrick(tResultsRider* rider, float x, float y, float width, float height, int align)
{
    cTextBlock text;
    const unsigned short* title = appText(kResultBestTrick);
    text.setFont(MenuFont);
    text.init();
    text.setScale(0.83f, 0.83f);
    if (cAppMan::TheAppMan->Language == kLanguageGerman && SmallTitle) {
        text.setScale(0.747f, 0.747f);
    }
    // Title and name start at the left edge, or both end at the right one.
    float left;
    float titleLeft;
    if (align != TEXT_LEFT) {
        if (align != TEXT_CENTRE) {
            titleLeft = x + width - TitleFont->textExtent(title, 0, 0.66f);
            left = x;
            text.setAlign(TEXT_RIGHT);
        }
    } else {
        left = x;
        text.setAlign(TEXT_LEFT);
        titleLeft = left;
    }
    float top = y + TitleFont->MaxCharHeight * 0.66f + 6.0f;
    gShapeRenderer.setColour(COLOUR_YELLOW);
    gShapeRenderer.scaleAlpha(cBackdropOverlay::TextAlpha);
    if (IsShowoff && gGameData.Roster.Count == 1) {
        TitleFont->textShadowed(0.66f, titleLeft - 25.0f, y, title);
    } else {
        TitleFont->textShadowed(0.66f, titleLeft, y, title);
    }
    // The trick's name, in as many lines as it needs.
    text.setRect(left, top, width, height);
    text.addText(rider->TrickName);
    text.wrapText(0);
    text.draw(-1, 0);
}
#endif

INCLUDE_ASM("ui/overlayman", renderFront__19cRaceResultsOverlay);
#ifdef SKIP_ASM
// Does not match yet, see doc/problematic_functions.md
void cRaceResultsOverlay::renderFront()
{
    if (cBackdropOverlay::MessageLines[0]) {
        return;
    }
    if (SaveState == SAVE_RUNNING) {
        drawManager();
        return;
    }
    cResultsOverlay::renderFront();
    tRaceResults* results = gGameData.getResults();
    tRaceRoster* roster = gGameData.getRoster();
    gShapeRenderer.setColour(COLOUR_YELLOW);
    gShapeRenderer.scaleAlpha(cBackdropOverlay::TextAlpha);
    // A showoff: the players' names over their columns, and their best tricks.
    if (IsShowoff) {
        if (roster->Count == 1) {
            TitleFont->textShadowed(0.7f, 226.0f, 122.0f, roster->Entries[gGameData.findEntry(0)].Name);
            drawBestTrick(&gResultsRiders[0], 191.0f, 293.0f, 322.0f, 90.0f, 0);
        } else {
            TitleFont->textShadowed(0.64f, 78.0f, 122.0f, roster->Entries[gGameData.findEntry(0)].Name);
            TitleFont->textShadowed(0.64f, 363.0f, 122.0f, roster->Entries[gGameData.findEntry(1)].Name);
            drawBestTrick(&gResultsRiders[0], 108.0f, 273.0f, 165.0f, 90.0f, 2);
            drawBestTrick(&gResultsRiders[1], 303.0f, 273.0f, 165.0f, 90.0f, 0);
        }
    }
    // A free ride: the names alone.
    if (roster->Mode == kGameModePracticeFreeride) {
        gShapeRenderer.setColour(COLOUR_YELLOW);
        gShapeRenderer.scaleAlpha(cBackdropOverlay::TextAlpha);
        if (roster->Count == 1) {
            TitleFont->textShadowed(0.7f, 192.0f, 122.0f, roster->Entries[gGameData.findEntry(0)].Name);
        } else {
            TitleFont->textShadowed(0.7f, 70.0f, 122.0f, roster->Entries[gGameData.findEntry(0)].Name);
            TitleFont->textShadowed(0.7f, 330.0f, 122.0f, roster->Entries[gGameData.findEntry(1)].Name);
        }
    }
    // A race: how angry the race has made each rider of the computer, by a bar for each player.
    if (roster->Mode == kGameModeCircuitRace || roster->Mode == kGameModePracticeRace) {
        gShapeRenderer.setColour(COLOUR_YELLOW);
        gShapeRenderer.scaleAlpha(cBackdropOverlay::TextAlpha);
        if (gGameData.countPlayers() == 2) {
            TitleFont->textShadowed(0.65f, gResultsColumnPositions[2] + 35.0f, gResultsRowPositions[0] - 45.0f,
                appText(kOvTitleAggression));
            unsigned short text[16];
            formatText(text, appText(kOvVersus), roster->Entries[gGameData.findEntry(0)].Name);
            MenuFont->textShadowed(0.6f, gResultsColumnPositions[2], gResultsRowPositions[0] - 23.0f, text);
            formatText(text, appText(kOvVersus), roster->Entries[gGameData.findEntry(1)].Name);
            MenuFont->textShadowed(0.6f, gResultsColumnPositions[3], gResultsRowPositions[0] - 23.0f, text);
        }
        // The arrows beside the bars move to the side and start again.
        gResultsAnimFrame += 1.0f;
        if (gResultsAnimFrame > 30.0f) {
            gResultsAnimFrame = 0.0f;
        }
        float time = gResultsAnimFrame / 2.5f;
        for (int i = 0; i < NumRows; i++) {
            int entry = results->Order[i];
            if (roster->Entries[entry].SlotId == -1) {
                drawChangeBar(gResultsColumnPositions[2], gResultsRowPositions[i] + 3.0f,
                    results->Records[entry].AngerBefore[0], results->Records[entry].AngerAfter[0], time);
                if (gGameData.countPlayers() == 2) {
                    drawChangeBar(gResultsColumnPositions[3], gResultsRowPositions[i] + 3.0f,
                        results->Records[entry].AngerBefore[1], results->Records[entry].AngerAfter[1], time);
                }
                gShapeRenderer.setColour(COLOUR_WHITE);
                gShapeRenderer.scaleAlpha(cBackdropOverlay::TextAlpha);
            } else {
                gShapeRenderer.setColour(COLOUR_YELLOW);
                gShapeRenderer.scaleAlpha(cBackdropOverlay::TextAlpha);
            }
        }
    }
    if (roster->Mode == kGameModePracticeTimedRace) {
        // A timed race: a table of its own, with the difference to the time to beat.
        int i = 0;
        gShapeRenderer.setColour(COLOUR_YELLOW);
        gShapeRenderer.scaleAlpha(cBackdropOverlay::TextAlpha);
        TitleFont->textShadowed(0.76f, 40.0f, 175.0f, appText(kOvTitleName));
        TitleFont->textShadowed(0.76f, 200.0f, 175.0f, appText(kOvTitleWith));
        TitleFont->textShadowed(0.76f, 320.0f, 175.0f, appText(kOvTitleTime));
        TitleFont->textShadowed(0.76f, 430.0f, 175.0f, appText(kOvTitleDifference));
        int differences[2] = { -1, -1 };
        for (; i < gGameData.countPlayers(); i++) {
            gShapeRenderer.setColour(COLOUR_WHITE);
            gShapeRenderer.scaleAlpha(cBackdropOverlay::TextAlpha);
            float y = i * 25.0f + 200.0f;
            int entry = gGameData.Results.Order[i];
            MenuFont->textShadowed(0.92f, 40.0f, y, roster->Entries[entry].Name);
            MenuFont->textShadowed(0.92f, 200.0f, y, (gRiderRecords + roster->Entries[entry].Rider)->Name);
            unsigned short text[24];
            int time = gGameData.Results.FinishTimes[entry];
            formatSignedTime(time, text);
            MenuFont->textShadowed(0.92f, 320.0f, y, text);
            differences[i] = time - gGameData.Roster.TimeToBeat;
            if (differences[i] < 0) {
                gShapeRenderer.setColour(COLOUR_GREEN);
            } else {
                gShapeRenderer.setColour(COLOUR_RED);
            }
            gShapeRenderer.scaleAlpha(cBackdropOverlay::TextAlpha);
            unsigned short difference[16];
            formatSignedTime(differences[i], difference);
            MenuFont->textShadowed(0.92f, 430.0f, i * 25.0f + 200.0f, difference);
        }
        // Whether the record is broken.
        cTextBlock message;
        message.setFont(MenuFont);
        message.init();
        message.setScale(0.8f, 0.8f);
        message.TextColour = COLOUR_YELLOW;
        message.AlphaScale = cBackdropOverlay::TextAlpha;
        message.setRect(115.0f, 300.0f, 340.0f, 60.0f);
        if (differences[0] < 0 || (gGameData.countPlayers() == 2 && differences[1] < 0)) {
            message.addText(appText(kTCNewTC));
            message.wrapText(0);
            message.draw(-1, 0);
        } else {
            message.addText(appText(kTCFailedTC));
            message.wrapText(0);
            message.draw(-1, 0);
        }
    }
    // The text below the table.
    if (Message[0]) {
        cTextBlock message;
        message.setFont(MenuFont);
        message.init();
        message.TextColour = COLOUR_YELLOW;
        message.AlphaScale = cBackdropOverlay::TextAlpha;
        message.setScale(0.8f, 0.8f);
        if (ShowsMedalList || IsShowoff) {
            message.setRect(70.0f, 375.0f, 340.0f, 60.0f);
        } else {
            message.setRect(70.0f, 360.0f, 340.0f, 60.0f);
        }
        message.addText(Message);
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
    if (cAppMan::TheAppMan->Game->AI->IsLoading) {
        NumEntries = 0;
    } else {
        NumEntries = NumUsableEntries;
    }
    // The settings are being saved before the race is left.
    if (SaveState == SAVE_RUNNING) {
        update();
        if (isManagerDone()) {
            if (isManagerSaved()) {
                gGameData.applyOptions();
                gGameData.clearAllNew();
                gGameData.NextScreen = NEXT_FRONT_END;
                cAppMan::TheAppMan->Game->IsLeaving = 1;
            } else {
                SaveState = SAVE_NONE;
            }
            ManagerLoseState();
            return;
        }
    } else if (MessageLines[0] != 0) {
        int result = getMessageAnswer(-1);
        if (result == ANSWER_NONE || (result == ANSWER_REFUSE && SaveState != SAVE_ASKED)) {
            SelectedEntry = 0;
            return;
        }
        if (result == ANSWER_CANCEL) {
            SaveState = SAVE_NONE;
            SelectedEntry = 0;
            return;
        }
        if (result == ANSWER_ACCEPT && SaveState == SAVE_ASKED) {
            SaveState = SAVE_RUNNING;
            START_SAVING_SETTINGS();
            return;
        }
        // The question was answered with yes, or the settings are not to be saved: quit.
        gGameData.applyOptions();
        gGameData.clearAllNew();
        gGameData.NextScreen = NEXT_FRONT_END;
        cAppMan::TheAppMan->Game->IsLeaving = 1;
    } else {
        int buttons = getPressed(-1);
        if (buttons == 0 || NumEntries <= 0) {
            return;
        }
        if (buttons & PAD_X) {
            playConfirmSound();
            switch (Entries[SelectedEntry].Id) {
            case RESULTS_CONTINUE:
                cAppMan::TheAppMan->Game->OverlayMan->hideOverlay(kOverlayRaceResults, -1);
                // After a free ride comes the next venue, after all else first the points to give out, if there are any,
                // and then the next event. A heat before the final goes on to the next heat.
                if (gGameData.Roster.Mode == kGameModePracticeFreeride) {
                    gGameData.NextMode = kGameModePracticeFreeride;
                    gGameData.NextCount = gGameData.countPlayers();
                    cAppMan::TheAppMan->Game->OverlayMan->getSelectNextVenueOverlay()->setBackToResults(true);
                    cAppMan::TheAppMan->Game->OverlayMan->showOverlay(kOverlaySelectNextVenue, -1);
                } else if (gGameData.Roster.Mode == kGameModeCircuitShowoff) {
                    if (gGameData.getPoints(gGameData.getSlotId(0)) > 0) {
                        cAppMan::TheAppMan->Game->OverlayMan->getSelectNextEventOverlay()->setBackToResults(false);
                        cAppMan::TheAppMan->Game->OverlayMan->getSelectNextVenueOverlay()->setBackToResults(false);
                        cAppMan::TheAppMan->Game->OverlayMan->showOverlay(kOverlayPointDistribution, -1);
                    } else {
                        cAppMan::TheAppMan->Game->OverlayMan->getSelectNextEventOverlay()->setBackToResults(true);
                        cAppMan::TheAppMan->Game->OverlayMan->getSelectNextVenueOverlay()->setBackToResults(false);
                        cAppMan::TheAppMan->Game->OverlayMan->showOverlay(kOverlaySelectNextEvent, -1);
                    }
                } else if (gGameData.Roster.Mode == kGameModeCircuitRace) {
                    if (gGameData.getHeat() == kHeat_Final) {
                        if (gGameData.getPoints(gGameData.getSlotId(0)) > 0) {
                            cAppMan::TheAppMan->Game->OverlayMan->getSelectNextVenueOverlay()->setBackToResults(false);
                            cAppMan::TheAppMan->Game->OverlayMan->getSelectNextEventOverlay()->setBackToResults(false);
                            cAppMan::TheAppMan->Game->OverlayMan->showOverlay(kOverlayPointDistribution, -1);
                        } else {
                            cAppMan::TheAppMan->Game->OverlayMan->getSelectNextEventOverlay()->setBackToResults(true);
                            cAppMan::TheAppMan->Game->OverlayMan->getSelectNextVenueOverlay()->setBackToResults(false);
                            cAppMan::TheAppMan->Game->OverlayMan->showOverlay(kOverlaySelectNextEvent, -1);
                        }
                    } else {
                        cAppMan::TheAppMan->Game->AI->endRaceGoOn();
                    }
                } else {
                    cAppMan::TheAppMan->Game->OverlayMan->getSelectNextEventOverlay()->setBackToResults(true);
                    cAppMan::TheAppMan->Game->OverlayMan->getSelectNextVenueOverlay()->setBackToResults(false);
                    cAppMan::TheAppMan->Game->OverlayMan->showOverlay(kOverlaySelectNextEvent, -1);
                }
                break;
            case RESULTS_REPLAY:
                cAppMan::TheAppMan->Game->AI->endWatchReplay();
                break;
            case RESULTS_RESTART:
                cAppMan::TheAppMan->Game->AI->endRestartSameRace();
                break;
            case RESULTS_RESTART_NOW:
                cAppMan::TheAppMan->Game->AI->endRestart();
                break;
            case RESULTS_QUIT:
                if (gGameData.takeSoundOptions()) {
                    SaveState = SAVE_ASKED;
                    cSaveOverlay::setMessage(appText(kOVSaveBeforeExit), 0, appText(kOVYes), appText(kOVNo),
                        appText(kOVCancel));
                } else {
                    SaveState = SAVE_NONE;
                    cSaveOverlay::setMessage(appText(kOVAreYouSure), 0, appText(kOVYes), 0, appText(kOVNo));
                }
                break;
            case RESULTS_HI_SCORES:
                cAppMan::TheAppMan->Game->OverlayMan->hideOverlay(kOverlayRaceResults, -1);
                cAppMan::TheAppMan->Game->OverlayMan->showOverlay(kOverlayViewHiScores, -1);
                break;
            }
        } else if (buttons & PAD_UP) {
            playMoveSound();
            SelectedEntry--;
            if (SelectedEntry < 0) {
                SelectedEntry = NumEntries - 1;
            }
        } else if (buttons & PAD_DOWN) {
            playMoveSound();
            SelectedEntry = (SelectedEntry + 1) % NumEntries;
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", __20cViewHiScoresOverlayi);
#ifdef SKIP_ASM
cViewHiScoresOverlay::cViewHiScoresOverlay()
{
    FirstColumnIsPlace = 1;
}
#endif

INCLUDE_ASM("ui/overlayman", onShow__20cViewHiScoresOverlayi);
#ifdef SKIP_ASM
void cViewHiScoresOverlay::onShow(int view)
{
    cBackdropOverlay::onShow(view);
    clear();
    SelectedEntry = 0;
    NumEntries = 0;
    setRowLayout(getOverlayPicture(PICTURE_PANEL_CORNER)->Height + 10.0f + 7.0f + 23.0f + 39.0f, 3.0f);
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
    tRaceRoster* roster = gGameData.getRoster();
    if (roster->Mode != kGameModePracticeTimedRace) {
        setColumnHeader(0, appText(kOvTitleRank));
        setColumnHeader(1, appText(kOvTitleName));
        setColumnHeader(2, appText(kOvTitleCharacterName));
        setColumnHeader(3, appText(kOvTitleTime));
    }
    int mode = roster->Mode;
    NumColumns = 4;
    // The records of the course: of showoffs or of races, whichever was just ridden.
    tRecordTable* part = 0;
    switch (mode) {
    case kGameModePracticeShowoff:
    case kGameModeCircuitShowoff:
        part = gGameData.getRecords(kRecordList_Showoff, gGameData.Roster.Course);
        formatText(gResultsTitle, gHiScoreTitles[kRecordList_Showoff], part->Count);
        break;
    case kGameModePracticeRace:
    case kGameModeCircuitRace:
    case kGameModeTest:
        part = gGameData.getRecords(kRecordList_Race, gGameData.Roster.Course);
        formatText(gResultsTitle, gHiScoreTitles[kRecordList_Race], part->Count);
        break;
    }
    NumRows = part->Count;
    if (part->AreTimes) {
        setColumnHeader(3, appText(kOvTitleTime));
    } else {
        setColumnHeader(3, appText(kOvTitlePoints));
    }
    for (int i = 0; i < 8; i++) {
        gResultsColumnColours[i] = kResultsColourNone;
    }
    // The table: rank, player, rider, and the time or the points.
    for (int i = 0; i < part->Count; i++) {
        tRecordEntry* entry = &part->Entries[i];
        gResultsRowColours[i] = kResultsColourNone;
        setColumnText(0, i, i + 1);
        setColumnText(1, i, entry->Name);
        setColumnText(2, i, (gRiderRecords + entry->Rider)->Name);
        if (part->AreTimes) {
            formatRaceTime(entry->Value, getColumnText(3, i));
        } else {
            setColumnText(3, i, entry->Value);
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", renderBack__20cViewHiScoresOverlay);
#ifdef SKIP_ASM
void cViewHiScoresOverlay::renderBack()
{
    drawHeader(460.0f);
    const unsigned short* text = appText(kPauseBack);
    bool enabled = true;
    drawMenu(600.0f, 430.0f, MENU_UP_TO_X | MENU_UP_TO_Y, 0, 0.73f, &text, 1, -1, PICTURE_TRIANGLE, 1, 1, &enabled);
}
#endif

INCLUDE_ASM("ui/overlayman", updateOverlay__20cViewHiScoresOverlay);
#ifdef SKIP_ASM
void cViewHiScoresOverlay::updateOverlay()
{
    cResultsOverlay::updateOverlay();
    int buttons = getPressed(-1);
    if (buttons != 0 && (buttons & PAD_TRIANGLE) != 0) {
        playConfirmSound();
        cAppMan::TheAppMan->Game->OverlayMan->hideOverlay(kOverlayViewHiScores, -1);
        cAppMan::TheAppMan->Game->OverlayMan->showOverlay(kOverlayRaceResults, -1);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", __16cNextRaceOverlayi);
#ifdef SKIP_ASM
cNextRaceOverlay::cNextRaceOverlay()
{
    gNextRaceTitles[kHeat_QuarterFinal] = appText(kOvNextRaceQuarterFinal);
    gNextRaceTitles[kHeat_SemiFinal] = appText(kOvNextRaceSemiFinal);
    gNextRaceTitles[kHeat_Final] = appText(kOvNextRaceFinal);
    ShowsMedals = 0;
    for (int i = 0; i < 3; i++) {
        widenText(MedalPoints[i], "No points");
    }
}
#endif

INCLUDE_ASM("ui/overlayman", onShow__16cNextRaceOverlayi);
#ifdef SKIP_ASM
void cNextRaceOverlay::onShow(int view)
{
    cBackdropOverlay::onShow(view);
    clear();
    SelectedEntry = 0;
    NumEntries = 0;
    Entries[0].Set(RESULTS_CONTINUE, appText(kOvOptionContinue));
    for (int i = 0; i < 16; i++) {
        gResultsRowColours[i] = kResultsColourNone;
    }
    for (int i = 0; i < 8; i++) {
        gResultsColumnColours[i] = kResultsColourNone;
    }
    ShowsMedals = 0;
    switch (gGameData.Roster.Mode) {
    case kGameModePracticeRace:
    case kGameModeCircuitRace:
    case kGameModeTest:
        setupNextRace();
        break;
    case kGameModePracticeShowoff:
    case kGameModeCircuitShowoff:
        setupNextShowoff();
        break;
    case kGameModePracticeTimedRace:
        setupNextTimedRace();
        break;
    }
    gpBXAudio->SayNextRace();
}
#endif

INCLUDE_ASM("ui/overlayman", onHide__16cNextRaceOverlayi);
#ifdef SKIP_ASM
void cNextRaceOverlay::onHide(int view)
{
    gpBXAudio->ClearAndPurge(SPEECH_NARRATOR);
}
#endif

INCLUDE_ASM("ui/overlayman", setupNextRace__16cNextRaceOverlay);
#ifdef SKIP_ASM
void cNextRaceOverlay::setupNextRace()
{
    // The rivals' names, with a column beside them for each player.
    if (gGameData.countPlayers() == 1) {
        setRowLayout(137.0f, 23.0f);
        setColumnX(0, 131.0f);
        setColumnWidth(0, 128.0f);
        setColumnWidth(1, 175.0f);
        setColumnAlign(0, kResultsAlignLeft);
        setColumnAlign(1, kResultsAlignLeft);
        NumColumns = 2;
    } else {
        setRowLayout(142.0f, 29.0f);
        setColumnX(0, 116.0f);
        setColumnWidth(0, 128.0f);
        setColumnWidth(1, 175.0f);
        setColumnWidth(2, 175.0f);
        setColumnAlign(0, kResultsAlignLeft);
        setColumnAlign(1, kResultsAlignLeft);
        setColumnAlign(2, kResultsAlignLeft);
        NumColumns = 3;
    }
    // The title and what it takes to win.
    PointsToBeat[0] = 0;
    tRaceRoster* roster = gGameData.getRoster();
    if (roster->Mode == kGameModePracticeRace || roster->Mode == kGameModeTest) {
        setTitle(appText(kSingleEventRaceTitle));
        Goal = appText(kOVSERaceDesc);
    } else {
        int heat = gGameData.getHeat();
        setTitle(gNextRaceTitles[heat]);
        Goal = appText(kNextRaceTexts[heat]);
    }
    // A row for each rider that the game controls.
    int line = 0;
    NumRows = roster->Count - gGameData.countPlayers();
    for (int i = 0; i < roster->Count; i++) {
        if (roster->Entries[i].SlotId == -1) {
            setColumnText(0, line, roster->Entries[i].Name);
            gResultsRowColours[line] = kResultsColourNone;
            line++;
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", setupNextShowoff__16cNextRaceOverlay);
#ifdef SKIP_ASM
void cNextRaceOverlay::setupNextShowoff()
{
    const char* points[3];
    char text[0x10];
    tRaceRoster* roster = gGameData.getRoster();
    setColumnX(0, 131.0f);
    setColumnX(1, 410.0f);
    NumColumns = 1;
    NumRows = 0;
    // The best score of the course so far.
    tRecordEntry* entry = gGameData.getRecords(kRecordList_Showoff, roster->Course)->Entries;
    formatText(PointsToBeat, appText(kOVBestScore), entry->Value);
    ShowsMedals = 1;
    LegendX = 50.0f;
    // The title and the goal. Two players ride against each other, not for medals.
    if (roster->Mode == kGameModePracticeShowoff) {
        setTitle(appText(kSETitleShowOff));
        if (gGameData.Roster.Count == 1) {
            Goal = appText(kOVSEShowoffDesc1P);
        } else {
            Goal = appText(kOVSEShowoffDesc2P);
            ShowsMedals = 0;
            LegendX = 148.0f;
        }
    } else {
        setTitle(appText(kWCTitleShowOff));
        Goal = appText(kOVWCShowoffDesc);
    }
    // The points for the three medals. Pipedream needs more than any other course.
    tRaceRoster* roster2 = gGameData.getRoster(); // the same one again, as in the original
    int course = roster2->Course;
    const unsigned short* format = appText(kOVMedalPoints);
    if (roster2->Mode == kGameModePracticeShowoff && roster2->Course == kVenuePipedream) {
        sprintf(text, "%d", 800000);
        formatText(MedalPoints[0], format, text);
        sprintf(text, "%d", 500000);
        formatText(MedalPoints[1], format, text);
        sprintf(text, "%d", 250000);
        formatText(MedalPoints[2], format, text);
    } else {
        SET_MEDAL_POINTS(points, course, kVenueGaribaldi, "55000", "40000", "25000");
        SET_MEDAL_POINTS(points, course, kVenueSnowdream, "95000", "65000", "35000");
        SET_MEDAL_POINTS(points, course, kVenueElysiumAlps, "225000", "150000", "75000");
        SET_MEDAL_POINTS(points, course, kVenueMesablanca, "225000", "150000", "75000");
        SET_MEDAL_POINTS(points, course, kVenueMerquryCity, "275000", "175000", "125000");
        SET_MEDAL_POINTS(points, course, kVenueTokyoMegaplex, "350000", "225000", "100000");
        SET_MEDAL_POINTS(points, course, kVenueAlohaIceJam, "175000", "115000", "75000");
        SET_MEDAL_POINTS(points, course, kVenueAlaska, "500000", "300000", "150000");
        for (int i = 0; i < 3; i++) {
            formatText(MedalPoints[i], format, points[i]);
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", setupNextTimedRace__16cNextRaceOverlay);
#ifdef SKIP_ASM
void cNextRaceOverlay::setupNextTimedRace()
{
    tRecordEntry* entry = gGameData.getRecords(kRecordList_TimedRace, gGameData.Roster.Course)->Entries;
    formatRaceTime(entry->Value, TimeToBeat);
    widenText(RecordPlayer, entry->Name);
    tRiderRecord* rider = &gRiderRecords[entry->Rider];
    widenText(RecordRider, rider->Name);
    setTitle(appText(kOvNextRaceTimeChallenge));
    Goal = appText(kTCNextRaceDesc);
}
#endif

INCLUDE_ASM("ui/overlayman", renderBack__16cNextRaceOverlay);
#ifdef SKIP_ASM
void cNextRaceOverlay::renderBack()
{
    float saved = cBackdropOverlay::PanelAlpha;
    int mode = gGameData.Roster.Mode;
    cBackdropOverlay::PanelAlpha = 0.8f;
    if (mode == kGameModeCircuitShowoff || mode == kGameModePracticeShowoff) {
        drawHeader(460.0f);
        gShapeRenderer.setColour(COLOUR_YELLOW);
        gShapeRenderer.scaleAlpha(TextAlpha);
        // The legend of the three kinds of multipliers.
        drawPicture(PICTURE_MULTIPLIER, LegendX, 150.0f, 0, 2.0f, 2.0f);
        gShapeRenderer.setColour(tARGB(1.0f, 1.0f, 0.471f, 0.039f));
        gShapeRenderer.scaleAlpha(TextAlpha);
        drawPicture(PICTURE_MULTIPLIER, LegendX, 215.0f, 0, 2.0f, 2.0f);
        gShapeRenderer.setColour(COLOUR_RED);
        gShapeRenderer.scaleAlpha(TextAlpha);
        drawPicture(PICTURE_MULTIPLIER, LegendX, 280.0f, 0, 2.0f, 2.0f);
    } else if (mode == kGameModePracticeTimedRace) {
        drawHeader(410.0f);
    } else {
        drawHeader(460.0f);
    }
    tRaceRoster* roster = gGameData.getRoster();
    if (mode == kGameModeCircuitRace || mode == kGameModePracticeRace) {
        // How angry each rider of the computer is with the players.
        int line = 0;
        for (int i = 0; i < roster->Count; i++) {
            if (roster->Entries[i].SlotId == -1) {
                int anger = roster->Entries[i].Opinions[gGameData.findEntry(0)].Anger;
                int limit = roster->Entries[i].Opinions[gGameData.findEntry(0)].AngerLimit;
                drawAnger(gResultsColumnPositions[1], gResultsRowPositions[line] + 3.0f, anger, limit);
                if (gGameData.countPlayers() == 2) {
                    anger = roster->Entries[i].Opinions[gGameData.findEntry(1)].Anger;
                    limit = roster->Entries[i].Opinions[gGameData.findEntry(1)].AngerLimit;
                    drawAnger(gResultsColumnPositions[2], gResultsRowPositions[line] + 3.0f, anger, limit);
                }
                line++;
            }
        }
    }
    if (ShowsMedals) {
        gShapeRenderer.setColour(COLOUR_WHITE);
        gShapeRenderer.scaleAlpha(TextAlpha);
        float y = 189.0f;
        for (int i = 0; i < 3; i++) {
            drawPicture(kNextRaceMedalPictures[i], 426.0f, y, 0, 0.6f, 0.6f);
            y += 40.0f;
        }
    }
    cBackdropOverlay::PanelAlpha = saved;
}
#endif

INCLUDE_ASM("ui/overlayman", renderFront__16cNextRaceOverlay);
#ifdef SKIP_ASM
void cNextRaceOverlay::renderFront()
{
    tRaceRoster* roster = gGameData.getRoster();
    float top = (480.0f - PanelHeight) * 0.5f + getOverlayPicture(PICTURE_PANEL_CORNER)->Height;
    int mode = roster->Mode;
    // A timed race: the players, and the record to beat with who set it.
    if (mode == kGameModePracticeTimedRace) {
        gShapeRenderer.setColour(COLOUR_WHITE);
        gShapeRenderer.Colour.A = TextAlpha;
        TitleFont->textShadowed(0.8f, 117.0f, top + 90.0f,
            reinterpret_cast<const char*>(gGameData.getPlayerName(gGameData.getSlotId(0))));
        TitleFont->textShadowed(0.85f, 117.0f, top + 120.0f,
            (gRiderRecords + gGameData.getRiderId(gGameData.getSlotId(0)))->Name);
        if (gGameData.countPlayers() == 2) {
            TitleFont->textShadowed(0.8f, 330.0f, top + 90.0f,
                reinterpret_cast<const char*>(gGameData.getPlayerName(gGameData.getSlotId(1))));
            TitleFont->textShadowed(0.85f, 330.0f, top + 120.0f,
                (gRiderRecords + gGameData.getRiderId(gGameData.getSlotId(1)))->Name);
        }
        gShapeRenderer.setColour(COLOUR_YELLOW);
        gShapeRenderer.Colour.A = TextAlpha;
        if (cAppMan::TheAppMan->Language == kLanguageGerman) {
            TitleFont->textShadowed(0.75f, 47.0f, top + 170.0f, appText(kOvTimeToBeatColon));
        } else {
            TitleFont->textShadowed(0.75f, 117.0f, top + 170.0f, appText(kOvTimeToBeatColon));
        }
        TitleFont->textShadowed(0.75f, 345.0f, top + 170.0f, appText(kOvByColon));
        TitleFont->textShadowed(0.75f, 480.0f, top + 170.0f, appText(kOvWithColon));
        gShapeRenderer.setColour(COLOUR_WHITE);
        gShapeRenderer.Colour.A = TextAlpha;
        MenuFont->textShadowed(0.92f, 117.0f, top + 200.0f, TimeToBeat);
        MenuFont->textShadowed(0.92f, 345.0f, top + 200.0f, RecordPlayer);
        MenuFont->textShadowed(0.92f, 480.0f, top + 200.0f, RecordRider);
    }
    if (mode == kGameModeCircuitRace || mode == kGameModeCircuitShowoff) {
        SmallTitle = 1;
    }
    // A race: the headings over the riders and their anger.
    if (mode == kGameModeCircuitRace || mode == kGameModePracticeRace) {
        gShapeRenderer.setColour(COLOUR_YELLOW);
        gShapeRenderer.scaleAlpha(TextAlpha);
        TitleFont->textShadowed(0.76f, gResultsColumnPositions[0], gResultsRowPositions[0] - 48.0f,
            appText(kOVTitleRiders));
        if (gGameData.countPlayers() == 1) {
            TitleFont->textShadowed(0.76f, gResultsColumnPositions[1], gResultsRowPositions[0] - 48.0f,
                appText(kOvTitleAggression));
            unsigned short text[16];
            formatText(text, appText(kOvVersusTitle), roster->Entries[gGameData.findEntry(0)].Name);
            TitleFont->textShadowed(0.47f, gResultsColumnPositions[1], gResultsRowPositions[0] - 23.0f, text);
        } else {
            TitleFont->textShadowed(0.76f, gResultsColumnPositions[1] + 65.0f, gResultsRowPositions[0] - 48.0f,
                appText(kOvTitleAggression));
            unsigned short text[16];
            formatText(text, appText(kOvVersusTitle), roster->Entries[gGameData.findEntry(0)].Name);
            TitleFont->textShadowed(0.47f, gResultsColumnPositions[1], gResultsRowPositions[0] - 23.0f, text);
            formatText(text, appText(kOvVersusTitle), roster->Entries[gGameData.findEntry(1)].Name);
            TitleFont->textShadowed(0.47f, gResultsColumnPositions[2], gResultsRowPositions[0] - 23.0f, text);
        }
    }
    cResultsOverlay::renderFront();
    if (PointsToBeat[0] && mode != kGameModePracticeTimedRace) {
        gShapeRenderer.setColour(COLOUR_YELLOW);
        gShapeRenderer.scaleAlpha(TextAlpha);
        TitleFont->textShadowed(0.7f, 116.0f, 118.0f, PointsToBeat);
    }
    // What to reach in this event.
    cTextBlock text;
    text.setFont(MenuFont);
    text.init();
    text.setScale(0.88f, 0.88f);
    text.TextColour = COLOUR_YELLOW;
    text.AlphaScale = TextAlpha;
    if (mode == kGameModeCircuitShowoff || mode == kGameModePracticeShowoff) {
        text.setRect(116.0f, 346.0f, 380.0f, 100.0f);
    } else if (mode == kGameModePracticeTimedRace) {
        text.setRect(116.0f, 320.0f, 380.0f, 100.0f);
    } else {
        text.setRect(116.0f, 352.0f, 380.0f, 100.0f);
    }
    text.addText(Goal);
    text.wrapText(0);
    text.draw(-1, 0);
    if (mode == kGameModeCircuitShowoff || mode == kGameModePracticeShowoff) {
        // The legend of the multipliers.
        float scale = 0.92f;
        const unsigned short* line0 = appText(kShowoffLegendMult2);
        const unsigned short* line1 = appText(kShowoffLegendMult3);
        const unsigned short* line2 = appText(kShowoffLegendMult5);
        gShapeRenderer.setColour(COLOUR_WHITE);
        gShapeRenderer.scaleAlpha(TextAlpha);
        float x = LegendX + 60.0f;
        if (cAppMan::TheAppMan->Language == kLanguageGerman) {
            scale = 0.828f;
        }
        MenuFont->textShadowed(scale, x, 170.0f, line0);
        MenuFont->textShadowed(scale, x, 235.0f, line1);
        MenuFont->textShadowed(scale, x, 300.0f, line2);
    }
    if (ShowsMedals) {
        gShapeRenderer.setColour(COLOUR_WHITE);
        gShapeRenderer.scaleAlpha(TextAlpha);
        // The points for each medal.
        float y = 194.0f;
        for (int i = 0; i < 3; i++) {
            MenuFont->textShadowed(0.92f, 486.0f, y, MedalPoints[i]);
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
    if (cAppMan::TheAppMan->Game->AI->IsLoading == 0) {
        NumEntries = 1;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", __16cUnlockedOverlayi);
#ifdef SKIP_ASM
cUnlockedOverlay::cUnlockedOverlay()
{
    gUnlockedTexts[PRIZE_KIND_SHOWOFF_COURSE] = appText(kUnlockShowoffCourseSingular);
    gUnlockedTexts[PRIZE_KIND_SSX_COURSE] = appText(kUnlockSSXCourseSingular);
    gUnlockedTexts[PRIZE_KIND_COURSE] = appText(kUnlockCourseSingular);
    gUnlockedTexts[PRIZE_KIND_CHARACTER] = appText(kUnlockCharSingular);
    gUnlockedTexts[PRIZE_KIND_BOARD] = appText(kUnlockBoardSingular);
    gUnlockedTexts[PRIZE_KIND_OUTFIT] = appText(kUnlockOutfitSingular);
    gUnlockedTexts[PRIZE_KIND_STATUS_LEVEL] = appText(kUnlockStatusLevelSingular);
    gUnlockedTexts[PRIZE_KIND_MEDAL] = appText(kHSCatMultiRaceTime);
    gUnlockedTexts[PRIZE_KIND_TRICK_BOOK_COMPLETED] = appText(kTrickBookCompleted);
    gUnlockedTexts[PRIZE_KIND_TRICK_BOOK] = appText(kUnlockTrickBookSingular);
    gUnlockedTextsPlural[PRIZE_KIND_SHOWOFF_COURSE] = appText(kUnlockShowoffCoursePlural);
    gUnlockedTextsPlural[PRIZE_KIND_SSX_COURSE] = appText(kUnlockSSXCoursePlural);
    gUnlockedTextsPlural[PRIZE_KIND_COURSE] = appText(kUnlockCoursePlural);
    gUnlockedTextsPlural[PRIZE_KIND_CHARACTER] = appText(kUnlockCharPlural);
    gUnlockedTextsPlural[PRIZE_KIND_BOARD] = appText(kUnlockBoardPlural);
    gUnlockedTextsPlural[PRIZE_KIND_OUTFIT] = appText(kUnlockOutfitPlural);
    gUnlockedTextsPlural[PRIZE_KIND_STATUS_LEVEL] = appText(kUnlockStatusLevelPlural);
    gUnlockedTextsPlural[PRIZE_KIND_MEDAL] = appText(kHSCatTrickPoints);
    gUnlockedTextsPlural[PRIZE_KIND_TRICK_BOOK_COMPLETED] = appText(kTrickBookCompleted);
    gUnlockedTextsPlural[PRIZE_KIND_TRICK_BOOK] = appText(kUnlockTrickBookPlural);
    KindPictures[PRIZE_KIND_SHOWOFF_COURSE] = PICTURE_SHOWOFF_COURSE;
    KindPictures[PRIZE_KIND_SSX_COURSE] = PICTURE_SSX_COURSE;
    KindPictures[PRIZE_KIND_COURSE] = -1;
    KindPictures[PRIZE_KIND_CHARACTER] = PICTURE_CHARACTER;
    KindPictures[PRIZE_KIND_BOARD] = PICTURE_BOARD;
    KindPictures[PRIZE_KIND_OUTFIT] = PICTURE_OUTFIT;
    KindPictures[PRIZE_KIND_STATUS_LEVEL] = PICTURE_STATUS_LEVEL;
    KindPictures[PRIZE_KIND_MEDAL] = -1;
    KindPictures[PRIZE_KIND_TRICK_BOOK_COMPLETED] = PICTURE_TRICK_BOOK_COMPLETED;
    KindPictures[PRIZE_KIND_TRICK_BOOK] = PICTURE_TRICK_BOOK;
}
#endif

INCLUDE_ASM("ui/overlayman", addUnlockLine__16cUnlockedOverlayii);
#ifdef SKIP_ASM
// Descriptive name: the game's text table. An inline of its own, as the table has to be read before the text's id.
inline const void* textTable()
{
    return cAppMan::TheAppMan->TextTable;
}

// Several things of a kind get one line with their number, a single one is named.
void cUnlockedOverlay::addUnlockLine(int kind, int slot)
{
    int count = UnlockCounts[slot][kind];
    // Several prizes of a kind are only counted, a single one is named.
    if (count >= 2) {
        formatText(gResultsText[0][NumLines], gUnlockedTextsPlural[kind], count);
        LinePictures[NumLines] = KindPictures[kind];
        NumLines++;
    } else if (count > 0) {
        if (kind == PRIZE_KIND_CHARACTER) {
            formatText(gResultsText[0][NumLines], gUnlockedTexts[kind], UnlockCounts[slot][kind],
                riderRecord(LastUnlocks[slot][kind]).Name);
            LinePictures[NumLines] = KindPictures[kind];
            NumLines++;
        } else if (kind == PRIZE_KIND_COURSE) {
            if (LastUnlocks[slot][kind] == kVenuePipedream) {
                formatText(gResultsText[0][NumLines], gUnlockedTexts[kind], UnlockCounts[slot][kind],
                    LOCALE_getstr(textTable(), gGameData.getTrackNameId(kVenuePipedream)));
                LinePictures[NumLines] = PICTURE_SHOWOFF_COURSE;
                NumLines++;
            } else if (LastUnlocks[slot][kind] == kVenueUntracked) {
                formatText(gResultsText[0][NumLines], gUnlockedTexts[kind], UnlockCounts[slot][kind],
                    LOCALE_getstr(textTable(), gGameData.getTrackNameId(kVenueUntracked)));
                LinePictures[NumLines] = -1; // no picture
                NumLines++;
            }
        } else if (kind == PRIZE_KIND_SHOWOFF_COURSE || kind == PRIZE_KIND_SSX_COURSE) {
            formatText(gResultsText[0][NumLines], gUnlockedTexts[kind], UnlockCounts[slot][kind],
                LOCALE_getstr(textTable(), gGameData.getTrackNameId(LastUnlocks[slot][kind])));
            LinePictures[NumLines] = KindPictures[kind];
            NumLines++;
        } else if (kind == PRIZE_KIND_OUTFIT) {
            tTrickBook* setup = gGameData.getTrickBook(gGameData.getSlotId(slot));
            int pages = setup->countCompletePages();
            formatText(gResultsText[0][NumLines], gUnlockedTexts[kind], UnlockCounts[slot][kind], pages);
            LinePictures[NumLines] = KindPictures[kind];
            NumLines++;
        } else {
            formatText(gResultsText[0][NumLines], gUnlockedTexts[kind], UnlockCounts[slot][kind]);
            LinePictures[NumLines] = KindPictures[kind];
            NumLines++;
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", onShow__16cUnlockedOverlayi);
#ifdef SKIP_ASM
// Does not match yet, see doc/problematic_functions.md
void cUnlockedOverlay::onShow(int view)
{
    int i;
    clear();
    SelectedEntry = 0;
    NumEntries = 0;
    Entries[0].Set(RESULTS_CONTINUE, appText(kOvOptionContinue));
    for (i = 0; i < 16; i++) {
        gResultsRowColours[i] = kResultsColourWhite;
    }
    for (i = 0; i < 8; i++) {
        gResultsColumnColours[i] = kResultsColourWhite;
    }
    setTitle("");
    CircuitRacesDone = 0;
    CircuitShowoffsDone = 0;
    if (gGameData.Roster.Mode == kGameModeCircuitRace) {
        CircuitRacesDone = gGameData.hasOpenedUntracked();
    } else {
        CircuitShowoffsDone = gGameData.hasOpenedPipedream();
    }
    const tPrize* prizes;
    int numPrizes = getPrizes(prizes);
    for (i = 0; i < 4; i++) {
        PlayerNames[i] = 0;
        RiderNames[i] = 0;
        HasUnlocks[i] = false;
        for (int kind = 0; kind <= PRIZE_KIND_TRICK_BOOK; kind++) {
            UnlockCounts[i][kind] = 0;
            LastUnlocks[i][kind] = 0;
        }
    }
    for (int i = 0; i < 28; i++) {
        LinePictures[i] = -1;
    }
    // Count the prizes by player and kind. A trick book's index is the number of new tricks.
    for (int i = 0; i < numPrizes; i++) {
        int slot = gGameData.findSlot(prizes[i].Player);
        if (slot < 0) {
            slot = 0;
        }
        if (prizes[i].Kind == PRIZE_KIND_TRICK_BOOK) {
            UnlockCounts[slot][prizes[i].Kind] = prizes[i].Index;
        } else {
            UnlockCounts[slot][prizes[i].Kind]++;
        }
        LastUnlocks[slot][prizes[i].Kind] = prizes[i].Index;
        HasUnlocks[slot] = true;
    }
    NumRows = 0;
    NumColumns = 1;
    NumLines = 0;
    // The first player's lines start at 0, those of the next one with a prize at 7.
    for (int slot = 0; slot < 4; slot++) {
        if (HasUnlocks[slot]) {
            addUnlockLine(PRIZE_KIND_OUTFIT, slot);
            addUnlockLine(PRIZE_KIND_TRICK_BOOK, slot);
            addUnlockLine(PRIZE_KIND_TRICK_BOOK_COMPLETED, slot);
            addUnlockLine(PRIZE_KIND_BOARD, slot);
            addUnlockLine(PRIZE_KIND_CHARACTER, slot);
            addUnlockLine(PRIZE_KIND_COURSE, slot);
            addUnlockLine(PRIZE_KIND_SSX_COURSE, slot);
            addUnlockLine(PRIZE_KIND_SHOWOFF_COURSE, slot);
            addUnlockLine(PRIZE_KIND_STATUS_LEVEL, slot);
            PlayerNames[slot] = gGameData.getPlayerName(gGameData.getSlotId(slot));
            if (UnlockCounts[slot][PRIZE_KIND_OUTFIT] > 0 || UnlockCounts[slot][PRIZE_KIND_BOARD] > 0) {
                RiderNames[slot] = riderRecord(gGameData.getRiderId(gGameData.getSlotId(slot))).Name;
            }
            if (NumLines > NumRows) {
                NumRows = NumLines;
            }
            NumLines = 7;
        }
    }
    setColumnX(0, 156.0f);
    float height = getOverlayPicture(PICTURE_PANEL_CORNER)->Height + 10.0f;
    float spacing = 13.0f;
    if (gGameData.countPlayers() == 2) {
        spacing = 10.0f;
    }
    setRowLayout(height + 7.0f + 23.0f + 51.0f, spacing);
    setColumnWidth(0, 280.0f);
    setColumnAlign(0, kResultsAlignLeft);
    Timeline.reset();
    // The lines are typed one after the other, with a pause after each.
    for (int line = 1; line <= NumRows; line++) {
        const unsigned short* text = gResultsText[0][line - 1];
        int extra = 80; // the pause
        if (textLength(text) == 0) {
            extra = 0;
        }
        Timeline.addRecord(line, line, 1, 0, 0, textLength(text) + extra);
    }
    gpBXAudio->SayUnlocked();
}
#endif

INCLUDE_ASM("ui/overlayman", onHide__16cUnlockedOverlayi);
#ifdef SKIP_ASM
void cUnlockedOverlay::onHide(int view)
{
    gpBXAudio->ClearAndPurge(SPEECH_NARRATOR);
}
#endif

INCLUDE_ASM("ui/overlayman", renderBack__16cUnlockedOverlay);
#ifdef SKIP_ASM
void cUnlockedOverlay::renderBack()
{
    drawHeader(460.0f);
    if (gGameData.countPlayers() != 2) {
        bool last = true;
        int i;
        for (i = 0; i < NumRows; i++) {
            if (Timeline.Step == i + 1) {
                if (LinePictures[i] > 0) {
                    last = false;
                    gShapeRenderer.setColour(COLOUR_WHITE);
                    drawPicture(LinePictures[i], 44.0f, 160.0f, 0, 1.0f, 1.0f);
                }
            }
        }
        if (Timeline.Step && last && LinePictures[i - 1] > 0) {
            gShapeRenderer.setColour(COLOUR_WHITE);
            drawPicture(LinePictures[i - 1], 44.0f, 160.0f, 0, 1.0f, 1.0f);
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", renderFront__16cUnlockedOverlay);
#ifdef SKIP_ASM
void cUnlockedOverlay::renderFront()
{
    float y = getOverlayPicture(PICTURE_PANEL_CORNER)->Height + 10.0f + 7.0f + 23.0f + 5.0f;
    gShapeRenderer.setColour(COLOUR_YELLOW);
    gShapeRenderer.scaleAlpha(TextAlpha);
    // A heading for each player who unlocked something, above the lines about it.
    for (int i = 0; i < 4; i++) {
        if (PlayerNames[i]) {
            unsigned short name[16];
            unsigned short line[200];
            widenText(name, PlayerNames[i]);
            usprintf(line, "%s%s", appText(kCongratsPlayer), name);
            TitleFont->textShadowed(0.656f, 116.0f, y, line);
            TitleFont->textShadowed(0.8f, 116.0f, y + 28.0f, appText(kCongratsUnlocked));
            y += 148.0f;
        }
    }
    // The lines, as far as they are typed by now.
    cTextPrinter typed;
    typed.setFont(MenuFont);
    typed.setSound(1);
    gShapeRenderer.setColour(COLOUR_WHITE);
    for (int row = 0; row < NumRows; row++) {
        if (gResultsText[0][row]) {
            typed.drawTyped(TEXT_LEFT, 0.85f, gResultsColumnPositions[0], gResultsRowPositions[row],
                            gResultsText[0][row], Timeline.getCount(row + 1), 1, 1);
        }
    }
    // The message about the end of the world circuit.
    if (CircuitRacesDone || CircuitShowoffsDone) {
        cTextBlock text;
        text.setFont(MenuFont);
        text.init();
        text.TextColour = COLOUR_WHITE;
        text.setScale(0.85f, 0.85f);
        text.setRect(65.0f, 330.0f, 450.0f, 100.0f);
        if (CircuitRacesDone) {
            text.addText(appText(kWCRaceDoneMsg));
        } else {
            text.addText(appText(kWCShowoffDoneMsg));
        }
        text.draw(-1, 0);
    }
    if (NumEntries > 0) {
        const unsigned short* texts[12];
        bool enabled[12];
        for (int i = 0; i < NumEntries; i++) {
            texts[i] = Entries[i].Text;
            enabled[i] = true;
        }
        drawMenu(600.0f, (PanelHeight + 480.0f) * 0.5f - 40.0f, MENU_UP_TO_X | MENU_UP_TO_Y, 0, 0.73f, texts,
            NumEntries, SelectedEntry, PICTURE_X, 1, 1, enabled);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", updateOverlay__16cUnlockedOverlay);
#ifdef SKIP_ASM
void cUnlockedOverlay::updateOverlay()
{
    cResultsOverlay::updateOverlay();
    if (cAppMan::TheAppMan->Game->AI->IsLoading == 0) {
        NumEntries = 1;
    }
    int buttons = getPressed(-1);
    if (buttons != 0 && (buttons & PAD_X) != 0) {
        playConfirmSound();
        if (Entries[SelectedEntry].Id == RESULTS_CONTINUE) {
            cAppMan::TheAppMan->Game->OverlayMan->hideOverlay(kOverlayUnlocked, -1);
            cAppMan::TheAppMan->Game->OverlayMan->showOverlay(kOverlayRaceResults, -1);
        }
    }
}
#endif

// Descriptive name: the characters of the name entry; 'd' deletes the last one and 'e' ends the name.
#define NAME_ENTRY_CHARACTERS "ABCDEFGHIJKLMNOPQRSTUVWXYZ1234567890 !()de"

INCLUDE_ASM("ui/overlayman", __21cHiScoreRecordOverlayi);
#ifdef SKIP_ASM
// The local array only gives the number of characters.
cHiScoreRecordOverlay::cHiScoreRecordOverlay()
{
    const char characters[] = NAME_ENTRY_CHARACTERS;
    MEM_fill(gNameEntryCharacters, 0, sizeof(characters) - 1);
    strncpy(gNameEntryCharacters[0], NAME_ENTRY_CHARACTERS, sizeof(characters) - 1);
    cResultsOverlay::FirstColumnIsPlace = 1;
}
#endif

INCLUDE_ASM("ui/overlayman", onShow__21cHiScoreRecordOverlayi);
#ifdef SKIP_ASM
void cHiScoreRecordOverlay::onShow(int view)
{
    cBackdropOverlay::onShow(view);
    clear();
    setRowLayout(getOverlayPicture(PICTURE_PANEL_CORNER)->Height + 10.0f + 7.0f + 23.0f + 39.0f, 3.0f);
    setColumnX(0, 131.0f);
    setColumnWidth(0, 83.0f);
    setColumnWidth(1, 128.0f);
    setColumnWidth(2, 73.0f);
    setColumnWidth(3, 90.0f);
    setColumnAlign(0, kResultsAlignLeft);
    setColumnAlign(1, kResultsAlignLeft);
    setColumnAlign(2, kResultsAlignLeft);
    setColumnAlign(3, kResultsAlignRight);
    NumColumns = 4;
    ReplaceName = true;
    SelectedEntry = 0;
    NumEntries = 0;
    for (int i = 0; i < 16; i++) {
        gResultsRowColours[i] = kResultsColourNone;
    }
    for (int i = 0; i < 8; i++) {
        gResultsColumnColours[i] = kResultsColourNone;
    }
    MEM_fill(Name, 0, sizeof(Name) - 1);
    // The title and the table of the kind of event that was just ridden.
    tRecordTable* records = 0;
    switch (gGameData.Roster.Mode) {
    case kGameModePracticeShowoff:
    case kGameModeCircuitShowoff:
        records = gGameData.getRecords(kRecordList_Showoff, gGameData.Roster.Course);
        formatText(gResultsTitle, gHiScoreTitles[kRecordList_Showoff], records->Count);
        break;
    case kGameModePracticeRace:
    case kGameModeCircuitRace:
    case kGameModeTest:
        records = gGameData.getRecords(kRecordList_Race, gGameData.Roster.Course);
        formatText(gResultsTitle, gHiScoreTitles[kRecordList_Race], records->Count);
        break;
    case kGameModePracticeTimedRace:
        records = gGameData.getRecords(kRecordList_TimedRace, gGameData.Roster.Course);
        copyText(gResultsTitle, appText(kOvNewChallengeRecord));
        break;
    }
    NumRows = records->Count;
    if (gGameData.Roster.Mode != kGameModePracticeTimedRace) {
        setColumnHeader(0, appText(kOvTitleRank));
        setColumnHeader(1, appText(kOvTitleName));
        setColumnHeader(2, appText(kOvTitleCharacterName));
        setColumnHeader(3, appText(kOvTitlePoints));
    }
    // The first of the beaten records; its player types a name.
    NextRecord = 0;
    showNextRecord();
}
#endif

INCLUDE_ASM("ui/overlayman", onHide__21cHiScoreRecordOverlayi);
#ifdef SKIP_ASM
void cHiScoreRecordOverlay::onHide(int view)
{
    gpBXAudio->ClearAndPurge(SPEECH_NARRATOR);
}
#endif

INCLUDE_ASM("ui/overlayman", renderBack__21cHiScoreRecordOverlay);
#ifdef SKIP_ASM
void cHiScoreRecordOverlay::renderBack()
{
    int mode = gGameData.Roster.Mode;
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    if (mode == kGameModePracticeTimedRace) {
        drawHeader(410.0f);
    } else {
        drawHeader(460.0f);
    }
    graphics->SetBlendMode(GM_BLEND_ALPHA);
    graphics->SetDrawLayer(RESULTS_LAYER_LETTER_CURSOR);
    char text[2];
    text[0] = gNameEntryCharacters[CursorRow][CursorColumn];
    text[1] = 0;
    MenuFont->textExtent(text, 0, 1.0f); // the original doesn't use the width
    gShapeRenderer.setColour(COLOUR_WHITE);
    if (BlinkOn) {
        gShapeRenderer.scaleAlpha(TextAlpha * 0.5f);
    } else {
        gShapeRenderer.scaleAlpha(TextAlpha * 0.2f);
    }
    drawPicture(PICTURE_LETTER_CURSOR, gNameEntryLeft + 1.0f + CursorColumn * kNameEntryCellWidth,
                kNameEntryTop + CursorRow * kNameEntryCellHeight - 1.0f, PICTURE_CENTRED_X, 1.12f, 1.1f);
    if (mode == kGameModePracticeTimedRace) {
        graphics->SetTexture(-1, 0);
        gShapeRenderer.setColour(COLOUR_WHITE);
        gShapeRenderer.scaleAlpha(0.3f);
        gShapeRenderer.drawRect(213.0f, 287.0f, 200.0f, 25.0f);
    } else {
        // The original measures the name with a full stop behind it and doesn't use the width.
        int length = libc__strlen(Name);
        Name[length] = '.';
        Name[length + 1] = 0;
        MenuFont->textExtent(Name, 0, 0.85f);
        Name[length] = 0;
        gShapeRenderer.setColour(tARGB(1.0f, 1.0f, 1.0f, 0.0f));
        if (BlinkOn) {
            gShapeRenderer.scaleAlpha(TextAlpha);
        } else {
            gShapeRenderer.scaleAlpha(TextAlpha * 0.4f);
        }
        drawPicture(PICTURE_NAME_CURSOR, gResultsColumnPositions[1] - 15.0f, NameY + 2.0f, 0, 1.2f, 1.2f);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", renderFront__21cHiScoreRecordOverlay);
#ifdef SKIP_ASM
void cHiScoreRecordOverlay::renderFront()
{
    int mode = gGameData.Roster.Mode;
    cResultsOverlay::renderFront();
    char text[2];
    memset(text, 0, sizeof(text));
    gShapeRenderer.setColour(COLOUR_WHITE);
    gShapeRenderer.scaleAlpha(TextAlpha);
    // The characters to choose from. In their table 'e' stands for the word for the end, 'd' for the arrow that deletes.
    float y = kNameEntryTop;
    for (int row = 0; row < NAME_ENTRY_ROWS; row++) {
        float x = gNameEntryLeft;
        for (int column = 0; column < NAME_ENTRY_COLUMNS; column++) {
            float width;
            text[0] = gNameEntryCharacters[row][column];
            if (!text[0]) {
                break;
            }
            if (text[0] == 'e') {
                width = MenuFont->textExtent(appText(kHSButtonEnd), 0, 0.55f);
                MenuFont->text(x - width * 0.5f, y + 4.0f, appText(kHSButtonEnd), 0.55f);
            } else if (text[0] == 'd') {
                drawPicture(PICTURE_NAME_CURSOR, x - 5.0f, y + 3.0f, PICTURE_MIRRORED, 1.23f, 1.23f);
            } else {
                width = MenuFont->textExtent(text, 0, 1.0f);
                MenuFont->text(x - width * 0.5f, y, text, 1.0f);
            }
            x += kNameEntryCellWidth;
        }
        y += kNameEntryCellHeight;
    }
    if (mode == kGameModePracticeTimedRace) {
        tRaceRoster* roster = gGameData.getRoster();
        tRecordTable* records = gGameData.getRecords(kRecordList_TimedRace, roster->Course);
        // A timed race: the new time, the one to beat and the difference.
        cTextBlock title;
        title.setFont(TitleFont);
        title.init();
        title.TextColour = COLOUR_YELLOW;
        title.setShadow(1);
        title.setAlign(TEXT_CENTRE);
        title.AlphaScale = TextAlpha;
        title.setScale(0.7f, 0.7f);
        title.setRect(132.0f, 135.0f, 370.0f, 100.0f);
        unsigned short message[256];
        formatText(message, appText(kHiScoreNewTCRecord));
        title.addText(message);
        title.wrapText(0);
        title.draw(-1, 0);
        gShapeRenderer.setColour(tARGB(1.0f, 1.0f, 0.471f, 0.039f));
        gShapeRenderer.Colour.A = TextAlpha;
        TitleFont->textRight(0.65f, 300.0f, 190.0f, appText(kHiScoreYourTime));
        TitleFont->textRight(0.65f, 300.0f, 210.0f, appText(kHiScoreOldTime));
        TitleFont->textRight(0.65f, 300.0f, 230.0f, appText(kHiScoreDifference));
        gShapeRenderer.setColour(COLOUR_WHITE);
        gShapeRenderer.Colour.A = TextAlpha;
        unsigned short time[24];
        formatRaceTime(records->Entries[0].Value, time);
        MenuFont->textRight(0.9f, 400.0f, 190.0f, time);
        unsigned short best[24];
        formatRaceTime(roster->TimeToBeat, best);
        MenuFont->textRight(0.9f, 400.0f, 210.0f, best);
        unsigned short difference[24];
        formatSignedTime(records->Entries[0].Value - roster->TimeToBeat, difference);
        gShapeRenderer.setColour(COLOUR_GREEN);
        gShapeRenderer.Colour.A = TextAlpha;
        MenuFont->textRight(0.9f, 400.0f, 230.0f, difference);
        gShapeRenderer.setColour(COLOUR_YELLOW);
        gShapeRenderer.Colour.A = TextAlpha;
        // Below them the name, as far as it is entered.
        TitleFont->textCentred(0.7f, 320.0f, 260.0f, appText(kHSNameEntryMessageLine2));
        if (Name[0]) {
            cAppMan::TheAppMan->GraphicsMan->SetDrawLayer(DRAW_LAYER_TOP);
            gShapeRenderer.setColour(COLOUR_YELLOW);
            gShapeRenderer.scaleAlpha(TextAlpha);
            MenuFont->textCentred(1.0f, 320.0f, 290.0f, Name);
        }
    } else if (Name[0]) {
        // Else the name goes into its row of the table.
        gShapeRenderer.setColour(COLOUR_YELLOW);
        gShapeRenderer.scaleAlpha(TextAlpha);
        MenuFont->textShadowed(0.85f, gResultsColumnPositions[1], NameY, Name);
    }
    if (cAppMan::TheAppMan->Game->AI->IsLoading == 0) {
        gShapeRenderer.setColour(COLOUR_WHITE);
        gShapeRenderer.scaleAlpha(TextAlpha);
        // What X does: the last character of the table ends the entry.
        const unsigned short* prompt = appText(kHSButtonSelect);
        if (CursorRow == NAME_ENTRY_ROWS - 1 && CursorColumn == NAME_ENTRY_COLUMNS - 1) {
            prompt = appText(kOvOptionContinue);
        }
        bool enabled = true;
        MenuFont->textExtent(prompt, 0, 0.73f);
        float promptY = 430.0f;
        if (mode == kGameModePracticeTimedRace) {
            promptY = 405.0f;
        }
        drawMenu(600.0f, promptY, MENU_UP_TO_X | MENU_UP_TO_Y, 0, 0.73f, &prompt, 1, -1, PICTURE_X, 1, 0, &enabled);
    }
    gShapeRenderer.setColour(COLOUR_YELLOW);
    gShapeRenderer.scaleAlpha(TextAlpha);
    if (mode != kGameModePracticeTimedRace) {
        TitleFont->textCentred(0.7f, 320.0f, 256.0f, appText(kHSNameEntryMessageLine1));
        TitleFont->textCentred(0.7f, 320.0f, 280.0f, appText(kHSNameEntryMessageLine2));
    }
}
#endif

INCLUDE_ASM("ui/overlayman", updateOverlay__21cHiScoreRecordOverlay);
#ifdef SKIP_ASM
void cHiScoreRecordOverlay::updateOverlay()
{
    cResultsOverlay::updateOverlay();
    int buttons = getPressed(cAppMan::TheAppMan->Game->OverlayMan->ActivePad);
    if (buttons == 0) {
        return;
    }
    // Up, down, left and right, on the pad or the left stick; cells without a character are skipped.
    if (buttons & PAD_UP) {
        playMoveSound();
        CursorRow--;
        if (CursorRow < 0) {
            CursorRow = NAME_ENTRY_ROWS - 1;
        }
        while (gNameEntryCharacters[CursorRow][CursorColumn] == 0) {
            CursorRow--;
        }
    }
    if (buttons & PAD_DOWN) {
        playMoveSound();
        CursorRow = (CursorRow + 1) % NAME_ENTRY_ROWS;
        while (gNameEntryCharacters[CursorRow][CursorColumn] == 0) {
            CursorRow = (CursorRow + 1) % NAME_ENTRY_ROWS;
        }
    }
    if (buttons & PAD_LEFT) {
        playMoveSound();
        CursorColumn--;
        if (CursorColumn < 0) {
            CursorColumn = NAME_ENTRY_COLUMNS - 1;
        }
        while (gNameEntryCharacters[CursorRow][CursorColumn] == 0) {
            CursorColumn--;
        }
    }
    if (buttons & PAD_RIGHT) {
        playMoveSound();
        CursorColumn = (CursorColumn + 1) % NAME_ENTRY_COLUMNS;
        while (gNameEntryCharacters[CursorRow][CursorColumn] == 0) {
            CursorColumn = (CursorColumn + 1) % NAME_ENTRY_COLUMNS;
        }
    }
    // The X button takes the character.
    if (buttons & PAD_X) {
        char character = gNameEntryCharacters[CursorRow][CursorColumn];
        playConfirmSound();
        if (character == 'd') {
            playBackSound();
            if (ReplaceName) {
                ReplaceName = false;
            }
            if (NameLength > 0) {
                NameLength--;
                Name[NameLength] = 0;
            }
        } else if (character == 'e') {
            ReplaceName = true;
            if (!showNextRecord()) {
                // After the last record: the unlocked things if there are any but medals, else the results.
                int unlocked = 0;
                int count = gNumPrizes;
                const tPrize* prizes = gPrizes;
                for (int i = 0; i < count; i++) {
                    if (prizes[i].Kind != PRIZE_KIND_MEDAL) {
                        unlocked++;
                    }
                }
                cAppMan::TheAppMan->Game->OverlayMan->hideOverlay(kOverlayHiScoreRecord, -1);
                if (unlocked) {
                    cAppMan::TheAppMan->Game->OverlayMan->showOverlay(kOverlayUnlocked, -1);
                } else {
                    cAppMan::TheAppMan->Game->OverlayMan->showOverlay(kOverlayRaceResults, -1);
                }
            }
        } else {
            if (ReplaceName) {
                ReplaceName = false;
                MEM_fill(Name, 0, sizeof(Name) - 1);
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

INCLUDE_ASM("ui/overlayman", showNextRecord__21cHiScoreRecordOverlay);
#ifdef SKIP_ASM
// Does not match yet, see doc/problematic_functions.md
bool cHiScoreRecordOverlay::showNextRecord()
{
    tHiScoreRecord* record = &gBeatenRecords[NextRecord];
    tRecordTable* records = record->Part;
    // The name typed for the record before this one goes to the player and into the table.
    if (NextRecord > 0) {
        const char* name = gGameData.setPlayerName(cAppMan::TheAppMan->Game->OverlayMan->ActivePad, Name);
        libc__strcpy_newlib_(Name, name);
        libc__strcpy_newlib_((gBeatenRecords + NextRecord - 1)->Entry->Name, name);
    }
    int mode = gGameData.Roster.Mode;
    if (record->Rider < 0) {
        return false;
    }
    MEM_fill(gResultsText, 0, sizeof(gResultsText));
    cAppMan::TheAppMan->Game->OverlayMan->setPad(record->Rider);
    // The table the record is in. Its row is white and its name empty, as the player types that. A timed race has no table.
    for (int i = 0; i < record->Part->Count; i++) {
        tRecordEntry* entry = &records->Entries[i];
        setColumnText(0, i, i + 1);
        if (entry == record->Entry) {
            gResultsRowColours[i] = kResultsColourWhite;
            NameY = gResultsRowPositions[i];
            gpBXAudio->SayNewRecord(i);
            if (ReplaceName) {
                libc__strcpy_newlib_(Name, entry->Name);
                const unsigned short* format = appText(kHSNameEntryMessage);
                formatText(NameMessage, format, Name);
            }
        } else {
            gResultsRowColours[i] = kResultsColourNone;
            setColumnText(1, i, entry->Name);
        }
        setColumnText(2, i, riderRecord(entry->Rider).Name);
        if (record->Part->AreTimes) {
            formatRaceTime(entry->Value, gResultsText[3][i]);
        } else {
            setColumnText(3, i, entry->Value);
        }
        if (mode == kGameModePracticeTimedRace) {
            setColumnText(0, i, "");
            setColumnText(1, i, "");
            setColumnText(2, i, "");
            setColumnText(3, i, "");
        }
    }
    if (record->Part->AreTimes) {
        setColumnHeader(3, appText(kOvTitleTime));
    } else {
        setColumnHeader(3, appText(kOvTitlePoints));
    }
    if (mode == kGameModePracticeTimedRace) {
        setColumnHeader(3, "");
    }
    // The cursor starts at the last character, which ends the name.
    CursorRow = NAME_ENTRY_ROWS - 1;
    CursorColumn = NAME_ENTRY_COLUMNS - 1;
    NameLength = libc__strlen(Name);
    NextRecord++;
    return true;
}
#endif

INCLUDE_ASM("ui/overlayman", renderBack__14cLessonOverlay);
#ifdef SKIP_ASM
void cLessonOverlay::renderBack()
{
    cAppMan::TheAppMan->Game->LessonMan->drawOverlay(this);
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
    TitleText = kOVSaveReplay;
}
#endif

INCLUDE_ASM("ui/overlayman", drawRect__12cSaveOverlayRC5tARGBffff);
#ifdef SKIP_ASM
void cSaveOverlay::drawRect(const tARGB& colour, float x, float y, float width, float height)
{
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    graphics->SetBlendMode(GM_BLEND_OPAQUE);
    graphics->SetTexture(-1, 0);
    gShapeRenderer.setColour(colour);
    gShapeRenderer.drawRect(x, y, width, height);
}
#endif

INCLUDE_ASM("ui/overlayman", drawSaving__12cSaveOverlay);
#ifdef SKIP_ASM
void cSaveOverlay::drawSaving()
{
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    graphics->SetBlendMode(GM_BLEND_ALPHA);
    graphics->SetTexture(-1, 0);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    drawBackdrop(290.0f, SAVING_LAYER_PANEL);
    // the empty bar, in the middle of the screen
    float height = getOverlayPicture(PICTURE_BOX_FILLING)->Height * 0.8f;
    float top = 240.0f - height * 0.5f;
    graphics->SetDrawLayer(SAVING_LAYER_BAR_EMPTY);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    float bottom = top + height;
    float left = 104.0f;
    float step = 412.0f / 15.0f; // the bar has 15 parts
    drawBox(BOX_FILLING, left, top, 412.0f, height);
    graphics->SetDrawLayer(SAVING_LAYER_BAR_LINES);
    graphics->SetTexture(-1, 0);
    gShapeRenderer.setColour(1.0f, 0.0f, 0.0f, 0.0f);
    // the lines between its parts
    float x = left + step;
    for (int i = 0; i < 14; i++, x += step) {
        gShapeRenderer.drawLine(x, top + 0.5f, x, bottom - 1.0f);
    }
    graphics->SetDrawLayer(SAVING_LAYER_BAR_FILLED);
    // the part that is done
    if (mProgress > 0.0f) {
        float filled = step * 14.0f * mProgress + step;
        gShapeRenderer.setColour(0.8f, 0.0f, 0.9f, 0.0f);
        drawBox(BOX_FILLING, left - 1.0f, top, filled, height);
    }
    graphics->SetDrawLayer(SAVING_LAYER_BAR_FRAME);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    drawBox(BOX_FRAME, 104.0f, top - 0.5f, 412.0f, height);
    cFont* font = cAppMan::TheAppMan->MenuFont;
    unsigned short message[0x100];
    cTextBlock text;
    // the message above it
    formatText(message, appText(kOvSaveSaving), mActiveTitleString);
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
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    float boxWidth = width + 10.0f;
    left = 320.0f - boxWidth * 0.5f;
    text.setFont(font);
    text.setRect(left, 144.0f, boxWidth, font->MaxCharHeight);
    text.addText(message);
    text.setAlign(TEXT_CENTRE);
    text.draw(-1, 0);
    drawCardWarning();
}
#endif

INCLUDE_ASM("ui/overlayman", drawCardWarning__12cSaveOverlay);
#ifdef SKIP_ASM
void cSaveOverlay::drawCardWarning()
{
    const unsigned short* message;
    if (mpMemCard->IsRemovable()) {
        message = LOCALE_getstr(cAppMan::TheAppMan->TextTable, kOVDontRemoveCard);
    } else {
        message = LOCALE_getstr(cAppMan::TheAppMan->TextTable, kOVDontTurnOffPower);
    }
    cAppMan::TheAppMan->GraphicsMan->SetDrawLayer(DRAW_LAYER_TOP);
    cTextBlock text;
    text.setFont(cAppMan::TheAppMan->MenuFont);
    text.setAlign(TEXT_CENTRE);
    text.setRect(128.0f, 312.0f, 384.0f, 96.0f);
    text.addText(message);
    text.TextColour = tARGB(mFlash, 1.0f, 1.0f, 1.0f);
    text.draw(-1, 0);
}
#endif

INCLUDE_ASM("ui/overlayman", drawSaveScreen__12cSaveOverlay);
#ifdef SKIP_ASM
void cSaveOverlay::drawSaveScreen()
{
    drawBackdrop(420.0f, SAVE_LAYER_PANEL);
    drawTitle(appText(TitleText), SAVE_LAYER_TITLE, 25.0f);
    tARGB on(1.0f, 1.0f, 1.0f, 1.0f);
    tARGB off(0.5f, 1.0f, 1.0f, 1.0f);
    tARGB selected(1.0f, 1.0f, 0.8203125f, 0.0f);
    tARGB bar(0.7f, 0.15625f, 0.29296875f, 0.78125f);
    // Dimmed while a question or a message lies on top.
    if (mState != kMCOverlay_Save) {
        on = tARGB(1.0f, 0.4f, 0.4f, 0.4f);
        selected = tARGB(0.4f, 1.0f, 0.8203125f, 0.0f);
        bar = tARGB(0.4f, 0.15625f, 0.29296875f, 0.78125f);
    }
    cFont* font = cAppMan::TheAppMan->MenuFont;
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    float y = 480.0f * 0.18f;
    float step = 36.0f; // from one line to the next
    graphics->SetDrawLayer(0xB); // nothing is drawn in it: SAVE_LAYER_CARD follows
    graphics->SetBlendMode(GM_BLEND_ALPHA);
    graphics->SetTextureClamp(GM_CLAMP_EDGE, 0);
    graphics->SetTexture(-1, 0);
    graphics->SetDrawLayer(SAVE_LAYER_CARD);
    gShapeRenderer.setColour(on);
    unsigned short line[0x80];
    // The memory card's name, with its status below.
    mpMemCard->GetDeviceName(mSelectedDevice, line, 0x80);
    float width = font->textExtent(line, 0, 1.0f);
    font->textShadowed(1.0f, 320.0f - width * 0.5f, y, line);
    cTextBlock text;
    text.setFont(font);
    mpMemCard->GetStatus(line);
    width = font->textExtent(line, 0, 1.0f);
    float height = font->MaxCharHeight;
    y = height + y;
    text.setRect(320.0f - width * 0.5f, y + 7.0f, width, height * 3.0f);
    text.addText(line);
    text.setAlign(TEXT_CENTRE);
    text.draw(-1, 0);
    graphics->SetDrawLayer(SAVE_LAYER_LIST);
    // The files, with a bar behind the selected one. For the settings there is only one.
    y = 168.0f;
    for (int i = 0; i < mpMemCard->GetMaxFiles(); i++) {
        unsigned short title[0x100];
        mpMemCard->GetTitleString(i, title);
        if (i == mFileCursor && textLength(title)) {
            graphics->SetDrawLayer(SAVE_LAYER_SELECTION);
            graphics->SetTexture(-1, 0);
            gShapeRenderer.setColour(bar);
            gShapeRenderer.drawRect(192.0f, y - 480.0f * 0.022f, 640.0f * 0.58f, 36.0f);
            graphics->SetDrawLayer(SAVE_LAYER_LIST);
            gShapeRenderer.setColour(selected); // no effect: the next line sets another colour
        }
        gShapeRenderer.setColour(on);
        usprintf(line, "%d", i + 1);
        font->textShadowed(1.0f, 640.0f * 0.32f, y, line);
        font->textShadowed(1.0f, 640.0f * 0.37f, y, title);
        if (mFileType == kMCFileType_Settings) {
            break;
        }
        y += step;
    }
    // What the buttons do, first the texts and then the pictures. What isn't possible now is faint.
    y = 288.0f;
    step = -2.0f; // from a text to its picture
    float x = 448.0f;
    const unsigned short* choose = appText(kOVSave);
    const unsigned short* back = appText(kOVCancel);
    const unsigned short* erase = appText(kOVDelete);
    graphics->SetTexture(-1, 0);
    float row = font->MaxCharHeight + 10.0f;
    float chooseY = row + row + y;
    float backY = row * 3.0f + y;
    float eraseY = row * 4.0f + y;
    gShapeRenderer.setColour(cMCOverlayManager::mCanSaveTo ? on : off);
    font->textShadowed(1.0f, x, chooseY, choose);
    chooseY += step;
    gShapeRenderer.setColour(cMCOverlayManager::mCanCancel ? on : off);
    font->textShadowed(1.0f, x, backY, back);
    backY += step;
    gShapeRenderer.setColour(cMCOverlayManager::mCanDelete ? on : off);
    font->textShadowed(1.0f, x, eraseY, erase);
    eraseY += step;
    x = 420.0f;
    gShapeRenderer.setColour(cMCOverlayManager::mCanSaveTo ? on : off);
    drawPicture(PICTURE_X, x, chooseY, 0, 1.0f, 1.0f);
    gShapeRenderer.setColour(on);
    drawPicture(PICTURE_TRIANGLE, x, backY, 0, 1.0f, 1.0f);
    gShapeRenderer.setColour(cMCOverlayManager::mCanDelete ? on : off);
    drawPicture(PICTURE_CIRCLE, x, eraseY, 0, 1.0f, 1.0f);
    // Darkens the whole screen below the question or the message.
    if (mState != kMCOverlay_Save) {
        graphics->SetBlendMode(GM_BLEND_ALPHA);
        graphics->SetTexture(-1, 0);
        gShapeRenderer.setColour(0.8f, 0.0f, 0.0f, 0.0f);
        gShapeRenderer.drawRect(0.0f, 0.0f, 640.0f, 480.0f);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", drawQuestion__12cSaveOverlayPCUsT1T1i);
#ifdef SKIP_ASM
// Does not match yet, see doc/problematic_functions.md
void cSaveOverlay::drawQuestion(const unsigned short* title, const unsigned short* yes,
                                const unsigned short* no, int crossIsYes)
{
    drawBackdrop(300.0f, MESSAGE_LAYER_PANEL);
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    graphics->SetDrawLayer(0x12); // nothing is drawn in it: DRAW_LAYER_TOP follows
    cFont* font = cAppMan::TheAppMan->MenuFont;
    cTextBlock text;
    text.setFont(font);
    // The text in the middle of the screen.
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
        text.setLineHeight(text.LineHeight + 4.0f);
    }
    text.setAlign(TEXT_CENTRE);
    text.getNumLines(); // the original counts them and doesn't use the number
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    graphics->SetDrawLayer(DRAW_LAYER_TOP);
    graphics->SetBlendMode(GM_BLEND_SCALE);
    text.draw(-1, 0);
    // Which button means yes.
    int yesPicture;
    int noPicture;
    if (crossIsYes) {
        yesPicture = PICTURE_X;
        noPicture = PICTURE_TRIANGLE;
    } else {
        yesPicture = PICTURE_TRIANGLE;
        noPicture = PICTURE_X;
    }
    float y = 295.0f;
    float itemX;
    // The two answers side by side, or the only one in the middle, each behind its button.
    if (yes && no) {
        float noWidth = font->textExtent(no, 0, 1.0f);
        float right = width * 0.13f;
        float left = width * 0.27f;
        float x = centre - (centre + right + 24.0f + noWidth - (centre - left)) * 0.5f - (centre - left) + centre;
        itemX = x - left;
        drawPicture(yesPicture, itemX, y, 0, 1.0f, 1.0f);
        gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
        font->textShadowed(1.0f, itemX + 24.0f, 296.0f, yes);
        itemX = x + right;
        drawPicture(noPicture, itemX, y, 0, 1.0f, 1.0f);
        gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
        font->textShadowed(1.0f, itemX + 24.0f, 296.0f, no);
    } else if (yes || no) {
        const unsigned short* prompt = no;
        if (yes) {
            prompt = yes;
        }
        itemX = centre - (font->textExtent(prompt, 0, 1.0f) + 24.0f) * 0.5f;
        drawPicture(yesPicture, itemX, y, 0, 1.0f, 1.0f);
        gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
        font->textShadowed(1.0f, itemX + 24.0f, y + 1.0f, prompt);
    }
}
#endif

INCLUDE_ASM("ui/overlayman", drawMessage__12cSaveOverlayPCUs);
#ifdef SKIP_ASM
void cSaveOverlay::drawMessage(const unsigned short* message)
{
    float width = 0.0f;
    drawBackdrop(300.0f, MESSAGE_LAYER_PANEL);
    cAppMan::TheAppMan->GraphicsMan->SetDrawLayer(MESSAGE_LAYER_TEXT);
    cFont* font = cAppMan::TheAppMan->MenuFont;
    if (message) {
        width += font->textExtent(message, 0, 1.0f);
    }
    // A long message goes into lines of 320 or 384.
    if (width < 200.0f) {
        width = 200.0f;
    } else if (width > 384.0f) {
        if (width > 512.0f) {
            width = 384.0f;
        } else {
            width = 320.0f;
        }
    }
    // The text in the middle of the screen.
    float height = font->MaxCharHeight;
    float boxWidth = width + 10.0f;
    float top = static_cast<int>(240.0f - height * 0.5f);
    float left = 320.0f - boxWidth * 0.5f;
    cTextBlock text;
    text.setFont(font);
    text.setRect(left, top, boxWidth, height);
    text.setAlign(TEXT_CENTRE);
    if (message) {
        text.addText(message);
        text.setLineHeight(text.LineHeight + 4.0f);
    }
    text.getNumLines(); // the original counts them and doesn't use the number
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    text.draw(-1, 0);
}
#endif

INCLUDE_ASM("ui/overlayman", drawDeviceSelect__12cSaveOverlay);
#ifdef SKIP_ASM
void cSaveOverlay::drawDeviceSelect()
{
    unsigned short name[0x100];
    tARGB bar(0.7f, 0.15625f, 0.29296875f, 0.78125f);
    drawBackdrop(380.0f, SAVE_LAYER_PANEL);
    float y = 96.0f;
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    cFont* font = cAppMan::TheAppMan->MenuFont;
    graphics->SetDrawLayer(SAVE_LAYER_DEVICES);
    graphics->SetBlendMode(GM_BLEND_ALPHA);
    graphics->SetTextureClamp(GM_CLAMP_EDGE, 0);
    graphics->SetTexture(-1, 0);
    font->text(640.0f * 0.06f, 480.0f * 0.04f, appText(TitleText), 1.3f);
    // The memory cards, with a bar behind the selected one. Those that can't be used are grey.
    for (int i = 0; i < mpMemCard->GetMaxDevices(); i++) {
        if (i == mSelectedDevice) {
            graphics->SetDrawLayer(SAVE_LAYER_SELECTION);
            graphics->SetTexture(-1, 0);
            gShapeRenderer.setColour(bar);
            // a bar in the middle of the screen
            gShapeRenderer.drawRect((640.0f - 640.0f * 0.82f) * 0.5f, y - 3.0f, 640.0f * 0.82f, 480.0f * 0.06f);
            graphics->SetDrawLayer(SAVE_LAYER_LIST);
            // No effect: the colour of the name is set again below.
            gShapeRenderer.setColour(tARGB(0.7f, 0.15625f, 0.29296875f, 0.78125f));
        }
        GetDeviceDisplayString(i, name, 0x100);
        if (mDevices[i].bPluggedIn && mDevices[i].bValid) {
            gShapeRenderer.setColour(COLOUR_WHITE);
        } else {
            gShapeRenderer.setColour(tARGB(1.0f, 0.5f, 0.5f, 0.5f));
        }
        font->textShadowed(1.1f, 96.0f, y, name);
        y += 480.0f * 0.055f;
    }
    // What the buttons do, first the texts and then the pictures.
    tARGB on(1.0f, 1.0f, 1.0f, 1.0f);
    tARGB off(0.5f, 1.0f, 1.0f, 1.0f);
    y = 288.0f;
    float x = 512.0f;
    const unsigned short* choose = appText(kOVContinue);
    const unsigned short* back = appText(kOVCancel);
    float height = font->MaxCharHeight + 4.0f;
    float backY = height * 3.0f + y;
    float chooseY = height + height + y;
    if (mDevices[mSelectedDevice].bPluggedIn && mDevices[mSelectedDevice].bValid) {
        gShapeRenderer.setColour(on);
    } else {
        gShapeRenderer.setColour(off);
    }
    font->textShadowed(1.0f, x, chooseY, choose);
    gShapeRenderer.setColour(on);
    font->textShadowed(1.0f, x, backY, back);
    x -= 28.0f;
    chooseY += -2.0f;
    backY += -2.0f;
    if (mDevices[mSelectedDevice].bPluggedIn && mDevices[mSelectedDevice].bValid) {
        gShapeRenderer.setColour(on);
    } else {
        gShapeRenderer.setColour(off);
    }
    drawPicture(PICTURE_X, x, chooseY, 0, 1.0f, 1.0f);
    gShapeRenderer.setColour(on);
    drawPicture(PICTURE_TRIANGLE, x, backY, 0, 1.0f, 1.0f);
}
#endif

INCLUDE_ASM("ui/overlayman", OnHighlightNextDevice__12cSaveOverlay);
#ifdef SKIP_ASM
void cSaveOverlay::OnHighlightNextDevice()
{
    if (mSelectedDevice < mNumDevices - 1) {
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

INCLUDE_ASM("ui/overlayman", onDeviceSelected__12cSaveOverlay);
#ifdef SKIP_ASM
void cSaveOverlay::onDeviceSelected()
{
    playConfirmSound();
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

INCLUDE_ASM("ui/overlayman", onAccept__12cSaveOverlay);
#ifdef SKIP_ASM
void cSaveOverlay::onAccept()
{
    playConfirmSound();
}
#endif

INCLUDE_ASM("ui/overlayman", onCancel__12cSaveOverlay);
#ifdef SKIP_ASM
void cSaveOverlay::onCancel()
{
    playBackSound();
}
#endif

INCLUDE_ASM("ui/overlayman", onShow__25cPointDistributionOverlayi);
#ifdef SKIP_ASM
void cPointDistributionOverlay::onShow(int view)
{
    cBackdropOverlay::onShow(view);
    gStatTitleIds[0] = kCharTitleEdging;
    gStatTitleIds[1] = kCharTitleSpeed;
    gStatTitleIds[2] = kCharTitleStability;
    gStatTitleIds[3] = kCharTitleTricks;
    int points = gGameData.getPoints(gGameData.getSlotId(0));
    SaveState = SAVE_NONE;
    ShowsNewRank = 0;
    TimeLeft = 0.0f;
    PointsAtStart = points;
    Unknown43C = points;
    gGameData.setVideoPath("");
    gGameData.HasVideo = 0;
    if (gGameData.HasNewRank == 1) {
        gpBXAudio->SayPlayerRank(gGameData.getRank(gGameData.getSlotId(0)));
    }
}
#endif

INCLUDE_ASM("ui/overlayman", onHide__25cPointDistributionOverlayi);
#ifdef SKIP_ASM
void cPointDistributionOverlay::onHide(int view)
{
    gpBXAudio->ClearAndPurge(SPEECH_NARRATOR);
}
#endif

INCLUDE_ASM("ui/overlayman", showNewRank__25cPointDistributionOverlay);
#ifdef SKIP_ASM
int cPointDistributionOverlay::showNewRank()
{
    if (gGameData.HasNewRank == 1) {
        ShowsNewRank = 1;
        TimeLeft = 5.0f;
    }
    return ShowsNewRank;
}
#endif

INCLUDE_ASM("ui/overlayman", updateOverlay__25cPointDistributionOverlay);
#ifdef SKIP_ASM
void cPointDistributionOverlay::updateOverlay()
{
    int done = 0;
    cBackdropOverlay::updateOverlay();
    // The points are being saved. Then a new rank is shown first, if there is one.
    if (SaveState == SAVE_RUNNING) {
        update();
        if (!isManagerDone()) {
            return;
        }
        if (isManagerSaved()) {
            gGameData.applyOptions();
            done = showNewRank() == 0;
        }
        SaveState = SAVE_NONE;
        ManagerLoseState();
    }
    // The new rank stays for a while, then the screen is done.
    if (ShowsNewRank) {
        if (TimeLeft > 0.0f && !MessageLines[0]) {
            TimeLeft -= 1.0f / 60.0f;
        }
        if (TimeLeft <= 0.0f) {
            done = 1;
        }
    } else if (MessageLines[0]) {
        // The question whether to save: yes, no, or back to the points.
        int result = getMessageAnswer(-1);
        if (result == ANSWER_CANCEL) {
            return;
        }
        if (result == ANSWER_NONE) {
            return;
        }
        if (result == ANSWER_REFUSE) {
            SaveState = SAVE_NONE;
            if (showNewRank() == 0) {
                done = 1;
            }
        } else if (result == ANSWER_ACCEPT && SaveState == SAVE_ASKED) {
            SaveState = SAVE_RUNNING;
            START_SAVING_SETTINGS();
        }
    } else {
        // Up and down pick a stat, left and right move a point. Cross only works with all points given out.
        int buttons = getPressed(-1);
        if (buttons) {
            if (buttons & PAD_UP) {
                playPointSound();
                SelectedStat--;
                if (SelectedStat < 0) {
                    SelectedStat = 3;
                }
            }
            if (buttons & PAD_DOWN) {
                playPointSound();
                SelectedStat++;
                if (SelectedStat >= 4) {
                    SelectedStat = 0;
                }
            }
            if (buttons & PAD_LEFT) {
                if (gGameData.lowerStat(gGameData.getSlotId(0), SelectedStat)) {
                    playPointSound();
                } else {
                    playRefusedSound();
                }
            }
            if (buttons & PAD_RIGHT) {
                if (gGameData.raiseStat(gGameData.getSlotId(0), SelectedStat)) {
                    playPointSound();
                } else {
                    playRefusedSound();
                }
            }
            if ((buttons & PAD_X) && !gGameData.getPoints(gGameData.getSlotId(0))) {
                SaveState = SAVE_ASKED;
                setMessage(appText(kOVSavePoints), 0, appText(kOVYes), appText(kOVNo), appText(kOVCancel));
            }
        }
    }
    // On to the next event, or with a new rank over the rider's video to the rider setup.
    if (done) {
        cAppMan::TheAppMan->Game->OverlayMan->hideOverlay(kOverlayPointDistribution, -1);
        if (gGameData.HasNewRank == 1) {
            gGameData.getRank(gGameData.getSlotId(0)); // the original looks this up and doesn't use it
            tRiderRecord* rider = &gRiderRecords[gGameData.getRiderId(gGameData.getSlotId(0))];
            cAppMan::TheAppMan->Game->AI->endRaceGoOn();
            gGameData.NextScreen = static_cast<tNextScreen>(NEXT_RIDER_SETUP | NEXT_VIDEO);
            cAppMan::TheAppMan->Game->IsLeaving = 1;
            char path[64];
            sprintf(path, "data/video/rr_%s.mpc", rider->Prefix);
            gGameData.setVideoPath(path);
            gGameData.HasVideo = 1;
        } else {
            cAppMan::TheAppMan->Game->OverlayMan->showOverlay(kOverlaySelectNextEvent, -1);
        }
    }
}
#endif

INCLUDE_ASM("ui/overlayman", renderFront__25cPointDistributionOverlay);
#ifdef SKIP_ASM
void cPointDistributionOverlay::renderFront()
{
    if (MessageLines[0]) {
        drawPromptMessage();
        return;
    }
    if (SaveState == SAVE_RUNNING) {
        drawManager();
        return;
    }
    // Once the points are given out: the old and the new rank.
    if (ShowsNewRank) {
        drawBackdrop(300.0f, POINTS_LAYER_PANEL);
        cAppMan::TheAppMan->GraphicsMan->SetDrawLayer(POINTS_LAYER_CONTENTS);
        // The ranks' texts go from the highest to the lowest, so the one behind is the old rank.
        int level = gGameData.getRankTextId(gGameData.getSlotId(0));
        gShapeRenderer.setColour(COLOUR_WHITE);
        MenuFont->textCentred(0.9f, 320.0f, 165.0f, appText(kRiderRank_congrats));
        MenuFont->textCentred(0.9f, 320.0f, 200.0f, appText(kRiderRank_gonefrom));
        gShapeRenderer.setColour(COLOUR_YELLOW);
        MenuFont->textCentred(1.2f, 320.0f, 230.0f, appText(level + 1));
        gShapeRenderer.setColour(COLOUR_WHITE);
        MenuFont->textCentred(0.9f, 320.0f, 265.0f, appText(kRiderRank_goneto));
        gShapeRenderer.setColour(COLOUR_YELLOW);
        MenuFont->textCentred(1.2f, 320.0f, 295.0f, appText(level));
        gShapeRenderer.setColour(COLOUR_WHITE);
        MenuFont->textRight(0.87f, 600.0f, 323.0f, appText(kOVLoading));
        return;
    }
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    drawBackdrop(460.0f, POINTS_LAYER_PANEL);
    gShapeRenderer.setColour(COLOUR_WHITE);
    TitleFont->textShadowed(0.77f, 115.0f, 48.0f, appText(kPDistTitle));
    graphics->SetDrawLayer(POINTS_LAYER_CONTENTS);
    cFE3DProgressBar bar(0, 0);
    bar.setEmptyPicture(PICTURE_STAT_BAR_EMPTY);
    bar.setFilledPicture(PICTURE_STAT_BAR_FILLED);
    bar.setEndPicture(PICTURE_STAT_BAR_END);
    bar.setStartColour(COLOUR_WHITE);
    bar.setEndColour(COLOUR_WHITE);
    bar.setLimitColour(COLOUR_RED);
    // The points left.
    float height = 10.0f;
    int points = gGameData.getPoints(gGameData.getSlotId(0));
    static int firstPoints = points;
    bar.setWidth(PointsAtStart * 6.0f);
    bar.setHeight(height);
    bar.setFilledTileUV(PointsAtStart, 1.0f);
    bar.setMaximum(PointsAtStart);
    bar.setValue(points);
    bar.setPosition(335.0f, 244.0f, 0.0f, 1.0f);
    bar.renderText();
    gShapeRenderer.setColour(COLOUR_WHITE);
    MenuFont->textRight(0.88f, 328.0f, 240.0f, appText(kPDistPointsLeft));
    // The four stats, each with its bar. What the board adds is drawn in red.
    tRiderStat stats[4];
    gGameData.getStats(gGameData.getSlotId(0), stats);
    float y = 270.0f;
    for (int i = 0; i < 4; i++) {
        const unsigned short* title = appText(gStatTitleIds[i]);
        if (SelectedStat == i) {
            gShapeRenderer.setColour(COLOUR_YELLOW);
            drawPicture(PICTURE_ARROW_LEFT, 182.0f, y - 3.0f, 0, 0.68f, 0.68f);
            drawPicture(PICTURE_ARROW_RIGHT, 455.0f, y - 3.0f, 0, 0.68f, 0.68f);
        } else {
            gShapeRenderer.setColour(COLOUR_WHITE);
        }
        MenuFont->textRight(0.88f, 177.0f, y - 5.0f, title);
        bar.setWidth(stats[i].Total * 5.0f);
        bar.setHeight(10.0f);
        bar.setFilledTileUV(stats[i].Total, 1.0f);
        bar.setMaximum(stats[i].Total);
        bar.setValue(stats[i].Current);
        bar.setUpperLimit(static_cast<float>(stats[i].Current) + static_cast<float>(stats[i].BoardBonus));
        bar.setPosition(200.0f, y, 0.0f, 1.0f);
        char text[16];
        sprintf(text, "%d/%d", stats[i].Current + stats[i].BoardBonus, stats[i].Total);
        MenuFont->textShadowed(0.88f, 470.0f, y - 5.0f, text);
        bar.renderText();
        y += 19.0f;
    }
    char name[32];
    tRiderRecord* rider = &gRiderRecords[gGameData.getRiderId(gGameData.getSlotId(0))];
    libc__strcpy_newlib_(name, rider->Name);
    gShapeRenderer.setColour(tARGB(1.0f, 1.0f, 0.471f, 0.039f));
    TitleFont->textCentred(1.3f, 320.0f, 113.0f, name);
    gShapeRenderer.setColour(COLOUR_YELLOW);
    TitleFont->textCentred(0.88f, 320.0f, 75.0f, appText(kOVPointsCongratulations));
    cTextBlock help;
    help.setFont(MenuFont);
    help.init();
    help.TextColour = COLOUR_WHITE;
    help.setShadow(1);
    help.AlphaScale = TextAlpha;
    help.setScale(0.9f, 0.9f);
    help.setRect(130.0f, 165.0f, 400.0f, 100.0f);
    help.addText(appText(kPDistEarnNew));
    help.wrapText(0);
    help.draw(-1, 0);
    // It goes on only when no point is left.
    if (points == 0) {
        const unsigned short* prompt = appText(kHSButtonSelect);
        bool enabled = true;
        drawMenu(600.0f, 430.0f, MENU_UP_TO_X | MENU_UP_TO_Y, 0, 0.73f, &prompt, 1, 0, PICTURE_X, 1, 0, &enabled);
    } else {
        appText(kOVPointsUseAll); // the original gets this text and does not use it
        cTextBlock left;
        left.setFont(MenuFont);
        left.init();
        left.TextColour = COLOUR_WHITE;
        left.AlphaScale = TextAlpha;
        left.setScale(0.8f, 0.8f);
        left.setRect(115.0f, 370.0f, 400.0f, 50.0f);
        left.addText(appText(kPDistMustDistAll));
        help.setAlign(TEXT_CENTRE); // the first text's, as in retail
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
// Does not match yet, see doc/problematic_functions.md
void cSelectNextVenueOverlay::onShow(int view)
{
    // Descriptive name: the texts of the venue lines.
    static unsigned short texts[13][0x28];
    cBackdropOverlay::onShow(view);
    SelectedLine = 0;
    int mode = gGameData.NextMode;
    // The venues to choose from, then an empty line and the one to quit.
    if (mode == kGameModePracticeFreeride) {
        NumVenues = kNumVenues;
        NumLines = kNumVenues + 2;
        for (int i = 0; i < kNumVenues; i++) {
            Venues[i] = getVenue(i);
        }
    } else if (mode == kGameModeCircuitRace || mode == kGameModePracticeRace || mode == kGameModePracticeTimedRace) {
        NumVenues = kNumRaceVenues;
        NumLines = kNumRaceVenues + 2;
        for (int i = 0; i < kNumRaceVenues; i++) {
            Venues[i] = getRaceVenue(i);
        }
    } else {
        NumVenues = kNumShowoffVenues;
        NumLines = kNumShowoffVenues + 2;
        for (int i = 0; i < kNumShowoffVenues; i++) {
            Venues[i] = getShowoffVenue(i);
        }
    }
    if (mode == kGameModePracticeShowoff) {
        NumLines++;
        NumVenues++;
        Venues[kNumShowoffVenues] = kVenuePipedream;
    }
    for (int i = 0; i < NumVenues; i++) {
        switch (Venues[i]) {
        case kVenueGaribaldi:
            VenuePictures[i] = PICTURE_GARIBALDI;
            break;
        case kVenueSnowdream:
            VenuePictures[i] = PICTURE_SNOWDREAM;
            break;
        case kVenueElysiumAlps:
            VenuePictures[i] = PICTURE_ELYSIUM_ALPS;
            break;
        case kVenueMesablanca:
            VenuePictures[i] = PICTURE_MESABLANCA;
            break;
        case kVenueMerquryCity:
            VenuePictures[i] = PICTURE_MERQURY_CITY;
            break;
        case kVenueAlohaIceJam:
            VenuePictures[i] = PICTURE_ALOHA_ICE_JAM;
            break;
        case kVenuePipedream:
            VenuePictures[i] = PICTURE_PIPEDREAM;
            break;
        case kVenueUntracked:
            VenuePictures[i] = PICTURE_UNTRACKED;
            break;
        case kVenueTokyoMegaplex:
            VenuePictures[i] = PICTURE_TOKYO_MEGAPLEX;
            break;
        case kVenueBigAirDome:
            VenuePictures[i] = PICTURE_BIG_AIR_DOME;
            break;
        case kVenueTrickTutorial:
            VenuePictures[i] = PICTURE_TRICK_TUTORIAL;
            break;
        case kVenueAlaska:
            VenuePictures[i] = PICTURE_ALASKA;
            break;
        }
    }
    for (int i = 0; i < NumLines; i++) {
        LineTexts[i] = texts[i];
    }
    for (int i = 0; i < NumVenues; i++) {
        VenueEnabled[i] = gGameData.isCourseOpen(mode, Venues[i]);
    }
    ListLeft = 640.0f;
    ListTop = (480.0f - NumLines * (MenuFont->MaxCharHeight * 0.73f)) * 0.5f;
    // The original takes half the number of characters off the left edge.
    float width = 0.0f;
    for (int i = 0; i < NumVenues; i++) {
        const tVenueRecord* record = &gVenueRecords[Venues[i]];
        widenText(LineTexts[i], record->Name);
        float length = static_cast<unsigned int>(libc__strlen(record->Name));
        if (width < length) {
            width = length;
        }
    }
    widenText(LineTexts[NumLines - 2], "");
    copyText(LineTexts[NumLines - 1], appText(kOvOptionQuitCaps));
    ListLeft -= width * 0.5f;
}
#endif

INCLUDE_ASM("ui/overlayman", updateOverlay__23cSelectNextVenueOverlay);
#ifdef SKIP_ASM
void cSelectNextVenueOverlay::updateOverlay()
{
    int leave = 0;
    cBackdropOverlay::updateOverlay();
    // The settings are being saved: wait for the end, then leave. After a failure the list is back.
    if (SaveState == SAVE_RUNNING) {
        update();
        if (!isManagerDone()) {
            return;
        }
        leave = isManagerSaved() != 0;
        SaveState = SAVE_NONE;
        ManagerLoseState();
    }
    // A question is open. Only cancel stays here; without saving, any other answer leaves at once.
    if (MessageLines[0] != 0) {
        int result = getMessageAnswer(-1);
        if (result == ANSWER_NONE) {
            return;
        }
        if (result == ANSWER_CANCEL) {
            SaveState = SAVE_NONE;
        } else if (result == ANSWER_ACCEPT && SaveState == SAVE_ASKED) {
            SaveState = SAVE_RUNNING;
            START_SAVING_SETTINGS();
        } else {
            leave = 1;
        }
    } else {
        int buttons = getPressed(-1);
        if (buttons & PAD_UP) {
            playMoveSound();
            SelectedLine--;
            if (SelectedLine < 0) {
                SelectedLine = NumLines - 1;
            }
            // Skip the empty line before the last one.
            if (SelectedLine == NumLines - 2) {
                SelectedLine = NumLines - 3;
            }
        }
        if (buttons & PAD_DOWN) {
            playMoveSound();
            SelectedLine++;
            if (SelectedLine >= NumLines) {
                SelectedLine = 0;
            }
            if (SelectedLine == NumLines - 2) {
                SelectedLine = NumLines - 1;
            }
        }
        // The last line quits, the others start the next race; triangle goes back to where the player came from.
        if ((buttons & PAD_X) && SelectedLine == NumLines - 1) {
            if (gGameData.takeSoundOptions()) {
                SaveState = SAVE_ASKED;
                setMessage(appText(kOVSaveBeforeExit), 0, appText(kOVYes), appText(kOVNo), appText(kOVCancel));
            } else {
                setMessage(appText(kOVAreYouSure), 0, appText(kOVYes), 0, appText(kOVNo));
            }
        } else if ((buttons & PAD_X) && SelectedLine < NumLines - 2 && VenueEnabled[SelectedLine]) {
            gGameData.NextCourse = Venues[SelectedLine];
            gGameData.NextScreen = NEXT_RACE;
            gGameData.resetRivalRace();
            cAppMan::TheAppMan->Game->OverlayMan->hideOverlay(kOverlaySelectNextVenue, -1);
            cAppMan::TheAppMan->Game->IsLeaving = 1;
            gGameData.HasNextEvent = 1;
        } else if (buttons & PAD_TRIANGLE) {
            cAppMan::TheAppMan->Game->OverlayMan->hideOverlay(kOverlaySelectNextVenue, -1);
            if (BackToResults) {
                cAppMan::TheAppMan->Game->OverlayMan->showOverlay(kOverlayRaceResults, -1);
            } else {
                cAppMan::TheAppMan->Game->OverlayMan->showOverlay(kOverlaySelectNextEvent, -1);
            }
        }
    }
    // Back to the front end.
    if (leave) {
        cAppMan::TheAppMan->Game->OverlayMan->hideOverlay(kOverlaySelectNextVenue, -1);
        gGameData.applyOptions();
        cAppMan::TheAppMan->Game->AI->endRaceGoOn();
        gGameData.NextScreen = NEXT_FRONT_END;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", renderFront__23cSelectNextVenueOverlay);
#ifdef SKIP_ASM
void cSelectNextVenueOverlay::renderFront()
{
    if (MessageLines[0]) {
        drawPromptMessage();
        return;
    }
    if (SaveState == SAVE_RUNNING) {
        drawManager();
        return;
    }
    cAppMan::TheAppMan->GraphicsMan->SetDrawLayer(0x10); // nothing is drawn in it: drawBackdrop sets its own
    drawBackdrop(460.0f, MENU_LAYER_PANEL);
    float top = getOverlayPicture(PICTURE_PANEL_CORNER)->Height + 10.0f;
    gShapeRenderer.setColour(COLOUR_WHITE);
    gShapeRenderer.scaleAlpha(TextAlpha);
    top += 7.0f;
    TitleFont->textShadowed(1.0f, 116.0f, top, appText(kOVNextVenue));
    cTextBlock text;
    text.setFont(TitleFont);
    text.init();
    text.TextColour = COLOUR_YELLOW;
    text.AlphaScale = TextAlpha;
    text.setScale(0.62f, 0.62f);
    text.setRect(134.0f, top + 40.0f, 390.0f, 150.0f);
    // The mode goes on at the venue that is chosen.
    int mode = gGameData.NextMode;
    unsigned short message[200];
    if (mode == kGameModeCircuitRace) {
        usprintf(message, "%s %s %s", appText(kHelp_ContinueIn), appText(kNextOv_WorldCircuitRace),
            appText(kHelp_NextVenue));
    } else if (mode == kGameModeCircuitShowoff) {
        usprintf(message, "%s %s %s", appText(kHelp_ContinueIn), appText(kNextOv_WorldCircuitShowoff),
            appText(kHelp_NextVenue));
    } else if (mode == kGameModePracticeFreeride) {
        usprintf(message, "%s %s %s", appText(kHelp_ContinueIn), appText(kNextOv_Freeride), appText(kHelp_NextVenue));
    } else if (mode == kGameModePracticeRace) {
        usprintf(message, "%s %s %s", appText(kHelp_ContinueIn), appText(kNextOv_SingleEventRace),
            appText(kHelp_NextVenue));
    } else if (mode == kGameModePracticeShowoff) {
        usprintf(message, "%s %s %s", appText(kHelp_ContinueIn), appText(kNextOv_SingleEventShowoff),
            appText(kHelp_NextVenue));
    } else {
        usprintf(message, "%s %s %s", appText(kHelp_ContinueIn), appText(kNextOv_SingleEventTimeC),
            appText(kHelp_NextVenue));
    }
    text.addText(message);
    text.draw(-1, 0);
    float y = 170.0f;
    drawMenu(320.0f, y, MENU_CENTRED_X, 0, 0.92f, const_cast<const unsigned short**>(LineTexts), NumLines, SelectedLine,
        PICTURE_X, 1, 1, VenueEnabled);
    // The selected venue's picture; the lines behind the venues have none.
    if (SelectedLine < NumVenues) {
        int picture = VenuePictures[SelectedLine];
        if (VenueEnabled[SelectedLine]) {
            drawPicture(picture, 116.0f, y, 0, 1.0f, 1.0f);
        }
    }
    const unsigned short* prompt = appText(kPauseBack);
    bool enabled = true;
    drawMenu(600.0f - MenuFont->textExtent(appText(kPauseBack), 0, 0.73f), 430.0f, MENU_UP_TO_Y, 0, 0.73f, &prompt, 1,
        -1, PICTURE_TRIANGLE, 1, 0, &enabled);
    if (mode == kGameModeCircuitRace || mode == kGameModeCircuitShowoff) {
        // In the world circuit the player's best medal at each venue.
        gShapeRenderer.setColour(COLOUR_YELLOW);
        MenuFont->textShadowed(0.9f, 450.0f, 148.0f, appText(kOvCurrentMedalCaps));
        for (int i = 0; i < NumVenues; i++) {
            unsigned short medal[16];
            switch (gGameData.getMedal(gGameData.NextMode, Venues[i])) {
            case kMedalGold:
                copyText(medal, appText(kMEDAL_gold_camelcaps));
                break;
            case kMedalSilver:
                copyText(medal, appText(kMEDAL_silver_camelcaps));
                break;
            case kMedalBronze:
                copyText(medal, appText(kMEDAL_bronze_camelcaps));
                break;
            default:
                copyText(medal, appText(kMEDAL_none_camelcaps));
                break;
            }
            gShapeRenderer.setColour(COLOUR_WHITE);
            if (!VenueEnabled[i]) {
                gShapeRenderer.setColour(tARGB(1.0f, 0.4f, 0.4f, 0.4f));
            }
            MenuFont->textShadowed(0.92f, 450.0f, (MenuFont->MaxCharHeight * 0.92f + 4.0f) * i + 170.0f, medal);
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
void cSelectNextEventOverlay::onShow(int view)
{
    cBackdropOverlay::onShow(view);
    LineTexts[NEXT_EVENT_RACE] = appText(kOvRace);
    LineTexts[NEXT_EVENT_SHOWOFF] = appText(kOvShowoff);
    LineTexts[NEXT_EVENT_TIME_CHALLENGE] = appText(kOvTimeChallenge);
    LineTexts[NEXT_EVENT_SET_UP_CHARACTER] = appText(kOVSetupCharacter);
    LineTexts[NEXT_EVENT_QUIT] = appText(kOvOptionQuitCaps);
    // The world circuit has no time challenge. The list starts on the kind of the last event.
    int mode = gGameData.Roster.Mode;
    LineEnabled[NEXT_EVENT_RACE] = 1;
    LineEnabled[NEXT_EVENT_SHOWOFF] = 1;
    LineEnabled[NEXT_EVENT_TIME_CHALLENGE] = 1;
    LineEnabled[NEXT_EVENT_SET_UP_CHARACTER] = 1;
    LineEnabled[NEXT_EVENT_QUIT] = 1;
    if (mode == kGameModeCircuitRace || mode == kGameModeCircuitShowoff) {
        LineEnabled[NEXT_EVENT_TIME_CHALLENGE] = 0;
    }
    if (mode == kGameModePracticeTimedRace) {
        SelectedLine = NEXT_EVENT_TIME_CHALLENGE;
    } else if (mode == kGameModePracticeShowoff || mode == kGameModeCircuitShowoff) {
        SelectedLine = NEXT_EVENT_SHOWOFF;
    } else {
        SelectedLine = NEXT_EVENT_RACE;
    }
    // The list is in the middle of the screen, as wide as its longest line.
    ListScale = 1.0f;
    ListLeft = 320.0f;
    ListTop = (480.0f - (MenuFont->MaxCharHeight + 4.0f) * NUM_NEXT_EVENT_LINES) * 0.5f;
    float width = 0.0f;
    for (int i = 0; i < NUM_NEXT_EVENT_LINES; i++) {
        float textWidth = MenuFont->textExtent(LineTexts[i], 0, ListScale);
        if (width < textWidth) {
            width = textWidth;
        }
    }
    ListLeft -= width * 0.5f;
    gGameData.setVideoPath("");
    gGameData.HasVideo = 0;
}
#endif

INCLUDE_RODATA("ui/overlayman", D_0038E5F0);

INCLUDE_ASM("ui/overlayman", updateOverlay__23cSelectNextEventOverlay);
#ifdef SKIP_ASM
void cSelectNextEventOverlay::updateOverlay()
{
    int leave = 0;
    cBackdropOverlay::updateOverlay();
    // The settings are being saved: wait for the end, then leave. After a failure the list is back.
    if (SaveState == SAVE_RUNNING) {
        update();
        if (!isManagerDone()) {
            return;
        }
        leave = isManagerSaved() != 0;
        SaveState = SAVE_NONE;
        ManagerLoseState();
    }
    // A question is open. Only cancel stays here; without saving, any other answer leaves at once.
    if (MessageLines[0] != 0) {
        int result = getMessageAnswer(-1);
        if (result == ANSWER_NONE) {
            return;
        }
        if (result == ANSWER_CANCEL) {
            SaveState = SAVE_NONE;
        } else if (result == ANSWER_ACCEPT && SaveState == SAVE_ASKED) {
            SaveState = SAVE_RUNNING;
            START_SAVING_SETTINGS();
        } else {
            leave = 1;
        }
    } else {
        // The list. A race or a showoff stays what the last event was, world circuit or single event.
        int buttons = getPressed(-1);
        if (buttons) {
            if (buttons & PAD_UP) {
                playMoveSound();
                SelectedLine--;
                if (SelectedLine < 0) {
                    SelectedLine = NUM_NEXT_EVENT_LINES - 1;
                }
            } else if (buttons & PAD_DOWN) {
                playMoveSound();
                SelectedLine++;
                if (SelectedLine >= NUM_NEXT_EVENT_LINES) {
                    SelectedLine = NEXT_EVENT_RACE;
                }
            } else if (buttons & PAD_X) {
                switch (SelectedLine) {
                case NEXT_EVENT_RACE:
                    playConfirmSound();
                    if (gGameData.getRoster()->Mode == kGameModeCircuitRace ||
                        gGameData.getRoster()->Mode == kGameModeCircuitShowoff) {
                        gGameData.NextMode = kGameModeCircuitRace;
                        gGameData.NextCount = gGameData.Options.Settings.MaxBoarders;
                    } else {
                        gGameData.NextMode = kGameModePracticeRace;
                        gGameData.NextCount = gGameData.Options.Settings.MaxBoarders;
                    }
                    leave = 1;
                    break;
                case NEXT_EVENT_SHOWOFF:
                    playConfirmSound();
                    if (gGameData.getRoster()->Mode == kGameModeCircuitRace ||
                        gGameData.getRoster()->Mode == kGameModeCircuitShowoff) {
                        gGameData.NextMode = kGameModeCircuitShowoff;
                        gGameData.NextCount = gGameData.countPlayers();
                    } else {
                        gGameData.NextMode = kGameModePracticeShowoff;
                        gGameData.NextCount = gGameData.countPlayers();
                    }
                    leave = 1;
                    break;
                case NEXT_EVENT_TIME_CHALLENGE:
                    if (LineEnabled[NEXT_EVENT_TIME_CHALLENGE]) {
                        playConfirmSound();
                        leave = 1;
                        gGameData.NextMode = kGameModePracticeTimedRace;
                        gGameData.NextCount = gGameData.countPlayers();
                    }
                    break;
                case NEXT_EVENT_SET_UP_CHARACTER:
                    playConfirmSound();
                    setMessage(appText(kOVGoToFrontEnd), 0, appText(kOVYes), 0, appText(kOVNo));
                    break;
                case NEXT_EVENT_QUIT:
                    playConfirmSound();
                    if (gGameData.takeSoundOptions()) {
                        SaveState = SAVE_ASKED;
                        setMessage(appText(kOVSaveBeforeExit), 0, appText(kOVYes), appText(kOVNo), appText(kOVCancel));
                    } else {
                        setMessage(appText(kOVAreYouSure), 0, appText(kOVYes), 0, appText(kOVNo));
                    }
                    break;
                }
            } else if (buttons & PAD_TRIANGLE) {
                if (BackToResults) {
                    playBackSound();
                    cAppMan::TheAppMan->Game->OverlayMan->hideOverlay(kOverlaySelectNextEvent, -1);
                    cAppMan::TheAppMan->Game->OverlayMan->showOverlay(kOverlayRaceResults, -1);
                }
            }
        }
    }
    // On to the choice of the venue, or out to the rider setup or the front end.
    if (leave) {
        cAppMan::TheAppMan->Game->OverlayMan->hideOverlay(kOverlaySelectNextEvent, -1);
        if (SelectedLine == NEXT_EVENT_SET_UP_CHARACTER) {
            gGameData.applyOptions();
            cAppMan::TheAppMan->Game->AI->endRaceGoOn();
            gGameData.NextScreen = NEXT_RIDER_SETUP;
        } else if (SelectedLine == NEXT_EVENT_QUIT) {
            gGameData.applyOptions();
            cAppMan::TheAppMan->Game->AI->endRaceGoOn();
            gGameData.NextScreen = NEXT_FRONT_END;
        } else {
            cAppMan::TheAppMan->Game->OverlayMan->showOverlay(kOverlaySelectNextVenue, -1);
        }
    }
}
#undef START_SAVING_SETTINGS
#endif

INCLUDE_ASM("ui/overlayman", renderFront__23cSelectNextEventOverlay);
#ifdef SKIP_ASM
void cSelectNextEventOverlay::renderFront()
{
    if (MessageLines[0]) {
        drawPromptMessage();
        return;
    }
    if (SaveState == SAVE_RUNNING) {
        drawManager();
        return;
    }
    cAppMan::TheAppMan->GraphicsMan->SetDrawLayer(0x10); // nothing is drawn in it: drawBackdrop sets its own
    drawBackdrop(300.0f, MENU_LAYER_PANEL);
    float top = getOverlayPicture(PICTURE_PANEL_CORNER)->Height + 90.0f;
    gShapeRenderer.setColour(COLOUR_WHITE);
    gShapeRenderer.scaleAlpha(TextAlpha);
    top += 7.0f;
    TitleFont->textShadowed(1.0f, 116.0f, top, appText(kOVNextEvent));
    // "Continue in" the world circuit, freeride or single event.
    cTextBlock text;
    text.setFont(TitleFont);
    text.init();
    text.TextColour = COLOUR_YELLOW;
    text.AlphaScale = TextAlpha;
    text.setScale(0.62f, 0.62f);
    text.setRect(134.0f, top + 32.0f, 390.0f, 150.0f);
    unsigned short message[200];
    int mode = gGameData.Roster.Mode;
    if (mode == kGameModeCircuitRace || mode == kGameModeCircuitShowoff) {
        usprintf(message, "%s %s %s", appText(kHelp_ContinueIn), appText(kNextOv_WorldCircuit),
            appText(kHelp_NextEvent));
    } else if (mode == kGameModePracticeFreeride) {
        usprintf(message, "%s %s %s", appText(kHelp_ContinueIn), appText(kNextOv_Freeride), appText(kHelp_NextEvent));
    } else {
        usprintf(message, "%s %s %s", appText(kHelp_ContinueIn), appText(kNextOv_SingleEvent),
            appText(kHelp_NextEvent));
    }
    text.addText(message);
    text.draw(-1, 0);
    // The way back, if there is one, and the list.
    const unsigned short* prompt = appText(kPauseBack);
    bool enabled = true;
    float x = 600.0f - MenuFont->textExtent(appText(kPauseBack), 0, 0.73f);
    if (BackToResults) {
        drawMenu(x, 350.0f, MENU_UP_TO_Y, 0, 0.73f, &prompt, 1, -1, PICTURE_TRIANGLE, 1, 0, &enabled);
    }
    drawMenu(320.0f, 240.0f, MENU_CENTRED_X, 0, 0.92f, LineTexts, NUM_NEXT_EVENT_LINES, SelectedLine, PICTURE_X,
        1, 1, LineEnabled);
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
void cHelpRaceOverlay::onShow(int view)
{
    cBackdropOverlay::onShow(view);
    clear();
    SelectedEntry = 0;
    NumEntries = 0;
    Entries[0].Text = LOCALE_getstr(cAppMan::TheAppMan->TextTable, kOvOptionContinue);
    Entries[0].Id = RESULTS_CONTINUE;
}
#endif

void cHelpRaceOverlay::onHide(int view)
{
}

INCLUDE_ASM("ui/overlayman", updateOverlay__16cHelpRaceOverlay);
#ifdef SKIP_ASM
void cHelpRaceOverlay::updateOverlay()
{
    cResultsOverlay::updateOverlay();
    if (cAppMan::TheAppMan->Game->AI->IsLoading == 0) {
        NumEntries = 1;
    }
}
#endif

INCLUDE_ASM("ui/overlayman", renderBack__16cHelpRaceOverlay);
#ifdef SKIP_ASM
void cHelpRaceOverlay::renderBack()
{
    float saved = cBackdropOverlay::PanelAlpha;
    cBackdropOverlay::PanelAlpha = 0.8f;
    drawBackdrop(420.0f, MENU_LAYER_PANEL);
    cBackdropOverlay::PanelAlpha = saved;
}
#endif

INCLUDE_ASM("ui/overlayman", renderFront__16cHelpRaceOverlay);
#ifdef SKIP_ASM
void cHelpRaceOverlay::renderFront()
{
    float left = 160.0f;
    getOverlayPicture(PICTURE_PANEL_CORNER); // the original looks this up and doesn't use it
    cAppMan::TheAppMan->GraphicsMan->SetDrawLayer(MENU_LAYER_HELP_TEXT);
    if (cAppMan::TheAppMan->Language == kLanguageGerman) {
        left = 115.0f;
    } else if (cAppMan::TheAppMan->Language == kLanguageFrench) {
        left = 115.0f;
    }
    gShapeRenderer.setColour(COLOUR_YELLOW);
    gShapeRenderer.Colour.A = TextAlpha;
    TitleFont->textCentred(0.91f, 320.0f, 105.0f, appText(kNextRaceHelpTitle));
    gShapeRenderer.setColour(COLOUR_WHITE);
    gShapeRenderer.Colour.A = TextAlpha;
    // The lines; the third has a gap for a button's picture.
    MenuFont->textShadowed(0.9f, left, 170.0f, appText(kNextRaceHelpLine1));
    MenuFont->textShadowed(0.9f, left, 220.0f, appText(kNextRaceHelpLine2));
    MenuFont->textShadowed(0.9f, left, 270.0f, appText(kNextRaceHelpLine3));
    float width = MenuFont->textExtent(appText(kNextRaceHelpLine3), 0, 0.9f);
    MenuFont->textShadowed(0.9f, left + width + 44.0f, 270.0f, appText(kNextRaceHelpLine4));
    MenuFont->textShadowed(0.9f, left, 320.0f, appText(kNextRaceHelpLine5));
    float lastWidth = MenuFont->textExtent(appText(kNextRaceHelpLine5), 0, 0.9f);
    // A small square before each line.
    cAppMan::TheAppMan->GraphicsMan->SetTexture(-1, 0);
    gShapeRenderer.drawRect(left - 18.0f, 175.0f, 7.0f, 7.0f);
    gShapeRenderer.drawRect(left - 18.0f, 225.0f, 7.0f, 7.0f);
    gShapeRenderer.drawRect(left - 18.0f, 275.0f, 7.0f, 7.0f);
    gShapeRenderer.drawRect(left - 18.0f, 325.0f, 7.0f, 7.0f);
    float bottom = (PanelHeight + 480.0f) * 0.5f - 40.0f;
    const unsigned short* prompt = appText(kOVContinue);
    bool enabled = true;
    drawMenu(600.0f, bottom, MENU_UP_TO_X | MENU_UP_TO_Y, 0, 0.73f, &prompt, 1, 0, PICTURE_X, 1, 1, &enabled);
    gShapeRenderer.setColour(COLOUR_WHITE);
    gShapeRenderer.Colour.A = TextAlpha;
    // The buttons that the lines are about.
    drawPicture(PICTURE_RSHIFT2, left + 8.0f + width, 262.0f, 0, 1.0f, 1.0f);
    drawPicture(PICTURE_SQUARE, left + 10.0f + lastWidth, 320.0f, 0, 1.0f, 1.0f);
}
#endif

INCLUDE_ASM("ui/overlayman", _GLOBAL_$I$D_003381E8);

INCLUDE_ASM("ui/overlayman", func_001BDA18__9c2DRenderRC5tARGB);

INCLUDE_ASM("ui/overlayman", setBackToResults__23cSelectNextEventOverlayb);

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

INCLUDE_ASM("ui/overlayman", setBackToResults__23cSelectNextVenueOverlayb);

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

INCLUDE_ASM("ui/overlayman", isPerView__17cPopFinishOverlay);

INCLUDE_ASM("ui/overlayman", getPopFinishOverlay__17cPopFinishOverlay);

INCLUDE_ASM("ui/overlayman", _$_17cPopFinishOverlay);

INCLUDE_ASM("ui/overlayman", __17cPopFinishOverlay);

INCLUDE_ASM("ui/overlayman", __tf17cPopFinishOverlay);

INCLUDE_ASM("ui/overlayman", _$_17cCountdownOverlay);

INCLUDE_ASM("ui/overlayman", __17cCountdownOverlay);

INCLUDE_ASM("ui/overlayman", __tf17cCountdownOverlay);

INCLUDE_ASM("ui/overlayman", callbackWriteFailed__17cPauseMenuOverlay);

INCLUDE_ASM("ui/overlayman", callbackWriteEnd__17cPauseMenuOverlay);

INCLUDE_ASM("ui/overlayman", callbackWriteUpdate__17cPauseMenuOverlayi);

INCLUDE_ASM("ui/overlayman", callbackWriteStart__17cPauseMenuOverlay);

INCLUDE_ASM("ui/overlayman", getTrickInfo__17cPauseMenuOverlay);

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

INCLUDE_ASM("ui/overlayman", callbackWriteFailed__19cRaceResultsOverlay);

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

INCLUDE_ASM("ui/overlayman", setRowHeight__15cResultsOverlayif);

INCLUDE_ASM("ui/overlayman", getRowHeight__C15cResultsOverlayi);

INCLUDE_ASM("ui/overlayman", _$_15cResultsOverlay);

INCLUDE_RODATA("ui/overlayman", D_00390508);

INCLUDE_ASM("ui/overlayman", __tf15cResultsOverlay);

INCLUDE_ASM("ui/overlayman", getInput__12cSaveOverlay);

INCLUDE_ASM("ui/overlayman", isManagerActive__12cSaveOverlay);

INCLUDE_ASM("ui/overlayman", setTitleText__12cSaveOverlayi);

INCLUDE_ASM("ui/overlayman", _$_12cSaveOverlay);
// Defined inline in saveoverlay.h.

INCLUDE_RODATA("ui/overlayman", D_00390530);

INCLUDE_ASM("ui/overlayman", __tf12cSaveOverlay);

INCLUDE_ASM("ui/overlayman", hasMessage__C16cBackdropOverlay);

INCLUDE_ASM("ui/overlayman", _$_16cBackdropOverlay);

INCLUDE_RODATA("ui/overlayman", D_00390548);

INCLUDE_ASM("ui/overlayman", __tf16cBackdropOverlay);

INCLUDE_ASM("ui/overlayman", wasShown__C14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", getOverlayPicture__14cScreenOverlayi);

INCLUDE_ASM("ui/overlayman", isPerView__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", onHide__14cScreenOverlayi);

INCLUDE_ASM("ui/overlayman", onShow__14cScreenOverlayi);

INCLUDE_ASM("ui/overlayman", renderFront__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", renderBack__14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", drawPicture__14cScreenOverlayiffiff);

INCLUDE_ASM("ui/overlayman", isShown__C14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", pausesGame__C14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", blocksInput__C14cScreenOverlay);

INCLUDE_ASM("ui/overlayman", setBlocking__14cScreenOverlaybb);

INCLUDE_ASM("ui/overlayman", setInputPad__14cScreenOverlayP10cPadDevice);

INCLUDE_ASM("ui/overlayman", updateIfShown__14cScreenOverlay);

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

INCLUDE_ASM("ui/overlayman", setActivePad__11cOverlayMani);

INCLUDE_ASM("ui/overlayman", getActivePad__11cOverlayMan);

INCLUDE_ASM("ui/overlayman", __tf11cOverlayMan);

INCLUDE_ASM("ui/overlayman", func_001C02B0__FPvffiff);

INCLUDE_ASM("ui/overlayman", func_001C02C8__FPvi);

INCLUDE_ASM("ui/overlayman", func_001C02E8__FPv);

INCLUDE_ASM("ui/overlayman", func_001C0328__9c2DRenderffff);

// The x of the marker of each place.
extern const float kPlaceMarkerPositions[6] = {
    20.0f, 305.0f, 0.0f, 0.0f, 0.0f, 0.0f,
};

// The picture of each medal.
extern const int kMedalPictures[3] = {
    PICTURE_MEDAL_GOLD, PICTURE_MEDAL_SILVER, PICTURE_MEDAL_BRONZE,
};

// Text ids.
extern const int kNextRaceTexts[3] = {
    kOVWCRaceQFDesc, kOVWCRaceSFDesc, kOVWCRaceFDesc,
};

// The pictures of the medals.
extern const int kNextRaceMedalPictures[3] = {
    PICTURE_MEDAL_GOLD, PICTURE_MEDAL_SILVER, PICTURE_MEDAL_BRONZE,
};

INCLUDE_RODATA("ui/overlayman", D_00390858);

// The file's variables without values. Only ui/hudoverlay.cpp uses gHUDLayouts, but it lies between two of these.
const unsigned short* gPauseOptionTexts[4];
const unsigned short* gUnlockedTextsPlural[10];
const unsigned short* gUnlockedTexts[10];
const unsigned short* gNextRaceTitles[3];
char gNameEntryCharacters[3][14];
tResultsRider gResultsRiders[4];
const unsigned short* gRaceResultsTitles[3];
const unsigned short* gHiScoreTitles[3];
tResultsAlign gResultsColumnAlign[8];
tResultsColour gResultsColumnColours[8];
tResultsColour gResultsRowColours[16];
float gResultsRowPositions[17];
float gResultsColumnPositions[9];
float gResultsHeadingY;
unsigned short gResultsText[8][16][64];
unsigned short gResultsHeadings[8][64];
unsigned short gResultsTitle[64];
tHUDTable gHUDLayouts[3];
int gStatTitleIds[4];
