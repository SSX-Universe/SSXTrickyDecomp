#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "game.h"
#include "gamedelete.h"
#include "main/game.h" // first: retail's name strings have cGameState before the rider's classes
#include "main/loadmodules.h"
#include "ai/ai.h"
#include "ai/player.h"
#include "camera/bxcamera.h"
#include "ai/aiworld.h"
#include "ai/animbank.h"
#include "bx/blockman.h"
#include "bx/bxutil.h"
#include "bx/appman.h"
#include "bx/bxobjnode.h"
#include "camera/camcontrol.h"
#include "main/gamedata.h"
#include "math/eamath.h"
#include "math/matrix3.h"
#include "main/lessonman.h"
#include "object/objnodes.h"
#include "render/font.h"
#include "render/ps2graphicsman.h"
#include "render/fogman.h"
#include "render/unknown337fe8.h"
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
#include "ui/overlaycolours.h"
#include "ui/overlaydefaults.h"
// Descriptive name: The draw buckets in the order they are updated (11 entries).
extern int kUpdateBuckets[11];
// Descriptive name: The buckets the game updates while it is paused.
extern int kPausedUpdateBuckets[3];
// Descriptive name: The buckets the game merges.
extern int kMergeBuckets[1];

extern int D_0032CA40; // gGameData.Options.Unknown16A8
extern int D_0032CA18; // gGameData.Options.Unknown1680
extern float D_00337FF8; // gShapeRenderer.Unknown10
extern int D_0032E5EC; // gGameData.Slots
extern int D_0032CA38; // gGameData.Options.Unknown16A0
extern int D_0032CA3C;
void func_001782A8(void* control, void* camera);
void loadTrickDefs();
void unloadTrickDefs();
void* createLensFX(int count, int flags);
void loadCrowdTextures();
int checkAllClasses();
void loadCourse(cCourseData* obj, int course);
void clearCrowdTextures();
void func_001C72E8(cGame* game);
void freeCourse(cCourseData* obj, int arg);

class cVideoLoadModule : public cLoadModule {
public:
    virtual ~cVideoLoadModule() {}
    virtual void unknownSlot1() {}
    virtual int unknownSlot2() { return 1; }
    virtual int unknownSlot3() { return 1; }
    // Descriptive name: what the loading screen does as it is first shown.
    virtual void onShow() {}
    virtual void unknownSlot5() {}
    virtual void unknownSlot6() {}
};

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
    Unknown0C = false;
    gGameData.Unknown3708 = 0;
}
#endif

INCLUDE_ASM("main/game", Init__5cGame);
#ifdef SKIP_ASM
// The blocks of the fixed-size allocator for the game's memory.
static const tBlockPoolDesc blockPools[12] = {
    {10, 0x20}, {200, 0x30}, {100, 0x40}, {100, 0x80}, {100, 0x100}, {100, 0x200},
    {192, 0x400}, {60, 0x580}, {40, 0x800}, {1, 0x1000}, {1, 0x2000}, {1, 0x4000},
};

// Descriptive name: a letter in upper case.
static inline char upperCase(char c)
{
    if (c >= 'a' && c <= 'z') {
        return c - 0x20;
    }
    return c;
}

