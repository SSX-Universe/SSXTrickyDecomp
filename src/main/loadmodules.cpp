// Descriptive file name (the real one isn't known).
#include "common.h"
#include "main/loadmodules.h"
#include "sound/bxaudio.h"
#include "render/ps2graphicsman.h"
#include "realmem.h"
#include "string.h"

INCLUDE_ASM("main/loadmodules", func_00243B88);

INCLUDE_ASM("main/loadmodules", __17cFlakeSpinnerLoad);
#ifdef SKIP_ASM
// 93.2%, see doc/problematic_functions.md
cFlakeSpinnerLoad::cFlakeSpinnerLoad()
    : Picture0(0x10), Picture1(0x10), Unknown164(0), Unknown168(0), Unknown16C(0), Unknown170(0), Unknown174(0),
      Unknown160(1)
{
    Unknown90 = 0;
    Unknown04 = D_00337C58->Unknown728;
    Slot.Id = -1;
    Unknown8C = 1.0f;
    Slot.X = 365.0f / 512.0f;
    Slot.H = 419.0f / 512.0f;
    Slot.Y = 359.0f / 512.0f;
    Slot.W = 407.0f / 512.0f;
    Unknown88 = 0.0f;
    Unknown94 = tFloat4(1.0f, 0.0f, 0.0f, 0.0f);
    UnknownA4 = tFloat4(1.0f, 0.0f, 0.0f, 0.0f);
}
#endif

INCLUDE_ASM("main/loadmodules", _$_17cFlakeSpinnerLoad);
#ifdef SKIP_ASM
cFlakeSpinnerLoad::~cFlakeSpinnerLoad()
{
    Picture0.func_0019C8D0();
    Picture1.func_0019C8D0();
    D_00337C58->Unknown724->func_001E10B0();
}
#endif

INCLUDE_ASM("main/loadmodules", unknownSlot1__17cFlakeSpinnerLoad);
#ifdef SKIP_ASM
void cFlakeSpinnerLoad::unknownSlot1()
{
    Unknown08 = ASYNCFILE_load("data/textures/hud.ssh", 0);
    UnknownB4 = 0;
    D_00337C58->Unknown724->func_001E1088(0x10);
}
#endif

INCLUDE_ASM("main/loadmodules", unknownSlot2__17cFlakeSpinnerLoad);

INCLUDE_ASM("main/loadmodules", func_00244290__17cFlakeSpinnerLoadii);
#ifdef SKIP_ASM
void cFlakeSpinnerLoad::func_00244290(int a, int b)
{
    Unknown0D4.func_0023BC28(D_003463D8, 0x10);
    Unknown170 = a;
    Unknown174 = b;
    if (b) {
        char* buffer = static_cast<char*>(REAL__MEM_alloc("LoadPicDataBuffer", 0x11800, 0));
        if (buffer) {
            MEM_fill(buffer, 0xDEADC0ED, 0x11800);
        }
        Unknown16C = buffer;
        Unknown160 = 0;
    }
    Unknown164 = 0;
    Unknown168 = 0;
}
#endif

INCLUDE_ASM("main/loadmodules", func_00244330__17cFlakeSpinnerLoad);
#ifdef SKIP_ASM
// 96.6%, see doc/problematic_functions.md
void cFlakeSpinnerLoad::func_00244330()
{
    if (Unknown164) {
        void* data = 0;
        ASYNCFILE_cancel(Unknown164);
        ASYNCFILE_release(Unknown164, &data, 0);
        REAL__MEM_free(data);
        Unknown160 = 1;
    }
    if (Unknown16C) {
        delete[] Unknown16C;
        Unknown16C = 0;
    }
    Unknown170 = 0;
    Unknown174 = 0;
    Unknown0D4.func_0023BCC0();
}
#endif

INCLUDE_ASM("main/loadmodules", func_00182060__17cFlakeSpinnerLoad);
#ifdef SKIP_ASM
void cFlakeSpinnerLoad::func_00182060()
{
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    graphics->func_001E1090();
    graphics->SetScreenClearColour(tRGB(0.0f, 0.0f, 0.0f));
    Unknown178.func_001F11C0(1, 1, 100, 2, 5000, 70000);
    Unknown178.func_001F11C0(2, 1, 250, 2, 5000, 70000);
    Unknown178.func_001F11C0(3, 1, 400, 2, 5000, 70000);
}
#endif

