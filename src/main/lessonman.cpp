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
#include "render/drawlayers.h"
#include "ui/backdropoverlay.h"
#include "ui/menudrawing.h"
#include <stdio.h>

#ifdef SKIP_ASM
#include "ui/overlaycolours.h"

// Descriptive names. Nothing uses these four.
static tRGB LessonMagenta = tRGB(1.0f, 0.0f, 1.0f);
static tRGB LessonPurple = tRGB(0.5f, 0.0f, 0.5f);
static tRGB LessonBlue = tRGB(0.0f, 0.0f, 1.0f);
static tRGB LessonDarkBlue = tRGB(0.0f, 0.0f, 0.5f);

#include "ui/overlaydefaults.h"
#include "ai/ai.h"

// Descriptive names, from here to gLessonTextScaleStep: the path of a trick's recorded input,
extern char kLessonInputFormat[];
// of the archive with a rider's recordings
extern char kLessonArchiveFormat[];
// and of a page of a rider's trick book.
extern char kTrickBookTextureFormat[];
// The size of what is chosen in the trick menu, which grows and shrinks, and how much it does each frame.
extern float gLessonTextScale;
extern float gLessonTextScaleStep;

// Descriptive name: for what can't be chosen yet and tricks that aren't done.
#define LESSON_GREY tARGB(1.0f, 0.5f, 0.5f, 0.5f)

// Descriptive names: draw the overlay in the states of the same name; both are empty.
void drawIntro(cLessonMan* man, cScreenOverlay* overlay);
void drawStart(cLessonMan* man, cScreenOverlay* overlay);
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
    ControllerX = 20.0f;
    ControllerY = 20.0f;
    TrickInfo.Font = cAppMan::TheAppMan->MenuFont;
    Trick = 0;
    Page = 0;
    MenuLevel = kLessonMenu_Page;
    ChosenPicture = 0;
    FirstPicture = 0;
    Recording = new ("LessonBuffer", 0) cLessonRecording;
    Recording->Current = 0;
    Recording->Total = 0;
    cPlayer* player = cAppMan::TheAppMan->Game->AI->Players[0];
    Rider = player->Entry->Rider;
    const tRiderRecord* rider = &gRiderRecords[Rider];
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    // The pictures of the trick book, a file for each page.
    int texture = 0;
    char path[256];
    for (int page = 0; page < kNumLessonPages; page++) {
        sprintf(path, kTrickBookTextureFormat, rider->Prefix, page, ".ssh");
        void* file = REAL__loadfileadr_(path, MEMF_FROMTOP);
        for (int i = 0; i < kPicturesPerPage; i++) {
            char name[16];
            sprintf(name, "%02d", i + 1);
            TrickTextures[texture++] = graphics->AddTexture(
                reinterpret_cast<const SHAPE*>(SHAPE_pointer(file, i)), name, GM_TEXTYPE_DYNAMIC);
        }
        REAL__MEM_free(file);
    }
    sprintf(path, kLessonArchiveFormat, rider->Prefix);
    InputFile = 0; // has no effect, the next line sets it again
    InputFile = new ("inputbig", 0) cBigFile;
    InputFile->open(path, 0);
    // The player's own buttons are kept. The preview has a second set, which the button map file gives.
    cInput* input = player->Input;
    input->getMap(Controls.Buttons, Controls.Masks, Controls.Axes);
    // Every combination of the shoulder buttons, in the order of the button map's grabs.
    int buttons[16] = {
        PAD_LSHIFT2,
        PAD_RSHIFT,
        PAD_RSHIFT2,
        PAD_LSHIFT,
        PAD_RSHIFT | PAD_RSHIFT2,
        PAD_LSHIFT | PAD_LSHIFT2,
        PAD_LSHIFT | PAD_RSHIFT2,
        PAD_LSHIFT2 | PAD_RSHIFT2,
        PAD_LSHIFT | PAD_RSHIFT,
        PAD_RSHIFT | PAD_LSHIFT2,
        PAD_LSHIFT | PAD_RSHIFT | PAD_RSHIFT2,
        PAD_RSHIFT | PAD_LSHIFT2 | PAD_RSHIFT2,
        PAD_LSHIFT | PAD_RSHIFT | PAD_LSHIFT2,
        PAD_LSHIFT | PAD_LSHIFT2 | PAD_RSHIFT2,
        PAD_SHOULDERS,
        0,
    };
    cPadConfigParser parser;
    if (parser.loadFile(0)) {
        int (*row)[kNumTrickCols] = kTrickInputs[player->Entry->TrickSet][player->Entry->BoardKind];
        for (int i = 0; buttons[i] != 0; i++) {
            input->setButtons(row[i][kTrickCol_Input], parser.getBoolGrabButtons(i), parser.getBoolGrabOthers(i));
        }
        setMappedButtons(input, parser, kIS_Antic);
        setMappedButtons(input, parser, kIS_AnticAbort);
        setMappedButtons(input, parser, kIS_Boost);
        setMappedButtons(input, parser, kIS_CameraToggle);
        setMappedButtons(input, parser, kIS_CameraReverse);
        setMappedButtons(input, parser, kIS_Tweak);
        setMappedButtons(input, parser, kIS_LateSpinMode);
        setMappedButtons(input, parser, kIS_RailSpinMode);
        setMappedButtons(input, parser, kIS_PrewindTurnMode);
        setMappedButtons(input, parser, kIS_RandomGrab);
        setMappedButtons(input, parser, kIS_Reset);
        setMappedButtons(input, parser, kIS_ShoveLeft);
        setMappedButtons(input, parser, kIS_ShoveRight);
        setMappedButtons(input, parser, kIS_LessonWait);
        setMappedAxis(input, parser, kISAxis_Brake);
        setMappedAxis(input, parser, kISAxis_Crouch);
        setMappedAxis(input, parser, kISAxis_Spin);
        setMappedAxis(input, parser, kISAxis_Flip);
        setMappedAxis(input, parser, kISAxis_Turn);
        setMappedAxis(input, parser, kISAxis_ShoveSide);
        setMappedAxis(input, parser, kISAxis_ShoveFwd);
        setMappedAxis(input, parser, kISAxis_RailSpin);
        setMappedAxis(input, parser, kISAxis_LateSpin);
        setMappedAxis(input, parser, kISAxis_LateFlip);
        setMappedAxis(input, parser, kISAxis_AirTurn);
        setMappedAxis(input, parser, kISAxis_AirTilt);
        setMappedAxis(input, parser, kISAxis_PrewindTurn);
        setMappedAxis(input, parser, kISAxis_PrewindSpin);
        setMappedAxis(input, parser, kISAxis_PrewindFlip);
        setMappedAxis(input, parser, kISAxis_GateRock);
    }
    input->getMap(PreviewControls.Buttons, PreviewControls.Masks, PreviewControls.Axes);
    input->setMap(Controls.Buttons, Controls.Masks, Controls.Axes);
}
#endif

