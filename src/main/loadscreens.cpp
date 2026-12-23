#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "loadscreens.h"
#include "main/loadscreens.h"
#include "main/startscreensingle.h"
#include "ui/overlaydefaults.h"
#include "ui/overlayman_callees.h"
#include "ui/overlayman.h"
#include "main/gamedata.h"
#include "realmem.h"
#include "render/bxps2tex.h"
#include "render/font.h"
#include "render/ps2graphicsman.h"
#include "input/padcache.h"
#include "render/unknown337fe8.h"
#endif

INCLUDE_ASM("main/loadscreens", Init__12cStartScreen);
#ifdef SKIP_ASM
void cStartScreen::Init()
{
    D_00337C58->Unknown724->func_001E1088(0);
    cFont* font = &Picture;
    font->loadFont("data/fonts/menu.sfn", 0);
    font->ScaleX = 1.8f;
    font->ScaleY = 1.4f;
    D_00337C58->Unknown728->func_001F1580();
    D_00337C58->Unknown728->func_001F9970(0x2C9, 0);
    Unknown3CA8 = 0.01667f;
    Unknown3CAC = 1.0f;
    Unknown3CB0 = 0;
}
#endif

INCLUDE_ASM("main/loadscreens", func_00182068__12cStartScreen);
#ifdef SKIP_ASM
void cStartScreen::func_00182068()
{
    D_00337C58->Unknown724->func_001E1090();
    Unknown04 = cMemCard::CreateInstance();
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    graphics->SetRGBScale(tRGB(1.0f, 1.0f, 1.0f));
    graphics->SetScreenBrightness(0.0f);
    Unknown14B8 = 0;
    Unknown14C8 = 0;
    Unknown14CC = 0;
    Unknown14BC = 0;
    Unknown14C0 = 0;
    Unknown44 = 0;
    cAppMan::getAppMan()->func_0017C6B8(new ("FirstLoad", 0x10) cFirstLoad);
    Unknown3CA4 = 1;
}
#endif