INCLUDE_ASM("main/loadmodules", unknownSlot3__17cFlakeSpinnerLoad);
#ifdef SKIP_ASM
// 60%, see doc/problematic_functions.md
int cFlakeSpinnerLoad::unknownSlot3()
{
    Unknown90 = 1;
    return Unknown8C == 1.0f ? 1 : 0;
}
#endif

INCLUDE_ASM("main/loadmodules", unknownSlot5__17cFlakeSpinnerLoad);
#ifdef SKIP_ASM
// 66.7%, see doc/problematic_functions.md
void cFlakeSpinnerLoad::unknownSlot5()
{
    Unknown88 += 1.0f / 60.0f;
    if (Unknown90) {
        Unknown8C += 1.0f / 30.0f;
        if (Unknown8C > 1.0f) {
            Unknown8C = 1.0f;
        }
    } else {
        Unknown8C -= 1.0f / 60.0f;
        if (Unknown8C < 0.0f) {
            Unknown8C = 0.0f;
        }
    }
    Unknown178.func_001F12D0();
}
#endif

INCLUDE_ASM("main/loadmodules", func_00244540);

INCLUDE_ASM("main/loadmodules", func_002447A8);

INCLUDE_ASM("main/loadmodules", func_002449F8);

INCLUDE_ASM("main/loadmodules", unknownSlot6__17cFlakeSpinnerLoad);

INCLUDE_ASM("main/loadmodules", func_00244EE8);

INCLUDE_ASM("main/loadmodules", func_00244FC8);

INCLUDE_ASM("main/loadmodules", func_00245598);

INCLUDE_ASM("main/loadmodules", __10cFirstLoad);
#ifdef SKIP_ASM
cFirstLoad::cFirstLoad()
{
    Unknown94 = tFloat4(1.0f, 0.0f, 0.0f, 0.0f);
    UnknownA4 = tFloat4(1.0f, 0.0f, 0.0f, 0.0f);
    Unknown40C = -1;
}
#endif

INCLUDE_ASM("main/loadmodules", _$_10cFirstLoad);
#ifdef SKIP_ASM
cFirstLoad::~cFirstLoad() {}
#endif

INCLUDE_ASM("main/loadmodules", unknownSlot9__10cFirstLoad);
#ifdef SKIP_ASM
void cFirstLoad::unknownSlot9()
{
    Unknown08 = ASYNCFILE_load("data/textures/splash.ssh", 0);
}
#endif

