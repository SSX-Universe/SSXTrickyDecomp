#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "loadscreens.h"
#include "main/memcard.h"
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
    cAppMan::TheAppMan->Unknown724->func_001E1088(0);
    cFont* font = &Picture;
    font->loadFont("data/fonts/menu.sfn", 0);
    font->ScaleX = 1.8f;
    font->ScaleY = 1.4f;
    cAppMan::TheAppMan->Unknown728->func_001F1580();
    cAppMan::TheAppMan->Unknown728->func_001F9970(0x2C9, 0);
    Unknown3CA8 = 0.01667f;
    Unknown3CAC = 1.0f;
    Unknown3CB0 = 0;
}
#endif

INCLUDE_ASM("main/loadscreens", func_00182068__12cStartScreen);
#ifdef SKIP_ASM
void cStartScreen::func_00182068()
{
    cAppMan::TheAppMan->Unknown724->func_001E1090();
    Unknown04 = cMemCard::CreateInstance();
    cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
    graphics->SetRGBScale(tRGB(1.0f, 1.0f, 1.0f));
    graphics->SetScreenBrightness(0.0f);
    Unknown14B8 = 0;
    Unknown14C8 = 0;
    Unknown14CC = 0;
    Unknown14BC = 0;
    Unknown14C0 = 0;
    Unknown44 = 0;
    cAppMan::getAppMan()->startLoadModule(new ("FirstLoad", 0x10) cFirstLoad);
    Unknown3CA4 = 1;
}
#endif

