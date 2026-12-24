#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "game.h"
#include "gamedelete.h"
#include "main/game.h" // first: retail's name strings have cGameState before the rider's classes
#include "main/loadmodules.h"
#include "ai/ai.h"
#include "ai/player.h"
#include "camera/camera.h"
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
extern int D_00337CA0[3];
extern int D_00337CB0[1];

extern int D_0032CA40; // D_0032B390.Options.Unknown16A8
extern int D_0032CA18; // D_0032B390.Options.Unknown1680
extern float D_00337FF8; // D_00337FE8.Unknown10
extern int D_0032E5EC; // D_0032B390.Slots
extern int D_0032CA38; // D_0032B390.Options.Unknown16A0
extern int D_0032CA3C;
void divideScreen(cGame* game);
void func_001782A8(void* control, void* camera);
void loadTrickDefs();
void unloadTrickDefs();
void* func_001EA408(int count, int flags);
void loadCrowdTextures();
int checkAllClasses();
void loadCourse(cObjUnknown346488* obj, int course);
void clearCrowdTextures();
t3Vector scaled(const t3Vector& v, float scale);
void func_001C72E8(cGame* game);
void freeCourse(cObjUnknown346488* obj, int arg);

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
    D_0032B390.Unknown3708 = 0;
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
    cAppMan::TheAppMan->Unknown08 = 0;
    cAppMan::TheAppMan->Unknown730 = this;
    tAIUnknownTable* table = &D_0032B390;
    tAIUnknownRoster* roster = &table->Roster;
    D_00346480.UploadProgramChainB();
    cAppMan::TheAppMan->Unknown724->func_001E1088(0);
    cAppMan::TheAppMan->Unknown08 = 1;
    cAppMan::TheAppMan->Pads->GetPad(0)->setMotorsOn(table->getOptions()->Unknown1670 != 0);
    cAppMan::TheAppMan->Pads->GetPad(1)->setMotorsOn(table->getOptions()->Unknown1674 != 0);
    Unknown68 = 0;
    Unknown48 = false;
    Unknown70 = -1.0f;
    func_0023D4C8(roster->Unknown328);
    Unknown54 = false;
    cAppMan::TheAppMan->Unknown08 = 2;
    Unknown58 = false;
    Unknown50 = 0;
    static_cast<cBlockMan*>(&gBlockMan)->init(12, blockPools);
    gBucketMan.init(14);
    gBucketMan.setsortflag(3);
    D_003211A8.init(1500000);
    Unknown14 = new ("AIWorld", 0x80000000) cAIWorld(2);
    Unknown1C = new ("AI", 0x80000000) cAI(7);
    PreAI = new ("PREAI", 0x80000000) cPreAI(5);
    int humans = 0;
    int count = table->Roster.Count;
    for (int i = 0; i < count; i++) {
        if (roster->Entries[i].Unknown65 >= 0) {
            humans++;
        }
    }
    if (roster->Unknown320 != 6) {
        Unknown40 = new ("ReplayMan", 0x80000000) cReplay(roster->Count, humans, 4);
    } else {
        Unknown40 = 0;
    }
    Unknown24 = new ("SnowCache", 0x80000000) cAIUnknown24;
    Unknown24->func_00256188();
    Unknown30 = new ("OverlapMan", 0x80000000) cAIUnknown30;
    Unknown10 = cAppMan::TheAppMan->Unknown64.findId(roster->Unknown31C);
    cAppMan::TheAppMan->Unknown08 = 3;
    Unknown28 = new ("WorldConf", 0x80000000) cAIUnknown28;
    Unknown28->func_00257DC0();
    Unknown2C = &Unknown28->Configs[bracket(0, D_0032B390.Roster.Unknown31C, 12)];
    Unknown5C = tRGB(Unknown2C->Unknown48[0] / 255.0f, Unknown2C->Unknown48[1] / 255.0f,
                     Unknown2C->Unknown48[2] / 255.0f);
    func_00115DB8(Unknown14);
    Unknown1C->init();
    Unknown29C = false;
    createViews();
    cAppMan::TheAppMan->Unknown08 = 4;
    cAppMan::TheAppMan->loadEffects();
    VideoStreamMan = new ("VideoStreamMan", 0) cVideoStreamMan(2);
    VideoStreamMan->CreateVideoStream(0x80, 0x40);
    PostAI = new ("PostAI", 0) cPostAI(11);
    ParticleMan = new ("PowerFX Particles", 0) cParticleMan(2);
    if (roster->Unknown320 == 2 || roster->Unknown320 == 4 || Unknown1C->getNumPlayers() >= 2 || Unknown1C->Unknown88 >= 3) {
        Unknown74 = false;
    } else {
        Unknown74 = frand(0.0f, 1.0f) < Unknown2C->Unknown54;
    }
    cSnowFallMan* snow = new ("SnowFallMan", 0) cSnowFallMan(2);
    Unknown78 = frand(0.0f, 1.0f) * 0.15f + 0.05f;
    snow->setDensity(Unknown78);
    float slow = 5.0f + frand(0.0f, 1.0f);
    snow->setRange(slow, 7.0f - frand(0.0f, 1.0f));
    cAppMan::TheAppMan->Unknown08 = 5;
    cAppMan::TheAppMan->Unknown5C->loadFont("data/fonts/title.sfn", 0);
    cAppMan::TheAppMan->Unknown5C->ScaleY = 1.3f;
    cAppMan::TheAppMan->Unknown5C->ScaleX = 1.4f;
    cAppMan::TheAppMan->Unknown60->loadFont("data/fonts/menu.sfn", 0);
    cAppMan::TheAppMan->Unknown60->ScaleX = 1.8f;
    cAppMan::TheAppMan->Unknown60->ScaleY = 1.4f;
    gMenuSystem.init();
    gMenuSystem.Font = cAppMan::TheAppMan->Unknown60;
    cAppMan::TheAppMan->func_0017B848(Unknown10);
    cAppMan::TheAppMan->Unknown08 = 6;
    loadCourse(&gCourseData, Unknown10);
    checkAllClasses();
    cAppMan::TheAppMan->Unknown08 = 7;
    char name[0x40];
    libc__strcpy_newlib_(name, getModelEntryName(&cAppMan::TheAppMan->Unknown64, Unknown10));
    for (int i = 0; name[i]; i++) {
        name[i] = upperCase(name[i]);
    }
    gpBXAudio->func_00224CF8(name);
    loadTrickDefs();
    cAppMan::TheAppMan->Unknown08 = 8;
    Unknown38 = new ("OverlayNode", 0) cOverlayMan(12);
    if (roster->Unknown320 == 6) {
        LessonMan = new ("LessonMan", 0) cLessonMan(&Unknown1C->Unknown124, 6);
    } else {
        LessonMan = 0;
    }
    new ("ModelsNode", 0) cModelsObjNode(1);
    new ("SkyNode", 0) cSkyBoxObjNode(0);
    new ("TerrainNode", 0) cTerrainObjNode(0);
    Unknown3C = func_001EA408(1, 0);
    new ("FogMan", 0) cFogObjMan(1);
    loadCrowdTextures();
    func_0017F168(func_0017F158(this));
    cApplication* app = cAppMan::TheAppMan;
    app->setBrightness(app->func_0017B970());
    func_0017F1A0(func_0017F190());
    cAppMan::TheAppMan->Unknown08 = 9;
    cAppMan::TheAppMan->func_0017C2E0();
    DebugMenu = new ("DebugMenu", 0x80000000) cDebugMenu;
    func_00180C70();
    gpBXAudio->func_00211098();
    cAppMan::TheAppMan->Unknown08 = 10;
}
#endif

