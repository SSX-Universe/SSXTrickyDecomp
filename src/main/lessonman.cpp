// Descriptive file name (the real one isn't known).
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "lessonman.h"
#include "gamedelete.h"
#endif
#include "bx/appman.h"
#include "input/input.h"
#include "ai/aimanager.h"
#include "ai/boardercache.h"
#include "ai/boarderhandler.h"
#include "main/memcard.h"
#include "ui/textblock.h"
#include "main/lessonman.h"
#include "render/2drender.h"
#include "camera/camera.h"
#include "sound/bxaudio.h"
#include "ui/resultsoverlay.h"
#include "ai/aistatehandler.h"
#include "main/riderstats.h"
#include "ui/overlayrecord.h"
#include "ai/aiworld.h"
#include "render/font.h"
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
#include "main/textids.h"
#include "render/graphicsman.h"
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

// Descriptive name: the path of a lesson's recorded input.
extern char kLessonInputFormat[];
// Descriptive name: the path of a rider's lesson archive.
extern char kLessonArchiveFormat[];
// Descriptive name: the path of a page of a rider's trick book.
extern char kTrickBookTextureFormat[];
// The inputs of the tricks: three tables for each value of a roster entry's TrickSet, with rows of four values.
// Descriptive name: The scale of the chosen text of the trick menu, which goes up and down.
extern float gLessonTextScale;
// Descriptive name: How much the scale of the chosen text changes each frame.
extern float gLessonTextScaleStep;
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
    TrickInfo.Font = cAppMan::TheAppMan->MenuFont;
    Unknown4E8 = 0;
    Unknown50C = 0;
    UnknownB0 = 0;
    UnknownB4 = 0;
    UnknownB8 = 0;
    TrickList = new ("LessonBuffer", 0) cLessonTrickList;
    TrickList->Current = 0;
    TrickList->Total = 0;
    cPlayer* player = cAppMan::TheAppMan->Game->AI->Players[0];
    Unknown510 = player->Entry->Rider;
    const tRiderRecord* rider = &gRiderRecords[Unknown510];
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    int texture = 0;
    char path[0x100];
    for (int page = 0; page < 6; page++) {
        sprintf(path, kTrickBookTextureFormat, rider->Prefix, page, ".ssh");
        void* file = REAL__loadfileadr_(path, 0x10);
        for (int i = 0; i < 5; i++) {
            char name[0x10];
            sprintf(name, "%02d", i + 1);
            Unknown470[texture++] = graphics->AddTexture(
                reinterpret_cast<const SHAPE*>(SHAPE_pointer(file, i)), name, GM_TEXTYPE_DYNAMIC);
        }
        REAL__MEM_free(file);
    }
    sprintf(path, kLessonArchiveFormat, rider->Prefix);
    UnknownA8 = 0;
    UnknownA8 = new ("inputbig", 0) cUnknown23BB70;
    UnknownA8->open(path, 0);
    cInput* input = player->Input;
    input->getMap(Controls.Buttons, Controls.Masks, Controls.Axes);
    int buttons[16] = {
        0x1000, 0x400, 0x2000, 0x200, 0x2400, 0x1200, 0x2200, 0x3000,
        0x600, 0x1400, 0x2600, 0x3400, 0x1600, 0x3200, 0x3600, 0
    };
    cPadConfigParser parser;
    if (parser.loadFile(0)) {
        int (*row)[4] = kTrickInputs[player->Entry->TrickSet][player->Entry->BoardKind];
        for (int i = 0; buttons[i] != 0; i++) {
            input->setButtons(row[i][0], parser.getBoolGrabButtons(i), parser.getBoolGrabOthers(i));
        }
        input->setButtons(kIS_Antic, parser.getBoolButtons(0), parser.getBoolOthers(0));
        input->setButtons(kIS_AnticAbort, parser.getBoolButtons(1), parser.getBoolOthers(1));
        input->setButtons(kIS_Boost, parser.getBoolButtons(2), parser.getBoolOthers(2));
        input->setButtons(kIS_CameraToggle, parser.getBoolButtons(3), parser.getBoolOthers(3));
        input->setButtons(kIS_CameraReverse, parser.getBoolButtons(4), parser.getBoolOthers(4));
        input->setButtons(kIS_Tweak, parser.getBoolButtons(5), parser.getBoolOthers(5));
        input->setButtons(kIS_LateSpinMode, parser.getBoolButtons(6), parser.getBoolOthers(6));
        input->setButtons(kIS_RailSpinMode, parser.getBoolButtons(7), parser.getBoolOthers(7));
        input->setButtons(kIS_PrewindTurnMode, parser.getBoolButtons(8), parser.getBoolOthers(8));
        input->setButtons(kIS_RandomGrab, parser.getBoolButtons(9), parser.getBoolOthers(9));
        input->setButtons(kIS_Reset, parser.getBoolButtons(10), parser.getBoolOthers(10));
        input->setButtons(kIS_ShoveLeft, parser.getBoolButtons(11), parser.getBoolOthers(11));
        input->setButtons(kIS_ShoveRight, parser.getBoolButtons(12), parser.getBoolOthers(12));
        input->setButtons(kIS_LessonWait, parser.getBoolButtons(13), parser.getBoolOthers(13));
        input->setAxis(kISAxis_Brake, parser.getAnalogInputs(0), parser.getAnalogInverted(0));
        input->setAxis(kISAxis_Crouch, parser.getAnalogInputs(1), parser.getAnalogInverted(1));
        input->setAxis(kISAxis_Spin, parser.getAnalogInputs(2), parser.getAnalogInverted(2));
        input->setAxis(kISAxis_Flip, parser.getAnalogInputs(3), parser.getAnalogInverted(3));
        input->setAxis(kISAxis_Turn, parser.getAnalogInputs(4), parser.getAnalogInverted(4));
        input->setAxis(kISAxis_ShoveSide, parser.getAnalogInputs(5), parser.getAnalogInverted(5));
        input->setAxis(kISAxis_ShoveFwd, parser.getAnalogInputs(6), parser.getAnalogInverted(6));
        input->setAxis(kISAxis_RailSpin, parser.getAnalogInputs(7), parser.getAnalogInverted(7));
        input->setAxis(kISAxis_LateSpin, parser.getAnalogInputs(8), parser.getAnalogInverted(8));
        input->setAxis(kISAxis_LateFlip, parser.getAnalogInputs(9), parser.getAnalogInverted(9));
        input->setAxis(kISAxis_AirTurn, parser.getAnalogInputs(10), parser.getAnalogInverted(10));
        input->setAxis(kISAxis_AirTilt, parser.getAnalogInputs(11), parser.getAnalogInverted(11));
        input->setAxis(kISAxis_PrewindTurn, parser.getAnalogInputs(12), parser.getAnalogInverted(12));
        input->setAxis(kISAxis_PrewindSpin, parser.getAnalogInputs(13), parser.getAnalogInverted(13));
        input->setAxis(kISAxis_PrewindFlip, parser.getAnalogInputs(14), parser.getAnalogInverted(14));
        input->setAxis(kISAxis_GateRock, parser.getAnalogInputs(15), parser.getAnalogInverted(15));
    }
    input->getMap(PreviewControls.Buttons, PreviewControls.Masks, PreviewControls.Axes);
    input->setMap(Controls.Buttons, Controls.Masks, Controls.Axes);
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
    cAppMan::TheAppMan->Game->OverlayMan->hideOverlay(kOverlayLesson, -1);
    cAppMan::TheAppMan->Game->OverlayMan->showOverlay(kOverlayLessonController, -1);
    cAppMan::TheAppMan->Game->AI->setAIState(AIS_Countdown);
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
    cPlayer* player = cAppMan::TheAppMan->Game->AI->Players[0];
    if (Unknown50C == 5) {
        player->cBoarderState::BoostPowerBar = 1.0f;
        player->cBoarderState::UberStateSec = 20.0f;
    } else {
        player->cBoarderState::BoostPowerBar = 0.0f;
        player->cBoarderState::UberStateSec = 0.0f;
    }
}
#endif