INCLUDE_ASM("main/loadmodules", unknownSlot10__10cFirstLoad);
#ifdef SKIP_ASM
// 99.3%, see doc/problematic_functions.md
int cFirstLoad::unknownSlot10()
{
    if (ASYNCFILE_getstatus(Unknown08) == 1) {
        void* data;
        ASYNCFILE_release(Unknown08, &data, 0);
        Unknown40C = D_00337C58->Unknown724->AddTexture(reinterpret_cast<const SHAPE*>(SHAPE_pointer(data, 0)), "spla", GM_TEXTYPE_DYNAMIC);
        REAL__MEM_free(data);
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/loadmodules", func_00245760);

void func_00245838()
{
}

INCLUDE_ASM("main/loadmodules", func_00245840);

INCLUDE_ASM("main/loadmodules", _$_12c1PTrackLoad);
#ifdef SKIP_ASM
c1PTrackLoad::~c1PTrackLoad()
{
    D_00343050->func_00214D78();
}
#endif

INCLUDE_ASM("main/loadmodules", func_002459B0);

INCLUDE_ASM("main/loadmodules", func_00245A48);

INCLUDE_ASM("main/loadmodules", func_00245B68);

INCLUDE_ASM("main/loadmodules", func_00245CB8);

INCLUDE_ASM("main/loadmodules", func_00245EC0);

INCLUDE_ASM("main/loadmodules", func_00246700);

INCLUDE_ASM("main/loadmodules", func_00246EE8);

INCLUDE_ASM("main/loadmodules", func_00182060__12c1PTrackLoad);
#ifdef SKIP_ASM
void c1PTrackLoad::func_00182060()
{
    D_00343050->func_00214910(1);
    cFlakeSpinnerLoad::func_00182060();
}
#endif

INCLUDE_ASM("main/loadmodules", unknownSlot3__12c1PTrackLoad);
#ifdef SKIP_ASM
int c1PTrackLoad::unknownSlot3()
{
    if (cFlakeSpinnerLoad::unknownSlot3()) {
        return 1;
    }
    func_00244330();
    return 0;
}
#endif

INCLUDE_ASM("main/loadmodules", unknownSlot5__12c1PTrackLoad);
#ifdef SKIP_ASM
void c1PTrackLoad::unknownSlot5()
{
    cFlakeSpinnerLoad::unknownSlot5();
    Unknown40C.func_001F12D0();
    if (D_00337C58->Unknown08 >= 8) {
        D_00343050->func_00214D10(1);
    }
}
#endif

INCLUDE_ASM("main/loadmodules", func_00246FE0);

INCLUDE_ASM("main/loadmodules", func_002473D8);

INCLUDE_ASM("main/loadmodules", func_00247A60);

INCLUDE_ASM("main/loadmodules", _$_12c2PTrackLoad);
#ifdef SKIP_ASM
c2PTrackLoad::~c2PTrackLoad()
{
    D_00343050->func_00214D78();
}
#endif

INCLUDE_ASM("main/loadmodules", func_00247BD0);

INCLUDE_ASM("main/loadmodules", func_00247D58);

INCLUDE_ASM("main/loadmodules", func_002485F8);

INCLUDE_ASM("main/loadmodules", func_00182060__12c2PTrackLoad);
#ifdef SKIP_ASM
void c2PTrackLoad::func_00182060()
{
    D_00343050->func_00214910(1);
    cFlakeSpinnerLoad::func_00182060();
}
#endif

INCLUDE_ASM("main/loadmodules", unknownSlot3__12c2PTrackLoad);
#ifdef SKIP_ASM
int c2PTrackLoad::unknownSlot3()
{
    if (cFlakeSpinnerLoad::unknownSlot3()) {
        return 1;
    }
    func_00244330();
    return 0;
}
#endif

INCLUDE_ASM("main/loadmodules", unknownSlot5__12c2PTrackLoad);
#ifdef SKIP_ASM
void c2PTrackLoad::unknownSlot5()
{
    cFlakeSpinnerLoad::unknownSlot5();
    if (D_00337C58->Unknown08 >= 8) {
        D_00343050->func_00214D10(1);
    }
}
#endif

INCLUDE_ASM("main/loadmodules", func_00248B18);

INCLUDE_ASM("main/loadmodules", func_00249250);

INCLUDE_ASM("main/loadmodules", func_002493E0);

INCLUDE_ASM("main/loadmodules", func_00249758);

INCLUDE_ASM("main/loadmodules", _$_9c1PFELoad);
#ifdef SKIP_ASM
c1PFELoad::~c1PFELoad()
{
    D_00343050->func_00214D78();
}
#endif

INCLUDE_ASM("main/loadmodules", func_00182060__9c1PFELoad);
#ifdef SKIP_ASM
void c1PFELoad::func_00182060()
{
    D_00343050->func_00214910(0);
    cFlakeSpinnerLoad::func_00182060();
}
#endif

INCLUDE_ASM("main/loadmodules", func_00249900);

INCLUDE_ASM("main/loadmodules", func_00249948);

INCLUDE_ASM("main/loadmodules", func_0024A188);

INCLUDE_ASM("main/loadmodules", unknownSlot5__9c1PFELoad);
#ifdef SKIP_ASM
void c1PFELoad::unknownSlot5()
{
    cFlakeSpinnerLoad::unknownSlot5();
    Unknown40C.func_001F12D0();
    if (D_00337C58->Unknown08 >= 8) {
        D_00343050->func_00214D10(0);
    }
}
#endif

INCLUDE_ASM("main/loadmodules", func_0024A988);

INCLUDE_ASM("main/loadmodules", func_0024AA70);

INCLUDE_ASM("main/loadmodules", func_0024B028);

INCLUDE_ASM("main/loadmodules", _$_9c2PFELoad);
#ifdef SKIP_ASM
c2PFELoad::~c2PFELoad()
{
    D_00343050->func_00214D78();
}
#endif

INCLUDE_ASM("main/loadmodules", func_0024B198);

INCLUDE_ASM("main/loadmodules", func_0024B320);

INCLUDE_ASM("main/loadmodules", func_00182060__9c2PFELoad);
#ifdef SKIP_ASM
void c2PFELoad::func_00182060()
{
    D_00343050->func_00214910(0);
    cFlakeSpinnerLoad::func_00182060();
}
#endif

INCLUDE_ASM("main/loadmodules", unknownSlot3__9c2PFELoad);
#ifdef SKIP_ASM
int c2PFELoad::unknownSlot3()
{
    if (cFlakeSpinnerLoad::unknownSlot3()) {
        return 1;
    }
    func_00244330();
    return 0;
}
#endif

INCLUDE_ASM("main/loadmodules", func_0024BBD0);

INCLUDE_ASM("main/loadmodules", unknownSlot5__9c2PFELoad);
#ifdef SKIP_ASM
void c2PFELoad::unknownSlot5()
{
    cFlakeSpinnerLoad::unknownSlot5();
    Unknown40C.func_001F12D0();
    if (D_00337C58->Unknown08 >= 8) {
        D_00343050->func_00214D10(0);
    }
}
#endif

INCLUDE_ASM("main/loadmodules", func_0024C2D0);

INCLUDE_ASM("main/loadmodules", func_0024C428);

INCLUDE_ASM("main/loadmodules", func_0024C748);

INCLUDE_ASM("main/loadmodules", func_0024C878);

INCLUDE_ASM("main/loadmodules", func_0024C8E0);

INCLUDE_ASM("main/loadmodules", func_0024C928);

INCLUDE_ASM("main/loadmodules", func_00182060__15cFELoadFromQuit);
#ifdef SKIP_ASM
void cFELoadFromQuit::func_00182060()
{
    D_00343050->func_00214910(0);
    cFlakeSpinnerLoad::func_00182060();
}
#endif

INCLUDE_ASM("main/loadmodules", func_0024D1A0);

INCLUDE_ASM("main/loadmodules", unknownSlot5__15cFELoadFromQuit);
#ifdef SKIP_ASM
void cFELoadFromQuit::unknownSlot5()
{
    cFlakeSpinnerLoad::unknownSlot5();
    Unknown40C.func_001F12D0();
    if (D_00337C58->Unknown08 >= 8) {
        D_00343050->func_00214D10(0);
    }
}
#endif

INCLUDE_ASM("main/loadmodules", func_0024D3E8);

INCLUDE_ASM("main/loadmodules", func_0024D4D0);

INCLUDE_ASM("main/loadmodules", func_0024D7F8);

INCLUDE_ASM("main/loadmodules", _$_18cTrickTutorialLoad);
#ifdef SKIP_ASM
cTrickTutorialLoad::~cTrickTutorialLoad()
{
    D_00343050->func_00214D78();
}
#endif

INCLUDE_ASM("main/loadmodules", func_0024D968);

INCLUDE_ASM("main/loadmodules", func_0024D9B0);

INCLUDE_ASM("main/loadmodules", func_00182060__18cTrickTutorialLoad);
#ifdef SKIP_ASM
void cTrickTutorialLoad::func_00182060()
{
    D_00343050->func_00214910(1);
    cFlakeSpinnerLoad::func_00182060();
}
#endif

INCLUDE_ASM("main/loadmodules", func_0024E228);

INCLUDE_ASM("main/loadmodules", unknownSlot5__18cTrickTutorialLoad);
#ifdef SKIP_ASM
void cTrickTutorialLoad::unknownSlot5()
{
    cFlakeSpinnerLoad::unknownSlot5();
    Unknown40C.func_001F12D0();
    if (D_00337C58->Unknown08 >= 8) {
        D_00343050->func_00214D10(1);
    }
}
#endif

INCLUDE_ASM("main/loadmodules", func_0024E2C0);

INCLUDE_ASM("main/loadmodules", func_0024E3A8);

INCLUDE_ASM("main/loadmodules", func_0024EA20);

INCLUDE_ASM("main/loadmodules", _$_17cRiderRankingLoad);
#ifdef SKIP_ASM
cRiderRankingLoad::~cRiderRankingLoad()
{
    D_00343050->func_00214D78();
}
#endif

INCLUDE_ASM("main/loadmodules", func_0024EB90);

INCLUDE_ASM("main/loadmodules", func_0024ECA8);

INCLUDE_ASM("main/loadmodules", func_00182060__17cRiderRankingLoad);
#ifdef SKIP_ASM
void cRiderRankingLoad::func_00182060()
{
    D_00343050->func_00214910(0);
    cFlakeSpinnerLoad::func_00182060();
}
#endif

INCLUDE_ASM("main/loadmodules", func_0024F520);

INCLUDE_ASM("main/loadmodules", unknownSlot5__17cRiderRankingLoad);
#ifdef SKIP_ASM
void cRiderRankingLoad::unknownSlot5()
{
    cFlakeSpinnerLoad::unknownSlot5();
    Unknown40C.func_001F12D0();
    if (D_00337C58->Unknown08 == 9) {
        D_00343050->func_00214D10(0);
    }
}
#endif

INCLUDE_ASM("main/loadmodules", func_0024F918);

INCLUDE_ASM("main/loadmodules", func_0024FA48);