INCLUDE_ASM("main/game", _$_5cGame);
#ifdef SKIP_ASM
cGame::~cGame()
{
    cAppMan::TheAppMan->Unknown08 = 0;
    while (!cAppMan::TheAppMan->Unknown724->IsRenderIdle()) {
    }
    gWorldTriggerManager->Reset();
    gpBXAudio->func_00211960();
    gpBXAudio->func_00211B18();
    delete Unknown40;
    Unknown3C = 0;
    delete Unknown38;
    gMenuSystem.Font = 0;
    cAppMan::TheAppMan->Unknown5C->purge();
    cAppMan::TheAppMan->Unknown60->purge();
    cAppMan::TheAppMan->Unknown724->func_001E10B0();
    cAppMan::TheAppMan->Unknown08 = 1;
    cAppMan::TheAppMan->Unknown724->SetScreenClearColour(tRGB(0.0f, 0.0f, 0.0f));
    func_00115DE8(Unknown14);
    delete Unknown14;
    delete PreAI;
    Unknown1C->shutdown();
    delete Unknown1C;
    deleteViews();
    delete VideoStreamMan;
    Unknown24->func_002575B0();
    delete Unknown24;
    Unknown2C = 0;
    Unknown28->func_00259028();
    delete Unknown28;
    Unknown28 = 0;
    delete PostAI;
    unloadTrickDefs();
    delete LessonMan;
    delete ParticleMan;
    ParticleMan = 0;
    gBucketMan.purge();
    while (!cAppMan::TheAppMan->Unknown724->IsRenderIdle()) {
    }
    static_cast<cBlockMan*>(&gBlockMan)->purge();
    delete Unknown30;
    cAppMan::TheAppMan->freeEffects();
    freeCourse(&gCourseData, 0);
    clearCrowdTextures();
    delete DebugMenu;
    cAppMan::TheAppMan->Unknown724->MinFlipWait = 1;
    D_003211A8.reset();
    D_003211A8.purge();
    cAppMan::TheAppMan->Unknown08 = 2;
    cAppMan::TheAppMan->Unknown730 = 0;
}
#endif