INCLUDE_ASM("main/lessonman", showPose__10cLessonMan);
#ifdef SKIP_ASM
void cLessonMan::showPose()
{
    if (isPreviewing()) {
        cPlayer* player = cAppMan::TheAppMan->Game->AI->Players[0];
        player->Input->Pad->getState(&Pose);
        tPadDeviceState pose = TrickList->Tricks[TrickList->Current].Pose;
        player->Input->Pad->setState(&pose);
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
        cAppMan::TheAppMan->Game->AI->Players[0]->Input->Pad->setState(&Pose);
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
        cAppMan::TheAppMan->Game->AI->Players[0]->Input->Pad->setState(&Pose);
    }
}
#endif

INCLUDE_ASM("main/lessonman", update__10cLessonMan);
#ifdef SKIP_ASM
void cLessonMan::update()
{
    if (reinterpret_cast<cPauseMenuOverlay*>(cAppMan::TheAppMan->Game->OverlayMan->getPauseMenuOverlay())->Flags) {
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
        cAppMan::TheAppMan->Game->OverlayMan->hideOverlay(kOverlayLesson, -1);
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
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    int saved = graphics->GetDrawLayer();
    graphics->PushViewport();
    graphics->SetViewportOrthographic(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1000.0f);
    graphics->IdentityView();
    graphics->SetBlendMode(0);
    gShapeRenderer.Depth = 0.15f;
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
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    graphics->SetDrawLayer(8);
    gShapeRenderer.Colour.A = 1.0f;
    gShapeRenderer.Colour.R = 1.0f;
    gShapeRenderer.Colour.G = 1.0f;
    gShapeRenderer.Colour.B = 1.0f;
    drawPictureScaled(getPicture(cAppMan::TheAppMan->Pictures, 0x60), UnknownA0, UnknownA4, 0, 1.0f, 1.0f);
    if (TrickList->Current <= 120) {
        return;
    }
    cPlayer* player = cAppMan::TheAppMan->Game->AI->Players[0];
    graphics->SetDrawLayer(9);
    gShapeRenderer.Colour.A = 1.0f;
    gShapeRenderer.Colour.R = 1.0f;
    gShapeRenderer.Colour.G = 1.0f;
    gShapeRenderer.Colour.B = 1.0f;
    tLessonTrick trick = TrickList->Tricks[TrickList->Current - 1];
    int buttons = 0;
    int i;
    for (i = 0; i < 14; i++) {
        if ((trick.Unknown04 >> i) & 1) {
            buttons |= player->Input->Buttons[kIS_Antic + i];
        }
    }
    for (i = 0; i < 26; i++) {
        if ((trick.Unknown08 >> i) & 1) {
            int mask = player->Input->Buttons[i];
            if (mask != -1) {
                buttons |= mask;
            }
        }
    }
    buttons |= trick.Pose.Buttons & 0xF;
    int directions = buttons & player->Input->Buttons[kIS_Tweak];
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
            drawPictureScaled(getPicture(cAppMan::TheAppMan->Pictures, kPadPictures[i].Picture), x, y, 0, 1.0f, 1.0f);
        }
    }
}
#endif

