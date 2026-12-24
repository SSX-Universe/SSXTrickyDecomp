// Descriptive file name (the real one isn't known).
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "lessonman.h"
#include "gamedelete.h"
#endif
#include "input/input.h"
#include "ai/aistatehandler.h"
#include "_Unknown/tu_00169E38.h"
#include "_Unknown/tu_00196128.h"
#include "main/lessonman.h"
#include "render/unknown337fe8.h"
#include "ui/overlayrecord.h"
#include "ai/aiworld.h"
#include "render/font.h"
#include "sound/bxaudio.h"
#include "ui/overlayman.h"
#include "ui/pausemenuoverlay.h"
#include "ui/saveoverlay.h"
#include "util/menu.h"
#include "bx/bxutil.h"
#include "camera/bxcamera.h"
#include "replay/replay.h"
#include "string.h"
#include "ai/player.h"
#include "main/loadmodules.h"
#include "filesys.h"
#include "main/gamedata.h"
#include "render/ps2graphicsman.h"
#include "ui/backdropoverlay.h"
#include <stdio.h>

#ifdef SKIP_ASM
#include "ui/overlaycolours.h"

// Four more colours the file makes (unused in the code here; descriptive names).
static tRGB LessonMagenta = tRGB(1.0f, 0.0f, 1.0f);
static tRGB LessonPurple = tRGB(0.5f, 0.0f, 0.5f);
static tRGB LessonBlue = tRGB(0.0f, 0.0f, 1.0f);
static tRGB LessonDarkBlue = tRGB(0.0f, 0.0f, 0.5f);

#include "ui/overlaydefaults.h"
#include "ai/ai.h"

extern char D_0031DF38[];
extern char D_0031DF58[];
extern char D_0031DF70[];
// The inputs of the tricks: three tables for each value of a roster entry's Unknown5C, with rows of four values.
// Descriptive name: The scale of the chosen text of the trick menu, which goes up and down.
extern float gLessonTextScale;
// Descriptive name: How much the scale of the chosen text changes each frame.
extern float gLessonTextScaleStep;
extern const char D_0036E3E0[];
struct tARGB;
void drawWrappedText(const char* text, float x, float y, float width, float scale, const tARGB& colour, int flags);

// The parts of an overlay the lesson states draw.
void func_0014C2C0(cLessonMan* man, cScreenOverlay* overlay);
void func_0014C2C8(cLessonMan* man, cScreenOverlay* overlay);
// Descriptive name: draws the trick menu: five pictures with the chosen one framed, and the trick's name and buttons.
void drawTrickMenu(cLessonMan* man, cScreenOverlay* overlay);
// Descriptive name: draws the end of the preview: the trick's number and name.
void drawPreviewEnd(cLessonMan* man, cScreenOverlay* overlay);
// Descriptive name: draws the screen at the end of a practice.
void drawPracticeEnd(cLessonMan* man, cScreenOverlay* overlay);
// Descriptive name: draws the end of a lesson: the trick and whether it was passed.
void drawLessonEnd(cLessonMan* man, cScreenOverlay* overlay);
#endif

INCLUDE_RODATA("main/lessonman", D_0036E3E0);

INCLUDE_ASM("main/lessonman", __10cLessonManP13cAsyncBdrLoadi);
#ifdef SKIP_ASM
// Loads the pictures of the trick pages and the rider's tutorial, and maps the pad as the button map file says.
cLessonMan::cLessonMan(cAsyncBdrLoad*, int bucket) : cBxObjNode(bucket)
{
    reset();
    UnknownA0 = 20.0f;
    UnknownA4 = 20.0f;
    TrickInfo.Font = cAppMan::TheAppMan->Unknown60;
    Unknown4E8 = 0;
    Unknown50C = 0;
    UnknownB0 = 0;
    UnknownB4 = 0;
    UnknownB8 = 0;
    TrickList = new ("LessonBuffer", 0) cLessonTrickList;
    TrickList->Current = 0;
    TrickList->Total = 0;
    cPlayer* player = cAppMan::TheAppMan->Unknown730->Unknown1C->Unknown8C[0];
    Unknown510 = player->Unknown464->Unknown38;
    const tAIUnknown331EA8* rider = &gRiderRecords[Unknown510];
    cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
    int texture = 0;
    char path[0x100];
    for (int page = 0; page < 6; page++) {
        sprintf(path, D_0031DF70, rider->Prefix, page, ".ssh");
        void* file = REAL__loadfileadr_(path, 0x10);
        for (int i = 0; i < 5; i++) {
            char name[0x10];
            sprintf(name, "%02d", i + 1);
            Unknown470[texture++] = graphics->AddTexture(
                reinterpret_cast<const SHAPE*>(SHAPE_pointer(file, i)), name, GM_TEXTYPE_DYNAMIC);
        }
        REAL__MEM_free(file);
    }
    sprintf(path, D_0031DF58, rider->Prefix);
    UnknownA8 = 0;
    UnknownA8 = new ("inputbig", 0) cUnknown23BB70;
    UnknownA8->open(path, 0);
    cInput* input = player->Unknown870;
    input->getMap(Controls.Values, Controls.Masks, Controls.Axes);
    int buttons[16] = {
        0x1000, 0x400, 0x2000, 0x200, 0x2400, 0x1200, 0x2200, 0x3000,
        0x600, 0x1400, 0x2600, 0x3400, 0x1600, 0x3200, 0x3600, 0
    };
    cInputParserUnknown parser;
    if (parser.loadFile(0)) {
        int (*row)[4] = kTrickInputs[player->Unknown464->Unknown5C][player->Unknown464->Unknown44];
        for (int i = 0; buttons[i] != 0; i++) {
            input->setButtons(row[i][0], parser.getBoolGrabFirst(i), parser.getBoolGrabSecond(i));
        }
        input->setButtons(27, parser.getBoolFirst(0), parser.getBoolSecond(0));
        input->setButtons(28, parser.getBoolFirst(1), parser.getBoolSecond(1));
        input->setButtons(29, parser.getBoolFirst(2), parser.getBoolSecond(2));
        input->setButtons(30, parser.getBoolFirst(3), parser.getBoolSecond(3));
        input->setButtons(31, parser.getBoolFirst(4), parser.getBoolSecond(4));
        input->setButtons(32, parser.getBoolFirst(5), parser.getBoolSecond(5));
        input->setButtons(33, parser.getBoolFirst(6), parser.getBoolSecond(6));
        input->setButtons(34, parser.getBoolFirst(7), parser.getBoolSecond(7));
        input->setButtons(35, parser.getBoolFirst(8), parser.getBoolSecond(8));
        input->setButtons(36, parser.getBoolFirst(9), parser.getBoolSecond(9));
        input->setButtons(37, parser.getBoolFirst(10), parser.getBoolSecond(10));
        input->setButtons(38, parser.getBoolFirst(11), parser.getBoolSecond(11));
        input->setButtons(39, parser.getBoolFirst(12), parser.getBoolSecond(12));
        input->setButtons(40, parser.getBoolFirst(13), parser.getBoolSecond(13));
        input->setAxis(0, parser.getAnalogFirst(0), parser.getAnalogSecond(0));
        input->setAxis(1, parser.getAnalogFirst(1), parser.getAnalogSecond(1));
        input->setAxis(2, parser.getAnalogFirst(2), parser.getAnalogSecond(2));
        input->setAxis(3, parser.getAnalogFirst(3), parser.getAnalogSecond(3));
        input->setAxis(4, parser.getAnalogFirst(4), parser.getAnalogSecond(4));
        input->setAxis(5, parser.getAnalogFirst(5), parser.getAnalogSecond(5));
        input->setAxis(6, parser.getAnalogFirst(6), parser.getAnalogSecond(6));
        input->setAxis(7, parser.getAnalogFirst(7), parser.getAnalogSecond(7));
        input->setAxis(8, parser.getAnalogFirst(8), parser.getAnalogSecond(8));
        input->setAxis(9, parser.getAnalogFirst(9), parser.getAnalogSecond(9));
        input->setAxis(10, parser.getAnalogFirst(10), parser.getAnalogSecond(10));
        input->setAxis(11, parser.getAnalogFirst(11), parser.getAnalogSecond(11));
        input->setAxis(12, parser.getAnalogFirst(12), parser.getAnalogSecond(12));
        input->setAxis(13, parser.getAnalogFirst(13), parser.getAnalogSecond(13));
        input->setAxis(14, parser.getAnalogFirst(14), parser.getAnalogSecond(14));
        input->setAxis(15, parser.getAnalogFirst(15), parser.getAnalogSecond(15));
    }
    input->getMap(PreviewControls.Values, PreviewControls.Masks, PreviewControls.Axes);
    input->setMap(Controls.Values, Controls.Masks, Controls.Axes);
}
#endif