INCLUDE_ASM("main/game", isPaused__5cGame);
#ifdef SKIP_ASM
bool cGame::isPaused()
{
    bool paused = false;
    if (Unknown48 || gMenuSystem.isActive() || (Unknown40 && Unknown40->isPauseAI()) || Unknown38->func_001A77F8()) {
        paused = true;
    }
    return paused;
}
#endif

INCLUDE_ASM("main/game", func_0017F0F8__5cGame);
#ifdef SKIP_ASM
bool cGame::func_0017F0F8()
{
    bool paused = false;
    if (Unknown48 || gMenuSystem.isActive() || Unknown38->func_001A77F8()) {
        paused = true;
    }
    return paused;
}
#endif

INCLUDE_ASM("main/game", func_0017F158__FP5cGame);
#ifdef SKIP_ASM
int func_0017F158(cGame* game)
{
    return D_0032B390.getOptions()->Unknown16A8;
}
#endif

INCLUDE_ASM("main/game", func_0017F168__5cGamei);
#ifdef SKIP_ASM
void cGame::func_0017F168(int value)
{
    if (value != D_0032B390.getOptions()->Unknown16A8) {
        D_0032B390.getOptions()->Unknown16A8 = value;
        D_0032B390.Unknown3258 = 1;
    }
}
#endif

INCLUDE_ASM("main/game", func_0017F190__5cGame);
#ifdef SKIP_ASM
bool cGame::func_0017F190()
{
    return D_0032B390.getOptions()->Unknown1680 != 0;
}
#endif

INCLUDE_ASM("main/game", func_0017F1A0__5cGameb);
#ifdef SKIP_ASM
void cGame::func_0017F1A0(bool value)
{
    Unknown29C = !value;
    divideScreen(this);
    if (value != D_0032B390.getOptions()->Unknown1680) {
        D_0032B390.getOptions()->Unknown1680 = value;
        D_0032B390.Unknown3258 = 1;
    }
}
#endif

INCLUDE_ASM("main/game", func_0017F1F0__5cGamei);
#ifdef SKIP_ASM
bool cGame::func_0017F1F0(int id)
{
    cGame* game = cAppMan::TheAppMan->Unknown730;
    if (game->Unknown40 && game->Unknown40->isPlayback()) {
        for (int i = 0; i < cAppMan::TheAppMan->Unknown730->Unknown1C->Unknown88; i++) {
            if (cAppMan::TheAppMan->Unknown730->Unknown40->isCameraTarget(cAppMan::TheAppMan->Unknown730->getRider(i)) &&
                cAppMan::TheAppMan->Unknown730->getRider(i)->Unknown460 == id) {
                return true;
            }
        }
        return false;
    }
    int best = 0;
    int bestValue = 30000;
    for (int i = 0; i < Unknown298; i++) {
        cBoarder* rider = func_00181D40(i)->Unknown14;
        if (rider->Unknown110 < bestValue) {
            best = rider->Unknown460;
            bestValue = rider->Unknown110;
        }
    }
    return id == best;
}
#endif

INCLUDE_ASM("main/game", restartCameras__5cGame);
#ifdef SKIP_ASM
void cGame::restartCameras()
{
    for (int i = 0; i < Unknown298; i++) {
        func_00181D40(i)->Unknown10->restartView();
    }
}
#endif

