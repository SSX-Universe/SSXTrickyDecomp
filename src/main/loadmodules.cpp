// Descriptive file name (the real one isn't known).
#include "common.h"
#include "main/loadmodules.h"
#include "sound/bxaudio.h"
#include "render/ps2graphicsman.h"
#include "realmem.h"
#include "string.h"
#include "main/gamedata.h"
#include "ui/overlayman_callees.h"
#include <stdio.h>

INCLUDE_ASM("main/loadmodules", func_00243B88__FiPUs);
#ifdef SKIP_ASM
// Writes a time in hundredths of a second as text, as func_001A6BA0 (ui/overlayman) does.
void func_00243B88(int time, unsigned short* out)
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

INCLUDE_ASM("main/loadmodules", __17cFlakeSpinnerLoad);
#ifdef SKIP_ASM
// 95.6%, see doc/problematic_functions.md
cFlakeSpinnerLoad::cFlakeSpinnerLoad()
    : Picture0(0x10), Picture1(0x10), Unknown164(0), Unknown168(0), Unknown16C(0), Unknown170(0), Unknown174(0),
      Unknown160(1)
{
    Unknown90 = 0;
    Unknown04 = static_cast<cLoadUnknown728*>(D_00337C58->Unknown728);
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

INCLUDE_ASM("main/loadmodules", func_00244290__17cFlakeSpinnerLoadP12tLoadPicturei);
#ifdef SKIP_ASM
void cFlakeSpinnerLoad::func_00244290(tLoadPicture* pictures, int count)
{
    Unknown0D4.func_0023BC28(D_003463D8, 0x10);
    Unknown170 = pictures;
    Unknown174 = count;
    if (count) {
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
// 63.6%, see doc/problematic_functions.md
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

INCLUDE_ASM("main/loadmodules", func_00245598__17cFlakeSpinnerLoad);
#ifdef SKIP_ASM
// The track that is loading.
int cFlakeSpinnerLoad::func_00245598()
{
    int track = D_0032B390.Roster.Unknown31C;
    if (D_0032B390.Unknown3708 == 1) {
        track = D_0032B390.Unknown3814;
    }
    return track;
}
#endif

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

INCLUDE_ASM("main/loadmodules", __12c1PTrackLoad);
#ifdef SKIP_ASM
c1PTrackLoad::c1PTrackLoad()
{
    Unknown94 = tFloat4(1.0f, 0.0f, 0.0f, 0.0f);
    UnknownA4 = tFloat4(1.0f, 0.0f, 0.0f, 0.0f);
    for (int i = 0; i < 28; i++) {
        Slots[i].Id = -1;
    }
    func_00246700();
}
#endif

INCLUDE_ASM("main/loadmodules", _$_12c1PTrackLoad);
#ifdef SKIP_ASM
c1PTrackLoad::~c1PTrackLoad()
{
    D_00343050->func_00214D78();
}
#endif

INCLUDE_ASM("main/loadmodules", func_002459B0__FiPc);
#ifdef SKIP_ASM
// Writes the file name of the picture of a game mode.
void func_002459B0(int mode, char* file)
{
    switch (mode) {
    case 2:
    case 4:
        sprintf(file, "ldmoderace%s", ".ssh");
        break;
    case 3:
    case 5:
        sprintf(file, "ldmodeshowoff%s", ".ssh");
        break;
    case 7:
        sprintf(file, "ldmodetimec%s", ".ssh");
        break;
    case 1:
        sprintf(file, "ldmodefreeride%s", ".ssh");
        break;
    }
}
#endif

INCLUDE_ASM("main/loadmodules", func_00245A48__FiPc);
#ifdef SKIP_ASM
// Writes the file name of the picture of a track.
void func_00245A48(int track, char* file)
{
    switch (track) {
    case 0:
        sprintf(file, "ldtrackgari%s", ".ssh");
        break;
    case 1:
        sprintf(file, "ldtracksnow%s", ".ssh");
        break;
    case 2:
        sprintf(file, "ldtrackelys%s", ".ssh");
        break;
    case 3:
        sprintf(file, "ldtrackmesa%s", ".ssh");
        break;
    case 4:
        sprintf(file, "ldtrackmerq%s", ".ssh");
        break;
    case 5:
        sprintf(file, "ldtrackaloh%s", ".ssh");
        break;
    case 6:
        sprintf(file, "ldtrackpipe%s", ".ssh");
        break;
    case 7:
        sprintf(file, "ldtrackuntr%s", ".ssh");
        break;
    case 8:
        sprintf(file, "ldtracktoky%s", ".ssh");
        break;
    case 11:
        sprintf(file, "ldtrackalas%s", ".ssh");
        break;
    }
}
#endif

INCLUDE_ASM("main/loadmodules", func_00245B68__FiPc);
#ifdef SKIP_ASM
// Writes the file name of the picture of a rider.
void func_00245B68(int rider, char* file)
{
    switch (rider) {
    case 0:
        sprintf(file, "ldridereddie%s", ".ssh");
        break;
    case 1:
        sprintf(file, "ldriderkaori%s", ".ssh");
        break;
    case 2:
        sprintf(file, "ldriderluther%s", ".ssh");
        break;
    case 3:
        sprintf(file, "ldridermac%s", ".ssh");
        break;
    case 4:
        sprintf(file, "ldridermoby%s", ".ssh");
        break;
    case 5:
        sprintf(file, "ldriderzoe%s", ".ssh");
        break;
    case 6:
        sprintf(file, "ldriderjp%s", ".ssh");
        break;
    case 7:
        sprintf(file, "ldriderelise%s", ".ssh");
        break;
    case 8:
        sprintf(file, "ldriderpsymon%s", ".ssh");
        break;
    case 9:
        sprintf(file, "ldriderseeiah%s", ".ssh");
        break;
    case 10:
        sprintf(file, "ldriderbrodi%s", ".ssh");
        break;
    case 11:
        sprintf(file, "ldridermarisol%s", ".ssh");
        break;
    }
}
#endif

INCLUDE_ASM("main/loadmodules", unknownSlot9__12c1PTrackLoad);
#ifdef SKIP_ASM
void c1PTrackLoad::unknownSlot9()
{
    D_00343050->func_00214878();
    func_001F7F28(Unknown04);
    func_001F9A80(Unknown04, 0x2CC, 1);
    UnknownE24 = false;
    for (int i = 0; i < 3; i++) {
        Pictures[i].init();
        switch (i) {
        case 0:
            if (D_0032B390.Unknown3708 == 1) {
                func_002459B0(D_0032B390.Unknown3818, Pictures[i].File);
            } else {
                func_002459B0(D_0032B390.Roster.Unknown320, Pictures[i].File);
            }
            strcpy(Pictures[i].Name, "ldmo");
            break;
        case 1:
            func_00245A48(func_00245598(), Pictures[i].File);
            strcpy(Pictures[i].Name, "ldtr");
            break;
        case 2:
            func_00245B68(D_0032B390.func_00164330(D_0032B390.func_00166580(0)), Pictures[i].File);
            strcpy(Pictures[i].Name, "ldri");
            break;
        }
    }
    func_00244290(Pictures, 3);
}
#endif

#ifdef SKIP_ASM
// Every derived screen sets the same 28 pictures, and retail has the assignments written out in each of them (an
// inline function would keep a pointer per picture). A picture's corners are in 512ths of its texture.
#define SPINNER_SLOT(slots, i, id, x, y, w, h, scaleX, scaleY) \
    slots[i].Id = id; \
    slots[i].X = x; \
    slots[i].H = h; \
    slots[i].Y = y; \
    slots[i].W = w; \
    slots[i].ScaleX = scaleX; \
    slots[i].ScaleY = scaleY

#define SPINNER_SLOTS(slots, loaded, textures) \
    loaded = true; \
    SPINNER_SLOT(slots, 0, textures->Unknown15E8, 1.0f / 512.0f, 1.0f / 512.0f, 355.0f / 512.0f, 227.0f / 512.0f, 178.0f, 114.0f); \
    SPINNER_SLOT(slots, 1, textures->Unknown15E8, 387.0f / 512.0f, 133.0f / 512.0f, 449.0f / 512.0f, 511.0f / 512.0f, 159.0f, 63.0f); \
    SPINNER_SLOT(slots, 2, textures->Unknown15E8, 11.0f / 512.0f, 441.0f / 512.0f, 505.0f / 512.0f, 71.0f / 512.0f, 33.0f, 31.0f); \
    SPINNER_SLOT(slots, 3, textures->Unknown15E8, 299.0f / 512.0f, 1.0f / 512.0f, 129.0f / 512.0f, 511.0f / 512.0f, 65.0f, 107.0f); \
    SPINNER_SLOT(slots, 4, textures->Unknown15E8, 309.0f / 512.0f, 245.0f / 512.0f, 281.0f / 512.0f, 347.0f / 512.0f, 19.0f, 20.0f); \
    SPINNER_SLOT(slots, 5, textures->Unknown15E8, 307.0f / 512.0f, 155.0f / 512.0f, 199.0f / 512.0f, 355.0f / 512.0f, 23.0f, 25.0f); \
    SPINNER_SLOT(slots, 6, textures->Unknown15EC, 323.0f / 512.0f, 13.0f / 512.0f, 89.0f / 512.0f, 375.0f / 512.0f, 39.0f, 27.0f); \
    SPINNER_SLOT(slots, 7, textures->Unknown15EC, 317.0f / 512.0f, 113.0f / 512.0f, 173.0f / 512.0f, 371.0f / 512.0f, 31.0f, 28.0f); \
    SPINNER_SLOT(slots, 8, textures->Unknown15EC, 323.0f / 512.0f, 197.0f / 512.0f, 277.0f / 512.0f, 377.0f / 512.0f, 41.0f, 28.0f); \
    SPINNER_SLOT(slots, 9, textures->Unknown15EC, 325.0f / 512.0f, 309.0f / 512.0f, 395.0f / 512.0f, 373.0f / 512.0f, 44.0f, 25.0f); \
    SPINNER_SLOT(slots, 10, textures->Unknown15EC, 307.0f / 512.0f, 419.0f / 512.0f, 483.0f / 512.0f, 395.0f / 512.0f, 33.0f, 45.0f); \
    SPINNER_SLOT(slots, 11, textures->Unknown15EC, 385.0f / 512.0f, 23.0f / 512.0f, 73.0f / 512.0f, 461.0f / 512.0f, 26.0f, 39.0f); \
    SPINNER_SLOT(slots, 12, textures->Unknown15EC, 389.0f / 512.0f, 109.0f / 512.0f, 185.0f / 512.0f, 483.0f / 512.0f, 39.0f, 48.0f); \
    SPINNER_SLOT(slots, 13, textures->Unknown15EC, 391.0f / 512.0f, 213.0f / 512.0f, 291.0f / 512.0f, 489.0f / 512.0f, 40.0f, 50.0f); \
    SPINNER_SLOT(slots, 14, textures->Unknown15EC, 407.0f / 512.0f, 305.0f / 512.0f, 397.0f / 512.0f, 503.0f / 512.0f, 47.0f, 49.0f); \
    SPINNER_SLOT(slots, 15, textures->Unknown15EC, 411.0f / 512.0f, 419.0f / 512.0f, 485.0f / 512.0f, 497.0f / 512.0f, 34.0f, 44.0f); \
    SPINNER_SLOT(slots, 16, textures->Unknown15EC, 5.0f / 512.0f, 3.0f / 512.0f, 513.0f / 512.0f, 311.0f / 512.0f, 256.0f, 154.0f); \
    SPINNER_SLOT(slots, 17, textures->Unknown15E8, 305.0f / 512.0f, 479.0f / 512.0f, 495.0f / 512.0f, 325.0f / 512.0f, 9.0f, 11.0f); \
    SPINNER_SLOT(slots, 18, textures->Unknown15E8, 305.0f / 512.0f, 497.0f / 512.0f, 497.0f / 512.0f, 325.0f / 512.0f, 1.0f, 11.0f); \
    SPINNER_SLOT(slots, 19, textures->Unknown15E8, 305.0f / 512.0f, 499.0f / 512.0f, 511.0f / 512.0f, 325.0f / 512.0f, 7.0f, 11.0f); \
    SPINNER_SLOT(slots, 20, textures->Unknown15F0, 1.0f / 512.0f, 1.0f / 512.0f, 511.0f / 512.0f, 371.0f / 512.0f, 256.0f, 186.0f); \
    SPINNER_SLOT(slots, 21, textures->Unknown15E8, 273.0f / 512.0f, 295.0f / 512.0f, 369.0f / 512.0f, 367.0f / 512.0f, 38.0f, 48.0f); \
    SPINNER_SLOT(slots, 22, textures->Unknown15E8, 285.0f / 512.0f, 371.0f / 512.0f, 465.0f / 512.0f, 359.0f / 512.0f, 48.0f, 38.0f); \
    SPINNER_SLOT(slots, 23, textures->Unknown15E8, 229.0f / 512.0f, 451.0f / 512.0f, 497.0f / 512.0f, 275.0f / 512.0f, 24.0f, 24.0f); \
    SPINNER_SLOT(slots, 24, textures->Unknown15E8, 229.0f / 512.0f, 397.0f / 512.0f, 443.0f / 512.0f, 275.0f / 512.0f, 24.0f, 24.0f); \
    SPINNER_SLOT(slots, 25, textures->Unknown15E8, 305.0f / 512.0f, 495.0f / 512.0f, 479.0f / 512.0f, 325.0f / 512.0f, 9.0f, 11.0f); \
    SPINNER_SLOT(slots, 26, textures->Unknown15E8, 305.0f / 512.0f, 497.0f / 512.0f, 497.0f / 512.0f, 325.0f / 512.0f, 1.0f, 11.0f); \
    SPINNER_SLOT(slots, 27, textures->Unknown15E8, 305.0f / 512.0f, 511.0f / 512.0f, 499.0f / 512.0f, 325.0f / 512.0f, 7.0f, 11.0f)
#endif

INCLUDE_ASM("main/loadmodules", unknownSlot10__12c1PTrackLoad);
#ifdef SKIP_ASM
int c1PTrackLoad::unknownSlot10()
{
    if (D_00343050->func_002148C8() && func_001F9D28(Unknown04)) {
        SPINNER_SLOTS(Slots, UnknownE24, Unknown04);
        return 1;
    }
    return 0;
}
#endif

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

INCLUDE_ASM("main/loadmodules", __12c2PTrackLoad);
#ifdef SKIP_ASM
c2PTrackLoad::c2PTrackLoad()
{
    Unknown94 = tFloat4(1.0f, 0.0f, 0.0f, 0.0f);
    UnknownA4 = tFloat4(1.0f, 0.0f, 0.0f, 0.0f);
    for (int i = 0; i < 28; i++) {
        Slots[i].Id = -1;
    }
    func_002485F8();
}
#endif

INCLUDE_ASM("main/loadmodules", _$_12c2PTrackLoad);
#ifdef SKIP_ASM
c2PTrackLoad::~c2PTrackLoad()
{
    D_00343050->func_00214D78();
}
#endif

INCLUDE_ASM("main/loadmodules", unknownSlot9__12c2PTrackLoad);
#ifdef SKIP_ASM
void c2PTrackLoad::unknownSlot9()
{
    D_00343050->func_00214878();
    func_001F7F28(Unknown04);
    func_001F9A80(Unknown04, 0x2CC, 1);
    Unknown40C = false;
    for (int i = 0; i < 2; i++) {
        Pictures[i].init();
        switch (i) {
        case 0:
            func_00245B68(D_0032B390.func_00164330(D_0032B390.func_00166580(0)), Pictures[i].File);
            strcpy(Pictures[i].Name, "ldr1");
            break;
        case 1:
            func_00245B68(D_0032B390.func_00164330(D_0032B390.func_00166580(1)), Pictures[i].File);
            strcpy(Pictures[i].Name, "ldr2");
            break;
        }
    }
    func_00244290(Pictures, 2);
}
#endif

INCLUDE_ASM("main/loadmodules", unknownSlot10__12c2PTrackLoad);
#ifdef SKIP_ASM
int c2PTrackLoad::unknownSlot10()
{
    if (D_00343050->func_002148C8() && func_001F9D28(Unknown04)) {
        SPINNER_SLOTS(Slots, Unknown40C, Unknown04);
        func_001F9E90(Unknown04, 0xC7, 0x11);
        func_001F9E90(Unknown04, 0xC6, 0x12);
        func_001F9E90(Unknown04, 0xC5, 0x13);
        func_001F9E90(Unknown04, 0xC4, 0x19);
        func_001F9E90(Unknown04, 0xC3, 0x1A);
        func_001F9E90(Unknown04, 0xC2, 0x1B);
        return 1;
    }
    return 0;
}
#endif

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

INCLUDE_ASM("main/loadmodules", __9c1PFELoad);
#ifdef SKIP_ASM
c1PFELoad::c1PFELoad()
{
    Unknown94 = tFloat4(1.0f, 0.0f, 0.0f, 0.0f);
    UnknownA4 = tFloat4(1.0f, 0.0f, 0.0f, 0.0f);
    for (int i = 0; i < 28; i++) {
        Slots[i].Id = -1;
    }
    func_0024A188();
}
#endif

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

INCLUDE_ASM("main/loadmodules", unknownSlot9__9c1PFELoad);
#ifdef SKIP_ASM
void c1PFELoad::unknownSlot9()
{
    D_00343050->func_00214878();
    func_001F7F28(Unknown04);
    func_001F9A80(Unknown04, 0x2CC, 1);
    UnknownF14 = false;
}
#endif

INCLUDE_ASM("main/loadmodules", unknownSlot10__9c1PFELoad);
#ifdef SKIP_ASM
int c1PFELoad::unknownSlot10()
{
    if (D_00343050->func_002148C8() && func_001F9D28(Unknown04)) {
        SPINNER_SLOTS(Slots, UnknownF14, Unknown04);
        return 1;
    }
    return 0;
}
#endif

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

INCLUDE_ASM("main/loadmodules", __9c2PFELoad);
#ifdef SKIP_ASM
c2PFELoad::c2PFELoad()
{
    Unknown94 = tFloat4(1.0f, 0.0f, 0.0f, 0.0f);
    UnknownA4 = tFloat4(1.0f, 0.0f, 0.0f, 0.0f);
    for (int i = 0; i < 28; i++) {
        Slots[i].Id = -1;
    }
    func_0024BBD0();
}
#endif

INCLUDE_ASM("main/loadmodules", _$_9c2PFELoad);
#ifdef SKIP_ASM
c2PFELoad::~c2PFELoad()
{
    D_00343050->func_00214D78();
}
#endif

INCLUDE_ASM("main/loadmodules", unknownSlot9__9c2PFELoad);
#ifdef SKIP_ASM
void c2PFELoad::unknownSlot9()
{
    D_00343050->func_00214878();
    func_001F7F28(Unknown04);
    func_001F9A80(Unknown04, 0x2CC, 1);
    Unknown116C = false;
    for (int i = 0; i < 2; i++) {
        Pictures[i].init();
        switch (i) {
        case 0:
            func_00245B68(D_0032B390.func_00164330(D_0032B390.func_00166580(0)), Pictures[i].File);
            strcpy(Pictures[i].Name, "ldr1");
            break;
        case 1:
            func_00245B68(D_0032B390.func_00164330(D_0032B390.func_00166580(1)), Pictures[i].File);
            strcpy(Pictures[i].Name, "ldr2");
            break;
        }
    }
    func_00244290(Pictures, 2);
}
#endif

INCLUDE_ASM("main/loadmodules", unknownSlot10__9c2PFELoad);
#ifdef SKIP_ASM
int c2PFELoad::unknownSlot10()
{
    if (D_00343050->func_002148C8() && func_001F9D28(Unknown04)) {
        SPINNER_SLOTS(Slots, Unknown116C, Unknown04);
        return 1;
    }
    return 0;
}
#endif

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

INCLUDE_ASM("main/loadmodules", __15cFELoadFromQuiti);
#ifdef SKIP_ASM
cFELoadFromQuit::cFELoadFromQuit(int value)
{
    Unknown94 = tFloat4(1.0f, 0.0f, 0.0f, 0.0f);
    UnknownA4 = tFloat4(1.0f, 0.0f, 0.0f, 0.0f);
    Unknown1E64 = value;
    for (int i = 0; i < 28; i++) {
        Slots[i].Id = -1;
    }
    func_0024D1A0();
}
#endif

INCLUDE_ASM("main/loadmodules", _$_15cFELoadFromQuit);
#ifdef SKIP_ASM
cFELoadFromQuit::~cFELoadFromQuit()
{
    D_00343050->func_00214D78();
}
#endif

INCLUDE_ASM("main/loadmodules", unknownSlot9__15cFELoadFromQuit);
#ifdef SKIP_ASM
void cFELoadFromQuit::unknownSlot9()
{
    D_00343050->func_00214878();
    func_001F7F28(Unknown04);
    func_001F9A80(Unknown04, 0x2CC, 1);
    Unknown1E60 = false;
}
#endif

INCLUDE_ASM("main/loadmodules", unknownSlot10__15cFELoadFromQuit);
#ifdef SKIP_ASM
int cFELoadFromQuit::unknownSlot10()
{
    if (D_00343050->func_002148C8() && func_001F9D28(Unknown04)) {
        SPINNER_SLOTS(Slots, Unknown1E60, Unknown04);
        return 1;
    }
    return 0;
}
#endif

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

INCLUDE_ASM("main/loadmodules", __18cTrickTutorialLoad);
#ifdef SKIP_ASM
cTrickTutorialLoad::cTrickTutorialLoad()
{
    Unknown94 = tFloat4(1.0f, 0.0f, 0.0f, 0.0f);
    UnknownA4 = tFloat4(1.0f, 0.0f, 0.0f, 0.0f);
    for (int i = 0; i < 28; i++) {
        Slots[i].Id = -1;
    }
    func_0024E228();
}
#endif

INCLUDE_ASM("main/loadmodules", _$_18cTrickTutorialLoad);
#ifdef SKIP_ASM
cTrickTutorialLoad::~cTrickTutorialLoad()
{
    D_00343050->func_00214D78();
}
#endif

INCLUDE_ASM("main/loadmodules", unknownSlot9__18cTrickTutorialLoad);
#ifdef SKIP_ASM
void cTrickTutorialLoad::unknownSlot9()
{
    D_00343050->func_00214878();
    func_001F7F28(Unknown04);
    func_001F9A80(Unknown04, 0x2CC, 1);
    Unknown9EC = false;
}
#endif

INCLUDE_ASM("main/loadmodules", unknownSlot10__18cTrickTutorialLoad);
#ifdef SKIP_ASM
int cTrickTutorialLoad::unknownSlot10()
{
    if (D_00343050->func_002148C8() && func_001F9D28(Unknown04)) {
        SPINNER_SLOTS(Slots, Unknown9EC, Unknown04);
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/loadmodules", func_00182060__18cTrickTutorialLoad);
#ifdef SKIP_ASM
void cTrickTutorialLoad::func_00182060()
{
    D_00343050->func_00214910(1);
    cFlakeSpinnerLoad::func_00182060();
}
#endif

INCLUDE_ASM("main/loadmodules", func_0024E228__18cTrickTutorialLoad);
#ifdef SKIP_ASM
void cTrickTutorialLoad::func_0024E228()
{
    func_0017CC80(Unknown6A0, func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0xE80));
}
#endif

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

INCLUDE_ASM("main/loadmodules", __17cRiderRankingLoad);
#ifdef SKIP_ASM
cRiderRankingLoad::cRiderRankingLoad()
{
    Unknown94 = tFloat4(1.0f, 0.0f, 0.0f, 0.0f);
    UnknownA4 = tFloat4(1.0f, 0.0f, 0.0f, 0.0f);
    for (int i = 0; i < 28; i++) {
        Slots[i].Id = -1;
    }
    func_0024F520();
}
#endif

INCLUDE_ASM("main/loadmodules", _$_17cRiderRankingLoad);
#ifdef SKIP_ASM
cRiderRankingLoad::~cRiderRankingLoad()
{
    D_00343050->func_00214D78();
}
#endif

INCLUDE_ASM("main/loadmodules", unknownSlot9__17cRiderRankingLoad);
#ifdef SKIP_ASM
void cRiderRankingLoad::unknownSlot9()
{
    D_00343050->func_00214878();
    func_001F7F28(Unknown04);
    func_001F9A80(Unknown04, 0x2CC, 1);
    UnknownD70 = false;
    for (int i = 0; i < 1; i++) {
        Pictures[i].init();
        switch (i) {
        case 0:
            func_00245B68(D_0032B390.func_00164330(D_0032B390.func_00166580(0)), Pictures[i].File);
            strcpy(Pictures[i].Name, "ldr1");
            break;
        }
    }
    func_00244290(Pictures, 1);
}
#endif

INCLUDE_ASM("main/loadmodules", unknownSlot10__17cRiderRankingLoad);
#ifdef SKIP_ASM
int cRiderRankingLoad::unknownSlot10()
{
    if (D_00343050->func_002148C8() && func_001F9D28(Unknown04)) {
        SPINNER_SLOTS(Slots, UnknownD70, Unknown04);
        return 1;
    }
    return 0;
}
#endif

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
