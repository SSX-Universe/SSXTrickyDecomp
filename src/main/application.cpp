#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#include "ai/motionstates.h"
#include "bx/appman.h"
#include "render/pictureman.h"
#include "fe/fe3dscene.h"
#include "util/menu.h"
#include "main/memcard.h"
#include "sound/bxaudio.h"
#include "animation/bdrload.h"
#include "camera/camanimation.h"
#include "render/lightmangeneric.h"
#include "render/ps2bezierman.h"
#include "render/ps2lightman.h"
#include "render/ps2drawstate.h"
#include "main/game.h"
#include "visualfx/transitionman.h"
#endif
#include "realmem.h"
#include "file_stubs.h"
#include "filesys_internal.h"
#include "dmachan.h"
#include "filesys.h"
#include "render/font.h"
#include "stdio.h"
#include "synctask.h"
#include "ai/animbank.h"
#include "main/gamedata.h"
#include "main/loadmodules.h"
#include "main/startscreensingle.h"
#include "video/videomodule.h"
#include "sound/icepick/worldtriggermanager.h"
#include "render/ps2graphicsman.h"
#include "render/bxps2tex.h"
#ifdef SKIP_ASM
#include "ui/overlaydefaults.h"
#include "ui/overlaycolours.h"
#include "string.h"
#include "main/application.h"
#endif

void func_0017C1D0(void* text);

INCLUDE_RODATA("main/application", D_00385978);

INCLUDE_ASM("main/application", __12cApplicationP13cExecutionMan);
#ifdef SKIP_ASM
cApplication::cApplication(cExecutionMan* executionMan) : cAppMan(executionMan), AnimBigFile(0), CharModelBigFile(0),
    BoardModelBigFile(0), CharTextureBigFile(0), mAudioBigFile(0), mMusicBigFile(0),
      mSpeechBigFile(0)
{
    TextTable = 0;
    Unknown54 = 0;
    Unknown7C8 = 0;
    Unknown7C0 = true;
    Unknown7C4 = true;
    TitleFont = new ("Title Font", 0) cFont(0);
    MenuFont = new ("Menu Font", 0) cFont(0);
}
#endif

INCLUDE_ASM("main/application", func_0017B848__12cApplicationi);
#ifdef SKIP_ASM
void cApplication::func_0017B848(int index)
{
    char* path = Unknown64.getPath(index);
    if (func_002FD260(path)) {
        Unknown698.open(path, 0x10);
    }
}
#endif

INCLUDE_ASM("main/application", loadEffects__12cApplication);
#ifdef SKIP_ASM
void cApplication::loadEffects()
{
    EffectsLoader = new ("EffectsLoader", 0) cEffectsLoader;
    cPS2TexMan* texMan = static_cast<cPS2GraphicsMan*>(GraphicsMan)->mTexMan;
    cEffectsLoader* effects = cAppMan::TheAppMan->EffectsLoader;
    texMan->MipTextureHigh8 = effects->Textures[30];
    texMan->MipTexture8Bit = effects->Textures[31];
    texMan->MipTexture32Bit = effects->Textures[32];
}
#endif

INCLUDE_ASM("main/application", freeEffects__12cApplication);
#ifdef SKIP_ASM
void cApplication::freeEffects()
{
    delete EffectsLoader;
    EffectsLoader = 0;
}
#endif

INCLUDE_ASM("main/application", func_0017B970__12cApplication);
#ifdef SKIP_ASM

float cApplication::func_0017B970()
{
    return gGameData.Options.Settings.Brightness;
}
#endif

INCLUDE_ASM("main/application", setBrightness__12cApplicationf);
#ifdef SKIP_ASM
// Sets the brightness and marks the options as changed.
void cApplication::setBrightness(float value)
{
    cPS2GraphicsMan* graphics = static_cast<cPS2GraphicsMan*>(GraphicsMan);
    tRGB scale = graphics->GetRGBScale();
    float low = 0.0f;
    float brightness = value + 0.5f;
    float high = 2.0f;
    if (brightness < low) {
        brightness = low;
    } else if (high < brightness) {
        brightness = high;
    }
    graphics->FilterBrightness = brightness;
    graphics->SetRGBScale(tRGB(scale));
    cGameData* table = &gGameData;
    tGameOptions* options = &table->Options;
    if (value != options->Settings.Brightness) {
        options->Settings.Brightness = value;
        table->HasUnsavedChanges = 1;
    }
}
#endif