INCLUDE_ASM("main/lessonman", _$_10cLessonMan);
#ifdef SKIP_ASM
cLessonMan::~cLessonMan()
{
    if (TrickList) {
        delete TrickList;
    }
    if (UnknownA8) {
        UnknownA8->close();
        delete UnknownA8;
        UnknownA8 = 0;
    }
}
#endif

INCLUDE_ASM("main/lessonman", reset__10cLessonMan);
#ifdef SKIP_ASM
void cLessonMan::reset()
{
    PreviousState = 0;
    PreviousHandler = 0;
    State = kLessonStateNull;
    NextState = 0;
    CurrentHandler = 0;
    Unknown54 = 0;
    Selected = 0;
    NumChoices = 0;
    Unknown60 = 0;
    Unknown64 = 0;
    MEM_fill(Choices, 0, sizeof(Choices));
    int i = 6;
    do {
        Unknown84[i] = 1;
        i--;
    } while (i >= 0);
    setNextState(kLessonStateInit);
}
#endif

INCLUDE_RODATA("main/lessonman", D_0036E450);

INCLUDE_ASM("main/lessonman", restart__10cLessonMan);
#ifdef SKIP_ASM
// Starts the current step again.
void cLessonMan::restart()
{
    clearWorld();
    TrickList->Current = 0;
    cAppMan::TheAppMan->Unknown730->Unknown38->hideOverlay(10, -1);
    cAppMan::TheAppMan->Unknown730->Unknown38->showOverlay(14, -1);
    cAppMan::TheAppMan->Unknown730->Unknown1C->setAIState(AIS_Countdown);
    switch (State) {
    case kLessonStatePracticeEnd:
        setNextState(kLessonStatePractice);
        break;
    case kLessonStatePreviewEnd:
        setNextState(kLessonStatePreview);
        break;
    case kLessonStateEnd:
        setNextState(kLessonStatePerform);
        break;
    case kLessonStatePreview:
    case kLessonStatePerform:
    case kLessonStatePractice:
        resetRider();
        break;
    default:
        setNextState(kLessonStatePreview);
        break;
    }
}
#endif

INCLUDE_ASM("main/lessonman", resetRider__10cLessonMan);
#ifdef SKIP_ASM
void cLessonMan::resetRider()
{
    Unknown54 = 0;
    Unknown64 = 0;
    UnknownAC = 0;
    cPlayer* player = cAppMan::TheAppMan->Unknown730->Unknown1C->Unknown8C[0];
    if (Unknown50C == 5) {
        player->cBoarderState::Unknown1C = 1.0f;
        player->cBoarderState::Unknown24 = 20.0f;
    } else {
        player->cBoarderState::Unknown1C = 0.0f;
        player->cBoarderState::Unknown24 = 0.0f;
    }
}
#endif

INCLUDE_ASM("main/lessonman", showPose__10cLessonMan);
#ifdef SKIP_ASM
void cLessonMan::showPose()
{
    if (isPreviewing()) {
        cPlayer* player = cAppMan::TheAppMan->Unknown730->Unknown1C->Unknown8C[0];
        player->Unknown870->Pad->getState(&Pose);
        tPadDeviceState pose = TrickList->Tricks[TrickList->Current].Pose;
        player->Unknown870->Pad->setState(&pose);
    }
}
#endif

INCLUDE_ASM("main/lessonman", stepTrickInput__10cLessonManP14tComputerInput);
#ifdef SKIP_ASM
void cLessonMan::stepTrickInput(tComputerInput* input)
{
    if (isPreviewing()) {
        if (TrickList->Current < TrickList->Total) {
            TrickList->Current++;
        }
        cAppMan::TheAppMan->Unknown730->Unknown1C->Unknown8C[0]->Unknown870->Pad->setState(&Pose);
    }
    if (isPerforming()) {
        if (TrickList->Current < TrickList->Total) {
            TrickList->Current++;
        }
    }
}
#endif

INCLUDE_ASM("main/lessonman", restorePad__10cLessonMan);
#ifdef SKIP_ASM
void cLessonMan::restorePad()
{
    if (isPreviewing()) {
        cAppMan::TheAppMan->Unknown730->Unknown1C->Unknown8C[0]->Unknown870->Pad->setState(&Pose);
    }
}
#endif

INCLUDE_ASM("main/lessonman", update__10cLessonMan);
#ifdef SKIP_ASM
void cLessonMan::update()
{
    if (reinterpret_cast<cPauseMenuOverlay*>(cAppMan::TheAppMan->Unknown730->Unknown38->getPauseMenuOverlay())->Flags) {
        return;
    }
    if (gMenuSystem.isActive()) {
        return;
    }
    Ticks++;
    if (NextState != 0) {
        changeState(NextState);
        NextState = 0;
    }
    if (PreviousState != State) {
        if (PreviousHandler != 0) {
            PreviousHandler->OnLoseState(*this);
        }
        Ticks = 0;
        CurrentHandler->OnGainState(*this);
        PreviousHandler = 0;
        PreviousState = State;
    }
    CurrentHandler->OnUpdate(*this);
}
#endif

INCLUDE_ASM("main/lessonman", setNextState__10cLessonMani);
#ifdef SKIP_ASM
void cLessonMan::setNextState(int state)
{
    if (state == kLessonStateBase) {
        startBlack();
        cAppMan::TheAppMan->Unknown730->Unknown38->hideOverlay(10, -1);
    }
    NextState = state;
}
#endif

INCLUDE_ASM("main/lessonman", changeState__10cLessonMani);
#ifdef SKIP_ASM
void cLessonMan::changeState(int state)
{
    if (state == State) {
        return;
    }
    PreviousState = State;
    PreviousHandler = CurrentHandler;
    switch (state) {
    case kLessonStateInit:
        State = kLessonStateInit;
        CurrentHandler = &InitHandler;
        break;
    case kLessonStateIntro:
        State = kLessonStateIntro;
        CurrentHandler = &IntroHandler;
        break;
    case kLessonStateStart:
        State = kLessonStateStart;
        CurrentHandler = &StartHandler;
        break;
    case kLessonStateWait:
        State = kLessonStateWait;
        CurrentHandler = &WaitHandler;
        break;
    case kLessonStatePreview:
        State = kLessonStatePreview;
        CurrentHandler = &PreviewHandler;
        break;
    case kLessonStatePreviewEnd:
        State = kLessonStatePreviewEnd;
        CurrentHandler = &PreviewEndHandler;
        break;
    case kLessonStatePerform:
        State = kLessonStatePerform;
        CurrentHandler = &PerformHandler;
        break;
    case kLessonStatePractice:
        State = kLessonStatePractice;
        CurrentHandler = &PracticeHandler;
        break;
    case kLessonStatePracticeEnd:
        State = kLessonStatePracticeEnd;
        CurrentHandler = &PracticeEndHandler;
        break;
    case kLessonStateEnd:
        State = kLessonStateEnd;
        CurrentHandler = &EndHandler;
        break;
    case kLessonStateBase:
        State = kLessonStateBase;
        CurrentHandler = &ExitHandler;
        break;
    default:
        CurrentHandler = 0;
        State = kLessonStateNull;
        break;
    }
}
#endif

INCLUDE_ASM("main/lessonman", render__10cLessonMan);
#ifdef SKIP_ASM
void cLessonMan::render()
{
    cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
    int saved = graphics->GetDrawLayer();
    graphics->PushViewport();
    graphics->SetViewportOrthographic(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1000.0f);
    graphics->IdentityView();
    graphics->SetBlendMode(0);
    D_00337FE8.Unknown10 = 0.15f;
    graphics->SetDepthMask(0);
    graphics->SetPixelTest(2, 2, 0.08f);
    if (State == kLessonStatePreview || State == kLessonStatePerform) {
        drawController();
    }
    graphics->PopViewport();
    graphics->SetPixelTest(1, 2, 0.08f);
    graphics->SetDepthMask(0);
    graphics->SetDrawLayer(saved);
}
#endif