INCLUDE_ASM("main/lessonman", _$_10cLessonMan);
#ifdef SKIP_ASM
cLessonMan::~cLessonMan()
{
    if (Recording) {
        delete Recording;
    }
    if (InputFile) {
        InputFile->close();
        delete InputFile;
        InputFile = 0;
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
    Finished = 0;
    Selected = 0;
    NumChoices = 0;
    SavedChoice = 0;
    TrickDone = 0;
    MEM_fill(Choices, 0, sizeof(Choices));
    for (int i = 0; i < kMaxLessonChoices; i++) {
        ChoiceAllowed[i] = 1;
    }
    setNextState(kLessonStateInit);
}
#endif

INCLUDE_RODATA("main/lessonman", D_0036E450);

INCLUDE_ASM("main/lessonman", restart__10cLessonMan);
#ifdef SKIP_ASM
void cLessonMan::restart()
{
    clearWorld();
    Recording->Current = 0;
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
    Finished = 0;
    TrickDone = 0;
    NoTrickText = 0;
    cPlayer* player = cAppMan::TheAppMan->Game->AI->Players[0];
    if (Page == kNumLessonPages - 1) {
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
        tPadDeviceState pose = Recording->Frames[Recording->Current].Pose;
        player->Input->Pad->setState(&pose);
    }
}
#endif

INCLUDE_ASM("main/lessonman", stepTrickInput__10cLessonManP11tControlCmd);
#ifdef SKIP_ASM
void cLessonMan::stepTrickInput(tControlCmd* cmd)
{
    if (isPreviewing()) {
        if (Recording->Current < Recording->Total) {
            Recording->Current++;
        }
        cAppMan::TheAppMan->Game->AI->Players[0]->Input->Pad->setState(&Pose);
    }
    if (isPerforming()) {
        if (Recording->Current < Recording->Total) {
            Recording->Current++;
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
    if (cAppMan::TheAppMan->Game->OverlayMan->getPauseMenuOverlay()->Flags) {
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
    // A new state: the old handler ends, the new one begins.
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
    if (state == kLessonStateExit) {
        holdPicture();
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
    case kLessonStateExit:
        State = kLessonStateExit;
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
    graphics->SetBlendMode(GM_BLEND_OPAQUE);
    gShapeRenderer.Depth = 0.15f;
    graphics->SetDepthMask(0);
    graphics->SetPixelTest(GM_DEPTHTEST_ALWAYS, GM_ALPHATEST_GREATER, 0.08f);
    if (State == kLessonStatePreview || State == kLessonStatePerform) {
        drawController();
    }
    graphics->PopViewport();
    graphics->SetPixelTest(GM_DEPTHTEST_GEQUAL, GM_ALPHATEST_GREATER, 0.08f);
    graphics->SetDepthMask(0);
    graphics->SetDrawLayer(saved);
}
#endif

INCLUDE_ASM("main/lessonman", drawController__10cLessonMan);
#ifdef SKIP_ASM
void cLessonMan::drawController()
{
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    graphics->SetDrawLayer(LESSON_LAYER_CONTROLLER);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    drawPictureScaled(getPicture(cAppMan::TheAppMan->Pictures, PICTURE_CONTROLLER), ControllerX, ControllerY, 0, 1.0f,
                      1.0f);
    if (Recording->Current <= 120) { // nothing is shown in the first two seconds
        return;
    }
    cPlayer* player = cAppMan::TheAppMan->Game->AI->Players[0];
    graphics->SetDrawLayer(LESSON_LAYER_BUTTONS);
    gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    tLessonFrame frame = Recording->Frames[Recording->Current - 1];
    // The buttons that the frame's actions and grabs are mapped to.
    int buttons = 0;
    int i;
    for (i = 0; i < kIS_Num - kIS_Antic; i++) {
        if ((frame.Actions >> i) & 1) {
            buttons |= player->Input->Buttons[kIS_Antic + i];
        }
    }
    for (i = 0; i < kIS_NoGrab; i++) {
        if ((frame.Grabs >> i) & 1) {
            int mask = player->Input->Buttons[i];
            if (mask != PAD_NONE) {
                buttons |= mask;
            }
        }
    }
    buttons |= frame.Pose.Buttons & (PAD_DPAD_UP | PAD_DPAD_DOWN | PAD_DPAD_RIGHT | PAD_DPAD_LEFT);
    // The controls for a tweak are four directions: of several only the first is shown.
    int directions = buttons & player->Input->Buttons[kIS_Tweak];
    int firstDirection = -1;
    int numDirections = 0;
    for (int i = 0; i < 32; i++) {
        if ((directions >> i) & 1) {
            numDirections++;
            if (firstDirection == -1) {
                firstDirection = i;
            }
        }
    }
    if (numDirections > 1 && firstDirection != -1) {
        buttons &= ~directions;
        buttons |= 1 << firstDirection;
    }
    for (int i = 0; i < NUM_PAD_PICTURES; i++) {
        float x = ControllerX + kPadPictures[i].X;
        float y = ControllerY + kPadPictures[i].Y;
        if (buttons & kPadPictures[i].Buttons) {
            drawPictureScaled(getPicture(cAppMan::TheAppMan->Pictures, kPadPictures[i].Picture), x, y, 0, 1.0f, 1.0f);
        }
    }
}
#endif

INCLUDE_ASM("main/lessonman", drawOverlay__10cLessonManP14cScreenOverlay);
#ifdef SKIP_ASM
void cLessonMan::drawOverlay(cScreenOverlay* overlay)
{
    if (cAppMan::TheAppMan->Game->OverlayMan->getPauseMenuOverlay()->Flags) {
        return;
    }
    if (gMenuSystem.isActive()) {
        return;
    }
    switch (State) {
    case kLessonStateIntro:
        drawIntro(this, overlay);
        break;
    case kLessonStateStart:
        drawStart(this, overlay);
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
    case kLessonStateExit:
        break;
    }
    if (static_cast<cBackdropOverlay*>(cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay())->hasMessage()) {
        cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
        graphics->SetDrawLayer(LESSON_LAYER_DIMMING);
        graphics->SetBlendMode(GM_BLEND_ALPHA);
        graphics->SetTexture(-1, 0);
        gShapeRenderer.setColour(0.8f, 0.1f, 0.1f, 0.1f);
        gShapeRenderer.drawRect(0.0f, 0.0f, 640.0f, 480.0f);
        graphics->SetDrawLayer(9); // nothing is drawn in it: drawPromptMessage sets its own
        static_cast<cBackdropOverlay*>(cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay())
            ->drawPromptMessage();
    }
}
#endif

INCLUDE_ASM("main/lessonman", markTrickDone__10cLessonMan);
#ifdef SKIP_ASM
void cLessonMan::markTrickDone()
{
    TrickDone = 1;
}
#endif

void cLessonMan::onWrongTrick()
{
}

INCLUDE_ASM("main/lessonman", drawIntro__FP10cLessonManP14cScreenOverlay);
#ifdef SKIP_ASM
void drawIntro(cLessonMan* man, cScreenOverlay* overlay)
{
}
#endif

INCLUDE_ASM("main/lessonman", drawStart__FP10cLessonManP14cScreenOverlay);
#ifdef SKIP_ASM
void drawStart(cLessonMan* man, cScreenOverlay* overlay)
{
}
#endif

INCLUDE_ASM("main/lessonman", drawTrickMenu__FP10cLessonManP14cScreenOverlay);
#ifdef SKIP_ASM
void drawTrickMenu(cLessonMan* man, cScreenOverlay* overlay)
{
    cGameData& data = gGameData;
    static_cast<cBackdropOverlay*>(overlay)->drawBackdrop(man->BackdropHeight, LESSON_LAYER_PANEL);
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    graphics->SetDrawLayer(LESSON_LAYER_TRICKS);
    // The title, the page and the trick's number.
    unsigned short title[56];
    formatText(title,
        appText(kTT_screentitle),
        riderRecord(man->Rider).Name);
    gShapeRenderer.setColour(COLOUR_WHITE);
    overlay->TitleFont->textCentred(1.04f, 320.0f, 65.0f, title);
    tTrickBook* trickBook = data.getTrickBook(data.getSlotId(0));
    if (trickBook->countCompletePages() >= man->Page) {
        gShapeRenderer.setColour(COLOUR_YELLOW);
    } else {
        gShapeRenderer.setColour(LESSON_GREY);
    }
    unsigned short page[16];
    formatText(page,
        appText(kTT_chapternum), man->Page + 1);
    float pageWidth = overlay->TitleFont->textExtent(page, 0, 1.12f);
    overlay->TitleFont->textShadowed(1.12f, 212.0f, 110.0f, page);
    gShapeRenderer.setColour(COLOUR_YELLOW);
    unsigned short number[32];
    formatText(number,
        appText(kTT_whichtrick), man->Trick + 1);
    overlay->TitleFont->textCentred(0.61f, 318.0f, 155.0f, number);
    unsigned short progress[32]; // made but not drawn
    formatText(progress,
        appText(kTT_numtricks),
        trickBook->countDoneOnPage(man->Page), getPageSize(man->Page));
    // What is being chosen grows and shrinks.
    if (gLessonTextScale > 1.05f || gLessonTextScale < 0.95f) {
        gLessonTextScaleStep = -gLessonTextScaleStep;
    }
    gLessonTextScale += gLessonTextScaleStep;
    // The five pictures: the chosen one pulses, and tricks that are not done yet are grey.
    float centres[kPicturesPerPage] = {0.166f, 0.333f, 0.5f, 0.666f, 0.833f};
    float widths[kPicturesPerPage] = {90.0f, 90.0f, 90.0f, 90.0f, 90.0f};
    float heights[kPicturesPerPage] = {70.0f, 70.0f, 70.0f, 70.0f, 70.0f};
    float y = 215.0f;
    if (man->MenuLevel == kLessonMenu_Trick) {
        float scale = gLessonTextScale * 0.97f;
        widths[man->ChosenPicture] *= scale;
        heights[man->ChosenPicture] *= scale;
        y += (1.0f - scale) * 45.0f;
    }
    for (int i = 0; i < kPicturesPerPage; i++) {
        if (trickBook->isDone(man->FirstPicture + i)) {
            gShapeRenderer.setColour(COLOUR_WHITE);
        } else {
            gShapeRenderer.setColour(LESSON_GREY);
        }
        graphics->SetDrawLayer(LESSON_LAYER_TRICKS);
        graphics->SetTexture(man->TrickTextures[man->FirstPicture + i], 0);
        if (i == man->ChosenPicture) {
            gShapeRenderer.drawRect(centres[i] * 640.0f - widths[i] * 0.5f, y, widths[i], heights[i]);
        } else {
            gShapeRenderer.drawRect(centres[i] * 640.0f - widths[i] * 0.5f, 215.0f, widths[i], heights[i]);
        }
    }
    graphics->SetTexture(-1, 0);
    // The frame around the chosen picture.
    float thickness = 4.0f;
    gShapeRenderer.setColour(COLOUR_YELLOW);
    float left = centres[man->ChosenPicture] * 640.0f - widths[man->ChosenPicture] * 0.5f;
    float right = centres[man->ChosenPicture] * 640.0f + widths[man->ChosenPicture] * 0.5f;
    float bottom = y + heights[man->ChosenPicture];
    float half = thickness * 0.5f;
    if (man->MenuLevel) {
        gShapeRenderer.drawRect(left - half, y - half, widths[man->ChosenPicture] + thickness, thickness);
        gShapeRenderer.drawRect(left - half, y - half, thickness, heights[man->ChosenPicture] + thickness);
        gShapeRenderer.drawRect(right - half, y - half, thickness, heights[man->ChosenPicture] + thickness);
        gShapeRenderer.drawRect(left - half, bottom - half, widths[man->ChosenPicture] + thickness, thickness);
    }
    gShapeRenderer.setColour(COLOUR_WHITE);
    // The arrows beside what is being chosen: the page or the trick.
    float scale = gLessonTextScale * 1.2f;
    if (man->MenuLevel == kLessonMenu_Page) {
        if (man->Page > 0) {
            overlay->drawPicture(PICTURE_ARROW_LEFT, 192.0f, 126.0f, PICTURE_CENTRED, scale, scale);
        }
        if (man->Page < kNumLessonPages - 1) {
            overlay->drawPicture(PICTURE_ARROW_RIGHT, pageWidth + 212.0f + 25.0f, 126.0f, PICTURE_CENTRED, scale,
                                 scale);
        }
    } else if (man->MenuLevel == kLessonMenu_Trick) {
        if (man->ChosenPicture > 0) {
            overlay->drawPicture(PICTURE_ARROW_LEFT, 31.0f, 249.0f, PICTURE_CENTRED, scale, scale);
        }
        if (man->ChosenPicture < kPicturesPerPage - 1) {
            overlay->drawPicture(PICTURE_ARROW_RIGHT, 604.0f, 249.0f, PICTURE_CENTRED, scale, scale);
        }
    }
    // The trick's name, smaller if it is long, and below it how it is done.
    char name[256];
    gGenTrickName(name, &getTrickDef(man->Rider, man->Trick)->Name);
    gShapeRenderer.setColour(COLOUR_WHITE);
    if (static_cast<unsigned int>(libc__strlen(name)) < 53) {
        overlay->MenuFont->textCentred(0.9f, 314.0f, 187.0f, name);
    } else {
        overlay->MenuFont->textCentred(0.765f, 314.0f, 189.0f, name);
    }
    gShapeRenderer.setColour(tARGB(1.0f, 0.9804f, 0.7843f, 0.1686f));
    if (trickBook->isDone(man->Trick)) {
        overlay->MenuFont->textCentred(0.8f, 320.0f, 345.0f,
            appText(kTT_completedtrick));
    }
    gShapeRenderer.setColour(COLOUR_WHITE);
    man->drawTrick(320.0f, 307.19998f);
    // The menu with what to do, and below it what the buttons do.
    if (man->MenuLevel == kLessonMenu_Action) {
        man->drawMenu(1);
    } else {
        man->drawMenu(0);
    }
    if (man->MenuLevel) {
        float y = (man->BackdropHeight + 480.0f) * 0.5f - 40.0f - 23.0f;
        gShapeRenderer.setColour(COLOUR_WHITE);
        overlay->drawPicture(PICTURE_TRIANGLE, 40.0f, y, 0, 1.0f, 1.0f);
        gShapeRenderer.setColour(COLOUR_YELLOW);
        overlay->MenuFont->textShadowed(0.73f, 64.0f, y + 4.0f,
            appText(kPauseBack));
    }
    gShapeRenderer.setColour(COLOUR_WHITE);
    if (man->MenuLevel == kLessonMenu_Page) {
        overlay->MenuFont->textCentred(0.73f, 320.0f, 399.0f,
            appText(kFEHelp_SelectChapter));
    } else if (man->MenuLevel == kLessonMenu_Trick) {
        overlay->MenuFont->textCentred(0.73f, 320.0f, 399.0f,
            appText(kFEHelp_SelectTrick));
    }
}
#endif

INCLUDE_ASM("main/lessonman", drawTrick__10cLessonManff);
#ifdef SKIP_ASM
void cLessonMan::drawTrick(float x, float y)
{
    cPlayer* player = cAppMan::TheAppMan->Game->AI->Players[0];
    TrickInfo.setTrick(player->Input, Rider, Trick);
    TrickInfo.draw(player->Input, x, y);
}
#endif

INCLUDE_ASM("main/lessonman", drawPreviewEnd__FP10cLessonManP14cScreenOverlay);
#ifdef SKIP_ASM
void drawPreviewEnd(cLessonMan* man, cScreenOverlay* overlay)
{
    static_cast<cBackdropOverlay*>(overlay)->drawBackdrop(man->BackdropHeight, LESSON_LAYER_PANEL);
    char name[256];
    gGenTrickName(name, &getTrickDef(man->Rider, man->Trick)->Name);
    unsigned short title[16];
    formatText(title, appText(kTT_whichtrick),
        man->Trick + 1);
    gShapeRenderer.setColour(COLOUR_YELLOW);
    overlay->TitleFont->textCentred(1.0f, 320.0f, 155.0f, title);
    gShapeRenderer.setColour(COLOUR_WHITE);
    drawWrappedText(name, 320.0f, 200.0f, 480.0f, 0.85f, COLOUR_WHITE, WRAPPED_CENTRE_SHORT);
    man->drawMenu(1);
}
#endif

INCLUDE_ASM("main/lessonman", drawPracticeEnd__FP10cLessonManP14cScreenOverlay);
#ifdef SKIP_ASM
void drawPracticeEnd(cLessonMan* man, cScreenOverlay* overlay)
{
    static_cast<cBackdropOverlay*>(overlay)->drawBackdrop(man->BackdropHeight, LESSON_LAYER_PANEL);
    cRiderMetrix* score = &cAppMan::TheAppMan->Game->getView(0)->Boarder->RiderMetrix;
    char name[256];
    libc__strcpy_newlib_(name, score->getTrickName());
    gShapeRenderer.setColour(COLOUR_YELLOW);
    overlay->TitleFont->textCentred(0.8f, 320.0f, 165.0f,
                                      appText(kTT_yourtrick));
    if (libc__strcmp(name, "")) {
        drawWrappedText(score->getTrickName(), 320.0f, 215.0f, 480.0f, 0.85f, COLOUR_WHITE, WRAPPED_CENTRE_SHORT);
    } else {
        gShapeRenderer.setColour(COLOUR_WHITE);
        const unsigned short* text =
            appText(man->NoTrickText);
        overlay->MenuFont->textCentred(0.9f, 320.0f, 215.0f, text);
    }
    man->drawMenu(1);
}
#endif

INCLUDE_ASM("main/lessonman", drawLessonEnd__FP10cLessonManP14cScreenOverlay);
#ifdef SKIP_ASM
void drawLessonEnd(cLessonMan* man, cScreenOverlay* overlay)
{
    static_cast<cBackdropOverlay*>(overlay)->drawBackdrop(man->BackdropHeight, LESSON_LAYER_PANEL);
    cTextBlock text;
    text.setFont(overlay->MenuFont);
    text.init();
    text.TextColour = COLOUR_WHITE;
    text.setScale(0.82f, 0.82f);
    text.Centred = 1;
    text.RightAligned = 0;
    text.setRect(130.0f, 235.0f, 360.0f, 150.0f);
    text.setLineHeight(text.LineHeight + 3.0f);
    char name[256];
    gGenTrickName(name, &getTrickDef(man->Rider, man->Trick)->Name);
    if (man->TrickDone) {
        text.addText(appText(kTT_perform_succeed));
    } else {
        text.addText(appText(kTT_perform_fail));
    }
    unsigned short title[16];
    formatText(title, appText(kTT_whichtrick),
        man->Trick + 1);
    gShapeRenderer.setColour(COLOUR_YELLOW);
    overlay->TitleFont->textCentred(1.0f, 320.0f, 135.0f, title);
    gShapeRenderer.setColour(COLOUR_WHITE);
    drawWrappedText(name, 320.0f, 180.0f, 480.0f, 0.85f, COLOUR_WHITE, WRAPPED_CENTRE_SHORT);
    text.wrapText(0);
    text.draw(-1, 0);
    man->drawMenu(1);
}
#endif

INCLUDE_ASM("main/lessonman", drawMenu__10cLessonMani);
#ifdef SKIP_ASM
void cLessonMan::drawMenu(int animate)
{
    if (static_cast<cBackdropOverlay*>(cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay())->MessageLines[0]) {
        return;
    }
    cAppMan::TheAppMan->GraphicsMan->SetDrawLayer(LESSON_LAYER_MENU);
    float y = (BackdropHeight + 480.0f) * 0.5f - 40.0f;
    static_cast<cBackdropOverlay*>(cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay())->drawMenu(
        600.0f, y, MENU_UP_TO_X | MENU_UP_TO_Y, 0, 0.73f, Choices, NumChoices, Selected, PICTURE_X, 1, animate,
        ChoiceAllowed);
}
#endif

INCLUDE_ASM("main/lessonman", updateMenu__10cLessonMan);
#ifdef SKIP_ASM
int cLessonMan::updateMenu()
{
    int level = MenuLevel;
    cPadDevice* pad = cAppMan::TheAppMan->Game->AI->Players[0]->Input->Pad;
    int pressed = pad->Buttons & ~pad->LastButtons;
    pad->LastButtons |= pad->Buttons & pressed;
    if (level == kLessonMenu_Action) {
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
    gBucketMan.purgeBucket(kBucket_Objects);
    gBucketMan.purgeBucket(kBucket_Dead);
    gBucketMan.purgeBucket(kBucket_Emitters);
    cAppMan::TheAppMan->Game->OverlayMan->hideOverlay(kOverlayBlackFade, 0);
    cAppMan::TheAppMan->Game->getView(0)->Camera->reset();
    resetHandlerEffects(cAppMan::TheAppMan->Game->AI->Players[0]->Handler);
    resetWorld(cAppMan::TheAppMan->Game->AIWorld);
    cAppMan::TheAppMan->Game->LessonMan->resetPlayer();
    cAppMan::TheAppMan->Game->getView(0)->Camera->restartView();
    holdPicture();
}
#endif

INCLUDE_ASM("main/lessonman", resetPlayer__10cLessonMan);
#ifdef SKIP_ASM
void cLessonMan::resetPlayer()
{
    cPlayer* player = cAppMan::TheAppMan->Game->AI->Players[0];
    cEventPath* mainPath = gPaths.getMainPath();
    cAIPath* startPath = gPaths.getStartPath(0);
    player->setPaths(mainPath, startPath);
    player->initAlways();
    player->putAtLessonGate();
}
#endif

void cLessonMan::onEvent(int)
{
}

INCLUDE_ASM("main/lessonman", onFinishLine__10cLessonMan);
#ifdef SKIP_ASM
void cLessonMan::onFinishLine()
{
    if (!Finished) {
        Finished = 1;
    }
}
#endif

INCLUDE_ASM("main/lessonman", setupPreviewEndMenu__10cLessonMan);
#ifdef SKIP_ASM
void cLessonMan::setupPreviewEndMenu()
{
    Selected = 0;
    NumChoices = kPreviewChoice_Num;
    MEM_fill(Choices, 0, sizeof(Choices));
    Choices[kPreviewChoice_NewTrick] = getText(kTT_optionnewtrick);
    Choices[kPreviewChoice_Perform] = getText(kOvPerformTrick);
    Choices[kPreviewChoice_Again] = getText(kOvOptionRestart);
    Choices[kPreviewChoice_Quit] = getText(kOvOptionQuitToMain);
}
#endif

INCLUDE_ASM("main/lessonman", setupPracticeEndMenu__10cLessonMan);
#ifdef SKIP_ASM
void cLessonMan::setupPracticeEndMenu()
{
    Selected = 0;
    NumChoices = kEndChoice_Num;
    MEM_fill(Choices, 0, sizeof(Choices));
    Choices[kEndChoice_NewTrick] = getText(kTT_optionnewtrick);
    Choices[kEndChoice_Again] = getText(kOvOptionRestart);
    Choices[kEndChoice_Quit] = getText(kOvOptionQuitToMain);
}
#endif

INCLUDE_ASM("main/lessonman", setupLessonEndMenu__10cLessonMan);
#ifdef SKIP_ASM
void cLessonMan::setupLessonEndMenu()
{
    Selected = 0;
    NumChoices = kEndChoice_Num;
    MEM_fill(Choices, 0, sizeof(Choices));
    Choices[kEndChoice_NewTrick] = getText(kTT_optionnewtrick);
    Choices[kEndChoice_Again] = getText(kOvOptionRestart);
    Choices[kEndChoice_Quit] = getText(kOvOptionQuitToMain);
}
#endif

INCLUDE_ASM("main/lessonman", setupWaitMenu__10cLessonMan);
#ifdef SKIP_ASM
void cLessonMan::setupWaitMenu()
{
    switch (MenuLevel) {
    case kLessonMenu_Page:
        Selected = 0;
        NumChoices = 1;
        Choices[0] = appText(kTT_optionselect);
        break;
    case kLessonMenu_Trick:
        Selected = 0;
        NumChoices = 1;
        Choices[0] = appText(kTT_optionselect);
        break;
    case kLessonMenu_Action:
        Selected = SavedChoice;
        NumChoices = kWaitChoice_Num;
        MEM_fill(Choices, 0, sizeof(Choices));
        Choices[kWaitChoice_Preview] = getText(kOvPreviewTrick);
        Choices[kWaitChoice_Perform] = getText(kOvPerformTrick);
        Choices[kWaitChoice_Practice] = getText(kOvPracticeTrick);
        Choices[kWaitChoice_Quit] = getText(kOvOptionQuitToMain);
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
    gpBXAudio->ClearAndPurge(SPEECH_NARRATOR);
    gpBXAudio->SayLessonLine(kLessonLine_Intro);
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
    man.BackdropHeight = 435.0f;
}
#endif

INCLUDE_ASM("main/lessonman", OnUpdate__18cLessonWaitHandlerR10cLessonMan);
#ifdef SKIP_ASM
// Moves through the lesson menu: the page, the trick on it, then what to do with the trick.
void cLessonWaitHandler::OnUpdate(cLessonMan& man)
{
    // The question whether to quit.
    if (static_cast<cBackdropOverlay*>(cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay())->MessageLines[0]) {
        if (static_cast<cBackdropOverlay*>(cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay())
                ->getMessageAnswer(-1) == ANSWER_ACCEPT) {
            cAppMan::TheAppMan->Game->LessonMan->setNextState(kLessonStateExit);
        }
        return;
    }
    int pressed = man.updateMenu();
    switch (man.MenuLevel) {
    case kLessonMenu_Page:
        if (pressed & PAD_LEFT) {
            if (man.Page > 0) {
                cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay()->playMoveSound();
                man.Page--;
                int first = getFirstOfPage(man.Page);
                man.ChosenPicture = 0;
                man.Trick = first;
                man.FirstPicture = first;
            }
        } else if (pressed & PAD_RIGHT) {
            if (man.Page < kNumLessonPages - 1) {
                cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay()->playMoveSound();
                man.Page++;
                int first = getFirstOfPage(man.Page);
                man.ChosenPicture = 0;
                man.Trick = first;
                man.FirstPicture = first;
            }
        } else if (pressed & PAD_X) {
            cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay()->playMoveSound();
            man.MenuLevel = kLessonMenu_Trick;
            man.setupWaitMenu();
        }
        break;
    case kLessonMenu_Trick:
        if (pressed & PAD_LEFT) {
            if (getFirstOfPage(man.Page) < man.Trick) {
                cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay()->playMoveSound();
                man.Trick--;
                if (man.ChosenPicture > 0) {
                    man.ChosenPicture--;
                } else {
                    man.FirstPicture--;
                }
            }
        } else if (pressed & PAD_RIGHT) {
            if (man.Trick < getFirstOfPage(man.Page + 1) - 1) {
                cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay()->playMoveSound();
                man.Trick++;
                if (man.ChosenPicture < kPicturesPerPage - 1) {
                    man.ChosenPicture++;
                } else {
                    man.FirstPicture++;
                }
            }
        } else if (pressed & PAD_X) {
            cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay()->playMoveSound();
            man.MenuLevel = kLessonMenu_Action;
            man.setupWaitMenu();
        } else if (pressed & PAD_TRIANGLE) {
            cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay()->playBackSound();
            man.MenuLevel = kLessonMenu_Page;
            man.setupWaitMenu();
        }
        break;
    case kLessonMenu_Action:
        if (pressed & PAD_TRIANGLE) {
            cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay()->playBackSound();
            man.MenuLevel = kLessonMenu_Trick;
            man.setupWaitMenu();
        } else if (pressed & PAD_X) {
            if (man.Selected == kWaitChoice_Preview) {
                char path[256];
                // Not used: the preview makes the path again.
                sprintf(path, kLessonInputFormat, riderRecord(man.Rider).Prefix, man.Trick + 1);
                cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay()->playConfirmSound();
                man.setNextState(kLessonStatePreview);
            } else if (man.Selected == kWaitChoice_Perform) {
                cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay()->playConfirmSound();
                man.setNextState(kLessonStatePerform);
            } else if (man.Selected == kWaitChoice_Practice) {
                cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay()->playConfirmSound();
                man.setNextState(kLessonStatePractice);
            } else if (man.Selected == kWaitChoice_Quit) {
                cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay()->playConfirmSound();
                static_cast<cBackdropOverlay*>(cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay())->setMessage(
                    appText(kOVAreYouSure), 0, appText(kOVYes), 0, appText(kOVNo));
            }
            man.SavedChoice = man.Selected;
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
    gpBXAudio->ClearAndPurge(SPEECH_NARRATOR);
    gpBXAudio->SayLessonLine(kLessonLine_Preview);
    cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay()->playConfirmSound();
    sprintf(path, kLessonInputFormat, riderRecord(man.Rider).Prefix, man.Trick + 1);
    FILE_loadpackat(path, man.Recording, sizeof(cLessonRecording));
    man.Recording->Current = 0;
    cAppMan::TheAppMan->Game->OverlayMan->hideOverlay(kOverlayLesson, -1);
    cAppMan::TheAppMan->Game->OverlayMan->showOverlay(kOverlayLessonController, -1);
    cAppMan::TheAppMan->Game->AI->setAIState(AIS_Countdown);
}
#endif

INCLUDE_ASM("main/lessonman", OnUpdate__21cLessonPreviewHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonPreviewHandler::OnUpdate(cLessonMan& man)
{
    if (man.Recording->Current >= man.Recording->Total) {
        man.Finished = 1;
    }
    if (man.Finished) {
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
    man.BackdropHeight = 240.0f;
}
#endif

INCLUDE_ASM("main/lessonman", OnUpdate__24cLessonPreviewEndHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonPreviewEndHandler::OnUpdate(cLessonMan& man)
{
    if (man.updateMenu() & PAD_X) {
        if (man.Selected == kPreviewChoice_NewTrick) {
            cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay()->playConfirmSound();
            man.clearWorld();
            man.MenuLevel = kLessonMenu_Trick;
            cAppMan::TheAppMan->Game->AI->setAIState(AIS_RestartLesson);
        } else if (man.Selected == kPreviewChoice_Perform) {
            cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay()->playConfirmSound();
            man.clearWorld();
            man.Recording->Current = 0;
            cAppMan::TheAppMan->Game->OverlayMan->hideOverlay(kOverlayLesson, -1);
            cAppMan::TheAppMan->Game->OverlayMan->showOverlay(kOverlayLessonController, -1);
            cAppMan::TheAppMan->Game->AI->setAIState(AIS_Countdown);
            cAppMan::TheAppMan->Game->LessonMan->setNextState(kLessonStatePerform);
        } else if (man.Selected == kPreviewChoice_Again) {
            cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay()->playConfirmSound();
            man.restart();
        } else if (man.Selected == kPreviewChoice_Quit) {
            cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay()->playConfirmSound();
            cAppMan::TheAppMan->Game->LessonMan->setNextState(kLessonStateExit);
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
    gpBXAudio->ClearAndPurge(SPEECH_NARRATOR);
    gpBXAudio->SayLessonLine(kLessonLine_Perform);
    sprintf(path, kLessonInputFormat, riderRecord(man.Rider).Prefix, man.Trick + 1);
    FILE_loadpackat(path, man.Recording, sizeof(cLessonRecording));
    man.Recording->Current = 0;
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
    if (man.Finished) {
        man.setNextState(kLessonStateEnd);
    }
}
#endif

INCLUDE_ASM("main/lessonman", OnLoseState__21cLessonPerformHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonPerformHandler::OnLoseState(cLessonMan& man)
{
    if (man.TrickDone) {
        gpBXAudio->SayLessonLine(kLessonLine_TrickDone);
    } else {
        gpBXAudio->SayLessonLine(kLessonLine_TrickMissed);
    }
}
#endif

INCLUDE_ASM("main/lessonman", OnGainState__22cLessonPracticeHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonPracticeHandler::OnGainState(cLessonMan& man)
{
    man.resetRider();
    // The words for no trick are borrowed: the course Untracked has the first two, the third means no medal.
    int choices[] = {kUntracked_difficulty, kUntracked_length, kMEDAL_none_camelcaps};
    man.NoTrickText = choices[BXrand() % 3];
    cAppMan::TheAppMan->Game->getView(0)->Boarder->RiderMetrix.LastTrickName[0] = 0;
    gpBXAudio->ClearAndPurge(SPEECH_NARRATOR);
    cAppMan::TheAppMan->Game->OverlayMan->hideOverlay(kOverlayLesson, -1);
    cAppMan::TheAppMan->Game->OverlayMan->showOverlay(kOverlayLessonController, -1);
    cAppMan::TheAppMan->Game->AI->setAIState(AIS_Countdown);
}
#endif

INCLUDE_ASM("main/lessonman", OnUpdate__22cLessonPracticeHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonPracticeHandler::OnUpdate(cLessonMan& man)
{
    if (man.Finished) {
        man.setNextState(kLessonStatePracticeEnd);
        return;
    }
    if (libc__strlen(cAppMan::TheAppMan->Game->getView(0)->Boarder->RiderMetrix.getTrickName())) {
        man.TrickDone = 1;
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
    man.BackdropHeight = 240.0f;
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
    if (man.updateMenu() & PAD_X) {
        if (man.Selected == kEndChoice_NewTrick) {
            cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay()->playConfirmSound();
            man.clearWorld();
            man.MenuLevel = kLessonMenu_Trick;
            cAppMan::TheAppMan->Game->AI->setAIState(AIS_RestartLesson);
        } else if (man.Selected == kEndChoice_Again) {
            cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay()->playConfirmSound();
            man.restart();
        } else if (man.Selected == kEndChoice_Quit) {
            cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay()->playConfirmSound();
            cAppMan::TheAppMan->Game->LessonMan->setNextState(kLessonStateExit);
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
    man.BackdropHeight = 330.0f;
}
#endif

INCLUDE_ASM("main/lessonman", OnUpdate__17cLessonEndHandlerR10cLessonMan);
#ifdef SKIP_ASM
void cLessonEndHandler::OnUpdate(cLessonMan& man)
{
    if (man.updateMenu() & PAD_X) {
        if (man.Selected == kEndChoice_NewTrick) {
            cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay()->playConfirmSound();
            man.clearWorld();
            man.MenuLevel = kLessonMenu_Trick;
            cAppMan::TheAppMan->Game->AI->setAIState(AIS_RestartLesson);
        } else if (man.Selected == kEndChoice_Again) {
            cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay()->playConfirmSound();
            man.restart();
        } else if (man.Selected == kEndChoice_Quit) {
            cAppMan::TheAppMan->Game->OverlayMan->getLessonOverlay()->playConfirmSound();
            cAppMan::TheAppMan->Game->LessonMan->setNextState(kLessonStateExit);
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
    cAppMan::TheAppMan->Game->IsLeaving = 1;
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
    ai.IsLoading = 1;
}
#endif

INCLUDE_ASM("main/lessonman", OnUpdate__18cLoadLessonHandlerR3cAI);
#ifdef SKIP_ASM
void cLoadLessonHandler::OnUpdate(cAI& ai)
{
    ai.updateModelLoad();
    if (!ai.IsLoading) {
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
    ai.EventTimer += 1.0f / 60.0f;
}
#endif

INCLUDE_ASM("main/lessonman", getText__10cLessonMani);
#ifdef SKIP_ASM
const unsigned short* cLessonMan::getText(int id)
{
    return appText(id);
}
#endif

INCLUDE_ASM("main/lessonman", _GLOBAL_$I$__10cLessonManP13cAsyncBdrLoadi);

INCLUDE_ASM("main/lessonman", drawPictureScaled__FPvffiff);

INCLUDE_ASM("main/lessonman", setColour__9c2DRenderRC5tARGB);

INCLUDE_ASM("main/lessonman", isOnLastPage__10cLessonMan);

INCLUDE_ASM("main/lessonman", func_0014EF10__10cLessonMan);

INCLUDE_ASM("main/lessonman", isPerforming__10cLessonMan);

INCLUDE_ASM("main/lessonman", isPreviewing__10cLessonMan);

INCLUDE_ASM("main/lessonman", isOffCourse__10cLessonMan);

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

char kLessonInputFormat[] = "|data\\tutorial\\%s%02d.inp";
char kLessonArchiveFormat[] = "data/tutorial/%s.big";
char kTrickBookTextureFormat[] = "data/textures/tb_%s%d%s";
tPadPicture kPadPictures[NUM_PAD_PICTURES] = {
    { 29.0f, 9.0f, 127, PAD_LSHIFT },
    { 192.0f, 9.0f, 129, PAD_RSHIFT },
    { 34.0f, 0.0f, 128, PAD_LSHIFT2 },
    { 185.0f, 0.0f, 130, PAD_RSHIFT2 },
    { 22.0f, 66.0f, 119, PAD_DPAD_LEFT },
    { 51.0f, 66.0f, 120, PAD_DPAD_RIGHT },
    { 38.0f, 76.0f, 122, PAD_DPAD_DOWN },
    { 36.0f, 50.0f, 121, PAD_DPAD_UP },
    { 177.0f, 65.0f, 134, PAD_SQUARE },
    { 198.0f, 46.0f, 132, PAD_TRIANGLE },
    { 216.0f, 64.0f, 131, PAD_CIRCLE },
    { 194.0f, 82.0f, 133, PAD_X },
    { 94.0f, 62.0f, 123, PAD_SELECT },
    { 142.0f, 62.0f, 124, PAD_START },
};
float gLessonTextScale = 1.0f;
float gLessonTextScaleStep = 0.004f;

INCLUDE_ASM("main/lessonman", func_0014F508__Fv);

INCLUDE_ASM("main/lessonman", func_0014F510);

INCLUDE_ASM("main/lessonman", _$_16cPadConfigParser);

INCLUDE_ASM("main/lessonman", func_0014F570);

INCLUDE_ASM("main/lessonman", __tf15cLessonManState);

INCLUDE_ASM("main/lessonman", setColour__9c2DRenderffff);
