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
#include "_Unknown/tu_00201B50.h"
#include "ai/aistatehandler.h"
#include "object/railmannode.h"
#include "main/lessonman.h"
#include "render/ps2graphicsman.h"
#include "object/scriptnode.h"
#include "ui/resultsoverlay.h"
#include "main/game.h"
#include "main/gamedata.h"
#include "object/counternode.h"
#include "stricmp.h"
#include "ui/overlaycolours.h"
#include "ui/overlaydefaults.h"
#include <stdio.h>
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
            value = game->CourseConf->Unknown64;
        } else {
            value = game->CourseConf->Unknown60;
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
    graphics->SetTextureClamp(1, 0);
    graphics->SetDepthMask(1);
    graphics->SetPixelTest(2, 0, 0.08f);
    graphics->RenderModel(Data, Data->UnknownC, transform, &lights.Matrix0, 0, 0);
    graphics->SetPixelTest(0, 2, 0.08f);
    graphics->SetDepthMask(0);
    graphics->SetTextureClamp(0, 0);
    graphics->SetDrawLayer(previous);
}
#endif

INCLUDE_ASM("object/objnodes", _GLOBAL_$I$render__15cTerrainObjNode);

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