INCLUDE_ASM("main/lessonman", drawController__10cLessonMan);
#ifdef SKIP_ASM
void cLessonMan::drawController()
{
    cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
    graphics->SetDrawLayer(8);
    D_00337FE8.Colour.A = 1.0f;
    D_00337FE8.Colour.R = 1.0f;
    D_00337FE8.Colour.G = 1.0f;
    D_00337FE8.Colour.B = 1.0f;
    drawPictureScaled(getPicture(cAppMan::TheAppMan->Unknown728, 0x60), UnknownA0, UnknownA4, 0, 1.0f, 1.0f);
    if (TrickList->Current <= 120) {
        return;
    }
    cPlayer* player = cAppMan::TheAppMan->Unknown730->Unknown1C->Unknown8C[0];
    graphics->SetDrawLayer(9);
    D_00337FE8.Colour.A = 1.0f;
    D_00337FE8.Colour.R = 1.0f;
    D_00337FE8.Colour.G = 1.0f;
    D_00337FE8.Colour.B = 1.0f;
    tLessonTrick trick = TrickList->Tricks[TrickList->Current - 1];
    int buttons = 0;
    int i;
    for (i = 0; i < 14; i++) {
        if ((trick.Unknown04 >> i) & 1) {
            buttons |= player->Unknown870->Values[27 + i];
        }
    }
    for (i = 0; i < 26; i++) {
        if ((trick.Unknown08 >> i) & 1) {
            int mask = player->Unknown870->Values[i];
            if (mask != -1) {
                buttons |= mask;
            }
        }
    }
    buttons |= trick.Pose.Unknown04 & 0xF;
    int directions = buttons & player->Unknown870->Values[32];
    int first = -1;
    int count = 0;
    for (int i = 0; i < 32; i++) {
        if ((directions >> i) & 1) {
            count++;
            if (first == -1) {
                first = i;
            }
        }
    }
    if (count > 1 && first != -1) {
        buttons &= ~directions;
        buttons |= 1 << first;
    }
    for (int i = 0; i < 14; i++) {
        float x = UnknownA0 + kPadPictures[i].X;
        float y = UnknownA4 + kPadPictures[i].Y;
        if (buttons & kPadPictures[i].Buttons) {
            drawPictureScaled(getPicture(cAppMan::TheAppMan->Unknown728, kPadPictures[i].Picture), x, y, 0, 1.0f, 1.0f);
        }
    }
}
#endif

INCLUDE_ASM("main/lessonman", drawOverlay__10cLessonManP14cScreenOverlay);
#ifdef SKIP_ASM
// Draws the lesson's part of an overlay.
void cLessonMan::drawOverlay(cScreenOverlay* overlay)
{
    if (reinterpret_cast<cPauseMenuOverlay*>(cAppMan::TheAppMan->Unknown730->Unknown38->getPauseMenuOverlay())->Flags) {
        return;
    }
    if (gMenuSystem.isActive()) {
        return;
    }
    switch (State) {
    case kLessonStateIntro:
        func_0014C2C0(this, overlay);
        break;
    case kLessonStateStart:
        func_0014C2C8(this, overlay);
        break;
    case kLessonStateWait:
        drawTrickMenu(this, overlay);
        break;
    case kLessonStatePreview:
    case kLessonStatePerform:
        drawController();
        break;
    case kLessonStateEnd:
        drawLessonEnd(this, overlay);
        break;
    case kLessonStatePreviewEnd:
        drawPreviewEnd(this, overlay);
        break;
    case kLessonStatePracticeEnd:
        drawPracticeEnd(this, overlay);
        break;
    case kLessonStatePractice:
    case kLessonStateBase:
        break;
    }
    if (static_cast<cBackdropOverlay*>(cAppMan::TheAppMan->Unknown730->Unknown38->getLessonOverlay())->hasMessage()) {
        cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
        graphics->SetDrawLayer(8);
        graphics->SetBlendMode(3);
        graphics->SetTexture(-1, 0);
        D_00337FE8.Colour.A = 0.8f;
        D_00337FE8.Colour.R = 0.1f;
        D_00337FE8.Colour.G = 0.1f;
        D_00337FE8.Colour.B = 0.1f;
        D_00337FE8.drawRect(0.0f, 0.0f, 640.0f, 480.0f);
        graphics->SetDrawLayer(9);
        static_cast<cBackdropOverlay*>(cAppMan::TheAppMan->Unknown730->Unknown38->getLessonOverlay())
            ->drawPromptMessage();
    }
}
#endif

INCLUDE_ASM("main/lessonman", func_0014C2A8__10cLessonMan);
#ifdef SKIP_ASM
void cLessonMan::func_0014C2A8()
{
    Unknown64 = 1;
}
#endif

void cLessonMan::func_0014C2B8()
{
}

INCLUDE_ASM("main/lessonman", func_0014C2C0__FP10cLessonManP14cScreenOverlay);
#ifdef SKIP_ASM
void func_0014C2C0(cLessonMan* man, cScreenOverlay* overlay)
{
}
#endif

INCLUDE_ASM("main/lessonman", func_0014C2C8__FP10cLessonManP14cScreenOverlay);
#ifdef SKIP_ASM
void func_0014C2C8(cLessonMan* man, cScreenOverlay* overlay)
{
}
#endif

