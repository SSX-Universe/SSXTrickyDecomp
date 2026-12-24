#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#include "main/memcard.h"
#include "render/unknown337fe8.h"
#include "ui/textblock.h"
#include "bx/appman.h"
#include "main/loadscreens.h"
#include "render/ps2graphicsman.h"
#include "main/startscreensingle.h"
#include "main/loadmodules.h"
#include "ui/overlaydefaults.h"
#include "ui/overlayman_callees.h"
#include "ui/overlayman.h"
#include "main/gamedata.h"
#include "main/textids.h"
#include "realmem.h"
#include "render/bxps2tex.h"
#include "render/font.h"
#include "input/padcache.h"
#endif

INCLUDE_ASM("main/loadscreens", Init__12cStartScreen);
#ifdef SKIP_ASM
void cStartScreen::Init()
{
    cAppMan::TheAppMan->GraphicsMan->InitTextures(0);
    cFont* font = &Picture;
    font->loadFont("data/fonts/menu.sfn", 0);
    font->ScaleX = 1.8f;
    font->ScaleY = 1.4f;
    cAppMan::TheAppMan->Pictures->func_001F1580();
    cAppMan::TheAppMan->Pictures->loadFrontEndPictures(0x2C9, 0);
    Unknown3CA8 = 0.01667f;
    Unknown3CAC = 1.0f;
    Unknown3CB0 = 0;
}
#endif