INCLUDE_ASM("main/application", Init__12cApplicationiPPc);
#ifdef SKIP_ASM
// Makes the managers that live as long as the application, then loads the text, the sound and the triggers.
void cApplication::Init(int, char**)
{
    func_0017BDF0();
    gPatchTessellator.open();
    gPatchTessellator.UploadProgramChainA();
    GraphicsMan = cGraphicsMan::construct();
    GraphicsMan->Init();
    Unknown72C = new ("Transition Man", 0) cTransitionMan;
    cLightMan::construct();
    Pictures = new ("shpMngr", 0) cPictureMan;
    debug_printf("Renderer initialised\n");
    SYNCTASK_run(0);
    InitLocale();
    Unknown738 = 0;
    AlsoInitLocale_(0);
    gGameData.init();
    SSXAUDIO_Init(gGameData.Options.Settings.SoundMode);
    WORLDTRIGGERMANAGER_Init();
    gGameData.takeSoundOptions();
    gGameData.applyOptions();
    NextModule = kModule_StartScreen;
}
#endif

INCLUDE_ASM("main/application", CreateModule__12cApplication);
#ifdef SKIP_ASM
cGameModule* cApplication::CreateModule()
{
    switch (NextModule) {
    case kModule_StartScreen:
        NextModule = kModule_FrontEnd;
        return createStartScreen();
    case kModule_FrontEnd:
        NextModule = kModule_Game;
        InitOnce();
        return new ("FrontEnd", 0x80000000) cFE3D(1);
    case kModule_AfterGame:
        if (gGameData.Unknown3260 & tUnknown3260_20) {
            gGameData.Unknown3260 = static_cast<tUnknown3260>(gGameData.Unknown3260 & ~tUnknown3260_20);
            return new ("VideoPlayer Module", 0x80000000) cVideoModule(gGameData.Unknown3714, 1);
        }
        if (gGameData.Unknown3260 & 0x3B) {
            NextModule = kModule_Game;
            return new ("FrontEnd", 0x80000000) cFE3D(0);
        }
        gGameData.Roster.Course = gGameData.Unknown3814;
        gGameData.Roster.Mode = static_cast<tGameMode>(gGameData.Unknown3818);
        gGameData.Roster.Count = gGameData.Unknown381C;
        if (gGameData.Roster.Mode == kGameModePracticeTimedRace) {
            gGameData.Roster.TimeToBeat = gGameData.getRecords(kRecordList_TimedRace, gGameData.Roster.Course)->Entries[0].Value;
        } else {
            gGameData.Roster.TimeToBeat = 0;
        }
        gGameData.setupRoster();
        return new ("Game", 0x80000000) cGame;
    case kModule_Game:
        NextModule = kModule_AfterGame;
        return new ("Game", 0x80000000) cGame;
    }
    return 0;
}
#endif

void cApplication::func_0017BDF0()
{
}

INCLUDE_ASM("main/application", InitOnce__12cApplication);
#ifdef SKIP_ASM

// Opens the big files that are on the disc and fills the list of models.
void cApplication::InitOnce()
{
    clearAsyncBigFileRequests();
    int memClass = mb_default;
    mb_default = 0;
    if (FILE_exists("data/audio/speech.big")) {
        FILESYS_addbigsync("data/audio/speech.big", 0, 100, &mSpeechBigFile);
    }
    if (FILE_exists("data/audio/audio.big")) {
        FILESYS_addbigsync("data/audio/audio.big", 0, 100, &mAudioBigFile);
    }
    FILESYS_addbigsync("data/char/mdlps2.big", 0, 100, &CharModelBigFile);
    FILESYS_addbigsync("data/char/brdps2.big", 0, 100, &BoardModelBigFile);
    FILESYS_addbigsync(kAnimArchiveFilename, 0, 100, &AnimBigFile);
    FILESYS_addbigsync("data/char/texps2.big", 0, 100, &CharTextureBigFile);
    if (FILE_exists("data/audio/music.big")) {
        FILESYS_addbigsync("data/audio/music.big", 0, 100, &mMusicBigFile);
    }
    Game = 0;
    mb_default = memClass;
    Unknown64.fill();
    sprintf(BuildDate, "ALPHA CDROM %s %s", "Oct  8 2001", "16:14:24");
}
#endif

INCLUDE_ASM("main/application", Purge__12cApplication);
#ifdef SKIP_ASM
void cApplication::Purge()
{
    debug_printf("cApplication::Purge\n");
    delete MenuFont;
    delete TitleFont;
    FILESYS_delbigsync(AnimBigFile, 100);
    FILESYS_delbigsync(CharModelBigFile, 100);
    FILESYS_delbigsync(BoardModelBigFile, 100);
    FILESYS_delbigsync(CharTextureBigFile, 100);
    if (mSpeechBigFile) {
        FILESYS_delbigsync(mSpeechBigFile, 100);
    }
    if (mMusicBigFile) {
        FILESYS_delbigsync(mMusicBigFile, 100);
    }
    if (mAudioBigFile) {
        FILESYS_delbigsync(mAudioBigFile, 100);
    }
    freeTextTable();
    gAnimBankMan.reset();
    gAnimBankMan.purge();
    delete Pictures;
    delete Unknown72C;
    GraphicsMan->Purge();
    delete GraphicsMan;
    delete cLightMan::TheLightMan;
}
#endif