INCLUDE_ASM("main/lessonman", drawTrickMenu__FP10cLessonManP14cScreenOverlay);
#ifdef SKIP_ASM
// Draws the trick menu: the page's five pictures with the chosen one framed, and the trick's name and buttons.
void drawTrickMenu(cLessonMan* man, cScreenOverlay* overlay)
{
    tAIUnknownTable& data = D_0032B390; // retail takes its address here, before the first call
    static_cast<cBackdropOverlay*>(overlay)->drawBackdrop(man->Unknown53C, 4);
    cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
    graphics->SetDrawLayer(6);
    unsigned short title[0x38];
    formatText(title,
        LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0xEA8),
        riderRecord(man->Unknown510).Unknown04);
    D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    overlay->Unknown08->textCentred(1.04f, 320.0f, 65.0f, title);
    tAIUnknownSlotInfo* slot = reinterpret_cast<tAIUnknownSlotInfo*>(data.func_00163F18(data.getSlotId(0)));
    if (slot->countCompletePages() >= man->Unknown50C) {
        D_00337FE8.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
    } else {
        D_00337FE8.setColour(tARGB(1.0f, 0.5f, 0.5f, 0.5f));
    }
    unsigned short page[0x10];
    formatText(page,
        LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0xE6A), man->Unknown50C + 1);
    float pageWidth = overlay->Unknown08->textExtent(page, 0, 1.12f);
    overlay->Unknown08->textShadowed(1.12f, 212.0f, 110.0f, page);
    D_00337FE8.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
    unsigned short number[0x20];
    formatText(number,
        LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0xEA7), man->Unknown4E8 + 1);
    overlay->Unknown08->textCentred(0.61f, 318.0f, 155.0f, number);
    unsigned short progress[0x20]; // made but not drawn
    formatText(progress,
        LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0xE6B),
        slot->countDoneOnPage(man->Unknown50C), getPageSize(man->Unknown50C));
    if (gLessonTextScale > 1.05f || gLessonTextScale < 0.95f) {
        gLessonTextScaleStep = -gLessonTextScaleStep;
    }
    gLessonTextScale += gLessonTextScaleStep;
    float centres[5] = {0.166f, 0.333f, 0.5f, 0.666f, 0.833f};
    float widths[5] = {90.0f, 90.0f, 90.0f, 90.0f, 90.0f};
    float heights[5] = {70.0f, 70.0f, 70.0f, 70.0f, 70.0f};
    float y = 215.0f;
    if (man->UnknownB0 == 1) {
        float scale = gLessonTextScale * 0.97f;
        widths[man->UnknownB4] *= scale;
        heights[man->UnknownB4] *= scale;
        y += (1.0f - scale) * 45.0f;
    }
    for (int i = 0; i < 5; i++) {
        if (slot->isDone(man->UnknownB8 + i)) {
            D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        } else {
            D_00337FE8.setColour(tARGB(1.0f, 0.5f, 0.5f, 0.5f));
        }
        graphics->SetDrawLayer(6);
        graphics->SetTexture(man->Unknown470[man->UnknownB8 + i], 0);
        if (i == man->UnknownB4) {
            D_00337FE8.drawRect(centres[i] * 640.0f - widths[i] * 0.5f, y, widths[i], heights[i]);
        } else {
            D_00337FE8.drawRect(centres[i] * 640.0f - widths[i] * 0.5f, 215.0f, widths[i], heights[i]);
        }
    }
    graphics->SetTexture(-1, 0);
    float thickness = 4.0f;
    D_00337FE8.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
    float left = centres[man->UnknownB4] * 640.0f - widths[man->UnknownB4] * 0.5f;
    float right = centres[man->UnknownB4] * 640.0f + widths[man->UnknownB4] * 0.5f;
    float bottom = y + heights[man->UnknownB4];
    float half = thickness * 0.5f;
    if (man->UnknownB0) {
        D_00337FE8.drawRect(left - half, y - half, widths[man->UnknownB4] + thickness, thickness);
        D_00337FE8.drawRect(left - half, y - half, thickness, heights[man->UnknownB4] + thickness);
        D_00337FE8.drawRect(right - half, y - half, thickness, heights[man->UnknownB4] + thickness);
        D_00337FE8.drawRect(left - half, bottom - half, widths[man->UnknownB4] + thickness, thickness);
    }
    D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    float scale = gLessonTextScale * 1.2f;
    if (man->UnknownB0 == 0) {
        if (man->Unknown50C > 0) {
            overlay->drawPicture(0x2B, 192.0f, 126.0f, 0x60, scale, scale);
        }
        if (man->Unknown50C < 5) {
            overlay->drawPicture(0x2C, pageWidth + 212.0f + 25.0f, 126.0f, 0x60, scale, scale);
        }
    } else if (man->UnknownB0 == 1) {
        if (man->UnknownB4 > 0) {
            overlay->drawPicture(0x2B, 31.0f, 249.0f, 0x60, scale, scale);
        }
        if (man->UnknownB4 < 4) {
            overlay->drawPicture(0x2C, 604.0f, 249.0f, 0x60, scale, scale);
        }
    }
    char name[0x100];
    gGenTrickName(name, &getTrickDef(man->Unknown510, man->Unknown4E8)->Name);
    D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    if (static_cast<unsigned int>(func_002FD260(name)) < 53) {
        overlay->Unknown04->textCentred(0.9f, 314.0f, 187.0f, name);
    } else {
        overlay->Unknown04->textCentred(0.765f, 314.0f, 189.0f, name);
    }
    D_00337FE8.setColour(tARGB(1.0f, 0.9804f, 0.7843f, 0.1686f));
    if (slot->isDone(man->Unknown4E8)) {
        overlay->Unknown04->textCentred(0.8f, 320.0f, 345.0f,
            LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0xC93));
    }
    D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    man->drawTrick(320.0f, 307.19998f);
    if (man->UnknownB0 == 2) {
        man->drawMenu(1);
    } else {
        man->drawMenu(0);
    }
    if (man->UnknownB0) {
        float y = (man->Unknown53C + 480.0f) * 0.5f - 40.0f - 23.0f;
        D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        overlay->drawPicture(0x73, 40.0f, y, 0, 1.0f, 1.0f);
        D_00337FE8.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        overlay->Unknown04->textShadowed(0.73f, 64.0f, y + 4.0f,
            LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0x1D7));
    }
    D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    if (man->UnknownB0 == 0) {
        overlay->Unknown04->textCentred(0.73f, 320.0f, 399.0f,
            LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0xDD9));
    } else if (man->UnknownB0 == 1) {
        overlay->Unknown04->textCentred(0.73f, 320.0f, 399.0f,
            LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0xDDA));
    }
}
#endif

INCLUDE_ASM("main/lessonman", drawTrick__10cLessonManff);
#ifdef SKIP_ASM
void cLessonMan::drawTrick(float arg0, float arg1)
{
    cPlayer* player = cAppMan::TheAppMan->Unknown730->Unknown1C->Unknown8C[0];
    TrickInfo.setTrick(player->Unknown870, Unknown510, Unknown4E8);
    TrickInfo.draw(player->Unknown870, arg0, arg1);
}
#endif

INCLUDE_ASM("main/lessonman", drawPreviewEnd__FP10cLessonManP14cScreenOverlay);
#ifdef SKIP_ASM
// Draws the end of the preview: the trick's number and name.
void drawPreviewEnd(cLessonMan* man, cScreenOverlay* overlay)
{
    static_cast<cBackdropOverlay*>(overlay)->drawBackdrop(man->Unknown53C, 4);
    char name[0x100];
    gGenTrickName(name, &getTrickDef(man->Unknown510, man->Unknown4E8)->Name);
    unsigned short title[0x10];
    formatText(title, LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0xEA7), man->Unknown4E8 + 1);
    D_00337FE8.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
    overlay->Unknown08->textCentred(1.0f, 320.0f, 155.0f, title);
    D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    drawWrappedText(name, 320.0f, 200.0f, 480.0f, 0.85f, tARGB(1.0f, 1.0f, 1.0f, 1.0f), 1);
    man->drawMenu(1);
}
#endif

INCLUDE_ASM("main/lessonman", drawPracticeEnd__FP10cLessonManP14cScreenOverlay);
#ifdef SKIP_ASM
void drawPracticeEnd(cLessonMan* man, cScreenOverlay* overlay)
{
    static_cast<cBackdropOverlay*>(overlay)->drawBackdrop(man->Unknown53C, 4);
    cAIUnknown5820* score = &cAppMan::TheAppMan->Unknown730->getView(0)->Unknown14->Unknown5820;
    char name[0x100];
    libc__strcpy_newlib_(name, score->getTrickName());
    D_00337FE8.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
    overlay->Unknown08->textCentred(0.8f, 320.0f, 165.0f,
                                      LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0xEBB));
    if (libc__strcmp(name, D_0036E3E0)) {
        drawWrappedText(score->getTrickName(), 320.0f, 215.0f, 480.0f, 0.85f, tARGB(1.0f, 1.0f, 1.0f, 1.0f), 1);
    } else {
        D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        const unsigned short* text = LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), man->UnknownAC);
        overlay->Unknown04->textCentred(0.9f, 320.0f, 215.0f, text);
    }
    man->drawMenu(1);
}
#endif

INCLUDE_ASM("main/lessonman", drawLessonEnd__FP10cLessonManP14cScreenOverlay);
#ifdef SKIP_ASM
// Draws the end of a lesson: the trick and whether it was passed.
void drawLessonEnd(cLessonMan* man, cScreenOverlay* overlay)
{
    static_cast<cBackdropOverlay*>(overlay)->drawBackdrop(man->Unknown53C, 4);
    cUnknown195FF0 text;
    text.setFont(overlay->Unknown04);
    text.init();
    text.TextColour = tVec4F(1.0f, 1.0f, 1.0f, 1.0f);
    text.setScale(0.82f, 0.82f);
    text.Unknown20 = 1;
    text.Unknown24 = 0;
    text.setRect(130.0f, 235.0f, 360.0f, 150.0f);
    text.setLineHeight(text.Unknown14 + 3.0f);
    char name[0x100];
    gGenTrickName(name, &getTrickDef(man->Unknown510, man->Unknown4E8)->Name);
    if (man->Unknown64) {
        text.addText(LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0x22F));
    } else {
        text.addText(LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0x22E));
    }
    unsigned short title[0x10];
    formatText(title, LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0xEA7), man->Unknown4E8 + 1);
    D_00337FE8.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
    overlay->Unknown08->textCentred(1.0f, 320.0f, 135.0f, title);
    D_00337FE8.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    drawWrappedText(name, 320.0f, 180.0f, 480.0f, 0.85f, tARGB(1.0f, 1.0f, 1.0f, 1.0f), 1);
    text.wrapText(0);
    text.draw(-1, 0);
    man->drawMenu(1);
}
#endif

