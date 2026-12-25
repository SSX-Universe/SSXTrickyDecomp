#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#include "main/game.h"
#include "bx/appman.h"
#include "ai/aimanager.h"
#include "ai/boarder.h"
#include "ai/boarderhandler.h"
#include "ui/resultsoverlay.h"
#include "object/scriptnode.h"
#include "object/railmannode.h"
#include "camera/camera.h"
#include "sound/bankmanager.h"
#include "main/lessonman.h"
#include "render/ps2graphicsman.h"
#include "video/videomodule.h"
#include "visualfx/transitionman.h"
#include "main/loadmodules.h"
#include "ai/player.h"
#include "camera/bxcamera.h"
#include "ai/aiworld.h"
#include "ai/animbank.h"
#include "bx/blockman.h"
#include "bx/bxutil.h"
#include "bx/bxobjnode.h"
#include "camera/camcontrol.h"
#include "main/gamedata.h"
#include "math/eamath.h"
#include "math/matrix3.h"
#include "object/objnodes.h"
#include "render/font.h"
#include "render/fogman.h"
#include "render/2drender.h"
#include "realmem.h"
#include "replay/replay.h"
#include "sound/bxaudio.h"
#include "sound/icepick/worldtriggermanager.h"
#include "ui/overlayman.h"
#include "ui/replayoverlay.h"
#include "video/videostreamman.h"
#include "visualfx/snowfall.h"
#include "util/menu.h"
#include "util/debugmenu.h"
#include "object/lensfx.h"
#include "render/drawlayers.h"
#include "ui/overlaycolours.h"
#include "ui/overlaydefaults.h"
#include "memclass.h"
#include "world/coursedata.h"
// Descriptive name: The buckets (tBucket) in the order they are updated in.
extern int kUpdateBuckets[11];
// Descriptive name: The buckets the game updates while it is paused.
extern int kPausedUpdateBuckets[3];
// Descriptive name: The buckets the game merges.
extern int kMergeBuckets[1];

// The particle manager (RTTI name, in render/particleman). Size 0xB60; only what the game uses is declared.
class cParticleMan : public cBxObjNode {
public:
    cParticleMan(int bucket);
    virtual ~cParticleMan();
    virtual void update();

    /* 0x00C */ char Unknown00C[0xB54];
};
#endif

INCLUDE_ASM("main/game", __5cGame);
#ifdef SKIP_ASM
cGame::cGame()
{
    HasFocus = false;
    gGameData.HasNextEvent = 0;
}
#endif

INCLUDE_RODATA("main/game", D_00386700);

INCLUDE_ASM("main/game", Init__5cGame);
#ifdef SKIP_ASM
// How many blocks of each size, in bytes, the allocator of the race keeps.
static const tBlockPoolDesc blockPools[12] = {
    {10, 32}, {200, 48}, {100, 64}, {100, 128}, {100, 256}, {100, 512},
    {192, 1024}, {60, 1408}, {40, 2048}, {1, 4096}, {1, 8192}, {1, 16384},
};

static const float kUpdatesPerSecond = 60.0f; // descriptive name

// Descriptive name: a letter in upper case.
static inline char upperCase(char c)
{
    if (c >= 'a' && c <= 'z') {
        return c - 'a' + 'A';
    }
    return c;
}

