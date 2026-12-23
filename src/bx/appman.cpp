#include "common.h"
#include "bx/appman.h"
#include "realmem.h"
#include "file_stubs.h"
#include "filesys_internal.h"
#include "dmachan.h"
#include "filesys.h"
#include "stdio.h"
#include "synctask.h"
#include "ai/ai.h"
#include "ai/animbank.h"
#include "main/gamedata.h"
#include "main/loadmodules.h"
#include "main/startscreensingle.h"
#include "render/lightman.h"
#include "video/videomodule.h"
#include "sound/bxaudio.h"
#include "sound/icepick/worldtriggermanager.h"
#include "fe/fe3dscene.h"
#include "render/ps2graphicsman.h"
#include "render/bxps2tex.h"
#ifdef SKIP_ASM
#include "ui/overlaydefaults.h"
#include "ui/overlaycolours.h"
#endif

int func_002FD260(const char* text);
void func_0017C1D0(void* text);
void func_0023BE28();
void func_0017BDF0();

// The object at D_00346480 (unnamed class).
class cUnknown346480 {
public:
    void func_002575B8();

    /* 0x0 */ void* Channel; // descriptive name: the registers of DMA channel 0 (VIF0)
};
extern cUnknown346480 D_00346480;

INCLUDE_ASM("bx/appman", __12cApplicationP13cExecutionMan);
#ifdef SKIP_ASM
cApplication::cApplication(cExecutionMan* executionMan) : cAppMan(executionMan), Unknown34(0), Unknown38(0), Unknown3C(0), Unknown40(0), Unknown44(0), Unknown48(0),
      Unknown4C(0)
{
    Unknown50 = 0;
    Unknown54 = 0;
    Unknown7C8 = 0;
    Unknown7C0 = 1;
    Unknown7C4 = 1;
    Unknown5C = reinterpret_cast<int>(new ("Title Font", 0) cUnknown19C788(0));
    Unknown60 = reinterpret_cast<int>(new ("Menu Font", 0) cUnknown19C788(0));
}
#endif

INCLUDE_ASM("bx/appman", func_0017B848__12cApplicationi);
#ifdef SKIP_ASM
void cApplication::func_0017B848(int index)
{
    char* path = Unknown64.func_00186368(index);
    if (func_002FD260(path)) {
        Unknown698.func_0023BC28(path, 0x10);
    }
}
#endif

INCLUDE_ASM("bx/appman", func_0017B8A8__12cApplication);
#ifdef SKIP_ASM
void cApplication::func_0017B8A8()
{
    Unknown30 = new ("EffectsLoader", 0) cUnknown1CAEF8;
    cPS2TexMan* texMan = Unknown724->mTexMan;
    cUnknown1CAEF8* effects = D_00337C58->Unknown30;
    texMan->Unknown44 = effects->Textures[30];
    texMan->Unknown48 = effects->Textures[31];
    texMan->Unknown4C = effects->Textures[32];
}
#endif

INCLUDE_ASM("bx/appman", func_0017B938__12cApplication);
#ifdef SKIP_ASM
void cApplication::func_0017B938()
{
    delete Unknown30;
    Unknown30 = 0;
}
#endif

INCLUDE_ASM("bx/appman", func_0017B970__12cApplication);
#ifdef SKIP_ASM
extern float D_0032CA44;

float cApplication::func_0017B970()
{
    return D_0032CA44;
}
#endif

INCLUDE_ASM("bx/appman", func_0017B980__12cApplicationf);
#ifdef SKIP_ASM
// Sets the brightness and marks the options as changed.
void cApplication::func_0017B980(float value)
{
    cPS2GraphicsMan* graphics = Unknown724;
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
    tAIUnknownTable* table = &D_0032B390;
    tAIUnknownOptions* options = &table->Options;
    if (value != options->Unknown16AC) {
        options->Unknown16AC = value;
        table->Unknown3258 = 1;
    }
}
#endif

INCLUDE_ASM("bx/appman", Init__12cApplicationiPPc);
#ifdef SKIP_ASM
// 92.7%, see doc/problematic_functions.md
// Makes the managers that live as long as the application, then loads the text, the sound and the triggers.
void cApplication::Init(int, char**)
{
    func_0017BDF0();
    D_00346480.Channel = sceDmaGetChan(0);
    D_00346480.func_002575B8();
    Unknown724 = cGraphicsMan::construct();
    Unknown724->Init();
    Unknown72C = new ("Transition Man", 0) cAIUnknown72C;
    cLightMan::construct();
    Unknown728 = new ("shpMngr", 0) cUnknown1F8C98;
    debug_printf("Renderer initialised\n");
    SYNCTASK_run(0);
    InitLocale();
    Unknown738 = 0;
    AlsoInitLocale_(0);
    D_0032B390.func_001617A0();
    SSXAUDIO_Init(D_0032B390.Options.Unknown1668);
    WORLDTRIGGERMANAGER_Init();
    D_0032B390.func_00161928();
    D_0032B390.func_00161A98();
    Unknown73C = 0;
}
#endif