INCLUDE_ASM("main/lessonman", drawMenu__10cLessonMani);
#ifdef SKIP_ASM
// Draws the menu under the overlay, unless the overlay asks a question of its own.
void cLessonMan::drawMenu(int arg)
{
    if (static_cast<cBackdropOverlay*>(cAppMan::TheAppMan->Unknown730->Unknown38->getLessonOverlay())->Unknown328[0]) {
        return;
    }
    cAppMan::TheAppMan->Unknown724->SetDrawLayer(0x10);
    float y = (Unknown53C + 480.0f) * 0.5f - 40.0f;
    static_cast<cBackdropOverlay*>(cAppMan::TheAppMan->Unknown730->Unknown38->getLessonOverlay())->drawMenu(
        600.0f, y, 3, 0, 0.73f, Choices, NumChoices, Selected, 0x74, 1, arg, Unknown84);
}
#endif

INCLUDE_ASM("main/lessonman", updateMenu__10cLessonMan);
#ifdef SKIP_ASM
int cLessonMan::updateMenu()
{
    int state = UnknownB0;
    cPadDevice* pad = cAppMan::TheAppMan->Unknown730->Unknown1C->Unknown8C[0]->Unknown870->Pad;
    int pressed = pad->Unknown10 & ~pad->Unknown0C;
    pad->Unknown0C |= pad->Unknown10 & pressed;
    if (state == 2) {
        if (pressed & 0x20001) {
            if (Selected > 0) {
                cAppMan::TheAppMan->Unknown730->Unknown38->getLessonOverlay()->playMoveSound();
                Selected--;
            }
        } else if (pressed & 0x40002) {
            if (Selected < NumChoices - 1) {
                cAppMan::TheAppMan->Unknown730->Unknown38->getLessonOverlay()->playMoveSound();
                Selected++;
            }
        }
    }
    return pressed;
}
#endif

INCLUDE_ASM("main/lessonman", clearWorld__10cLessonMan);
#ifdef SKIP_ASM
void cLessonMan::clearWorld()
{
    gBucketMan.purgeBucket(3);
    gBucketMan.purgeBucket(13);
    gBucketMan.purgeBucket(4);
    cAppMan::TheAppMan->Unknown730->Unknown38->hideOverlay(12, 0);
    cAppMan::TheAppMan->Unknown730->getView(0)->Unknown10->reset();
    resetHandlerEffects(cAppMan::TheAppMan->Unknown730->Unknown1C->Unknown8C[0]->Unknown5AE0);
    resetWorld(cAppMan::TheAppMan->Unknown730->Unknown14);
    cAppMan::TheAppMan->Unknown730->LessonMan->resetPlayer();
    cAppMan::TheAppMan->Unknown730->getView(0)->Unknown10->restartView();
    startBlack();
}
#endif

INCLUDE_ASM("main/lessonman", resetPlayer__10cLessonMan);
#ifdef SKIP_ASM
void cLessonMan::resetPlayer()
{
    cPlayer* player = cAppMan::TheAppMan->Unknown730->Unknown1C->Unknown8C[0];
    cEventPath* first = gPaths.getMainPath();
    cAIPath* second = gPaths.getStartPath(0);
    player->setPaths(first, second);
    player->initAlways();
    player->putAtLessonGate();
}
#endif

void cLessonMan::func_0014D928(int)
{
}

INCLUDE_ASM("main/lessonman", func_0014D930__10cLessonMan);
#ifdef SKIP_ASM
void cLessonMan::func_0014D930()
{
    if (!Unknown54) {
        Unknown54 = 1;
    }
}
#endif

INCLUDE_ASM("main/lessonman", setupPreviewEndMenu__10cLessonMan);
#ifdef SKIP_ASM
void cLessonMan::setupPreviewEndMenu()
{
    Selected = 0;
    NumChoices = 4;
    MEM_fill(Choices, 0, sizeof(Choices));
    Choices[0] = getText(0x22C);
    Choices[1] = getText(0x195);
    Choices[2] = getText(0x191);
    Choices[3] = getText(0x18E);
}
#endif

INCLUDE_ASM("main/lessonman", setupPracticeEndMenu__10cLessonMan);
#ifdef SKIP_ASM
void cLessonMan::setupPracticeEndMenu()
{
    Selected = 0;
    NumChoices = 3;
    MEM_fill(Choices, 0, sizeof(Choices));
    Choices[0] = getText(0x22C);
    Choices[1] = getText(0x191);
    Choices[2] = getText(0x18E);
}
#endif

INCLUDE_ASM("main/lessonman", setupLessonEndMenu__10cLessonMan);
#ifdef SKIP_ASM
void cLessonMan::setupLessonEndMenu()
{
    Selected = 0;
    NumChoices = 3;
    MEM_fill(Choices, 0, sizeof(Choices));
    Choices[0] = getText(0x22C);
    Choices[1] = getText(0x191);
    Choices[2] = getText(0x18E);
}
#endif

INCLUDE_ASM("main/lessonman", setupWaitMenu__10cLessonMan);
#ifdef SKIP_ASM
void cLessonMan::setupWaitMenu()
{
    switch (UnknownB0) {
    case 0:
        Selected = 0;
        NumChoices = 1;
        Choices[0] = LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0x22D);
        break;
    case 1:
        Selected = 0;
        NumChoices = 1;
        Choices[0] = LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0x22D);
        break;
    case 2:
        Selected = Unknown60;
        NumChoices = 4;
        MEM_fill(Choices, 0, sizeof(Choices));
        Choices[0] = getText(0x199);
        Choices[1] = getText(0x195);
        Choices[2] = getText(0x198);
        Choices[3] = getText(0x18E);
        break;
    }
}
#endif