INCLUDE_ASM("main/loadscreens", gainFocus__12cStartScreen);
#ifdef SKIP_ASM
void cStartScreen::gainFocus()
{
    cAppMan::TheAppMan->GraphicsMan->UploadTextures();
    MemCard = cMemCard::CreateInstance();
    cPS2GraphicsMan* graphics = static_cast<cPS2GraphicsMan*>(cAppMan::TheAppMan->GraphicsMan);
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
        cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
        while (!graphics->IsRenderReady()) {
        }
        graphics->SetViewportWindow(0.0f, 0.0f, graphics->GetScreenWidth(), graphics->GetScreenHeight());
        graphics->SetViewportOrthographic(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1000.0f);
        graphics->IdentityView();
        graphics->SetPixelTest(2, 0, 0.08f);
        graphics->SetDrawLayer(6);
        gShapeRenderer.Unknown10 = 0.01f;
        graphics->SetBlendMode(3);
        graphics->SetTexture(-1, 0);
        gShapeRenderer.setColour(tRGB(0.0f, 0.0f, 0.0f));
        gShapeRenderer.drawRect(0.0f, 0.0f, 640.0f, 480.0f);
        graphics->DrawFrame();
        while (!graphics->IsRenderIdle()) {
        }
        MemCard->CleanUp();
        cMemCard::DeleteInstance(MemCard);
        MemCard = 0;
        cAppMan::TheAppMan->AlsoInitLocale_(0);
        if (!Unknown3CB0) {
            gGameData.resetPlayerNames();
        }
        func_001843A0();
        Picture.purge();
        graphics->PurgeTextures();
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
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    if (!graphics->IsRenderReady()) {
        return 0;
    }
    graphics->SetViewportWindow(0.0f, 0.0f, graphics->GetScreenWidth(), graphics->GetScreenHeight());
    graphics->SetViewportOrthographic(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1000.0f);
    graphics->IdentityView();
    graphics->SetPixelTest(2, 0, 0.08f);
    graphics->SetDrawLayer(6);
    gShapeRenderer.Unknown10 = 0.01f;
    graphics->SetBlendMode(3);
    graphics->SetTexture(-1, 0);
    gShapeRenderer.setColour(tRGB(0.0f, 0.0f, 0.0f));
    gShapeRenderer.drawTexturedRect(0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
    gShapeRenderer.setColour(tRGB(0.0f, 0.0f, 0.0f));
    drawPictureSized(getPicture(cAppMan::TheAppMan->Pictures, 0x28), 0.0f, 0.0f, 1.0f, 1.0f, 0);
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
    cTextBlock* box = &Text;
    box->setRect(112.0f, 96.0f, 416.0f, Picture.MaxCharHeight * 4.0f);
    box->addText(text);
    box->setLineHeight(box->LineHeight + 4.0f);
    box->setCentred(true);
    box->getNumLines();
    cAppMan::TheAppMan->GraphicsMan->SetBlendMode(3);
    gShapeRenderer.setColour(tRGB(1.0f, 1.0f, 1.0f));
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
    cTextBlock* box = &Text;
    box->setRect(112.0f, 230.4f, 416.0f, Picture.MaxCharHeight * 4.0f);
    box->clearText();
    box->addText(appText(kOVDontRemoveCard));
    box->setLineHeight(box->LineHeight + 4.0f);
    box->setCentred(true);
    cAppMan::TheAppMan->GraphicsMan->SetBlendMode(3);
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
            width = Picture.textExtent(appText(kOVContinue), 0, 1.0f);
        } else {
            width = Picture.textExtent(appText(kOVContinueNoSave), 0, 1.0f);
        }
        width += Picture.textExtent(appText(kOVRetry), 0, 1.0f);
        if (buttons & 0x10) {
            width += Picture.textExtent(appText(kOVCancel), 0, 1.0f);
        } else if (buttons & 8) {
            width += Picture.textExtent(appText(kOVCancelManage), 0, 1.0f);
        } else {
            width += Picture.textExtent(appText(kOVFormat), 0, 1.0f);
        }
    } else if (count == 2) {
        if (buttons & 1) {
            width = Picture.textExtent(appText(kOVContinue), 0, 1.0f);
        } else {
            width = Picture.textExtent(appText(kOVContinueNoSave), 0, 1.0f);
        }
        if (buttons & 4) {
            width += Picture.textExtent(appText(kOVRetry), 0, 1.0f);
        } else if (buttons & 0x10) {
            width += Picture.textExtent(appText(kOVCancel), 0, 1.0f);
        } else if (buttons & 8) {
            width += Picture.textExtent(appText(kOVCancelManage), 0, 1.0f);
        } else {
            width += Picture.textExtent(appText(kOVFormat), 0, 1.0f);
        }
    } else if (count == 1) {
        if (buttons & 2) {
            width = Picture.textExtent(appText(kOVContinueNoSave), 0, 1.0f);
        } else if (buttons & 1) {
            width = Picture.textExtent(appText(kOVContinue), 0, 1.0f);
        } else if (buttons & 8) {
            width = Picture.textExtent(appText(kOVCancelManage), 0, 1.0f);
        } else if (buttons & 0x10) {
            width = Picture.textExtent(appText(kOVCancel), 0, 1.0f);
        } else if (buttons & 4) {
            width = Picture.textExtent(appText(kOVRetry), 0, 1.0f);
        } else {
            width += Picture.textExtent(appText(kOVFormat), 0, 1.0f);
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
    drawPictureScaled(getPicture(cAppMan::TheAppMan->Pictures, icon), x, y, 0, 1.0f, 1.0f);
    gShapeRenderer.setColour(tRGB(1.0f, 1.0f, 1.0f));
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
            width += drawButton(x, 340.0f, 1, appText(kOVContinue));
        } else {
            width += drawButton(x, 340.0f, 2, appText(kOVContinueNoSave));
        }
        if (centred) {
            x += width;
        } else {
            y += 30.0f;
        }
        if (buttons & 4) {
            width += drawButton(x, y, 4, appText(kOVRetry));
        } else {
            width += drawButton(x, y, 0x20, appText(kOVRetry));
        }
        if (centred) {
            x += width;
        } else {
            y += 30.0f;
        }
        if (buttons & 0x10) {
            drawButton(x, y, 0x10, appText(kOVCancel));
        } else if (buttons & 8) {
            drawButton(x, y, 8, appText(kOVCancelManage));
        } else {
            drawButton(x, y, 0x40, appText(kOVFormat));
        }
    } else if (count == 2) {
        if (buttons & 1) {
            width += drawButton(x, 340.0f, 1, appText(kOVContinue));
        } else {
            width += drawButton(x, 340.0f, 1, appText(kOVContinueNoSave));
        }
        if (centred) {
            x += width;
        } else {
            y += 30.0f;
        }
        if (buttons & 4) {
            drawButton(x, y, 4, appText(kOVRetry));
        } else if (buttons & 0x20) {
            drawButton(x, y, 0x20, appText(kOVRetry));
        } else if (buttons & 0x10) {
            drawButton(x, y, 0x10, appText(kOVCancel));
        } else if (buttons & 8) {
            drawButton(x, y, 8, appText(kOVCancelManage));
        } else {
            drawButton(x, y, 0x40, appText(kOVFormat));
        }
    } else if (count == 1) {
        if (buttons & 1) {
            drawButton(x, 340.0f, 1, appText(kOVContinue));
        }
        if (buttons & 2) {
            drawButton(x, 340.0f, 2, appText(kOVContinueNoSave));
        } else if (buttons & 8) {
            drawButton(x, 340.0f, 8, appText(kOVCancelManage));
        } else if (buttons & 0x10) {
            drawButton(x, 340.0f, 0x10, appText(kOVCancel));
        } else if (buttons & 4) {
            drawButton(x, 340.0f, 4, appText(kOVRetry));
        } else {
            drawButton(x, 340.0f, 0x40, appText(kOVFormat));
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
cStartScreenSingle* createStartScreen()
{
    // Starts at 0: retail goes on with a second copy of the new screen, which needs it.
    cStartScreenSingle* screen = 0;
    screen = new ("cStartScreenSingle", 0) cStartScreenSingle;
    screen->Unknown3CA4 = 0;
    return screen;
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

INCLUDE_ASM("main/loadscreens", unknownSlot3__12cStartScreen);

INCLUDE_RODATA("main/loadscreens", _vt$12cStartScreen);

INCLUDE_ASM("main/loadscreens", __tf12cStartScreen);

INCLUDE_ASM("main/loadscreens", _$_12cStartScreen);

INCLUDE_ASM("main/loadscreens", func_001844A0);

INCLUDE_ASM("main/loadscreens", func_001844C8);

INCLUDE_ASM("main/loadscreens", func_00184508__FPvi);

INCLUDE_ASM("main/loadscreens", func_00184528__14cUnknown337FE8RC4tRGB);

INCLUDE_ASM("main/loadscreens", func_00184538__FPv);

INCLUDE_ASM("main/loadscreens", func_00184578__Fv);

INCLUDE_ASM("main/loadscreens", func_00184580__FP5tARGBfff);