INCLUDE_ASM("main/lessonman", drawOverlay__10cLessonManP14cScreenOverlay);
#ifdef SKIP_ASM
// Draws the lesson's part of an overlay.
void cLessonMan::drawOverlay(cScreenOverlay* overlay)
{
    if (reinterpret_cast<cPauseMenuOverlay*>(cAppMan::TheAppMan->Game->OverlayMan->getPauseMenuOverlay())->Flags) {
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
    if (static_cast<cBackdropOverlay*>(cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay())->hasMessage()) {
        cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
        graphics->SetDrawLayer(8);
        graphics->SetBlendMode(3);
        graphics->SetTexture(-1, 0);
        gShapeRenderer.Colour.A = 0.8f;
        gShapeRenderer.Colour.R = 0.1f;
        gShapeRenderer.Colour.G = 0.1f;
        gShapeRenderer.Colour.B = 0.1f;
        gShapeRenderer.drawRect(0.0f, 0.0f, 640.0f, 480.0f);
        graphics->SetDrawLayer(9);
        static_cast<cBackdropOverlay*>(cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay())
            ->drawPromptMessage();
    }
}
#endif

INCLUDE_ASM("main/lessonman", markTrickDone__10cLessonMan);
#ifdef SKIP_ASM
void cLessonMan::markTrickDone()
{
    Unknown64 = 1;
}
#endif

void cLessonMan::onWrongTrick()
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
    cGameData& data = gGameData; // retail takes its address here, before the first call
    static_cast<cBackdropOverlay*>(overlay)->drawBackdrop(man->Unknown53C, 4);
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    graphics->SetDrawLayer(6);
    unsigned short title[0x38];
    formatText(title,
        LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kTT_screentitle),
        riderRecord(man->Unknown510).Unknown04);
    gShapeRenderer.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    overlay->TitleFont->textCentred(1.04f, 320.0f, 65.0f, title);
    tRiderSetup* slot = reinterpret_cast<tRiderSetup*>(data.func_00163F18(data.getSlotId(0)));
    if (slot->countCompletePages() >= man->Unknown50C) {
        gShapeRenderer.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
    } else {
        gShapeRenderer.setColour(tARGB(1.0f, 0.5f, 0.5f, 0.5f));
    }
    unsigned short page[0x10];
    formatText(page,
        LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kTT_chapternum), man->Unknown50C + 1);
    float pageWidth = overlay->TitleFont->textExtent(page, 0, 1.12f);
    overlay->TitleFont->textShadowed(1.12f, 212.0f, 110.0f, page);
    gShapeRenderer.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
    unsigned short number[0x20];
    formatText(number,
        LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kTT_whichtrick), man->Unknown4E8 + 1);
    overlay->TitleFont->textCentred(0.61f, 318.0f, 155.0f, number);
    unsigned short progress[0x20]; // made but not drawn
    formatText(progress,
        LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kTT_numtricks),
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
            gShapeRenderer.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        } else {
            gShapeRenderer.setColour(tARGB(1.0f, 0.5f, 0.5f, 0.5f));
        }
        graphics->SetDrawLayer(6);
        graphics->SetTexture(man->Unknown470[man->UnknownB8 + i], 0);
        if (i == man->UnknownB4) {
            gShapeRenderer.drawRect(centres[i] * 640.0f - widths[i] * 0.5f, y, widths[i], heights[i]);
        } else {
            gShapeRenderer.drawRect(centres[i] * 640.0f - widths[i] * 0.5f, 215.0f, widths[i], heights[i]);
        }
    }
    graphics->SetTexture(-1, 0);
    float thickness = 4.0f;
    gShapeRenderer.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
    float left = centres[man->UnknownB4] * 640.0f - widths[man->UnknownB4] * 0.5f;
    float right = centres[man->UnknownB4] * 640.0f + widths[man->UnknownB4] * 0.5f;
    float bottom = y + heights[man->UnknownB4];
    float half = thickness * 0.5f;
    if (man->UnknownB0) {
        gShapeRenderer.drawRect(left - half, y - half, widths[man->UnknownB4] + thickness, thickness);
        gShapeRenderer.drawRect(left - half, y - half, thickness, heights[man->UnknownB4] + thickness);
        gShapeRenderer.drawRect(right - half, y - half, thickness, heights[man->UnknownB4] + thickness);
        gShapeRenderer.drawRect(left - half, bottom - half, widths[man->UnknownB4] + thickness, thickness);
    }
    gShapeRenderer.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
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
    gShapeRenderer.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    if (static_cast<unsigned int>(func_002FD260(name)) < 53) {
        overlay->MenuFont->textCentred(0.9f, 314.0f, 187.0f, name);
    } else {
        overlay->MenuFont->textCentred(0.765f, 314.0f, 189.0f, name);
    }
    gShapeRenderer.setColour(tARGB(1.0f, 0.9804f, 0.7843f, 0.1686f));
    if (slot->isDone(man->Unknown4E8)) {
        overlay->MenuFont->textCentred(0.8f, 320.0f, 345.0f,
            LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kTT_completedtrick));
    }
    gShapeRenderer.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    man->drawTrick(320.0f, 307.19998f);
    if (man->UnknownB0 == 2) {
        man->drawMenu(1);
    } else {
        man->drawMenu(0);
    }
    if (man->UnknownB0) {
        float y = (man->Unknown53C + 480.0f) * 0.5f - 40.0f - 23.0f;
        gShapeRenderer.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        overlay->drawPicture(0x73, 40.0f, y, 0, 1.0f, 1.0f);
        gShapeRenderer.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
        overlay->MenuFont->textShadowed(0.73f, 64.0f, y + 4.0f,
            LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kPauseBack));
    }
    gShapeRenderer.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    if (man->UnknownB0 == 0) {
        overlay->MenuFont->textCentred(0.73f, 320.0f, 399.0f,
            LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kFEHelp_SelectChapter));
    } else if (man->UnknownB0 == 1) {
        overlay->MenuFont->textCentred(0.73f, 320.0f, 399.0f,
            LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kFEHelp_SelectTrick));
    }
}
#endif