INCLUDE_ASM("bx/appman", CreateModule__12cApplication);
#ifdef SKIP_ASM
cGameModule* cApplication::CreateModule()
{
    switch (Unknown73C) {
    case 0:
        Unknown73C = 1;
        return func_00184318();
    case 1:
        Unknown73C = 3;
        InitOnce();
        return new ("FrontEnd", 0x80000000) cFE3D(1);
    case 2:
        if (D_0032B390.Unknown3260 & 0x20) {
            D_0032B390.Unknown3260 &= ~0x20;
            return new ("VideoPlayer Module", 0x80000000) cVideoModule(D_0032B390.Unknown3714, 1);
        }
        if (D_0032B390.Unknown3260 & 0x3B) {
            Unknown73C = 3;
            return new ("FrontEnd", 0x80000000) cFE3D(0);
        }
        D_0032B390.Roster.Unknown31C = D_0032B390.Unknown3814;
        D_0032B390.Roster.Unknown320 = D_0032B390.Unknown3818;
        D_0032B390.Roster.Count = D_0032B390.Unknown381C;
        if (D_0032B390.Roster.Unknown320 == 7) {
            D_0032B390.Roster.Unknown32C = D_0032B390.func_00163468(2, D_0032B390.Roster.Unknown31C)->Entries[0].Unknown10;
        } else {
            D_0032B390.Roster.Unknown32C = 0;
        }
        D_0032B390.func_00163980();
        return new ("Game", 0x80000000) cAIUnknown730;
    case 3:
        Unknown73C = 2;
        return new ("Game", 0x80000000) cAIUnknown730;
    }
    return 0;
}
#endif

void func_0017BDF0()
{
}

INCLUDE_ASM("bx/appman", InitOnce__12cApplication);
#ifdef SKIP_ASM
extern int D_003BB978; // REAL's default memory class

// Opens the big files that are on the disc and fills the list of models.
void cApplication::InitOnce()
{
    func_0023BE28();
    int memClass = D_003BB978;
    D_003BB978 = 0;
    if (FILE_exists("data/audio/speech.big")) {
        FILESYS_addbigsync("data/audio/speech.big", 0, 100, &Unknown4C);
    }
    if (FILE_exists("data/audio/audio.big")) {
        FILESYS_addbigsync("data/audio/audio.big", 0, 100, &Unknown44);
    }
    FILESYS_addbigsync("data/char/mdlps2.big", 0, 100, &Unknown38);
    FILESYS_addbigsync("data/char/brdps2.big", 0, 100, &Unknown3C);
    FILESYS_addbigsync("data/char/anm.big", 0, 100, &Unknown34);
    FILESYS_addbigsync("data/char/texps2.big", 0, 100, &Unknown40);
    if (FILE_exists("data/audio/music.big")) {
        FILESYS_addbigsync("data/audio/music.big", 0, 100, &Unknown48);
    }
    Unknown730 = 0;
    D_003BB978 = memClass;
    Unknown64.func_00186268();
    sprintf(Unknown740, "ALPHA CDROM %s %s", "Oct  8 2001", "16:14:24");
}
#endif

INCLUDE_ASM("bx/appman", Purge__12cApplication);
#ifdef SKIP_ASM
void cApplication::Purge()
{
    debug_printf("cApplication::Purge\n");
    delete reinterpret_cast<cUnknown19C788*>(Unknown60);
    delete reinterpret_cast<cUnknown19C788*>(Unknown5C);
    FILESYS_delbigsync(Unknown34, 100);
    FILESYS_delbigsync(Unknown38, 100);
    FILESYS_delbigsync(Unknown3C, 100);
    FILESYS_delbigsync(Unknown40, 100);
    if (Unknown4C) {
        FILESYS_delbigsync(Unknown4C, 100);
    }
    if (Unknown48) {
        FILESYS_delbigsync(Unknown48, 100);
    }
    if (Unknown44) {
        FILESYS_delbigsync(Unknown44, 100);
    }
    func_0017C118();
    D_003211A8.func_00159070();
    D_003211A8.func_00158CC8();
    delete Unknown728;
    delete Unknown72C;
    Unknown724->Purge();
    delete Unknown724;
    delete cLightMan::TheLightMan;
}
#endif

