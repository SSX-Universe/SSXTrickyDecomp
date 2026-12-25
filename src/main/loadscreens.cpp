#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#include "main/memcard.h"
#include "render/2drender.h"
#include "ui/textblock.h"
#include "bx/appman.h"
#include "main/loadscreens.h"
#include "render/picturefiles.h"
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
#include "render/drawlayers.h"
#include "render/font.h"
#include "input/padcache.h"
#endif

#ifdef SKIP_ASM
// Descriptive names: the front end's pictures that the start screen draws, with the numbers of tFrontEndPicture
// (fe/fe3dwidgets.h; including it here changes the object file).
enum {
    kStartPicture_Black = 0x28, // kFEPicture_ProfileEdge there
    kStartPicture_Circle = 0x4F,
    kStartPicture_Triangle = 0x50,
    kStartPicture_Cross = 0x51,
    kStartPicture_Square = 0x52
};

// Descriptive names: a button's name begins so far to the right of its picture, and the next button so far after the name.
static const float kButtonTextOffset = 35.0f;
static const float kButtonGap = 25.0f;
static const float kButtonRowHeight = 30.0f;
static const float kButtonsTop = 340.0f;
#endif

INCLUDE_ASM("main/loadscreens", Init__12cStartScreen);
#ifdef SKIP_ASM
void cStartScreen::Init()
{
    cAppMan::TheAppMan->GraphicsMan->InitTextures(0);
    cFont* font = &Font;
    font->loadFont("data/fonts/menu.sfn", 0);
    font->ScaleX = 1.8f;
    font->ScaleY = 1.4f;
    cAppMan::TheAppMan->Pictures->placeFrontEndPictures();
    cAppMan::TheAppMan->Pictures->loadFrontEndPictures(kPictureFile_FrontEnd, 0);
    // The original seems to mix these two up: cStartScreenSingle::setState sets them the other way round.
    WarningAlpha = 0.01667f;
    WarningAlphaStep = 1.0f;
    HasLoadedSettings = 0;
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
    graphics->SetLastPictureWeight(0.0f);
    StateTimer = 0;
    HasCardChanged = 0;
    HasSettingsFile = 0;
    SpaceNeeded = 0;
    NumReplays = 0;
    IsDone = 0;
    cAppMan::getAppMan()->startLoadModule(new ("FirstLoad", MEMF_FROMTOP) cFirstLoad);
    HasFocus = 1;
}
#endif