#ifdef SKIP_ASM
// The component of v along the unit vector onto (after SSX 3's t4Vector::projectedOnto, which divides by onto's
// length). Written in place it changes the stack layout: 781 of the 808 instructions then differ.
static inline t3Vector projectedOnto(const t3Vector& v, const t3Vector& onto)
{
    return scaled(onto, v.Vector.X * onto.Vector.X + v.Vector.Y * onto.Vector.Y + v.Vector.Z * onto.Vector.Z);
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
    for (int i = 0; i < Unknown298; i++) {
        const tCamShot* shot = Views[i].Unknown10->getSharedShot();
        t3Vector forward(0.0f, -1.0f, 0.0f);
        t3Matrix rotation = t3Matrix::Identity;
        rotation.rotate(t3Vector(0.0f, 0.0f, 1.0f), -shot->Unknown0C - 1.5707964f);
        rotation.rotate(t3Vector(1.0f, 0.0f, 0.0f), shot->Unknown10);
        forward = rotation * forward;

        t3Vector up(0.0f, 0.0f, 1.0f);
        rotation.rotate(t3Vector(0.0f, 1.0f, 0.0f), shot->Unknown14);
        up = rotation * up;
        up = up - projectedOnto(up, forward);
        up = !up;
        t3Vector right;
        right = forward % up;

        t3Vector position = shot->Unknown00;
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
        Views[i].View.Position = t4Vector(shot->Unknown00, 1.0f);
        Views[i].View.Unknown54 = shot->Unknown1C < 1.0f ? 1.0f : shot->Unknown1C;
        Views[i].View.Unknown58 = shot->Unknown20;
    }
}
#endif

INCLUDE_ASM("main/game", createViews__5cGame);
#ifdef SKIP_ASM
void cGame::createViews()
{
    if (Unknown1C->getNumPlayers() >= 0) {
        if (Unknown1C->getNumPlayers() < 2) {
            Unknown298 = 1;
        } else if (Unknown1C->getNumPlayers() < 4) {
            Unknown298 = 2;
        }
    }
    Unknown294 = Unknown298;
    CamControl = new ("CamController", 0x80000000) cCamControl(9);
    int last = -1;
    for (int i = 0; i < Unknown298; i++) {
        Views[i].Unknown10 = new ("Camera", 0x80000000) cBxCamera;
        if (i == 0) {
            Views[0].Unknown10->setView(D_0032CA38);
        } else if (i == 1) {
            Views[1].Unknown10->setView(D_0032CA3C);
        }
        func_001782A8(CamControl, Views[i].Unknown10);
        if (i < Unknown1C->getNumPlayers()) {
            int lowest = 4;
            cBoarder* rider;
            // getNumPlayers() here would cost the match (98.2%).
            for (int j = 0; j < Unknown1C->Unknown7C; j++) {
                int place = D_0032B390.findSlot(Unknown1C->Unknown8C[j]->Unknown464->Unknown65);
                if (place < lowest && last < place) {
                    rider = Unknown1C->Unknown8C[j];
                    lowest = place;
                }
            }
            last = lowest;
            Views[i].Unknown14 = rider;
        } else if (i < Unknown1C->Unknown88) {
            Views[i].Unknown14 = Unknown1C->Boarders[Unknown1C->Unknown88 - i - 1];
        } else {
            Views[i].Unknown14 = Unknown1C->Boarders[0];
        }
        Views[i].Unknown14->Unknown38 = i;
        Views[i].Unknown10->setRider(Views[i].Unknown14);
    }
    divideScreen(this);
}
#endif

INCLUDE_ASM("main/game", deleteViews__5cGame);
#ifdef SKIP_ASM
void cGame::deleteViews()
{
    for (int i = 0; i < Unknown298; i++) {
        delete func_00181D40(i)->Unknown10;
    }
    delete CamControl;
}
#endif

INCLUDE_ASM("main/game", divideScreen__FP5cGame);
#ifdef SKIP_ASM
// Divides the screen between the views.
void divideScreen(cGame* game)
{
    int width = cAppMan::TheAppMan->Unknown724->GetScreenWidth();
    int height = cAppMan::TheAppMan->Unknown724->GetScreenHeight();
    switch (game->Unknown298) {
        case 1:
            game->func_00181D40(0)->Window = tRect(0, 0, width, height);
            break;
        case 2:
            if (game->Unknown29C) {
                game->func_00181D40(0)->Window = tRect(0, 0, width / 2 - 2, height);
                game->func_00181D40(1)->Window = tRect(width / 2 + 2, 0, width / 2 - 2, height);
            } else {
                game->func_00181D40(0)->Window = tRect(0, 0, width, height / 2 - 2);
                game->func_00181D40(1)->Window = tRect(0, height / 2 + 2, width, height / 2 - 2);
            }
            break;
    }
}
#endif