// Loads a race: makes its managers, views, fonts and overlays. The loading screen shows LoadStep as its progress.
void cGame::Init()
{
    cAppMan::TheAppMan->LoadStep = 0;
    cAppMan::TheAppMan->Game = this;
    cGameData* gameData = &gGameData;
    tRaceRoster* roster = &gameData->Roster;
    gPatchTessellator.UploadProgramChainB();
    cAppMan::TheAppMan->GraphicsMan->InitTextures(0);
    cAppMan::TheAppMan->LoadStep = 1;
    cAppMan::TheAppMan->Pads->GetPad(0)->setMotorsOn(gameData->getSettings()->Player1Vibration != 0);
    cAppMan::TheAppMan->Pads->GetPad(1)->setMotorsOn(gameData->getSettings()->Player2Vibration != 0);
    LeaderView = 0;
    AIPaused = false;
    FrameRate = -1.0f;
    seedAIRandom(roster->AIRandomSeed);
    IsLeaving = false;
    cAppMan::TheAppMan->LoadStep = 2;
    HasStartedNextLoad = false;
    UpdatesSinceAudio = 0;
    static_cast<cBlockMan*>(&gBlockMan)->init(12, blockPools);
    gBucketMan.init(kNumBuckets);
    gBucketMan.setsortflag(kBucket_Objects);
    gAnimBankMan.init(1500000);
    AIWorld = new ("AIWorld", MEMF_ZERO) cAIWorld(kBucket_Effects);
    AI = new ("AI", MEMF_ZERO) cAI(kBucket_AI);
    PreAI = new ("PREAI", MEMF_ZERO) cPreAI(kBucket_PreAI);
    // The lessons have no replay.
    int humans = 0;
    int count = gameData->Roster.Count;
    for (int i = 0; i < count; i++) {
        if (roster->Entries[i].SlotId >= 0) {
            humans++;
        }
    }
    if (roster->Mode != kGameModeLesson) {
        Replay = new ("ReplayMan", MEMF_ZERO) cReplay(roster->Count, humans, 4);
    } else {
        Replay = 0;
    }
    SnowCache = new ("SnowCache", MEMF_ZERO) cSurfPropCache;
    SnowCache->init();
    OverlapMan = new ("OverlapMan", MEMF_ZERO) cOverlapMan;
    CourseIndex = cAppMan::TheAppMan->ModelNames.findId(roster->Course);
    cAppMan::TheAppMan->LoadStep = 3;
    WorldConf = new ("WorldConf", MEMF_ZERO) cWorldConf;
    WorldConf->initConfigs();
    CourseConf = &WorldConf->Configs[bracket(0, gGameData.Roster.Course, kNumCourses - 1)];
    ClearColour = tRGB(CourseConf->ScreenColour[0] / 255.0f, CourseConf->ScreenColour[1] / 255.0f,
                       CourseConf->ScreenColour[2] / 255.0f);
    initWorld(AIWorld);
    AI->init();
    SideBySide = false;
    createViews();
    cAppMan::TheAppMan->LoadStep = 4;
    cAppMan::TheAppMan->loadEffects();
    VideoStreamMan = new ("VideoStreamMan", 0) cVideoStreamMan(kBucket_Effects);
    VideoStreamMan->CreateVideoStream(128, 64);
    PostAI = new ("PostAI", 0) cPostAI(kBucket_PostAI);
    ParticleMan = new ("PowerFX Particles", 0) cParticleMan(kBucket_Effects);
    // It only snows with one player and at most two riders, and never in a practice or circuit race.
    if (roster->Mode == kGameModePracticeRace || roster->Mode == kGameModeCircuitRace ||
        AI->NumberOfPlayersAllocated >= 2 || AI->NumberOfRidersAllocated >= 3) {
        IsSnowing = false;
    } else {
        IsSnowing = frand(0.0f, 1.0f) < CourseConf->SnowChance;
    }
    cSnowFallMan* snow = new ("SnowFallMan", 0) cSnowFallMan(kBucket_Effects);
    SnowDensity = frand(0.0f, 1.0f) * 0.15f + 0.05f;
    snow->setDensity(SnowDensity);
    float rangeFirst = 5.0f + frand(0.0f, 1.0f);
    snow->setRange(rangeFirst, 7.0f - frand(0.0f, 1.0f));
    cAppMan::TheAppMan->LoadStep = 5;
    cAppMan::TheAppMan->TitleFont->loadFont("data/fonts/title.sfn", 0);
    cAppMan::TheAppMan->TitleFont->ScaleY = 1.3f;
    cAppMan::TheAppMan->TitleFont->ScaleX = 1.4f;
    cAppMan::TheAppMan->MenuFont->loadFont("data/fonts/menu.sfn", 0);
    cAppMan::TheAppMan->MenuFont->ScaleX = 1.8f;
    cAppMan::TheAppMan->MenuFont->ScaleY = 1.4f;
    gMenuSystem.init();
    gMenuSystem.Font = cAppMan::TheAppMan->MenuFont;
    cAppMan::TheAppMan->openCourseArchive(CourseIndex);
    cAppMan::TheAppMan->LoadStep = 6;
    loadCourse(&gCourseData, CourseIndex);
    checkAllClasses();
    cAppMan::TheAppMan->LoadStep = 7;
    // The songs of the course are kept under its name in capitals.
    char name[64];
    libc__strcpy_newlib_(name, getModelEntryName(&cAppMan::TheAppMan->ModelNames, CourseIndex));
    for (int i = 0; name[i]; i++) {
        name[i] = upperCase(name[i]);
    }
    gpBXAudio->SetSectionSongs(name);
    loadTrickDefs();
    cAppMan::TheAppMan->LoadStep = 8;
    OverlayMan = new ("OverlayNode", 0) cOverlayMan(kBucket_Overlays);
    if (roster->Mode == kGameModeLesson) {
        LessonMan = new ("LessonMan", 0) cLessonMan(&AI->BoarderLoad, kBucket_Lesson);
    } else {
        LessonMan = 0;
    }
    new ("ModelsNode", 0) cModelsObjNode(kBucket_Models);
    new ("SkyNode", 0) cSkyBoxObjNode(kBucket_Background);
    new ("TerrainNode", 0) cTerrainObjNode(kBucket_Background);
    LensFX = createLensFX(kBucket_Models, 0);
    new ("FogMan", 0) cFogObjMan(kBucket_Models);
    loadCrowdTextures();
    setHUDDetail(getHUDDetail(this));
    cApplication* app = cAppMan::TheAppMan;
    app->setBrightness(app->getBrightness());
    setSplitMode(getSplitMode());
    cAppMan::TheAppMan->LoadStep = 9;
    cAppMan::TheAppMan->closeCourseArchive();
    DebugMenu = new ("DebugMenu", MEMF_ZERO) cDebugMenu;
    finishInit();
    gpBXAudio->InGameLoad();
    cAppMan::TheAppMan->LoadStep = 10;
}
#endif

