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
#ifdef SKIP_ASM
#include "ui/overlaydefaults.h"
#include "ui/overlaycolours.h"
#include "render/2drender.h"
#endif


#ifdef SKIP_ASM
// Descriptive name: the table that LOCALE_getstr takes a text from.
inline cUnknownTextTable* getTexts()
{
    return static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable);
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
inline tRiderResult* getRecord(int pad)
{
    return gGameData.getResults()->getRecord(gGameData.findEntry(pad));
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
    if (time == 50000) {
        formatText(out, LOCALE_getstr(getTexts(), kOvDidNotFinish));
    } else if (time < 0) {
        formatText(out, LOCALE_getstr(getTexts(), kOvNotApplicable));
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

INCLUDE_ASM("main/loadmodules", __17cFlakeSpinnerLoad);
#ifdef SKIP_ASM
cFlakeSpinnerLoad::cFlakeSpinnerLoad()
    : Font0(MEMF_FROMTOP), Font1(MEMF_FROMTOP), PictureHandle(0), LoadingPicture(0), PictureBuffer(0), PictureList(0),
      NumPictures(0),
      ArePicturesLoaded(1)
{
    FadingIn = 0;
    PictureMan = cAppMan::TheAppMan->Pictures;
    Flake.Id = -1;
    FadeAlpha = 1.0f;
    Flake.X = 365.0f / 512.0f;
    Flake.H = 419.0f / 512.0f;
    Flake.Y = 359.0f / 512.0f;
    Flake.W = 407.0f / 512.0f;
    Seconds = 0.0f;
    FadeOutColour = tFloat4(1.0f, 0.0f, 0.0f, 0.0f);
    FadeInColour = tFloat4(1.0f, 0.0f, 0.0f, 0.0f);
}
#endif

INCLUDE_ASM("main/loadmodules", _$_17cFlakeSpinnerLoad);
#ifdef SKIP_ASM
cFlakeSpinnerLoad::~cFlakeSpinnerLoad()
{
    Font0.purge();
    Font1.purge();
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
        if (ASYNCFILE_getstatus(LoadHandle) != 1) {
            return 0;
        }
        void* data;
        ASYNCFILE_release(LoadHandle, &data, 0);
        Flake.Id = cAppMan::TheAppMan->GraphicsMan->AddTexture(SHAPE_locate(data, "map4"), "map4", GM_TEXTYPE_DYNAMIC);
        REAL__MEM_free(data);
        LoadHandle = ASYNCFILE_load("data/fonts/title.sfn", 0);
        LoadStage = kFlakeLoad_TitleFont;
        break;
    }
    case kFlakeLoad_TitleFont: {
        if (ASYNCFILE_getstatus(LoadHandle) != 1) {
            return 0;
        }
        void* data;
        cFont& font = Font1;
        ASYNCFILE_release(LoadHandle, &data, 0);
        font.linkFont(reinterpret_cast<const char*>(data), 0, 0);
        font.ScaleX = 1.25f;
        font.ScaleY = 1.0f;
        REAL__MEM_free(data);
        LoadHandle = ASYNCFILE_load("data/fonts/menu.sfn", 0);
        LoadStage = kFlakeLoad_MenuFont;
        break;
    }
    case kFlakeLoad_MenuFont: {
        if (ASYNCFILE_getstatus(LoadHandle) != 1) {
            return 0;
        }
        void* data;
        cFont& font = Font0;
        ASYNCFILE_release(LoadHandle, &data, 0);
        font.linkFont(reinterpret_cast<const char*>(data), 0, 0);
        font.ScaleX = 1.25f;
        font.ScaleY = 1.0f;
        REAL__MEM_free(data);
        startLoad();
        LoadStage = kFlakeLoad_Pictures;
        break;
    }
    case kFlakeLoad_Pictures:
        if (!ArePicturesLoaded) {
            if (PictureHandle) {
                if (ASYNCFILE_getstatus(PictureHandle) != 1) {
                    return 0;
                }
                void* data = 0;
                int size = 0;
                bool owned = true;
                ASYNCFILE_release(PictureHandle, &data, &size);
                if (REAL__unpacksize(data)) {
                    owned = false;
                    REAL__unpack_wrapper_(data, PictureBuffer);
                    REAL__MEM_free(data);
                    data = PictureBuffer;
                }
                LoadingPicture->Texture =
                    cAppMan::TheAppMan->GraphicsMan->AddTexture(reinterpret_cast<const SHAPE*>(SHAPE_pointer(data, 0)),
                        LoadingPicture->Name, GM_TEXTYPE_DYNAMIC);
                LoadingPicture->IsLoaded = 1;
                if (owned) {
                    REAL__MEM_free(data);
                }
                LoadingPicture = 0;
                PictureHandle = 0;
            } else {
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
void cFlakeSpinnerLoad::openPictures(tLoadPicture* pictures, int count)
{
    PictureArchive.open(kLoadScreenArchive, MEMF_FROMTOP);
    PictureList = pictures;
    NumPictures = count;
    if (count) {
        char* buffer = static_cast<char*>(REAL__MEM_alloc("LoadPicDataBuffer", 0x11800, 0));
        if (buffer) {
            MEM_fill(buffer, 0xDEADC0ED, 0x11800);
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
        void* data = 0;
        ASYNCFILE_cancel(PictureHandle);
        ASYNCFILE_release(PictureHandle, &data, 0);
        REAL__MEM_free(data);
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

INCLUDE_ASM("main/loadmodules", drawProgressIcons__17cFlakeSpinnerLoadP12tSpinnerSloti);
#ifdef SKIP_ASM
void cFlakeSpinnerLoad::drawProgressIcons(tSpinnerSlot* slots, int progress)
{
    float steps[10] = {0.0f, 50.0f, 45.0f, 50.0f, 54.0f, 43.0f, 43.0f, 52.0f, 52.0f, 57.0f};
    float heights[10] = {430.0f, 422.0f, 419.0f, 415.0f, 406.0f, 410.0f, 413.0f, 418.0f, 426.0f, 430.0f};
    float scales[10] = {1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.9f, 0.8f, 0.8f, 0.9f};
    int count = progress > 10 ? 10 : progress;
    float x = 120.0f;
    for (int i = gGameData.Options.Settings.Language == kLanguageFrench; i < 10; i++) {
        x += steps[i];
        if (i >= count) {
            gShapeRenderer.Colour.A = 0.38f;
            gShapeRenderer.Colour.R = 1.0f;
            gShapeRenderer.Colour.G = 1.0f;
            gShapeRenderer.Colour.B = 1.0f;
        } else {
            gShapeRenderer.Colour.A = 1.0f;
            gShapeRenderer.Colour.R = 243.0f / 255.0f;
            gShapeRenderer.Colour.G = 216.0f / 255.0f;
            gShapeRenderer.Colour.B = 142.0f / 255.0f;
        }
        drawPictureScaled(&slots[6 + i], x, heights[i], 0, 1.0f, scales[i]);
    }
}
#endif

INCLUDE_ASM("main/loadmodules", drawPanel__17cFlakeSpinnerLoadP12tSpinnerSlotiffPCUsffi);
#ifdef SKIP_ASM
void cFlakeSpinnerLoad::drawPanel(tSpinnerSlot* slots, int texture, float x, float y, const unsigned short* text,
    float shade,
                                      float size, int context)
{
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    cFont& font = Font1;
    gShapeRenderer.setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
    gShapeRenderer.Colour.A *= shade;
    graphics->SetDrawLayer(context);
    graphics->SetTexture(texture, 0);
    gShapeRenderer.drawRect(x + 3.0f, y + 3.0f, 254.0f, 79.0f);
    gShapeRenderer.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    gShapeRenderer.Colour.A *= shade;
    graphics->SetDrawLayer(context + 1);
    gShapeRenderer.drawRect(x, y, 254.0f, 79.0f);
    graphics->SetDrawLayer(context + 3);
    gShapeRenderer.setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
    gShapeRenderer.Colour.A *= shade;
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

INCLUDE_ASM("main/loadmodules", drawBorder__17cFlakeSpinnerLoadP12tSpinnerSlot);
#ifdef SKIP_ASM
void cFlakeSpinnerLoad::drawBorder(tSpinnerSlot* slots)
{
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    tARGB white;
    white.A = 1.0f;
    white.R = 1.0f;
    white.G = 1.0f;
    white.B = 1.0f;
    gShapeRenderer.setColour(white);
    graphics->SetDrawLayer(5);
    float height = slots[3].ScaleY;
    drawPictureTiled(&slots[3], 0.0f, 480.0f - height - 80.0f + 18.0f, 700.0f, height + height, 0, 6.0f, 1.0f);
    drawPictureTiled(&slots[3], -57.0f, -76.0f, 700.0f, height + height, PICTURE_UPSIDE_DOWN, 6.0f, 1.0f);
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
        graphics->SetBlendMode(3);
        graphics->SetDepthMask(1);
        graphics->SetViewportOrthographic(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1000.0f);
        graphics->IdentityView();
        graphics->SetDrawLayer(4);
        static_cast<cPS2GraphicsMan*>(cAppMan::TheAppMan->GraphicsMan)->SetLastPictureWeight(0.0f);
        renderPictures();
        renderTexts();
        graphics->SetDrawLayer(9);
        gShapeRenderer.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        if (LoadStage == kFlakeLoad_Finish) {
            Font0.textShadowed(1.0f, 28.0f, 430.0f, LOCALE_getstr(getTexts(), kOVLoading));
        }
        if (FadeAlpha > 0.0f) {
            graphics->SetDrawLayer(19);
            graphics->SetTexture(-1, 0);
            const tFloat4& colour = FadingIn ? FadeInColour : FadeOutColour;
            gShapeRenderer.setColour(FadeAlpha, colour.Y, colour.Z, colour.W);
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
void cFlakeSpinnerLoad::drawFlake(float x, float value)
{
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    float width = fCos(value) * 45.0f;
    x -= 30.0f;
    x -= width * 0.5f;
    graphics->SetDrawLayer(10);
    gShapeRenderer.Colour.A = 1.0f;
    gShapeRenderer.Colour.R = 1.0f;
    gShapeRenderer.Colour.G = 1.0f;
    gShapeRenderer.Colour.B = 1.0f;
    drawPictureSized(&Flake, x, 420.5f, width, 45.0f, 0);
}
#endif

INCLUDE_ASM("main/loadmodules", drawBackdrop__17cFlakeSpinnerLoadP12tSpinnerSlot);
#ifdef SKIP_ASM
void cFlakeSpinnerLoad::drawBackdrop(tSpinnerSlot* slots)
{
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    float width = slots[24].ScaleX;
    float height = slots[24].ScaleY;
    float right = 640.0f - width;
    graphics->SetTexture(-1, 0);
    graphics->SetDrawLayer(4);
    gShapeRenderer.setColour(tARGB(1.0f, 1.519f, 1.162f, 0.169f));
    gShapeRenderer.drawRect(0.0f, 0.0f, 640.0f, 480.0f);
    graphics->SetDrawLayer(6);
    gShapeRenderer.setColour(1.0f, 0.0f, 0.0f, 0.0f);
    float x = 0.0f;
    float y = 0.0f;
    for (int i = 0; i < 2; i++) {
        graphics->SetTexture(-1, 0);
        gShapeRenderer.drawRect(x, y, 640.0f, 80.0f - height);
        gShapeRenderer.drawRect(x, y + 80.0f - height, 120.0f, height);
        drawPictureScaled(&slots[24], x + 120.0f, y + 80.0f - height, PICTURE_UPSIDE_DOWN, 1.0f, 1.0f);
        graphics->SetTexture(-1, 0);
        gShapeRenderer.drawRect(x + 120.0f + width, y + 80.0f - height, 400.0f - width, height);
        drawPictureScaled(&slots[24], x + 520.0f, y + 80.0f - height, PICTURE_UPSIDE_DOWN, 1.0f, 1.0f);
        graphics->SetTexture(-1, 0);
        gShapeRenderer.drawRect(x + 520.0f + width, y + 80.0f - height, right - 520.0f - width, height);
        drawPictureScaled(&slots[23], x + right, y + 80.0f - height, PICTURE_UPSIDE_DOWN, 1.0f, 1.0f);
        x += 8.0f;
        y += 8.0f;
        gShapeRenderer.setColour(0.4f, 0.0f, 0.0f, 0.0f);
    }
    x = 0.0f;
    y = 0.0f;
    gShapeRenderer.setColour(1.0f, 0.0f, 0.0f, 0.0f);
    for (int i = 0; i < 2; i++) {
        graphics->SetTexture(-1, 0);
        gShapeRenderer.drawRect(x, y + 400.0f, 120.0f, height);
        drawPictureScaled(&slots[24], x + 120.0f, y + 400.0f, 0, 1.0f, 1.0f);
        graphics->SetTexture(-1, 0);
        gShapeRenderer.drawRect(x + 120.0f + width, y + 400.0f, 400.0f - width, height);
        drawPictureScaled(&slots[24], x + 520.0f, y + 400.0f, 0, 1.0f, 1.0f);
        graphics->SetTexture(-1, 0);
        gShapeRenderer.drawRect(x + 520.0f + width, y + 400.0f, right - 520.0f - width, height);
        drawPictureScaled(&slots[23], x + right, y + 400.0f, 0, 1.0f, 1.0f);
        graphics->SetTexture(-1, 0);
        gShapeRenderer.drawRect(x, y + 400.0f + height, 640.0f, 80.0f - height);
        x += 8.0f;
        y -= 8.0f;
        gShapeRenderer.setColour(0.4f, 0.0f, 0.0f, 0.0f);
    }
    gShapeRenderer.setColour(0.3f, 1.0f, 1.0f, 1.0f);
    graphics->SetTexture(-1, 0);
    graphics->SetDrawLayer(7);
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
    FadeOutColour = tFloat4(1.0f, 0.0f, 0.0f, 0.0f);
    FadeInColour = tFloat4(1.0f, 0.0f, 0.0f, 0.0f);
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
    if (ASYNCFILE_getstatus(LoadHandle) == 1) {
        void* data;
        ASYNCFILE_release(LoadHandle, &data, 0);
        SplashTexture =
            cAppMan::TheAppMan->GraphicsMan->AddTexture(static_cast<SHAPE*>(SHAPE_pointer(data, 0)), "spla",
                GM_TEXTYPE_DYNAMIC);
        REAL__MEM_free(data);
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
        tARGB white;
        white.A = 1.0f;
        white.R = 1.0f;
        white.G = 1.0f;
        white.B = 1.0f;
        gShapeRenderer.setColour(white);
        graphics->SetTextureClamp(1, 0);
        gShapeRenderer.drawRect(0.0f, 0.0f, 640.0f, 480.0f);
        graphics->SetTextureClamp(0, 0);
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
    FadeOutColour = tFloat4(1.0f, 0.0f, 0.0f, 0.0f);
    FadeInColour = tFloat4(1.0f, 0.0f, 0.0f, 0.0f);
    for (int i = 0; i < 28; i++) {
        Slots[i].Id = -1;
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
    PictureMan->loadLoadingPictures(0x2CC, 1);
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
// Descriptive name: sets the 28 pictures every loading screen draws. Each screen class has its own Slots, at an offset
// of its own. The template form is an inference from the seven functions that call it: retail addresses the pictures
// from the screen, and a function that takes the slots keeps a pointer to them (96.8%). A picture's corners are in
// 512ths of its texture.
template <class tScreen>
static inline void setSpinnerSlots(tScreen* screen, const cPictureMan* textures)
{
    screen->Slots[0].Id = textures->TextureIds[0];
    screen->Slots[0].X = 1.0f / 512.0f;
    screen->Slots[0].H = 227.0f / 512.0f;
    screen->Slots[0].Y = 1.0f / 512.0f;
    screen->Slots[0].W = 355.0f / 512.0f;
    screen->Slots[0].ScaleX = 178.0f;
    screen->Slots[0].ScaleY = 114.0f;
    screen->Slots[1].Id = textures->TextureIds[0];
    screen->Slots[1].X = 387.0f / 512.0f;
    screen->Slots[1].H = 511.0f / 512.0f;
    screen->Slots[1].Y = 133.0f / 512.0f;
    screen->Slots[1].W = 449.0f / 512.0f;
    screen->Slots[1].ScaleX = 159.0f;
    screen->Slots[1].ScaleY = 63.0f;
    screen->Slots[2].Id = textures->TextureIds[0];
    screen->Slots[2].X = 11.0f / 512.0f;
    screen->Slots[2].H = 71.0f / 512.0f;
    screen->Slots[2].Y = 441.0f / 512.0f;
    screen->Slots[2].W = 505.0f / 512.0f;
    screen->Slots[2].ScaleX = 33.0f;
    screen->Slots[2].ScaleY = 31.0f;
    screen->Slots[3].Id = textures->TextureIds[0];
    screen->Slots[3].X = 299.0f / 512.0f;
    screen->Slots[3].H = 511.0f / 512.0f;
    screen->Slots[3].Y = 1.0f / 512.0f;
    screen->Slots[3].W = 129.0f / 512.0f;
    screen->Slots[3].ScaleX = 65.0f;
    screen->Slots[3].ScaleY = 107.0f;
    screen->Slots[4].Id = textures->TextureIds[0];
    screen->Slots[4].X = 309.0f / 512.0f;
    screen->Slots[4].H = 347.0f / 512.0f;
    screen->Slots[4].Y = 245.0f / 512.0f;
    screen->Slots[4].W = 281.0f / 512.0f;
    screen->Slots[4].ScaleX = 19.0f;
    screen->Slots[4].ScaleY = 20.0f;
    screen->Slots[5].Id = textures->TextureIds[0];
    screen->Slots[5].X = 307.0f / 512.0f;
    screen->Slots[5].H = 355.0f / 512.0f;
    screen->Slots[5].Y = 155.0f / 512.0f;
    screen->Slots[5].W = 199.0f / 512.0f;
    screen->Slots[5].ScaleX = 23.0f;
    screen->Slots[5].ScaleY = 25.0f;
    screen->Slots[6].Id = textures->TextureIds[1];
    screen->Slots[6].X = 323.0f / 512.0f;
    screen->Slots[6].H = 375.0f / 512.0f;
    screen->Slots[6].Y = 13.0f / 512.0f;
    screen->Slots[6].W = 89.0f / 512.0f;
    screen->Slots[6].ScaleX = 39.0f;
    screen->Slots[6].ScaleY = 27.0f;
    screen->Slots[7].Id = textures->TextureIds[1];
    screen->Slots[7].X = 317.0f / 512.0f;
    screen->Slots[7].H = 371.0f / 512.0f;
    screen->Slots[7].Y = 113.0f / 512.0f;
    screen->Slots[7].W = 173.0f / 512.0f;
    screen->Slots[7].ScaleX = 31.0f;
    screen->Slots[7].ScaleY = 28.0f;
    screen->Slots[8].Id = textures->TextureIds[1];
    screen->Slots[8].X = 323.0f / 512.0f;
    screen->Slots[8].H = 377.0f / 512.0f;
    screen->Slots[8].Y = 197.0f / 512.0f;
    screen->Slots[8].W = 277.0f / 512.0f;
    screen->Slots[8].ScaleX = 41.0f;
    screen->Slots[8].ScaleY = 28.0f;
    screen->Slots[9].Id = textures->TextureIds[1];
    screen->Slots[9].X = 325.0f / 512.0f;
    screen->Slots[9].H = 373.0f / 512.0f;
    screen->Slots[9].Y = 309.0f / 512.0f;
    screen->Slots[9].W = 395.0f / 512.0f;
    screen->Slots[9].ScaleX = 44.0f;
    screen->Slots[9].ScaleY = 25.0f;
    screen->Slots[10].Id = textures->TextureIds[1];
    screen->Slots[10].X = 307.0f / 512.0f;
    screen->Slots[10].H = 395.0f / 512.0f;
    screen->Slots[10].Y = 419.0f / 512.0f;
    screen->Slots[10].W = 483.0f / 512.0f;
    screen->Slots[10].ScaleX = 33.0f;
    screen->Slots[10].ScaleY = 45.0f;
    screen->Slots[11].Id = textures->TextureIds[1];
    screen->Slots[11].X = 385.0f / 512.0f;
    screen->Slots[11].H = 461.0f / 512.0f;
    screen->Slots[11].Y = 23.0f / 512.0f;
    screen->Slots[11].W = 73.0f / 512.0f;
    screen->Slots[11].ScaleX = 26.0f;
    screen->Slots[11].ScaleY = 39.0f;
    screen->Slots[12].Id = textures->TextureIds[1];
    screen->Slots[12].X = 389.0f / 512.0f;
    screen->Slots[12].H = 483.0f / 512.0f;
    screen->Slots[12].Y = 109.0f / 512.0f;
    screen->Slots[12].W = 185.0f / 512.0f;
    screen->Slots[12].ScaleX = 39.0f;
    screen->Slots[12].ScaleY = 48.0f;
    screen->Slots[13].Id = textures->TextureIds[1];
    screen->Slots[13].X = 391.0f / 512.0f;
    screen->Slots[13].H = 489.0f / 512.0f;
    screen->Slots[13].Y = 213.0f / 512.0f;
    screen->Slots[13].W = 291.0f / 512.0f;
    screen->Slots[13].ScaleX = 40.0f;
    screen->Slots[13].ScaleY = 50.0f;
    screen->Slots[14].Id = textures->TextureIds[1];
    screen->Slots[14].X = 407.0f / 512.0f;
    screen->Slots[14].H = 503.0f / 512.0f;
    screen->Slots[14].Y = 305.0f / 512.0f;
    screen->Slots[14].W = 397.0f / 512.0f;
    screen->Slots[14].ScaleX = 47.0f;
    screen->Slots[14].ScaleY = 49.0f;
    screen->Slots[15].Id = textures->TextureIds[1];
    screen->Slots[15].X = 411.0f / 512.0f;
    screen->Slots[15].H = 497.0f / 512.0f;
    screen->Slots[15].Y = 419.0f / 512.0f;
    screen->Slots[15].W = 485.0f / 512.0f;
    screen->Slots[15].ScaleX = 34.0f;
    screen->Slots[15].ScaleY = 44.0f;
    screen->Slots[16].Id = textures->TextureIds[1];
    screen->Slots[16].X = 5.0f / 512.0f;
    screen->Slots[16].H = 311.0f / 512.0f;
    screen->Slots[16].Y = 3.0f / 512.0f;
    screen->Slots[16].W = 513.0f / 512.0f;
    screen->Slots[16].ScaleX = 256.0f;
    screen->Slots[16].ScaleY = 154.0f;
    screen->Slots[17].Id = textures->TextureIds[0];
    screen->Slots[17].X = 305.0f / 512.0f;
    screen->Slots[17].H = 325.0f / 512.0f;
    screen->Slots[17].Y = 479.0f / 512.0f;
    screen->Slots[17].W = 495.0f / 512.0f;
    screen->Slots[17].ScaleX = 9.0f;
    screen->Slots[17].ScaleY = 11.0f;
    screen->Slots[18].Id = textures->TextureIds[0];
    screen->Slots[18].X = 305.0f / 512.0f;
    screen->Slots[18].H = 325.0f / 512.0f;
    screen->Slots[18].Y = 497.0f / 512.0f;
    screen->Slots[18].W = 497.0f / 512.0f;
    screen->Slots[18].ScaleX = 1.0f;
    screen->Slots[18].ScaleY = 11.0f;
    screen->Slots[19].Id = textures->TextureIds[0];
    screen->Slots[19].X = 305.0f / 512.0f;
    screen->Slots[19].H = 325.0f / 512.0f;
    screen->Slots[19].Y = 499.0f / 512.0f;
    screen->Slots[19].W = 511.0f / 512.0f;
    screen->Slots[19].ScaleX = 7.0f;
    screen->Slots[19].ScaleY = 11.0f;
    screen->Slots[20].Id = textures->TextureIds[2];
    screen->Slots[20].X = 1.0f / 512.0f;
    screen->Slots[20].H = 371.0f / 512.0f;
    screen->Slots[20].Y = 1.0f / 512.0f;
    screen->Slots[20].W = 511.0f / 512.0f;
    screen->Slots[20].ScaleX = 256.0f;
    screen->Slots[20].ScaleY = 186.0f;
    screen->Slots[21].Id = textures->TextureIds[0];
    screen->Slots[21].X = 273.0f / 512.0f;
    screen->Slots[21].H = 367.0f / 512.0f;
    screen->Slots[21].Y = 295.0f / 512.0f;
    screen->Slots[21].W = 369.0f / 512.0f;
    screen->Slots[21].ScaleX = 38.0f;
    screen->Slots[21].ScaleY = 48.0f;
    screen->Slots[22].Id = textures->TextureIds[0];
    screen->Slots[22].X = 285.0f / 512.0f;
    screen->Slots[22].H = 359.0f / 512.0f;
    screen->Slots[22].Y = 371.0f / 512.0f;
    screen->Slots[22].W = 465.0f / 512.0f;
    screen->Slots[22].ScaleX = 48.0f;
    screen->Slots[22].ScaleY = 38.0f;
    screen->Slots[23].Id = textures->TextureIds[0];
    screen->Slots[23].X = 229.0f / 512.0f;
    screen->Slots[23].H = 275.0f / 512.0f;
    screen->Slots[23].Y = 451.0f / 512.0f;
    screen->Slots[23].W = 497.0f / 512.0f;
    screen->Slots[23].ScaleX = 24.0f;
    screen->Slots[23].ScaleY = 24.0f;
    screen->Slots[24].Id = textures->TextureIds[0];
    screen->Slots[24].X = 229.0f / 512.0f;
    screen->Slots[24].H = 275.0f / 512.0f;
    screen->Slots[24].Y = 397.0f / 512.0f;
    screen->Slots[24].W = 443.0f / 512.0f;
    screen->Slots[24].ScaleX = 24.0f;
    screen->Slots[24].ScaleY = 24.0f;
    screen->Slots[25].Id = textures->TextureIds[0];
    screen->Slots[25].X = 305.0f / 512.0f;
    screen->Slots[25].H = 325.0f / 512.0f;
    screen->Slots[25].Y = 495.0f / 512.0f;
    screen->Slots[25].W = 479.0f / 512.0f;
    screen->Slots[25].ScaleX = 9.0f;
    screen->Slots[25].ScaleY = 11.0f;
    screen->Slots[26].Id = textures->TextureIds[0];
    screen->Slots[26].X = 305.0f / 512.0f;
    screen->Slots[26].H = 325.0f / 512.0f;
    screen->Slots[26].Y = 497.0f / 512.0f;
    screen->Slots[26].W = 497.0f / 512.0f;
    screen->Slots[26].ScaleX = 1.0f;
    screen->Slots[26].ScaleY = 11.0f;
    screen->Slots[27].Id = textures->TextureIds[0];
    screen->Slots[27].X = 305.0f / 512.0f;
    screen->Slots[27].H = 325.0f / 512.0f;
    screen->Slots[27].Y = 511.0f / 512.0f;
    screen->Slots[27].W = 499.0f / 512.0f;
    screen->Slots[27].ScaleX = 7.0f;
    screen->Slots[27].ScaleY = 11.0f;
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
        copyText(Texts[0], LOCALE_getstr(getTexts(), kLOAD_practice));
        break;
    case kGameModePracticeRace:
    case kGameModePracticeShowoff:
    case kGameModePracticeTimedRace:
        copyText(Texts[0], LOCALE_getstr(getTexts(), kLOAD_singleevent));
        break;
    case kGameModeDemo:
    case kGameModeTest:
        return;
    default:
        copyText(Texts[0], LOCALE_getstr(getTexts(), kLOAD_worldcircuit));
        break;
    }
    switch (mode) {
    case kGameModeLesson:
        copyText(Texts[1], LOCALE_getstr(getTexts(), kLOAD_tricksubheading));
        break;
    case kGameModePracticeRace:
    case kGameModeCircuitRace:
        copyText(Texts[1], LOCALE_getstr(getTexts(), kLOAD_racesubheading));
        break;
    case kGameModePracticeTimedRace:
        copyText(Texts[1], LOCALE_getstr(getTexts(), kLOAD_timedracesubheading));
        break;
    case kGameModePracticeShowoff:
    case kGameModeCircuitShowoff:
        copyText(Texts[1], LOCALE_getstr(getTexts(), kLOAD_showoffsubheading));
        break;
    default:
        copyText(Texts[1], LOCALE_getstr(getTexts(), kLOAD_freeridesubheading));
        break;
    }
    copyText(Texts[2], LOCALE_getstr(getTexts(), gGameData.getTrackNameId(getLoadTrack())));
    int rider = gGameData.getRiderId(gGameData.getSlotId(0));
    copyText(Texts[3], LOCALE_getstr(getTexts(), kLOAD_difficulty));
    copyText(Texts[4], LOCALE_getstr(getTexts(), kLOAD_location));
    copyText(Texts[5], LOCALE_getstr(getTexts(), kLOAD_verticaldrop));
    copyText(Texts[6], LOCALE_getstr(getTexts(), kLOAD_length));
    copyText(Texts[7], LOCALE_getstr(getTexts(), kLOAD_rider));
    copyText(Texts[8], LOCALE_getstr(getTexts(), kLOAD_ranking));
    copyText(Texts[9], LOCALE_getstr(getTexts(), kLOAD_trickchapter));
    copyText(Texts[10], LOCALE_getstr(getTexts(), kLOAD_currentmedal));
    copyText(Texts[11], gGameData.getDifficultyText(getLoadTrack()));
    copyText(Texts[12], gGameData.getLocationText(getLoadTrack()));
    copyText(Texts[13], gGameData.getVerticalDropText(getLoadTrack()));
    copyText(Texts[14], gGameData.getLengthText(getLoadTrack()));
    widenText(Texts[15], getRiderName(rider));
    copyText(Texts[16], gGameData.getRankText(gGameData.getSlotId(0)));
    int chapters = countChapters(0);
    if (chapters == 6) {
        formatText(Texts[17], LOCALE_getstr(getTexts(), kTrickBookChapterCompleted));
    } else {
        usprintf(Texts[17], "%d", chapters + 1);
    }
    switch (gGameData.getMedal(mode, getLoadTrack())) {
    case kMedalGold:
        copyText(Texts[18], LOCALE_getstr(getTexts(), kMEDAL_gold_camelcaps));
        break;
    case kMedalSilver:
        copyText(Texts[18], LOCALE_getstr(getTexts(), kMEDAL_silver_camelcaps));
        break;
    case kMedalBronze:
        copyText(Texts[18], LOCALE_getstr(getTexts(), kMEDAL_bronze_camelcaps));
        break;
    default:
        copyText(Texts[18], LOCALE_getstr(getTexts(), kMEDAL_none_camelcaps));
        break;
    }
    Timeline.addRecord(1, 1, 2, TIMELINE_UP, 0, textLength(Texts[0]));
    Timeline.addRecord(2, 1, 70, TIMELINE_LINE, 0, 1000);
    Timeline.addRecord(19, 1, 1, TIMELINE_UP, 0, 130);
    Timeline.addRecord(4, 1, 70, TIMELINE_LINE, 0, 1000);
    Timeline.addRecord(17, 1, 2, TIMELINE_UP, 0, textLength(Texts[18]) + 60);
    Timeline.addRecord(5, 2, 2, TIMELINE_UP, 0, textLength(Texts[2]));
    Timeline.addRecord(6, 2, 60, TIMELINE_LINE, 0, 1000);
    Timeline.addRecord(7, 3, 50, TIMELINE_WAVE, 400, 1000);
    Timeline.addRecord(8, 3, 70, TIMELINE_LINE, 0, 1000);
    Timeline.addRecord(9, 3, 2, TIMELINE_UP, 0, textLength(Texts[11]) + 20);
    Timeline.addRecord(10, 4, 2, TIMELINE_UP, 0, textLength(Texts[12]) + 20);
    Timeline.addRecord(11, 5, 2, TIMELINE_UP, 0, textLength(Texts[13]) + 20);
    Timeline.addRecord(12, 6, 2, TIMELINE_UP, 0, textLength(Texts[14]) + 20);
    Timeline.addRecord(13, 7, 50, TIMELINE_LINE, 0, 1000);
    Timeline.addRecord(14, 7, 2, TIMELINE_UP, 0, textLength(Texts[15]) + 20);
    Timeline.addRecord(15, 8, 2, TIMELINE_UP, 0, textLength(Texts[16]) + 20);
    Timeline.addRecord(16, 9, 2, TIMELINE_UP, 0, textLength(Texts[17]) + 20);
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
    if (cAppMan::TheAppMan->LoadStep >= 8) {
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
    float scale = 80.0f / Slots[1].ScaleY;
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    if (HasTextures) {
        drawBackdrop(Slots);
        drawBorder(Slots);
        for (int i = 0; i < 3; i++) {
            tLoadPicture* picture = &Pictures[i];
            if (picture->IsLoaded == 1) {
                switch (i) {
                case 0:
                    drawPanel(Slots, picture->Texture, 23.0f, 100.0f, Texts[1], Timeline.getValue(4), 208.0f, 7);
                    break;
                case 1:
                    drawPanel(Slots, picture->Texture, 23.0f, 199.0f, 0, Timeline.getValue(8), 162.0f, 7);
                    break;
                case 2:
                    drawPanel(Slots, picture->Texture, 23.0f, 300.0f, 0, Timeline.getValue(13), 192.0f, 7);
                    break;
                }
            }
        }
        graphics->SetDrawLayer(8);
        gShapeRenderer.setColour(1.0f, 0.45f, 0.45f, 0.45f);
        gShapeRenderer.Colour.A *= Timeline.getValue(6);
        drawPictureScaled(&Slots[1], 320.0f, 0.0f, 0, 1.8f, scale);
        float width = Slots[1].ScaleX * 1.8f;
        float height = Slots[1].ScaleY * scale;
        graphics->SetDrawLayer(9);
        gShapeRenderer.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        float size = Timeline.getValue(7);
        if (getLoadTrack() != kVenueUntracked) {
            drawPictureScaled(&Slots[2], width * gGameData.getMapX(getLoadTrack()) + 320.0f,
                          height * gGameData.getMapY(getLoadTrack()) + 0.0f, PICTURE_CENTRED, size, size);
        }
        graphics->SetDrawLayer(8);
        gShapeRenderer.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        gShapeRenderer.Colour.A *= Timeline.getValue(2);
        if (mode == kGameModeCircuitRace || mode == kGameModeCircuitShowoff) {
            drawPictureScaled(&Slots[0], 10.0f, 0.0f, 0, 0.9f, 0.9f);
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
    cAppMan::TheAppMan->GraphicsMan->SetDrawLayer(10);
    cTextPrinter title;
    cCursorTextPrinter line;
    title.setFont(&Font1);
    title.setSound(1);
    line.setFont(&Font0);
    line.setSound(1);
    if (mode == kGameModeCircuitRace || mode == kGameModeCircuitShowoff) {
        gShapeRenderer.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        Font1.textShadowed(1.1f, 15.0f, 25.0f, LOCALE_getstr(getTexts(), kLOAD_world));
        Font1.textShadowed(1.1f, 46.0f, 54.0f, LOCALE_getstr(getTexts(), kLOAD_circuit));
    } else {
        gShapeRenderer.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        title.drawTyped(TEXT_LEFT, 1.2f, 30.0f, 30.0f, Texts[0], Timeline.getCount(1), 0, 1);
    }
    gShapeRenderer.setColour(tARGB(1.0f, 0.537f, 0.773f, 0.827f));
    title.drawTyped(TEXT_LEFT, 0.8f, 395.0f, 30.0f, Texts[2], Timeline.getCount(5), 0, 1);
    gShapeRenderer.setColour(1.0f, 0.0f, 0.0f, 0.0f);
    float y = 186.0f;
    Font0.righttext(460.0f, y, Texts[3], 1.16f);
    y += 26.0f;
    Font0.righttext(460.0f, y, Texts[4], 1.16f);
    y += 26.0f;
    Font0.righttext(460.0f, y, Texts[5], 1.16f);
    y += 26.0f;
    Font0.righttext(460.0f, y, Texts[6], 1.16f);
    y += 39.0f;
    Font0.righttext(460.0f, y, Texts[7], 1.16f);
    y += 26.0f;
    Font0.righttext(460.0f, y, Texts[8], 1.16f);
    y += 26.0f;
    Font0.righttext(460.0f, y, Texts[9], 1.16f);
    if (mode == kGameModeCircuitRace || mode == kGameModeCircuitShowoff) {
        Font0.righttext(460.0f, 131.0f, Texts[10], 1.16f);
        line.drawTypedWithCursor(TEXT_LEFT, 1.16f, 475.0f, 131.0f, Texts[18], Timeline.getCount(17), 0,
                                 Timeline.Step == 1);
    }
    y = 186.0f;
    line.drawTypedWithCursor(TEXT_LEFT, 1.16f, 475.0f, y, Texts[11], Timeline.getCount(9), 0, Timeline.Step == 3);
    y += 26.0f;
    line.drawTypedWithCursor(TEXT_LEFT, 1.16f, 475.0f, y, Texts[12], Timeline.getCount(10), 0, Timeline.Step == 4);
    y += 26.0f;
    line.drawTypedWithCursor(TEXT_LEFT, 1.16f, 475.0f, y, Texts[13], Timeline.getCount(11), 0, Timeline.Step == 5);
    y += 26.0f;
    line.drawTypedWithCursor(TEXT_LEFT, 1.16f, 475.0f, y, Texts[14], Timeline.getCount(12), 0, Timeline.Step == 6);
    y += 39.0f;
    line.drawTypedWithCursor(TEXT_LEFT, 1.16f, 475.0f, y, Texts[15], Timeline.getCount(14), 0, Timeline.Step == 7);
    y += 26.0f;
    line.drawTypedWithCursor(TEXT_LEFT, 1.16f, 475.0f, y, Texts[16], Timeline.getCount(15), 0, Timeline.Step == 8);
    y += 26.0f;
    line.drawTypedWithCursor(TEXT_LEFT, 1.16f, 475.0f, y, Texts[17], Timeline.getCount(16), 0, Timeline.Step == 9);
}
#endif

INCLUDE_ASM("main/loadmodules", __12c2PTrackLoad);
#ifdef SKIP_ASM
c2PTrackLoad::c2PTrackLoad()
{
    FadeOutColour = tFloat4(1.0f, 0.0f, 0.0f, 0.0f);
    FadeInColour = tFloat4(1.0f, 0.0f, 0.0f, 0.0f);
    for (int i = 0; i < 28; i++) {
        Slots[i].Id = -1;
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
    PictureMan->loadLoadingPictures(0x2CC, 1);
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
        PictureMan->copyPicture(0xC7, 0x11);
        PictureMan->copyPicture(0xC6, 0x12);
        PictureMan->copyPicture(0xC5, 0x13);
        PictureMan->copyPicture(0xC4, 0x19);
        PictureMan->copyPicture(0xC3, 0x1A);
        PictureMan->copyPicture(0xC2, 0x1B);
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
        copyText(Texts[0], LOCALE_getstr(getTexts(), kLOAD_practice));
        break;
    case kGameModePracticeRace:
    case kGameModePracticeShowoff:
    case kGameModePracticeTimedRace:
        copyText(Texts[0], LOCALE_getstr(getTexts(), kLOAD_singleevent));
        break;
    case kGameModeDemo:
    case kGameModeTest:
        return;
    default:
        copyText(Texts[0], LOCALE_getstr(getTexts(), kLOAD_worldcircuit));
        break;
    }
    switch (mode) {
    case kGameModeLesson:
        copyText(Texts[1], LOCALE_getstr(getTexts(), kLOAD_tricksubheading));
        break;
    case kGameModePracticeRace:
    case kGameModeCircuitRace:
        copyText(Texts[1], LOCALE_getstr(getTexts(), kLOAD_racesubheading));
        break;
    case kGameModePracticeTimedRace:
        copyText(Texts[1], LOCALE_getstr(getTexts(), kLOAD_timedracesubheading));
        break;
    case kGameModePracticeShowoff:
    case kGameModeCircuitShowoff:
        copyText(Texts[1], LOCALE_getstr(getTexts(), kLOAD_showoffsubheading));
        break;
    default:
        copyText(Texts[1], LOCALE_getstr(getTexts(), kLOAD_freeridesubheading));
        break;
    }
    int rider0 = gGameData.getRiderId(gGameData.getSlotId(0));
    int rider1 = gGameData.getRiderId(gGameData.getSlotId(1));
    widenText(Texts[8], getRiderName(rider0));
    widenText(Texts[9], getRiderName(rider1));
    copyText(Texts[2], LOCALE_getstr(getTexts(), kLOAD_ranking));
    copyText(Texts[7], LOCALE_getstr(getTexts(), kLOAD_trickchapter));
    copyText(Texts[3], LOCALE_getstr(getTexts(), gTwoPlayerLoadTexts[0]));
    copyText(Texts[4], LOCALE_getstr(getTexts(), gTwoPlayerLoadTexts[1]));
    copyText(Texts[5], LOCALE_getstr(getTexts(), gTwoPlayerLoadTexts[2]));
    copyText(Texts[6], LOCALE_getstr(getTexts(), gTwoPlayerLoadTexts[3]));
    copyText(Texts[10], gGameData.getRankText(gGameData.getSlotId(0)));
    copyText(Texts[11], gGameData.getRankText(gGameData.getSlotId(1)));
    int chapters0 = countChapters(0);
    int chapters1 = countChapters(1);
    if (chapters0 == 6) {
        formatText(Texts[12], LOCALE_getstr(getTexts(), kTrickBookChapterCompleted));
    } else {
        usprintf(Texts[12], "%d", chapters0 + 1);
    }
    if (chapters1 == 6) {
        formatText(Texts[13], LOCALE_getstr(getTexts(), kTrickBookChapterCompleted));
    } else {
        usprintf(Texts[13], "%d", chapters1 + 1);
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
    if (cAppMan::TheAppMan->LoadStep >= 8) {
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
        tRiderStat stats[2][4];
        gGameData.getStats(gGameData.getSlotId(0), stats[0]);
        gGameData.getStats(gGameData.getSlotId(1), stats[1]);
        bar.setHeight(10.0f);
        float y = 237.0f;
        for (int i = 0; i < 4; i++) {
            bar.setEmptyPicture(0xC3);
            bar.setFilledPicture(0xC4);
            bar.setEndPicture(0xC2);
            bar.setDirection(1);
            float width = stats[0][i].Total * 3.75f;
            bar.setWidth(width);
            bar.Maximum = stats[0][i].Total;
            bar.setValue(stats[0][i].Current);
            bar.UpperLimit = static_cast<float>(stats[0][i].Current) + stats[0][i].BoardBonus;
            bar.setFilledTileUV(stats[0][i].Total, 1.0f);
            bar.setPosition(215.0f - width, y, 0.0f, 1.0f);
            bar.renderText();

            bar.setEmptyPicture(0xC6);
            bar.setFilledPicture(0xC7);
            bar.setEndPicture(0xC5);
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
        for (int i = 0; i < 2; i++) {
            tLoadPicture* picture = &Pictures[i];
            if (picture->IsLoaded == 1) {
                switch (i) {
                case 0:
                    drawPanel(Slots, picture->Texture, 23.0f, 100.0f, 0, 1.0f, 192.0f, 7);
                    break;
                case 1:
                    drawPanel(Slots, picture->Texture, 360.0f, 100.0f, 0, 1.0f, 192.0f, 7);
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
    cAppMan::TheAppMan->GraphicsMan->SetDrawLayer(6);
    switch (mode) {
    case kGameModeDemo:
    case kGameModeTest:
        break;
    default:
        gShapeRenderer.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        Font1.text(30.0f, 30.0f, Texts[0], 1.2f);
        Font1.textExtent(Texts[0], 0, 1.2f);
        gShapeRenderer.setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        drawFadingLine(320.0f, 197.0f, 600.0f, 2.0f);
        Font1.centertext(320.0f, 205.0f, Texts[2], 0.7f);
        drawFadingLine(320.0f, 227.0f, 600.0f, 2.0f);
        Font1.centertext(320.0f, 235.0f, Texts[3], 0.7f);
        Font1.centertext(320.0f, 255.0f, Texts[4], 0.7f);
        Font1.centertext(320.0f, 275.0f, Texts[5], 0.7f);
        Font1.centertext(320.0f, 295.0f, Texts[6], 0.7f);
        drawFadingLine(320.0f, 317.0f, 600.0f, 2.0f);
        Font1.centertext(320.0f, 325.0f, Texts[7], 0.7f);
        drawFadingLine(320.0f, 347.0f, 600.0f, 2.0f);
        gShapeRenderer.setColour(1.0f, 0.0f, 0.0f, 0.0f);
        Font0.centertext(140.0f, 205.0f, Texts[10], 1.0f);
        Font0.centertext(140.0f, 325.0f, Texts[12], 1.0f);
        Font0.centertext(490.0f, 205.0f, Texts[11], 1.0f);
        Font0.centertext(490.0f, 325.0f, Texts[13], 1.0f);
        break;
    }
}
#endif

INCLUDE_ASM("main/loadmodules", __9c1PFELoad);
#ifdef SKIP_ASM
c1PFELoad::c1PFELoad()
{
    FadeOutColour = tFloat4(1.0f, 0.0f, 0.0f, 0.0f);
    FadeInColour = tFloat4(1.0f, 0.0f, 0.0f, 0.0f);
    for (int i = 0; i < 28; i++) {
        Slots[i].Id = -1;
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
    PictureMan->loadLoadingPictures(0x2CC, 1);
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
    tRiderResult* record = getRecord(0);
    switch (getMode(&gGameData.Roster)) {
    case kGameModePracticeFreeride:
        copyText(Texts[0], LOCALE_getstr(getTexts(), kLOAD_FreerideSummary));
        break;
    case kGameModePracticeRace:
    case kGameModePracticeShowoff:
    case kGameModePracticeTimedRace:
        copyText(Texts[0], LOCALE_getstr(getTexts(), kLOAD_SingleEventSummary));
        break;
    case kGameModeCircuitRace:
    case kGameModeCircuitShowoff:
        copyText(Texts[0], LOCALE_getstr(getTexts(), kLOAD_WorldCircuitSummary));
        break;
    }
    switch (gGameData.Roster.Mode) {
    case kGameModeLesson:
        copyText(Texts[1], LOCALE_getstr(getTexts(), kLOAD_tricksubheading));
        break;
    case kGameModePracticeRace:
    case kGameModeCircuitRace:
        copyText(Texts[1], LOCALE_getstr(getTexts(), kLOAD_racesubheading));
        break;
    case kGameModePracticeTimedRace:
        copyText(Texts[1], LOCALE_getstr(getTexts(), kLOAD_timedracesubheading));
        break;
    case kGameModePracticeShowoff:
    case kGameModeCircuitShowoff:
        copyText(Texts[1], LOCALE_getstr(getTexts(), kLOAD_showoffsubheading));
        break;
    default:
        copyText(Texts[1], LOCALE_getstr(getTexts(), kLOAD_freeridesubheading));
        break;
    }
    copyText(Texts[2], LOCALE_getstr(getTexts(), gGameData.getTrackNameId(gGameData.Roster.Course)));
    copyText(Texts[3], LOCALE_getstr(getTexts(), kLOAD_rider));
    copyText(Texts[5], LOCALE_getstr(getTexts(), kLOAD_trickchapter));
    copyText(Texts[4], LOCALE_getstr(getTexts(), kLOAD_ranking));
    copyText(Texts[6], LOCALE_getstr(getTexts(), kLOAD_knockdowns));
    copyText(Texts[7], LOCALE_getstr(getTexts(), kLOAD_wipeouts));
    copyText(Texts[8], LOCALE_getstr(getTexts(), kLOAD_tricks));
    copyText(Texts[9], LOCALE_getstr(getTexts(), kLOAD_ubertricks));
    copyText(Texts[10], LOCALE_getstr(getTexts(), kLOAD_longestair));
    copyText(Texts[11], LOCALE_getstr(getTexts(), kLOAD_longestgrab));
    copyText(Texts[12], LOCALE_getstr(getTexts(), kLOAD_longestrail));
    widenText(Texts[13], getRiderName(rider));
    copyText(Texts[14], gGameData.getRankText(gGameData.getSlotId(0)));
    int chapters0 = countChapters(0);
    if (chapters0 == 6) {
        formatText(Texts[15], LOCALE_getstr(getTexts(), kTrickBookChapterCompleted));
    } else {
        usprintf(Texts[15], "%d", chapters0 + 1);
    }
    usprintf(Texts[16], "%d", record->NumFrags);
    usprintf(Texts[17], "%d", record->NumWipeouts);
    usprintf(Texts[18], "%d", record->NumTricksLanded);
    usprintf(Texts[19], "%d", record->NumUberTricks);
    formatLoadTime(EA::Math::floatToInt(record->BiggestAirTime * 100.0f), Texts[20]);
    formatLoadTime(EA::Math::floatToInt(record->BiggestGrabTime * 100.0f), Texts[21]);
    formatLoadTime(EA::Math::floatToInt(record->BiggestRailTime * 100.0f), Texts[22]);
    Timeline.addRecord(1, 1, 1, TIMELINE_UP, 0, textLength(Texts[0]));
    Timeline.addRecord(2, 2, 1, TIMELINE_UP, 0, textLength(Texts[1]));
    Timeline.addRecord(3, 3, 1, TIMELINE_UP, 0, textLength(Texts[2]));
    Timeline.addRecord(4, 4, 70, TIMELINE_LINE, 0, 1000);
    Timeline.addRecord(5, 4, 1, TIMELINE_UP, 0, textLength(Texts[13]) + 8);
    Timeline.addRecord(6, 5, 1, TIMELINE_UP, 0, textLength(Texts[15]) + 8);
    Timeline.addRecord(7, 6, 1, TIMELINE_UP, 0, textLength(Texts[14]) + 8);
    Timeline.addRecord(8, 7, 1, TIMELINE_UP, 0, textLength(Texts[16]) + 8);
    Timeline.addRecord(9, 8, 1, TIMELINE_UP, 0, textLength(Texts[17]) + 8);
    Timeline.addRecord(10, 9, 1, TIMELINE_UP, 0, textLength(Texts[18]) + 8);
    Timeline.addRecord(11, 10, 1, TIMELINE_UP, 0, textLength(Texts[19]) + 8);
    Timeline.addRecord(12, 11, 1, TIMELINE_UP, 0, textLength(Texts[20]) + 8);
    Timeline.addRecord(13, 12, 1, TIMELINE_UP, 0, textLength(Texts[21]) + 8);
    Timeline.addRecord(14, 13, 1, TIMELINE_UP, 0, textLength(Texts[22]) + 60);
}
#endif

INCLUDE_ASM("main/loadmodules", update__9c1PFELoad);
#ifdef SKIP_ASM
void c1PFELoad::update()
{
    cFlakeSpinnerLoad::update();
    Timeline.update();
    if (cAppMan::TheAppMan->LoadStep >= 8) {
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
        graphics->SetDrawLayer(7);
        tARGB white;
        white.A = 1.0f;
        white.R = 1.0f;
        white.G = 1.0f;
        white.B = 1.0f;
        gShapeRenderer.setColour(white);
        drawPictureScaled(&Slots[16], 28.0f, 235.0f, PICTURE_CENTRED_Y, 1.15f, 1.15f);
        drawProgressIcons(Slots, cAppMan::TheAppMan->LoadStep);
    }
}
#endif

INCLUDE_ASM("main/loadmodules", renderTexts__9c1PFELoad);
#ifdef SKIP_ASM
void c1PFELoad::renderTexts()
{
    cAppMan::TheAppMan->GraphicsMan->SetDrawLayer(12);
    cTextPrinter title;
    cCursorTextPrinter line;
    title.setFont(&Font1);
    title.setSound(1);
    line.setFont(&Font0);
    line.setSound(1);
    gShapeRenderer.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
    title.drawTyped(TEXT_LEFT, 1.2f, 30.0f, 30.0f, Texts[0], Timeline.getCount(1), 0, 1);
    gShapeRenderer.setColour(1.0f, 0.0f, 0.0f, 0.0f);
    float y = 98.0f;
    Font0.righttext(460.0f, y, Texts[3], 1.16f);
    y += 26.0f;
    Font0.righttext(460.0f, y, Texts[5], 1.16f);
    y += 26.0f;
    Font0.righttext(460.0f, y, Texts[4], 1.16f);
    y += 40.0f;
    Font0.righttext(460.0f, y, Texts[6], 1.16f);
    y += 26.0f;
    Font0.righttext(460.0f, y, Texts[7], 1.16f);
    y += 26.0f;
    Font0.righttext(460.0f, y, Texts[8], 1.16f);
    y += 26.0f;
    Font0.righttext(460.0f, y, Texts[9], 1.16f);
    y += 40.0f;
    Font0.righttext(460.0f, y, Texts[10], 1.16f);
    y += 26.0f;
    Font0.righttext(460.0f, y, Texts[11], 1.16f);
    y += 26.0f;
    Font0.righttext(460.0f, y, Texts[12], 1.16f);
    y = 98.0f;
    line.drawTypedWithCursor(TEXT_LEFT, 1.16f, 475.0f, y, Texts[13], Timeline.getCount(5), 0, Timeline.Step == 4);
    y += 26.0f;
    line.drawTypedWithCursor(TEXT_LEFT, 1.16f, 475.0f, y, Texts[15], Timeline.getCount(6), 0, Timeline.Step == 5);
    y += 26.0f;
    line.drawTypedWithCursor(TEXT_LEFT, 1.16f, 475.0f, y, Texts[14], Timeline.getCount(7), 0, Timeline.Step == 6);
    y += 40.0f;
    line.drawTypedWithCursor(TEXT_LEFT, 1.16f, 475.0f, y, Texts[16], Timeline.getCount(8), 0, Timeline.Step == 7);
    y += 26.0f;
    line.drawTypedWithCursor(TEXT_LEFT, 1.16f, 475.0f, y, Texts[17], Timeline.getCount(9), 0, Timeline.Step == 8);
    y += 26.0f;
    line.drawTypedWithCursor(TEXT_LEFT, 1.16f, 475.0f, y, Texts[18], Timeline.getCount(10), 0, Timeline.Step == 9);
    y += 26.0f;
    line.drawTypedWithCursor(TEXT_LEFT, 1.16f, 475.0f, y, Texts[19], Timeline.getCount(11), 0, Timeline.Step == 10);
    y += 40.0f;
    line.drawTypedWithCursor(TEXT_LEFT, 1.16f, 475.0f, y, Texts[20], Timeline.getCount(12), 0, Timeline.Step == 11);
    y += 26.0f;
    line.drawTypedWithCursor(TEXT_LEFT, 1.16f, 475.0f, y, Texts[21], Timeline.getCount(13), 0, Timeline.Step == 12);
    y += 26.0f;
    line.drawTypedWithCursor(TEXT_LEFT, 1.16f, 475.0f, y, Texts[22], Timeline.getCount(14), 0, Timeline.Step == 13);
}
#endif

INCLUDE_ASM("main/loadmodules", __9c2PFELoad);
#ifdef SKIP_ASM
c2PFELoad::c2PFELoad()
{
    FadeOutColour = tFloat4(1.0f, 0.0f, 0.0f, 0.0f);
    FadeInColour = tFloat4(1.0f, 0.0f, 0.0f, 0.0f);
    for (int i = 0; i < 28; i++) {
        Slots[i].Id = -1;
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
    PictureMan->loadLoadingPictures(0x2CC, 1);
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
    tRiderResult* record0 = getRecord(0);
    tRiderResult* record1 = getRecord(1);
    switch (getMode(&gGameData.Roster)) {
    case kGameModePracticeFreeride:
        copyText(Texts[0], LOCALE_getstr(getTexts(), kLOAD_FreerideSummary));
        break;
    case kGameModePracticeRace:
    case kGameModePracticeShowoff:
    case kGameModePracticeTimedRace:
        copyText(Texts[0], LOCALE_getstr(getTexts(), kLOAD_SingleEventSummary));
        break;
    }
    switch (gGameData.Roster.Mode) {
    case kGameModeLesson:
        copyText(Texts[1], LOCALE_getstr(getTexts(), kLOAD_tricksubheading));
        break;
    case kGameModePracticeRace:
    case kGameModeCircuitRace:
        copyText(Texts[1], LOCALE_getstr(getTexts(), kLOAD_racesubheading));
        break;
    case kGameModePracticeTimedRace:
        copyText(Texts[1], LOCALE_getstr(getTexts(), kLOAD_racesubheading));
        break;
    case kGameModePracticeShowoff:
    case kGameModeCircuitShowoff:
        copyText(Texts[1], LOCALE_getstr(getTexts(), kLOAD_showoffsubheading));
        break;
    default:
        copyText(Texts[1], LOCALE_getstr(getTexts(), kLOAD_freeridesubheading));
        break;
    }
    copyText(Texts[2], LOCALE_getstr(getTexts(), gGameData.getTrackNameId(gGameData.Roster.Course)));
    copyText(Texts[3], LOCALE_getstr(getTexts(), kLOAD_rider));
    copyText(Texts[4], LOCALE_getstr(getTexts(), kLOAD_ranking));
    copyText(Texts[5], LOCALE_getstr(getTexts(), kLOAD_trickchapter));
    copyText(Texts[6], LOCALE_getstr(getTexts(), kLOAD_knockdowns));
    copyText(Texts[7], LOCALE_getstr(getTexts(), kLOAD_wipeouts));
    copyText(Texts[8], LOCALE_getstr(getTexts(), kLOAD_tricks));
    copyText(Texts[9], LOCALE_getstr(getTexts(), kLOAD_ubertricks));
    copyText(Texts[10], LOCALE_getstr(getTexts(), kLOAD_longestair));
    copyText(Texts[11], LOCALE_getstr(getTexts(), kLOAD_longestgrab));
    copyText(Texts[12], LOCALE_getstr(getTexts(), kLOAD_longestrail));
    widenText(Texts[13], getRiderName(rider0));
    copyText(Texts[14], gGameData.getRankText(gGameData.getSlotId(0)));
    int chapters0 = countChapters(0);
    if (chapters0 == 6) {
        formatText(Texts[15], LOCALE_getstr(getTexts(), kTrickBookChapterCompleted));
    } else {
        usprintf(Texts[15], "%d", chapters0 + 1);
    }
    usprintf(Texts[16], "%d", record0->NumFrags);
    usprintf(Texts[17], "%d", record0->NumWipeouts);
    usprintf(Texts[18], "%d", record0->NumTricksLanded);
    usprintf(Texts[19], "%d", record0->NumUberTricks);
    formatLoadTime(EA::Math::floatToInt(record0->BiggestAirTime * 100.0f), Texts[20]);
    formatLoadTime(EA::Math::floatToInt(record0->BiggestGrabTime * 100.0f), Texts[21]);
    formatLoadTime(EA::Math::floatToInt(record0->BiggestRailTime * 100.0f), Texts[22]);
    widenText(Texts[23], getRiderName(rider1));
    copyText(Texts[24], gGameData.getRankText(gGameData.getSlotId(1)));
    int chapters1 = countChapters(1);
    if (chapters1 == 6) {
        formatText(Texts[25], LOCALE_getstr(getTexts(), kTrickBookChapterCompleted));
    } else {
        usprintf(Texts[25], "%d", chapters1 + 1);
    }
    usprintf(Texts[26], "%d", record1->NumFrags);
    usprintf(Texts[27], "%d", record1->NumWipeouts);
    usprintf(Texts[28], "%d", record1->NumTricksLanded);
    usprintf(Texts[29], "%d", record1->NumUberTricks);
    formatLoadTime(EA::Math::floatToInt(record1->BiggestAirTime * 100.0f), Texts[30]);
    formatLoadTime(EA::Math::floatToInt(record1->BiggestGrabTime * 100.0f), Texts[31]);
    formatLoadTime(EA::Math::floatToInt(record1->BiggestRailTime * 100.0f), Texts[32]);
}
#endif

INCLUDE_ASM("main/loadmodules", update__9c2PFELoad);
#ifdef SKIP_ASM
void c2PFELoad::update()
{
    cFlakeSpinnerLoad::update();
    Timeline.update();
    if (cAppMan::TheAppMan->LoadStep >= 8) {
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
        tARGB white;
        white.A = 1.0f;
        white.R = 1.0f;
        white.G = 1.0f;
        white.B = 1.0f;
        gShapeRenderer.setColour(white);
        for (int i = 0; i < 2; i++) {
            tLoadPicture* picture = &Pictures[i];
            if (picture->IsLoaded == 1) {
                switch (i) {
                case 0:
                    drawPanel(Slots, picture->Texture, 23.0f, 100.0f, 0, 1.0f, 192.0f, 7);
                    break;
                case 1:
                    drawPanel(Slots, picture->Texture, 360.0f, 100.0f, 0, 1.0f, 192.0f, 7);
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
    cAppMan::TheAppMan->GraphicsMan->SetDrawLayer(12);
    gShapeRenderer.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
    Font1.textCentred(1.2f, 320.0f, 30.0f, Texts[0]);
    gShapeRenderer.setColour(1.0f, 0.0f, 0.0f, 0.0f);
    float y = 202.0f;
    Font0.centertext(320.0f, y, Texts[4], 1.16f);
    y += 26.0f;
    Font0.centertext(320.0f, y, Texts[5], 1.16f);
    y += 40.0f;
    Font0.centertext(320.0f, y, Texts[6], 1.16f);
    y += 26.0f;
    Font0.centertext(320.0f, y, Texts[7], 1.16f);
    y += 26.0f;
    Font0.centertext(320.0f, y, Texts[8], 1.16f);
    y += 26.0f;
    Font0.centertext(320.0f, y, Texts[9], 1.16f);
    y = 202.0f;
    Font0.righttext(210.0f, y, Texts[14], 1.16f);
    y += 26.0f;
    Font0.righttext(210.0f, y, Texts[15], 1.16f);
    y += 40.0f;
    Font0.righttext(210.0f, y, Texts[16], 1.16f);
    y += 26.0f;
    Font0.righttext(210.0f, y, Texts[17], 1.16f);
    y += 26.0f;
    Font0.righttext(210.0f, y, Texts[18], 1.16f);
    y += 26.0f;
    Font0.righttext(210.0f, y, Texts[19], 1.16f);
    y = 202.0f;
    Font0.text(430.0f, y, Texts[24], 1.16f);
    y += 26.0f;
    Font0.text(430.0f, y, Texts[25], 1.16f);
    y += 40.0f;
    Font0.text(430.0f, y, Texts[26], 1.16f);
    y += 26.0f;
    Font0.text(430.0f, y, Texts[27], 1.16f);
    y += 26.0f;
    Font0.text(430.0f, y, Texts[28], 1.16f);
    y += 26.0f;
    Font0.text(430.0f, y, Texts[29], 1.16f);
}
#endif

INCLUDE_ASM("main/loadmodules", __15cFELoadFromQuiti);
#ifdef SKIP_ASM
cFELoadFromQuit::cFELoadFromQuit(int anyHint)
{
    FadeOutColour = tFloat4(1.0f, 0.0f, 0.0f, 0.0f);
    FadeInColour = tFloat4(1.0f, 0.0f, 0.0f, 0.0f);
    AnyHint = anyHint;
    for (int i = 0; i < 28; i++) {
        Slots[i].Id = -1;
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
    PictureMan->loadLoadingPictures(0x2CC, 1);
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
void cFELoadFromQuit::setupTexts()
{
    copyText(Texts[0], LOCALE_getstr(getTexts(), kLOAD_hints));
    if (AnyHint) {
        do {
            Hint = BXrand() % 19;
        } while (Hint == 17);
    } else {
        int rankText = gGameData.getRankTextId(gGameData.getSlotId(0));
        if (rankText == kCharStatus8 || rankText == kCharStatus9) {
            do {
                Hint = BXrand() % 19;
            } while (Hint != 3 && Hint != 4 && Hint != 6 && Hint != 15);
        } else {
            do {
                Hint = BXrand() % 19;
            } while (Hint == 17);
        }
    }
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
    if (cAppMan::TheAppMan->LoadStep >= 8) {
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
        graphics->SetDrawLayer(7);
        tARGB white;
        white.A = 1.0f;
        white.R = 1.0f;
        white.G = 1.0f;
        white.B = 1.0f;
        gShapeRenderer.setColour(white);
        drawPictureScaled(&Slots[16], 28.0f, 235.0f, PICTURE_CENTRED_Y, 1.15f, 1.15f);
        drawProgressIcons(Slots, cAppMan::TheAppMan->LoadStep);
    }
}
#endif

INCLUDE_ASM("main/loadmodules", renderTexts__15cFELoadFromQuit);
#ifdef SKIP_ASM
void cFELoadFromQuit::renderTexts()
{
    cAppMan::TheAppMan->GraphicsMan->SetDrawLayer(12);
    cTextPrinter title;
    cCursorTextPrinter line;
    title.setFont(&Font1);
    title.setSound(1);
    line.setFont(&Font0);
    if (Timeline.Finished != 1) {
        line.setSound(1);
    }
    if (LoadStage == kFlakeLoad_Finish) {
        gShapeRenderer.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        Font1.textShadowed(1.2f, 30.0f, 27.0f, Texts[0]);
        float x = 320.0f;
        float left = 620.0f - Font0.textExtent(LOCALE_getstr(getTexts(), Hint * 2 + kHint00_title), 0, 1.2f);
        if (left < 320.0f) {
            x = left;
        }
        gShapeRenderer.setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        Font0.text(x, 127.0f, LOCALE_getstr(getTexts(), Hint * 2 + kHint00_title), 1.2f);
        cTextBlock& message = HintBox;
        message.setFont(&Font0);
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
    FadeOutColour = tFloat4(1.0f, 0.0f, 0.0f, 0.0f);
    FadeInColour = tFloat4(1.0f, 0.0f, 0.0f, 0.0f);
    for (int i = 0; i < 28; i++) {
        Slots[i].Id = -1;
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
    PictureMan->loadLoadingPictures(0x2CC, 1);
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
    copyText(Texts[0], LOCALE_getstr(getTexts(), kLOAD_TitleTrickTutorial));
}
#endif

INCLUDE_ASM("main/loadmodules", update__18cTrickTutorialLoad);
#ifdef SKIP_ASM
void cTrickTutorialLoad::update()
{
    cFlakeSpinnerLoad::update();
    Timeline.update();
    if (cAppMan::TheAppMan->LoadStep >= 8) {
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
        graphics->SetDrawLayer(7);
        tARGB white;
        white.A = 1.0f;
        white.R = 1.0f;
        white.G = 1.0f;
        white.B = 1.0f;
        gShapeRenderer.setColour(white);
        drawPictureScaled(&Slots[20], 320.0f, 240.0f, PICTURE_CENTRED, 1.1f, 1.1f);
        drawProgressIcons(Slots, cAppMan::TheAppMan->LoadStep);
    }
}
#endif

INCLUDE_ASM("main/loadmodules", renderTexts__18cTrickTutorialLoad);
#ifdef SKIP_ASM
void cTrickTutorialLoad::renderTexts()
{
    cAppMan::TheAppMan->GraphicsMan->SetDrawLayer(12);
    if (HasTextures) {
        gShapeRenderer.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        Font1.textCentred(1.4f, 320.0f, 25.0f, Texts[0]);
        gShapeRenderer.setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        if (gGameData.Options.Settings.PadConfigs[0] == 0) {
            Font0.centertext(320.0f, 374.0f, LOCALE_getstr(getTexts(), kLoadScr_controldefault), 1.0f);
        } else {
            Font0.centertext(320.0f, 374.0f, LOCALE_getstr(getTexts(), kLoadScr_controladvanced), 1.0f);
        }
        if (gGameData.Options.Settings.PadConfigs[0] == 0) {
            Font0.righttext(160.0f, 153.0f, LOCALE_getstr(getTexts(), kLD_DC_ud1), 1.0f);
            Font0.righttext(160.0f, 167.0f, LOCALE_getstr(getTexts(), kLD_DC_ud2), 1.0f);
            Font0.righttext(160.0f, 200.0f, LOCALE_getstr(getTexts(), kLD_DC_lr1), 1.0f);
            Font0.righttext(160.0f, 214.0f, LOCALE_getstr(getTexts(), kLD_DC_lr2), 1.0f);
            Font0.righttext(130.0f, 245.0f, LOCALE_getstr(getTexts(), kLD_DC_la_ud1), 0.85f);
            Font0.righttext(130.0f, 295.0f, LOCALE_getstr(getTexts(), kLD_DC_la_lr1), 1.0f);
            Font0.text(470.0f, 159.0f, LOCALE_getstr(getTexts(), kLD_PS2DC_buttonnofunction), 1.0f);
        } else {
            Font0.righttext(160.0f, 153.0f, LOCALE_getstr(getTexts(), kLD_PRO_ud1), 1.0f);
            Font0.righttext(160.0f, 167.0f, LOCALE_getstr(getTexts(), kLD_PRO_ud2), 1.0f);
            Font0.righttext(160.0f, 200.0f, LOCALE_getstr(getTexts(), kLD_PRO_lr1), 1.0f);
            Font0.righttext(160.0f, 214.0f, LOCALE_getstr(getTexts(), kLD_PRO_lr2), 1.0f);
            Font0.righttext(130.0f, 245.0f, LOCALE_getstr(getTexts(), kLD_PRO_la_ud1), 0.85f);
            Font0.righttext(130.0f, 259.0f, LOCALE_getstr(getTexts(), kLD_DC_la_ud2), 0.85f);
            Font0.righttext(130.0f, 295.0f, LOCALE_getstr(getTexts(), kLD_PRO_la_lr1), 1.0f);
            Font0.righttext(130.0f, 309.0f, LOCALE_getstr(getTexts(), kLD_DC_la_lr2), 1.0f);
            Font0.text(470.0f, 159.0f, LOCALE_getstr(getTexts(), kLD_PS2DC_buttontri), 1.0f);
        }
        drawPictureScaled(&Slots[21], 140.0f, 240.0f, 0, 0.72f, 0.72f);
        drawPictureScaled(&Slots[22], 140.0f, 290.0f, 0, 0.72f, 0.72f);
        Font0.text(190.0f, 125.0f, LOCALE_getstr(getTexts(), kLD_DC_trigger), 1.0f);
        Font0.text(360.0f, 125.0f, LOCALE_getstr(getTexts(), kLD_DC_trigger), 1.0f);
        Font0.righttext(310.0f, 320.0f, LOCALE_getstr(getTexts(), kLD_DC_select), 1.0f);
        Font0.text(330.0f, 320.0f, LOCALE_getstr(getTexts(), kLD_DC_start), 1.0f);
        Font0.text(470.0f, 228.0f, LOCALE_getstr(getTexts(), kLD_PS2DC_buttoncross), 1.0f);
        Font0.text(470.0f, 253.0f, LOCALE_getstr(getTexts(), kLD_PS2DC_buttonsquare), 0.85f);
        Font0.text(470.0f, 290.0f, LOCALE_getstr(getTexts(), kLD_DC_ra), 1.0f);
    }
}
#endif

INCLUDE_ASM("main/loadmodules", __17cRiderRankingLoad);
#ifdef SKIP_ASM
cRiderRankingLoad::cRiderRankingLoad()
{
    FadeOutColour = tFloat4(1.0f, 0.0f, 0.0f, 0.0f);
    FadeInColour = tFloat4(1.0f, 0.0f, 0.0f, 0.0f);
    for (int i = 0; i < 28; i++) {
        Slots[i].Id = -1;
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
    PictureMan->loadLoadingPictures(0x2CC, 1);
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
    int count = getPrizes(prizes);
    // The loop tests this as well, but retail has a separate path for no prizes (0x24F62C) next to the loop's own exit.
    if (count > 0) {
        for (int i = 0; i < count; i++) {
            if (prizes[i].Kind == PRIZE_KIND_BOARD) {
                board = prizes[i].Index;
                break;
            }
        }
    }
    copyText(Heading, LOCALE_getstr(getTexts(), kLoadBoard_congrats));
    copyText(Message, LOCALE_getstr(getTexts(), kLoadBoard_newmsg));
    copyText(RankLabel, LOCALE_getstr(getTexts(), kLoadBoard_titlerank));
    copyText(RankName, gGameData.getRankText(gGameData.getSlotId(0)));
    copyText(BoardLabel, LOCALE_getstr(getTexts(), kLoadBoard_titleboard));
    const tBoardInfo* info = &gBoardInfo[rider][board];
    widenText(BoardName, info->Name);
    copyText(BoardKindLabel, LOCALE_getstr(getTexts(), kLoadBoard_titleboardtype));
    if (info->Kind == kBoard_BX) {
        copyText(BoardKindName, LOCALE_getstr(getTexts(), kFEBX));
    } else if (info->Kind == kBoard_Freestyle) {
        copyText(BoardKindName, LOCALE_getstr(getTexts(), kFEFreestyle));
    } else if (info->Kind == kBoard_Alpine) {
        copyText(BoardKindName, LOCALE_getstr(getTexts(), kFEAlpine));
    }
    Timeline.addRecord(1, 1, 2, TIMELINE_UP, 0, textLength(Heading));
    Timeline.addRecord(2, 2, 1, TIMELINE_UP, 0, textLength(Message));
    Timeline.addRecord(3, 3, 2, TIMELINE_UP, 0, textLength(RankName) + 4);
    Timeline.addRecord(4, 4, 2, TIMELINE_UP, 0, textLength(BoardName) + 4);
    Timeline.addRecord(5, 5, 2, TIMELINE_UP, 0, textLength(BoardKindName) + 4);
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
        graphics->SetDrawLayer(8);
        tARGB white;
        white.A = 1.0f;
        white.R = 1.0f;
        white.G = 1.0f;
        white.B = 1.0f;
        gShapeRenderer.setColour(white);
        drawPictureScaled(&Slots[0], 10.0f, 0.0f, 0, 0.9f, 0.9f);
        tLoadPicture* picture = &Pictures[0];
        if (picture->IsLoaded == 1) {
            drawPanel(Slots, picture->Texture, 23.0f, 150.0f, 0, 1.0f, 192.0f, 7);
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
    title.setFont(&Font0);
    title.setSound(1);
    line.setFont(&Font0);
    line.setSound(1);
    if (LoadStage == kFlakeLoad_Finish) {
        graphics->SetDrawLayer(10);
        gShapeRenderer.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        Font1.textShadowed(1.1f, 15.0f, 25.0f, LOCALE_getstr(getTexts(), kLOAD_world));
        Font1.textShadowed(1.1f, 46.0f, 54.0f, LOCALE_getstr(getTexts(), kLOAD_circuit));
        gShapeRenderer.setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        title.drawTyped(TEXT_LEFT, 1.2f, 320.0f, 110.0f, Heading, Timeline.getCount(1), 0, 1);
        cTextBlock message;
        message.setFont(&Font0);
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
        message.draw(Timeline.getCount(2), 0);
        gShapeRenderer.setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        Font0.righttext(380.0f, 290.0f, RankLabel, 1.2f);
        gShapeRenderer.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        title.drawTyped(TEXT_LEFT, 1.2f, 410.0f, 290.0f, RankName, Timeline.getCount(3), 1, 1);
        gShapeRenderer.setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        Font0.righttext(380.0f, 323.0f, BoardLabel, 1.2f);
        gShapeRenderer.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        title.drawTyped(TEXT_LEFT, 1.2f, 410.0f, 323.0f, BoardName, Timeline.getCount(4), 1, 1);
        gShapeRenderer.setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        Font0.righttext(380.0f, 356.0f, BoardKindLabel, 1.2f);
        gShapeRenderer.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        title.drawTyped(TEXT_LEFT, 1.2f, 410.0f, 356.0f, BoardKindName, Timeline.getCount(5), 1, 1);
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
