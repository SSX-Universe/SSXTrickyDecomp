// Descriptive file name (the real one isn't known).
#include "common.h"
#ifdef SKIP_ASM
// The order of the headers is the one that retail's .rodata shows.
#include "ai/motionstates.h"
#include "bx/appman.h"
#endif
#include "object/objnodes.h"
#ifdef SKIP_ASM
#include "camera/camera.h"
#include "ai/boarder.h"
#include "sound/bankmanager.h"
#include "ai/boarderhandler.h"
#include "main/memcard.h"
#include "animation/bdrload.h"
#include "ai/aistatehandler.h"
#include "object/railmannode.h"
#include "main/lessonman.h"
#include "render/ps2graphicsman.h"
#include "object/scriptnode.h"
#include "ui/resultsoverlay.h"
#include "main/game.h"
#include "main/gamedata.h"
#include "object/counternode.h"
#include "ai/aimanager.h"
#include "replay/replay.h"
#include "stricmp.h"
#include "ui/overlaycolours.h"
#include "ui/overlaydefaults.h"
#include <stdio.h>
#endif

extern int gRenderBuckets[13]; // the buckets that are drawn, in order

INCLUDE_ASM("object/objnodes", renderBuckets__FP5cGame);
#ifdef SKIP_ASM
// Draws the nodes of the buckets, in the order of the table.
// Descriptive name: Renders the game's draw buckets.
void renderBuckets(cGame* game)
{
    for (int i = 0; i < 13; i++) {
        gBucketMan.renderBucket(gRenderBuckets[i]);
    }
}
#endif

INCLUDE_ASM("object/objnodes", func_001C72E8__FP5cGame);
#ifdef SKIP_ASM
// Descriptive name: a value kept between two limits.
static inline float clamp(float value, float low, float high)
{
    return value < low ? low : value > high ? high : value;
}

// Draws the game: each view, then the menu, the lessons and the overlays over the whole screen.
void func_001C72E8(cGame* game)
{
    cPS2GraphicsMan* graphics = static_cast<cPS2GraphicsMan*>(cAppMan::TheAppMan->GraphicsMan);
    if (game->FrameRate < 0.0f) {
        game->FrameRate = 0.0f;
    }
    int now = cAppMan::TheAppMan->TimerTick;
    int last = game->LastDrawTick;
    game->LastDrawTick = now;
    int ticks = now - last;
    if (ticks > 0) {
        game->FrameRate = game->FrameRate * (5.0f / 6.0f) + 60.0f / ticks * (1.0f / 6.0f);
    }
    float farZ = 30000.0f;
    if (cAppMan::TheAppMan->Game->Replay != 0 && cAppMan::TheAppMan->Game->Replay->isPlayback()) {
        if (!(game->CourseConf->FarClip < farZ)) {
            farZ = game->CourseConf->FarClip;
        }
    } else if (cAppMan::TheAppMan->Game->AI->CurrentAIState == AIS_PreRace) {
        farZ = game->CourseConf->FarClip < 30000.0f ? 30000.0f : game->CourseConf->FarClip;
    } else if (game->CourseConf != 0) {
        if (game->NumViews >= 2) {
            farZ = game->CourseConf->SplitFarClip;
        } else {
            farZ = game->CourseConf->FarClip;
        }
    }
    graphics->SetTextureClamp(GM_CLAMP_REPEAT, 0);
    if (game->NumViews >= 2) {
        graphics->ModelSort = MODELSORT_NONE;
    } else {
        graphics->ModelSort = MODELSORT_DEPTH;
    }
    float lastPicture = 0.0f;
    for (int i = 0; i < game->NumViews; i++) {
        game->CurrentView = i;
        graphics->SetViewportWindow(reinterpret_cast<const tViewportWindow&>(game->Views[i].Window));
        graphics->SetViewportPerspective((game->Views + game->CurrentView)->View.HalfFieldOfView,
                                         (game->Views + game->CurrentView)->View.NearPlane, farZ);
        graphics->SetView(game->Views[game->CurrentView].View.Matrix);
        graphics->SetBlendMode(GM_BLEND_OPAQUE);
        int layer = graphics->GetDrawLayer();
        graphics->SetDrawLayer(3);
        renderBuckets(game);
        graphics->SetDrawLayer(layer);
        layer = graphics->GetDrawLayer();
        graphics->SetDrawLayer(2);
        graphics->SetView(game->Views[game->CurrentView].View.Matrix);
        graphics->drawPatches();
        graphics->SetDrawLayer(layer);
        if (game->Views[game->CurrentView].View.LastPicture > lastPicture) {
            lastPicture = game->Views[game->CurrentView].View.LastPicture;
        }
    }
    if (cAppMan::TheAppMan->Game->OverlayMan->isGamePaused()) {
        graphics->SetLastPictureWeight(0.0f);
    } else {
        graphics->SetLastPictureWeight(clamp(lastPicture, 0.0f, 1.0f));
    }
    graphics->SetViewportWindow(0.0f, 0.0f, graphics->GetScreenWidth(), graphics->GetScreenHeight());
    graphics->SetViewportOrthographic(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1000.0f);
    if (gMenuSystem.isActive()) {
        gMenuSystem.render();
    }
    if (game->LessonMan != 0) {
        game->LessonMan->render();
    }
    graphics->DrawFrame();
    graphics->ModelSort = MODELSORT_DEPTH;
}
#endif