INCLUDE_ASM("bx/appman", InitLocale__12cApplication);
#ifdef SKIP_ASM
void cApplication::InitLocale()
{
    if (Unknown50) {
        REAL__MEM_free(Unknown50);
    }
    Unknown54 = 0;
    int size = FILE_size("data/lang/american.loc");
    int length = Unknown54 < size ? size : Unknown54;
    Unknown54 = length;
    Unknown50 = REAL__MEM_alloc("locale2", length, 0);
}
#endif

INCLUDE_ASM("bx/appman", func_0017C118__12cApplication);
#ifdef SKIP_ASM
void cApplication::func_0017C118()
{
    if (Unknown50) {
        REAL__MEM_free(Unknown50);
        Unknown50 = 0;
    }
}
#endif

INCLUDE_ASM("bx/appman", AlsoInitLocale___12cApplicationi);
#ifdef SKIP_ASM
// Loads the text of a language (0 American, 1 British) and makes it the current one.
void cApplication::AlsoInitLocale_(int language)
{
    InitLocale();
    Unknown58 = language;
    switch (language) {
    case 1:
        FILE_loadat("data/lang/british.loc", Unknown50, Unknown54);
        break;
    case 0:
        FILE_loadat("data/lang/american.loc", Unknown50, Unknown54);
        break;
    }
    func_0017C1D0(Unknown50);
    D_0032B390.Options.Unknown16B8 = language;
}
#endif

void func_0017C1D0(void*)
{
}

INCLUDE_ASM("bx/appman", _GLOBAL_$I$__12cApplicationP13cExecutionMan);

INCLUDE_ASM("bx/appman", _$_14cUnknown1F8C98);

INCLUDE_ASM("bx/appman", func_0017C2A0__12cApplication);
#ifdef SKIP_ASM
char* cApplication::func_0017C2A0()
{
    return Unknown740;
}
#endif

INCLUDE_ASM("bx/appman", func_0017C2A8__12cApplication);
#ifdef SKIP_ASM
int cApplication::func_0017C2A8()
{
    return Unknown738;
}
#endif

INCLUDE_ASM("bx/appman", func_0017C2B0__12cApplication);
#ifdef SKIP_ASM
void cApplication::func_0017C2B0()
{
    Unknown7C4 ^= 1;
}
#endif

INCLUDE_ASM("bx/appman", func_0017C2C0__12cApplication);
#ifdef SKIP_ASM
int cApplication::func_0017C2C0()
{
    return Unknown7C4;
}
#endif

INCLUDE_ASM("bx/appman", func_0017C2C8__12cApplication);
#ifdef SKIP_ASM
void cApplication::func_0017C2C8()
{
    Unknown7C0 ^= 1;
}
#endif

INCLUDE_ASM("bx/appman", func_0017C2D8__12cApplication);
#ifdef SKIP_ASM
int cApplication::func_0017C2D8()
{
    return Unknown7C0;
}
#endif

INCLUDE_ASM("bx/appman", func_0017C2E0__12cApplication);
#ifdef SKIP_ASM
void cApplication::func_0017C2E0()
{
    Unknown698.func_0023BCC0();
}
#endif

INCLUDE_ASM("bx/appman", func_0017C2E8__12cApplication);
#ifdef SKIP_ASM
cUnknown19C788* cApplication::func_0017C2E8()
{
    return reinterpret_cast<cUnknown19C788*>(Unknown60);
}
#endif

INCLUDE_ASM("bx/appman", func_0017C2F0__12cApplication);
#ifdef SKIP_ASM
cUnknown19C788* cApplication::func_0017C2F0()
{
    return reinterpret_cast<cUnknown19C788*>(Unknown5C);
}
#endif

INCLUDE_ASM("bx/appman", func_0017C2F8__12cApplication);
#ifdef SKIP_ASM
int cApplication::func_0017C2F8()
{
    return Unknown58;
}
#endif

INCLUDE_ASM("bx/appman", func_0017C300__12cApplication);
#ifdef SKIP_ASM
void* cApplication::func_0017C300()
{
    return Unknown50;
}
#endif

INCLUDE_ASM("bx/appman", func_0017C308__12cApplication);
#ifdef SKIP_ASM
bool cApplication::func_0017C308()
{
    return Unknown734 != 0;
}
#endif

INCLUDE_ASM("bx/appman", func_0017C318__12cApplication);
#ifdef SKIP_ASM
bool cApplication::func_0017C318()
{
    return Unknown730 != 0;
}
#endif