INCLUDE_ASM("main/lessonman", drawTrick__10cLessonManff);
#ifdef SKIP_ASM
void cLessonMan::drawTrick(float arg0, float arg1)
{
    cPlayer* player = cAppMan::TheAppMan->Game->AI->Players[0];
    TrickInfo.setTrick(player->Input, Unknown510, Unknown4E8);
    TrickInfo.draw(player->Input, arg0, arg1);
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
    formatText(title, LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kTT_whichtrick),
        man->Unknown4E8 + 1);
    gShapeRenderer.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
    overlay->TitleFont->textCentred(1.0f, 320.0f, 155.0f, title);
    gShapeRenderer.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
    drawWrappedText(name, 320.0f, 200.0f, 480.0f, 0.85f, tARGB(1.0f, 1.0f, 1.0f, 1.0f), 1);
    man->drawMenu(1);
}
#endif

INCLUDE_ASM("main/lessonman", drawPracticeEnd__FP10cLessonManP14cScreenOverlay);
#ifdef SKIP_ASM
void drawPracticeEnd(cLessonMan* man, cScreenOverlay* overlay)
{
    static_cast<cBackdropOverlay*>(overlay)->drawBackdrop(man->Unknown53C, 4);
    cRiderMetrix* score = &cAppMan::TheAppMan->Game->getView(0)->Boarder->RiderMetrix;
    char name[0x100];
    libc__strcpy_newlib_(name, score->getTrickName());
    gShapeRenderer.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
    overlay->TitleFont->textCentred(0.8f, 320.0f, 165.0f,
                                      LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable),
                                      kTT_yourtrick));
    if (libc__strcmp(name, "")) {
        drawWrappedText(score->getTrickName(), 320.0f, 215.0f, 480.0f, 0.85f, tARGB(1.0f, 1.0f, 1.0f, 1.0f), 1);
    } else {
        gShapeRenderer.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        const unsigned short* text =
            LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), man->UnknownAC);
        overlay->MenuFont->textCentred(0.9f, 320.0f, 215.0f, text);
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
    cTextBlock text;
    text.setFont(overlay->MenuFont);
    text.init();
    text.TextColour = tARGB(1.0f, 1.0f, 1.0f, 1.0f);
    text.setScale(0.82f, 0.82f);
    text.Centred = 1;
    text.RightAligned = 0;
    text.setRect(130.0f, 235.0f, 360.0f, 150.0f);
    text.setLineHeight(text.LineHeight + 3.0f);
    char name[0x100];
    gGenTrickName(name, &getTrickDef(man->Unknown510, man->Unknown4E8)->Name);
    if (man->Unknown64) {
        text.addText(LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kTT_perform_succeed));
    } else {
        text.addText(LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kTT_perform_fail));
    }
    unsigned short title[0x10];
    formatText(title, LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kTT_whichtrick),
        man->Unknown4E8 + 1);
    gShapeRenderer.setColour(tARGB(1.0f, 0.953f, 0.729f, 0.106f));
    overlay->TitleFont->textCentred(1.0f, 320.0f, 135.0f, title);
    gShapeRenderer.setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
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
    if (static_cast<cBackdropOverlay*>(cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay())->MessageLines[0]) {
        return;
    }
    cAppMan::TheAppMan->GraphicsMan->SetDrawLayer(0x10);
    float y = (Unknown53C + 480.0f) * 0.5f - 40.0f;
    static_cast<cBackdropOverlay*>(cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay())->drawMenu(
        600.0f, y, 3, 0, 0.73f, Choices, NumChoices, Selected, 0x74, 1, arg, Unknown84);
}
#endif