INCLUDE_ASM("main/game", _$_5cGame);
#ifdef SKIP_ASM
cGame::~cGame()
{
    cAppMan::TheAppMan->LoadStep = 0;
    while (!cAppMan::TheAppMan->GraphicsMan->IsRenderIdle()) {
    }
    gWorldTriggerManager->Reset();
    gpBXAudio->InGameDeInit();
    gpBXAudio->InGamePurge();
    delete Replay;
    LensFX = 0;
    delete OverlayMan;
    gMenuSystem.Font = 0;
    cAppMan::TheAppMan->TitleFont->purge();
    cAppMan::TheAppMan->MenuFont->purge();
    cAppMan::TheAppMan->GraphicsMan->PurgeTextures();
    cAppMan::TheAppMan->LoadStep = 1;
    cAppMan::TheAppMan->GraphicsMan->SetScreenClearColour(tRGB(0.0f, 0.0f, 0.0f));
    shutdownWorld(AIWorld);
    delete AIWorld;
    delete PreAI;
    AI->shutdown();
    delete AI;
    deleteViews();
    delete VideoStreamMan;
    SnowCache->purge();
    delete SnowCache;
    CourseConf = 0;
    WorldConf->func_00259028();
    delete WorldConf;
    WorldConf = 0;
    delete PostAI;
    unloadTrickDefs();
    delete LessonMan;
    delete ParticleMan;
    ParticleMan = 0;
    gBucketMan.purge();
    while (!cAppMan::TheAppMan->GraphicsMan->IsRenderIdle()) {
    }
    static_cast<cBlockMan*>(&gBlockMan)->purge();
    delete OverlapMan;
    cAppMan::TheAppMan->freeEffects();
    freeCourse(&gCourseData, 0);
    clearCrowdTextures();
    delete DebugMenu;
    static_cast<cPS2GraphicsMan*>(cAppMan::TheAppMan->GraphicsMan)->MinFlipWait = 1;
    gAnimBankMan.reset();
    gAnimBankMan.purge();
    cAppMan::TheAppMan->LoadStep = 2;
    cAppMan::TheAppMan->Game = 0;
}
#endif

INCLUDE_ASM("main/game", isPaused__5cGame);
#ifdef SKIP_ASM
bool cGame::isPaused()
{
    bool paused = false;
    if (AIPaused || gMenuSystem.isActive() || (Replay && Replay->isPauseAI()) || OverlayMan->isGamePaused()) {
        paused = true;
    }
    return paused;
}
#endif

INCLUDE_ASM("main/game", isPausedOrInMenu__5cGame);
#ifdef SKIP_ASM
bool cGame::isPausedOrInMenu()
{
    bool paused = false;
    if (AIPaused || gMenuSystem.isActive() || OverlayMan->isGamePaused()) {
        paused = true;
    }
    return paused;
}
#endif

INCLUDE_ASM("main/game", getHUDDetail__FP5cGame);
#ifdef SKIP_ASM
int getHUDDetail(cGame* game)
{
    return gGameData.getOptions()->Settings.HUDDetail;
}
#endif

INCLUDE_ASM("main/game", setHUDDetail__5cGamei);
#ifdef SKIP_ASM
void cGame::setHUDDetail(int value)
{
    if (value != gGameData.getOptions()->Settings.HUDDetail) {
        gGameData.getOptions()->Settings.HUDDetail = value;
        gGameData.HasUnsavedChanges = 1;
    }
}
#endif

INCLUDE_ASM("main/game", getSplitMode__5cGame);
#ifdef SKIP_ASM
bool cGame::getSplitMode()
{
    return gGameData.getOptions()->Settings.SplitMode != 0;
}
#endif

INCLUDE_ASM("main/game", setSplitMode__5cGameb);
#ifdef SKIP_ASM
void cGame::setSplitMode(bool value)
{
    SideBySide = !value;
    divideScreen(this);
    if (value != gGameData.getOptions()->Settings.SplitMode) {
        gGameData.getOptions()->Settings.SplitMode = value;
        gGameData.HasUnsavedChanges = 1;
    }
}
#endif

INCLUDE_ASM("main/game", isFocusRider__5cGamei);
#ifdef SKIP_ASM
bool cGame::isFocusRider(int id)
{
    cGame* game = cAppMan::TheAppMan->Game;
    if (game->Replay && game->Replay->isPlayback()) {
        for (int i = 0; i < cAppMan::TheAppMan->getGame()->AI->NumberOfRidersAllocated; i++) {
            if (cAppMan::TheAppMan->Game->Replay->isCameraTarget(cAppMan::TheAppMan->Game->getRider(i)) &&
                cAppMan::TheAppMan->Game->getRider(i)->AIIndex == id) {
                return true;
            }
        }
        return false;
    }
    int leader = 0;
    int bestRanking = 30000;
    for (int i = 0; i < NumViews; i++) {
        cBoarder* rider = getView(i)->Boarder;
        if (rider->RaceRanking < bestRanking) {
            leader = rider->AIIndex;
            bestRanking = rider->RaceRanking;
        }
    }
    return id == leader;
}
#endif

INCLUDE_ASM("main/game", restartCameras__5cGame);
#ifdef SKIP_ASM
void cGame::restartCameras()
{
    for (int i = 0; i < NumViews; i++) {
        getView(i)->Camera->restartView();
    }
}
#endif

