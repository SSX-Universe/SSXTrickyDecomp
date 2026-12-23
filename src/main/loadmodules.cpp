// Descriptive file name (the real one isn't known).
#include "common.h"
#include "main/loadmodules.h"
#include "fe/fe3dwidgets.h"
#include "sound/bxaudio.h"
#include "render/ps2graphicsman.h"
#include "realmem.h"
#include "shape.h"
#include "filesys_internal.h"
#include "filesys.h"
#include "string.h"
#include "main/gamedata.h"
#include "math/eamath.h"
#include "ui/overlayman_callees.h"
#include <stdio.h>
#include "bx/bxutil.h"
#include "render/bxps2tex.h"
#ifdef SKIP_ASM
#include "ui/overlaydefaults.h"
#include "ui/overlaycolours.h"
#endif


#ifdef SKIP_ASM
// The table func_002C5160 takes a string id's text from.
// Descriptive name: getTexts.
inline cUnknownTextTable* getTexts()
{
    return static_cast<cUnknownTextTable*>(D_00337C58->Unknown50);
}

// A rider's name.
// Descriptive name: getRiderName.
inline const char* getRiderName(int rider)
{
    const tAIUnknown331EA8* entry = &D_00331EA8[rider];
    return entry->Unknown04;
}

// The level of the rider on a pad.
// Descriptive name: getLevel.
inline int getLevel(int pad)
{
    return reinterpret_cast<tAIUnknownSlotInfo*>(D_0032B390.func_00163F18(D_0032B390.func_00166580(pad)))->func_00164060();
}

// What a rider did in the race.
// Descriptive name: getRecord.
inline tAIUnknown3294* getRecord(int pad)
{
    return D_0032B390.getResults()->getRecord(D_0032B390.func_00166598(pad));
}

// The roster's mode.
// Descriptive name: getMode.
inline int getMode(const tAIUnknownRoster* roster)
{
    return roster->Unknown320;
}
#endif

INCLUDE_RODATA("main/loadmodules", D_003A4B30);