INCLUDE_ASM("bx/appman", func_0017C328__12cApplication);
#ifdef SKIP_ASM
cAIUnknown72C* cApplication::func_0017C328()
{
    return Unknown72C;
}
#endif

INCLUDE_ASM("bx/appman", func_0017C330__12cApplication);
#ifdef SKIP_ASM
void* cApplication::func_0017C330()
{
    return Unknown728;
}
#endif

INCLUDE_ASM("bx/appman", func_0017C338__12cApplication);
#ifdef SKIP_ASM
cPS2GraphicsMan* cApplication::func_0017C338()
{
    return Unknown724;
}
#endif

INCLUDE_ASM("bx/appman", func_0017C340__12cApplication);
#ifdef SKIP_ASM
cFE3D* cApplication::func_0017C340()
{
    return Unknown734;
}
#endif

INCLUDE_ASM("bx/appman", func_0017C348__12cApplication);
#ifdef SKIP_ASM
cAIUnknown730* cApplication::func_0017C348()
{
    return Unknown730;
}
#endif

INCLUDE_ASM("bx/appman", func_0017C350__12cApplicationP13cAIUnknown730);
#ifdef SKIP_ASM
void cApplication::func_0017C350(cAIUnknown730* value)
{
    Unknown730 = value;
}
#endif

INCLUDE_ASM("bx/appman", func_0017C358__12cApplicationP5cFE3D);
#ifdef SKIP_ASM
void cApplication::func_0017C358(cFE3D* value)
{
    Unknown734 = value;
}
#endif

INCLUDE_ASM("bx/appman", func_0017C360__12cApplicationi);
#ifdef SKIP_ASM
int cApplication::func_0017C360(int index)
{
    return Unknown64.func_00186440(index);
}
#endif

INCLUDE_ASM("bx/appman", func_0017C380__12cApplicationi);
#ifdef SKIP_ASM
int cApplication::func_0017C380(int value)
{
    return Unknown64.func_001863F8(value);
}
#endif

INCLUDE_ASM("bx/appman", func_0017C3A0__12cApplication);
#ifdef SKIP_ASM
int cApplication::func_0017C3A0()
{
    return Unknown64.Unknown000;
}
#endif

INCLUDE_ASM("bx/appman", func_0017C3A8__12cApplicationi);
#ifdef SKIP_ASM
const char* cApplication::func_0017C3A8(int index)
{
    return func_00186350(&Unknown64, index);
}
#endif

INCLUDE_ASM("bx/appman", cApplication___rtti_init);

INCLUDE_ASM("bx/appman", _$_12cApplication);

INCLUDE_ASM("bx/appman", _$_14cUnknown1CAEF8);

INCLUDE_ASM("bx/appman", _$_7cAppMan);
#ifdef SKIP_ASM
cAppMan::~cAppMan()
{
}
#endif

INCLUDE_ASM("bx/appman", cAppMan___rtti_init);