#ifdef SKIP_ASM
// The component of v along the unit vector onto (after SSX 3's t4Vector::projectedOnto, which divides by onto's
// length). Written in place it changes the stack layout: 781 of the 808 instructions then differ.
static inline t3Vector projectedOnto(const t3Vector& v, const t3Vector& onto)
{
    return (v.Vector.X * onto.Vector.X + v.Vector.Y * onto.Vector.Y + v.Vector.Z * onto.Vector.Z) * onto;
}

// SSX 3's t4Matrix constructor: the arguments fill the matrix a column at a time.
static inline void setMatrix(t4Matrix& m, float m00, float m10, float m20, float m30, float m01, float m11, float m21,
                             float m31, float m02, float m12, float m22, float m32, float m03, float m13, float m23,
                             float m33)
{
    m.Rows[0].Vector.X = m00;
    m.Rows[1].Vector.X = m10;
    m.Rows[2].Vector.X = m20;
    m.Rows[3].Vector.X = m30;
    m.Rows[0].Vector.Y = m01;
    m.Rows[1].Vector.Y = m11;
    m.Rows[2].Vector.Y = m21;
    m.Rows[3].Vector.Y = m31;
    m.Rows[0].Vector.Z = m02;
    m.Rows[1].Vector.Z = m12;
    m.Rows[2].Vector.Z = m22;
    m.Rows[3].Vector.Z = m32;
    m.Rows[0].Vector.W = m03;
    m.Rows[1].Vector.W = m13;
    m.Rows[2].Vector.W = m23;
    m.Rows[3].Vector.W = m33;
}
#endif