INCLUDE_ASM("main/game", resetViews__5cGame);
#ifdef SKIP_ASM
void cGame::resetViews()
{
    if (Unknown68 > 0) {
        tGameView view = Views[0];
        Views[0] = Views[Unknown68];
        Views[Unknown68] = view;
    }
    for (int i = 0; i < Unknown298; i++) {
        cBoarder* rider = Unknown1C->Boarders[0];
        if (i < Unknown1C->getNumPlayers()) {
            rider = Unknown1C->Unknown8C[i];
        } else if (i < Unknown1C->Unknown88) {
            rider = Unknown1C->Boarders[Unknown1C->Unknown88 - i - 1];
        }
        Views[i].Unknown14->Unknown38 = i;
        Views[i].Unknown10->setRider(rider);
    }
    Unknown68 = 0;
}
#endif

INCLUDE_ASM("main/game", getLeader__5cGame);
#ifdef SKIP_ASM
int cGame::getLeader()
{
    int leader = -1;
    if (D_0032DE8C == 5 || D_0032DE8C == 3) {
        float best = 0.0f;
        for (int i = 0; i < Unknown298; i++) {
            float score = func_00181D40(i)->Unknown14->Unknown5820.Unknown74.Unknown7C;
            if (best < score || leader == -1) {
                best = score;
                leader = i;
            }
        }
    } else {
        float best = 0.0f;
        for (int i = 0; i < Unknown298; i++) {
            float value = func_00181D40(i)->Unknown14->Unknown418;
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
    Unknown68 = 0;
    if (Unknown298 >= 2) {
        int leader = getLeader();
        if (leader > 0) {
            Unknown68 = leader;
            tGameView view = Views[0];
            Views[0] = Views[leader];
            Views[Unknown68] = view;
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
        func_00181D40(i)->Unknown10->reset();
    }
    func_00181D40(0)->Unknown10->stopScript(1);
    startBlack();
    if (Unknown40) {
        Unknown40->reset();
    }
    Unknown1C->restart();
    Unknown14->restartWorld();
    gWorldTriggerManager->Reset();
    gpBXAudio->func_00211B58();
    cAppMan::TheAppMan->Pads->func_0017A658();
    tAIUnknownTable* table = &D_0032B390;
    tAIUnknownRoster* roster = &table->Roster;
    if (roster->Unknown320 == 7) {
        table->Roster.Unknown32C = table->getRecords(2, roster->Unknown31C)->Entries[0].Unknown10;
    }
}
#endif

INCLUDE_ASM("main/game", func_00180B58__FP5cGame);
#ifdef SKIP_ASM
// 98.1%, see doc/problematic_functions.md
void func_00180B58(cGame* game)
{
    game->resetViews();
    for (int i = 0; i < game->Unknown294; i++) {
        game->func_00181D40(i)->Unknown10->reset();
    }
    game->func_00181D40(0)->Unknown10->stopScript(1);
    startBlack();
    if (game->Unknown40) {
        game->Unknown40->reset();
    }
    if (game->LessonMan) {
        game->LessonMan->reset();
    }
    game->Unknown1C->func_00111560();
    game->Unknown14->restartWorld();
    gWorldTriggerManager->Reset();
    gpBXAudio->func_00211B58();
    cAppMan::TheAppMan->Pads->func_0017A658();
}
#endif

INCLUDE_ASM("main/game", func_00180C70__5cGame);
#ifdef SKIP_ASM
void cGame::func_00180C70()
{
    DebugMenu->func_00187AD0();
    Unknown1C->func_00111108(1, 0);
    resetWorld(Unknown14);
    if (Unknown40) {
        D_0032B390.loadReplay();
        if (Unknown40->Loaded) {
            D_003211A8.loadMode(1, 1, 0, 0);
        }
    }
}
#endif

INCLUDE_ASM("main/game", gainFocus__5cGame);
#ifdef SKIP_ASM
void cGame::gainFocus()
{
    cAppMan::TheAppMan->Unknown724->SetScreenClearColour(Unknown5C);
    cAppMan::TheAppMan->Unknown724->func_001E1090();
    gWorldTriggerManager->Reset();
    gpBXAudio->func_002116D8();
    if (Unknown40 && Unknown40->Loaded) {
        Unknown38->setPad(D_0032E5EC);
        Unknown38->showOverlay(9, -1);
        Unknown38->getReplayOverlay()->setState(1);
    }
    divideScreen(this);
    Unknown0C = true;
    Unknown6C = cAppMan::TheAppMan->Unknown10;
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
        tAIUnknownTable* table = &D_0032B390;
        if (reinterpret_cast<tAIUnknownSlotInfo*>(table)->func_00163F08()) {
            table->Unknown0004 = 0;
            cAppMan::getAppMan()->startLoadModule(new ("VideoLoad", 0x10) cVideoLoadModule);
        } else if (table->Unknown3710 == 1) {
            cAppMan::getAppMan()->startLoadModule(new ("FELoad", 0x10) cFELoadFromQuit(1));
        } else if (table->Unknown3704 == 1 || table->Roster.Unknown320 == 6) {
            cAppMan::getAppMan()->startLoadModule(new ("FELoad", 0x10) cFELoadFromQuit(0));
        } else if (table->Unknown370C == 1) {
            cAppMan::getAppMan()->startLoadModule(new ("FELoad", 0x10) cRiderRankingLoad);
        } else if (table->Unknown3708 == 1) {
            if (table->countPlayers() == 1) {
                cAppMan::getAppMan()->startLoadModule(new ("FELoad", 0x10) c1PTrackLoad);
            } else {
                cAppMan::getAppMan()->startLoadModule(new ("FELoad", 0x10) c2PTrackLoad);
            }
        } else if (table->Roster.Unknown320 == 1) {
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
    if (!cAppMan::TheAppMan->Unknown724->IsRenderReady()) {
        return 0;
    }
    if (!Unknown54) {
        cAppMan::TheAppMan->Unknown72C->renderFade();
        func_001C72E8(this);
        gpBXAudio->func_0020EE58(1, Unknown50 / 60.0f);
        gWorldTriggerManager->Update();
        Unknown50 = 0;
    } else {
        cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
        graphics->SetViewportWindow(0.0f, 0.0f, graphics->GetScreenWidth(), graphics->GetScreenHeight());
        graphics->SetViewportOrthographic(0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1000.0f);
        graphics->IdentityView();
        graphics->SetPixelTest(2, 0, 0.08f);
        graphics->SetDrawLayer(6);
        D_00337FE8.Unknown10 = 0.01f;
        graphics->SetBlendMode(3);
        graphics->SetTexture(-1, 0);
        D_00337FE8.setColour(tRGB(0.0f, 0.0f, 0.0f));
        D_00337FE8.drawRect(0.0f, 0.0f, 1.0f, 1.0f);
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
    cGame* game = cAppMan::TheAppMan->Unknown730;
    if (id < game->Unknown294) {
        return game->func_00181D40(id)->Unknown10;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/game", getRider__5cGamei);
#ifdef SKIP_ASM
cBoarder* cGame::getRider(int index)
{
    return Unknown1C->Boarders[index];
}
#endif

INCLUDE_ASM("main/game", updateBuckets__5cGame);
#ifdef SKIP_ASM
void cGame::updateBuckets()
{
    if (isPaused()) {
        for (int i = 0; i < 3; i++) {
            gBucketMan.updateBucket(D_00337CA0[i]);
        }
    } else {
        for (int i = 0; i < 11; i++) {
            gBucketMan.updateBucket(kUpdateBuckets[i]);
        }
        for (int i = 0; i < 1; i++) {
            gBucketMan.mergeBucket(D_00337CB0[i]);
        }
        gBucketMan.updateBucket(12);
    }
}
#endif

INCLUDE_ASM("main/game", canPause__5cGame);
#ifdef SKIP_ASM
bool cGame::canPause()
{
    if (Unknown38->func_001A77A8()) {
        return false;
    }
    tAIState state = Unknown1C->CurrentAIState;
    if (state == AIS_PreRace) {
        return false;
    }
    if (state == AIS_LoadLesson) {
        return false;
    }
    if (state == AIS_EndRace) {
        if (Unknown40 && Unknown40->isPlayback()) {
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
    if (Unknown40) {
        Unknown40->update();
    }
    updateBuckets();
    if (gMenuSystem.isActive()) {
        gMenuSystem.input();
    } else if (canPause()) {
        bool found = false;
        int pad = 0;
        if (!Unknown40 || !Unknown40->Loaded) {
            for (int i = 0; i < Unknown1C->getNumPlayers(); i++) {
                if (!Unknown1C->Unknown8C[i]->Unknown870->Pad->Unknown04) {
                    pad = Unknown1C->Unknown8C[i]->Unknown464->Unknown65;
                    found = true;
                    break;
                }
            }
        }
        if (found || (cAppMan::TheAppMan->Pads->findKey(&pad) == 0xD && Unknown1C->isPadInUse(pad))) {
            if (cAppMan::TheAppMan->Unknown730->Unknown38->getReplayOverlay()->Flags) {
                if (!found || (cAppMan::TheAppMan->Pads->findKey(&pad) == 0xD && Unknown1C->isPadInUse(pad))) {
                    cAppMan::TheAppMan->Unknown730->Unknown38->getReplayOverlay()->func_001EFDB0(pad);
                }
            } else {
                gMenuSystem.setActivePad(pad);
                Unknown38->setPad(pad);
                if (gMenuSystem.MenuDepth) {
                    gMenuSystem.activate(1);
                } else {
                    Unknown38->showOverlay(6, -1);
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
    cAppMan::TheAppMan->Unknown724->IdentityView();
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
#ifdef SKIP_ASM
void func_00181A58()
{
}
#endif

INCLUDE_ASM("main/game", func_00181A60__Fv);
#ifdef SKIP_ASM
void func_00181A60()
{
}
#endif

INCLUDE_ASM("main/game", __tf21cReplayEndRaceHandler);

void func_00181AB8()
{
}

void func_00181AC0()
{
}

void func_00181AC8()
{
}

INCLUDE_ASM("main/game", func_00181AD0);

void func_00181B20()
{
}

INCLUDE_ASM("main/game", func_00181B28);

INCLUDE_ASM("main/game", getCamControl__5cGame);
#ifdef SKIP_ASM
cCamControl* cGame::getCamControl()
{
    return CamControl;
}
#endif

INCLUDE_ASM("main/game", getViewMatrix__5cGamei);
#ifdef SKIP_ASM
t4Matrix* cGame::getViewMatrix(int index)
{
    return &func_00181D40(index)->View.Matrix;
}
#endif

INCLUDE_ASM("main/game", toView__5cGameRC8t3Vectori);
#ifdef SKIP_ASM
// A point through the view's matrix.
t3Vector cGame::toView(const t3Vector& point, int index)
{
    t4Vector result = func_00181D40(index)->View.Matrix * t4Vector(point, 1.0f);
    return reinterpret_cast<t3Vector&>(result);
}
#endif

INCLUDE_ASM("main/game", getViewMatrix__5cGame);
#ifdef SKIP_ASM
t4Matrix* cGame::getViewMatrix()
{
    return &func_00181D28()->View.Matrix;
}
#endif

INCLUDE_ASM("main/game", func_00181C20__5cGamei);
#ifdef SKIP_ASM
t4Matrix* cGame::func_00181C20(int index)
{
    return &func_00181D40(index)->View.Matrix;
}
#endif

INCLUDE_ASM("main/game", getViewCamera__5cGame);
#ifdef SKIP_ASM
cBxCamera* cGame::getViewCamera()
{
    return func_00181D28()->Unknown10;
}
#endif

INCLUDE_ASM("main/game", getViewCamera__5cGamei);
#ifdef SKIP_ASM
cBxCamera* cGame::getViewCamera(int index)
{
    return func_00181D40(index)->Unknown10;
}
#endif

INCLUDE_ASM("main/game", func_00181C58__5cGame);
#ifdef SKIP_ASM
float cGame::func_00181C58()
{
    return func_00181D28()->View.Unknown50;
}
#endif

INCLUDE_ASM("main/game", func_00181C70__5cGamei);
#ifdef SKIP_ASM
float cGame::func_00181C70(int index)
{
    return func_00181D40(index)->View.Unknown50;
}
#endif

INCLUDE_ASM("main/game", func_00181C80__5cGamef);
#ifdef SKIP_ASM
void cGame::func_00181C80(float value)
{
    func_00181D28()->View.Unknown58 = value;
}
#endif

INCLUDE_ASM("main/game", func_00181C98__5cGame);
#ifdef SKIP_ASM
float cGame::func_00181C98()
{
    return func_00181D28()->View.Unknown58;
}
#endif

INCLUDE_ASM("main/game", func_00181CB0__5cGame);
#ifdef SKIP_ASM
float cGame::func_00181CB0()
{
    return func_00181D28()->View.Unknown54;
}
#endif

INCLUDE_ASM("main/game", func_00181CC8__5cGame);
#ifdef SKIP_ASM
cAIUnknownView* cGame::func_00181CC8()
{
    return &func_00181D28()->View;
}
#endif

INCLUDE_ASM("main/game", func_00181CE0__5cGamei);
#ifdef SKIP_ASM
cAIUnknownView* cGame::func_00181CE0(int index)
{
    return &func_00181D40(index)->View;
}
#endif

INCLUDE_ASM("main/game", func_00181CF0__5cGameb);
#ifdef SKIP_ASM
void cGame::func_00181CF0(bool value)
{
    Unknown29C = value;
}
#endif

INCLUDE_ASM("main/game", getCurrentRenderViewNum__5cGame);
#ifdef SKIP_ASM
int cGame::getCurrentRenderViewNum()
{
    return CurrentView;
}
#endif

INCLUDE_ASM("main/game", getViewRider__5cGamei);
#ifdef SKIP_ASM
cBoarder* cGame::getViewRider(int index)
{
    return func_00181D40(index)->Unknown14;
}
#endif

INCLUDE_ASM("main/game", getViewRider__5cGame);
#ifdef SKIP_ASM
cBoarder* cGame::getViewRider()
{
    return func_00181D28()->Unknown14;
}
#endif

INCLUDE_ASM("main/game", func_00181D28__5cGame);

INCLUDE_ASM("main/game", func_00181D40__5cGamei);

INCLUDE_ASM("main/game", restoreViews__FP5cGame);
#ifdef SKIP_ASM
void restoreViews(cGame* game)
{
    game->Unknown298 = game->Unknown294;
    divideScreen(game);
}
#endif

INCLUDE_ASM("main/game", useOneView__5cGame);
#ifdef SKIP_ASM
void cGame::useOneView()
{
    Unknown298 = 1;
    divideScreen(this);
}
#endif

INCLUDE_ASM("main/game", getUsualNumViews__5cGame);
#ifdef SKIP_ASM
int cGame::getUsualNumViews()
{
    return Unknown294;
}
#endif

INCLUDE_ASM("main/game", getNumGameView__5cGame);
#ifdef SKIP_ASM
int cGame::getNumGameView()
{
    return Unknown298;
}
#endif

INCLUDE_ASM("main/game", func_00181D80__5cGame);
#ifdef SKIP_ASM
cFont* cGame::func_00181D80()
{
    return cAppMan::TheAppMan->Unknown60;
}
#endif

INCLUDE_ASM("main/game", func_00181D90__5cGame);
#ifdef SKIP_ASM
cFont* cGame::func_00181D90()
{
    return cAppMan::TheAppMan->Unknown5C;
}
#endif

INCLUDE_ASM("main/game", func_00181DA0__5cGame);
#ifdef SKIP_ASM
void cGame::func_00181DA0()
{
    Unknown4C = 0;
}
#endif

INCLUDE_ASM("main/game", func_00181DA8__5cGame);
#ifdef SKIP_ASM
void cGame::func_00181DA8()
{
    Unknown4C = 1;
}
#endif

INCLUDE_ASM("main/game", func_00181DB8__5cGame);
#ifdef SKIP_ASM
int cGame::func_00181DB8()
{
    return Unknown68;
}
#endif

INCLUDE_ASM("main/game", func_00181DC0__5cGame);
#ifdef SKIP_ASM
float cGame::func_00181DC0()
{
    return Unknown78;
}
#endif

INCLUDE_ASM("main/game", func_00181DC8__5cGame);
#ifdef SKIP_ASM
int cGame::func_00181DC8()
{
    return Unknown74;
}
#endif

INCLUDE_ASM("main/game", func_00181DD0__5cGameb);
#ifdef SKIP_ASM
void cGame::func_00181DD0(bool value)
{
    Unknown48 = value;
}
#endif

INCLUDE_ASM("main/game", func_00181DD8__5cGame);
#ifdef SKIP_ASM
int cGame::func_00181DD8()
{
    return Unknown10;
}
#endif

INCLUDE_ASM("main/game", unknownSlot3__5cGame);
#ifdef SKIP_ASM
int cGame::unknownSlot3()
{
    return Unknown0C;
}
#endif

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

INCLUDE_RODATA("main/game", D_00386F40);

INCLUDE_RODATA("main/game", D_00386F80);

INCLUDE_ASM("main/game", __tf10cGameState);

INCLUDE_ASM("main/game", setColour__14cUnknown337FE8fff);
#ifdef SKIP_ASM
// Sets the colour, with an alpha of 1.
void cUnknown337FE8::setColour(float r, float g, float b)
{
    Colour.A = 1.0f;
    Colour.R = r;
    Colour.G = g;
    Colour.B = b;
}
#endif

INCLUDE_ASM("main/game", onShow__11cLoadModule);

INCLUDE_ASM("main/game", gainFocus__11cGameModule);

INCLUDE_ASM("main/game", func_00182070);

// The unit's initialised data. It follows the functions: GCC names the static initialiser after the first global
// that a file defines, and retail's is named after a function.
// The draw buckets of each pass, by id.
int kUpdateBuckets[11] = { 0, 1, 2, 3, 5, 6, 7, 8, 4, 10, 11 };
int D_00337CA0[3] = { 8, 10, 12 };
int D_00337CB0[1] = { 3 };