INCLUDE_ASM("main/application", InitLocale__12cApplication);
#ifdef SKIP_ASM
void cApplication::InitLocale()
{
    if (TextTable) {
        REAL__MEM_free(TextTable);
    }
    Unknown54 = 0;
    int size = FILE_size("data/lang/american.loc");
    int length = Unknown54 < size ? size : Unknown54;
    Unknown54 = length;
    TextTable = REAL__MEM_alloc("locale2", length, 0);
}
#endif

INCLUDE_ASM("main/application", freeTextTable__12cApplication);
#ifdef SKIP_ASM
void cApplication::freeTextTable()
{
    if (TextTable) {
        REAL__MEM_free(TextTable);
        TextTable = 0;
    }
}
#endif

INCLUDE_RODATA("main/application", _vt$12cApplication);

INCLUDE_RODATA("main/application", D_00386118);

INCLUDE_RODATA("main/application", D_00386128);

INCLUDE_RODATA("main/application", _vt$7cAppMan);

INCLUDE_ASM("main/application", AlsoInitLocale___12cApplicationi);
#ifdef SKIP_ASM
// Loads the text of a language (0 American, 1 British) and makes it the current one.
void cApplication::AlsoInitLocale_(int language)
{
    InitLocale();
    Language = static_cast<tLanguage>(language);
    switch (language) {
    case 1:
        FILE_loadat("data/lang/british.loc", TextTable, Unknown54);
        break;
    case 0:
        FILE_loadat("data/lang/american.loc", TextTable, Unknown54);
        break;
    }
    func_0017C1D0(TextTable);
    gGameData.Options.Settings.Language = language;
}
#endif

void func_0017C1D0(void*)
{
}

INCLUDE_ASM("main/application", _GLOBAL_$I$__12cApplicationP13cExecutionMan);

INCLUDE_ASM("main/application", _$_11cPictureMan);

INCLUDE_ASM("main/application", func_0017C2A0__12cApplication);

INCLUDE_ASM("main/application", func_0017C2A8__12cApplication);

INCLUDE_ASM("main/application", func_0017C2B0__12cApplication);

INCLUDE_ASM("main/application", func_0017C2C0__12cApplication);

INCLUDE_ASM("main/application", func_0017C2C8__12cApplication);

INCLUDE_ASM("main/application", func_0017C2D8__12cApplication);

INCLUDE_ASM("main/application", func_0017C2E0__12cApplication);

INCLUDE_ASM("main/application", func_0017C2E8__12cApplication);

INCLUDE_ASM("main/application", func_0017C2F0__12cApplication);

INCLUDE_ASM("main/application", func_0017C2F8__12cApplication);

INCLUDE_ASM("main/application", getTextTable__12cApplication);

INCLUDE_ASM("main/application", hasFE3D__12cApplication);

INCLUDE_ASM("main/application", hasGame__12cApplication);

INCLUDE_ASM("main/application", func_0017C328__12cApplication);

INCLUDE_ASM("main/application", getPictures__12cApplication);

INCLUDE_ASM("main/application", getGraphicsMan__12cApplication);

INCLUDE_ASM("main/application", getFE3D__12cApplication);

INCLUDE_ASM("main/application", getGame__12cApplication);

INCLUDE_ASM("main/application", setGame__12cApplicationP5cGame);

INCLUDE_ASM("main/application", setFE3D__12cApplicationP5cFE3D);

INCLUDE_ASM("main/application", func_0017C360__12cApplicationi);

INCLUDE_ASM("main/application", func_0017C380__12cApplicationi);

INCLUDE_ASM("main/application", func_0017C3A0__12cApplication);

INCLUDE_ASM("main/application", getModelName__12cApplicationi);

INCLUDE_ASM("main/application", __tf12cApplication);

INCLUDE_ASM("main/application", _$_12cApplication);

INCLUDE_ASM("main/application", _$_14cEffectsLoader);

INCLUDE_ASM("main/application", _$_7cAppMan);

INCLUDE_ASM("main/application", __tf7cAppMan);

INCLUDE_ASM("main/application", func_0017C4F0__FPv);

INCLUDE_RODATA("main/application", D_00386380);

