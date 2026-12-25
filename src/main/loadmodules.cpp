// Descriptive file name (the real one isn't known).
#include "common.h"
#ifdef SKIP_ASM
#include "gamevecdelete.h"
#endif
#include "main/loadmodules.h"
#include "sound/bxaudio.h"
#include "ui/resultsoverlay.h"
#include "fe/fe3dwidgets.h"
#include "fe/fe3dwgroup.h"
#include "fe/fe3dsound.h"
#include "fe/fe3dtextentry.h"
#include "render/ps2graphicsman.h"
#include "realmem.h"
#include "shape.h"
#include "filesys_internal.h"
#include "filesys.h"
#include "string.h"
#include "main/gamedata.h"
#include "main/textids.h"
#include "math/eamath.h"
#include "ui/overlayman_callees.h"
#include <stdio.h>
#include "bx/bxutil.h"
#include "render/bxps2tex.h"
#include "render/picturefiles.h"
#include "render/drawlayers.h"
#ifdef SKIP_ASM
#include "ui/overlaydefaults.h"
#include "ui/overlaycolours.h"
#include "render/2drender.h"
#endif


#ifdef SKIP_ASM
// Descriptive name: the table that LOCALE_getstr takes a text from. For ids that a call gives; appText doesn't match there.
inline const void* getTexts()
{
    return cAppMan::TheAppMan->TextTable;
}

// Descriptive name: a rider's name.
inline const char* getRiderName(int rider)
{
    const tRiderRecord* entry = &gRiderRecords[rider];
    return entry->Name;
}

// Descriptive name: how many chapters of the trick book the player on a pad has completed.
inline int countChapters(int pad)
{
    return gGameData.getTrickBook(gGameData.getSlotId(pad))->countCompletePages();
}

// Descriptive name: what the player on a pad did in the race.
inline tRiderStats* getRecord(int pad)
{
    return gGameData.getResults()->getRecord(gGameData.findEntry(pad));
}

// Descriptive name: writes the subheading that names the kind of event. A macro, as an inline function doesn't match.
#define SET_MODE_TEXT(out, mode)                             \
    switch (mode) {                                          \
    case kGameModeLesson:                                    \
        copyText((out), appText(kLOAD_tricksubheading));     \
        break;                                               \
    case kGameModePracticeRace:                              \
    case kGameModeCircuitRace:                               \
        copyText((out), appText(kLOAD_racesubheading));      \
        break;                                               \
    case kGameModePracticeTimedRace:                         \
        copyText((out), appText(kLOAD_timedracesubheading)); \
        break;                                               \
    case kGameModePracticeShowoff:                           \
    case kGameModeCircuitShowoff:                            \
        copyText((out), appText(kLOAD_showoffsubheading));   \
        break;                                               \
    default:                                                 \
        copyText((out), appText(kLOAD_freeridesubheading));  \
        break;                                               \
    }

// Descriptive name: writes a player's results after a race into the texts from kText_Rider on. First is 0, or
// kNumPlayerTexts for the second player.
#define SET_RESULT_TEXTS(player, rider, record, first)                                                                \
    {                                                                                                                 \
        widenText(Texts[(first) + kText_Rider], getRiderName(rider));                                                 \
        copyText(Texts[(first) + kText_Rank], gGameData.getRankText(gGameData.getSlotId(player)));                    \
        int chapters = countChapters(player);                                                                         \
        if (chapters == kNumTrickBookPages) {                                                                         \
            formatText(Texts[(first) + kText_Chapter], appText(kTrickBookChapterCompleted));                          \
        } else {                                                                                                      \
            usprintf(Texts[(first) + kText_Chapter], "%d", chapters + 1);                                             \
        }                                                                                                             \
        usprintf(Texts[(first) + kText_Knockdowns], "%d", (record)->NumFrags);                                        \
        usprintf(Texts[(first) + kText_Wipeouts], "%d", (record)->NumWipeouts);                                       \
        usprintf(Texts[(first) + kText_Tricks], "%d", (record)->NumTricksLanded);                                     \
        usprintf(Texts[(first) + kText_UberTricks], "%d", (record)->NumUberTricks);                                   \
        formatLoadTime(EA::Math::floatToInt((record)->BiggestAirTime * 100.0f), Texts[(first) + kText_LongestAir]);   \
        formatLoadTime(EA::Math::floatToInt((record)->BiggestGrabTime * 100.0f), Texts[(first) + kText_LongestGrab]); \
        formatLoadTime(EA::Math::floatToInt((record)->BiggestRailTime * 100.0f), Texts[(first) + kText_LongestRail]); \
    }

// Descriptive name: the yellow of the screens' titles.
#define TITLE_COLOUR tARGB(1.0f, 0.953f, 0.729f, 0.106f)

// Descriptive names: where the rows of labels and values stand, and how large they are.
static const float kLabelRight = 460.0f;
static const float kValueLeft = 475.0f;
static const float kRowTextScale = 1.16f;
static const float kRowHeight = 26.0f;