INCLUDE_ASM("main/loadscreens", unknownSlot2__12cStartScreen);
#ifdef SKIP_ASM
int cStartScreen::unknownSlot2()
{
    if (Unknown44) {
        cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
        while (!graphics->IsRenderReady()) {
        }
        graphics->SetViewportWindow(0.0f, 0.0f, graphics->GetScreenWidth(), graphics->GetScreenHeight());
        graphics->SetViewportOrthographic(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1000.0f);
        graphics->IdentityView();
        graphics->func_001E9478(2, 0, 0.08f);
        graphics->func_001E9458(6);
        D_00337FE8.Unknown10 = 0.01f;
        graphics->func_001E9418(3);
        graphics->SetTexture(-1, 0);
        D_00337FE8.func_00181A48(tRGB(0.0f, 0.0f, 0.0f));
        D_00337FE8.func_0019B108(0.0f, 0.0f, 640.0f, 480.0f);
        graphics->DrawFrame();
        while (!graphics->IsRenderIdle()) {
        }
        Unknown04->CleanUp();
        cMemCard::DeleteInstance(Unknown04);
        Unknown04 = 0;
        D_00337C58->AlsoInitLocale_(0);
        if (!Unknown3CB0) {
            D_0032B390.func_00163358();
        }
        func_001843A0();
        Picture.purge();
        graphics->func_001E10B0();
        Unknown3CA4 = 0;
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/loadscreens", unknownSlot6__12cStartScreen);
#ifdef SKIP_ASM
int cStartScreen::unknownSlot6()
{
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    if (!graphics->IsRenderReady()) {
        return 0;
    }
    graphics->SetViewportWindow(0.0f, 0.0f, graphics->GetScreenWidth(), graphics->GetScreenHeight());
    graphics->SetViewportOrthographic(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1000.0f);
    graphics->IdentityView();
    graphics->func_001E9478(2, 0, 0.08f);
    graphics->func_001E9458(6);
    D_00337FE8.Unknown10 = 0.01f;
    graphics->func_001E9418(3);
    graphics->SetTexture(-1, 0);
    D_00337FE8.func_00181A48(tRGB(0.0f, 0.0f, 0.0f));
    D_00337FE8.func_0019B730(0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
    D_00337FE8.func_00181A48(tRGB(0.0f, 0.0f, 0.0f));
    func_001FC178(func_001F9E50(D_00337C58->Unknown728, 0x28), 0.0f, 0.0f, 1.0f, 1.0f, 0);
    if (!Unknown44) {
        unknownSlot7();
    }
    graphics->DrawFrame();
    return 1;
}
#endif

INCLUDE_ASM("main/loadscreens", func_001834A8__12cStartScreen);
#ifdef SKIP_ASM
int cStartScreen::func_001834A8()
{
    int buttons = 0;
    for (int i = 0; i < D_00337C58->Pads->NumPads; i++) {
        cPadDevice* pad = D_00337C58->Pads->GetPad(i);
        buttons |= pad->Unknown10 & ~pad->Unknown0C;
    }
    return buttons;
}
#endif

INCLUDE_ASM("main/loadscreens", func_00183538__12cStartScreenPCUsii);
#ifdef SKIP_ASM
void cStartScreen::func_00183538(const unsigned short* text, int buttons, int centred)
{
    cUnknown195FF0* box = &Text;
    box->func_00196070(112.0f, 96.0f, 416.0f, Picture.MaxCharHeight * 4.0f);
    box->func_00196088(text);
    box->func_001961E8(box->Unknown14 + 4.0f);
    box->Unknown20 = 1;
    box->Unknown24 = 0;
    box->func_001964A0();
    D_00337C58->Unknown724->func_001E9418(3);
    D_00337FE8.func_00181A48(tRGB(1.0f, 1.0f, 1.0f));
    box->func_001957D8(-1, 0);
    if (buttons) {
        func_00183C20(buttons, centred);
    }
}
#endif

INCLUDE_ASM("main/loadscreens", func_00183660__12cStartScreen);
#ifdef SKIP_ASM
void cStartScreen::func_00183660()
{
    cUnknown195FF0* box = &Text;
    box->func_00196070(112.0f, 230.4f, 416.0f, Picture.MaxCharHeight * 4.0f);
    box->func_00195FF0();
    box->func_00196088(appText(0x15E));
    box->func_001961E8(box->Unknown14 + 4.0f);
    box->Unknown20 = 1;
    box->Unknown24 = 0;
    D_00337C58->Unknown724->func_001E9418(3);
    box->Unknown3C = tVec4F(Unknown3CA8, 1.0f, 1.0f, 1.0f);
    box->func_001957D8(-1, 0);
}
#endif

INCLUDE_ASM("main/loadscreens", func_00183788__12cStartScreenii);
#ifdef SKIP_ASM
float cStartScreen::func_00183788(int count, int buttons)
{
    float width = 0.0f;

    if (count == 3) {
        if (buttons & 1) {
            width = Picture.textExtent(appText(0x155), 0, 1.0f);
        } else {
            width = Picture.textExtent(appText(0xC9A), 0, 1.0f);
        }
        width += Picture.textExtent(appText(0x1BA), 0, 1.0f);
        if (buttons & 0x10) {
            width += Picture.textExtent(appText(0x154), 0, 1.0f);
        } else if (buttons & 8) {
            width += Picture.textExtent(appText(0xC9B), 0, 1.0f);
        } else {
            width += Picture.textExtent(appText(0x162), 0, 1.0f);
        }
    } else if (count == 2) {
        if (buttons & 1) {
            width = Picture.textExtent(appText(0x155), 0, 1.0f);
        } else {
            width = Picture.textExtent(appText(0xC9A), 0, 1.0f);
        }
        if (buttons & 4) {
            width += Picture.textExtent(appText(0x1BA), 0, 1.0f);
        } else if (buttons & 0x10) {
            width += Picture.textExtent(appText(0x154), 0, 1.0f);
        } else if (buttons & 8) {
            width += Picture.textExtent(appText(0xC9B), 0, 1.0f);
        } else {
            width += Picture.textExtent(appText(0x162), 0, 1.0f);
        }
    } else if (count == 1) {
        if (buttons & 2) {
            width = Picture.textExtent(appText(0xC9A), 0, 1.0f);
        } else if (buttons & 1) {
            width = Picture.textExtent(appText(0x155), 0, 1.0f);
        } else if (buttons & 8) {
            width = Picture.textExtent(appText(0xC9B), 0, 1.0f);
        } else if (buttons & 0x10) {
            width = Picture.textExtent(appText(0x154), 0, 1.0f);
        } else if (buttons & 4) {
            width = Picture.textExtent(appText(0x1BA), 0, 1.0f);
        } else {
            width += Picture.textExtent(appText(0x162), 0, 1.0f);
        }
    }
    width += count * 35.0f;
    return width + (count - 1) * 25.0f;
}
#endif

INCLUDE_ASM("main/loadscreens", func_00183AE8__12cStartScreenffiPCUs);
#ifdef SKIP_ASM
float cStartScreen::func_00183AE8(float x, float y, int button, const unsigned short* text)
{
    int icon;

    switch (button) {
    case 1:
    case 2:
        icon = 0x51;
        break;
    case 0x20:
        icon = 0x4F;
        break;
    case 4:
    case 8:
    case 0x10:
        icon = 0x50;
        break;
    case 0x40:
        icon = 0x52;
        break;
    }
    func_0014EED0(func_001F9E50(D_00337C58->Unknown728, icon), x, y, 0, 1.0f, 1.0f);
    D_00337FE8.func_00181A48(tRGB(1.0f, 1.0f, 1.0f));
    Picture.text(x + 35.0f, y, text, 1.0f);
    return Picture.textExtent(text, 0, 1.0f) + 60.0f;
}
#endif

INCLUDE_ASM("main/loadscreens", func_00183C20__12cStartScreenii);
#ifdef SKIP_ASM
// 96.3%, see doc/problematic_functions.md
void cStartScreen::func_00183C20(int buttons, int centred)
{
    int count = 0;
    float x;
    float y = 340.0f;
    float width = 0.0f;

    if (buttons & 3) {
        count = 1;
    }
    if (buttons & 0x58) {
        count++;
    }
    if (buttons & 0x24) {
        count++;
    }
    if (centred) {
        x = 320.0f - func_00183788(count, buttons) * 0.5f;
    } else {
        x = 160.0f;
    }
    if (count == 3) {
        if (buttons & 1) {
            width += func_00183AE8(x, 340.0f, 1, appText(0x155));
        } else {
            width += func_00183AE8(x, 340.0f, 2, appText(0xC9A));
        }
        if (centred) {
            x += width;
        } else {
            y += 30.0f;
        }
        if (buttons & 4) {
            width += func_00183AE8(x, y, 4, appText(0x1BA));
        } else {
            width += func_00183AE8(x, y, 0x20, appText(0x1BA));
        }
        if (centred) {
            x += width;
        } else {
            y += 30.0f;
        }
        if (buttons & 0x10) {
            func_00183AE8(x, y, 0x10, appText(0x154));
        } else if (buttons & 8) {
            func_00183AE8(x, y, 8, appText(0xC9B));
        } else {
            func_00183AE8(x, y, 0x40, appText(0x162));
        }
    } else if (count == 2) {
        if (buttons & 1) {
            width += func_00183AE8(x, 340.0f, 1, appText(0x155));
        } else {
            width += func_00183AE8(x, 340.0f, 1, appText(0xC9A));
        }
        if (centred) {
            x += width;
        } else {
            y += 30.0f;
        }
        if (buttons & 4) {
            func_00183AE8(x, y, 4, appText(0x1BA));
        } else if (buttons & 0x20) {
            func_00183AE8(x, y, 0x20, appText(0x1BA));
        } else if (buttons & 0x10) {
            func_00183AE8(x, y, 0x10, appText(0x154));
        } else if (buttons & 8) {
            func_00183AE8(x, y, 8, appText(0xC9B));
        } else {
            func_00183AE8(x, y, 0x40, appText(0x162));
        }
    } else if (count == 1) {
        if (buttons & 1) {
            func_00183AE8(x, 340.0f, 1, appText(0x155));
        }
        if (buttons & 2) {
            func_00183AE8(x, 340.0f, 2, appText(0xC9A));
        } else if (buttons & 8) {
            func_00183AE8(x, 340.0f, 8, appText(0xC9B));
        } else if (buttons & 0x10) {
            func_00183AE8(x, 340.0f, 0x10, appText(0x154));
        } else if (buttons & 4) {
            func_00183AE8(x, 340.0f, 4, appText(0x1BA));
        } else {
            func_00183AE8(x, 340.0f, 0x40, appText(0x162));
        }
    }
}
#endif

INCLUDE_ASM("main/loadscreens", func_001842A8__12cStartScreeni);
#ifdef SKIP_ASM
// 97.1%, see doc/problematic_functions.md
const unsigned short* cStartScreen::func_001842A8(int id)
{
    unsigned short* text = const_cast<unsigned short*>(appText(id));
    if (*text == '"') {
        text++;
    }
    int length = func_0017CC48(text);
    if (length && text[length - 1] == '"') {
        text[length - 1] = 0;
    }
    return text;
}
#endif

INCLUDE_ASM("main/loadscreens", func_00184318__Fv);
#ifdef SKIP_ASM
// 84.4%, see doc/problematic_functions.md
cStartScreenSingle* func_00184318()
{
    return new ("cStartScreenSingle", 0) cStartScreenSingle;
}
#endif

INCLUDE_ASM("main/loadscreens", func_001843A0__12cStartScreen);
#ifdef SKIP_ASM
void cStartScreen::func_001843A0()
{
}
#endif

INCLUDE_ASM("main/loadscreens", _GLOBAL_$I$Init__12cStartScreen);

INCLUDE_ASM("main/loadscreens", func_001843E0__FPvffiff);
#ifdef SKIP_ASM
void func_001843E0(void* record, float a, float b, int arg, float c, float d)
{
    tOverlayRecord* entry = static_cast<tOverlayRecord*>(record);
    func_001FC178(record, a, b, entry->ScaleX * c, entry->ScaleY * d, arg);
}
#endif

INCLUDE_ASM("main/loadscreens", unknownSlot3__12cStartScreen);
#ifdef SKIP_ASM
int cStartScreen::unknownSlot3()
{
    return Unknown3CA4;
}
#endif

INCLUDE_RODATA("main/loadscreens", _vt$12cStartScreen);

INCLUDE_ASM("main/loadscreens", __tf12cStartScreen);

INCLUDE_ASM("main/loadscreens", _$_12cStartScreen);

INCLUDE_ASM("main/loadscreens", func_001844A0);

INCLUDE_ASM("main/loadscreens", func_001844C8);

INCLUDE_ASM("main/loadscreens", func_00184508__FPvi);
#ifdef SKIP_ASM
// The deleting destructor of an object that has nothing else to destroy.
void func_00184508(void* object, int flags)
{
    if (flags & 1) {
        operator delete(object);
    }
}
#endif

INCLUDE_ASM("main/loadscreens", func_00184528__14cUnknown337FE8RC4tRGB);
#ifdef SKIP_ASM
void cUnknown337FE8::func_00184528(const tRGB& colour)
{
    func_00182040(colour.R, colour.G, colour.B);
}
#endif

INCLUDE_ASM("main/loadscreens", func_00184538__FPv);
#ifdef SKIP_ASM
// The same code as operator delete, once more.
void func_00184538(void* block)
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

INCLUDE_ASM("main/loadscreens", func_00184578__Fv);
#ifdef SKIP_ASM
void func_00184578()
{
}
#endif

INCLUDE_ASM("main/loadscreens", func_00184580__FP5tARGBfff);
#ifdef SKIP_ASM
// Sets a colour with an alpha of 1.
void func_00184580(tARGB* colour, float r, float g, float b)
{
    colour->A = 1.0f;
    colour->R = r;
    colour->G = g;
    colour->B = b;
}
#endif

INCLUDE_RODATA("main/loadscreens", jtbl_003877D0);

INCLUDE_RODATA("main/loadscreens", D_00387840);

INCLUDE_RODATA("main/loadscreens", jtbl_00387850);

INCLUDE_RODATA("main/loadscreens", D_003878C0);

INCLUDE_RODATA("main/loadscreens", D_003878C8);

INCLUDE_RODATA("main/loadscreens", jtbl_003878E0);

INCLUDE_RODATA("main/loadscreens", _vt$18cStartScreenSingle);