INCLUDE_ASM("main/lessonman", updateMenu__10cLessonMan);
#ifdef SKIP_ASM
int cLessonMan::updateMenu()
{
    int state = UnknownB0;
    cPadDevice* pad = cAppMan::TheAppMan->Game->AI->Players[0]->Input->Pad;
    int pressed = pad->Buttons & ~pad->LastButtons;
    pad->LastButtons |= pad->Buttons & pressed;
    if (state == 2) {
        if (pressed & PAD_UP) {
            if (Selected > 0) {
                cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay()->playMoveSound();
                Selected--;
            }
        } else if (pressed & PAD_DOWN) {
            if (Selected < NumChoices - 1) {
                cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay()->playMoveSound();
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
    cAppMan::TheAppMan->Game->OverlayMan->hideOverlay(kOverlayBlackFade, 0);
    cAppMan::TheAppMan->Game->getView(0)->Camera->reset();
    resetHandlerEffects(cAppMan::TheAppMan->Game->AI->Players[0]->Unknown5AE0);
    resetWorld(cAppMan::TheAppMan->Game->AIWorld);
    cAppMan::TheAppMan->Game->LessonMan->resetPlayer();
    cAppMan::TheAppMan->Game->getView(0)->Camera->restartView();
    startBlack();
}
#endif

INCLUDE_ASM("main/lessonman", resetPlayer__10cLessonMan);
#ifdef SKIP_ASM
void cLessonMan::resetPlayer()
{
    cPlayer* player = cAppMan::TheAppMan->Game->AI->Players[0];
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

INCLUDE_ASM("main/lessonman", onFinishLine__10cLessonMan);
#ifdef SKIP_ASM
void cLessonMan::onFinishLine()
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
    Choices[0] = getText(kTT_optionnewtrick);
    Choices[1] = getText(kOvPerformTrick);
    Choices[2] = getText(kOvOptionRestart);
    Choices[3] = getText(kOvOptionQuitToMain);
}
#endif

INCLUDE_ASM("main/lessonman", setupPracticeEndMenu__10cLessonMan);
#ifdef SKIP_ASM
void cLessonMan::setupPracticeEndMenu()
{
    Selected = 0;
    NumChoices = 3;
    MEM_fill(Choices, 0, sizeof(Choices));
    Choices[0] = getText(kTT_optionnewtrick);
    Choices[1] = getText(kOvOptionRestart);
    Choices[2] = getText(kOvOptionQuitToMain);
}
#endif

INCLUDE_ASM("main/lessonman", setupLessonEndMenu__10cLessonMan);
#ifdef SKIP_ASM
void cLessonMan::setupLessonEndMenu()
{
    Selected = 0;
    NumChoices = 3;
    MEM_fill(Choices, 0, sizeof(Choices));
    Choices[0] = getText(kTT_optionnewtrick);
    Choices[1] = getText(kOvOptionRestart);
    Choices[2] = getText(kOvOptionQuitToMain);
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
        Choices[0] = LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kTT_optionselect);
        break;
    case 1:
        Selected = 0;
        NumChoices = 1;
        Choices[0] = LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kTT_optionselect);
        break;
    case 2:
        Selected = Unknown60;
        NumChoices = 4;
        MEM_fill(Choices, 0, sizeof(Choices));
        Choices[0] = getText(kOvPreviewTrick);
        Choices[1] = getText(kOvPerformTrick);
        Choices[2] = getText(kOvPracticeTrick);
        Choices[3] = getText(kOvOptionQuitToMain);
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
    cAppMan::TheAppMan->Game->getView(0)->Camera->startScript("RaceInBlocks2", 0);
    cAppMan::TheAppMan->Game->OverlayMan->showOverlay(kOverlayLesson, -1);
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
    if (!cAppMan::TheAppMan->Game->getView(0)->Camera->isScriptPlaying()) {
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
    if (static_cast<cBackdropOverlay*>(cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay())->MessageLines[0]) {
        if (static_cast<cBackdropOverlay*>(
            cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay())->getMessageAnswer(-1) == 1) {
            cAppMan::TheAppMan->Game->LessonMan->setNextState(kLessonStateBase);
        }
        return;
    }
    int pressed = man.updateMenu();
    switch (man.UnknownB0) {
    case 0:
        if (pressed & PAD_LEFT) {
            if (man.Unknown50C > 0) {
                cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay()->playMoveSound();
                man.Unknown50C--;
                int first = getFirstOfPage(man.Unknown50C);
                man.UnknownB4 = 0;
                man.Unknown4E8 = first;
                man.UnknownB8 = first;
            }
        } else if (pressed & PAD_RIGHT) {
            if (man.Unknown50C < 5) {
                cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay()->playMoveSound();
                man.Unknown50C++;
                int first = getFirstOfPage(man.Unknown50C);
                man.UnknownB4 = 0;
                man.Unknown4E8 = first;
                man.UnknownB8 = first;
            }
        } else if (pressed & PAD_X) {
            cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay()->playMoveSound();
            man.UnknownB0 = 1;
            man.setupWaitMenu();
        }
        break;
    case 1:
        if (pressed & PAD_LEFT) {
            if (getFirstOfPage(man.Unknown50C) < man.Unknown4E8) {
                cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay()->playMoveSound();
                man.Unknown4E8--;
                if (man.UnknownB4 > 0) {
                    man.UnknownB4--;
                } else {
                    man.UnknownB8--;
                }
            }
        } else if (pressed & PAD_RIGHT) {
            if (man.Unknown4E8 < getFirstOfPage(man.Unknown50C + 1) - 1) {
                cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay()->playMoveSound();
                man.Unknown4E8++;
                if (man.UnknownB4 < 4) {
                    man.UnknownB4++;
                } else {
                    man.UnknownB8++;
                }
            }
        } else if (pressed & PAD_X) {
            cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay()->playMoveSound();
            man.UnknownB0 = 2;
            man.setupWaitMenu();
        } else if (pressed & PAD_TRIANGLE) {
            cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay()->playBackSound();
            man.UnknownB0 = 0;
            man.setupWaitMenu();
        }
        break;
    case 2:
        if (pressed & PAD_TRIANGLE) {
            cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay()->playBackSound();
            man.UnknownB0 = 1;
            man.setupWaitMenu();
        } else if (pressed & PAD_X) {
            if (man.Selected == 0) {
                char path[0x100];
                sprintf(path, kLessonInputFormat, riderRecord(man.Unknown510).Prefix, man.Unknown4E8 + 1);
                cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay()->playConfirmSound();
                man.setNextState(kLessonStatePreview);
            } else if (man.Selected == 1) {
                cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay()->playConfirmSound();
                man.setNextState(kLessonStatePerform);
            } else if (man.Selected == 2) {
                cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay()->playConfirmSound();
                man.setNextState(kLessonStatePractice);
            } else if (man.Selected == 3) {
                cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay()->playConfirmSound();
                static_cast<cBackdropOverlay*>(
                    cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay())->setMessage(
                    LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kOVAreYouSure), 0,
                    LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kOVYes), 0,
                    LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kOVNo));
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
    cAppMan::TheAppMan->Game->AI->Players[0]->Input->setMap(
        man.PreviewControls.Buttons, man.PreviewControls.Masks, man.PreviewControls.Axes);
    man.resetRider();
    gpBXAudio->ClearAndPurge(0);
    gpBXAudio->SayLessonLine(1);
    cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay()->playConfirmSound();
    sprintf(path, kLessonInputFormat, riderRecord(man.Unknown510).Prefix, man.Unknown4E8 + 1);
    FILE_loadpackat(path, man.TrickList, 0x4D598);
    man.TrickList->Current = 0;
    cAppMan::TheAppMan->Game->OverlayMan->hideOverlay(kOverlayLesson, -1);
    cAppMan::TheAppMan->Game->OverlayMan->showOverlay(kOverlayLessonController, -1);
    cAppMan::TheAppMan->Game->AI->setAIState(AIS_Countdown);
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
    cAppMan::TheAppMan->Game->AI->Players[0]->Input->setMap(
        man.Controls.Buttons, man.Controls.Masks, man.Controls.Axes);
}
#endif

INCLUDE_ASM("main/lessonman", OnGainState__24cLessonPreviewEndHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonPreviewEndHandler::OnGainState(cLessonMan& man)
{
    cAppMan::TheAppMan->Game->OverlayMan->showOverlay(kOverlayLesson, -1);
    cAppMan::TheAppMan->Game->OverlayMan->hideOverlay(kOverlayLessonController, -1);
    cAppMan::TheAppMan->Game->AI->endLesson();
    cPlayer* player = cAppMan::TheAppMan->Game->AI->Players[0];
    player->Input->Pad->Key = 0;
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
            cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay()->playConfirmSound();
            man.clearWorld();
            man.UnknownB0 = 1;
            cAppMan::TheAppMan->Game->AI->setAIState(AIS_RestartLesson);
        } else if (man.Selected == 1) {
            cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay()->playConfirmSound();
            man.clearWorld();
            man.TrickList->Current = 0;
            cAppMan::TheAppMan->Game->OverlayMan->hideOverlay(kOverlayLesson, -1);
            cAppMan::TheAppMan->Game->OverlayMan->showOverlay(kOverlayLessonController, -1);
            cAppMan::TheAppMan->Game->AI->setAIState(AIS_Countdown);
            cAppMan::TheAppMan->Game->LessonMan->setNextState(kLessonStatePerform);
        } else if (man.Selected == 2) {
            cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay()->playConfirmSound();
            man.restart();
        } else if (man.Selected == 3) {
            cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay()->playConfirmSound();
            cAppMan::TheAppMan->Game->LessonMan->setNextState(kLessonStateBase);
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
    cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay()->playConfirmSound();
    gpBXAudio->ClearAndPurge(0);
    gpBXAudio->SayLessonLine(2);
    sprintf(path, kLessonInputFormat, riderRecord(man.Unknown510).Prefix, man.Unknown4E8 + 1);
    FILE_loadpackat(path, man.TrickList, 0x4D598);
    man.TrickList->Current = 0;
    cAppMan::TheAppMan->Game->OverlayMan->hideOverlay(kOverlayLesson, -1);
    cAppMan::TheAppMan->Game->OverlayMan->showOverlay(kOverlayLessonController, -1);
    cAppMan::TheAppMan->Game->AI->setAIState(AIS_Countdown);
    cReplay* replay = cAppMan::TheAppMan->Game->Replay;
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
    int choices[] = {kUntracked_difficulty, kUntracked_length, kMEDAL_none_camelcaps};
    man.UnknownAC = choices[BXrand() % 3];
    cAppMan::TheAppMan->Game->getView(0)->Boarder->RiderMetrix.LastTrickName[0] = 0;
    gpBXAudio->ClearAndPurge(0);
    cAppMan::TheAppMan->Game->OverlayMan->hideOverlay(kOverlayLesson, -1);
    cAppMan::TheAppMan->Game->OverlayMan->showOverlay(kOverlayLessonController, -1);
    cAppMan::TheAppMan->Game->AI->setAIState(AIS_Countdown);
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
    if (func_002FD260(cAppMan::TheAppMan->Game->getView(0)->Boarder->RiderMetrix.getTrickName())) {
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
    cAppMan::TheAppMan->Game->OverlayMan->showOverlay(kOverlayLesson, -1);
    cAppMan::TheAppMan->Game->OverlayMan->hideOverlay(kOverlayLessonController, -1);
    cAppMan::TheAppMan->Game->AI->endLesson();
    cPlayer* player = cAppMan::TheAppMan->Game->AI->Players[0];
    player->Input->Pad->Key = 0;
    player->doFinishEvent();
    man.setupPracticeEndMenu();
    man.Unknown53C = 240.0f;
    cReplay* replay = cAppMan::TheAppMan->Game->Replay;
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
            cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay()->playConfirmSound();
            man.clearWorld();
            man.UnknownB0 = 1;
            cAppMan::TheAppMan->Game->AI->setAIState(AIS_RestartLesson);
        } else if (man.Selected == 1) {
            cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay()->playConfirmSound();
            man.restart();
        } else if (man.Selected == 2) {
            cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay()->playConfirmSound();
            cAppMan::TheAppMan->Game->LessonMan->setNextState(kLessonStateBase);
        }
    }
}
#endif

INCLUDE_ASM("main/lessonman", OnGainState__17cLessonEndHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonEndHandler::OnGainState(cLessonMan& man)
{
    cAppMan::TheAppMan->Game->OverlayMan->showOverlay(kOverlayLesson, -1);
    cAppMan::TheAppMan->Game->OverlayMan->hideOverlay(kOverlayLessonController, -1);
    cAppMan::TheAppMan->Game->AI->endLesson();
    cPlayer* player = cAppMan::TheAppMan->Game->AI->Players[0];
    player->Input->Pad->Key = 0;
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
            cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay()->playConfirmSound();
            man.clearWorld();
            man.UnknownB0 = 1;
            cAppMan::TheAppMan->Game->AI->setAIState(AIS_RestartLesson);
        } else if (man.Selected == 1) {
            cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay()->playConfirmSound();
            man.restart();
        } else if (man.Selected == 2) {
            cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay()->playConfirmSound();
            cAppMan::TheAppMan->Game->LessonMan->setNextState(kLessonStateBase);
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
    cAppMan::TheAppMan->Game->Unknown54 = 1;
    cAppMan::TheAppMan->Game->OverlayMan->hideOverlay(kOverlayLesson, -1);
    cAppMan::TheAppMan->Game->OverlayMan->hideOverlay(kOverlayLessonController, -1);
}
#endif

INCLUDE_ASM("main/lessonman", OnGainState__21cRestartLessonHandlerR3cAI);
#ifdef SKIP_ASM
void cRestartLessonHandler::OnGainState(cAI& ai)
{
    cAppMan::TheAppMan->Game->LessonMan->setNextState(kLessonStateIntro);
}
#endif

INCLUDE_ASM("main/lessonman", OnUpdate__21cRestartLessonHandlerR3cAI);
#ifdef SKIP_ASM
void cRestartLessonHandler::OnUpdate(cAI& ai)
{
    cAppMan::TheAppMan->Game->AI->setAIState(AIS_SelectLesson);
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
        cAppMan::TheAppMan->Game->LessonMan->resetPlayer();
        cAppMan::TheAppMan->Game->LessonMan->setNextState(kLessonStateIntro);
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
    cAppMan::TheAppMan->Game->AI->Players[0]->Input->Pad->Key = 0;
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
    return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), id);
}
#endif

INCLUDE_ASM("main/lessonman", _GLOBAL_$I$__10cLessonManP13cAsyncBdrLoadi);

INCLUDE_ASM("main/lessonman", drawPictureScaled__FPvffiff);

INCLUDE_ASM("main/lessonman", setColour__9c2DRenderRC5tARGB);

INCLUDE_ASM("main/lessonman", isOnLastPage__10cLessonMan);

INCLUDE_ASM("main/lessonman", func_0014EF10__10cLessonMan);

INCLUDE_ASM("main/lessonman", isPerforming__10cLessonMan);

INCLUDE_ASM("main/lessonman", isPreviewing__10cLessonMan);

INCLUDE_ASM("main/lessonman", func_0014EF38__10cLessonMan);

INCLUDE_ASM("main/lessonman", getSelectedTrick__10cLessonMan);

INCLUDE_ASM("main/lessonman", isTrickDone__10cLessonMan);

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

INCLUDE_ASM("main/lessonman", _$_10cTextBlock);

INCLUDE_ASM("main/lessonman", __tf17cEndLessonHandler);

INCLUDE_ASM("main/lessonman", OnLoseState__21cRestartLessonHandlerR3cAI);

INCLUDE_ASM("main/lessonman", __tf21cRestartLessonHandler);

INCLUDE_ASM("main/lessonman", OnLoseState__17cPreLessonHandlerR3cAI);

INCLUDE_ASM("main/lessonman", __tf17cPreLessonHandler);

INCLUDE_ASM("main/lessonman", OnLoseState__18cLoadLessonHandlerR3cAI);

INCLUDE_ASM("main/lessonman", __tf18cLoadLessonHandler);

// The unit's .data, at the end of the file (doc/data_sections.md).
char kLessonInputFormat[] = "|data\\tutorial\\%s%02d.inp";
char kLessonArchiveFormat[] = "data/tutorial/%s.big";
char kTrickBookTextureFormat[] = "data/textures/tb_%s%d%s";
tPadPicture kPadPictures[14] = {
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

INCLUDE_ASM("main/lessonman", _$_16cPadConfigParser);

INCLUDE_ASM("main/lessonman", func_0014F570);

INCLUDE_ASM("main/lessonman", __tf15cLessonManState);

INCLUDE_ASM("main/lessonman", setColour__9c2DRenderffff);