INCLUDE_ASM("main/loadscreens", unknownSlot2__12cStartScreen);
#ifdef SKIP_ASM
int cStartScreen::unknownSlot2()
{
    if (Unknown44) {
        cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
        while (!graphics->IsRenderReady()) {
        }
        graphics->SetViewportWindow(0.0f, 0.0f, graphics->GetScreenWidth(), graphics->GetScreenHeight());
        graphics->SetViewportOrthographic(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1000.0f);
        graphics->IdentityView();
        graphics->SetPixelTest(2, 0, 0.08f);
        graphics->SetDrawLayer(6);
        D_00337FE8.Unknown10 = 0.01f;
        graphics->SetBlendMode(3);
        graphics->SetTexture(-1, 0);
        D_00337FE8.setColour(tRGB(0.0f, 0.0f, 0.0f));
        D_00337FE8.drawRect(0.0f, 0.0f, 640.0f, 480.0f);
        graphics->DrawFrame();
        while (!graphics->IsRenderIdle()) {
        }
        Unknown04->CleanUp();
        cMemCard::DeleteInstance(Unknown04);
        Unknown04 = 0;
        cAppMan::TheAppMan->AlsoInitLocale_(0);
        if (!Unknown3CB0) {
            D_0032B390.resetPlayerNames();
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
    cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
    if (!graphics->IsRenderReady()) {
        return 0;
    }
    graphics->SetViewportWindow(0.0f, 0.0f, graphics->GetScreenWidth(), graphics->GetScreenHeight());
    graphics->SetViewportOrthographic(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1000.0f);
    graphics->IdentityView();
    graphics->SetPixelTest(2, 0, 0.08f);
    graphics->SetDrawLayer(6);
    D_00337FE8.Unknown10 = 0.01f;
    graphics->SetBlendMode(3);
    graphics->SetTexture(-1, 0);
    D_00337FE8.setColour(tRGB(0.0f, 0.0f, 0.0f));
    D_00337FE8.drawTexturedRect(0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
    D_00337FE8.setColour(tRGB(0.0f, 0.0f, 0.0f));
    drawPictureSized(getPicture(cAppMan::TheAppMan->Unknown728, 0x28), 0.0f, 0.0f, 1.0f, 1.0f, 0);
    if (!Unknown44) {
        unknownSlot7();
    }
    graphics->DrawFrame();
    return 1;
}
#endif

INCLUDE_ASM("main/loadscreens", getPressed__12cStartScreen);
#ifdef SKIP_ASM
int cStartScreen::getPressed()
{
    int buttons = 0;
    for (int i = 0; i < cAppMan::TheAppMan->Pads->NumPads; i++) {
        cPadDevice* pad = cAppMan::TheAppMan->Pads->GetPad(i);
        buttons |= pad->Unknown10 & ~pad->Unknown0C;
    }
    return buttons;
}
#endif

INCLUDE_ASM("main/loadscreens", drawText__12cStartScreenPCUsii);
#ifdef SKIP_ASM
void cStartScreen::drawText(const unsigned short* text, int buttons, int centred)
{
    cUnknown195FF0* box = &Text;
    box->setRect(112.0f, 96.0f, 416.0f, Picture.MaxCharHeight * 4.0f);
    box->addText(text);
    box->setLineHeight(box->Unknown14 + 4.0f);
    box->setCentred(true);
    box->getNumLines();
    cAppMan::TheAppMan->Unknown724->SetBlendMode(3);
    D_00337FE8.setColour(tRGB(1.0f, 1.0f, 1.0f));
    box->draw(-1, 0);
    if (buttons) {
        drawButtons(buttons, centred);
    }
}
#endif

INCLUDE_ASM("main/loadscreens", func_00183660__12cStartScreen);
#ifdef SKIP_ASM
void cStartScreen::func_00183660()
{
    cUnknown195FF0* box = &Text;
    box->setRect(112.0f, 230.4f, 416.0f, Picture.MaxCharHeight * 4.0f);
    box->clearText();
    box->addText(appText(0x15E));
    box->setLineHeight(box->Unknown14 + 4.0f);
    box->setCentred(true);
    cAppMan::TheAppMan->Unknown724->SetBlendMode(3);
    box->TextColour = tVec4F(Unknown3CA8, 1.0f, 1.0f, 1.0f);
    box->draw(-1, 0);
}
#endif

INCLUDE_ASM("main/loadscreens", getButtonsWidth__12cStartScreenii);
#ifdef SKIP_ASM
float cStartScreen::getButtonsWidth(int count, int buttons)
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

INCLUDE_ASM("main/loadscreens", drawButton__12cStartScreenffiPCUs);
#ifdef SKIP_ASM
float cStartScreen::drawButton(float x, float y, int button, const unsigned short* text)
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
    func_0014EED0(getPicture(cAppMan::TheAppMan->Unknown728, icon), x, y, 0, 1.0f, 1.0f);
    D_00337FE8.setColour(tRGB(1.0f, 1.0f, 1.0f));
    Picture.text(x + 35.0f, y, text, 1.0f);
    return Picture.textExtent(text, 0, 1.0f) + 60.0f;
}
#endif

INCLUDE_ASM("main/loadscreens", drawButtons__12cStartScreenii);
#ifdef SKIP_ASM
// 96.3%, see doc/problematic_functions.md
void cStartScreen::drawButtons(int buttons, int centred)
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
        x = 320.0f - getButtonsWidth(count, buttons) * 0.5f;
    } else {
        x = 160.0f;
    }
    if (count == 3) {
        if (buttons & 1) {
            width += drawButton(x, 340.0f, 1, appText(0x155));
        } else {
            width += drawButton(x, 340.0f, 2, appText(0xC9A));
        }
        if (centred) {
            x += width;
        } else {
            y += 30.0f;
        }
        if (buttons & 4) {
            width += drawButton(x, y, 4, appText(0x1BA));
        } else {
            width += drawButton(x, y, 0x20, appText(0x1BA));
        }
        if (centred) {
            x += width;
        } else {
            y += 30.0f;
        }
        if (buttons & 0x10) {
            drawButton(x, y, 0x10, appText(0x154));
        } else if (buttons & 8) {
            drawButton(x, y, 8, appText(0xC9B));
        } else {
            drawButton(x, y, 0x40, appText(0x162));
        }
    } else if (count == 2) {
        if (buttons & 1) {
            width += drawButton(x, 340.0f, 1, appText(0x155));
        } else {
            width += drawButton(x, 340.0f, 1, appText(0xC9A));
        }
        if (centred) {
            x += width;
        } else {
            y += 30.0f;
        }
        if (buttons & 4) {
            drawButton(x, y, 4, appText(0x1BA));
        } else if (buttons & 0x20) {
            drawButton(x, y, 0x20, appText(0x1BA));
        } else if (buttons & 0x10) {
            drawButton(x, y, 0x10, appText(0x154));
        } else if (buttons & 8) {
            drawButton(x, y, 8, appText(0xC9B));
        } else {
            drawButton(x, y, 0x40, appText(0x162));
        }
    } else if (count == 1) {
        if (buttons & 1) {
            drawButton(x, 340.0f, 1, appText(0x155));
        }
        if (buttons & 2) {
            drawButton(x, 340.0f, 2, appText(0xC9A));
        } else if (buttons & 8) {
            drawButton(x, 340.0f, 8, appText(0xC9B));
        } else if (buttons & 0x10) {
            drawButton(x, 340.0f, 0x10, appText(0x154));
        } else if (buttons & 4) {
            drawButton(x, 340.0f, 4, appText(0x1BA));
        } else {
            drawButton(x, 340.0f, 0x40, appText(0x162));
        }
    }
}
#endif

INCLUDE_ASM("main/loadscreens", getText__12cStartScreeni);
#ifdef SKIP_ASM
// Descriptive name: a text without the quotation mark in front of it. An inline function: with the test written in place getText
// drops from 100% to 97.1%.
static inline unsigned short* skipQuote(unsigned short* text)
{
    if (*text == '"') {
        return text + 1;
    }
    return text;
}

const unsigned short* cStartScreen::getText(int id)
{
    unsigned short* text = const_cast<unsigned short*>(appText(id));
    text = skipQuote(text);
    int length = textLength(text);
    if (length && text[length - 1] == '"') {
        text[length - 1] = 0;
    }
    return text;
}
#endif

INCLUDE_ASM("main/loadscreens", createStartScreen__Fv);
#ifdef SKIP_ASM
// 84.4%, see doc/problematic_functions.md
cStartScreenSingle* createStartScreen()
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
    drawPictureSized(record, a, b, entry->ScaleX * c, entry->ScaleY * d, arg);
}
#endif

INCLUDE_ASM("main/loadscreens", unknownSlot3__12cStartScreen);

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
    setColour(colour.R, colour.G, colour.B);
}
#endif

INCLUDE_ASM("main/loadscreens", func_00184538__FPv);
#ifdef SKIP_ASM
// The same code as operator delete, once more.
void func_00184538(void* block)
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