INCLUDE_ASM("object/objnodes", render__15cTerrainObjNode);
#ifdef SKIP_ASM
void cTerrainObjNode::render()
{
    cGame* game = cAppMan::TheAppMan->Game;
    const cRenderView* view = &game->getCurrentView()->View;
    float value = 30000.0f;
    if (game != 0 || game->CourseConf != 0) {
        if (game->NumViews >= 2) {
            value = game->CourseConf->SplitFarClip;
        } else {
            value = game->CourseConf->FarClip;
        }
    }
    listGroupsNear(&gCourseData, view, static_cast<int>(value - 1.0f) / 10000 + 1);
    clipGroups(&gCourseData, view, value);
    renderPatches(&gCourseData);
}
#endif

INCLUDE_ASM("object/objnodes", render__14cModelsObjNode);
#ifdef SKIP_ASM
void cModelsObjNode::render()
{
    renderModels(&gCourseData);
}
#endif

INCLUDE_ASM("object/objnodes", __14cSkyBoxObjNodei);
#ifdef SKIP_ASM
// Picks the sky box named after the current course.
cSkyBoxObjNode::cSkyBoxObjNode(int bucket) : cBxObjNode(bucket)
{
    char name[0x100];
    int index;
    int i = 0;

    sprintf(name, "%s_sky", getModelEntryName(&cAppMan::TheAppMan->Unknown64, cAppMan::TheAppMan->Game->CourseIndex));
    char* key = name;
    for (;;) {
        if (stricmp_(key, kCourseFileNames[i]) == 0) {
            index = i;
            break;
        }
        i++;
        if (i >= 12) {
            index = -1;
            break;
        }
    }
    Data = static_cast<tModelRecord*>(gCourseResolver.func_00185D68(index));
}
#endif

INCLUDE_ASM("object/objnodes", _$_14cSkyBoxObjNode);
#ifdef SKIP_ASM
cSkyBoxObjNode::~cSkyBoxObjNode()
{
}
#endif

INCLUDE_ASM("object/objnodes", render__14cSkyBoxObjNode);
#ifdef SKIP_ASM
// Draws the sky box around the current view, in full ambient light and behind everything else.
void cSkyBoxObjNode::render()
{
    if (Data == 0) {
        return;
    }
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    t4Matrix transform = t4Matrix::Identity;
    transform.Rows[3].Quad = cAppMan::TheAppMan->Game->getCurrentView()->View.Position.Quad;
    tLightMats lights;
    t4Vector direction0(0.0f, 0.0f, 0.0f, 0.0f);
    t4Vector direction1(0.0f, 0.0f, 0.0f, 0.0f);
    t4Vector direction2(0.0f, 0.0f, 0.0f, 0.0f);
    t4Vector colour0(0.0f, 0.0f, 0.0f, 0.0f);
    t4Vector colour1(0.0f, 0.0f, 0.0f, 0.0f);
    t4Vector colour2(0.0f, 0.0f, 0.0f, 0.0f);
    t4Vector ambient(1.0f, 1.992f, 1.992f, 1.992f);
    setLightMats(&lights, &ambient, &direction0, &colour0, &direction1, &colour1, &direction2, &colour2);
    int previous = graphics->GetDrawLayer();
    graphics->SetDrawLayer(0);
    graphics->SetTextureClamp(GM_CLAMP_EDGE, 0);
    graphics->SetDepthMask(1);
    graphics->SetPixelTest(GM_DEPTHTEST_ALWAYS, GM_ALPHATEST_NONE, 0.08f);
    graphics->RenderModel(Data, Data->m_MaterialBlock, transform, &lights.Matrix0, 0, 0);
    graphics->SetPixelTest(GM_DEPTHTEST_GREATER, GM_ALPHATEST_GREATER, 0.08f);
    graphics->SetDepthMask(0);
    graphics->SetTextureClamp(GM_CLAMP_REPEAT, 0);
    graphics->SetDrawLayer(previous);
}
#endif

// The unit's initialised data. It follows the functions: GCC names the static initialiser after the first global
// that a file defines, and retail's is named after a function.
int gRenderBuckets[13] = { 0, 1, 2, 3, 5, 7, 8, 4, 9, 10, 11, 6, 12 }; // the buckets (tBucket) that are drawn, in order

INCLUDE_ASM("object/objnodes", _GLOBAL_$I$renderBuckets__FP5cGame);

INCLUDE_RODATA("object/objnodes", _vt$14cSkyBoxObjNode);

INCLUDE_RODATA("object/objnodes", _vt$14cModelsObjNode);

INCLUDE_RODATA("object/objnodes", _vt$15cTerrainObjNode);

INCLUDE_ASM("object/objnodes", __tf14cSkyBoxObjNode);

INCLUDE_ASM("object/objnodes", _$_14cModelsObjNode);

INCLUDE_ASM("object/objnodes", __14cModelsObjNodei);

INCLUDE_ASM("object/objnodes", __tf14cModelsObjNode);

INCLUDE_ASM("object/objnodes", _$_15cTerrainObjNode);

INCLUDE_ASM("object/objnodes", __15cTerrainObjNodei);

INCLUDE_ASM("object/objnodes", __tf15cTerrainObjNode);