// Descriptive names: a row's label, and its value, which is written out letter by letter in its step of Timeline.
#define DRAW_LABEL(y, name) MenuFont.righttext(kLabelRight, y, Texts[kText_##name##Label], kRowTextScale)
#define DRAW_VALUE(line, y, name, step)                                                                                \
    (line).drawTypedWithCursor(TEXT_LEFT, kRowTextScale, kValueLeft, y, Texts[kText_##name],                           \
                               Timeline.getCount(kTiming_##name), 0, Timeline.Step == (step))

// Descriptive name: the next pictures are drawn in their own colours.
static inline void setWhite()
{
    tARGB white;
    white.A = 1.0f;
    white.R = 1.0f;
    white.G = 1.0f;
    white.B = 1.0f;
    gShapeRenderer.setColour(white);
}

// Descriptive name: the roster's mode.
inline int getMode(const tRaceRoster* roster)
{
    return roster->Mode;
}
#endif

INCLUDE_RODATA("main/loadmodules", D_003A4B20);

INCLUDE_RODATA("main/loadmodules", D_003A4B30);

INCLUDE_ASM("main/loadmodules", formatLoadTime__FiPUs);
#ifdef SKIP_ASM
// Descriptive name: writes a time in hundredths of a second as text, as formatRaceTime (ui/overlayman) does.
void formatLoadTime(int time, unsigned short* out)
{
    if (time == kDidNotFinishTime) {
        formatText(out, appText(kOvDidNotFinish));
    } else if (time < 0) {
        formatText(out, appText(kOvNotApplicable));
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

INCLUDE_ASM("main/loadmodules", __17cFlakeSpinnerLoad);
#ifdef SKIP_ASM
cFlakeSpinnerLoad::cFlakeSpinnerLoad()
    : MenuFont(MEMF_FROMTOP), TitleFont(MEMF_FROMTOP), PictureHandle(0), LoadingPicture(0), PictureBuffer(0), PictureList(0),
      NumPictures(0),
      ArePicturesLoaded(1)
{
    FadingIn = 0;
    PictureMan = cAppMan::TheAppMan->Pictures;
    Flake.TextureId = -1;
    FadeAlpha = 1.0f;
    Flake.TexTop = 365.0f / 512.0f;
    Flake.TexBottom = 419.0f / 512.0f;
    Flake.TexLeft = 359.0f / 512.0f;
    Flake.TexRight = 407.0f / 512.0f;
    Seconds = 0.0f;
    FadeOutColour = tARGB(1.0f, 0.0f, 0.0f, 0.0f);
    FadeInColour = tARGB(1.0f, 0.0f, 0.0f, 0.0f);
}
#endif

INCLUDE_ASM("main/loadmodules", _$_17cFlakeSpinnerLoad);
#ifdef SKIP_ASM
cFlakeSpinnerLoad::~cFlakeSpinnerLoad()
{
    MenuFont.purge();
    TitleFont.purge();
    cAppMan::TheAppMan->GraphicsMan->PurgeTextures();
}
#endif

INCLUDE_ASM("main/loadmodules", load__17cFlakeSpinnerLoad);
#ifdef SKIP_ASM
void cFlakeSpinnerLoad::load()
{
    LoadHandle = ASYNCFILE_load("data/textures/hud.ssh", 0);
    LoadStage = kFlakeLoad_Flake;
    cAppMan::TheAppMan->GraphicsMan->InitTextures(MEMF_FROMTOP);
}
#endif

INCLUDE_ASM("main/loadmodules", continueLoad__17cFlakeSpinnerLoad);
#ifdef SKIP_ASM
int cFlakeSpinnerLoad::continueLoad()
{
    switch (LoadStage) {
    case kFlakeLoad_Flake: {
        if (ASYNCFILE_getstatus(LoadHandle) != kAsyncFile_Done) {
            return 0;
        }
        void* shapes;
        ASYNCFILE_release(LoadHandle, &shapes, 0);
        Flake.TextureId = cAppMan::TheAppMan->GraphicsMan->AddTexture(SHAPE_locate(shapes, "map4"), "map4", GM_TEXTYPE_DYNAMIC);
        REAL__MEM_free(shapes);
        LoadHandle = ASYNCFILE_load("data/fonts/title.sfn", 0);
        LoadStage = kFlakeLoad_TitleFont;
        break;
    }
    case kFlakeLoad_TitleFont: {
        if (ASYNCFILE_getstatus(LoadHandle) != kAsyncFile_Done) {
            return 0;
        }
        void* fontFile;
        cFont& font = TitleFont;
        ASYNCFILE_release(LoadHandle, &fontFile, 0);
        font.linkFont(reinterpret_cast<const char*>(fontFile), 0, 0);
        font.ScaleX = 1.25f;
        font.ScaleY = 1.0f;
        REAL__MEM_free(fontFile);
        LoadHandle = ASYNCFILE_load("data/fonts/menu.sfn", 0);
        LoadStage = kFlakeLoad_MenuFont;
        break;
    }
    case kFlakeLoad_MenuFont: {
        if (ASYNCFILE_getstatus(LoadHandle) != kAsyncFile_Done) {
            return 0;
        }
        void* fontFile;
        cFont& font = MenuFont;
        ASYNCFILE_release(LoadHandle, &fontFile, 0);
        font.linkFont(reinterpret_cast<const char*>(fontFile), 0, 0);
        font.ScaleX = 1.25f;
        font.ScaleY = 1.0f;
        REAL__MEM_free(fontFile);
        startLoad();
        LoadStage = kFlakeLoad_Pictures;
        break;
    }
    case kFlakeLoad_Pictures:
        if (!ArePicturesLoaded) {
            if (PictureHandle) {
                // A picture has been loading: makes a texture of it, unpacked first if it is packed.
                if (ASYNCFILE_getstatus(PictureHandle) != kAsyncFile_Done) {
                    return 0;
                }
                void* pictureFile = 0;
                int size = 0;
                bool owned = true;
                ASYNCFILE_release(PictureHandle, &pictureFile, &size);
                if (REAL__unpacksize(pictureFile)) {
                    owned = false;
                    REAL__unpack_wrapper_(pictureFile, PictureBuffer);
                    REAL__MEM_free(pictureFile);
                    pictureFile = PictureBuffer;
                }
                LoadingPicture->Texture =
                    cAppMan::TheAppMan->GraphicsMan->AddTexture(reinterpret_cast<const SHAPE*>(SHAPE_pointer(pictureFile, 0)),
                        LoadingPicture->Name, GM_TEXTYPE_DYNAMIC);
                LoadingPicture->IsLoaded = 1;
                if (owned) {
                    REAL__MEM_free(pictureFile);
                }
                LoadingPicture = 0;
                PictureHandle = 0;
            } else {
                // Starts to load the next one, or frees the buffer when all are there.
                for (int i = 0; i < static_cast<signed char>(NumPictures); i++) {
                    tLoadPicture* picture = &PictureList[i];
                    if (picture->IsLoaded != 1) {
                        PictureHandle = ASYNCFILE_load(picture->File, 0);
                        if (PictureHandle) {
                            LoadingPicture = picture;
                            break;
                        }
                    }
                }
                if (PictureHandle) {
                    return 0;
                }
                if (PictureBuffer) {
                    delete[] PictureBuffer;
                }
                PictureBuffer = 0;
                ArePicturesLoaded = 1;
                LoadStage = kFlakeLoad_Finish;
            }
        } else {
            LoadStage = kFlakeLoad_Finish;
        }
        break;
    case kFlakeLoad_Finish:
        if (finishLoad()) {
            return 1;
        }
        break;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/loadmodules", openPictures__17cFlakeSpinnerLoadP12tLoadPicturei);
#ifdef SKIP_ASM
// Descriptive name: the size of the buffer that the pictures of the archive are loaded into.
enum { kPictureBufferSize = 0x11800 };

void cFlakeSpinnerLoad::openPictures(tLoadPicture* pictures, int count)
{
    PictureArchive.open(kLoadScreenArchive, MEMF_FROMTOP);
    PictureList = pictures;
    NumPictures = count;
    if (count) {
        char* buffer = static_cast<char*>(REAL__MEM_alloc("LoadPicDataBuffer", kPictureBufferSize, 0));
        if (buffer) {
            MEM_fill(buffer, 0xDEADC0ED, kPictureBufferSize);
        }
        PictureBuffer = buffer;
        ArePicturesLoaded = 0;
    }
    PictureHandle = 0;
    LoadingPicture = 0;
}
#endif

INCLUDE_ASM("main/loadmodules", closePictures__17cFlakeSpinnerLoad);
#ifdef SKIP_ASM
void cFlakeSpinnerLoad::closePictures()
{
    if (PictureHandle) {
        void* picture = 0;
        ASYNCFILE_cancel(PictureHandle);
        ASYNCFILE_release(PictureHandle, &picture, 0);
        REAL__MEM_free(picture);
        ArePicturesLoaded = 1;
    }
    if (PictureBuffer) {
        delete[] PictureBuffer;
        PictureBuffer = 0;
    }
    PictureList = 0;
    NumPictures = 0;
    PictureArchive.close();
}
#endif

INCLUDE_ASM("main/loadmodules", onShow__17cFlakeSpinnerLoad);
#ifdef SKIP_ASM
void cFlakeSpinnerLoad::onShow()
{
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    graphics->UploadTextures();
    graphics->SetScreenClearColour(tRGB(0.0f, 0.0f, 0.0f));
    LinePositions.addRecord(1, 1, 100, TIMELINE_WAVE, 5000, 70000);
    LinePositions.addRecord(2, 1, 250, TIMELINE_WAVE, 5000, 70000);
    LinePositions.addRecord(3, 1, 400, TIMELINE_WAVE, 5000, 70000);
}
#endif

INCLUDE_ASM("main/loadmodules", loseFocus__17cFlakeSpinnerLoad);
#ifdef SKIP_ASM
int cFlakeSpinnerLoad::loseFocus()
{
    FadingIn = 1;
    if (FadeAlpha == 1.0f) {
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/loadmodules", update__17cFlakeSpinnerLoad);
#ifdef SKIP_ASM
void cFlakeSpinnerLoad::update()
{
    Seconds += 1.0f / 60.0f;
    if (FadingIn) {
        FadeAlpha += 1.0f / 30.0f;
        if (FadeAlpha > 1.0f) {
            FadeAlpha = 1.0f;
        }
    } else {
        FadeAlpha -= 1.0f / 60.0f;
        if (FadeAlpha < 0.0f) {
            FadeAlpha = 0.0f;
        }
    }
    LinePositions.update();
}
#endif

INCLUDE_ASM("main/loadmodules", drawProgressIcons__17cFlakeSpinnerLoadP15tOverlayPicturei);
#ifdef SKIP_ASM
void cFlakeSpinnerLoad::drawProgressIcons(tOverlayPicture* slots, int progress)
{
    // How far each icon is from the one before it, and its height on the screen.
    float steps[kNumProgressIcons] = {0.0f, 50.0f, 45.0f, 50.0f, 54.0f, 43.0f, 43.0f, 52.0f, 52.0f, 57.0f};
    float heights[kNumProgressIcons] = {430.0f, 422.0f, 419.0f, 415.0f, 406.0f, 410.0f, 413.0f, 418.0f, 426.0f, 430.0f};
    float scales[kNumProgressIcons] = {1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.9f, 0.8f, 0.8f, 0.9f};
    int numReached = progress > kNumProgressIcons ? kNumProgressIcons : progress;
    float x = 120.0f;
    // The first icon is left out in French. Those that the load has reached are yellow, the others faint.
    for (int i = gGameData.Options.Settings.Language == kLanguageFrench; i < kNumProgressIcons; i++) {
        x += steps[i];
        if (i >= numReached) {
            gShapeRenderer.setColour(0.38f, 1.0f, 1.0f, 1.0f);
        } else {
            gShapeRenderer.setColour(1.0f, 243.0f / 255.0f, 216.0f / 255.0f, 142.0f / 255.0f);
        }
        drawPictureScaled(&slots[kSlot_ProgressIcons + i], x, heights[i], 0, 1.0f, scales[i]);
    }
}
#endif

INCLUDE_ASM("main/loadmodules", drawPanel__17cFlakeSpinnerLoadP15tOverlayPictureiffPCUsffi);
#ifdef SKIP_ASM
void cFlakeSpinnerLoad::drawPanel(tOverlayPicture* slots, int texture, float x, float y, const unsigned short* text,
                                  float alpha, float size, int layer)
{
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    cFont& font = TitleFont;
    // The shadow, three pixels down and to the right.
    gShapeRenderer.setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
    gShapeRenderer.Colour.A *= alpha;
    graphics->SetDrawLayer(layer);
    graphics->SetTexture(texture, 0);
    gShapeRenderer.drawRect(x + 3.0f, y + 3.0f, 254.0f, 79.0f);
    // The picture.
    gShapeRenderer.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    gShapeRenderer.Colour.A *= alpha;
    graphics->SetDrawLayer(layer + 1);
    gShapeRenderer.drawRect(x, y, 254.0f, 79.0f);
    // The text at its lower right, in a size of its own.
    graphics->SetDrawLayer(layer + 3);
    gShapeRenderer.setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
    gShapeRenderer.Colour.A *= alpha;
    float scaleX = font.ScaleX;
    float scaleY = font.ScaleY;
    font.ScaleX = 1.27f;
    font.ScaleY = 1.34f;
    if (text) {
        font.righttext(x + 240.0f, y + 52.0f + 5.0f, text, 0.6f);
    }
    font.ScaleX = scaleX;
    font.ScaleY = scaleY;
}
#endif

INCLUDE_ASM("main/loadmodules", drawBorder__17cFlakeSpinnerLoadP15tOverlayPicture);
#ifdef SKIP_ASM
void cFlakeSpinnerLoad::drawBorder(tOverlayPicture* slots)
{
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    setWhite();
    graphics->SetDrawLayer(LOAD_LAYER_BORDER);
    float height = slots[kSlot_Border].Height;
    // Six tiles along the bottom of the screen, and six upside down along the top.
    drawPictureTiled(&slots[kSlot_Border], 0.0f, 480.0f - height - 80.0f + 18.0f, 700.0f, height + height, 0, 6.0f, 1.0f);
    drawPictureTiled(&slots[kSlot_Border], -57.0f, -76.0f, 700.0f, height + height, PICTURE_UPSIDE_DOWN, 6.0f, 1.0f);
}
#endif

INCLUDE_ASM("main/loadmodules", render__17cFlakeSpinnerLoad);
#ifdef SKIP_ASM
void cFlakeSpinnerLoad::render()
{
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    if (graphics->IsRenderReady()) {
        graphics->PushDrawState();
        graphics->PushViewport();
        graphics->PushView();
        graphics->SetViewportWindow(0.0f, 0.0f, graphics->GetScreenWidth(), graphics->GetScreenHeight());
        graphics->SetBlendMode(GM_BLEND_ALPHA);
        graphics->SetDepthMask(1);
        graphics->SetViewportOrthographic(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1000.0f);
        graphics->IdentityView();
        graphics->SetDrawLayer(LOAD_LAYER_BACKDROP);
        static_cast<cPS2GraphicsMan*>(cAppMan::TheAppMan->GraphicsMan)->SetLastPictureWeight(0.0f);
        renderPictures();
        renderTexts();
        graphics->SetDrawLayer(LOAD_LAYER_LOADING_TEXT);
        gShapeRenderer.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        if (LoadStage == kFlakeLoad_Finish) {
            MenuFont.textShadowed(1.0f, 28.0f, 430.0f, appText(kOVLoading));
        }
        if (FadeAlpha > 0.0f) {
            graphics->SetDrawLayer(DRAW_LAYER_TOP);
            graphics->SetTexture(-1, 0);
            const tARGB& colour = FadingIn ? FadeInColour : FadeOutColour;
            gShapeRenderer.setColour(FadeAlpha, colour.R, colour.G, colour.B);
            gShapeRenderer.drawRect(0.0f, 0.0f, 640.0f, 480.0f);
        }
        graphics->PopView();
        graphics->PopViewport();
        graphics->PopDrawState();
        graphics->DrawFrame();
    }
}
#endif

INCLUDE_ASM("main/loadmodules", drawFlake__17cFlakeSpinnerLoadff);
#ifdef SKIP_ASM
void cFlakeSpinnerLoad::drawFlake(float x, float angle)
{
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    // The flake turns about its upright axis, so that its width changes with the angle.
    float width = fCos(angle) * 45.0f;
    x -= 30.0f;
    x -= width * 0.5f;
    graphics->SetDrawLayer(LOAD_LAYER_FLAKE);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    drawPictureSized(&Flake, x, 420.5f, width, 45.0f, 0);
}
#endif

INCLUDE_ASM("main/loadmodules", drawBackdrop__17cFlakeSpinnerLoadP15tOverlayPicture);
#ifdef SKIP_ASM
void cFlakeSpinnerLoad::drawBackdrop(tOverlayPicture* slots)
{
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    float width = slots[kSlot_BackdropStep].Width;
    float height = slots[kSlot_BackdropStep].Height;
    float right = 640.0f - width;
    // A yellow screen.
    graphics->SetTexture(-1, 0);
    graphics->SetDrawLayer(LOAD_LAYER_BACKDROP);
    gShapeRenderer.setColour(tARGB(1.0f, 1.519f, 1.162f, 0.169f));
    gShapeRenderer.drawRect(0.0f, 0.0f, 640.0f, 480.0f);
    // The black strip along the top, whose lower edge has steps at 120, at 520 and at the right. Then its shadow, eight pixels
    // down and to the right.
    graphics->SetDrawLayer(LOAD_LAYER_STRIP);
    gShapeRenderer.setColour(1.0f, 0.0f, 0.0f, 0.0f);
    float x = 0.0f;
    float y = 0.0f;
    for (int i = 0; i < 2; i++) {
        graphics->SetTexture(-1, 0);
        gShapeRenderer.drawRect(x, y, 640.0f, 80.0f - height);
        gShapeRenderer.drawRect(x, y + 80.0f - height, 120.0f, height);
        drawPictureScaled(&slots[kSlot_BackdropStep], x + 120.0f, y + 80.0f - height, PICTURE_UPSIDE_DOWN, 1.0f, 1.0f);
        graphics->SetTexture(-1, 0);
        gShapeRenderer.drawRect(x + 120.0f + width, y + 80.0f - height, 400.0f - width, height);
        drawPictureScaled(&slots[kSlot_BackdropStep], x + 520.0f, y + 80.0f - height, PICTURE_UPSIDE_DOWN, 1.0f, 1.0f);
        graphics->SetTexture(-1, 0);
        gShapeRenderer.drawRect(x + 520.0f + width, y + 80.0f - height, right - 520.0f - width, height);
        drawPictureScaled(&slots[kSlot_BackdropLast], x + right, y + 80.0f - height, PICTURE_UPSIDE_DOWN, 1.0f, 1.0f);
        x += 8.0f;
        y += 8.0f;
        gShapeRenderer.setColour(0.4f, 0.0f, 0.0f, 0.0f);
    }
    // The strip along the bottom in the same way, with its steps at the upper edge and the shadow above it.
    x = 0.0f;
    y = 0.0f;
    gShapeRenderer.setColour(1.0f, 0.0f, 0.0f, 0.0f);
    for (int i = 0; i < 2; i++) {
        graphics->SetTexture(-1, 0);
        gShapeRenderer.drawRect(x, y + 400.0f, 120.0f, height);
        drawPictureScaled(&slots[kSlot_BackdropStep], x + 120.0f, y + 400.0f, 0, 1.0f, 1.0f);
        graphics->SetTexture(-1, 0);
        gShapeRenderer.drawRect(x + 120.0f + width, y + 400.0f, 400.0f - width, height);
        drawPictureScaled(&slots[kSlot_BackdropStep], x + 520.0f, y + 400.0f, 0, 1.0f, 1.0f);
        graphics->SetTexture(-1, 0);
        gShapeRenderer.drawRect(x + 520.0f + width, y + 400.0f, right - 520.0f - width, height);
        drawPictureScaled(&slots[kSlot_BackdropLast], x + right, y + 400.0f, 0, 1.0f, 1.0f);
        graphics->SetTexture(-1, 0);
        gShapeRenderer.drawRect(x, y + 400.0f + height, 640.0f, 80.0f - height);
        x += 8.0f;
        y -= 8.0f;
        gShapeRenderer.setColour(0.4f, 0.0f, 0.0f, 0.0f);
    }
    // Three faint lines that move up and down.
    gShapeRenderer.setColour(0.3f, 1.0f, 1.0f, 1.0f);
    graphics->SetTexture(-1, 0);
    graphics->SetDrawLayer(LOAD_LAYER_LINES);
    for (int i = 1; i < 4; i++) {
        gShapeRenderer.drawRect(0.0f, LinePositions.getValue(i), 640.0f, 1.0f);
    }
}
#endif

INCLUDE_ASM("main/loadmodules", getLoadTrack__17cFlakeSpinnerLoad);
#ifdef SKIP_ASM
int cFlakeSpinnerLoad::getLoadTrack()
{
    int track = gGameData.Roster.Course;
    if (gGameData.HasNextEvent == 1) {
        track = gGameData.NextCourse;
    }
    return track;
}
#endif

INCLUDE_ASM("main/loadmodules", __10cFirstLoad);
#ifdef SKIP_ASM
cFirstLoad::cFirstLoad()
{
    FadeOutColour = tARGB(1.0f, 0.0f, 0.0f, 0.0f);
    FadeInColour = tARGB(1.0f, 0.0f, 0.0f, 0.0f);
    SplashTexture = -1;
}
#endif

INCLUDE_ASM("main/loadmodules", _$_10cFirstLoad);
#ifdef SKIP_ASM
cFirstLoad::~cFirstLoad() {}
#endif

INCLUDE_RODATA("main/loadmodules", D_003A4C30);

INCLUDE_RODATA("main/loadmodules", D_003A4C58);

INCLUDE_RODATA("main/loadmodules", D_003A4C80);

INCLUDE_ASM("main/loadmodules", startLoad__10cFirstLoad);
#ifdef SKIP_ASM
void cFirstLoad::startLoad()
{
    LoadHandle = ASYNCFILE_load("data/textures/splash.ssh", 0);
}
#endif

INCLUDE_ASM("main/loadmodules", finishLoad__10cFirstLoad);
#ifdef SKIP_ASM
int cFirstLoad::finishLoad()
{
    if (ASYNCFILE_getstatus(LoadHandle) == kAsyncFile_Done) {
        void* shapes;
        ASYNCFILE_release(LoadHandle, &shapes, 0);
        SplashTexture =
            cAppMan::TheAppMan->GraphicsMan->AddTexture(static_cast<SHAPE*>(SHAPE_pointer(shapes, 0)), "spla",
                GM_TEXTYPE_DYNAMIC);
        REAL__MEM_free(shapes);
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/loadmodules", renderPictures__10cFirstLoad);
#ifdef SKIP_ASM
void cFirstLoad::renderPictures()
{
    if (SplashTexture >= 0) {
        cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
        graphics->SetTexture(SplashTexture, 0);
        setWhite();
        graphics->SetTextureClamp(GM_CLAMP_EDGE, 0);
        gShapeRenderer.drawRect(0.0f, 0.0f, 640.0f, 480.0f);
        graphics->SetTextureClamp(GM_CLAMP_REPEAT, 0);
    }
}
#endif

void cFirstLoad::renderTexts()
{
}

INCLUDE_ASM("main/loadmodules", __12c1PTrackLoad);
#ifdef SKIP_ASM
c1PTrackLoad::c1PTrackLoad()
{
    FadeOutColour = tARGB(1.0f, 0.0f, 0.0f, 0.0f);
    FadeInColour = tARGB(1.0f, 0.0f, 0.0f, 0.0f);
    for (int i = 0; i < kNumSpinnerSlots; i++) {
        Slots[i].TextureId = -1;
    }
    setupTexts();
}
#endif

INCLUDE_ASM("main/loadmodules", _$_12c1PTrackLoad);
#ifdef SKIP_ASM
c1PTrackLoad::~c1PTrackLoad()
{
    gpBXAudio->UnloadLoadingScreenBank();
}
#endif

INCLUDE_ASM("main/loadmodules", getModePictureName__FiPc);
#ifdef SKIP_ASM
// Writes the file name of the picture of a game mode.
void getModePictureName(int mode, char* file)
{
    switch (mode) {
    case kGameModePracticeRace:
    case kGameModeCircuitRace:
        sprintf(file, "ldmoderace%s", ".ssh");
        break;
    case kGameModePracticeShowoff:
    case kGameModeCircuitShowoff:
        sprintf(file, "ldmodeshowoff%s", ".ssh");
        break;
    case kGameModePracticeTimedRace:
        sprintf(file, "ldmodetimec%s", ".ssh");
        break;
    case kGameModePracticeFreeride:
        sprintf(file, "ldmodefreeride%s", ".ssh");
        break;
    }
}
#endif

INCLUDE_RODATA("main/loadmodules", D_003A4CE0);

INCLUDE_RODATA("main/loadmodules", D_003A4CE8);

INCLUDE_RODATA("main/loadmodules", D_003A4CF8);

INCLUDE_RODATA("main/loadmodules", D_003A4D08);

INCLUDE_RODATA("main/loadmodules", jtbl_003A4D20);

INCLUDE_ASM("main/loadmodules", getTrackPictureName__FiPc);
#ifdef SKIP_ASM
// Writes the file name of the picture of a track.
void getTrackPictureName(int track, char* file)
{
    switch (track) {
    case kVenueGaribaldi:
        sprintf(file, "ldtrackgari%s", ".ssh");
        break;
    case kVenueSnowdream:
        sprintf(file, "ldtracksnow%s", ".ssh");
        break;
    case kVenueElysiumAlps:
        sprintf(file, "ldtrackelys%s", ".ssh");
        break;
    case kVenueMesablanca:
        sprintf(file, "ldtrackmesa%s", ".ssh");
        break;
    case kVenueMerquryCity:
        sprintf(file, "ldtrackmerq%s", ".ssh");
        break;
    case kVenueAlohaIceJam:
        sprintf(file, "ldtrackaloh%s", ".ssh");
        break;
    case kVenuePipedream:
        sprintf(file, "ldtrackpipe%s", ".ssh");
        break;
    case kVenueUntracked:
        sprintf(file, "ldtrackuntr%s", ".ssh");
        break;
    case kVenueTokyoMegaplex:
        sprintf(file, "ldtracktoky%s", ".ssh");
        break;
    case kVenueAlaska:
        sprintf(file, "ldtrackalas%s", ".ssh");
        break;
    }
}
#endif

INCLUDE_ASM("main/loadmodules", getRiderPictureName__FiPc);
#ifdef SKIP_ASM
// Writes the file name of the picture of a rider.
void getRiderPictureName(int rider, char* file)
{
    switch (rider) {
    case RIDER_EDDIE:
        sprintf(file, "ldridereddie%s", ".ssh");
        break;
    case RIDER_KAORI:
        sprintf(file, "ldriderkaori%s", ".ssh");
        break;
    case RIDER_LUTHER:
        sprintf(file, "ldriderluther%s", ".ssh");
        break;
    case RIDER_MAC:
        sprintf(file, "ldridermac%s", ".ssh");
        break;
    case RIDER_MOBY:
        sprintf(file, "ldridermoby%s", ".ssh");
        break;
    case RIDER_ZOE:
        sprintf(file, "ldriderzoe%s", ".ssh");
        break;
    case RIDER_JP:
        sprintf(file, "ldriderjp%s", ".ssh");
        break;
    case RIDER_ELISE:
        sprintf(file, "ldriderelise%s", ".ssh");
        break;
    case RIDER_PSYMON:
        sprintf(file, "ldriderpsymon%s", ".ssh");
        break;
    case RIDER_SEEIAH:
        sprintf(file, "ldriderseeiah%s", ".ssh");
        break;
    case RIDER_BRODI:
        sprintf(file, "ldriderbrodi%s", ".ssh");
        break;
    case RIDER_MARISOL:
        sprintf(file, "ldridermarisol%s", ".ssh");
        break;
    }
}
#endif

INCLUDE_ASM("main/loadmodules", startLoad__12c1PTrackLoad);
#ifdef SKIP_ASM
void c1PTrackLoad::startLoad()
{
    gpBXAudio->LoadLoadingScreenBank();
    PictureMan->placeLoadingPictures();
    PictureMan->loadLoadingPictures(kPictureFile_Loading, 1);
    HasTextures = false;
    for (int i = 0; i < 3; i++) {
        tLoadPicture* picture = &Pictures[i];
        picture->init();
        switch (i) {
        case 0:
            if (gGameData.HasNextEvent == 1) {
                getModePictureName(gGameData.NextMode, picture->File);
            } else {
                getModePictureName(getMode(&gGameData.Roster), picture->File);
            }
            strcpy(picture->Name, "ldmo");
            break;
        case 1:
            getTrackPictureName(getLoadTrack(), picture->File);
            strcpy(picture->Name, "ldtr");
            break;
        case 2:
            getRiderPictureName(gGameData.getRiderId(gGameData.getSlotId(0)), picture->File);
            strcpy(picture->Name, "ldri");
            break;
        }
    }
    openPictures(Pictures, 3);
}
#endif

#ifdef SKIP_ASM
// Descriptive name: one picture: its texture, its edges there in 512ths, and its size.
#define SET_SLOT(index, texture, top, bottom, left, right, width, height) \
    screen->Slots[index].TextureId = textures->TextureIds[texture]; \
    screen->Slots[index].TexTop = top / 512.0f; \
    screen->Slots[index].TexBottom = bottom / 512.0f; \
    screen->Slots[index].TexLeft = left / 512.0f; \
    screen->Slots[index].TexRight = right / 512.0f; \
    screen->Slots[index].Width = width; \
    screen->Slots[index].Height = height

// Descriptive name: sets the 28 pictures that the loading screens draw from. That it is a template is inferred: each screen
// class has its own Slots, and with these as an argument it doesn't match.
template <class tScreen>
static inline void setSpinnerSlots(tScreen* screen, const cPictureMan* textures)
{
    SET_SLOT(kSlot_Circuit, 0, 1.0f, 227.0f, 1.0f, 355.0f, 178.0f, 114.0f);
    SET_SLOT(kSlot_Map, 0, 387.0f, 511.0f, 133.0f, 449.0f, 159.0f, 63.0f);
    SET_SLOT(kSlot_MapMarker, 0, 11.0f, 71.0f, 441.0f, 505.0f, 33.0f, 31.0f);
    SET_SLOT(kSlot_Border, 0, 299.0f, 511.0f, 1.0f, 129.0f, 65.0f, 107.0f);
    SET_SLOT(4, 0, 309.0f, 347.0f, 245.0f, 281.0f, 19.0f, 20.0f);
    SET_SLOT(5, 0, 307.0f, 355.0f, 155.0f, 199.0f, 23.0f, 25.0f);
    // The ten icons of the progress, from kSlot_ProgressIcons on.
    SET_SLOT(6, 1, 323.0f, 375.0f, 13.0f, 89.0f, 39.0f, 27.0f);
    SET_SLOT(7, 1, 317.0f, 371.0f, 113.0f, 173.0f, 31.0f, 28.0f);
    SET_SLOT(8, 1, 323.0f, 377.0f, 197.0f, 277.0f, 41.0f, 28.0f);
    SET_SLOT(9, 1, 325.0f, 373.0f, 309.0f, 395.0f, 44.0f, 25.0f);
    SET_SLOT(10, 1, 307.0f, 395.0f, 419.0f, 483.0f, 33.0f, 45.0f);
    SET_SLOT(11, 1, 385.0f, 461.0f, 23.0f, 73.0f, 26.0f, 39.0f);
    SET_SLOT(12, 1, 389.0f, 483.0f, 109.0f, 185.0f, 39.0f, 48.0f);
    SET_SLOT(13, 1, 391.0f, 489.0f, 213.0f, 291.0f, 40.0f, 50.0f);
    SET_SLOT(14, 1, 407.0f, 503.0f, 305.0f, 397.0f, 47.0f, 49.0f);
    SET_SLOT(15, 1, 411.0f, 497.0f, 419.0f, 485.0f, 34.0f, 44.0f);
    SET_SLOT(kSlot_FrontEnd, 1, 5.0f, 311.0f, 3.0f, 513.0f, 256.0f, 154.0f);
    SET_SLOT(kSlot_BarFilled, 0, 305.0f, 325.0f, 479.0f, 495.0f, 9.0f, 11.0f);
    SET_SLOT(kSlot_BarEmpty, 0, 305.0f, 325.0f, 497.0f, 497.0f, 1.0f, 11.0f);
    SET_SLOT(kSlot_BarEnd, 0, 305.0f, 325.0f, 499.0f, 511.0f, 7.0f, 11.0f);
    SET_SLOT(kSlot_Tutorial, 2, 1.0f, 371.0f, 1.0f, 511.0f, 256.0f, 186.0f);
    SET_SLOT(kSlot_StickUpDown, 0, 273.0f, 367.0f, 295.0f, 369.0f, 38.0f, 48.0f);
    SET_SLOT(kSlot_StickLeftRight, 0, 285.0f, 359.0f, 371.0f, 465.0f, 48.0f, 38.0f);
    SET_SLOT(kSlot_BackdropLast, 0, 229.0f, 275.0f, 451.0f, 497.0f, 24.0f, 24.0f);
    SET_SLOT(kSlot_BackdropStep, 0, 229.0f, 275.0f, 397.0f, 443.0f, 24.0f, 24.0f);
    SET_SLOT(kSlot_MirroredBarFilled, 0, 305.0f, 325.0f, 495.0f, 479.0f, 9.0f, 11.0f);
    SET_SLOT(kSlot_MirroredBarEmpty, 0, 305.0f, 325.0f, 497.0f, 497.0f, 1.0f, 11.0f);
    SET_SLOT(kSlot_MirroredBarEnd, 0, 305.0f, 325.0f, 511.0f, 499.0f, 7.0f, 11.0f);
}
#endif

INCLUDE_ASM("main/loadmodules", finishLoad__12c1PTrackLoad);
#ifdef SKIP_ASM
int c1PTrackLoad::finishLoad()
{
    if (gpBXAudio->IsLoadingScreenBankLoaded() && finishPictureLoad(PictureMan)) {
        HasTextures = true;
        setSpinnerSlots(this, PictureMan);
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/loadmodules", setupTexts__12c1PTrackLoad);
#ifdef SKIP_ASM
void c1PTrackLoad::setupTexts()
{
    int mode = gGameData.Roster.Mode;
    if (gGameData.HasNextEvent == 1) {
        mode = gGameData.NextMode;
    }
    switch (mode) {
    case kGameModePracticeFreeride:
    case kGameModeLesson:
        copyText(Texts[kText_Title], appText(kLOAD_practice));
        break;
    case kGameModePracticeRace:
    case kGameModePracticeShowoff:
    case kGameModePracticeTimedRace:
        copyText(Texts[kText_Title], appText(kLOAD_singleevent));
        break;
    case kGameModeDemo:
    case kGameModeTest:
        return;
    default:
        copyText(Texts[kText_Title], appText(kLOAD_worldcircuit));
        break;
    }
    SET_MODE_TEXT(Texts[kText_Mode], mode);
    copyText(Texts[kText_Track], LOCALE_getstr(getTexts(), gGameData.getTrackNameId(getLoadTrack())));
    int rider = gGameData.getRiderId(gGameData.getSlotId(0));
    copyText(Texts[kText_DifficultyLabel], appText(kLOAD_difficulty));
    copyText(Texts[kText_LocationLabel], appText(kLOAD_location));
    copyText(Texts[kText_VerticalDropLabel], appText(kLOAD_verticaldrop));
    copyText(Texts[kText_LengthLabel], appText(kLOAD_length));
    copyText(Texts[kText_RiderLabel], appText(kLOAD_rider));
    copyText(Texts[kText_RankLabel], appText(kLOAD_ranking));
    copyText(Texts[kText_ChapterLabel], appText(kLOAD_trickchapter));
    copyText(Texts[kText_MedalLabel], appText(kLOAD_currentmedal));
    copyText(Texts[kText_Difficulty], gGameData.getDifficultyText(getLoadTrack()));
    copyText(Texts[kText_Location], gGameData.getLocationText(getLoadTrack()));
    copyText(Texts[kText_VerticalDrop], gGameData.getVerticalDropText(getLoadTrack()));
    copyText(Texts[kText_Length], gGameData.getLengthText(getLoadTrack()));
    widenText(Texts[kText_Rider], getRiderName(rider));
    copyText(Texts[kText_Rank], gGameData.getRankText(gGameData.getSlotId(0)));
    int chapters = countChapters(0);
    if (chapters == kNumTrickBookPages) {
        formatText(Texts[kText_Chapter], appText(kTrickBookChapterCompleted));
    } else {
        usprintf(Texts[kText_Chapter], "%d", chapters + 1);
    }
    switch (gGameData.getMedal(mode, getLoadTrack())) {
    case kMedalGold:
        copyText(Texts[kText_Medal], appText(kMEDAL_gold_camelcaps));
        break;
    case kMedalSilver:
        copyText(Texts[kText_Medal], appText(kMEDAL_silver_camelcaps));
        break;
    case kMedalBronze:
        copyText(Texts[kText_Medal], appText(kMEDAL_bronze_camelcaps));
        break;
    default:
        copyText(Texts[kText_Medal], appText(kMEDAL_none_camelcaps));
        break;
    }
    Timeline.addRecord(kTiming_Title, 1, 2, TIMELINE_UP, 0, textLength(Texts[kText_Title]));
    Timeline.addRecord(kTiming_CircuitPicture, 1, 70, TIMELINE_LINE, 0, 1000);
    Timeline.addRecord(19, 1, 1, TIMELINE_UP, 0, 130); // nothing reads it
    Timeline.addRecord(kTiming_ModePanel, 1, 70, TIMELINE_LINE, 0, 1000);
    Timeline.addRecord(kTiming_Medal, 1, 2, TIMELINE_UP, 0, textLength(Texts[kText_Medal]) + 60);
    Timeline.addRecord(kTiming_Track, 2, 2, TIMELINE_UP, 0, textLength(Texts[kText_Track]));
    Timeline.addRecord(kTiming_Map, 2, 60, TIMELINE_LINE, 0, 1000);
    Timeline.addRecord(kTiming_MapMarker, 3, 50, TIMELINE_WAVE, 400, 1000);
    Timeline.addRecord(kTiming_TrackPanel, 3, 70, TIMELINE_LINE, 0, 1000);
    Timeline.addRecord(kTiming_Difficulty, 3, 2, TIMELINE_UP, 0, textLength(Texts[kText_Difficulty]) + 20);
    Timeline.addRecord(kTiming_Location, 4, 2, TIMELINE_UP, 0, textLength(Texts[kText_Location]) + 20);
    Timeline.addRecord(kTiming_VerticalDrop, 5, 2, TIMELINE_UP, 0, textLength(Texts[kText_VerticalDrop]) + 20);
    Timeline.addRecord(kTiming_Length, 6, 2, TIMELINE_UP, 0, textLength(Texts[kText_Length]) + 20);
    Timeline.addRecord(kTiming_RiderPanel, 7, 50, TIMELINE_LINE, 0, 1000);
    Timeline.addRecord(kTiming_Rider, 7, 2, TIMELINE_UP, 0, textLength(Texts[kText_Rider]) + 20);
    Timeline.addRecord(kTiming_Rank, 8, 2, TIMELINE_UP, 0, textLength(Texts[kText_Rank]) + 20);
    Timeline.addRecord(kTiming_Chapter, 9, 2, TIMELINE_UP, 0, textLength(Texts[kText_Chapter]) + 20);
}
#endif

INCLUDE_ASM("main/loadmodules", onShow__12c1PTrackLoad);
#ifdef SKIP_ASM
void c1PTrackLoad::onShow()
{
    gpBXAudio->StartLoadingSound(1);
    cFlakeSpinnerLoad::onShow();
}
#endif

INCLUDE_ASM("main/loadmodules", loseFocus__12c1PTrackLoad);
#ifdef SKIP_ASM
int c1PTrackLoad::loseFocus()
{
    if (cFlakeSpinnerLoad::loseFocus()) {
        return 1;
    }
    closePictures();
    return 0;
}
#endif

INCLUDE_ASM("main/loadmodules", update__12c1PTrackLoad);
#ifdef SKIP_ASM
void c1PTrackLoad::update()
{
    cFlakeSpinnerLoad::update();
    Timeline.update();
    if (cAppMan::TheAppMan->LoadStep >= kSoundStopStep) {
        gpBXAudio->StopLoadingSound(1);
    }
}
#endif

INCLUDE_ASM("main/loadmodules", renderPictures__12c1PTrackLoad);
#ifdef SKIP_ASM
void c1PTrackLoad::renderPictures()
{
    int mode = gGameData.Roster.Mode;
    if (gGameData.HasNextEvent == 1) {
        mode = gGameData.NextMode;
    }
    float scale = 80.0f / Slots[kSlot_Map].Height;
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    if (HasTextures) {
        drawBackdrop(Slots);
        drawBorder(Slots);
        // The pictures of the kind of event, of the course and of the rider.
        for (int i = 0; i < 3; i++) {
            tLoadPicture* picture = &Pictures[i];
            if (picture->IsLoaded == 1) {
                switch (i) {
                case 0:
                    drawPanel(Slots, picture->Texture, 23.0f, 100.0f, Texts[kText_Mode],
                              Timeline.getValue(kTiming_ModePanel), 208.0f, LOAD_LAYER_PANEL);
                    break;
                case 1:
                    drawPanel(Slots, picture->Texture, 23.0f, 199.0f, 0, Timeline.getValue(kTiming_TrackPanel), 162.0f,
                              LOAD_LAYER_PANEL);
                    break;
                case 2:
                    drawPanel(Slots, picture->Texture, 23.0f, 300.0f, 0, Timeline.getValue(kTiming_RiderPanel), 192.0f,
                              LOAD_LAYER_PANEL);
                    break;
                }
            }
        }
        // The map with the mark where the course is. Untracked isn't on it.
        graphics->SetDrawLayer(LOAD_LAYER_MAP);
        gShapeRenderer.setColour(1.0f, 0.45f, 0.45f, 0.45f);
        gShapeRenderer.Colour.A *= Timeline.getValue(kTiming_Map);
        drawPictureScaled(&Slots[kSlot_Map], 320.0f, 0.0f, 0, 1.8f, scale);
        float width = Slots[kSlot_Map].Width * 1.8f;
        float height = Slots[kSlot_Map].Height * scale;
        graphics->SetDrawLayer(LOAD_LAYER_MAP_MARKER);
        gShapeRenderer.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        float size = Timeline.getValue(kTiming_MapMarker);
        if (getLoadTrack() != kVenueUntracked) {
            drawPictureScaled(&Slots[kSlot_MapMarker], width * gGameData.getMapX(getLoadTrack()) + 320.0f,
                          height * gGameData.getMapY(getLoadTrack()) + 0.0f, PICTURE_CENTRED, size, size);
        }
        graphics->SetDrawLayer(LOAD_LAYER_CIRCUIT);
        gShapeRenderer.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        gShapeRenderer.Colour.A *= Timeline.getValue(kTiming_CircuitPicture);
        if (mode == kGameModeCircuitRace || mode == kGameModeCircuitShowoff) {
            drawPictureScaled(&Slots[kSlot_Circuit], 10.0f, 0.0f, 0, 0.9f, 0.9f);
        }
        drawProgressIcons(Slots, cAppMan::TheAppMan->LoadStep);
    }
}
#endif

INCLUDE_ASM("main/loadmodules", renderTexts__12c1PTrackLoad);
#ifdef SKIP_ASM
void c1PTrackLoad::renderTexts()
{
    int mode = gGameData.Roster.Mode;
    if (gGameData.HasNextEvent == 1) {
        mode = gGameData.NextMode;
    }
    cAppMan::TheAppMan->GraphicsMan->SetDrawLayer(LOAD_LAYER_TRACK_TEXT);
    cTextPrinter title;
    cCursorTextPrinter line;
    title.setFont(&TitleFont);
    title.setSound(1);
    line.setFont(&MenuFont);
    line.setSound(1);
    if (mode == kGameModeCircuitRace || mode == kGameModeCircuitShowoff) {
        gShapeRenderer.setColour(TITLE_COLOUR);
        TitleFont.textShadowed(1.1f, 15.0f, 25.0f, appText(kLOAD_world));
        TitleFont.textShadowed(1.1f, 46.0f, 54.0f, appText(kLOAD_circuit));
    } else {
        gShapeRenderer.setColour(TITLE_COLOUR);
        title.drawTyped(TEXT_LEFT, 1.2f, 30.0f, 30.0f, Texts[kText_Title], Timeline.getCount(kTiming_Title), 0, 1);
    }
    gShapeRenderer.setColour(tARGB(1.0f, 0.537f, 0.773f, 0.827f));
    title.drawTyped(TEXT_LEFT, 0.8f, 395.0f, 30.0f, Texts[kText_Track], Timeline.getCount(kTiming_Track), 0, 1);
    gShapeRenderer.setColour(1.0f, 0.0f, 0.0f, 0.0f);
    // The labels. The medal only counts in the world circuit.
    float y = 186.0f;
    DRAW_LABEL(y, Difficulty);
    y += kRowHeight;
    DRAW_LABEL(y, Location);
    y += kRowHeight;
    DRAW_LABEL(y, VerticalDrop);
    y += kRowHeight;
    DRAW_LABEL(y, Length);
    y += 39.0f;
    DRAW_LABEL(y, Rider);
    y += kRowHeight;
    DRAW_LABEL(y, Rank);
    y += kRowHeight;
    DRAW_LABEL(y, Chapter);
    if (mode == kGameModeCircuitRace || mode == kGameModeCircuitShowoff) {
        DRAW_LABEL(131.0f, Medal);
        DRAW_VALUE(line, 131.0f, Medal, 1);
    }
    // The values beside them, one after the other.
    y = 186.0f;
    DRAW_VALUE(line, y, Difficulty, 3);
    y += kRowHeight;
    DRAW_VALUE(line, y, Location, 4);
    y += kRowHeight;
    DRAW_VALUE(line, y, VerticalDrop, 5);
    y += kRowHeight;
    DRAW_VALUE(line, y, Length, 6);
    y += 39.0f;
    DRAW_VALUE(line, y, Rider, 7);
    y += kRowHeight;
    DRAW_VALUE(line, y, Rank, 8);
    y += kRowHeight;
    DRAW_VALUE(line, y, Chapter, 9);
}
#endif

INCLUDE_ASM("main/loadmodules", __12c2PTrackLoad);
#ifdef SKIP_ASM
// Descriptive names: where finishLoad copies the pictures of the stat bars to, for cFE3DProgressBar.
enum {
    kPicture_MirroredBarEnd = 0xC2, // for the first player's bars, which grow to the left
    kPicture_MirroredBarEmpty = 0xC3,
    kPicture_MirroredBarFilled = 0xC4,
    kPicture_BarEnd = 0xC5, // for the second player's
    kPicture_BarEmpty = 0xC6,
    kPicture_BarFilled = 0xC7
};

c2PTrackLoad::c2PTrackLoad()
{
    FadeOutColour = tARGB(1.0f, 0.0f, 0.0f, 0.0f);
    FadeInColour = tARGB(1.0f, 0.0f, 0.0f, 0.0f);
    for (int i = 0; i < kNumSpinnerSlots; i++) {
        Slots[i].TextureId = -1;
    }
    setupTexts();
}
#endif

INCLUDE_ASM("main/loadmodules", _$_12c2PTrackLoad);
#ifdef SKIP_ASM
c2PTrackLoad::~c2PTrackLoad()
{
    gpBXAudio->UnloadLoadingScreenBank();
}
#endif

INCLUDE_ASM("main/loadmodules", startLoad__12c2PTrackLoad);
#ifdef SKIP_ASM
void c2PTrackLoad::startLoad()
{
    gpBXAudio->LoadLoadingScreenBank();
    PictureMan->placeLoadingPictures();
    PictureMan->loadLoadingPictures(kPictureFile_Loading, 1);
    HasTextures = false;
    for (int i = 0; i < 2; i++) {
        tLoadPicture* picture = &Pictures[i];
        picture->init();
        switch (i) {
        case 0:
            getRiderPictureName(gGameData.getRiderId(gGameData.getSlotId(0)), picture->File);
            strcpy(picture->Name, "ldr1");
            break;
        case 1:
            getRiderPictureName(gGameData.getRiderId(gGameData.getSlotId(1)), picture->File);
            strcpy(picture->Name, "ldr2");
            break;
        }
    }
    openPictures(Pictures, 2);
}
#endif

INCLUDE_ASM("main/loadmodules", finishLoad__12c2PTrackLoad);
#ifdef SKIP_ASM
int c2PTrackLoad::finishLoad()
{
    if (gpBXAudio->IsLoadingScreenBankLoaded() && finishPictureLoad(PictureMan)) {
        HasTextures = true;
        setSpinnerSlots(this, PictureMan);
        PictureMan->copyPicture(kPicture_BarFilled, kSlot_BarFilled);
        PictureMan->copyPicture(kPicture_BarEmpty, kSlot_BarEmpty);
        PictureMan->copyPicture(kPicture_BarEnd, kSlot_BarEnd);
        PictureMan->copyPicture(kPicture_MirroredBarFilled, kSlot_MirroredBarFilled);
        PictureMan->copyPicture(kPicture_MirroredBarEmpty, kSlot_MirroredBarEmpty);
        PictureMan->copyPicture(kPicture_MirroredBarEnd, kSlot_MirroredBarEnd);
        return 1;
    }
    return 0;
}
#endif

INCLUDE_RODATA("main/loadmodules", D_003A4F78);

INCLUDE_RODATA("main/loadmodules", D_003A4F80);

INCLUDE_ASM("main/loadmodules", setupTexts__12c2PTrackLoad);
#ifdef SKIP_ASM
void c2PTrackLoad::setupTexts()
{
    int mode = gGameData.Roster.Mode;
    if (gGameData.HasNextEvent == 1) {
        mode = gGameData.NextMode;
    }
    gTwoPlayerLoadTexts[0] = kLOAD_attribedging;
    gTwoPlayerLoadTexts[1] = kLOAD_attribspeed;
    gTwoPlayerLoadTexts[2] = kLOAD_attribstability;
    gTwoPlayerLoadTexts[3] = kLOAD_attribtricks;
    switch (mode) {
    case kGameModePracticeFreeride:
    case kGameModeLesson:
        copyText(Texts[kText_Title], appText(kLOAD_practice));
        break;
    case kGameModePracticeRace:
    case kGameModePracticeShowoff:
    case kGameModePracticeTimedRace:
        copyText(Texts[kText_Title], appText(kLOAD_singleevent));
        break;
    case kGameModeDemo:
    case kGameModeTest:
        return;
    default:
        copyText(Texts[kText_Title], appText(kLOAD_worldcircuit));
        break;
    }
    SET_MODE_TEXT(Texts[kText_Mode], mode);
    int rider0 = gGameData.getRiderId(gGameData.getSlotId(0));
    int rider1 = gGameData.getRiderId(gGameData.getSlotId(1));
    widenText(Texts[kText_Rider0], getRiderName(rider0));
    widenText(Texts[kText_Rider1], getRiderName(rider1));
    copyText(Texts[kText_RankLabel], appText(kLOAD_ranking));
    copyText(Texts[kText_ChapterLabel], appText(kLOAD_trickchapter));
    copyText(Texts[kText_EdgingLabel], appText(gTwoPlayerLoadTexts[0]));
    copyText(Texts[kText_SpeedLabel], appText(gTwoPlayerLoadTexts[1]));
    copyText(Texts[kText_StabilityLabel], appText(gTwoPlayerLoadTexts[2]));
    copyText(Texts[kText_TricksLabel], appText(gTwoPlayerLoadTexts[3]));
    copyText(Texts[kText_Rank0], gGameData.getRankText(gGameData.getSlotId(0)));
    copyText(Texts[kText_Rank1], gGameData.getRankText(gGameData.getSlotId(1)));
    int chapters0 = countChapters(0);
    int chapters1 = countChapters(1);
    if (chapters0 == kNumTrickBookPages) {
        formatText(Texts[kText_Chapter0], appText(kTrickBookChapterCompleted));
    } else {
        usprintf(Texts[kText_Chapter0], "%d", chapters0 + 1);
    }
    if (chapters1 == kNumTrickBookPages) {
        formatText(Texts[kText_Chapter1], appText(kTrickBookChapterCompleted));
    } else {
        usprintf(Texts[kText_Chapter1], "%d", chapters1 + 1);
    }
}
#endif

INCLUDE_ASM("main/loadmodules", onShow__12c2PTrackLoad);
#ifdef SKIP_ASM
void c2PTrackLoad::onShow()
{
    gpBXAudio->StartLoadingSound(1);
    cFlakeSpinnerLoad::onShow();
}
#endif

INCLUDE_ASM("main/loadmodules", loseFocus__12c2PTrackLoad);
#ifdef SKIP_ASM
int c2PTrackLoad::loseFocus()
{
    if (cFlakeSpinnerLoad::loseFocus()) {
        return 1;
    }
    closePictures();
    return 0;
}
#endif

INCLUDE_ASM("main/loadmodules", update__12c2PTrackLoad);
#ifdef SKIP_ASM
void c2PTrackLoad::update()
{
    cFlakeSpinnerLoad::update();
    if (cAppMan::TheAppMan->LoadStep >= kSoundStopStep) {
        gpBXAudio->StopLoadingSound(1);
    }
}
#endif

INCLUDE_ASM("main/loadmodules", renderPictures__12c2PTrackLoad);
#ifdef SKIP_ASM
void c2PTrackLoad::renderPictures()
{
    if (HasTextures) {
        drawBackdrop(Slots);
        drawBorder(Slots);
        cFE3DProgressBar bar(0, 0);
        bar.setStartColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        bar.setEndColour(tARGB(1.0f, 1.0f, 0.471f, 0.039f));
        bar.setLimitColour(tARGB(1.0f, 1.0f, 0.0f, 0.0f));
        tRiderStat stats[2][kNumStats];
        gGameData.getStats(gGameData.getSlotId(0), stats[0]);
        gGameData.getStats(gGameData.getSlotId(1), stats[1]);
        bar.setHeight(10.0f);
        float y = 237.0f;
        // Each stat has a bar for the first player, which grows to the left, and one for the second.
        for (int i = 0; i < kNumStats; i++) {
            bar.setEmptyPicture(kPicture_MirroredBarEmpty);
            bar.setFilledPicture(kPicture_MirroredBarFilled);
            bar.setEndPicture(kPicture_MirroredBarEnd);
            bar.setDirection(1);
            float width = stats[0][i].Total * 3.75f;
            bar.setWidth(width);
            bar.Maximum = stats[0][i].Total;
            bar.setValue(stats[0][i].Current);
            bar.UpperLimit = static_cast<float>(stats[0][i].Current) + stats[0][i].BoardBonus;
            bar.setFilledTileUV(stats[0][i].Total, 1.0f);
            bar.setPosition(215.0f - width, y, 0.0f, 1.0f);
            bar.renderText();

            bar.setEmptyPicture(kPicture_BarEmpty);
            bar.setFilledPicture(kPicture_BarFilled);
            bar.setEndPicture(kPicture_BarEnd);
            bar.setDirection(0);
            bar.setWidth(stats[1][i].Total * 3.75f);
            bar.Maximum = stats[1][i].Total;
            bar.setValue(stats[1][i].Current);
            bar.UpperLimit = static_cast<float>(stats[1][i].Current) + stats[1][i].BoardBonus;
            bar.setFilledTileUV(stats[1][i].Total, 1.0f);
            bar.setPosition(425.0f, y, 0.0f, 1.0f);
            bar.renderText();
            y += getWidgetSize(bar).Vector.Y + 10.0f;
        }
        // The pictures of the two riders.
        for (int i = 0; i < 2; i++) {
            tLoadPicture* picture = &Pictures[i];
            if (picture->IsLoaded == 1) {
                switch (i) {
                case 0:
                    drawPanel(Slots, picture->Texture, 23.0f, 100.0f, 0, 1.0f, 192.0f, LOAD_LAYER_PANEL);
                    break;
                case 1:
                    drawPanel(Slots, picture->Texture, 360.0f, 100.0f, 0, 1.0f, 192.0f, LOAD_LAYER_PANEL);
                    break;
                }
            }
        }
        drawProgressIcons(Slots, cAppMan::TheAppMan->LoadStep);
    }
}
#endif

INCLUDE_ASM("main/loadmodules", drawFadingLine__12c2PTrackLoadffff);
#ifdef SKIP_ASM
void c2PTrackLoad::drawFadingLine(float x, float y, float w, float h)
{
    cAppMan::TheAppMan->GraphicsMan->SetTexture(-1, 0);
    // Two halves, each clear at its outer end.
    w *= 0.5f;
    gShapeRenderer.drawRect(x - w, y, w, h, tARGB(0.0f, 0.0f, 0.0f, 0.0f), tARGB(1.0f, 0.0f, 0.0f, 0.0f),
                            tARGB(0.0f, 0.0f, 0.0f, 0.0f), tARGB(1.0f, 0.0f, 0.0f, 0.0f));
    gShapeRenderer.drawRect(x, y, w, h, tARGB(1.0f, 0.0f, 0.0f, 0.0f), tARGB(0.0f, 0.0f, 0.0f, 0.0f),
                            tARGB(1.0f, 0.0f, 0.0f, 0.0f), tARGB(0.0f, 0.0f, 0.0f, 0.0f));
}
#endif

INCLUDE_ASM("main/loadmodules", renderTexts__12c2PTrackLoad);
#ifdef SKIP_ASM
void c2PTrackLoad::renderTexts()
{
    int mode = gGameData.Roster.Mode;
    if (gGameData.HasNextEvent == 1) {
        mode = gGameData.NextMode;
    }
    cAppMan::TheAppMan->GraphicsMan->SetDrawLayer(LOAD_LAYER_TWO_PLAYER_TEXT);
    switch (mode) {
    case kGameModeDemo:
    case kGameModeTest:
        break;
    default:
        gShapeRenderer.setColour(TITLE_COLOUR);
        TitleFont.text(30.0f, 30.0f, Texts[kText_Title], 1.2f);
        TitleFont.textExtent(Texts[kText_Title], 0, 1.2f);
        gShapeRenderer.setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        drawFadingLine(320.0f, 197.0f, 600.0f, 2.0f);
        TitleFont.centertext(320.0f, 205.0f, Texts[kText_RankLabel], 0.7f);
        drawFadingLine(320.0f, 227.0f, 600.0f, 2.0f);
        TitleFont.centertext(320.0f, 235.0f, Texts[kText_EdgingLabel], 0.7f);
        TitleFont.centertext(320.0f, 255.0f, Texts[kText_SpeedLabel], 0.7f);
        TitleFont.centertext(320.0f, 275.0f, Texts[kText_StabilityLabel], 0.7f);
        TitleFont.centertext(320.0f, 295.0f, Texts[kText_TricksLabel], 0.7f);
        drawFadingLine(320.0f, 317.0f, 600.0f, 2.0f);
        TitleFont.centertext(320.0f, 325.0f, Texts[kText_ChapterLabel], 0.7f);
        drawFadingLine(320.0f, 347.0f, 600.0f, 2.0f);
        gShapeRenderer.setColour(1.0f, 0.0f, 0.0f, 0.0f);
        MenuFont.centertext(140.0f, 205.0f, Texts[kText_Rank0], 1.0f);
        MenuFont.centertext(140.0f, 325.0f, Texts[kText_Chapter0], 1.0f);
        MenuFont.centertext(490.0f, 205.0f, Texts[kText_Rank1], 1.0f);
        MenuFont.centertext(490.0f, 325.0f, Texts[kText_Chapter1], 1.0f);
        break;
    }
}
#endif

INCLUDE_ASM("main/loadmodules", __9c1PFELoad);
#ifdef SKIP_ASM
c1PFELoad::c1PFELoad()
{
    FadeOutColour = tARGB(1.0f, 0.0f, 0.0f, 0.0f);
    FadeInColour = tARGB(1.0f, 0.0f, 0.0f, 0.0f);
    for (int i = 0; i < kNumSpinnerSlots; i++) {
        Slots[i].TextureId = -1;
    }
    setupTexts();
}
#endif

INCLUDE_ASM("main/loadmodules", _$_9c1PFELoad);
#ifdef SKIP_ASM
c1PFELoad::~c1PFELoad()
{
    gpBXAudio->UnloadLoadingScreenBank();
}
#endif

INCLUDE_ASM("main/loadmodules", onShow__9c1PFELoad);
#ifdef SKIP_ASM
void c1PFELoad::onShow()
{
    gpBXAudio->StartLoadingSound(0);
    cFlakeSpinnerLoad::onShow();
}
#endif

INCLUDE_ASM("main/loadmodules", startLoad__9c1PFELoad);
#ifdef SKIP_ASM
void c1PFELoad::startLoad()
{
    gpBXAudio->LoadLoadingScreenBank();
    PictureMan->placeLoadingPictures();
    PictureMan->loadLoadingPictures(kPictureFile_Loading, 1);
    HasTextures = false;
}
#endif

INCLUDE_ASM("main/loadmodules", finishLoad__9c1PFELoad);
#ifdef SKIP_ASM
int c1PFELoad::finishLoad()
{
    if (gpBXAudio->IsLoadingScreenBankLoaded() && finishPictureLoad(PictureMan)) {
        HasTextures = true;
        setSpinnerSlots(this, PictureMan);
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/loadmodules", setupTexts__9c1PFELoad);
#ifdef SKIP_ASM
// 98.8%, see doc/problematic_functions.md
void c1PFELoad::setupTexts()
{
    int rider = gGameData.getRiderId(gGameData.getSlotId(0));
    tRiderStats* record = getRecord(0);
    switch (getMode(&gGameData.Roster)) {
    case kGameModePracticeFreeride:
        copyText(Texts[kText_Title], appText(kLOAD_FreerideSummary));
        break;
    case kGameModePracticeRace:
    case kGameModePracticeShowoff:
    case kGameModePracticeTimedRace:
        copyText(Texts[kText_Title], appText(kLOAD_SingleEventSummary));
        break;
    case kGameModeCircuitRace:
    case kGameModeCircuitShowoff:
        copyText(Texts[kText_Title], appText(kLOAD_WorldCircuitSummary));
        break;
    }
    SET_MODE_TEXT(Texts[kText_Mode], gGameData.Roster.Mode);
    copyText(Texts[kText_Track], LOCALE_getstr(getTexts(), gGameData.getTrackNameId(gGameData.Roster.Course)));
    copyText(Texts[kText_RiderLabel], appText(kLOAD_rider));
    copyText(Texts[kText_ChapterLabel], appText(kLOAD_trickchapter));
    copyText(Texts[kText_RankLabel], appText(kLOAD_ranking));
    copyText(Texts[kText_KnockdownsLabel], appText(kLOAD_knockdowns));
    copyText(Texts[kText_WipeoutsLabel], appText(kLOAD_wipeouts));
    copyText(Texts[kText_TricksLabel], appText(kLOAD_tricks));
    copyText(Texts[kText_UberTricksLabel], appText(kLOAD_ubertricks));
    copyText(Texts[kText_LongestAirLabel], appText(kLOAD_longestair));
    copyText(Texts[kText_LongestGrabLabel], appText(kLOAD_longestgrab));
    copyText(Texts[kText_LongestRailLabel], appText(kLOAD_longestrail));
    SET_RESULT_TEXTS(0, rider, record, 0);
    Timeline.addRecord(kTiming_Title, 1, 1, TIMELINE_UP, 0, textLength(Texts[kText_Title]));
    Timeline.addRecord(kTiming_Mode, 2, 1, TIMELINE_UP, 0, textLength(Texts[kText_Mode]));
    Timeline.addRecord(kTiming_Track, 3, 1, TIMELINE_UP, 0, textLength(Texts[kText_Track]));
    Timeline.addRecord(4, 4, 70, TIMELINE_LINE, 0, 1000); // nothing reads it
    Timeline.addRecord(kTiming_Rider, 4, 1, TIMELINE_UP, 0, textLength(Texts[kText_Rider]) + 8);
    Timeline.addRecord(kTiming_Chapter, 5, 1, TIMELINE_UP, 0, textLength(Texts[kText_Chapter]) + 8);
    Timeline.addRecord(kTiming_Rank, 6, 1, TIMELINE_UP, 0, textLength(Texts[kText_Rank]) + 8);
    Timeline.addRecord(kTiming_Knockdowns, 7, 1, TIMELINE_UP, 0, textLength(Texts[kText_Knockdowns]) + 8);
    Timeline.addRecord(kTiming_Wipeouts, 8, 1, TIMELINE_UP, 0, textLength(Texts[kText_Wipeouts]) + 8);
    Timeline.addRecord(kTiming_Tricks, 9, 1, TIMELINE_UP, 0, textLength(Texts[kText_Tricks]) + 8);
    Timeline.addRecord(kTiming_UberTricks, 10, 1, TIMELINE_UP, 0, textLength(Texts[kText_UberTricks]) + 8);
    Timeline.addRecord(kTiming_LongestAir, 11, 1, TIMELINE_UP, 0, textLength(Texts[kText_LongestAir]) + 8);
    Timeline.addRecord(kTiming_LongestGrab, 12, 1, TIMELINE_UP, 0, textLength(Texts[kText_LongestGrab]) + 8);
    Timeline.addRecord(kTiming_LongestRail, 13, 1, TIMELINE_UP, 0, textLength(Texts[kText_LongestRail]) + 60);
}
#endif

INCLUDE_ASM("main/loadmodules", update__9c1PFELoad);
#ifdef SKIP_ASM
void c1PFELoad::update()
{
    cFlakeSpinnerLoad::update();
    Timeline.update();
    if (cAppMan::TheAppMan->LoadStep >= kSoundStopStep) {
        gpBXAudio->StopLoadingSound(0);
    }
}
#endif

INCLUDE_ASM("main/loadmodules", renderPictures__9c1PFELoad);
#ifdef SKIP_ASM
void c1PFELoad::renderPictures()
{
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    if (HasTextures) {
        drawBackdrop(Slots);
        drawBorder(Slots);
        graphics->SetDrawLayer(LOAD_LAYER_PICTURE);
        setWhite();
        drawPictureScaled(&Slots[kSlot_FrontEnd], 28.0f, 235.0f, PICTURE_CENTRED_Y, 1.15f, 1.15f);
        drawProgressIcons(Slots, cAppMan::TheAppMan->LoadStep);
    }
}
#endif

INCLUDE_ASM("main/loadmodules", renderTexts__9c1PFELoad);
#ifdef SKIP_ASM
void c1PFELoad::renderTexts()
{
    cAppMan::TheAppMan->GraphicsMan->SetDrawLayer(LOAD_LAYER_MENU_TEXT);
    cTextPrinter title;
    cCursorTextPrinter line;
    title.setFont(&TitleFont);
    title.setSound(1);
    line.setFont(&MenuFont);
    line.setSound(1);
    gShapeRenderer.setColour(TITLE_COLOUR);
    title.drawTyped(TEXT_LEFT, 1.2f, 30.0f, 30.0f, Texts[kText_Title], Timeline.getCount(kTiming_Title), 0, 1);
    gShapeRenderer.setColour(1.0f, 0.0f, 0.0f, 0.0f);
    // The labels.
    float y = 98.0f;
    DRAW_LABEL(y, Rider);
    y += kRowHeight;
    DRAW_LABEL(y, Chapter);
    y += kRowHeight;
    DRAW_LABEL(y, Rank);
    y += 40.0f;
    DRAW_LABEL(y, Knockdowns);
    y += kRowHeight;
    DRAW_LABEL(y, Wipeouts);
    y += kRowHeight;
    DRAW_LABEL(y, Tricks);
    y += kRowHeight;
    DRAW_LABEL(y, UberTricks);
    y += 40.0f;
    DRAW_LABEL(y, LongestAir);
    y += kRowHeight;
    DRAW_LABEL(y, LongestGrab);
    y += kRowHeight;
    DRAW_LABEL(y, LongestRail);
    // The values beside them, one after the other.
    y = 98.0f;
    DRAW_VALUE(line, y, Rider, 4);
    y += kRowHeight;
    DRAW_VALUE(line, y, Chapter, 5);
    y += kRowHeight;
    DRAW_VALUE(line, y, Rank, 6);
    y += 40.0f;
    DRAW_VALUE(line, y, Knockdowns, 7);
    y += kRowHeight;
    DRAW_VALUE(line, y, Wipeouts, 8);
    y += kRowHeight;
    DRAW_VALUE(line, y, Tricks, 9);
    y += kRowHeight;
    DRAW_VALUE(line, y, UberTricks, 10);
    y += 40.0f;
    DRAW_VALUE(line, y, LongestAir, 11);
    y += kRowHeight;
    DRAW_VALUE(line, y, LongestGrab, 12);
    y += kRowHeight;
    DRAW_VALUE(line, y, LongestRail, 13);
}
#endif

INCLUDE_ASM("main/loadmodules", __9c2PFELoad);
#ifdef SKIP_ASM
c2PFELoad::c2PFELoad()
{
    FadeOutColour = tARGB(1.0f, 0.0f, 0.0f, 0.0f);
    FadeInColour = tARGB(1.0f, 0.0f, 0.0f, 0.0f);
    for (int i = 0; i < kNumSpinnerSlots; i++) {
        Slots[i].TextureId = -1;
    }
    setupTexts();
}
#endif

INCLUDE_ASM("main/loadmodules", _$_9c2PFELoad);
#ifdef SKIP_ASM
c2PFELoad::~c2PFELoad()
{
    gpBXAudio->UnloadLoadingScreenBank();
}
#endif

INCLUDE_ASM("main/loadmodules", startLoad__9c2PFELoad);
#ifdef SKIP_ASM
void c2PFELoad::startLoad()
{
    gpBXAudio->LoadLoadingScreenBank();
    PictureMan->placeLoadingPictures();
    PictureMan->loadLoadingPictures(kPictureFile_Loading, 1);
    HasTextures = false;
    for (int i = 0; i < 2; i++) {
        tLoadPicture* picture = &Pictures[i];
        picture->init();
        switch (i) {
        case 0:
            getRiderPictureName(gGameData.getRiderId(gGameData.getSlotId(0)), picture->File);
            strcpy(picture->Name, "ldr1");
            break;
        case 1:
            getRiderPictureName(gGameData.getRiderId(gGameData.getSlotId(1)), picture->File);
            strcpy(picture->Name, "ldr2");
            break;
        }
    }
    openPictures(Pictures, 2);
}
#endif

INCLUDE_ASM("main/loadmodules", finishLoad__9c2PFELoad);
#ifdef SKIP_ASM
int c2PFELoad::finishLoad()
{
    if (gpBXAudio->IsLoadingScreenBankLoaded() && finishPictureLoad(PictureMan)) {
        HasTextures = true;
        setSpinnerSlots(this, PictureMan);
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/loadmodules", onShow__9c2PFELoad);
#ifdef SKIP_ASM
void c2PFELoad::onShow()
{
    gpBXAudio->StartLoadingSound(0);
    cFlakeSpinnerLoad::onShow();
}
#endif

INCLUDE_ASM("main/loadmodules", loseFocus__9c2PFELoad);
#ifdef SKIP_ASM
int c2PFELoad::loseFocus()
{
    if (cFlakeSpinnerLoad::loseFocus()) {
        return 1;
    }
    closePictures();
    return 0;
}
#endif

INCLUDE_ASM("main/loadmodules", setupTexts__9c2PFELoad);
#ifdef SKIP_ASM
// 99.5%, see doc/problematic_functions.md
void c2PFELoad::setupTexts()
{
    int rider0 = gGameData.getRiderId(gGameData.getSlotId(0));
    int rider1 = gGameData.getRiderId(gGameData.getSlotId(1));
    tRiderStats* record0 = getRecord(0);
    tRiderStats* record1 = getRecord(1);
    switch (getMode(&gGameData.Roster)) {
    case kGameModePracticeFreeride:
        copyText(Texts[kText_Title], appText(kLOAD_FreerideSummary));
        break;
    case kGameModePracticeRace:
    case kGameModePracticeShowoff:
    case kGameModePracticeTimedRace:
        copyText(Texts[kText_Title], appText(kLOAD_SingleEventSummary));
        break;
    }
    switch (gGameData.Roster.Mode) {
    case kGameModeLesson:
        copyText(Texts[kText_Mode], appText(kLOAD_tricksubheading));
        break;
    case kGameModePracticeRace:
    case kGameModeCircuitRace:
        copyText(Texts[kText_Mode], appText(kLOAD_racesubheading));
        break;
    case kGameModePracticeTimedRace:
        copyText(Texts[kText_Mode], appText(kLOAD_racesubheading));
        break;
    case kGameModePracticeShowoff:
    case kGameModeCircuitShowoff:
        copyText(Texts[kText_Mode], appText(kLOAD_showoffsubheading));
        break;
    default:
        copyText(Texts[kText_Mode], appText(kLOAD_freeridesubheading));
        break;
    }
    copyText(Texts[kText_Track], LOCALE_getstr(getTexts(), gGameData.getTrackNameId(gGameData.Roster.Course)));
    copyText(Texts[kText_RiderLabel], appText(kLOAD_rider));
    copyText(Texts[kText_RankLabel], appText(kLOAD_ranking));
    copyText(Texts[kText_ChapterLabel], appText(kLOAD_trickchapter));
    copyText(Texts[kText_KnockdownsLabel], appText(kLOAD_knockdowns));
    copyText(Texts[kText_WipeoutsLabel], appText(kLOAD_wipeouts));
    copyText(Texts[kText_TricksLabel], appText(kLOAD_tricks));
    copyText(Texts[kText_UberTricksLabel], appText(kLOAD_ubertricks));
    copyText(Texts[kText_LongestAirLabel], appText(kLOAD_longestair));
    copyText(Texts[kText_LongestGrabLabel], appText(kLOAD_longestgrab));
    copyText(Texts[kText_LongestRailLabel], appText(kLOAD_longestrail));
    SET_RESULT_TEXTS(0, rider0, record0, 0);
    SET_RESULT_TEXTS(1, rider1, record1, kNumPlayerTexts);
}
#endif

INCLUDE_ASM("main/loadmodules", update__9c2PFELoad);
#ifdef SKIP_ASM
void c2PFELoad::update()
{
    cFlakeSpinnerLoad::update();
    Timeline.update();
    if (cAppMan::TheAppMan->LoadStep >= kSoundStopStep) {
        gpBXAudio->StopLoadingSound(0);
    }
}
#endif

INCLUDE_ASM("main/loadmodules", renderPictures__9c2PFELoad);
#ifdef SKIP_ASM
void c2PFELoad::renderPictures()
{
    if (HasTextures) {
        drawBackdrop(Slots);
        drawBorder(Slots);
        setWhite();
        for (int i = 0; i < 2; i++) {
            tLoadPicture* picture = &Pictures[i];
            if (picture->IsLoaded == 1) {
                switch (i) {
                case 0:
                    drawPanel(Slots, picture->Texture, 23.0f, 100.0f, 0, 1.0f, 192.0f, LOAD_LAYER_PANEL);
                    break;
                case 1:
                    drawPanel(Slots, picture->Texture, 360.0f, 100.0f, 0, 1.0f, 192.0f, LOAD_LAYER_PANEL);
                    break;
                }
            }
        }
        drawProgressIcons(Slots, cAppMan::TheAppMan->LoadStep);
    }
}
#endif

INCLUDE_ASM("main/loadmodules", renderTexts__9c2PFELoad);
#ifdef SKIP_ASM
void c2PFELoad::renderTexts()
{
    cAppMan::TheAppMan->GraphicsMan->SetDrawLayer(LOAD_LAYER_MENU_TEXT);
    gShapeRenderer.setColour(TITLE_COLOUR);
    TitleFont.textCentred(1.2f, 320.0f, 30.0f, Texts[kText_Title]);
    gShapeRenderer.setColour(1.0f, 0.0f, 0.0f, 0.0f);
    // The labels in the middle.
    float y = 202.0f;
    MenuFont.centertext(320.0f, y, Texts[kText_RankLabel], kRowTextScale);
    y += kRowHeight;
    MenuFont.centertext(320.0f, y, Texts[kText_ChapterLabel], kRowTextScale);
    y += 40.0f;
    MenuFont.centertext(320.0f, y, Texts[kText_KnockdownsLabel], kRowTextScale);
    y += kRowHeight;
    MenuFont.centertext(320.0f, y, Texts[kText_WipeoutsLabel], kRowTextScale);
    y += kRowHeight;
    MenuFont.centertext(320.0f, y, Texts[kText_TricksLabel], kRowTextScale);
    y += kRowHeight;
    MenuFont.centertext(320.0f, y, Texts[kText_UberTricksLabel], kRowTextScale);
    // The first player's values to their left.
    y = 202.0f;
    MenuFont.righttext(210.0f, y, Texts[kText_Rank], kRowTextScale);
    y += kRowHeight;
    MenuFont.righttext(210.0f, y, Texts[kText_Chapter], kRowTextScale);
    y += 40.0f;
    MenuFont.righttext(210.0f, y, Texts[kText_Knockdowns], kRowTextScale);
    y += kRowHeight;
    MenuFont.righttext(210.0f, y, Texts[kText_Wipeouts], kRowTextScale);
    y += kRowHeight;
    MenuFont.righttext(210.0f, y, Texts[kText_Tricks], kRowTextScale);
    y += kRowHeight;
    MenuFont.righttext(210.0f, y, Texts[kText_UberTricks], kRowTextScale);
    // The second player's to their right.
    y = 202.0f;
    MenuFont.text(430.0f, y, Texts[kNumPlayerTexts + kText_Rank], kRowTextScale);
    y += kRowHeight;
    MenuFont.text(430.0f, y, Texts[kNumPlayerTexts + kText_Chapter], kRowTextScale);
    y += 40.0f;
    MenuFont.text(430.0f, y, Texts[kNumPlayerTexts + kText_Knockdowns], kRowTextScale);
    y += kRowHeight;
    MenuFont.text(430.0f, y, Texts[kNumPlayerTexts + kText_Wipeouts], kRowTextScale);
    y += kRowHeight;
    MenuFont.text(430.0f, y, Texts[kNumPlayerTexts + kText_Tricks], kRowTextScale);
    y += kRowHeight;
    MenuFont.text(430.0f, y, Texts[kNumPlayerTexts + kText_UberTricks], kRowTextScale);
}
#endif

INCLUDE_ASM("main/loadmodules", __15cFELoadFromQuiti);
#ifdef SKIP_ASM
cFELoadFromQuit::cFELoadFromQuit(int anyHint)
{
    FadeOutColour = tARGB(1.0f, 0.0f, 0.0f, 0.0f);
    FadeInColour = tARGB(1.0f, 0.0f, 0.0f, 0.0f);
    AnyHint = anyHint;
    for (int i = 0; i < kNumSpinnerSlots; i++) {
        Slots[i].TextureId = -1;
    }
    setupTexts();
}
#endif

INCLUDE_ASM("main/loadmodules", _$_15cFELoadFromQuit);
#ifdef SKIP_ASM
cFELoadFromQuit::~cFELoadFromQuit()
{
    gpBXAudio->UnloadLoadingScreenBank();
}
#endif

INCLUDE_ASM("main/loadmodules", startLoad__15cFELoadFromQuit);
#ifdef SKIP_ASM
void cFELoadFromQuit::startLoad()
{
    gpBXAudio->LoadLoadingScreenBank();
    PictureMan->placeLoadingPictures();
    PictureMan->loadLoadingPictures(kPictureFile_Loading, 1);
    HasTextures = false;
}
#endif

INCLUDE_ASM("main/loadmodules", finishLoad__15cFELoadFromQuit);
#ifdef SKIP_ASM
int cFELoadFromQuit::finishLoad()
{
    if (gpBXAudio->IsLoadingScreenBankLoaded() && finishPictureLoad(PictureMan)) {
        HasTextures = true;
        setSpinnerSlots(this, PictureMan);
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/loadmodules", onShow__15cFELoadFromQuit);
#ifdef SKIP_ASM
void cFELoadFromQuit::onShow()
{
    gpBXAudio->StartLoadingSound(0);
    cFlakeSpinnerLoad::onShow();
}
#endif

INCLUDE_ASM("main/loadmodules", setupTexts__15cFELoadFromQuit);
#ifdef SKIP_ASM
// Descriptive names, after the hints' titles on the disc: each has a title and a text, from kHint00_title on.
enum {
    kHint_RiderRanking = 3,
    kHint_TrickBook = 4,
    kHint_Knockdowns = 6,
    kHint_KnockdownsToo = 15, // the same hint again
    kHint_TimeChallengeReward = 17, // never shown
    kNumHints = 19
};

// Picks a hint at random. The riders of the two lowest ranks only get one of four, unless any hint is asked for.
void cFELoadFromQuit::setupTexts()
{
    copyText(Texts[0], appText(kLOAD_hints));
    if (AnyHint) {
        do {
            Hint = BXrand() % kNumHints;
        } while (Hint == kHint_TimeChallengeReward);
    } else {
        int rankText = gGameData.getRankTextId(gGameData.getSlotId(0));
        if (rankText == kCharStatus8 || rankText == kCharStatus9) {
            do {
                Hint = BXrand() % kNumHints;
            } while (Hint != kHint_RiderRanking && Hint != kHint_TrickBook && Hint != kHint_Knockdowns &&
                     Hint != kHint_KnockdownsToo);
        } else {
            do {
                Hint = BXrand() % kNumHints;
            } while (Hint == kHint_TimeChallengeReward);
        }
    }
    // Heading, title and text of the hint: they appear one after the other.
    Timeline.addRecord(1, 1, 2, TIMELINE_UP, 0, textLength(Texts[0]));
    Timeline.addRecord(2, 2, 1, TIMELINE_UP, 0, textLength(LOCALE_getstr(getTexts(), Hint * 2 + kHint00_title)));
    Timeline.addRecord(3, 3, 1, TIMELINE_UP, 0, textLength(LOCALE_getstr(getTexts(), Hint * 2 + kHint00_text)));
}
#endif

INCLUDE_ASM("main/loadmodules", update__15cFELoadFromQuit);
#ifdef SKIP_ASM
void cFELoadFromQuit::update()
{
    cFlakeSpinnerLoad::update();
    Timeline.update();
    if (cAppMan::TheAppMan->LoadStep >= kSoundStopStep) {
        gpBXAudio->StopLoadingSound(0);
    }
}
#endif

INCLUDE_ASM("main/loadmodules", renderPictures__15cFELoadFromQuit);
#ifdef SKIP_ASM
void cFELoadFromQuit::renderPictures()
{
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    if (HasTextures) {
        drawBackdrop(Slots);
        drawBorder(Slots);
        graphics->SetDrawLayer(LOAD_LAYER_PICTURE);
        setWhite();
        drawPictureScaled(&Slots[kSlot_FrontEnd], 28.0f, 235.0f, PICTURE_CENTRED_Y, 1.15f, 1.15f);
        drawProgressIcons(Slots, cAppMan::TheAppMan->LoadStep);
    }
}
#endif

INCLUDE_ASM("main/loadmodules", renderTexts__15cFELoadFromQuit);
#ifdef SKIP_ASM
void cFELoadFromQuit::renderTexts()
{
    cAppMan::TheAppMan->GraphicsMan->SetDrawLayer(LOAD_LAYER_MENU_TEXT);
    cTextPrinter title;
    cCursorTextPrinter line;
    title.setFont(&TitleFont);
    title.setSound(1);
    line.setFont(&MenuFont);
    if (Timeline.Finished != 1) {
        line.setSound(1);
    }
    if (LoadStage == kFlakeLoad_Finish) {
        gShapeRenderer.setColour(TITLE_COLOUR);
        TitleFont.textShadowed(1.2f, 30.0f, 27.0f, Texts[0]);
        float x = 320.0f;
        float left = 620.0f - MenuFont.textExtent(LOCALE_getstr(getTexts(), Hint * 2 + kHint00_title), 0, 1.2f);
        if (left < 320.0f) {
            x = left;
        }
        gShapeRenderer.setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        MenuFont.text(x, 127.0f, LOCALE_getstr(getTexts(), Hint * 2 + kHint00_title), 1.2f);
        cTextBlock& message = HintBox;
        message.setFont(&MenuFont);
        message.init();
        message.TextColour = tARGB(1.0f, 0.0f, 0.0f, 0.0f);
        message.HasShadow = 0;
        message.setScale(1.07f, 1.07f);
        message.setRect(320.0f, 205.0f, 280.0f, 320.0f);
        message.addText(LOCALE_getstr(getTexts(), Hint * 2 + kHint00_text));
        message.wrapText(0);
        message.HasShadow = 0;
        gShapeRenderer.setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        message.draw(-1, 0);
    }
}
#endif

INCLUDE_ASM("main/loadmodules", __18cTrickTutorialLoad);
#ifdef SKIP_ASM
cTrickTutorialLoad::cTrickTutorialLoad()
{
    FadeOutColour = tARGB(1.0f, 0.0f, 0.0f, 0.0f);
    FadeInColour = tARGB(1.0f, 0.0f, 0.0f, 0.0f);
    for (int i = 0; i < kNumSpinnerSlots; i++) {
        Slots[i].TextureId = -1;
    }
    setupTexts();
}
#endif

INCLUDE_ASM("main/loadmodules", _$_18cTrickTutorialLoad);
#ifdef SKIP_ASM
cTrickTutorialLoad::~cTrickTutorialLoad()
{
    gpBXAudio->UnloadLoadingScreenBank();
}
#endif

INCLUDE_ASM("main/loadmodules", startLoad__18cTrickTutorialLoad);
#ifdef SKIP_ASM
void cTrickTutorialLoad::startLoad()
{
    gpBXAudio->LoadLoadingScreenBank();
    PictureMan->placeLoadingPictures();
    PictureMan->loadLoadingPictures(kPictureFile_Loading, 1);
    HasTextures = false;
}
#endif

INCLUDE_ASM("main/loadmodules", finishLoad__18cTrickTutorialLoad);
#ifdef SKIP_ASM
int cTrickTutorialLoad::finishLoad()
{
    if (gpBXAudio->IsLoadingScreenBankLoaded() && finishPictureLoad(PictureMan)) {
        HasTextures = true;
        setSpinnerSlots(this, PictureMan);
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/loadmodules", onShow__18cTrickTutorialLoad);
#ifdef SKIP_ASM
void cTrickTutorialLoad::onShow()
{
    gpBXAudio->StartLoadingSound(1);
    cFlakeSpinnerLoad::onShow();
}
#endif

INCLUDE_ASM("main/loadmodules", setupTexts__18cTrickTutorialLoad);
#ifdef SKIP_ASM
void cTrickTutorialLoad::setupTexts()
{
    copyText(Texts[0], appText(kLOAD_TitleTrickTutorial));
}
#endif

INCLUDE_ASM("main/loadmodules", update__18cTrickTutorialLoad);
#ifdef SKIP_ASM
void cTrickTutorialLoad::update()
{
    cFlakeSpinnerLoad::update();
    Timeline.update();
    if (cAppMan::TheAppMan->LoadStep >= kSoundStopStep) {
        gpBXAudio->StopLoadingSound(1);
    }
}
#endif

INCLUDE_ASM("main/loadmodules", renderPictures__18cTrickTutorialLoad);
#ifdef SKIP_ASM
void cTrickTutorialLoad::renderPictures()
{
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    if (HasTextures) {
        drawBackdrop(Slots);
        drawBorder(Slots);
        graphics->SetDrawLayer(LOAD_LAYER_PICTURE);
        setWhite();
        drawPictureScaled(&Slots[kSlot_Tutorial], 320.0f, 240.0f, PICTURE_CENTRED, 1.1f, 1.1f);
        drawProgressIcons(Slots, cAppMan::TheAppMan->LoadStep);
    }
}
#endif

INCLUDE_ASM("main/loadmodules", renderTexts__18cTrickTutorialLoad);
#ifdef SKIP_ASM
void cTrickTutorialLoad::renderTexts()
{
    cAppMan::TheAppMan->GraphicsMan->SetDrawLayer(LOAD_LAYER_MENU_TEXT);
    if (HasTextures) {
        gShapeRenderer.setColour(TITLE_COLOUR);
        TitleFont.textCentred(1.4f, 320.0f, 25.0f, Texts[0]);
        gShapeRenderer.setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        if (gGameData.Options.Settings.PadConfigs[0] == 0) {
            MenuFont.centertext(320.0f, 374.0f, appText(kLoadScr_controldefault), 1.0f);
        } else {
            MenuFont.centertext(320.0f, 374.0f, appText(kLoadScr_controladvanced), 1.0f);
        }
        // What the directions, the left stick and the triangle do in this kind of control. The rest is the same for both.
        if (gGameData.Options.Settings.PadConfigs[0] == 0) {
            MenuFont.righttext(160.0f, 153.0f, appText(kLD_DC_ud1), 1.0f);
            MenuFont.righttext(160.0f, 167.0f, appText(kLD_DC_ud2), 1.0f);
            MenuFont.righttext(160.0f, 200.0f, appText(kLD_DC_lr1), 1.0f);
            MenuFont.righttext(160.0f, 214.0f, appText(kLD_DC_lr2), 1.0f);
            MenuFont.righttext(130.0f, 245.0f, appText(kLD_DC_la_ud1), 0.85f);
            MenuFont.righttext(130.0f, 295.0f, appText(kLD_DC_la_lr1), 1.0f);
            MenuFont.text(470.0f, 159.0f, appText(kLD_PS2DC_buttonnofunction), 1.0f);
        } else {
            MenuFont.righttext(160.0f, 153.0f, appText(kLD_PRO_ud1), 1.0f);
            MenuFont.righttext(160.0f, 167.0f, appText(kLD_PRO_ud2), 1.0f);
            MenuFont.righttext(160.0f, 200.0f, appText(kLD_PRO_lr1), 1.0f);
            MenuFont.righttext(160.0f, 214.0f, appText(kLD_PRO_lr2), 1.0f);
            MenuFont.righttext(130.0f, 245.0f, appText(kLD_PRO_la_ud1), 0.85f);
            MenuFont.righttext(130.0f, 259.0f, appText(kLD_DC_la_ud2), 0.85f);
            MenuFont.righttext(130.0f, 295.0f, appText(kLD_PRO_la_lr1), 1.0f);
            MenuFont.righttext(130.0f, 309.0f, appText(kLD_DC_la_lr2), 1.0f);
            MenuFont.text(470.0f, 159.0f, appText(kLD_PS2DC_buttontri), 1.0f);
        }
        drawPictureScaled(&Slots[kSlot_StickUpDown], 140.0f, 240.0f, 0, 0.72f, 0.72f);
        drawPictureScaled(&Slots[kSlot_StickLeftRight], 140.0f, 290.0f, 0, 0.72f, 0.72f);
        MenuFont.text(190.0f, 125.0f, appText(kLD_DC_trigger), 1.0f);
        MenuFont.text(360.0f, 125.0f, appText(kLD_DC_trigger), 1.0f);
        MenuFont.righttext(310.0f, 320.0f, appText(kLD_DC_select), 1.0f);
        MenuFont.text(330.0f, 320.0f, appText(kLD_DC_start), 1.0f);
        MenuFont.text(470.0f, 228.0f, appText(kLD_PS2DC_buttoncross), 1.0f);
        MenuFont.text(470.0f, 253.0f, appText(kLD_PS2DC_buttonsquare), 0.85f);
        MenuFont.text(470.0f, 290.0f, appText(kLD_DC_ra), 1.0f);
    }
}
#endif

INCLUDE_ASM("main/loadmodules", __17cRiderRankingLoad);
#ifdef SKIP_ASM
cRiderRankingLoad::cRiderRankingLoad()
{
    FadeOutColour = tARGB(1.0f, 0.0f, 0.0f, 0.0f);
    FadeInColour = tARGB(1.0f, 0.0f, 0.0f, 0.0f);
    for (int i = 0; i < kNumSpinnerSlots; i++) {
        Slots[i].TextureId = -1;
    }
    setupTexts();
}
#endif

INCLUDE_ASM("main/loadmodules", _$_17cRiderRankingLoad);
#ifdef SKIP_ASM
cRiderRankingLoad::~cRiderRankingLoad()
{
    gpBXAudio->UnloadLoadingScreenBank();
}
#endif

INCLUDE_ASM("main/loadmodules", startLoad__17cRiderRankingLoad);
#ifdef SKIP_ASM
void cRiderRankingLoad::startLoad()
{
    gpBXAudio->LoadLoadingScreenBank();
    PictureMan->placeLoadingPictures();
    PictureMan->loadLoadingPictures(kPictureFile_Loading, 1);
    HasTextures = false;
    for (int i = 0; i < 1; i++) {
        tLoadPicture* picture = &Pictures[i];
        picture->init();
        switch (i) {
        case 0:
            getRiderPictureName(gGameData.getRiderId(gGameData.getSlotId(0)), picture->File);
            strcpy(picture->Name, "ldr1");
            break;
        }
    }
    openPictures(Pictures, 1);
}
#endif

INCLUDE_ASM("main/loadmodules", finishLoad__17cRiderRankingLoad);
#ifdef SKIP_ASM
int cRiderRankingLoad::finishLoad()
{
    if (gpBXAudio->IsLoadingScreenBankLoaded() && finishPictureLoad(PictureMan)) {
        HasTextures = true;
        setSpinnerSlots(this, PictureMan);
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/loadmodules", onShow__17cRiderRankingLoad);
#ifdef SKIP_ASM
void cRiderRankingLoad::onShow()
{
    gpBXAudio->StartLoadingSound(0);
    cFlakeSpinnerLoad::onShow();
}
#endif

INCLUDE_ASM("main/loadmodules", setupTexts__17cRiderRankingLoad);
#ifdef SKIP_ASM
void cRiderRankingLoad::setupTexts()
{
    // The rider of the first pad and the board among the prizes of the race (0 if there is none).
    int rider;
    int board = 0;
    rider = gGameData.getRiderId(gGameData.getSlotId(0));
    const tPrize* prizes;
    int numPrizes = getPrizes(prizes);
    // The loop tests this as well, but without the test here it doesn't match.
    if (numPrizes > 0) {
        for (int i = 0; i < numPrizes; i++) {
            if (prizes[i].Kind == PRIZE_KIND_BOARD) {
                board = prizes[i].Index;
                break;
            }
        }
    }
    copyText(Heading, appText(kLoadBoard_congrats));
    copyText(Message, appText(kLoadBoard_newmsg));
    copyText(RankLabel, appText(kLoadBoard_titlerank));
    copyText(RankName, gGameData.getRankText(gGameData.getSlotId(0)));
    copyText(BoardLabel, appText(kLoadBoard_titleboard));
    const tBoardInfo* info = &gBoardInfo[rider][board];
    widenText(BoardName, info->Name);
    copyText(BoardKindLabel, appText(kLoadBoard_titleboardtype));
    if (info->Kind == kBoard_BX) {
        copyText(BoardKindName, appText(kFEBX));
    } else if (info->Kind == kBoard_Freestyle) {
        copyText(BoardKindName, appText(kFEFreestyle));
    } else if (info->Kind == kBoard_Alpine) {
        copyText(BoardKindName, appText(kFEAlpine));
    }
    Timeline.addRecord(kTiming_Heading, 1, 2, TIMELINE_UP, 0, textLength(Heading));
    Timeline.addRecord(kTiming_Message, 2, 1, TIMELINE_UP, 0, textLength(Message));
    Timeline.addRecord(kTiming_RankName, 3, 2, TIMELINE_UP, 0, textLength(RankName) + 4);
    Timeline.addRecord(kTiming_BoardName, 4, 2, TIMELINE_UP, 0, textLength(BoardName) + 4);
    Timeline.addRecord(kTiming_BoardKindName, 5, 2, TIMELINE_UP, 0, textLength(BoardKindName) + 4);
}
#endif

INCLUDE_ASM("main/loadmodules", update__17cRiderRankingLoad);
#ifdef SKIP_ASM
void cRiderRankingLoad::update()
{
    cFlakeSpinnerLoad::update();
    Timeline.update();
    if (cAppMan::TheAppMan->LoadStep == 9) {
        gpBXAudio->StopLoadingSound(0);
    }
}
#endif

INCLUDE_ASM("main/loadmodules", renderPictures__17cRiderRankingLoad);
#ifdef SKIP_ASM
void cRiderRankingLoad::renderPictures()
{
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    if (HasTextures) {
        drawBackdrop(Slots);
        drawBorder(Slots);
        graphics->SetDrawLayer(LOAD_LAYER_CIRCUIT);
        setWhite();
        drawPictureScaled(&Slots[kSlot_Circuit], 10.0f, 0.0f, 0, 0.9f, 0.9f);
        tLoadPicture* picture = &Pictures[0];
        if (picture->IsLoaded == 1) {
            drawPanel(Slots, picture->Texture, 23.0f, 150.0f, 0, 1.0f, 192.0f, LOAD_LAYER_PANEL);
        }
        drawProgressIcons(Slots, cAppMan::TheAppMan->LoadStep);
    }
}
#endif

INCLUDE_ASM("main/loadmodules", renderTexts__17cRiderRankingLoad);
#ifdef SKIP_ASM
void cRiderRankingLoad::renderTexts()
{
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    cTextPrinter title;
    cCursorTextPrinter line;
    title.setFont(&MenuFont);
    title.setSound(1);
    line.setFont(&MenuFont);
    line.setSound(1);
    if (LoadStage == kFlakeLoad_Finish) {
        graphics->SetDrawLayer(LOAD_LAYER_TRACK_TEXT);
        gShapeRenderer.setColour(TITLE_COLOUR);
        TitleFont.textShadowed(1.1f, 15.0f, 25.0f, appText(kLOAD_world));
        TitleFont.textShadowed(1.1f, 46.0f, 54.0f, appText(kLOAD_circuit));
        gShapeRenderer.setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        title.drawTyped(TEXT_LEFT, 1.2f, 320.0f, 110.0f, Heading, Timeline.getCount(kTiming_Heading), 0, 1);
        cTextBlock message;
        message.setFont(&MenuFont);
        message.init();
        message.TextColour = tARGB(1.0f, 0.0f, 0.0f, 0.0f);
        message.HasShadow = 0;
        message.RightAligned = 0;
        message.Centred = 0;
        message.setScale(1.06f, 1.06f);
        message.setRect(320.0f, 152.0f, 270.0f, 120.0f);
        message.addText(Message);
        message.wrapText(0);
        message.HasShadow = 0;
        message.draw(Timeline.getCount(kTiming_Message), 0);
        gShapeRenderer.setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        MenuFont.righttext(380.0f, 290.0f, RankLabel, 1.2f);
        gShapeRenderer.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        title.drawTyped(TEXT_LEFT, 1.2f, 410.0f, 290.0f, RankName, Timeline.getCount(kTiming_RankName), 1, 1);
        gShapeRenderer.setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        MenuFont.righttext(380.0f, 323.0f, BoardLabel, 1.2f);
        gShapeRenderer.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        title.drawTyped(TEXT_LEFT, 1.2f, 410.0f, 323.0f, BoardName, Timeline.getCount(kTiming_BoardName), 1, 1);
        gShapeRenderer.setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        MenuFont.righttext(380.0f, 356.0f, BoardKindLabel, 1.2f);
        gShapeRenderer.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        title.drawTyped(TEXT_LEFT, 1.2f, 410.0f, 356.0f, BoardKindName, Timeline.getCount(kTiming_BoardKindName),
                         1, 1);
    }
}
#endif

INCLUDE_ASM("main/loadmodules", _GLOBAL_$I$formatLoadTime__FiPUs);

INCLUDE_ASM("main/loadmodules", func_00250000__9c2DRenderRC5tARGB);

INCLUDE_RODATA("main/loadmodules", _vt$17cRiderRankingLoad);

INCLUDE_RODATA("main/loadmodules", _vt$18cTrickTutorialLoad);

INCLUDE_RODATA("main/loadmodules", _vt$15cFELoadFromQuit);

INCLUDE_RODATA("main/loadmodules", _vt$9c2PFELoad);

INCLUDE_RODATA("main/loadmodules", _vt$9c1PFELoad);

INCLUDE_RODATA("main/loadmodules", _vt$12c2PTrackLoad);

INCLUDE_RODATA("main/loadmodules", _vt$12c1PTrackLoad);

INCLUDE_RODATA("main/loadmodules", _vt$10cFirstLoad);

INCLUDE_RODATA("main/loadmodules", _vt$17cFlakeSpinnerLoad);

INCLUDE_ASM("main/loadmodules", __tf17cRiderRankingLoad);

INCLUDE_ASM("main/loadmodules", __tf18cTrickTutorialLoad);

INCLUDE_ASM("main/loadmodules", __tf15cFELoadFromQuit);

INCLUDE_ASM("main/loadmodules", __tf9c2PFELoad);

INCLUDE_ASM("main/loadmodules", __tf9c1PFELoad);

INCLUDE_ASM("main/loadmodules", __tf12c2PTrackLoad);

INCLUDE_ASM("main/loadmodules", __tf12c1PTrackLoad);

INCLUDE_ASM("main/loadmodules", __tf10cFirstLoad);

INCLUDE_ASM("main/loadmodules", __tf17cFlakeSpinnerLoad);

INCLUDE_ASM("main/loadmodules", func_002502E8__FPvffiff);

// A second copy of cLoadModule's destructor (0x00181E48).
INCLUDE_ASM("main/loadmodules", func_00250300);

// The unit's .data, at the end of the file (doc/data_sections.md).
char kLoadScreenArchive[] = "data/textures/ps2load.big";
int gTwoPlayerLoadTexts[4] = { 0 };
// Nothing refers to these.
int D_00346408[2] = { 0 };

INCLUDE_ASM("main/loadmodules", func_00250328);

#ifdef SKIP_ASM
#include "math/vector.h"
#endif

INCLUDE_ASM("main/loadmodules", func_00250368__FPvi);

INCLUDE_ASM("main/loadmodules", func_00250388__FPv);

INCLUDE_ASM("main/loadmodules", func_002503C8__FPv);

INCLUDE_ASM("main/loadmodules", func_00250408__FP6t4vectffff);

INCLUDE_ASM("main/loadmodules", func_00250420__Fv);