INCLUDE_ASM("main/lessonman", OnGainState__18cLessonInitHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonInitHandler::OnGainState(cLessonMan& man)
{
}
#endif

INCLUDE_RODATA("main/lessonman", D_0036E508);

INCLUDE_RODATA("main/lessonman", D_0036E520);

INCLUDE_RODATA("main/lessonman", D_0036E538);

INCLUDE_ASM("main/lessonman", OnGainState__19cLessonIntroHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonIntroHandler::OnGainState(cLessonMan& man)
{
    gpBXAudio->ClearAndPurge(0);
    gpBXAudio->SayLessonLine(0);
    cAppMan::TheAppMan->Unknown730->getView(0)->Unknown10->startScript("RaceInBlocks2", 0);
    cAppMan::TheAppMan->Unknown730->Unknown38->showOverlay(10, -1);
}
#endif

INCLUDE_ASM("main/lessonman", OnUpdate__19cLessonIntroHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonIntroHandler::OnUpdate(cLessonMan& man)
{
    man.setNextState(kLessonStateStart);
}
#endif

INCLUDE_ASM("main/lessonman", OnGainState__19cLessonStartHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonStartHandler::OnGainState(cLessonMan& man)
{
}
#endif

INCLUDE_ASM("main/lessonman", OnUpdate__19cLessonStartHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonStartHandler::OnUpdate(cLessonMan& man)
{
    if (!cAppMan::TheAppMan->Unknown730->getView(0)->Unknown10->func_00175E50()) {
        man.setNextState(kLessonStateWait);
    }
}
#endif

INCLUDE_ASM("main/lessonman", OnGainState__18cLessonWaitHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonWaitHandler::OnGainState(cLessonMan& man)
{
    man.setupWaitMenu();
    man.Unknown53C = 435.0f;
}
#endif

INCLUDE_ASM("main/lessonman", OnUpdate__18cLessonWaitHandlerR10cLessonMan);
#ifdef SKIP_ASM
// Moves through the lesson menu: the page, the trick on it, then what to do with the trick.
void cLessonWaitHandler::OnUpdate(cLessonMan& man)
{
    if (static_cast<cBackdropOverlay*>(cAppMan::TheAppMan->Unknown730->Unknown38->getLessonOverlay())->Unknown328[0]) {
        if (static_cast<cBackdropOverlay*>(
            cAppMan::TheAppMan->Unknown730->Unknown38->getLessonOverlay())->getMessageAnswer(-1) == 1) {
            cAppMan::TheAppMan->Unknown730->LessonMan->setNextState(kLessonStateBase);
        }
        return;
    }
    int pressed = man.updateMenu();
    switch (man.UnknownB0) {
    case 0:
        if (pressed & 0x100008) {
            if (man.Unknown50C > 0) {
                cAppMan::TheAppMan->Unknown730->Unknown38->getLessonOverlay()->playMoveSound();
                man.Unknown50C--;
                int first = getFirstOfPage(man.Unknown50C);
                man.UnknownB4 = 0;
                man.Unknown4E8 = first;
                man.UnknownB8 = first;
            }
        } else if (pressed & 0x80004) {
            if (man.Unknown50C < 5) {
                cAppMan::TheAppMan->Unknown730->Unknown38->getLessonOverlay()->playMoveSound();
                man.Unknown50C++;
                int first = getFirstOfPage(man.Unknown50C);
                man.UnknownB4 = 0;
                man.Unknown4E8 = first;
                man.UnknownB8 = first;
            }
        } else if (pressed & 0x800) {
            cAppMan::TheAppMan->Unknown730->Unknown38->getLessonOverlay()->playMoveSound();
            man.UnknownB0 = 1;
            man.setupWaitMenu();
        }
        break;
    case 1:
        if (pressed & 0x100008) {
            if (getFirstOfPage(man.Unknown50C) < man.Unknown4E8) {
                cAppMan::TheAppMan->Unknown730->Unknown38->getLessonOverlay()->playMoveSound();
                man.Unknown4E8--;
                if (man.UnknownB4 > 0) {
                    man.UnknownB4--;
                } else {
                    man.UnknownB8--;
                }
            }
        } else if (pressed & 0x80004) {
            if (man.Unknown4E8 < getFirstOfPage(man.Unknown50C + 1) - 1) {
                cAppMan::TheAppMan->Unknown730->Unknown38->getLessonOverlay()->playMoveSound();
                man.Unknown4E8++;
                if (man.UnknownB4 < 4) {
                    man.UnknownB4++;
                } else {
                    man.UnknownB8++;
                }
            }
        } else if (pressed & 0x800) {
            cAppMan::TheAppMan->Unknown730->Unknown38->getLessonOverlay()->playMoveSound();
            man.UnknownB0 = 2;
            man.setupWaitMenu();
        } else if (pressed & 0x20) {
            cAppMan::TheAppMan->Unknown730->Unknown38->getLessonOverlay()->playBackSound();
            man.UnknownB0 = 0;
            man.setupWaitMenu();
        }
        break;
    case 2:
        if (pressed & 0x20) {
            cAppMan::TheAppMan->Unknown730->Unknown38->getLessonOverlay()->playBackSound();
            man.UnknownB0 = 1;
            man.setupWaitMenu();
        } else if (pressed & 0x800) {
            if (man.Selected == 0) {
                char path[0x100];
                sprintf(path, D_0031DF38, riderRecord(man.Unknown510).Prefix, man.Unknown4E8 + 1);
                cAppMan::TheAppMan->Unknown730->Unknown38->getLessonOverlay()->playConfirmSound();
                man.setNextState(kLessonStatePreview);
            } else if (man.Selected == 1) {
                cAppMan::TheAppMan->Unknown730->Unknown38->getLessonOverlay()->playConfirmSound();
                man.setNextState(kLessonStatePerform);
            } else if (man.Selected == 2) {
                cAppMan::TheAppMan->Unknown730->Unknown38->getLessonOverlay()->playConfirmSound();
                man.setNextState(kLessonStatePractice);
            } else if (man.Selected == 3) {
                cAppMan::TheAppMan->Unknown730->Unknown38->getLessonOverlay()->playConfirmSound();
                static_cast<cBackdropOverlay*>(
                    cAppMan::TheAppMan->Unknown730->Unknown38->getLessonOverlay())->setMessage(
                    LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0x146), 0,
                    LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0x1D6), 0,
                    LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), 0x188));
            }
            man.Unknown60 = man.Selected;
        }
        break;
    }
}
#endif

INCLUDE_ASM("main/lessonman", OnGainState__21cLessonPreviewHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonPreviewHandler::OnGainState(cLessonMan& man)
{
    char path[256];
    cAppMan::TheAppMan->Unknown730->Unknown1C->Unknown8C[0]->Unknown870->setMap(
        man.PreviewControls.Values, man.PreviewControls.Masks, man.PreviewControls.Axes);
    man.resetRider();
    gpBXAudio->ClearAndPurge(0);
    gpBXAudio->SayLessonLine(1);
    cAppMan::TheAppMan->Unknown730->Unknown38->getLessonOverlay()->playConfirmSound();
    sprintf(path, D_0031DF38, riderRecord(man.Unknown510).Prefix, man.Unknown4E8 + 1);
    FILE_loadpackat(path, man.TrickList, 0x4D598);
    man.TrickList->Current = 0;
    cAppMan::TheAppMan->Unknown730->Unknown38->hideOverlay(10, -1);
    cAppMan::TheAppMan->Unknown730->Unknown38->showOverlay(14, -1);
    cAppMan::TheAppMan->Unknown730->Unknown1C->setAIState(AIS_Countdown);
}
#endif

INCLUDE_ASM("main/lessonman", OnUpdate__21cLessonPreviewHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonPreviewHandler::OnUpdate(cLessonMan& man)
{
    if (man.TrickList->Current >= man.TrickList->Total) {
        man.Unknown54 = 1;
    }
    if (man.Unknown54) {
        man.setNextState(kLessonStatePreviewEnd);
    }
}
#endif

INCLUDE_ASM("main/lessonman", OnLoseState__21cLessonPreviewHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonPreviewHandler::OnLoseState(cLessonMan& man)
{
    cAppMan::TheAppMan->Unknown730->Unknown1C->Unknown8C[0]->Unknown870->setMap(
        man.Controls.Values, man.Controls.Masks, man.Controls.Axes);
}
#endif

INCLUDE_ASM("main/lessonman", OnGainState__24cLessonPreviewEndHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonPreviewEndHandler::OnGainState(cLessonMan& man)
{
    cAppMan::TheAppMan->Unknown730->Unknown38->showOverlay(10, -1);
    cAppMan::TheAppMan->Unknown730->Unknown38->hideOverlay(14, -1);
    cAppMan::TheAppMan->Unknown730->Unknown1C->endLesson();
    cPlayer* player = cAppMan::TheAppMan->Unknown730->Unknown1C->Unknown8C[0];
    player->Unknown870->Pad->Unknown2C = 0;
    player->doFinishEvent();
    man.setupPreviewEndMenu();
    man.Unknown53C = 240.0f;
}
#endif

INCLUDE_ASM("main/lessonman", OnUpdate__24cLessonPreviewEndHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonPreviewEndHandler::OnUpdate(cLessonMan& man)
{
    if (man.updateMenu() & 0x800) {
        if (man.Selected == 0) {
            cAppMan::TheAppMan->Unknown730->Unknown38->getLessonOverlay()->playConfirmSound();
            man.clearWorld();
            man.UnknownB0 = 1;
            cAppMan::TheAppMan->Unknown730->Unknown1C->setAIState(AIS_RestartLesson);
        } else if (man.Selected == 1) {
            cAppMan::TheAppMan->Unknown730->Unknown38->getLessonOverlay()->playConfirmSound();
            man.clearWorld();
            man.TrickList->Current = 0;
            cAppMan::TheAppMan->Unknown730->Unknown38->hideOverlay(10, -1);
            cAppMan::TheAppMan->Unknown730->Unknown38->showOverlay(14, -1);
            cAppMan::TheAppMan->Unknown730->Unknown1C->setAIState(AIS_Countdown);
            cAppMan::TheAppMan->Unknown730->LessonMan->setNextState(kLessonStatePerform);
        } else if (man.Selected == 2) {
            cAppMan::TheAppMan->Unknown730->Unknown38->getLessonOverlay()->playConfirmSound();
            man.restart();
        } else if (man.Selected == 3) {
            cAppMan::TheAppMan->Unknown730->Unknown38->getLessonOverlay()->playConfirmSound();
            cAppMan::TheAppMan->Unknown730->LessonMan->setNextState(kLessonStateBase);
        }
    }
}
#endif

INCLUDE_ASM("main/lessonman", OnGainState__21cLessonPerformHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonPerformHandler::OnGainState(cLessonMan& man)
{
    char path[256];
    man.resetRider();
    cAppMan::TheAppMan->Unknown730->Unknown38->getLessonOverlay()->playConfirmSound();
    gpBXAudio->ClearAndPurge(0);
    gpBXAudio->SayLessonLine(2);
    sprintf(path, D_0031DF38, riderRecord(man.Unknown510).Prefix, man.Unknown4E8 + 1);
    FILE_loadpackat(path, man.TrickList, 0x4D598);
    man.TrickList->Current = 0;
    cAppMan::TheAppMan->Unknown730->Unknown38->hideOverlay(10, -1);
    cAppMan::TheAppMan->Unknown730->Unknown38->showOverlay(14, -1);
    cAppMan::TheAppMan->Unknown730->Unknown1C->setAIState(AIS_Countdown);
    cReplay* replay = cAppMan::TheAppMan->Unknown730->Unknown40;
    if (replay) {
        replay->reset();
    }
}
#endif

INCLUDE_ASM("main/lessonman", OnUpdate__21cLessonPerformHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonPerformHandler::OnUpdate(cLessonMan& man)
{
    if (man.Unknown54) {
        man.setNextState(kLessonStateEnd);
    }
}
#endif

INCLUDE_ASM("main/lessonman", OnLoseState__21cLessonPerformHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonPerformHandler::OnLoseState(cLessonMan& man)
{
    if (man.Unknown64) {
        gpBXAudio->SayLessonLine(4);
    } else {
        gpBXAudio->SayLessonLine(5);
    }
}
#endif

INCLUDE_ASM("main/lessonman", OnGainState__22cLessonPracticeHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonPracticeHandler::OnGainState(cLessonMan& man)
{
    man.resetRider();
    int choices[] = {0x241, 0x243, 0x132};
    man.UnknownAC = choices[BXrand() % 3];
    cAppMan::TheAppMan->Unknown730->getView(0)->Unknown14->Unknown5820.LastTrickName[0] = 0;
    gpBXAudio->ClearAndPurge(0);
    cAppMan::TheAppMan->Unknown730->Unknown38->hideOverlay(10, -1);
    cAppMan::TheAppMan->Unknown730->Unknown38->showOverlay(14, -1);
    cAppMan::TheAppMan->Unknown730->Unknown1C->setAIState(AIS_Countdown);
}
#endif

INCLUDE_ASM("main/lessonman", OnUpdate__22cLessonPracticeHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonPracticeHandler::OnUpdate(cLessonMan& man)
{
    if (man.Unknown54) {
        man.setNextState(kLessonStatePracticeEnd);
        return;
    }
    if (func_002FD260(cAppMan::TheAppMan->Unknown730->getView(0)->Unknown14->Unknown5820.getTrickName())) {
        man.Unknown64 = 1;
    }
}
#endif

INCLUDE_ASM("main/lessonman", OnLoseState__22cLessonPracticeHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonPracticeHandler::OnLoseState(cLessonMan& man)
{
}
#endif

INCLUDE_ASM("main/lessonman", OnGainState__25cLessonPracticeEndHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonPracticeEndHandler::OnGainState(cLessonMan& man)
{
    cAppMan::TheAppMan->Unknown730->Unknown38->showOverlay(10, -1);
    cAppMan::TheAppMan->Unknown730->Unknown38->hideOverlay(14, -1);
    cAppMan::TheAppMan->Unknown730->Unknown1C->endLesson();
    cPlayer* player = cAppMan::TheAppMan->Unknown730->Unknown1C->Unknown8C[0];
    player->Unknown870->Pad->Unknown2C = 0;
    player->doFinishEvent();
    man.setupPracticeEndMenu();
    man.Unknown53C = 240.0f;
    cReplay* replay = cAppMan::TheAppMan->Unknown730->Unknown40;
    if (replay) {
        replay->reset();
    }
}
#endif

INCLUDE_ASM("main/lessonman", OnUpdate__25cLessonPracticeEndHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonPracticeEndHandler::OnUpdate(cLessonMan& man)
{
    if (man.updateMenu() & 0x800) {
        if (man.Selected == 0) {
            cAppMan::TheAppMan->Unknown730->Unknown38->getLessonOverlay()->playConfirmSound();
            man.clearWorld();
            man.UnknownB0 = 1;
            cAppMan::TheAppMan->Unknown730->Unknown1C->setAIState(AIS_RestartLesson);
        } else if (man.Selected == 1) {
            cAppMan::TheAppMan->Unknown730->Unknown38->getLessonOverlay()->playConfirmSound();
            man.restart();
        } else if (man.Selected == 2) {
            cAppMan::TheAppMan->Unknown730->Unknown38->getLessonOverlay()->playConfirmSound();
            cAppMan::TheAppMan->Unknown730->LessonMan->setNextState(kLessonStateBase);
        }
    }
}
#endif

INCLUDE_ASM("main/lessonman", OnGainState__17cLessonEndHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonEndHandler::OnGainState(cLessonMan& man)
{
    cAppMan::TheAppMan->Unknown730->Unknown38->showOverlay(10, -1);
    cAppMan::TheAppMan->Unknown730->Unknown38->hideOverlay(14, -1);
    cAppMan::TheAppMan->Unknown730->Unknown1C->endLesson();
    cPlayer* player = cAppMan::TheAppMan->Unknown730->Unknown1C->Unknown8C[0];
    player->Unknown870->Pad->Unknown2C = 0;
    player->doFinishEvent();
    man.setupLessonEndMenu();
    man.Unknown53C = 330.0f;
}
#endif

INCLUDE_ASM("main/lessonman", OnUpdate__17cLessonEndHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonEndHandler::OnUpdate(cLessonMan& man)
{
    if (man.updateMenu() & 0x800) {
        if (man.Selected == 0) {
            cAppMan::TheAppMan->Unknown730->Unknown38->getLessonOverlay()->playConfirmSound();
            man.clearWorld();
            man.UnknownB0 = 1;
            cAppMan::TheAppMan->Unknown730->Unknown1C->setAIState(AIS_RestartLesson);
        } else if (man.Selected == 1) {
            cAppMan::TheAppMan->Unknown730->Unknown38->getLessonOverlay()->playConfirmSound();
            man.restart();
        } else if (man.Selected == 2) {
            cAppMan::TheAppMan->Unknown730->Unknown38->getLessonOverlay()->playConfirmSound();
            cAppMan::TheAppMan->Unknown730->LessonMan->setNextState(kLessonStateBase);
        }
    }
}
#endif

INCLUDE_ASM("main/lessonman", OnGainState__18cLessonExitHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonExitHandler::OnGainState(cLessonMan& man)
{
}
#endif

INCLUDE_ASM("main/lessonman", OnUpdate__18cLessonExitHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonExitHandler::OnUpdate(cLessonMan& man)
{
    cAppMan::TheAppMan->Unknown730->Unknown54 = 1;
    cAppMan::TheAppMan->Unknown730->Unknown38->hideOverlay(10, -1);
    cAppMan::TheAppMan->Unknown730->Unknown38->hideOverlay(14, -1);
}
#endif

INCLUDE_ASM("main/lessonman", OnGainState__21cRestartLessonHandlerR3cAI);
#ifdef SKIP_ASM
void cRestartLessonHandler::OnGainState(cAI& ai)
{
    cAppMan::TheAppMan->Unknown730->LessonMan->setNextState(kLessonStateIntro);
}
#endif

INCLUDE_ASM("main/lessonman", OnUpdate__21cRestartLessonHandlerR3cAI);
#ifdef SKIP_ASM
void cRestartLessonHandler::OnUpdate(cAI& ai)
{
    cAppMan::TheAppMan->Unknown730->Unknown1C->setAIState(AIS_SelectLesson);
}
#endif

INCLUDE_ASM("main/lessonman", OnGainState__18cLoadLessonHandlerR3cAI);
#ifdef SKIP_ASM
void cLoadLessonHandler::OnGainState(cAI& ai)
{
    ai.Unknown4F8 = 1;
}
#endif

INCLUDE_ASM("main/lessonman", OnUpdate__18cLoadLessonHandlerR3cAI);
#ifdef SKIP_ASM
void cLoadLessonHandler::OnUpdate(cAI& ai)
{
    ai.updateModelLoad();
    if (!ai.Unknown4F8) {
        cAppMan::TheAppMan->Unknown730->LessonMan->resetPlayer();
        cAppMan::TheAppMan->Unknown730->LessonMan->setNextState(kLessonStateIntro);
        ai.forceAIState(AIS_PreLesson);
    }
}
#endif

INCLUDE_ASM("main/lessonman", OnGainState__17cPreLessonHandlerR3cAI);
#ifdef SKIP_ASM
void cPreLessonHandler::OnGainState(cAI& ai)
{
}
#endif

INCLUDE_ASM("main/lessonman", OnUpdate__17cPreLessonHandlerR3cAI);
#ifdef SKIP_ASM
void cPreLessonHandler::OnUpdate(cAI& ai)
{
}
#endif

INCLUDE_ASM("main/lessonman", OnGainState__17cEndLessonHandlerR3cAI);
#ifdef SKIP_ASM
void cEndLessonHandler::OnGainState(cAI& ai)
{
    cAppMan::TheAppMan->Unknown730->Unknown1C->Unknown8C[0]->Unknown870->Pad->Unknown2C = 0;
}
#endif

INCLUDE_ASM("main/lessonman", OnUpdate__17cEndLessonHandlerR3cAI);
#ifdef SKIP_ASM
void cEndLessonHandler::OnUpdate(cAI& ai)
{
    ai.Unknown08 += 1.0f / 60.0f;
}
#endif

INCLUDE_ASM("main/lessonman", getText__10cLessonMani);
#ifdef SKIP_ASM
const unsigned short* cLessonMan::getText(int id)
{
    return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), id);
}
#endif

INCLUDE_ASM("main/lessonman", _GLOBAL_$I$__10cLessonManP13cAsyncBdrLoadi);

INCLUDE_ASM("main/lessonman", drawPictureScaled__FPvffiff);

INCLUDE_ASM("main/lessonman", setColour__14cUnknown337FE8RC5tARGB);

INCLUDE_ASM("main/lessonman", func_0014EF00__10cLessonMan);

INCLUDE_ASM("main/lessonman", func_0014EF10__10cLessonMan);

INCLUDE_ASM("main/lessonman", isPerforming__10cLessonMan);

INCLUDE_ASM("main/lessonman", isPreviewing__10cLessonMan);

INCLUDE_ASM("main/lessonman", func_0014EF38__10cLessonMan);

INCLUDE_ASM("main/lessonman", func_0014EF60__10cLessonMan);

INCLUDE_ASM("main/lessonman", func_0014EF68__10cLessonMan);

INCLUDE_RODATA("main/lessonman", D_0036E560);

INCLUDE_RODATA("main/lessonman", _vt$10cLessonMan);

INCLUDE_RODATA("main/lessonman", _vt$18cLessonExitHandler);

INCLUDE_RODATA("main/lessonman", _vt$17cLessonEndHandler);

INCLUDE_RODATA("main/lessonman", _vt$25cLessonPracticeEndHandler);

INCLUDE_RODATA("main/lessonman", _vt$22cLessonPracticeHandler);

INCLUDE_RODATA("main/lessonman", _vt$21cLessonPerformHandler);

INCLUDE_RODATA("main/lessonman", _vt$24cLessonPreviewEndHandler);

INCLUDE_RODATA("main/lessonman", _vt$21cLessonPreviewHandler);

INCLUDE_RODATA("main/lessonman", _vt$18cLessonWaitHandler);

INCLUDE_RODATA("main/lessonman", _vt$19cLessonStartHandler);

INCLUDE_RODATA("main/lessonman", _vt$19cLessonIntroHandler);

INCLUDE_RODATA("main/lessonman", _vt$18cLessonInitHandler);

INCLUDE_RODATA("main/lessonman", _vt$17cEndLessonHandler);

INCLUDE_RODATA("main/lessonman", _vt$21cRestartLessonHandler);

INCLUDE_RODATA("main/lessonman", _vt$17cPreLessonHandler);

INCLUDE_RODATA("main/lessonman", _vt$18cLoadLessonHandler);

INCLUDE_ASM("main/lessonman", __tf10cLessonMan);

INCLUDE_RODATA("main/lessonman", D_0036E818);

INCLUDE_ASM("main/lessonman", __tf18cLessonExitHandler);

INCLUDE_ASM("main/lessonman", __tf17cLessonEndHandler);

INCLUDE_ASM("main/lessonman", __tf25cLessonPracticeEndHandler);

INCLUDE_ASM("main/lessonman", __tf22cLessonPracticeHandler);

INCLUDE_ASM("main/lessonman", __tf21cLessonPerformHandler);

INCLUDE_ASM("main/lessonman", __tf24cLessonPreviewEndHandler);

INCLUDE_ASM("main/lessonman", __tf21cLessonPreviewHandler);

INCLUDE_ASM("main/lessonman", __tf18cLessonWaitHandler);

INCLUDE_ASM("main/lessonman", __tf19cLessonStartHandler);

INCLUDE_ASM("main/lessonman", __tf19cLessonIntroHandler);

INCLUDE_ASM("main/lessonman", OnUpdate__18cLessonInitHandlerR10cLessonMan);

INCLUDE_ASM("main/lessonman", __tf18cLessonInitHandler);

INCLUDE_ASM("main/lessonman", OnLoseState__19cLessonStateHandlerR10cLessonMan);

INCLUDE_ASM("main/lessonman", __tf19cLessonStateHandler);

INCLUDE_ASM("main/lessonman", _$_14cUnknown195FF0);

INCLUDE_ASM("main/lessonman", __tf17cEndLessonHandler);

INCLUDE_ASM("main/lessonman", OnLoseState__21cRestartLessonHandlerR3cAI);

INCLUDE_ASM("main/lessonman", __tf21cRestartLessonHandler);

INCLUDE_ASM("main/lessonman", OnLoseState__17cPreLessonHandlerR3cAI);

INCLUDE_ASM("main/lessonman", __tf17cPreLessonHandler);

INCLUDE_ASM("main/lessonman", OnLoseState__18cLoadLessonHandlerR3cAI);

INCLUDE_ASM("main/lessonman", __tf18cLoadLessonHandler);

// The unit's .data, at the end of the file (doc/data_sections.md).
char D_0031DF38[] = "|data\\tutorial\\%s%02d.inp";
char D_0031DF58[] = "data/tutorial/%s.big";
char D_0031DF70[] = "data/textures/tb_%s%d%s";
tUnknown31DF88 kPadPictures[14] = {
    { 29.0f, 9.0f, 127, 512 },
    { 192.0f, 9.0f, 129, 1024 },
    { 34.0f, 0.0f, 128, 4096 },
    { 185.0f, 0.0f, 130, 8192 },
    { 22.0f, 66.0f, 119, 8 },
    { 51.0f, 66.0f, 120, 4 },
    { 38.0f, 76.0f, 122, 2 },
    { 36.0f, 50.0f, 121, 1 },
    { 177.0f, 65.0f, 134, 16 },
    { 198.0f, 46.0f, 132, 32 },
    { 216.0f, 64.0f, 131, 64 },
    { 194.0f, 82.0f, 133, 2048 },
    { 94.0f, 62.0f, 123, 256 },
    { 142.0f, 62.0f, 124, 128 },
};
float gLessonTextScale = 1.0f;
float gLessonTextScaleStep = 0.004f;

INCLUDE_ASM("main/lessonman", func_0014F508__Fv);

INCLUDE_ASM("main/lessonman", func_0014F510);

INCLUDE_ASM("main/lessonman", _$_19cInputParserUnknown);

INCLUDE_ASM("main/lessonman", func_0014F570);

INCLUDE_ASM("main/lessonman", __tf15cLessonManState);

INCLUDE_ASM("main/lessonman", func_0014F5F0__14cUnknown337FE8ffff);