INCLUDE_ASM("bx/appman", func_0017C4F0__FPv);
#ifdef SKIP_ASM
// Frees a block: back to the game's pool when it lies inside it, otherwise to REAL.
void func_0017C4F0(void* block)
{
    int offset = reinterpret_cast<int>(block) - D_00345E48.Start;
    int inPool = offset > 0 && offset < D_00345E48.Size;
    if (inPool) {
        func_0023D420(&D_00345E48, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_ASM("bx/appman", __7cAppManP13cExecutionMan);
#ifdef SKIP_ASM
cAppMan::cAppMan(cExecutionMan* executionMan)
{
    D_00337C58 = static_cast<cApplication*>(this);
    ExecutionMan = executionMan;
    Unknown14 = 10;
    Unknown18 = 1.0f;
    Pads = 0;
    Unknown10 = 0;
    Unknown1C = 0;
}
#endif

INCLUDE_ASM("bx/appman", Run__7cAppManiPPc);
#ifdef SKIP_ASM
int cAppMan::Run(int argc, char** argv)
{
    Module = 0;
    LoadState = 0;
    Unknown20 = 0;
    ExecutionMan->init();
    Init(argc, argv);
    cPadCache* newPads = new ("PadCache", 0) cPadCache;
    newPads->init();
    Pads = newPads;
    ActiveModule = CreateModule();
    RunModule();
    Purge();
    cPadCache* pads = Pads;
    Pads = 0;
    pads->purge();
    delete pads;
    ExecutionMan->purge();
    delete ExecutionMan;
    D_00337C58 = 0;
    return 0;
}
#endif

INCLUDE_ASM("bx/appman", func_0017C6B8__7cAppManP11cLoadModule);
#ifdef SKIP_ASM
void cAppMan::func_0017C6B8(cLoadModule* module)
{
    Module = module;
    module->unknownSlot1();
}
#endif

INCLUDE_ASM("bx/appman", RunModule__7cAppMan);
#ifdef SKIP_ASM
extern int D_00337C5C;

// 26.4%, see doc/problematic_functions.md
// Runs the modules one after another until Unknown20 is set: each is started, stepped while it runs and deleted
// when it is done.
// Runs the active module until it is told to stop and agrees, then makes the next one. Descriptive name.
inline void cAppMan::runActiveModule()
{
    int steps = 0;
    int done = 0;
    ActiveModule->unknownSlot1();
    func_0017C908();
    ActiveModule->func_00182068();
    Pads->func_0017A658();
    for (;;) {
        func_002CED00(0);
        if (Unknown20 || (!done && Module && Module->unknownSlot2())) {
            done = 1;
        }
        if (done && ActiveModule->unknownSlot2()) {
            delete ActiveModule;
            ActiveModule = 0;
            if (!Unknown20) {
                ActiveModule = CreateModule();
                func_0017C998();
            }
            return;
        }
        while (Pads->GetInputs()) {
            steps++;
            ActiveModule->unknownSlot5();
            if (!D_00337C5C) {
                ActiveModule->unknownSlot6();
            }
            if (steps >= Unknown14) {
                Pads->func_0017A658();
                break;
            }
        }
        if (D_00337C5C) {
            if (!steps || !ActiveModule->unknownSlot6()) {
                ExecutionMan->wait();
            } else {
                steps = 0;
            }
        }
    }
}

void cAppMan::RunModule()
{
    while (!Unknown20) {
        int steps = 0;
        int done = 0;
        ActiveModule->unknownSlot1();
        func_0017C908();
        ActiveModule->func_00182068();
        Pads->func_0017A658();
        for (;;) {
            SYNCTASK_run(0);
            if (Unknown20 || (!done && Module && Module->Unknown2())) {
                done = 1;
            }
            if (done && ActiveModule->unknownSlot2()) {
                delete ActiveModule;
                ActiveModule = 0;
                if (!Unknown20) {
                    ActiveModule = CreateModule();
                    func_0017C998();
                }
                break;
            }
            while (Pads->GetInputs()) {
                steps++;
                ActiveModule->unknownSlot5();
                if (!D_00337C5C) {
                    ActiveModule->unknownSlot6();
                }
                if (steps >= Unknown14) {
                    Pads->func_0017A658();
                    break;
                }
            }
            if (D_00337C5C) {
                if (!steps || !ActiveModule->unknownSlot6()) {
                    ExecutionMan->wait();
                } else {
                    steps = 0;
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("bx/appman", func_0017C908__7cAppMan);
#ifdef SKIP_ASM
void cAppMan::func_0017C908()
{
    if (Module) {
        LoadState = 3;
        while (LoadState == 3) {
            ExecutionMan->wait();
        }
        delete Module;
        Module = 0;
    }
}
#endif

INCLUDE_ASM("bx/appman", func_0017C998__7cAppMan);
#ifdef SKIP_ASM
void cAppMan::func_0017C998()
{
    Module->func_00182060();
    LoadState = 2;
}
#endif

INCLUDE_ASM("bx/appman", OnVBlankEnd__7cAppMan);
#ifdef SKIP_ASM
// Advances the game time, reads the pads for each frame that passed and steps the loading screen.
void cAppMan::OnVBlankEnd()
{
    Unknown10++;
    int before = static_cast<int>(Unknown1C);
    Unknown1C += Unknown18;
    int frames = static_cast<int>(Unknown1C) - before;
    Unknown1C = Unknown1C - static_cast<float>(frames);
    if (Pads) {
        while (frames--) {
            Pads->ReadPads();
        }
    }
    switch (LoadState) {
    case 0:
        break;
    case 1:
        Module->func_00182060();
        LoadState = 2;
        func_0017CB40();
        break;
    case 2:
        func_0017CB40();
        break;
    case 3:
        if (Module->unknownSlot3()) {
            LoadState = 0;
        } else {
            func_0017CB40();
        }
        break;
    }
    ExecutionMan->wakeup();
}
#endif

INCLUDE_ASM("bx/appman", func_0017CB40__7cAppMan);
#ifdef SKIP_ASM
void cAppMan::func_0017CB40()
{
    while (Pads->GetInputs()) {
        Module->unknownSlot5();
    }
    Module->unknownSlot6();
}
#endif

INCLUDE_ASM("bx/appman", func_0017CBA0);

INCLUDE_ASM("bx/appman", func_0017CBC8);