INCLUDE_ASM("main/game", updateViews__5cGame);
#ifdef SKIP_ASM
// Fills in what each view draws with from its camera's shot: the place, the matrix into the camera's space and the
// field of view.
void cGame::updateViews()
{
    for (int i = 0; i < NumViews; i++) {
        const tCamShot* shot = Views[i].Camera->getSharedShot();
        // Where the camera looks: along -Y, turned by the pitch and the yaw.
        t3Vector forward(0.0f, -1.0f, 0.0f);
        t3Matrix rotation = t3Matrix::Identity;
        rotation.rotate(t3Vector(0.0f, 0.0f, 1.0f), -shot->Yaw - EA::Math::kPi / 2.0f);
        rotation.rotate(t3Vector(1.0f, 0.0f, 0.0f), shot->Pitch);
        forward = rotation * forward;

        // Up, with the roll, and made square to that. The two give the direction to the right.
        t3Vector up(0.0f, 0.0f, 1.0f);
        rotation.rotate(t3Vector(0.0f, 1.0f, 0.0f), shot->Roll);
        up = rotation * up;
        up = up - projectedOnto(up, forward);
        up = !up;
        t3Vector right;
        right = forward % up;

        // The matrix into the camera's space: moves the camera to the origin and turns the axes.
        t3Vector position = shot->Position;
        t4Matrix basis;
        setMatrix(basis, right.Vector.X, up.Vector.X, forward.Vector.X, 0.0f, right.Vector.Y, up.Vector.Y,
                  forward.Vector.Y, 0.0f, right.Vector.Z, up.Vector.Z, forward.Vector.Z, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
        t4Matrix translation;
        setMatrix(translation, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f,
                  -position.Vector.X, -position.Vector.Y, -position.Vector.Z, 1.0f);
        t4Matrix view = basis * translation;
        t4Matrix& matrix = view; // doesn't match without the reference
        matrix.transpose();
        Views[i].View.Matrix = matrix;
        // From 3.14 to 80 degrees.
        Views[i].View.HalfFieldOfView = bracket(0.054831136f, shot->FieldOfView * 0.5f, deg2rad(80.0f));
        Views[i].View.Position = t4Vector(shot->Position, 1.0f);
        Views[i].View.NearPlane = shot->NearPlane < 1.0f ? 1.0f : shot->NearPlane;
        Views[i].View.LastPicture = shot->LastPicture;
    }
}
#endif

INCLUDE_ASM("main/game", createViews__5cGame);
#ifdef SKIP_ASM
void cGame::createViews()
{
    if (AI->NumberOfPlayersAllocated >= 0) {
        if (AI->NumberOfPlayersAllocated < 2) {
            NumViews = 1;
        } else if (AI->NumberOfPlayersAllocated < 4) {
            NumViews = 2;
        }
    }
    UsualNumViews = NumViews;
    CamControl = new ("CamController", MEMF_ZERO) cCamControl(kBucket_Cameras);
    int last = -1;
    for (int i = 0; i < NumViews; i++) {
        Views[i].Camera = new ("Camera", MEMF_ZERO) cBxCamera;
        if (i == 0) {
            Views[0].Camera->setView(gGameData.Options.Settings.Cameras[0]);
        } else if (i == 1) {
            Views[1].Camera->setView(gGameData.Options.Settings.Cameras[1]);
        }
        addPlayerCamera(CamControl, Views[i].Camera);
        if (i < AI->NumberOfPlayersAllocated) {
            // The views go to the players in the order of their slots.
            int lowest = kNumPlayerSlots;
            cBoarder* rider;
            for (int j = 0; j < AI->NumberOfPlayersAllocated; j++) {
                int slot = gGameData.findSlot(AI->Players[j]->Entry->SlotId);
                if (slot < lowest && last < slot) {
                    rider = AI->Players[j];
                    lowest = slot;
                }
            }
            last = lowest;
            Views[i].Boarder = rider;
        } else if (i < AI->NumberOfRidersAllocated) {
            Views[i].Boarder = AI->Boarders[AI->NumberOfRidersAllocated - i - 1];
        } else {
            Views[i].Boarder = AI->Boarders[0];
        }
        Views[i].Boarder->ViewIndex = i;
        Views[i].Camera->setRider(Views[i].Boarder);
    }
    divideScreen(this);
}
#endif

INCLUDE_ASM("main/game", deleteViews__5cGame);
#ifdef SKIP_ASM
void cGame::deleteViews()
{
    for (int i = 0; i < NumViews; i++) {
        delete getView(i)->Camera;
    }
    delete CamControl;
}
#endif

INCLUDE_ASM("main/game", divideScreen__FP5cGame);
#ifdef SKIP_ASM
// Divides the screen between the views.
void divideScreen(cGame* game)
{
    int width = cAppMan::TheAppMan->GraphicsMan->GetScreenWidth();
    int height = cAppMan::TheAppMan->GraphicsMan->GetScreenHeight();
    switch (game->NumViews) {
        case 1:
            game->getView(0)->Window = tRect(0, 0, width, height);
            break;
        case 2:
            if (game->SideBySide) {
                game->getView(0)->Window = tRect(0, 0, width / 2 - 2, height);
                game->getView(1)->Window = tRect(width / 2 + 2, 0, width / 2 - 2, height);
            } else {
                game->getView(0)->Window = tRect(0, 0, width, height / 2 - 2);
                game->getView(1)->Window = tRect(0, height / 2 + 2, width, height / 2 - 2);
            }
            break;
    }
}
#endif

INCLUDE_ASM("main/game", resetViews__5cGame);
#ifdef SKIP_ASM
void cGame::resetViews()
{
    if (LeaderView > 0) {
        tGameView view = Views[0];
        Views[0] = Views[LeaderView];
        Views[LeaderView] = view;
    }
    for (int i = 0; i < NumViews; i++) {
        cBoarder* rider = AI->Boarders[0];
        if (i < AI->NumberOfPlayersAllocated) {
            rider = AI->Players[i];
        } else if (i < AI->NumberOfRidersAllocated) {
            rider = AI->Boarders[AI->NumberOfRidersAllocated - i - 1];
        }
        Views[i].Boarder->ViewIndex = i;
        Views[i].Camera->setRider(rider);
    }
    LeaderView = 0;
}
#endif

INCLUDE_ASM("main/game", getLeader__5cGame);
#ifdef SKIP_ASM
int cGame::getLeader()
{
    int leader = -1;
    if (gGameData.Roster.Mode == kGameModeCircuitShowoff || gGameData.Roster.Mode == kGameModePracticeShowoff) {
        float bestScore = 0.0f;
        for (int i = 0; i < NumViews; i++) {
            float score = getView(i)->Boarder->RiderMetrix.Totals.TotalPoints;
            if (bestScore < score || leader == -1) {
                bestScore = score;
                leader = i;
            }
        }
    } else {
        float bestTime = 0.0f;
        for (int i = 0; i < NumViews; i++) {
            float time = getView(i)->Boarder->FinishTime;
            if (time < bestTime || leader == -1) {
                bestTime = time;
                leader = i;
            }
        }
    }
    return leader;
}
#endif

INCLUDE_ASM("main/game", showLeaderFirst__5cGame);
#ifdef SKIP_ASM
void cGame::showLeaderFirst()
{
    LeaderView = 0;
    if (NumViews >= 2) {
        int leader = getLeader();
        if (leader > 0) {
            LeaderView = leader;
            tGameView view = Views[0];
            Views[0] = Views[leader];
            Views[LeaderView] = view;
        }
    }
}
#endif

INCLUDE_ASM("main/game", restart__5cGame);
#ifdef SKIP_ASM
void cGame::restart()
{
    resetViews();
    for (int i = 0; i < UsualNumViews; i++) {
        getView(i)->Camera->reset();
    }
    getView(0)->Camera->stopScript(1);
    holdPicture();
    if (Replay) {
        Replay->reset();
    }
    AI->restart();
    AIWorld->restartWorld();
    gWorldTriggerManager->Reset();
    gpBXAudio->RestartEvent();
    cAppMan::TheAppMan->Pads->flush();
    cGameData* gameData = &gGameData;
    tRaceRoster* roster = &gameData->Roster;
    if (roster->Mode == kGameModePracticeTimedRace) {
        gameData->Roster.TimeToBeat = gameData->getRecords(kRecordList_TimedRace, roster->Course)->Entries[0].Value;
    }
}
#endif

INCLUDE_ASM("main/game", restartRace__FP5cGame);
#ifdef SKIP_ASM
// 98.1%, see doc/problematic_functions.md
void restartRace(cGame* game)
{
    game->resetViews();
    for (int i = 0; i < game->UsualNumViews; i++) {
        game->getView(i)->Camera->reset();
    }
    game->getView(0)->Camera->stopScript(1);
    holdPicture();
    if (game->Replay) {
        game->Replay->reset();
    }
    if (game->LessonMan) {
        game->LessonMan->reset();
    }
    game->AI->restartRiders();
    game->AIWorld->restartWorld();
    gWorldTriggerManager->Reset();
    gpBXAudio->RestartEvent();
    cAppMan::TheAppMan->Pads->flush();
}
#endif

INCLUDE_ASM("main/game", finishInit__5cGame);
#ifdef SKIP_ASM
void cGame::finishInit()
{
    DebugMenu->func_00187AD0();
    AI->resetRace(1, 0);
    resetWorld(AIWorld);
    if (Replay) {
        gGameData.loadReplay();
        if (Replay->Loaded) {
            gAnimBankMan.loadMode(kAnimBanks_Race, 1, 0, 0);
        }
    }
}
#endif

INCLUDE_ASM("main/game", gainFocus__5cGame);
#ifdef SKIP_ASM
void cGame::gainFocus()
{
    cAppMan::TheAppMan->GraphicsMan->SetScreenClearColour(ClearColour);
    cAppMan::TheAppMan->GraphicsMan->UploadTextures();
    gWorldTriggerManager->Reset();
    gpBXAudio->InGameInit();
    if (Replay && Replay->Loaded) {
        OverlayMan->setPad(gGameData.ReplayPad);
        OverlayMan->showOverlay(kOverlayReplay, -1);
        OverlayMan->getReplayOverlay()->setState(1);
    }
    divideScreen(this);
    HasFocus = true;
    LastDrawTick = cAppMan::TheAppMan->TimerTick;
}
#endif

INCLUDE_ASM("main/game", loseFocus__5cGame);
#ifdef SKIP_ASM
int cGame::loseFocus()
{
    HasFocus = false;
    return 1;
}
#endif

INCLUDE_ASM("main/game", update__5cGame);
#ifdef SKIP_ASM
void cGame::update()
{
    if (IsLeaving) {
        if (HasStartedNextLoad) {
            return;
        }
        // The race is over: starts the loading screen for what comes next, once.
        cGameData* gameData = &gGameData;
        if (gameData->hasVideo()) {
            gameData->HasVideo = 0;
            cAppMan::getAppMan()->startLoadModule(new ("VideoLoad", MEMF_FROMTOP) cVideoLoadModule);
        } else if (gameData->IsReplayLoaded == 1) {
            cAppMan::getAppMan()->startLoadModule(new ("FELoad", MEMF_FROMTOP) cFELoadFromQuit(1));
        } else if (gameData->HasQuit == 1 || gameData->Roster.Mode == kGameModeLesson) {
            cAppMan::getAppMan()->startLoadModule(new ("FELoad", MEMF_FROMTOP) cFELoadFromQuit(0));
        } else if (gameData->HasNewRank == 1) {
            cAppMan::getAppMan()->startLoadModule(new ("FELoad", MEMF_FROMTOP) cRiderRankingLoad);
        } else if (gameData->HasNextEvent == 1) {
            if (gameData->countPlayers() == 1) {
                cAppMan::getAppMan()->startLoadModule(new ("FELoad", MEMF_FROMTOP) c1PTrackLoad);
            } else {
                cAppMan::getAppMan()->startLoadModule(new ("FELoad", MEMF_FROMTOP) c2PTrackLoad);
            }
        } else if (gameData->Roster.Mode == kGameModePracticeFreeride) {
            cAppMan::getAppMan()->startLoadModule(new ("FELoad", MEMF_FROMTOP) cFELoadFromQuit(0));
        } else if (gameData->countPlayers() == 1) {
            cAppMan::getAppMan()->startLoadModule(new ("FELoad", MEMF_FROMTOP) c1PFELoad);
        } else {
            cAppMan::getAppMan()->startLoadModule(new ("FELoad", MEMF_FROMTOP) c2PFELoad);
        }
        HasStartedNextLoad = true;
    } else {
        cAppMan::TheAppMan->TransitionMan->update();
        if (OnlyUpdateCameras) {
            updateCameras();
        } else {
            updateGame();
        }
    }
}
#endif

INCLUDE_ASM("main/game", render__5cGame);
#ifdef SKIP_ASM
int cGame::render()
{
    if (!cAppMan::TheAppMan->GraphicsMan->IsRenderReady()) {
        return 0;
    }
    if (!IsLeaving) {
        cAppMan::TheAppMan->TransitionMan->renderFade();
        renderGame(this);
        gpBXAudio->UpdateAudio(1, UpdatesSinceAudio / kUpdatesPerSecond);
        gWorldTriggerManager->Update();
        UpdatesSinceAudio = 0;
    } else {
        // The race is being left: a black screen until the loading screen is there.
        cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
        graphics->SetViewportWindow(0.0f, 0.0f, graphics->GetScreenWidth(), graphics->GetScreenHeight());
        graphics->SetViewportOrthographic(0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1000.0f);
        graphics->IdentityView();
        graphics->SetPixelTest(GM_DEPTHTEST_ALWAYS, GM_ALPHATEST_NONE, 0.08f);
        graphics->SetDrawLayer(DRAW_LAYER_BLACK_SCREEN);
        gShapeRenderer.Depth = 0.01f;
        graphics->SetBlendMode(GM_BLEND_ALPHA);
        graphics->SetTexture(-1, 0);
        gShapeRenderer.setColour(tRGB(0.0f, 0.0f, 0.0f));
        gShapeRenderer.drawRect(0.0f, 0.0f, 1.0f, 1.0f);
        graphics->DrawFrame();
        gpBXAudio->UpdateAudio(1, UpdatesSinceAudio / kUpdatesPerSecond);
        UpdatesSinceAudio = 0;
    }
    return 1;
}
#endif

INCLUDE_ASM("main/game", getCamera__Fi);
#ifdef SKIP_ASM
cBxCamera* getCamera(int id)
{
    cGame* game = cAppMan::TheAppMan->Game;
    if (id < game->UsualNumViews) {
        return game->getView(id)->Camera;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/game", getRider__5cGamei);
#ifdef SKIP_ASM
cBoarder* cGame::getRider(int index)
{
    return AI->Boarders[index];
}
#endif

INCLUDE_ASM("main/game", updateBuckets__5cGame);
#ifdef SKIP_ASM
void cGame::updateBuckets()
{
    if (isPaused()) {
        for (int i = 0; i < 3; i++) {
            gBucketMan.updateBucket(kPausedUpdateBuckets[i]);
        }
    } else {
        for (int i = 0; i < 11; i++) {
            gBucketMan.updateBucket(kUpdateBuckets[i]);
        }
        for (int i = 0; i < 1; i++) {
            gBucketMan.mergeBucket(kMergeBuckets[i]);
        }
        gBucketMan.updateBucket(kBucket_Overlays);
    }
}
#endif

INCLUDE_ASM("main/game", canPause__5cGame);
#ifdef SKIP_ASM
bool cGame::canPause()
{
    if (OverlayMan->isInputBlocked()) {
        return false;
    }
    tAIState state = AI->CurrentAIState;
    if (state == AIS_PreRace) {
        return false;
    }
    if (state == AIS_LoadLesson) {
        return false;
    }
    if (state == AIS_EndRace) {
        if (Replay && Replay->isPlayback()) {
            return true;
        }
        return false;
    }
    return true;
}
#endif

INCLUDE_ASM("main/game", updateGame__5cGame);
#ifdef SKIP_ASM
// 98.9%, see doc/problematic_functions.md
void cGame::updateGame()
{
    if (Replay) {
        Replay->update();
    }
    updateBuckets();
    if (gMenuSystem.isActive()) {
        gMenuSystem.input();
    } else if (canPause()) {
        // Opens the pause menu, or that of the replay, when a player presses start or their pad is pulled out.
        bool isUnplugged = false;
        int pad = 0;
        if (!Replay || !Replay->Loaded) {
            for (int i = 0; i < AI->NumberOfPlayersAllocated; i++) {
                if (!AI->Players[i]->Input->Pad->isConnected()) {
                    pad = AI->Players[i]->Entry->SlotId;
                    isUnplugged = true;
                    break;
                }
            }
        }
        if (isUnplugged || (cAppMan::TheAppMan->Pads->findKey(&pad) == KEY_ENTER && AI->isPadInUse(pad))) {
            if (cAppMan::TheAppMan->Game->OverlayMan->getReplayOverlay()->Flags) {
                if (!isUnplugged || (cAppMan::TheAppMan->Pads->findKey(&pad) == KEY_ENTER && AI->isPadInUse(pad))) {
                    cAppMan::TheAppMan->Game->OverlayMan->getReplayOverlay()->openMenu(pad);
                }
            } else {
                gMenuSystem.setActivePad(pad);
                OverlayMan->setPad(pad);
                if (gMenuSystem.MenuDepth) {
                    gMenuSystem.activate(1);
                } else {
                    OverlayMan->showOverlay(kOverlayPauseMenu, -1);
                }
            }
        }
    }
    gBucketMan.updateBucket(kBucket_Cameras);
    updateViews();
    UpdatesSinceAudio++;
}
#endif

INCLUDE_ASM("main/game", updateCameras__5cGame);
#ifdef SKIP_ASM
void cGame::updateCameras()
{
    gBucketMan.updateBucket(kBucket_Cameras);
    updateViews();
    UpdatesSinceAudio++;
}
#endif

INCLUDE_ASM("main/game", resetViewAndDepth__Fv);
#ifdef SKIP_ASM
void resetViewAndDepth()
{
    cAppMan::TheAppMan->GraphicsMan->IdentityView();
    gShapeRenderer.Depth = 0.002f;
}
#endif

INCLUDE_ASM("main/game", _GLOBAL_$I$__5cGame);

INCLUDE_ASM("main/game", render__16cVideoLoadModule);

INCLUDE_ASM("main/game", update__16cVideoLoadModule);

INCLUDE_ASM("main/game", onShow__16cVideoLoadModule);

INCLUDE_ASM("main/game", loseFocus__16cVideoLoadModule);

INCLUDE_ASM("main/game", continueLoad__16cVideoLoadModule);

INCLUDE_ASM("main/game", load__16cVideoLoadModule);

INCLUDE_ASM("main/game", _$_16cVideoLoadModule);

INCLUDE_RODATA("main/game", _vt$16cVideoLoadModule);

INCLUDE_RODATA("main/game", _vt$5cGame);

INCLUDE_ASM("main/game", __tf16cVideoLoadModule);

INCLUDE_ASM("main/game", setColour__9c2DRenderRC4tRGB);

INCLUDE_ASM("main/game", func_00181A58__Fv);

INCLUDE_ASM("main/game", func_00181A60__Fv);

INCLUDE_ASM("main/game", __tf21cReplayEndRaceHandler);

INCLUDE_ASM("main/game", func_00181AB8__Fv);

INCLUDE_ASM("main/game", func_00181AC0__Fv);

INCLUDE_ASM("main/game", func_00181AC8__Fv);

INCLUDE_ASM("main/game", func_00181AD0);

INCLUDE_ASM("main/game", func_00181B20__Fv);

INCLUDE_ASM("main/game", func_00181B28);

INCLUDE_ASM("main/game", getCamControl__5cGame);

INCLUDE_ASM("main/game", getViewMatrix__5cGamei);

INCLUDE_ASM("main/game", toView__5cGameRC8t3Vectori);

INCLUDE_ASM("main/game", getViewMatrix__5cGame);

INCLUDE_ASM("main/game", getRenderViewMatrix__5cGamei);

INCLUDE_ASM("main/game", getViewCamera__5cGame);

INCLUDE_ASM("main/game", getViewCamera__5cGamei);

INCLUDE_ASM("main/game", getHalfFieldOfView__5cGame);

INCLUDE_ASM("main/game", getHalfFieldOfView__5cGamei);

INCLUDE_ASM("main/game", setLastPicture__5cGamef);

INCLUDE_ASM("main/game", getLastPicture__5cGame);

INCLUDE_ASM("main/game", getNearPlane__5cGame);

INCLUDE_ASM("main/game", getCurrentRenderView__5cGame);

INCLUDE_ASM("main/game", getRenderView__5cGamei);

INCLUDE_ASM("main/game", setSideBySide__5cGameb);

INCLUDE_ASM("main/game", getCurrentRenderViewNum__5cGame);

INCLUDE_ASM("main/game", getViewRider__5cGamei);

INCLUDE_ASM("main/game", getViewRider__5cGame);

INCLUDE_ASM("main/game", getCurrentView__5cGame);

INCLUDE_ASM("main/game", getView__5cGamei);

INCLUDE_ASM("main/game", restoreViews__5cGame);

INCLUDE_ASM("main/game", useOneView__5cGame);

INCLUDE_ASM("main/game", getUsualNumViews__5cGame);

INCLUDE_ASM("main/game", getNumGameView__5cGame);

INCLUDE_ASM("main/game", getMenuFont__5cGame);

INCLUDE_ASM("main/game", getTitleFont__5cGame);

INCLUDE_ASM("main/game", stopCamerasOnly__5cGame);

INCLUDE_ASM("main/game", startCamerasOnly__5cGame);

INCLUDE_ASM("main/game", getLeaderView__5cGame);

INCLUDE_ASM("main/game", getSnowDensity__5cGame);

INCLUDE_ASM("main/game", isSnowing__5cGame);

INCLUDE_ASM("main/game", setPaused__5cGameb);

INCLUDE_ASM("main/game", getCourseIndex__5cGame);

INCLUDE_ASM("main/game", isRunning__5cGame);

INCLUDE_ASM("main/game", __tf5cGame);

INCLUDE_ASM("main/game", _$_11cLoadModule);

INCLUDE_RODATA("main/game", D_00386EF0);

INCLUDE_ASM("main/game", __tf11cLoadModule);

INCLUDE_ASM("main/game", _$_11cGameModule);

INCLUDE_ASM("main/game", __tf11cGameModule);

INCLUDE_ASM("main/game", func_00181F18);

INCLUDE_ASM("main/game", func_00181F50);

INCLUDE_ASM("main/game", func_00181F80);

INCLUDE_ASM("main/game", func_00181FB0);

INCLUDE_RODATA("main/game", _vt$11cLoadModule);

INCLUDE_RODATA("main/game", _vt$11cGameModule);

INCLUDE_ASM("main/game", __tf10cGameState);

INCLUDE_ASM("main/game", setColour__9c2DRenderfff);

INCLUDE_ASM("main/game", onShow__11cLoadModule);

INCLUDE_ASM("main/game", gainFocus__11cGameModule);

INCLUDE_ASM("main/game", func_00182070);

// After the functions, for the match: the static initialiser is named after the first global of the file.
// The buckets of each pass, in tBucket's numbers (bx/bxobjnode.h): first the scenery, the effects and the scripted
// objects, then the lesson, the riders' control and the riders. 4 and 10 stay empty in a race.
int kUpdateBuckets[11] = { 0, 1, 2, 3, 5, 6, 7, 8, 4, 10, 11 };
int kPausedUpdateBuckets[3] = { 8, 10, 12 };
int kMergeBuckets[1] = { 3 };