// 99.6%, see doc/problematic_functions.md
// Loads a race: makes the game's managers, its views, its fonts and overlays. Unknown08 counts the steps.
void cGame::Init()
{
    cAppMan::TheAppMan->LoadStep = 0;
    cAppMan::TheAppMan->Game = this;
    cGameData* table = &gGameData;
    tRaceRoster* roster = &table->Roster;
    gPatchTessellator.UploadProgramChainB();
    cAppMan::TheAppMan->GraphicsMan->InitTextures(0);
    cAppMan::TheAppMan->LoadStep = 1;
    cAppMan::TheAppMan->Pads->GetPad(0)->setMotorsOn(table->getOptions()->Player1Vibration != 0);
    cAppMan::TheAppMan->Pads->GetPad(1)->setMotorsOn(table->getOptions()->Player2Vibration != 0);
    LeaderView = 0;
    Unknown48 = false;
    FrameRate = -1.0f;
    seedAIRandom(roster->Unknown328);
    Unknown54 = false;
    cAppMan::TheAppMan->LoadStep = 2;
    Unknown58 = false;
    Unknown50 = 0;
    static_cast<cBlockMan*>(&gBlockMan)->init(12, blockPools);
    gBucketMan.init(14);
    gBucketMan.setsortflag(3);
    gAnimBankMan.init(1500000);
    AIWorld = new ("AIWorld", 0x80000000) cAIWorld(2);
    AI = new ("AI", 0x80000000) cAI(7);
    PreAI = new ("PREAI", 0x80000000) cPreAI(5);
    int humans = 0;
    int count = table->Roster.Count;
    for (int i = 0; i < count; i++) {
        if (roster->Entries[i].SlotId >= 0) {
            humans++;
        }
    }
    if (roster->Mode != 6) {
        Replay = new ("ReplayMan", 0x80000000) cReplay(roster->Count, humans, 4);
    } else {
        Replay = 0;
    }
    SnowCache = new ("SnowCache", 0x80000000) cAIUnknown24;
    SnowCache->initSurfaces();
    OverlapMan = new ("OverlapMan", 0x80000000) cOverlapMan;
    CourseIndex = cAppMan::TheAppMan->Unknown64.findId(roster->Course);
    cAppMan::TheAppMan->LoadStep = 3;
    WorldConf = new ("WorldConf", 0x80000000) cWorldConf;
    WorldConf->initConfigs();
    CourseConf = &WorldConf->Configs[bracket(0, gGameData.Roster.Course, 12)];
    ClearColour = tRGB(CourseConf->ScreenColour[0] / 255.0f, CourseConf->ScreenColour[1] / 255.0f,
                     CourseConf->ScreenColour[2] / 255.0f);
    func_00115DB8(AIWorld);
    AI->init();
    Unknown29C = false;
    createViews();
    cAppMan::TheAppMan->LoadStep = 4;
    cAppMan::TheAppMan->loadEffects();
    VideoStreamMan = new ("VideoStreamMan", 0) cVideoStreamMan(2);
    VideoStreamMan->CreateVideoStream(0x80, 0x40);
    PostAI = new ("PostAI", 0) cPostAI(11);
    ParticleMan = new ("PowerFX Particles", 0) cParticleMan(2);
    if (roster->Mode == 2 || roster->Mode == 4 || AI->getNumPlayers() >= 2 || AI->NumberOfRidersAllocated >= 3) {
        IsSnowing = false;
    } else {
        IsSnowing = frand(0.0f, 1.0f) < CourseConf->SnowChance;
    }
    cSnowFallMan* snow = new ("SnowFallMan", 0) cSnowFallMan(2);
    SnowDensity = frand(0.0f, 1.0f) * 0.15f + 0.05f;
    snow->setDensity(SnowDensity);
    float slow = 5.0f + frand(0.0f, 1.0f);
    snow->setRange(slow, 7.0f - frand(0.0f, 1.0f));
    cAppMan::TheAppMan->LoadStep = 5;
    cAppMan::TheAppMan->TitleFont->loadFont("data/fonts/title.sfn", 0);
    cAppMan::TheAppMan->TitleFont->ScaleY = 1.3f;
    cAppMan::TheAppMan->TitleFont->ScaleX = 1.4f;
    cAppMan::TheAppMan->MenuFont->loadFont("data/fonts/menu.sfn", 0);
    cAppMan::TheAppMan->MenuFont->ScaleX = 1.8f;
    cAppMan::TheAppMan->MenuFont->ScaleY = 1.4f;
    gMenuSystem.init();
    gMenuSystem.Font = cAppMan::TheAppMan->MenuFont;
    cAppMan::TheAppMan->func_0017B848(CourseIndex);
    cAppMan::TheAppMan->LoadStep = 6;
    loadCourse(&gCourseData, CourseIndex);
    checkAllClasses();
    cAppMan::TheAppMan->LoadStep = 7;
    char name[0x40];
    libc__strcpy_newlib_(name, getModelEntryName(&cAppMan::TheAppMan->Unknown64, CourseIndex));
    for (int i = 0; name[i]; i++) {
        name[i] = upperCase(name[i]);
    }
    gpBXAudio->SetSectionSongs(name);
    loadTrickDefs();
    cAppMan::TheAppMan->LoadStep = 8;
    OverlayMan = new ("OverlayNode", 0) cOverlayMan(12);
    if (roster->Mode == 6) {
        LessonMan = new ("LessonMan", 0) cLessonMan(&AI->Unknown124, 6);
    } else {
        LessonMan = 0;
    }
    new ("ModelsNode", 0) cModelsObjNode(1);
    new ("SkyNode", 0) cSkyBoxObjNode(0);
    new ("TerrainNode", 0) cTerrainObjNode(0);
    Unknown3C = createLensFX(1, 0);
    new ("FogMan", 0) cFogObjMan(1);
    loadCrowdTextures();
    func_0017F168(func_0017F158(this));
    cApplication* app = cAppMan::TheAppMan;
    app->setBrightness(app->func_0017B970());
    setSplitMode(getSplitMode());
    cAppMan::TheAppMan->LoadStep = 9;
    cAppMan::TheAppMan->func_0017C2E0();
    DebugMenu = new ("DebugMenu", 0x80000000) cDebugMenu;
    func_00180C70();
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
    Unknown3C = 0;
    delete OverlayMan;
    gMenuSystem.Font = 0;
    cAppMan::TheAppMan->TitleFont->purge();
    cAppMan::TheAppMan->MenuFont->purge();
    cAppMan::TheAppMan->GraphicsMan->PurgeTextures();
    cAppMan::TheAppMan->LoadStep = 1;
    cAppMan::TheAppMan->GraphicsMan->SetScreenClearColour(tRGB(0.0f, 0.0f, 0.0f));
    func_00115DE8(AIWorld);
    delete AIWorld;
    delete PreAI;
    AI->shutdown();
    delete AI;
    deleteViews();
    delete VideoStreamMan;
    SnowCache->func_002575B0();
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
    if (Unknown48 || gMenuSystem.isActive() || (Replay && Replay->isPauseAI()) || OverlayMan->isGamePaused()) {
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
    if (Unknown48 || gMenuSystem.isActive() || OverlayMan->isGamePaused()) {
        paused = true;
    }
    return paused;
}
#endif

INCLUDE_ASM("main/game", func_0017F158__FP5cGame);
#ifdef SKIP_ASM
int func_0017F158(cGame* game)
{
    return gGameData.getOptions()->Unknown16A8;
}
#endif

INCLUDE_ASM("main/game", func_0017F168__5cGamei);
#ifdef SKIP_ASM
void cGame::func_0017F168(int value)
{
    if (value != gGameData.getOptions()->Unknown16A8) {
        gGameData.getOptions()->Unknown16A8 = value;
        gGameData.HasUnsavedChanges = 1;
    }
}
#endif

INCLUDE_ASM("main/game", getSplitMode__5cGame);
#ifdef SKIP_ASM
bool cGame::getSplitMode()
{
    return gGameData.getOptions()->Unknown1680 != 0;
}
#endif

INCLUDE_ASM("main/game", setSplitMode__5cGameb);
#ifdef SKIP_ASM
void cGame::setSplitMode(bool value)
{
    Unknown29C = !value;
    divideScreen(this);
    if (value != gGameData.getOptions()->Unknown1680) {
        gGameData.getOptions()->Unknown1680 = value;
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
        for (int i = 0; i < cAppMan::TheAppMan->Game->AI->NumberOfRidersAllocated; i++) {
            if (cAppMan::TheAppMan->Game->Replay->isCameraTarget(cAppMan::TheAppMan->Game->getRider(i)) &&
                cAppMan::TheAppMan->Game->getRider(i)->AIIndex == id) {
                return true;
            }
        }
        return false;
    }
    int best = 0;
    int bestValue = 30000;
    for (int i = 0; i < NumViews; i++) {
        cBoarder* rider = getView(i)->Boarder;
        if (rider->RaceRanking < bestValue) {
            best = rider->AIIndex;
            bestValue = rider->RaceRanking;
        }
    }
    return id == best;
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
        t3Vector forward(0.0f, -1.0f, 0.0f);
        t3Matrix rotation = t3Matrix::Identity;
        rotation.rotate(t3Vector(0.0f, 0.0f, 1.0f), -shot->Yaw - 1.5707964f);
        rotation.rotate(t3Vector(1.0f, 0.0f, 0.0f), shot->Pitch);
        forward = rotation * forward;

        t3Vector up(0.0f, 0.0f, 1.0f);
        rotation.rotate(t3Vector(0.0f, 1.0f, 0.0f), shot->Roll);
        up = rotation * up;
        up = up - projectedOnto(up, forward);
        up = !up;
        t3Vector right;
        right = forward % up;

        t3Vector position = shot->Position;
        t4Matrix basis;
        setMatrix(basis, right.Vector.X, up.Vector.X, forward.Vector.X, 0.0f, right.Vector.Y, up.Vector.Y,
                  forward.Vector.Y, 0.0f, right.Vector.Z, up.Vector.Z, forward.Vector.Z, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
        t4Matrix translation;
        setMatrix(translation, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f,
                  -position.Vector.X, -position.Vector.Y, -position.Vector.Z, 1.0f);
        t4Matrix view = basis * translation;
        t4Matrix& matrix = view; // retail reads three of the rows back through this address, not from the stack
        matrix.transpose();
        Views[i].View.Matrix = matrix;
        Views[i].View.Unknown50 = bracket(0.054831136f, shot->Unknown18 * 0.5f, 1.3962634f);
        Views[i].View.Position = t4Vector(shot->Position, 1.0f);
        Views[i].View.Unknown54 = shot->NearPlane < 1.0f ? 1.0f : shot->NearPlane;
        Views[i].View.Unknown58 = shot->Brightness;
    }
}
#endif

INCLUDE_ASM("main/game", createViews__5cGame);
#ifdef SKIP_ASM
void cGame::createViews()
{
    if (AI->getNumPlayers() >= 0) {
        if (AI->getNumPlayers() < 2) {
            NumViews = 1;
        } else if (AI->getNumPlayers() < 4) {
            NumViews = 2;
        }
    }
    Unknown294 = NumViews;
    CamControl = new ("CamController", 0x80000000) cCamControl(9);
    int last = -1;
    for (int i = 0; i < NumViews; i++) {
        Views[i].Camera = new ("Camera", 0x80000000) cBxCamera;
        if (i == 0) {
            Views[0].Camera->setView(D_0032CA38);
        } else if (i == 1) {
            Views[1].Camera->setView(D_0032CA3C);
        }
        func_001782A8(CamControl, Views[i].Camera);
        if (i < AI->getNumPlayers()) {
            int lowest = 4;
            cBoarder* rider;
            // getNumPlayers() here would cost the match (98.2%).
            for (int j = 0; j < AI->NumberOfPlayersAllocated; j++) {
                int place = gGameData.findSlot(AI->Players[j]->Entry->SlotId);
                if (place < lowest && last < place) {
                    rider = AI->Players[j];
                    lowest = place;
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
            if (game->Unknown29C) {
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
        if (i < AI->getNumPlayers()) {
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
    if (D_0032DE8C == 5 || D_0032DE8C == 3) {
        float best = 0.0f;
        for (int i = 0; i < NumViews; i++) {
            float score = getView(i)->Boarder->RiderMetrix.Totals.TotalPoints;
            if (best < score || leader == -1) {
                best = score;
                leader = i;
            }
        }
    } else {
        float best = 0.0f;
        for (int i = 0; i < NumViews; i++) {
            float value = getView(i)->Boarder->FinishTime;
            if (value < best || leader == -1) {
                best = value;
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
    for (int i = 0; i < Unknown294; i++) {
        getView(i)->Camera->reset();
    }
    getView(0)->Camera->stopScript(1);
    startBlack();
    if (Replay) {
        Replay->reset();
    }
    AI->restart();
    AIWorld->restartWorld();
    gWorldTriggerManager->Reset();
    gpBXAudio->RestartEvent();
    cAppMan::TheAppMan->Pads->flush();
    cGameData* table = &gGameData;
    tRaceRoster* roster = &table->Roster;
    if (roster->Mode == 7) {
        table->Roster.TimeToBeat = table->getRecords(2, roster->Course)->Entries[0].Value;
    }
}
#endif

INCLUDE_ASM("main/game", restartRace__FP5cGame);
#ifdef SKIP_ASM
// 98.1%, see doc/problematic_functions.md
void restartRace(cGame* game)
{
    game->resetViews();
    for (int i = 0; i < game->Unknown294; i++) {
        game->getView(i)->Camera->reset();
    }
    game->getView(0)->Camera->stopScript(1);
    startBlack();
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

INCLUDE_ASM("main/game", func_00180C70__5cGame);
#ifdef SKIP_ASM
void cGame::func_00180C70()
{
    DebugMenu->func_00187AD0();
    AI->func_00111108(1, 0);
    resetWorld(AIWorld);
    if (Replay) {
        gGameData.loadReplay();
        if (Replay->Loaded) {
            gAnimBankMan.loadMode(1, 1, 0, 0);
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
        OverlayMan->setPad(D_0032E5EC);
        OverlayMan->showOverlay(9, -1);
        OverlayMan->getReplayOverlay()->setState(1);
    }
    divideScreen(this);
    Unknown0C = true;
    Unknown6C = cAppMan::TheAppMan->TimerTick;
}
#endif

INCLUDE_ASM("main/game", unknownSlot2__5cGame);
#ifdef SKIP_ASM
int cGame::unknownSlot2()
{
    Unknown0C = false;
    return 1;
}
#endif

INCLUDE_ASM("main/game", unknownSlot5__5cGame);
#ifdef SKIP_ASM
void cGame::unknownSlot5()
{
    if (Unknown54) {
        if (Unknown58) {
            return;
        }
        cGameData* table = &gGameData;
        if (reinterpret_cast<tRiderSetup*>(table)->func_00163F08()) {
            table->Unknown0004 = 0;
            cAppMan::getAppMan()->startLoadModule(new ("VideoLoad", 0x10) cVideoLoadModule);
        } else if (table->Unknown3710 == 1) {
            cAppMan::getAppMan()->startLoadModule(new ("FELoad", 0x10) cFELoadFromQuit(1));
        } else if (table->Unknown3704 == 1 || table->Roster.Mode == 6) {
            cAppMan::getAppMan()->startLoadModule(new ("FELoad", 0x10) cFELoadFromQuit(0));
        } else if (table->Unknown370C == 1) {
            cAppMan::getAppMan()->startLoadModule(new ("FELoad", 0x10) cRiderRankingLoad);
        } else if (table->Unknown3708 == 1) {
            if (table->countPlayers() == 1) {
                cAppMan::getAppMan()->startLoadModule(new ("FELoad", 0x10) c1PTrackLoad);
            } else {
                cAppMan::getAppMan()->startLoadModule(new ("FELoad", 0x10) c2PTrackLoad);
            }
        } else if (table->Roster.Mode == 1) {
            cAppMan::getAppMan()->startLoadModule(new ("FELoad", 0x10) cFELoadFromQuit(0));
        } else if (table->countPlayers() == 1) {
            cAppMan::getAppMan()->startLoadModule(new ("FELoad", 0x10) c1PFELoad);
        } else {
            cAppMan::getAppMan()->startLoadModule(new ("FELoad", 0x10) c2PFELoad);
        }
        Unknown58 = true;
    } else {
        cAppMan::TheAppMan->Unknown72C->update();
        if (Unknown4C) {
            updateCameras();
        } else {
            update();
        }
    }
}
#endif

INCLUDE_ASM("main/game", unknownSlot6__5cGame);
#ifdef SKIP_ASM
int cGame::unknownSlot6()
{
    if (!cAppMan::TheAppMan->GraphicsMan->IsRenderReady()) {
        return 0;
    }
    if (!Unknown54) {
        cAppMan::TheAppMan->Unknown72C->renderFade();
        func_001C72E8(this);
        gpBXAudio->func_0020EE58(1, Unknown50 / 60.0f);
        gWorldTriggerManager->Update();
        Unknown50 = 0;
    } else {
        cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
        graphics->SetViewportWindow(0.0f, 0.0f, graphics->GetScreenWidth(), graphics->GetScreenHeight());
        graphics->SetViewportOrthographic(0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1000.0f);
        graphics->IdentityView();
        graphics->SetPixelTest(2, 0, 0.08f);
        graphics->SetDrawLayer(6);
        gShapeRenderer.Unknown10 = 0.01f;
        graphics->SetBlendMode(3);
        graphics->SetTexture(-1, 0);
        gShapeRenderer.setColour(tRGB(0.0f, 0.0f, 0.0f));
        gShapeRenderer.drawRect(0.0f, 0.0f, 1.0f, 1.0f);
        graphics->DrawFrame();
        gpBXAudio->func_0020EE58(1, Unknown50 / 60.0f);
        Unknown50 = 0;
    }
    return 1;
}
#endif

INCLUDE_ASM("main/game", getCamera__Fi);
#ifdef SKIP_ASM
cBxCamera* getCamera(int id)
{
    cGame* game = cAppMan::TheAppMan->Game;
    if (id < game->Unknown294) {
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
        gBucketMan.updateBucket(12);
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

INCLUDE_ASM("main/game", update__5cGame);
#ifdef SKIP_ASM
// 98.9%, see doc/problematic_functions.md
void cGame::update()
{
    if (Replay) {
        Replay->update();
    }
    updateBuckets();
    if (gMenuSystem.isActive()) {
        gMenuSystem.input();
    } else if (canPause()) {
        bool found = false;
        int pad = 0;
        if (!Replay || !Replay->Loaded) {
            for (int i = 0; i < AI->getNumPlayers(); i++) {
                if (!AI->Players[i]->Input->Pad->Unknown04) {
                    pad = AI->Players[i]->Entry->SlotId;
                    found = true;
                    break;
                }
            }
        }
        if (found || (cAppMan::TheAppMan->Pads->findKey(&pad) == 0xD && AI->isPadInUse(pad))) {
            if (cAppMan::TheAppMan->Game->OverlayMan->getReplayOverlay()->Flags) {
                if (!found || (cAppMan::TheAppMan->Pads->findKey(&pad) == 0xD && AI->isPadInUse(pad))) {
                    cAppMan::TheAppMan->Game->OverlayMan->getReplayOverlay()->func_001EFDB0(pad);
                }
            } else {
                gMenuSystem.setActivePad(pad);
                OverlayMan->setPad(pad);
                if (gMenuSystem.MenuDepth) {
                    gMenuSystem.activate(1);
                } else {
                    OverlayMan->showOverlay(6, -1);
                }
            }
        }
    }
    gBucketMan.updateBucket(9);
    updateViews();
    Unknown50++;
}
#endif

INCLUDE_ASM("main/game", updateCameras__5cGame);
#ifdef SKIP_ASM
void cGame::updateCameras()
{
    gBucketMan.updateBucket(9);
    updateViews();
    Unknown50++;
}
#endif

INCLUDE_ASM("main/game", func_001818C0__Fv);
#ifdef SKIP_ASM
void func_001818C0()
{
    cAppMan::TheAppMan->GraphicsMan->IdentityView();
    D_00337FF8 = 0.002f;
}
#endif

INCLUDE_ASM("main/game", _GLOBAL_$I$__5cGame);

INCLUDE_ASM("main/game", unknownSlot6__16cVideoLoadModule);

INCLUDE_ASM("main/game", unknownSlot5__16cVideoLoadModule);

INCLUDE_ASM("main/game", onShow__16cVideoLoadModule);

INCLUDE_ASM("main/game", unknownSlot3__16cVideoLoadModule);

INCLUDE_ASM("main/game", unknownSlot2__16cVideoLoadModule);

INCLUDE_ASM("main/game", unknownSlot1__16cVideoLoadModule);

INCLUDE_ASM("main/game", _$_16cVideoLoadModule);

INCLUDE_RODATA("main/game", _vt$16cVideoLoadModule);

INCLUDE_RODATA("main/game", _vt$5cGame);

INCLUDE_ASM("main/game", __tf16cVideoLoadModule);

INCLUDE_ASM("main/game", setColour__14cUnknown337FE8RC4tRGB);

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

INCLUDE_ASM("main/game", func_00181C20__5cGamei);

INCLUDE_ASM("main/game", getViewCamera__5cGame);

INCLUDE_ASM("main/game", getViewCamera__5cGamei);

INCLUDE_ASM("main/game", func_00181C58__5cGame);

INCLUDE_ASM("main/game", func_00181C70__5cGamei);

INCLUDE_ASM("main/game", func_00181C80__5cGamef);

INCLUDE_ASM("main/game", func_00181C98__5cGame);

INCLUDE_ASM("main/game", func_00181CB0__5cGame);

INCLUDE_ASM("main/game", func_00181CC8__5cGame);

INCLUDE_ASM("main/game", func_00181CE0__5cGamei);

INCLUDE_ASM("main/game", func_00181CF0__5cGameb);

INCLUDE_ASM("main/game", getCurrentRenderViewNum__5cGame);

INCLUDE_ASM("main/game", getViewRider__5cGamei);

INCLUDE_ASM("main/game", getViewRider__5cGame);

INCLUDE_ASM("main/game", getCurrentView__5cGame);

INCLUDE_ASM("main/game", getView__5cGamei);

INCLUDE_ASM("main/game", restoreViews__5cGame);
#ifdef SKIP_ASM
void cGame::restoreViews()
{
    NumViews = Unknown294;
    divideScreen(this);
}
#endif

INCLUDE_ASM("main/game", useOneView__5cGame);
#ifdef SKIP_ASM
void cGame::useOneView()
{
    NumViews = 1;
    divideScreen(this);
}
#endif

INCLUDE_ASM("main/game", getUsualNumViews__5cGame);

INCLUDE_ASM("main/game", getNumGameView__5cGame);

INCLUDE_ASM("main/game", func_00181D80__5cGame);

INCLUDE_ASM("main/game", func_00181D90__5cGame);

INCLUDE_ASM("main/game", func_00181DA0__5cGame);

INCLUDE_ASM("main/game", func_00181DA8__5cGame);

INCLUDE_ASM("main/game", func_00181DB8__5cGame);

INCLUDE_ASM("main/game", func_00181DC0__5cGame);

INCLUDE_ASM("main/game", func_00181DC8__5cGame);

INCLUDE_ASM("main/game", setPaused__5cGameb);

INCLUDE_ASM("main/game", func_00181DD8__5cGame);

INCLUDE_ASM("main/game", unknownSlot3__5cGame);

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

INCLUDE_ASM("main/game", setColour__14cUnknown337FE8fff);

INCLUDE_ASM("main/game", onShow__11cLoadModule);

INCLUDE_ASM("main/game", gainFocus__11cGameModule);

INCLUDE_ASM("main/game", func_00182070);

// The unit's initialised data. It follows the functions: GCC names the static initialiser after the first global
// that a file defines, and retail's is named after a function.
// The draw buckets of each pass, by id.
int kUpdateBuckets[11] = { 0, 1, 2, 3, 5, 6, 7, 8, 4, 10, 11 };
int kPausedUpdateBuckets[3] = { 8, 10, 12 };
int kMergeBuckets[1] = { 3 };