INCLUDE_ASM("main/loadscreens", loseFocus__12cStartScreen);
#ifdef SKIP_ASM
int cStartScreen::loseFocus()
{
    if (IsDone) {
        cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
        // Leaves the screen black for the module that comes next.
        while (!graphics->IsRenderReady()) {
        }
        graphics->SetViewportWindow(0.0f, 0.0f, graphics->GetScreenWidth(), graphics->GetScreenHeight());
        graphics->SetViewportOrthographic(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1000.0f);
        graphics->IdentityView();
        graphics->SetPixelTest(GM_DEPTHTEST_ALWAYS, GM_ALPHATEST_NONE, 0.08f);
        graphics->SetDrawLayer(DRAW_LAYER_BLACK_SCREEN);
        gShapeRenderer.Depth = 0.01f;
        graphics->SetBlendMode(GM_BLEND_ALPHA);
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
        if (!HasLoadedSettings) {
            gGameData.resetPlayerNames();
        }
        func_001843A0();
        Font.purge();
        graphics->PurgeTextures();
        HasFocus = 0;
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/loadscreens", render__12cStartScreen);
#ifdef SKIP_ASM
int cStartScreen::render()
{
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    if (!graphics->IsRenderReady()) {
        return 0;
    }
    graphics->SetViewportWindow(0.0f, 0.0f, graphics->GetScreenWidth(), graphics->GetScreenHeight());
    graphics->SetViewportOrthographic(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1000.0f);
    graphics->IdentityView();
    graphics->SetPixelTest(GM_DEPTHTEST_ALWAYS, GM_ALPHATEST_NONE, 0.08f);
    graphics->SetDrawLayer(DRAW_LAYER_BLACK_SCREEN);
    gShapeRenderer.Depth = 0.01f;
    graphics->SetBlendMode(GM_BLEND_ALPHA);
    graphics->SetTexture(-1, 0);
    gShapeRenderer.setColour(tRGB(0.0f, 0.0f, 0.0f));
    gShapeRenderer.drawTexturedRect(0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
    gShapeRenderer.setColour(tRGB(0.0f, 0.0f, 0.0f));
    drawPictureSized(getPicture(cAppMan::TheAppMan->Pictures, kStartPicture_Black), 0.0f, 0.0f, 1.0f, 1.0f, 0);
    if (!IsDone) {
        renderMessage();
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
        buttons |= pad->Buttons & ~pad->LastButtons;
    }
    return buttons;
}
#endif

INCLUDE_ASM("main/loadscreens", drawText__12cStartScreenPCUsii);
#ifdef SKIP_ASM
void cStartScreen::drawText(const unsigned short* text, int buttons, int centred)
{
    cTextBlock* box = &Text;
    box->setRect(112.0f, 96.0f, 416.0f, Font.MaxCharHeight * 4.0f);
    box->addText(text);
    box->setLineHeight(box->LineHeight + 4.0f);
    box->setCentred(true);
    box->getNumLines(); // the original counts them and doesn't use the number
    cAppMan::TheAppMan->GraphicsMan->SetBlendMode(GM_BLEND_ALPHA);
    gShapeRenderer.setColour(tRGB(1.0f, 1.0f, 1.0f));
    box->draw(-1, 0);
    if (buttons) {
        drawButtons(buttons, centred);
    }
}
#endif

INCLUDE_ASM("main/loadscreens", drawCardWarning__12cStartScreen);
#ifdef SKIP_ASM
void cStartScreen::drawCardWarning()
{
    cTextBlock* box = &Text;
    box->setRect(112.0f, 230.4f, 416.0f, Font.MaxCharHeight * 4.0f);
    box->clearText();
    box->addText(appText(kOVDontRemoveCard));
    box->setLineHeight(box->LineHeight + 4.0f);
    box->setCentred(true);
    cAppMan::TheAppMan->GraphicsMan->SetBlendMode(GM_BLEND_ALPHA);
    box->TextColour = tARGB(WarningAlpha, 1.0f, 1.0f, 1.0f);
    box->draw(-1, 0);
}
#endif

INCLUDE_ASM("main/loadscreens", getButtonsWidth__12cStartScreenii);
#ifdef SKIP_ASM
// Descriptive name: how wide a button's text is.
#define TEXT_WIDTH(id) Font.textExtent(appText(id), 0, 1.0f)

float cStartScreen::getButtonsWidth(int count, int buttons)
{
    float width = 0.0f;

    if (count == 3) {
        if (buttons & kStartButton_Continue) {
            width = TEXT_WIDTH(kOVContinue);
        } else {
            width = TEXT_WIDTH(kOVContinueNoSave);
        }
        width += TEXT_WIDTH(kOVRetry);
        if (buttons & kStartButton_Cancel) {
            width += TEXT_WIDTH(kOVCancel);
        } else if (buttons & kStartButton_CancelManage) {
            width += TEXT_WIDTH(kOVCancelManage);
        } else {
            width += TEXT_WIDTH(kOVFormat);
        }
    } else if (count == 2) {
        if (buttons & kStartButton_Continue) {
            width = TEXT_WIDTH(kOVContinue);
        } else {
            width = TEXT_WIDTH(kOVContinueNoSave);
        }
        if (buttons & kStartButton_Retry) {
            width += TEXT_WIDTH(kOVRetry);
        } else if (buttons & kStartButton_Cancel) {
            width += TEXT_WIDTH(kOVCancel);
        } else if (buttons & kStartButton_CancelManage) {
            width += TEXT_WIDTH(kOVCancelManage);
        } else {
            width += TEXT_WIDTH(kOVFormat);
        }
    } else if (count == 1) {
        if (buttons & kStartButton_ContinueNoSave) {
            width = TEXT_WIDTH(kOVContinueNoSave);
        } else if (buttons & kStartButton_Continue) {
            width = TEXT_WIDTH(kOVContinue);
        } else if (buttons & kStartButton_CancelManage) {
            width = TEXT_WIDTH(kOVCancelManage);
        } else if (buttons & kStartButton_Cancel) {
            width = TEXT_WIDTH(kOVCancel);
        } else if (buttons & kStartButton_Retry) {
            width = TEXT_WIDTH(kOVRetry);
        } else {
            width += TEXT_WIDTH(kOVFormat);
        }
    }
    width += count * kButtonTextOffset;
    return width + (count - 1) * kButtonGap;
}
#endif

INCLUDE_ASM("main/loadscreens", drawButton__12cStartScreenffiPCUs);
#ifdef SKIP_ASM
float cStartScreen::drawButton(float x, float y, int button, const unsigned short* text)
{
    int icon;

    switch (button) {
    case kStartButton_Continue:
    case kStartButton_ContinueNoSave:
        icon = kStartPicture_Cross;
        break;
    case kStartButton_RetryCircle:
        icon = kStartPicture_Circle;
        break;
    case kStartButton_Retry:
    case kStartButton_CancelManage:
    case kStartButton_Cancel:
        icon = kStartPicture_Triangle;
        break;
    case kStartButton_Format:
        icon = kStartPicture_Square;
        break;
    }
    drawPictureScaled(getPicture(cAppMan::TheAppMan->Pictures, icon), x, y, 0, 1.0f, 1.0f);
    gShapeRenderer.setColour(tRGB(1.0f, 1.0f, 1.0f));
    Font.text(x + kButtonTextOffset, y, text, 1.0f);
    return Font.textExtent(text, 0, 1.0f) + (kButtonTextOffset + kButtonGap);
}
#endif

INCLUDE_ASM("main/loadscreens", drawButtons__12cStartScreenii);
#ifdef SKIP_ASM
// Doesn't match yet, see doc/problematic_functions.md.
void cStartScreen::drawButtons(int buttons, int centred)
{
    int numButtons = 0;
    float x;
    float y = kButtonsTop;
    float width = 0.0f;

    // One button of each kind at most: to go on, to stop or format, and to try again.
    if (buttons & (kStartButton_Continue | kStartButton_ContinueNoSave)) {
        numButtons = 1;
    }
    if (buttons & (kStartButton_Cancel | kStartButton_CancelManage | kStartButton_Format)) {
        numButtons++;
    }
    if (buttons & (kStartButton_Retry | kStartButton_RetryCircle)) {
        numButtons++;
    }
    // Centred, the buttons stand beside each other, else one below the other.
    if (centred) {
        x = 320.0f - getButtonsWidth(numButtons, buttons) * 0.5f;
    } else {
        x = 160.0f;
    }
    if (numButtons == 3) {
        if (buttons & kStartButton_Continue) {
            width += drawButton(x, kButtonsTop, kStartButton_Continue, appText(kOVContinue));
        } else {
            width += drawButton(x, kButtonsTop, kStartButton_ContinueNoSave, appText(kOVContinueNoSave));
        }
        if (centred) {
            x += width;
        } else {
            y += kButtonRowHeight;
        }
        if (buttons & kStartButton_Retry) {
            width += drawButton(x, y, kStartButton_Retry, appText(kOVRetry));
        } else {
            width += drawButton(x, y, kStartButton_RetryCircle, appText(kOVRetry));
        }
        if (centred) {
            x += width;
        } else {
            y += kButtonRowHeight;
        }
        if (buttons & kStartButton_Cancel) {
            drawButton(x, y, kStartButton_Cancel, appText(kOVCancel));
        } else if (buttons & kStartButton_CancelManage) {
            drawButton(x, y, kStartButton_CancelManage, appText(kOVCancelManage));
        } else {
            drawButton(x, y, kStartButton_Format, appText(kOVFormat));
        }
    } else if (numButtons == 2) {
        if (buttons & kStartButton_Continue) {
            width += drawButton(x, kButtonsTop, kStartButton_Continue, appText(kOVContinue));
        } else {
            width += drawButton(x, kButtonsTop, kStartButton_Continue, appText(kOVContinueNoSave));
        }
        if (centred) {
            x += width;
        } else {
            y += kButtonRowHeight;
        }
        if (buttons & kStartButton_Retry) {
            drawButton(x, y, kStartButton_Retry, appText(kOVRetry));
        } else if (buttons & kStartButton_RetryCircle) {
            drawButton(x, y, kStartButton_RetryCircle, appText(kOVRetry));
        } else if (buttons & kStartButton_Cancel) {
            drawButton(x, y, kStartButton_Cancel, appText(kOVCancel));
        } else if (buttons & kStartButton_CancelManage) {
            drawButton(x, y, kStartButton_CancelManage, appText(kOVCancelManage));
        } else {
            drawButton(x, y, kStartButton_Format, appText(kOVFormat));
        }
    } else if (numButtons == 1) {
        if (buttons & kStartButton_Continue) {
            drawButton(x, kButtonsTop, kStartButton_Continue, appText(kOVContinue));
        }
        if (buttons & kStartButton_ContinueNoSave) {
            drawButton(x, kButtonsTop, kStartButton_ContinueNoSave, appText(kOVContinueNoSave));
        } else if (buttons & kStartButton_CancelManage) {
            drawButton(x, kButtonsTop, kStartButton_CancelManage, appText(kOVCancelManage));
        } else if (buttons & kStartButton_Cancel) {
            drawButton(x, kButtonsTop, kStartButton_Cancel, appText(kOVCancel));
        } else if (buttons & kStartButton_Retry) {
            drawButton(x, kButtonsTop, kStartButton_Retry, appText(kOVRetry));
        } else {
            drawButton(x, kButtonsTop, kStartButton_Format, appText(kOVFormat));
        }
    }
}
#endif

INCLUDE_ASM("main/loadscreens", getText__12cStartScreeni);
#ifdef SKIP_ASM
// Descriptive name: a text without the quotation mark in front of it. Written in place, getText doesn't match.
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
    // Doesn't match without the 0.
    cStartScreenSingle* screen = 0;
    screen = new ("cStartScreenSingle", 0) cStartScreenSingle;
    screen->HasFocus = 0;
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

INCLUDE_ASM("main/loadscreens", isRunning__12cStartScreen);

INCLUDE_RODATA("main/loadscreens", _vt$12cStartScreen);

INCLUDE_ASM("main/loadscreens", __tf12cStartScreen);

INCLUDE_ASM("main/loadscreens", _$_12cStartScreen);

INCLUDE_ASM("main/loadscreens", func_001844A0);

INCLUDE_ASM("main/loadscreens", func_001844C8);

INCLUDE_ASM("main/loadscreens", func_00184508__FPvi);

INCLUDE_ASM("main/loadscreens", func_00184528__9c2DRenderRC4tRGB);

INCLUDE_ASM("main/loadscreens", func_00184538__FPv);

INCLUDE_ASM("main/loadscreens", func_00184578__Fv);

INCLUDE_ASM("main/loadscreens", func_00184580__FP5tARGBfff);