INCLUDE_ASM("main/loadmodules", func_00243B88__FiPUs);
#ifdef SKIP_ASM
// Writes a time in hundredths of a second as text, as func_001A6BA0 (ui/overlayman) does.
void func_00243B88(int time, unsigned short* out)
{
    if (time == 50000) {
        func_0017CE38(out, func_002C5160(getTexts(), 0x15D));
    } else if (time < 0) {
        func_0017CE38(out, func_002C5160(getTexts(), 0x18C));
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

INCLUDE_ASM("main/loadmodules", __17cFlakeSpinnerLoad);
#ifdef SKIP_ASM
cFlakeSpinnerLoad::cFlakeSpinnerLoad()
    : Font0(0x10), Font1(0x10), Unknown164(0), Unknown168(0), Unknown16C(0), Unknown170(0), Unknown174(0),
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
    Font0.purge();
    Font1.purge();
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
#ifdef SKIP_ASM
int cFlakeSpinnerLoad::unknownSlot2()
{
    switch (UnknownB4) {
    case 0: {
        if (ASYNCFILE_getstatus(Unknown08) != 1) {
            return 0;
        }
        void* data;
        ASYNCFILE_release(Unknown08, &data, 0);
        Slot.Id = D_00337C58->Unknown724->AddTexture(SHAPE_locate(data, "map4"), "map4", GM_TEXTYPE_DYNAMIC);
        REAL__MEM_free(data);
        Unknown08 = ASYNCFILE_load("data/fonts/title.sfn", 0);
        UnknownB4 = 1;
        break;
    }
    case 1: {
        if (ASYNCFILE_getstatus(Unknown08) != 1) {
            return 0;
        }
        void* data;
        cFont& font = Font1;
        ASYNCFILE_release(Unknown08, &data, 0);
        font.linkFont(reinterpret_cast<const char*>(data), 0, 0);
        font.ScaleX = 1.25f;
        font.ScaleY = 1.0f;
        REAL__MEM_free(data);
        Unknown08 = ASYNCFILE_load("data/fonts/menu.sfn", 0);
        UnknownB4 = 2;
        break;
    }
    case 2: {
        if (ASYNCFILE_getstatus(Unknown08) != 1) {
            return 0;
        }
        void* data;
        cFont& font = Font0;
        ASYNCFILE_release(Unknown08, &data, 0);
        font.linkFont(reinterpret_cast<const char*>(data), 0, 0);
        font.ScaleX = 1.25f;
        font.ScaleY = 1.0f;
        REAL__MEM_free(data);
        unknownSlot9();
        UnknownB4 = 3;
        break;
    }
    case 3:
        if (Unknown160 == 0) {
            if (Unknown164) {
                if (ASYNCFILE_getstatus(Unknown164) != 1) {
                    return 0;
                }
                void* data = 0;
                int size = 0;
                bool owned = true;
                ASYNCFILE_release(Unknown164, &data, &size);
                if (REAL__unpacksize(data)) {
                    owned = false;
                    REAL__unpack_wrapper_(data, Unknown16C);
                    REAL__MEM_free(data);
                    data = Unknown16C;
                }
                Unknown168->Texture =
                    D_00337C58->Unknown724->AddTexture(reinterpret_cast<const SHAPE*>(SHAPE_pointer(data, 0)), Unknown168->Name, GM_TEXTYPE_DYNAMIC);
                Unknown168->Unknown00 = 1;
                if (owned) {
                    REAL__MEM_free(data);
                }
                Unknown168 = 0;
                Unknown164 = 0;
            } else {
                for (int i = 0; i < static_cast<signed char>(Unknown174); i++) {
                    tLoadPicture* picture = &Unknown170[i];
                    if (picture->Unknown00 != 1) {
                        Unknown164 = ASYNCFILE_load(picture->File, 0);
                        if (Unknown164) {
                            Unknown168 = picture;
                            break;
                        }
                    }
                }
                if (Unknown164) {
                    return 0;
                }
                if (Unknown16C) {
                    delete[] Unknown16C;
                }
                Unknown16C = 0;
                Unknown160 = 1;
                UnknownB4 = 4;
            }
        } else {
            UnknownB4 = 4;
        }
        break;
    case 4:
        if (unknownSlot10()) {
            return 1;
        }
        break;
    }
    return 0;
}
#endif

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
int cFlakeSpinnerLoad::unknownSlot3()
{
    Unknown90 = 1;
    if (Unknown8C == 1.0f) {
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/loadmodules", unknownSlot5__17cFlakeSpinnerLoad);
#ifdef SKIP_ASM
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

INCLUDE_ASM("main/loadmodules", func_00244540__17cFlakeSpinnerLoadP12tSpinnerSloti);
#ifdef SKIP_ASM
void cFlakeSpinnerLoad::func_00244540(tSpinnerSlot* slots, int progress)
{
    float steps[10] = {0.0f, 50.0f, 45.0f, 50.0f, 54.0f, 43.0f, 43.0f, 52.0f, 52.0f, 57.0f};
    float heights[10] = {430.0f, 422.0f, 419.0f, 415.0f, 406.0f, 410.0f, 413.0f, 418.0f, 426.0f, 430.0f};
    float scales[10] = {1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.9f, 0.8f, 0.8f, 0.9f};
    int count = progress > 10 ? 10 : progress;
    float x = 120.0f;
    for (int i = D_0032CA50 == 3; i < 10; i++) {
        x += steps[i];
        if (i >= count) {
            D_00337FE8.Colour.A = 0.38f;
            D_00337FE8.Colour.R = 1.0f;
            D_00337FE8.Colour.G = 1.0f;
            D_00337FE8.Colour.B = 1.0f;
        } else {
            D_00337FE8.Colour.A = 1.0f;
            D_00337FE8.Colour.R = 243.0f / 255.0f;
            D_00337FE8.Colour.G = 216.0f / 255.0f;
            D_00337FE8.Colour.B = 142.0f / 255.0f;
        }
        func_0014EED0(&slots[6 + i], x, heights[i], 0, 1.0f, scales[i]);
    }
}
#endif

INCLUDE_ASM("main/loadmodules", func_002447A8__17cFlakeSpinnerLoadP12tSpinnerSlotiffPCUsffi);
#ifdef SKIP_ASM
void cFlakeSpinnerLoad::func_002447A8(tSpinnerSlot* slots, int texture, float x, float y, const unsigned short* text, float shade,
                                      float size, int context)
{
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    cFont& font = Font1;
    D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
    D_00337FE8.Colour.A *= shade;
    graphics->func_001E9458(context);
    graphics->SetTexture(texture, 0);
    D_00337FE8.func_0019B108(x + 3.0f, y + 3.0f, 254.0f, 79.0f);
    D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    D_00337FE8.Colour.A *= shade;
    graphics->func_001E9458(context + 1);
    D_00337FE8.func_0019B108(x, y, 254.0f, 79.0f);
    graphics->func_001E9458(context + 3);
    D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
    D_00337FE8.Colour.A *= shade;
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

INCLUDE_ASM("main/loadmodules", func_002449F8__17cFlakeSpinnerLoadP12tSpinnerSlot);
#ifdef SKIP_ASM
void cFlakeSpinnerLoad::func_002449F8(tSpinnerSlot* slots)
{
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    tARGB white;
    white.A = 1.0f;
    white.R = 1.0f;
    white.G = 1.0f;
    white.B = 1.0f;
    D_00337FE8.func_0014EEE8(white);
    graphics->func_001E9458(5);
    float height = slots[3].ScaleY;
    func_001FC728(&slots[3], 0.0f, 480.0f - height - 80.0f + 18.0f, 700.0f, height + height, 0, 6.0f, 1.0f);
    func_001FC728(&slots[3], -57.0f, -76.0f, 700.0f, height + height, 2, 6.0f, 1.0f);
}
#endif

INCLUDE_ASM("main/loadmodules", unknownSlot6__17cFlakeSpinnerLoad);
#ifdef SKIP_ASM
void cFlakeSpinnerLoad::unknownSlot6()
{
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    if (graphics->IsRenderReady()) {
        graphics->func_001E9698();
        graphics->PushViewport();
        graphics->PushView();
        graphics->SetViewportWindow(0.0f, 0.0f, graphics->GetScreenWidth(), graphics->GetScreenHeight());
        graphics->func_001E9418(3);
        graphics->func_001E94E8(1);
        graphics->SetViewportOrthographic(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1000.0f);
        graphics->IdentityView();
        graphics->func_001E9458(4);
        D_00337C58->Unknown724->SetScreenBrightness(0.0f);
        unknownSlot7();
        unknownSlot8();
        graphics->func_001E9458(9);
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        if (UnknownB4 == 4) {
            Font0.func_0019D568(1.0f, 28.0f, 430.0f, func_002C5160(getTexts(), 0x175));
        }
        if (Unknown8C > 0.0f) {
            graphics->func_001E9458(19);
            graphics->SetTexture(-1, 0);
            const tFloat4& colour = Unknown90 ? UnknownA4 : Unknown94;
            D_00337FE8.setColour(Unknown8C, colour.Y, colour.Z, colour.W);
            D_00337FE8.func_0019B108(0.0f, 0.0f, 640.0f, 480.0f);
        }
        graphics->PopView();
        graphics->PopViewport();
        graphics->func_001E9670();
        graphics->DrawFrame();
    }
}
#endif

INCLUDE_ASM("main/loadmodules", func_00244EE8__17cFlakeSpinnerLoadff);
#ifdef SKIP_ASM
void cFlakeSpinnerLoad::func_00244EE8(float x, float value)
{
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    float width = func_00250E98(value) * 45.0f;
    x -= 30.0f;
    x -= width * 0.5f;
    graphics->func_001E9458(10);
    D_00337FE8.Colour.A = 1.0f;
    D_00337FE8.Colour.R = 1.0f;
    D_00337FE8.Colour.G = 1.0f;
    D_00337FE8.Colour.B = 1.0f;
    func_001FC178(&Slot, x, 420.5f, width, 45.0f, 0);
}
#endif

INCLUDE_ASM("main/loadmodules", func_00244FC8__17cFlakeSpinnerLoadP12tSpinnerSlot);
#ifdef SKIP_ASM
void cFlakeSpinnerLoad::func_00244FC8(tSpinnerSlot* slots)
{
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    float width = slots[24].ScaleX;
    float height = slots[24].ScaleY;
    float right = 640.0f - width;
    graphics->SetTexture(-1, 0);
    graphics->func_001E9458(4);
    D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.519f, 1.162f, 0.169f));
    D_00337FE8.func_0019B108(0.0f, 0.0f, 640.0f, 480.0f);
    graphics->func_001E9458(6);
    D_00337FE8.setColour(1.0f, 0.0f, 0.0f, 0.0f);
    float x = 0.0f;
    float y = 0.0f;
    for (int i = 0; i < 2; i++) {
        graphics->SetTexture(-1, 0);
        D_00337FE8.func_0019B108(x, y, 640.0f, 80.0f - height);
        D_00337FE8.func_0019B108(x, y + 80.0f - height, 120.0f, height);
        func_0014EED0(&slots[24], x + 120.0f, y + 80.0f - height, 2, 1.0f, 1.0f);
        graphics->SetTexture(-1, 0);
        D_00337FE8.func_0019B108(x + 120.0f + width, y + 80.0f - height, 400.0f - width, height);
        func_0014EED0(&slots[24], x + 520.0f, y + 80.0f - height, 2, 1.0f, 1.0f);
        graphics->SetTexture(-1, 0);
        D_00337FE8.func_0019B108(x + 520.0f + width, y + 80.0f - height, right - 520.0f - width, height);
        func_0014EED0(&slots[23], x + right, y + 80.0f - height, 2, 1.0f, 1.0f);
        x += 8.0f;
        y += 8.0f;
        D_00337FE8.setColour(0.4f, 0.0f, 0.0f, 0.0f);
    }
    x = 0.0f;
    y = 0.0f;
    D_00337FE8.setColour(1.0f, 0.0f, 0.0f, 0.0f);
    for (int i = 0; i < 2; i++) {
        graphics->SetTexture(-1, 0);
        D_00337FE8.func_0019B108(x, y + 400.0f, 120.0f, height);
        func_0014EED0(&slots[24], x + 120.0f, y + 400.0f, 0, 1.0f, 1.0f);
        graphics->SetTexture(-1, 0);
        D_00337FE8.func_0019B108(x + 120.0f + width, y + 400.0f, 400.0f - width, height);
        func_0014EED0(&slots[24], x + 520.0f, y + 400.0f, 0, 1.0f, 1.0f);
        graphics->SetTexture(-1, 0);
        D_00337FE8.func_0019B108(x + 520.0f + width, y + 400.0f, right - 520.0f - width, height);
        func_0014EED0(&slots[23], x + right, y + 400.0f, 0, 1.0f, 1.0f);
        graphics->SetTexture(-1, 0);
        D_00337FE8.func_0019B108(x, y + 400.0f + height, 640.0f, 80.0f - height);
        x += 8.0f;
        y -= 8.0f;
        D_00337FE8.setColour(0.4f, 0.0f, 0.0f, 0.0f);
    }
    D_00337FE8.setColour(0.3f, 1.0f, 1.0f, 1.0f);
    graphics->SetTexture(-1, 0);
    graphics->func_001E9458(7);
    for (int i = 1; i < 4; i++) {
        D_00337FE8.func_0019B108(0.0f, Unknown178.func_001F1488(i), 640.0f, 1.0f);
    }
}
#endif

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

INCLUDE_RODATA("main/loadmodules", D_003A4C30);

INCLUDE_RODATA("main/loadmodules", D_003A4C58);

INCLUDE_RODATA("main/loadmodules", D_003A4C80);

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
        Unknown40C = D_00337C58->Unknown724->AddTexture(static_cast<SHAPE*>(SHAPE_pointer(data, 0)), "spla", GM_TEXTYPE_DYNAMIC);
        REAL__MEM_free(data);
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/loadmodules", unknownSlot7__10cFirstLoad);
#ifdef SKIP_ASM
void cFirstLoad::unknownSlot7()
{
    if (Unknown40C >= 0) {
        cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
        graphics->SetTexture(Unknown40C, 0);
        tARGB white;
        white.A = 1.0f;
        white.R = 1.0f;
        white.G = 1.0f;
        white.B = 1.0f;
        D_00337FE8.func_0014EEE8(white);
        graphics->func_001E9338(1, 0);
        D_00337FE8.func_0019B108(0.0f, 0.0f, 640.0f, 480.0f);
        graphics->func_001E9338(0, 0);
    }
}
#endif

void cFirstLoad::unknownSlot8()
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

INCLUDE_RODATA("main/loadmodules", D_003A4CE0);

INCLUDE_RODATA("main/loadmodules", D_003A4CE8);

INCLUDE_RODATA("main/loadmodules", D_003A4CF8);

INCLUDE_RODATA("main/loadmodules", D_003A4D08);

INCLUDE_RODATA("main/loadmodules", jtbl_003A4D20);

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
    Unknown04->func_001F7F28();
    Unknown04->func_001F9A80(0x2CC, 1);
    UnknownE24 = false;
    for (int i = 0; i < 3; i++) {
        tLoadPicture* picture = &Pictures[i];
        picture->init();
        switch (i) {
        case 0:
            if (D_0032B390.Unknown3708 == 1) {
                func_002459B0(D_0032B390.Unknown3818, picture->File);
            } else {
                func_002459B0(getMode(&D_0032B390.Roster), picture->File);
            }
            strcpy(picture->Name, "ldmo");
            break;
        case 1:
            func_00245A48(func_00245598(), picture->File);
            strcpy(picture->Name, "ldtr");
            break;
        case 2:
            func_00245B68(D_0032B390.func_00164330(D_0032B390.func_00166580(0)), picture->File);
            strcpy(picture->Name, "ldri");
            break;
        }
    }
    func_00244290(Pictures, 3);
}
#endif

#ifdef SKIP_ASM
// Descriptive name: sets the 28 pictures every loading screen draws. Each screen class has its own Slots, at an offset of
// its own. The template form is an inference from the seven functions that call it: retail addresses the pictures from the
// screen, and a function that takes the slots keeps a pointer to them (96.8%). A picture's corners are in 512ths of its
// texture.
template <class tScreen>
static inline void setSpinnerSlots(tScreen* screen, const cUnknown1F8C98* textures)
{
    screen->Slots[0].Id = textures->Unknown15E8[0];
    screen->Slots[0].X = 1.0f / 512.0f;
    screen->Slots[0].H = 227.0f / 512.0f;
    screen->Slots[0].Y = 1.0f / 512.0f;
    screen->Slots[0].W = 355.0f / 512.0f;
    screen->Slots[0].ScaleX = 178.0f;
    screen->Slots[0].ScaleY = 114.0f;
    screen->Slots[1].Id = textures->Unknown15E8[0];
    screen->Slots[1].X = 387.0f / 512.0f;
    screen->Slots[1].H = 511.0f / 512.0f;
    screen->Slots[1].Y = 133.0f / 512.0f;
    screen->Slots[1].W = 449.0f / 512.0f;
    screen->Slots[1].ScaleX = 159.0f;
    screen->Slots[1].ScaleY = 63.0f;
    screen->Slots[2].Id = textures->Unknown15E8[0];
    screen->Slots[2].X = 11.0f / 512.0f;
    screen->Slots[2].H = 71.0f / 512.0f;
    screen->Slots[2].Y = 441.0f / 512.0f;
    screen->Slots[2].W = 505.0f / 512.0f;
    screen->Slots[2].ScaleX = 33.0f;
    screen->Slots[2].ScaleY = 31.0f;
    screen->Slots[3].Id = textures->Unknown15E8[0];
    screen->Slots[3].X = 299.0f / 512.0f;
    screen->Slots[3].H = 511.0f / 512.0f;
    screen->Slots[3].Y = 1.0f / 512.0f;
    screen->Slots[3].W = 129.0f / 512.0f;
    screen->Slots[3].ScaleX = 65.0f;
    screen->Slots[3].ScaleY = 107.0f;
    screen->Slots[4].Id = textures->Unknown15E8[0];
    screen->Slots[4].X = 309.0f / 512.0f;
    screen->Slots[4].H = 347.0f / 512.0f;
    screen->Slots[4].Y = 245.0f / 512.0f;
    screen->Slots[4].W = 281.0f / 512.0f;
    screen->Slots[4].ScaleX = 19.0f;
    screen->Slots[4].ScaleY = 20.0f;
    screen->Slots[5].Id = textures->Unknown15E8[0];
    screen->Slots[5].X = 307.0f / 512.0f;
    screen->Slots[5].H = 355.0f / 512.0f;
    screen->Slots[5].Y = 155.0f / 512.0f;
    screen->Slots[5].W = 199.0f / 512.0f;
    screen->Slots[5].ScaleX = 23.0f;
    screen->Slots[5].ScaleY = 25.0f;
    screen->Slots[6].Id = textures->Unknown15E8[1];
    screen->Slots[6].X = 323.0f / 512.0f;
    screen->Slots[6].H = 375.0f / 512.0f;
    screen->Slots[6].Y = 13.0f / 512.0f;
    screen->Slots[6].W = 89.0f / 512.0f;
    screen->Slots[6].ScaleX = 39.0f;
    screen->Slots[6].ScaleY = 27.0f;
    screen->Slots[7].Id = textures->Unknown15E8[1];
    screen->Slots[7].X = 317.0f / 512.0f;
    screen->Slots[7].H = 371.0f / 512.0f;
    screen->Slots[7].Y = 113.0f / 512.0f;
    screen->Slots[7].W = 173.0f / 512.0f;
    screen->Slots[7].ScaleX = 31.0f;
    screen->Slots[7].ScaleY = 28.0f;
    screen->Slots[8].Id = textures->Unknown15E8[1];
    screen->Slots[8].X = 323.0f / 512.0f;
    screen->Slots[8].H = 377.0f / 512.0f;
    screen->Slots[8].Y = 197.0f / 512.0f;
    screen->Slots[8].W = 277.0f / 512.0f;
    screen->Slots[8].ScaleX = 41.0f;
    screen->Slots[8].ScaleY = 28.0f;
    screen->Slots[9].Id = textures->Unknown15E8[1];
    screen->Slots[9].X = 325.0f / 512.0f;
    screen->Slots[9].H = 373.0f / 512.0f;
    screen->Slots[9].Y = 309.0f / 512.0f;
    screen->Slots[9].W = 395.0f / 512.0f;
    screen->Slots[9].ScaleX = 44.0f;
    screen->Slots[9].ScaleY = 25.0f;
    screen->Slots[10].Id = textures->Unknown15E8[1];
    screen->Slots[10].X = 307.0f / 512.0f;
    screen->Slots[10].H = 395.0f / 512.0f;
    screen->Slots[10].Y = 419.0f / 512.0f;
    screen->Slots[10].W = 483.0f / 512.0f;
    screen->Slots[10].ScaleX = 33.0f;
    screen->Slots[10].ScaleY = 45.0f;
    screen->Slots[11].Id = textures->Unknown15E8[1];
    screen->Slots[11].X = 385.0f / 512.0f;
    screen->Slots[11].H = 461.0f / 512.0f;
    screen->Slots[11].Y = 23.0f / 512.0f;
    screen->Slots[11].W = 73.0f / 512.0f;
    screen->Slots[11].ScaleX = 26.0f;
    screen->Slots[11].ScaleY = 39.0f;
    screen->Slots[12].Id = textures->Unknown15E8[1];
    screen->Slots[12].X = 389.0f / 512.0f;
    screen->Slots[12].H = 483.0f / 512.0f;
    screen->Slots[12].Y = 109.0f / 512.0f;
    screen->Slots[12].W = 185.0f / 512.0f;
    screen->Slots[12].ScaleX = 39.0f;
    screen->Slots[12].ScaleY = 48.0f;
    screen->Slots[13].Id = textures->Unknown15E8[1];
    screen->Slots[13].X = 391.0f / 512.0f;
    screen->Slots[13].H = 489.0f / 512.0f;
    screen->Slots[13].Y = 213.0f / 512.0f;
    screen->Slots[13].W = 291.0f / 512.0f;
    screen->Slots[13].ScaleX = 40.0f;
    screen->Slots[13].ScaleY = 50.0f;
    screen->Slots[14].Id = textures->Unknown15E8[1];
    screen->Slots[14].X = 407.0f / 512.0f;
    screen->Slots[14].H = 503.0f / 512.0f;
    screen->Slots[14].Y = 305.0f / 512.0f;
    screen->Slots[14].W = 397.0f / 512.0f;
    screen->Slots[14].ScaleX = 47.0f;
    screen->Slots[14].ScaleY = 49.0f;
    screen->Slots[15].Id = textures->Unknown15E8[1];
    screen->Slots[15].X = 411.0f / 512.0f;
    screen->Slots[15].H = 497.0f / 512.0f;
    screen->Slots[15].Y = 419.0f / 512.0f;
    screen->Slots[15].W = 485.0f / 512.0f;
    screen->Slots[15].ScaleX = 34.0f;
    screen->Slots[15].ScaleY = 44.0f;
    screen->Slots[16].Id = textures->Unknown15E8[1];
    screen->Slots[16].X = 5.0f / 512.0f;
    screen->Slots[16].H = 311.0f / 512.0f;
    screen->Slots[16].Y = 3.0f / 512.0f;
    screen->Slots[16].W = 513.0f / 512.0f;
    screen->Slots[16].ScaleX = 256.0f;
    screen->Slots[16].ScaleY = 154.0f;
    screen->Slots[17].Id = textures->Unknown15E8[0];
    screen->Slots[17].X = 305.0f / 512.0f;
    screen->Slots[17].H = 325.0f / 512.0f;
    screen->Slots[17].Y = 479.0f / 512.0f;
    screen->Slots[17].W = 495.0f / 512.0f;
    screen->Slots[17].ScaleX = 9.0f;
    screen->Slots[17].ScaleY = 11.0f;
    screen->Slots[18].Id = textures->Unknown15E8[0];
    screen->Slots[18].X = 305.0f / 512.0f;
    screen->Slots[18].H = 325.0f / 512.0f;
    screen->Slots[18].Y = 497.0f / 512.0f;
    screen->Slots[18].W = 497.0f / 512.0f;
    screen->Slots[18].ScaleX = 1.0f;
    screen->Slots[18].ScaleY = 11.0f;
    screen->Slots[19].Id = textures->Unknown15E8[0];
    screen->Slots[19].X = 305.0f / 512.0f;
    screen->Slots[19].H = 325.0f / 512.0f;
    screen->Slots[19].Y = 499.0f / 512.0f;
    screen->Slots[19].W = 511.0f / 512.0f;
    screen->Slots[19].ScaleX = 7.0f;
    screen->Slots[19].ScaleY = 11.0f;
    screen->Slots[20].Id = textures->Unknown15E8[2];
    screen->Slots[20].X = 1.0f / 512.0f;
    screen->Slots[20].H = 371.0f / 512.0f;
    screen->Slots[20].Y = 1.0f / 512.0f;
    screen->Slots[20].W = 511.0f / 512.0f;
    screen->Slots[20].ScaleX = 256.0f;
    screen->Slots[20].ScaleY = 186.0f;
    screen->Slots[21].Id = textures->Unknown15E8[0];
    screen->Slots[21].X = 273.0f / 512.0f;
    screen->Slots[21].H = 367.0f / 512.0f;
    screen->Slots[21].Y = 295.0f / 512.0f;
    screen->Slots[21].W = 369.0f / 512.0f;
    screen->Slots[21].ScaleX = 38.0f;
    screen->Slots[21].ScaleY = 48.0f;
    screen->Slots[22].Id = textures->Unknown15E8[0];
    screen->Slots[22].X = 285.0f / 512.0f;
    screen->Slots[22].H = 359.0f / 512.0f;
    screen->Slots[22].Y = 371.0f / 512.0f;
    screen->Slots[22].W = 465.0f / 512.0f;
    screen->Slots[22].ScaleX = 48.0f;
    screen->Slots[22].ScaleY = 38.0f;
    screen->Slots[23].Id = textures->Unknown15E8[0];
    screen->Slots[23].X = 229.0f / 512.0f;
    screen->Slots[23].H = 275.0f / 512.0f;
    screen->Slots[23].Y = 451.0f / 512.0f;
    screen->Slots[23].W = 497.0f / 512.0f;
    screen->Slots[23].ScaleX = 24.0f;
    screen->Slots[23].ScaleY = 24.0f;
    screen->Slots[24].Id = textures->Unknown15E8[0];
    screen->Slots[24].X = 229.0f / 512.0f;
    screen->Slots[24].H = 275.0f / 512.0f;
    screen->Slots[24].Y = 397.0f / 512.0f;
    screen->Slots[24].W = 443.0f / 512.0f;
    screen->Slots[24].ScaleX = 24.0f;
    screen->Slots[24].ScaleY = 24.0f;
    screen->Slots[25].Id = textures->Unknown15E8[0];
    screen->Slots[25].X = 305.0f / 512.0f;
    screen->Slots[25].H = 325.0f / 512.0f;
    screen->Slots[25].Y = 495.0f / 512.0f;
    screen->Slots[25].W = 479.0f / 512.0f;
    screen->Slots[25].ScaleX = 9.0f;
    screen->Slots[25].ScaleY = 11.0f;
    screen->Slots[26].Id = textures->Unknown15E8[0];
    screen->Slots[26].X = 305.0f / 512.0f;
    screen->Slots[26].H = 325.0f / 512.0f;
    screen->Slots[26].Y = 497.0f / 512.0f;
    screen->Slots[26].W = 497.0f / 512.0f;
    screen->Slots[26].ScaleX = 1.0f;
    screen->Slots[26].ScaleY = 11.0f;
    screen->Slots[27].Id = textures->Unknown15E8[0];
    screen->Slots[27].X = 305.0f / 512.0f;
    screen->Slots[27].H = 325.0f / 512.0f;
    screen->Slots[27].Y = 511.0f / 512.0f;
    screen->Slots[27].W = 499.0f / 512.0f;
    screen->Slots[27].ScaleX = 7.0f;
    screen->Slots[27].ScaleY = 11.0f;
}
#endif

INCLUDE_ASM("main/loadmodules", unknownSlot10__12c1PTrackLoad);
#ifdef SKIP_ASM
int c1PTrackLoad::unknownSlot10()
{
    if (D_00343050->func_002148C8() && func_001F9D28(Unknown04)) {
        UnknownE24 = true;
        setSpinnerSlots(this, Unknown04);
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/loadmodules", func_00246700__12c1PTrackLoad);
#ifdef SKIP_ASM
void c1PTrackLoad::func_00246700()
{
    int mode = D_0032B390.Roster.Unknown320;
    if (D_0032B390.Unknown3708 == 1) {
        mode = D_0032B390.Unknown3818;
    }
    switch (mode) {
    case 1:
    case 6:
        func_0017CC80(Texts[0], func_002C5160(getTexts(), 0xE2B));
        break;
    case 2:
    case 3:
    case 7:
        func_0017CC80(Texts[0], func_002C5160(getTexts(), 0xE71));
        break;
    case 8:
    case 9:
        return;
    default:
        func_0017CC80(Texts[0], func_002C5160(getTexts(), 0xE2F));
        break;
    }
    switch (mode) {
    case 6:
        func_0017CC80(Texts[1], func_002C5160(getTexts(), 0xE2E));
        break;
    case 2:
    case 4:
        func_0017CC80(Texts[1], func_002C5160(getTexts(), 0xE2C));
        break;
    case 7:
        func_0017CC80(Texts[1], func_002C5160(getTexts(), 0xE72));
        break;
    case 3:
    case 5:
        func_0017CC80(Texts[1], func_002C5160(getTexts(), 0xE2D));
        break;
    default:
        func_0017CC80(Texts[1], func_002C5160(getTexts(), 0xE2A));
        break;
    }
    func_0017CC80(Texts[2], func_002C5160(getTexts(), D_0032B390.func_0016B650(func_00245598())));
    int rider = D_0032B390.func_00164330(D_0032B390.func_00166580(0));
    func_0017CC80(Texts[3], func_002C5160(getTexts(), 0x11D));
    func_0017CC80(Texts[4], func_002C5160(getTexts(), 0x11F));
    func_0017CC80(Texts[5], func_002C5160(getTexts(), 0x124));
    func_0017CC80(Texts[6], func_002C5160(getTexts(), 0x11E));
    func_0017CC80(Texts[7], func_002C5160(getTexts(), 0x121));
    func_0017CC80(Texts[8], func_002C5160(getTexts(), 0x120));
    func_0017CC80(Texts[9], func_002C5160(getTexts(), 0x123));
    func_0017CC80(Texts[10], func_002C5160(getTexts(), 0x11C));
    func_0017CC80(Texts[11], D_0032B390.func_0016B330(func_00245598()));
    func_0017CC80(Texts[12], D_0032B390.func_0016B3F8(func_00245598()));
    func_0017CC80(Texts[13], D_0032B390.func_0016B4C0(func_00245598()));
    func_0017CC80(Texts[14], D_0032B390.func_0016B588(func_00245598()));
    func_0017CCB8(Texts[15], getRiderName(rider));
    func_0017CC80(Texts[16], D_0032B390.func_00164808(D_0032B390.func_00166580(0)));
    int level = getLevel(0);
    if (level == 6) {
        func_0017CE38(Texts[17], func_002C5160(getTexts(), 0xC9E));
    } else {
        func_0017CE70(Texts[17], "%d", level + 1);
    }
    switch (D_0032B390.func_00163E28(mode, func_00245598())) {
    case 0:
        func_0017CC80(Texts[18], func_002C5160(getTexts(), 0x12F));
        break;
    case 1:
        func_0017CC80(Texts[18], func_002C5160(getTexts(), 0x135));
        break;
    case 2:
        func_0017CC80(Texts[18], func_002C5160(getTexts(), 0x12C));
        break;
    default:
        func_0017CC80(Texts[18], func_002C5160(getTexts(), 0x132));
        break;
    }
    Unknown40C.func_001F11C0(1, 1, 2, 0, 0, func_0017CC48(Texts[0]));
    Unknown40C.func_001F11C0(2, 1, 70, 3, 0, 1000);
    Unknown40C.func_001F11C0(19, 1, 1, 0, 0, 130);
    Unknown40C.func_001F11C0(4, 1, 70, 3, 0, 1000);
    Unknown40C.func_001F11C0(17, 1, 2, 0, 0, func_0017CC48(Texts[18]) + 60);
    Unknown40C.func_001F11C0(5, 2, 2, 0, 0, func_0017CC48(Texts[2]));
    Unknown40C.func_001F11C0(6, 2, 60, 3, 0, 1000);
    Unknown40C.func_001F11C0(7, 3, 50, 2, 400, 1000);
    Unknown40C.func_001F11C0(8, 3, 70, 3, 0, 1000);
    Unknown40C.func_001F11C0(9, 3, 2, 0, 0, func_0017CC48(Texts[11]) + 20);
    Unknown40C.func_001F11C0(10, 4, 2, 0, 0, func_0017CC48(Texts[12]) + 20);
    Unknown40C.func_001F11C0(11, 5, 2, 0, 0, func_0017CC48(Texts[13]) + 20);
    Unknown40C.func_001F11C0(12, 6, 2, 0, 0, func_0017CC48(Texts[14]) + 20);
    Unknown40C.func_001F11C0(13, 7, 50, 3, 0, 1000);
    Unknown40C.func_001F11C0(14, 7, 2, 0, 0, func_0017CC48(Texts[15]) + 20);
    Unknown40C.func_001F11C0(15, 8, 2, 0, 0, func_0017CC48(Texts[16]) + 20);
    Unknown40C.func_001F11C0(16, 9, 2, 0, 0, func_0017CC48(Texts[17]) + 20);
}
#endif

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

INCLUDE_ASM("main/loadmodules", unknownSlot7__12c1PTrackLoad);
#ifdef SKIP_ASM
void c1PTrackLoad::unknownSlot7()
{
    int mode = D_0032B390.Roster.Unknown320;
    if (D_0032B390.Unknown3708 == 1) {
        mode = D_0032B390.Unknown3818;
    }
    float scale = 80.0f / Slots[1].ScaleY;
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    if (UnknownE24) {
        func_00244FC8(Slots);
        func_002449F8(Slots);
        for (int i = 0; i < 3; i++) {
            tLoadPicture* picture = &Pictures[i];
            if (picture->Unknown00 == 1) {
                switch (i) {
                case 0:
                    func_002447A8(Slots, picture->Texture, 23.0f, 100.0f, Texts[1], Unknown40C.func_001F1488(4), 208.0f, 7);
                    break;
                case 1:
                    func_002447A8(Slots, picture->Texture, 23.0f, 199.0f, 0, Unknown40C.func_001F1488(8), 162.0f, 7);
                    break;
                case 2:
                    func_002447A8(Slots, picture->Texture, 23.0f, 300.0f, 0, Unknown40C.func_001F1488(13), 192.0f, 7);
                    break;
                }
            }
        }
        graphics->func_001E9458(8);
        D_00337FE8.setColour(1.0f, 0.45f, 0.45f, 0.45f);
        D_00337FE8.Colour.A *= Unknown40C.func_001F1488(6);
        func_0014EED0(&Slots[1], 320.0f, 0.0f, 0, 1.8f, scale);
        float width = Slots[1].ScaleX * 1.8f;
        float height = Slots[1].ScaleY * scale;
        graphics->func_001E9458(9);
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        float size = Unknown40C.func_001F1488(7);
        if (func_00245598() != 7) {
            func_0014EED0(&Slots[2], width * D_0032B390.func_0016B6D8(func_00245598()) + 320.0f,
                          height * D_0032B390.func_0016B7B0(func_00245598()) + 0.0f, 0x60, size, size);
        }
        graphics->func_001E9458(8);
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        D_00337FE8.Colour.A *= Unknown40C.func_001F1488(2);
        if (mode == 4 || mode == 5) {
            func_0014EED0(&Slots[0], 10.0f, 0.0f, 0, 0.9f, 0.9f);
        }
        func_00244540(Slots, D_00337C58->Unknown08);
    }
}
#endif

INCLUDE_ASM("main/loadmodules", unknownSlot8__12c1PTrackLoad);
#ifdef SKIP_ASM
void c1PTrackLoad::unknownSlot8()
{
    int mode = D_0032B390.Roster.Unknown320;
    if (D_0032B390.Unknown3708 == 1) {
        mode = D_0032B390.Unknown3818;
    }
    D_00337C58->Unknown724->func_001E9458(10);
    cUnknown19DEC0 title;
    cUnknown19E388 line;
    title.func_0019E380(&Font1);
    title.setSound(1);
    line.func_0019E380(&Font0);
    line.setSound(1);
    if (mode == 4 || mode == 5) {
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        Font1.func_0019D568(1.1f, 15.0f, 25.0f, func_002C5160(getTexts(), 0xE73));
        Font1.func_0019D568(1.1f, 46.0f, 54.0f, func_002C5160(getTexts(), 0xE74));
    } else {
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        title.func_0019DF90(0, 1.2f, 30.0f, 30.0f, Texts[0], Unknown40C.func_001F1448(1), 0, 1);
    }
    D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.537f, 0.773f, 0.827f));
    title.func_0019DF90(0, 0.8f, 395.0f, 30.0f, Texts[2], Unknown40C.func_001F1448(5), 0, 1);
    D_00337FE8.setColour(1.0f, 0.0f, 0.0f, 0.0f);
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
    if (mode == 4 || mode == 5) {
        Font0.righttext(460.0f, 131.0f, Texts[10], 1.16f);
        line.func_0019E460(0, 1.16f, 475.0f, 131.0f, Texts[18], Unknown40C.func_001F1448(17), 0, Unknown40C.Step == 1);
    }
    y = 186.0f;
    line.func_0019E460(0, 1.16f, 475.0f, y, Texts[11], Unknown40C.func_001F1448(9), 0, Unknown40C.Step == 3);
    y += 26.0f;
    line.func_0019E460(0, 1.16f, 475.0f, y, Texts[12], Unknown40C.func_001F1448(10), 0, Unknown40C.Step == 4);
    y += 26.0f;
    line.func_0019E460(0, 1.16f, 475.0f, y, Texts[13], Unknown40C.func_001F1448(11), 0, Unknown40C.Step == 5);
    y += 26.0f;
    line.func_0019E460(0, 1.16f, 475.0f, y, Texts[14], Unknown40C.func_001F1448(12), 0, Unknown40C.Step == 6);
    y += 39.0f;
    line.func_0019E460(0, 1.16f, 475.0f, y, Texts[15], Unknown40C.func_001F1448(14), 0, Unknown40C.Step == 7);
    y += 26.0f;
    line.func_0019E460(0, 1.16f, 475.0f, y, Texts[16], Unknown40C.func_001F1448(15), 0, Unknown40C.Step == 8);
    y += 26.0f;
    line.func_0019E460(0, 1.16f, 475.0f, y, Texts[17], Unknown40C.func_001F1448(16), 0, Unknown40C.Step == 9);
}
#endif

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
    Unknown04->func_001F7F28();
    Unknown04->func_001F9A80(0x2CC, 1);
    Unknown40C = false;
    for (int i = 0; i < 2; i++) {
        tLoadPicture* picture = &Pictures[i];
        picture->init();
        switch (i) {
        case 0:
            func_00245B68(D_0032B390.func_00164330(D_0032B390.func_00166580(0)), picture->File);
            strcpy(picture->Name, "ldr1");
            break;
        case 1:
            func_00245B68(D_0032B390.func_00164330(D_0032B390.func_00166580(1)), picture->File);
            strcpy(picture->Name, "ldr2");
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
        Unknown40C = true;
        setSpinnerSlots(this, Unknown04);
        Unknown04->func_001F9E90(0xC7, 0x11);
        Unknown04->func_001F9E90(0xC6, 0x12);
        Unknown04->func_001F9E90(0xC5, 0x13);
        Unknown04->func_001F9E90(0xC4, 0x19);
        Unknown04->func_001F9E90(0xC3, 0x1A);
        Unknown04->func_001F9E90(0xC2, 0x1B);
        return 1;
    }
    return 0;
}
#endif

INCLUDE_RODATA("main/loadmodules", D_003A4F78);

INCLUDE_RODATA("main/loadmodules", D_003A4F80);

INCLUDE_ASM("main/loadmodules", func_002485F8__12c2PTrackLoad);
#ifdef SKIP_ASM
void c2PTrackLoad::func_002485F8()
{
    int mode = D_0032B390.Roster.Unknown320;
    if (D_0032B390.Unknown3708 == 1) {
        mode = D_0032B390.Unknown3818;
    }
    D_003463F8[0] = 0xE81;
    D_003463F8[1] = 0xE82;
    D_003463F8[2] = 0xE83;
    D_003463F8[3] = 0xE84;
    switch (mode) {
    case 1:
    case 6:
        func_0017CC80(Texts[0], func_002C5160(getTexts(), 0xE2B));
        break;
    case 2:
    case 3:
    case 7:
        func_0017CC80(Texts[0], func_002C5160(getTexts(), 0xE71));
        break;
    case 8:
    case 9:
        return;
    default:
        func_0017CC80(Texts[0], func_002C5160(getTexts(), 0xE2F));
        break;
    }
    switch (mode) {
    case 6:
        func_0017CC80(Texts[1], func_002C5160(getTexts(), 0xE2E));
        break;
    case 2:
    case 4:
        func_0017CC80(Texts[1], func_002C5160(getTexts(), 0xE2C));
        break;
    case 7:
        func_0017CC80(Texts[1], func_002C5160(getTexts(), 0xE72));
        break;
    case 3:
    case 5:
        func_0017CC80(Texts[1], func_002C5160(getTexts(), 0xE2D));
        break;
    default:
        func_0017CC80(Texts[1], func_002C5160(getTexts(), 0xE2A));
        break;
    }
    int rider0 = D_0032B390.func_00164330(D_0032B390.func_00166580(0));
    int rider1 = D_0032B390.func_00164330(D_0032B390.func_00166580(1));
    func_0017CCB8(Texts[8], getRiderName(rider0));
    func_0017CCB8(Texts[9], getRiderName(rider1));
    func_0017CC80(Texts[2], func_002C5160(getTexts(), 0x120));
    func_0017CC80(Texts[7], func_002C5160(getTexts(), 0x123));
    func_0017CC80(Texts[3], func_002C5160(getTexts(), D_003463F8[0]));
    func_0017CC80(Texts[4], func_002C5160(getTexts(), D_003463F8[1]));
    func_0017CC80(Texts[5], func_002C5160(getTexts(), D_003463F8[2]));
    func_0017CC80(Texts[6], func_002C5160(getTexts(), D_003463F8[3]));
    func_0017CC80(Texts[10], D_0032B390.func_00164808(D_0032B390.func_00166580(0)));
    func_0017CC80(Texts[11], D_0032B390.func_00164808(D_0032B390.func_00166580(1)));
    int level0 = getLevel(0);
    int level1 = getLevel(1);
    if (level0 == 6) {
        func_0017CE38(Texts[12], func_002C5160(getTexts(), 0xC9E));
    } else {
        func_0017CE70(Texts[12], "%d", level0 + 1);
    }
    if (level1 == 6) {
        func_0017CE38(Texts[13], func_002C5160(getTexts(), 0xC9E));
    } else {
        func_0017CE70(Texts[13], "%d", level1 + 1);
    }
}
#endif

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

INCLUDE_ASM("main/loadmodules", unknownSlot7__12c2PTrackLoad);
#ifdef SKIP_ASM
void c2PTrackLoad::unknownSlot7()
{
    if (Unknown40C) {
        func_00244FC8(Slots);
        func_002449F8(Slots);
        cFE3DProgressBar bar(0, 0);
        bar.func_002B3920(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        bar.func_002B38F8(tVec4F(1.0f, 1.0f, 0.471f, 0.039f));
        bar.func_002B38A8(tVec4F(1.0f, 1.0f, 0.0f, 0.0f));
        tRiderStat stats[2][4];
        D_0032B390.func_00164638(D_0032B390.func_00166580(0), stats[0]);
        D_0032B390.func_00164638(D_0032B390.func_00166580(1), stats[1]);
        bar.func_002B3820(10.0f);
        float y = 237.0f;
        for (int i = 0; i < 4; i++) {
            bar.func_002B3818(0xC3);
            bar.func_002B3808(0xC4);
            bar.func_002B3810(0xC2);
            bar.func_002B38A0(1);
            float width = stats[0][i].Total * 3.75f;
            bar.func_002B3860(width);
            bar.Unknown150 = stats[0][i].Total;
            bar.func_002B3950(stats[0][i].Unknown04);
            bar.Unknown158 = static_cast<float>(stats[0][i].Unknown04) + stats[0][i].BoardBonus;
            bar.func_002B37E8(stats[0][i].Total, 1.0f);
            bar.func_002ACB20(t4Vector(215.0f - width, y, 0.0f, 1.0f));
            bar.unknownSlot11();

            bar.func_002B3818(0xC6);
            bar.func_002B3808(0xC7);
            bar.func_002B3810(0xC5);
            bar.func_002B38A0(0);
            bar.func_002B3860(stats[1][i].Total * 3.75f);
            bar.Unknown150 = stats[1][i].Total;
            bar.func_002B3950(stats[1][i].Unknown04);
            bar.Unknown158 = static_cast<float>(stats[1][i].Unknown04) + stats[1][i].BoardBonus;
            bar.func_002B37E8(stats[1][i].Total, 1.0f);
            bar.func_002ACB20(t4Vector(425.0f, y, 0.0f, 1.0f));
            bar.unknownSlot11();
            y += bar.getSize().Vector.Y + 10.0f;
        }
        for (int i = 0; i < 2; i++) {
            tLoadPicture* picture = &Pictures[i];
            if (picture->Unknown00 == 1) {
                switch (i) {
                case 0:
                    func_002447A8(Slots, picture->Texture, 23.0f, 100.0f, 0, 1.0f, 192.0f, 7);
                    break;
                case 1:
                    func_002447A8(Slots, picture->Texture, 360.0f, 100.0f, 0, 1.0f, 192.0f, 7);
                    break;
                }
            }
        }
        func_00244540(Slots, D_00337C58->Unknown08);
    }
}
#endif

INCLUDE_ASM("main/loadmodules", func_00249250__12c2PTrackLoadffff);
#ifdef SKIP_ASM
void c2PTrackLoad::func_00249250(float x, float y, float w, float h)
{
    D_00337C58->Unknown724->SetTexture(-1, 0);
    w *= 0.5f;
    D_00337FE8.func_0019B2A0(x - w, y, w, h, tARGB(0.0f, 0.0f, 0.0f, 0.0f), tARGB(1.0f, 0.0f, 0.0f, 0.0f),
                             tARGB(0.0f, 0.0f, 0.0f, 0.0f), tARGB(1.0f, 0.0f, 0.0f, 0.0f));
    D_00337FE8.func_0019B2A0(x, y, w, h, tARGB(1.0f, 0.0f, 0.0f, 0.0f), tARGB(0.0f, 0.0f, 0.0f, 0.0f),
                             tARGB(1.0f, 0.0f, 0.0f, 0.0f), tARGB(0.0f, 0.0f, 0.0f, 0.0f));
}
#endif

INCLUDE_ASM("main/loadmodules", unknownSlot8__12c2PTrackLoad);
#ifdef SKIP_ASM
void c2PTrackLoad::unknownSlot8()
{
    int mode = D_0032B390.Roster.Unknown320;
    if (D_0032B390.Unknown3708 == 1) {
        mode = D_0032B390.Unknown3818;
    }
    D_00337C58->Unknown724->func_001E9458(6);
    switch (mode) {
    case 8:
    case 9:
        break;
    default:
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        Font1.text(30.0f, 30.0f, Texts[0], 1.2f);
        Font1.textExtent(Texts[0], 0, 1.2f);
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        func_00249250(320.0f, 197.0f, 600.0f, 2.0f);
        Font1.centertext(320.0f, 205.0f, Texts[2], 0.7f);
        func_00249250(320.0f, 227.0f, 600.0f, 2.0f);
        Font1.centertext(320.0f, 235.0f, Texts[3], 0.7f);
        Font1.centertext(320.0f, 255.0f, Texts[4], 0.7f);
        Font1.centertext(320.0f, 275.0f, Texts[5], 0.7f);
        Font1.centertext(320.0f, 295.0f, Texts[6], 0.7f);
        func_00249250(320.0f, 317.0f, 600.0f, 2.0f);
        Font1.centertext(320.0f, 325.0f, Texts[7], 0.7f);
        func_00249250(320.0f, 347.0f, 600.0f, 2.0f);
        D_00337FE8.setColour(1.0f, 0.0f, 0.0f, 0.0f);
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
    Unknown04->func_001F7F28();
    Unknown04->func_001F9A80(0x2CC, 1);
    UnknownF14 = false;
}
#endif

INCLUDE_ASM("main/loadmodules", unknownSlot10__9c1PFELoad);
#ifdef SKIP_ASM
int c1PFELoad::unknownSlot10()
{
    if (D_00343050->func_002148C8() && func_001F9D28(Unknown04)) {
        UnknownF14 = true;
        setSpinnerSlots(this, Unknown04);
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/loadmodules", func_0024A188__9c1PFELoad);
#ifdef SKIP_ASM
// 98.8%, see doc/problematic_functions.md
void c1PFELoad::func_0024A188()
{
    int rider = D_0032B390.func_00164330(D_0032B390.func_00166580(0));
    tAIUnknown3294* record = getRecord(0);
    switch (getMode(&D_0032B390.Roster)) {
    case 1:
        func_0017CC80(Texts[0], func_002C5160(getTexts(), 0xE7D));
        break;
    case 2:
    case 3:
    case 7:
        func_0017CC80(Texts[0], func_002C5160(getTexts(), 0xE7E));
        break;
    case 4:
    case 5:
        func_0017CC80(Texts[0], func_002C5160(getTexts(), 0xE7F));
        break;
    }
    switch (D_0032B390.Roster.Unknown320) {
    case 6:
        func_0017CC80(Texts[1], func_002C5160(getTexts(), 0xE2E));
        break;
    case 2:
    case 4:
        func_0017CC80(Texts[1], func_002C5160(getTexts(), 0xE2C));
        break;
    case 7:
        func_0017CC80(Texts[1], func_002C5160(getTexts(), 0xE72));
        break;
    case 3:
    case 5:
        func_0017CC80(Texts[1], func_002C5160(getTexts(), 0xE2D));
        break;
    default:
        func_0017CC80(Texts[1], func_002C5160(getTexts(), 0xE2A));
        break;
    }
    func_0017CC80(Texts[2], func_002C5160(getTexts(), D_0032B390.func_0016B650(D_0032B390.Roster.Unknown31C)));
    func_0017CC80(Texts[3], func_002C5160(getTexts(), 0x121));
    func_0017CC80(Texts[5], func_002C5160(getTexts(), 0x123));
    func_0017CC80(Texts[4], func_002C5160(getTexts(), 0x120));
    func_0017CC80(Texts[6], func_002C5160(getTexts(), 0x125));
    func_0017CC80(Texts[7], func_002C5160(getTexts(), 0x126));
    func_0017CC80(Texts[8], func_002C5160(getTexts(), 0x127));
    func_0017CC80(Texts[9], func_002C5160(getTexts(), 0x128));
    func_0017CC80(Texts[10], func_002C5160(getTexts(), 0x129));
    func_0017CC80(Texts[11], func_002C5160(getTexts(), 0x12A));
    func_0017CC80(Texts[12], func_002C5160(getTexts(), 0x12B));
    func_0017CCB8(Texts[13], getRiderName(rider));
    func_0017CC80(Texts[14], D_0032B390.func_00164808(D_0032B390.func_00166580(0)));
    int level0 = getLevel(0);
    if (level0 == 6) {
        func_0017CE38(Texts[15], func_002C5160(getTexts(), 0xC9E));
    } else {
        func_0017CE70(Texts[15], "%d", level0 + 1);
    }
    func_0017CE70(Texts[16], "%d", record->Unknown48);
    func_0017CE70(Texts[17], "%d", record->Unknown1C);
    func_0017CE70(Texts[18], "%d", record->Unknown10);
    func_0017CE70(Texts[19], "%d", record->Unknown14);
    func_00243B88(EA::Math::floatToInt(record->Unknown5C * 100.0f), Texts[20]);
    func_00243B88(EA::Math::floatToInt(record->Unknown60 * 100.0f), Texts[21]);
    func_00243B88(EA::Math::floatToInt(record->Unknown64 * 100.0f), Texts[22]);
    Unknown40C.func_001F11C0(1, 1, 1, 0, 0, func_0017CC48(Texts[0]));
    Unknown40C.func_001F11C0(2, 2, 1, 0, 0, func_0017CC48(Texts[1]));
    Unknown40C.func_001F11C0(3, 3, 1, 0, 0, func_0017CC48(Texts[2]));
    Unknown40C.func_001F11C0(4, 4, 70, 3, 0, 1000);
    Unknown40C.func_001F11C0(5, 4, 1, 0, 0, func_0017CC48(Texts[13]) + 8);
    Unknown40C.func_001F11C0(6, 5, 1, 0, 0, func_0017CC48(Texts[15]) + 8);
    Unknown40C.func_001F11C0(7, 6, 1, 0, 0, func_0017CC48(Texts[14]) + 8);
    Unknown40C.func_001F11C0(8, 7, 1, 0, 0, func_0017CC48(Texts[16]) + 8);
    Unknown40C.func_001F11C0(9, 8, 1, 0, 0, func_0017CC48(Texts[17]) + 8);
    Unknown40C.func_001F11C0(10, 9, 1, 0, 0, func_0017CC48(Texts[18]) + 8);
    Unknown40C.func_001F11C0(11, 10, 1, 0, 0, func_0017CC48(Texts[19]) + 8);
    Unknown40C.func_001F11C0(12, 11, 1, 0, 0, func_0017CC48(Texts[20]) + 8);
    Unknown40C.func_001F11C0(13, 12, 1, 0, 0, func_0017CC48(Texts[21]) + 8);
    Unknown40C.func_001F11C0(14, 13, 1, 0, 0, func_0017CC48(Texts[22]) + 60);
}
#endif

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

INCLUDE_ASM("main/loadmodules", unknownSlot7__9c1PFELoad);
#ifdef SKIP_ASM
void c1PFELoad::unknownSlot7()
{
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    if (UnknownF14) {
        func_00244FC8(Slots);
        func_002449F8(Slots);
        graphics->func_001E9458(7);
        tARGB white;
        white.A = 1.0f;
        white.R = 1.0f;
        white.G = 1.0f;
        white.B = 1.0f;
        D_00337FE8.func_0014EEE8(white);
        func_0014EED0(&Slots[16], 28.0f, 235.0f, 0x40, 1.15f, 1.15f);
        func_00244540(Slots, D_00337C58->Unknown08);
    }
}
#endif

INCLUDE_ASM("main/loadmodules", unknownSlot8__9c1PFELoad);
#ifdef SKIP_ASM
void c1PFELoad::unknownSlot8()
{
    D_00337C58->Unknown724->func_001E9458(12);
    cUnknown19DEC0 title;
    cUnknown19E388 line;
    title.func_0019E380(&Font1);
    title.setSound(1);
    line.func_0019E380(&Font0);
    line.setSound(1);
    D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
    title.func_0019DF90(0, 1.2f, 30.0f, 30.0f, Texts[0], Unknown40C.func_001F1448(1), 0, 1);
    D_00337FE8.setColour(1.0f, 0.0f, 0.0f, 0.0f);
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
    line.func_0019E460(0, 1.16f, 475.0f, y, Texts[13], Unknown40C.func_001F1448(5), 0, Unknown40C.Step == 4);
    y += 26.0f;
    line.func_0019E460(0, 1.16f, 475.0f, y, Texts[15], Unknown40C.func_001F1448(6), 0, Unknown40C.Step == 5);
    y += 26.0f;
    line.func_0019E460(0, 1.16f, 475.0f, y, Texts[14], Unknown40C.func_001F1448(7), 0, Unknown40C.Step == 6);
    y += 40.0f;
    line.func_0019E460(0, 1.16f, 475.0f, y, Texts[16], Unknown40C.func_001F1448(8), 0, Unknown40C.Step == 7);
    y += 26.0f;
    line.func_0019E460(0, 1.16f, 475.0f, y, Texts[17], Unknown40C.func_001F1448(9), 0, Unknown40C.Step == 8);
    y += 26.0f;
    line.func_0019E460(0, 1.16f, 475.0f, y, Texts[18], Unknown40C.func_001F1448(10), 0, Unknown40C.Step == 9);
    y += 26.0f;
    line.func_0019E460(0, 1.16f, 475.0f, y, Texts[19], Unknown40C.func_001F1448(11), 0, Unknown40C.Step == 10);
    y += 40.0f;
    line.func_0019E460(0, 1.16f, 475.0f, y, Texts[20], Unknown40C.func_001F1448(12), 0, Unknown40C.Step == 11);
    y += 26.0f;
    line.func_0019E460(0, 1.16f, 475.0f, y, Texts[21], Unknown40C.func_001F1448(13), 0, Unknown40C.Step == 12);
    y += 26.0f;
    line.func_0019E460(0, 1.16f, 475.0f, y, Texts[22], Unknown40C.func_001F1448(14), 0, Unknown40C.Step == 13);
}
#endif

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
    Unknown04->func_001F7F28();
    Unknown04->func_001F9A80(0x2CC, 1);
    Unknown116C = false;
    for (int i = 0; i < 2; i++) {
        tLoadPicture* picture = &Pictures[i];
        picture->init();
        switch (i) {
        case 0:
            func_00245B68(D_0032B390.func_00164330(D_0032B390.func_00166580(0)), picture->File);
            strcpy(picture->Name, "ldr1");
            break;
        case 1:
            func_00245B68(D_0032B390.func_00164330(D_0032B390.func_00166580(1)), picture->File);
            strcpy(picture->Name, "ldr2");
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
        Unknown116C = true;
        setSpinnerSlots(this, Unknown04);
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

INCLUDE_ASM("main/loadmodules", func_0024BBD0__9c2PFELoad);
#ifdef SKIP_ASM
// 99.5%, see doc/problematic_functions.md
void c2PFELoad::func_0024BBD0()
{
    int rider0 = D_0032B390.func_00164330(D_0032B390.func_00166580(0));
    int rider1 = D_0032B390.func_00164330(D_0032B390.func_00166580(1));
    tAIUnknown3294* record0 = getRecord(0);
    tAIUnknown3294* record1 = getRecord(1);
    switch (getMode(&D_0032B390.Roster)) {
    case 1:
        func_0017CC80(Texts[0], func_002C5160(getTexts(), 0xE7D));
        break;
    case 2:
    case 3:
    case 7:
        func_0017CC80(Texts[0], func_002C5160(getTexts(), 0xE7E));
        break;
    }
    switch (D_0032B390.Roster.Unknown320) {
    case 6:
        func_0017CC80(Texts[1], func_002C5160(getTexts(), 0xE2E));
        break;
    case 2:
    case 4:
        func_0017CC80(Texts[1], func_002C5160(getTexts(), 0xE2C));
        break;
    case 7:
        func_0017CC80(Texts[1], func_002C5160(getTexts(), 0xE2C));
        break;
    case 3:
    case 5:
        func_0017CC80(Texts[1], func_002C5160(getTexts(), 0xE2D));
        break;
    default:
        func_0017CC80(Texts[1], func_002C5160(getTexts(), 0xE2A));
        break;
    }
    func_0017CC80(Texts[2], func_002C5160(getTexts(), D_0032B390.func_0016B650(D_0032B390.Roster.Unknown31C)));
    func_0017CC80(Texts[3], func_002C5160(getTexts(), 0x121));
    func_0017CC80(Texts[4], func_002C5160(getTexts(), 0x120));
    func_0017CC80(Texts[5], func_002C5160(getTexts(), 0x123));
    func_0017CC80(Texts[6], func_002C5160(getTexts(), 0x125));
    func_0017CC80(Texts[7], func_002C5160(getTexts(), 0x126));
    func_0017CC80(Texts[8], func_002C5160(getTexts(), 0x127));
    func_0017CC80(Texts[9], func_002C5160(getTexts(), 0x128));
    func_0017CC80(Texts[10], func_002C5160(getTexts(), 0x129));
    func_0017CC80(Texts[11], func_002C5160(getTexts(), 0x12A));
    func_0017CC80(Texts[12], func_002C5160(getTexts(), 0x12B));
    func_0017CCB8(Texts[13], getRiderName(rider0));
    func_0017CC80(Texts[14], D_0032B390.func_00164808(D_0032B390.func_00166580(0)));
    int level0 = getLevel(0);
    if (level0 == 6) {
        func_0017CE38(Texts[15], func_002C5160(getTexts(), 0xC9E));
    } else {
        func_0017CE70(Texts[15], "%d", level0 + 1);
    }
    func_0017CE70(Texts[16], "%d", record0->Unknown48);
    func_0017CE70(Texts[17], "%d", record0->Unknown1C);
    func_0017CE70(Texts[18], "%d", record0->Unknown10);
    func_0017CE70(Texts[19], "%d", record0->Unknown14);
    func_00243B88(EA::Math::floatToInt(record0->Unknown5C * 100.0f), Texts[20]);
    func_00243B88(EA::Math::floatToInt(record0->Unknown60 * 100.0f), Texts[21]);
    func_00243B88(EA::Math::floatToInt(record0->Unknown64 * 100.0f), Texts[22]);
    func_0017CCB8(Texts[23], getRiderName(rider1));
    func_0017CC80(Texts[24], D_0032B390.func_00164808(D_0032B390.func_00166580(1)));
    int level1 = getLevel(1);
    if (level1 == 6) {
        func_0017CE38(Texts[25], func_002C5160(getTexts(), 0xC9E));
    } else {
        func_0017CE70(Texts[25], "%d", level1 + 1);
    }
    func_0017CE70(Texts[26], "%d", record1->Unknown48);
    func_0017CE70(Texts[27], "%d", record1->Unknown1C);
    func_0017CE70(Texts[28], "%d", record1->Unknown10);
    func_0017CE70(Texts[29], "%d", record1->Unknown14);
    func_00243B88(EA::Math::floatToInt(record1->Unknown5C * 100.0f), Texts[30]);
    func_00243B88(EA::Math::floatToInt(record1->Unknown60 * 100.0f), Texts[31]);
    func_00243B88(EA::Math::floatToInt(record1->Unknown64 * 100.0f), Texts[32]);
}
#endif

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

INCLUDE_ASM("main/loadmodules", unknownSlot7__9c2PFELoad);
#ifdef SKIP_ASM
void c2PFELoad::unknownSlot7()
{
    if (Unknown116C) {
        func_00244FC8(Slots);
        func_002449F8(Slots);
        tARGB white;
        white.A = 1.0f;
        white.R = 1.0f;
        white.G = 1.0f;
        white.B = 1.0f;
        D_00337FE8.func_0014EEE8(white);
        for (int i = 0; i < 2; i++) {
            tLoadPicture* picture = &Pictures[i];
            if (picture->Unknown00 == 1) {
                switch (i) {
                case 0:
                    func_002447A8(Slots, picture->Texture, 23.0f, 100.0f, 0, 1.0f, 192.0f, 7);
                    break;
                case 1:
                    func_002447A8(Slots, picture->Texture, 360.0f, 100.0f, 0, 1.0f, 192.0f, 7);
                    break;
                }
            }
        }
        func_00244540(Slots, D_00337C58->Unknown08);
    }
}
#endif

INCLUDE_ASM("main/loadmodules", unknownSlot8__9c2PFELoad);
#ifdef SKIP_ASM
void c2PFELoad::unknownSlot8()
{
    D_00337C58->Unknown724->func_001E9458(12);
    D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
    Font1.func_0019D770(1.2f, 320.0f, 30.0f, Texts[0]);
    D_00337FE8.setColour(1.0f, 0.0f, 0.0f, 0.0f);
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
    Unknown04->func_001F7F28();
    Unknown04->func_001F9A80(0x2CC, 1);
    Unknown1E60 = false;
}
#endif

INCLUDE_ASM("main/loadmodules", unknownSlot10__15cFELoadFromQuit);
#ifdef SKIP_ASM
int cFELoadFromQuit::unknownSlot10()
{
    if (D_00343050->func_002148C8() && func_001F9D28(Unknown04)) {
        Unknown1E60 = true;
        setSpinnerSlots(this, Unknown04);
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

INCLUDE_ASM("main/loadmodules", func_0024D1A0__15cFELoadFromQuit);
#ifdef SKIP_ASM
void cFELoadFromQuit::func_0024D1A0()
{
    func_0017CC80(Texts[0], func_002C5160(getTexts(), 0xE30));
    if (Unknown1E64) {
        do {
            Unknown1B4C = BXrand() % 19;
        } while (Unknown1B4C == 17);
    } else {
        int track = D_0032B390.func_00164730(D_0032B390.func_00166580(0));
        if (track == 31 || track == 32) {
            do {
                Unknown1B4C = BXrand() % 19;
            } while (Unknown1B4C != 3 && Unknown1B4C != 4 && Unknown1B4C != 6 && Unknown1B4C != 15);
        } else {
            do {
                Unknown1B4C = BXrand() % 19;
            } while (Unknown1B4C == 17);
        }
    }
    Unknown40C.func_001F11C0(1, 1, 2, 0, 0, func_0017CC48(Texts[0]));
    Unknown40C.func_001F11C0(2, 2, 1, 0, 0, func_0017CC48(func_002C5160(getTexts(), Unknown1B4C * 2 + 0xCFF)));
    Unknown40C.func_001F11C0(3, 3, 1, 0, 0, func_0017CC48(func_002C5160(getTexts(), Unknown1B4C * 2 + 0xD00)));
}
#endif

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

INCLUDE_ASM("main/loadmodules", unknownSlot7__15cFELoadFromQuit);
#ifdef SKIP_ASM
void cFELoadFromQuit::unknownSlot7()
{
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    if (Unknown1E60) {
        func_00244FC8(Slots);
        func_002449F8(Slots);
        graphics->func_001E9458(7);
        tARGB white;
        white.A = 1.0f;
        white.R = 1.0f;
        white.G = 1.0f;
        white.B = 1.0f;
        D_00337FE8.func_0014EEE8(white);
        func_0014EED0(&Slots[16], 28.0f, 235.0f, 0x40, 1.15f, 1.15f);
        func_00244540(Slots, D_00337C58->Unknown08);
    }
}
#endif

INCLUDE_ASM("main/loadmodules", unknownSlot8__15cFELoadFromQuit);
#ifdef SKIP_ASM
void cFELoadFromQuit::unknownSlot8()
{
    D_00337C58->Unknown724->func_001E9458(12);
    cUnknown19DEC0 title;
    cUnknown19E388 line;
    title.func_0019E380(&Font1);
    title.setSound(1);
    line.func_0019E380(&Font0);
    if (Unknown40C.Finished != 1) {
        line.setSound(1);
    }
    if (UnknownB4 == 4) {
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        Font1.func_0019D568(1.2f, 30.0f, 27.0f, Texts[0]);
        float x = 320.0f;
        float left = 620.0f - Font0.textExtent(func_002C5160(getTexts(), Unknown1B4C * 2 + 0xCFF), 0, 1.2f);
        if (left < 320.0f) {
            x = left;
        }
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        Font0.text(x, 127.0f, func_002C5160(getTexts(), Unknown1B4C * 2 + 0xCFF), 1.2f);
        cUnknown195FF0& message = Unknown6DC;
        message.func_00196028(&Font0);
        message.func_00195EE8();
        message.Unknown3C = tVec4F(1.0f, 0.0f, 0.0f, 0.0f);
        message.Unknown6C = 0;
        message.func_001961F0(1.07f, 1.07f);
        message.func_00196070(320.0f, 205.0f, 280.0f, 320.0f);
        message.func_00196088(func_002C5160(getTexts(), Unknown1B4C * 2 + 0xD00));
        message.func_00196218(0);
        message.Unknown6C = 0;
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        message.func_001957D8(-1, 0);
    }
}
#endif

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
    Unknown04->func_001F7F28();
    Unknown04->func_001F9A80(0x2CC, 1);
    Unknown9EC = false;
}
#endif

INCLUDE_ASM("main/loadmodules", unknownSlot10__18cTrickTutorialLoad);
#ifdef SKIP_ASM
int cTrickTutorialLoad::unknownSlot10()
{
    if (D_00343050->func_002148C8() && func_001F9D28(Unknown04)) {
        Unknown9EC = true;
        setSpinnerSlots(this, Unknown04);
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
    func_0017CC80(Texts[0], func_002C5160(getTexts(), 0xE80));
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

INCLUDE_ASM("main/loadmodules", unknownSlot7__18cTrickTutorialLoad);
#ifdef SKIP_ASM
void cTrickTutorialLoad::unknownSlot7()
{
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    if (Unknown9EC) {
        func_00244FC8(Slots);
        func_002449F8(Slots);
        graphics->func_001E9458(7);
        tARGB white;
        white.A = 1.0f;
        white.R = 1.0f;
        white.G = 1.0f;
        white.B = 1.0f;
        D_00337FE8.func_0014EEE8(white);
        func_0014EED0(&Slots[20], 320.0f, 240.0f, 0x60, 1.1f, 1.1f);
        func_00244540(Slots, D_00337C58->Unknown08);
    }
}
#endif

INCLUDE_ASM("main/loadmodules", unknownSlot8__18cTrickTutorialLoad);
#ifdef SKIP_ASM
void cTrickTutorialLoad::unknownSlot8()
{
    D_00337C58->Unknown724->func_001E9458(12);
    if (Unknown9EC) {
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        Font1.func_0019D770(1.4f, 320.0f, 25.0f, Texts[0]);
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        if (D_0032B390.Options.Unknown1684[0] == 0) {
            Font0.centertext(320.0f, 374.0f, func_002C5160(getTexts(), 0xD28), 1.0f);
        } else {
            Font0.centertext(320.0f, 374.0f, func_002C5160(getTexts(), 0xD29), 1.0f);
        }
        if (D_0032B390.Options.Unknown1684[0] == 0) {
            Font0.righttext(160.0f, 153.0f, func_002C5160(getTexts(), 0xC7C), 1.0f);
            Font0.righttext(160.0f, 167.0f, func_002C5160(getTexts(), 0xC7D), 1.0f);
            Font0.righttext(160.0f, 200.0f, func_002C5160(getTexts(), 0xC7E), 1.0f);
            Font0.righttext(160.0f, 214.0f, func_002C5160(getTexts(), 0xC7F), 1.0f);
            Font0.righttext(130.0f, 245.0f, func_002C5160(getTexts(), 0xC80), 0.85f);
            Font0.righttext(130.0f, 295.0f, func_002C5160(getTexts(), 0xC82), 1.0f);
            Font0.text(470.0f, 159.0f, func_002C5160(getTexts(), 0xDE2), 1.0f);
        } else {
            Font0.righttext(160.0f, 153.0f, func_002C5160(getTexts(), 0xC84), 1.0f);
            Font0.righttext(160.0f, 167.0f, func_002C5160(getTexts(), 0xC85), 1.0f);
            Font0.righttext(160.0f, 200.0f, func_002C5160(getTexts(), 0xC86), 1.0f);
            Font0.righttext(160.0f, 214.0f, func_002C5160(getTexts(), 0xC87), 1.0f);
            Font0.righttext(130.0f, 245.0f, func_002C5160(getTexts(), 0xC88), 0.85f);
            Font0.righttext(130.0f, 259.0f, func_002C5160(getTexts(), 0xC81), 0.85f);
            Font0.righttext(130.0f, 295.0f, func_002C5160(getTexts(), 0xC89), 1.0f);
            Font0.righttext(130.0f, 309.0f, func_002C5160(getTexts(), 0xC83), 1.0f);
            Font0.text(470.0f, 159.0f, func_002C5160(getTexts(), 0xC8E), 1.0f);
        }
        func_0014EED0(&Slots[21], 140.0f, 240.0f, 0, 0.72f, 0.72f);
        func_0014EED0(&Slots[22], 140.0f, 290.0f, 0, 0.72f, 0.72f);
        Font0.text(190.0f, 125.0f, func_002C5160(getTexts(), 0xC8D), 1.0f);
        Font0.text(360.0f, 125.0f, func_002C5160(getTexts(), 0xC8D), 1.0f);
        Font0.righttext(310.0f, 320.0f, func_002C5160(getTexts(), 0xC8B), 1.0f);
        Font0.text(330.0f, 320.0f, func_002C5160(getTexts(), 0xC8C), 1.0f);
        Font0.text(470.0f, 228.0f, func_002C5160(getTexts(), 0xC90), 1.0f);
        Font0.text(470.0f, 253.0f, func_002C5160(getTexts(), 0xC91), 0.85f);
        Font0.text(470.0f, 290.0f, func_002C5160(getTexts(), 0xC8A), 1.0f);
    }
}
#endif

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
    Unknown04->func_001F7F28();
    Unknown04->func_001F9A80(0x2CC, 1);
    UnknownD70 = false;
    for (int i = 0; i < 1; i++) {
        tLoadPicture* picture = &Pictures[i];
        picture->init();
        switch (i) {
        case 0:
            func_00245B68(D_0032B390.func_00164330(D_0032B390.func_00166580(0)), picture->File);
            strcpy(picture->Name, "ldr1");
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
        UnknownD70 = true;
        setSpinnerSlots(this, Unknown04);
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

INCLUDE_ASM("main/loadmodules", func_0024F520__17cRiderRankingLoad);
#ifdef SKIP_ASM
void cRiderRankingLoad::func_0024F520()
{
    // The rider of the first pad and the board among the prizes of the race (0 if there is none).
    int rider;
    int board = 0;
    rider = D_0032B390.func_00164330(D_0032B390.func_00166580(0));
    const tAIUnknown335400* prizes;
    int count = getPrizes(prizes);
    // The loop tests this as well, but retail has a separate path for no prizes (0x24F62C) next to the loop's own exit.
    if (count > 0) {
        for (int i = 0; i < count; i++) {
            if (prizes[i].Unknown04 == 4) {
                board = prizes[i].Unknown08;
                break;
            }
        }
    }
    func_0017CC80(Text0, func_002C5160(getTexts(), 0xD2A));
    func_0017CC80(Text1, func_002C5160(getTexts(), 0xD2B));
    func_0017CC80(Text2, func_002C5160(getTexts(), 0xD2C));
    func_0017CC80(Text3, D_0032B390.func_00164808(D_0032B390.func_00166580(0)));
    func_0017CC80(Text4, func_002C5160(getTexts(), 0xD2D));
    const tBoardInfo* info = &D_00332148[rider][board];
    func_0017CCB8(Text5, info->Unknown00);
    func_0017CC80(Text6, func_002C5160(getTexts(), 0xD2E));
    if (info->Unknown08 == 0) {
        func_0017CC80(Text7, func_002C5160(getTexts(), 0x81));
    } else if (info->Unknown08 == 1) {
        func_0017CC80(Text7, func_002C5160(getTexts(), 0xB9));
    } else if (info->Unknown08 == 2) {
        func_0017CC80(Text7, func_002C5160(getTexts(), 0x79));
    }
    Unknown40C.func_001F11C0(1, 1, 2, 0, 0, func_0017CC48(Text0));
    Unknown40C.func_001F11C0(2, 2, 1, 0, 0, func_0017CC48(Text1));
    Unknown40C.func_001F11C0(3, 3, 2, 0, 0, func_0017CC48(Text3) + 4);
    Unknown40C.func_001F11C0(4, 4, 2, 0, 0, func_0017CC48(Text5) + 4);
    Unknown40C.func_001F11C0(5, 5, 2, 0, 0, func_0017CC48(Text7) + 4);
}
#endif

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

INCLUDE_ASM("main/loadmodules", unknownSlot7__17cRiderRankingLoad);
#ifdef SKIP_ASM
void cRiderRankingLoad::unknownSlot7()
{
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    if (UnknownD70) {
        func_00244FC8(Slots);
        func_002449F8(Slots);
        graphics->func_001E9458(8);
        tARGB white;
        white.A = 1.0f;
        white.R = 1.0f;
        white.G = 1.0f;
        white.B = 1.0f;
        D_00337FE8.func_0014EEE8(white);
        func_0014EED0(&Slots[0], 10.0f, 0.0f, 0, 0.9f, 0.9f);
        tLoadPicture* picture = &Pictures[0];
        if (picture->Unknown00 == 1) {
            func_002447A8(Slots, picture->Texture, 23.0f, 150.0f, 0, 1.0f, 192.0f, 7);
        }
        func_00244540(Slots, D_00337C58->Unknown08);
    }
}
#endif

INCLUDE_ASM("main/loadmodules", unknownSlot8__17cRiderRankingLoad);
#ifdef SKIP_ASM
void cRiderRankingLoad::unknownSlot8()
{
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    cUnknown19DEC0 title;
    cUnknown19E388 line;
    title.func_0019E380(&Font0);
    title.setSound(1);
    line.func_0019E380(&Font0);
    line.setSound(1);
    if (UnknownB4 == 4) {
        graphics->func_001E9458(10);
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        Font1.func_0019D568(1.1f, 15.0f, 25.0f, func_002C5160(getTexts(), 0xE73));
        Font1.func_0019D568(1.1f, 46.0f, 54.0f, func_002C5160(getTexts(), 0xE74));
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        title.func_0019DF90(0, 1.2f, 320.0f, 110.0f, Text0, Unknown40C.func_001F1448(1), 0, 1);
        cUnknown195FF0 message;
        message.func_00196028(&Font0);
        message.func_00195EE8();
        message.Unknown3C = tVec4F(1.0f, 0.0f, 0.0f, 0.0f);
        message.Unknown6C = 0;
        message.Unknown24 = 0;
        message.Unknown20 = 0;
        message.func_001961F0(1.06f, 1.06f);
        message.func_00196070(320.0f, 152.0f, 270.0f, 120.0f);
        message.func_00196088(Text1);
        message.func_00196218(0);
        message.Unknown6C = 0;
        message.func_001957D8(Unknown40C.func_001F1448(2), 0);
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        Font0.righttext(380.0f, 290.0f, Text2, 1.2f);
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        title.func_0019DF90(0, 1.2f, 410.0f, 290.0f, Text3, Unknown40C.func_001F1448(3), 1, 1);
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        Font0.righttext(380.0f, 323.0f, Text4, 1.2f);
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        title.func_0019DF90(0, 1.2f, 410.0f, 323.0f, Text5, Unknown40C.func_001F1448(4), 1, 1);
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        Font0.righttext(380.0f, 356.0f, Text6, 1.2f);
        D_00337FE8.func_0014EEE8(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        title.func_0019DF90(0, 1.2f, 410.0f, 356.0f, Text7, Unknown40C.func_001F1448(5), 1, 1);
    }
}
#endif

INCLUDE_ASM("main/loadmodules", _GLOBAL_$I$func_00243B88__FiPUs);

INCLUDE_ASM("main/loadmodules", func_00250000__14cUnknown337FE8RC5tARGB);
#ifdef SKIP_ASM
void cUnknown337FE8::func_00250000(const tARGB& colour)
{
    func_0014F5F0(colour.A, colour.R, colour.G, colour.B);
}
#endif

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
#ifdef SKIP_ASM
void func_002502E8(void* record, float a, float b, int arg, float c, float d)
{
    tOverlayRecord* entry = static_cast<tOverlayRecord*>(record);
    func_001FC178(record, a, b, entry->ScaleX * c, entry->ScaleY * d, arg);
}
#endif

// A second copy of cLoadModule's destructor (0x00181E48).
INCLUDE_ASM("main/loadmodules", func_00250300);

// The unit's .data, at the end of the file (doc/data_sections.md).
char D_003463D8[] = "data/textures/ps2load.big";
int D_003463F8[4] = { 0 };
// Nothing refers to these.
int D_00346408[2] = { 0 };

INCLUDE_ASM("main/loadmodules", func_00250328);

#ifdef SKIP_ASM
#include "math/vector.h"
#endif

INCLUDE_ASM("main/loadmodules", func_00250368__FPvi);
#ifdef SKIP_ASM
// The destructor of a class without members to destroy, which isn't known: only the in-charge flag's delete is left.
void func_00250368(void* object, int inCharge)
{
    if (inCharge & 1) {
        operator delete(object);
    }
}
#endif

INCLUDE_ASM("main/loadmodules", func_00250388__FPv);
#ifdef SKIP_ASM
// The same code as operator delete.
void func_00250388(void* block)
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

INCLUDE_ASM("main/loadmodules", func_002503C8__FPv);
#ifdef SKIP_ASM
// The same code as operator delete.
void func_002503C8(void* block)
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

INCLUDE_ASM("main/loadmodules", func_00250408__FP6t4vectffff);
#ifdef SKIP_ASM
void func_00250408(t4vect* vector, float x, float y, float z, float w)
{
    vector->Vector.X = x;
    vector->Vector.Y = y;
    vector->Vector.Z = z;
    vector->Vector.W = w;
}
#endif
