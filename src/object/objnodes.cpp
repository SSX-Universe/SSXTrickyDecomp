// Descriptive file name (the real one isn't known).
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "objnodes.h"
#endif
#include "object/objnodes.h"
#include <stdio.h>
#include "stricmp.h"
#ifdef SKIP_ASM
#include "object/counternode.h"
#include "render/lightman.h"
#include "render/ps2graphicsman.h"
#include "ui/overlaycolours.h"
#include "ui/overlaydefaults.h"
#endif

INCLUDE_ASM("object/objnodes", func_0017DF00__15cTerrainObjNode);
#ifdef SKIP_ASM
void cTerrainObjNode::func_0017DF00()
{
    cGame* game = D_00337C58->Unknown730;
    const cAIUnknownView* view = &game->func_00181D28()->View;
    float value = 30000.0f;
    if (game != 0 || game->Unknown2C != 0) {
        if (game->Unknown298 >= 2) {
            value = game->Unknown2C->Unknown64;
        } else {
            value = game->Unknown2C->Unknown60;
        }
    }
    func_00260278(&D_00346488, view, static_cast<int>(value - 1.0f) / 10000 + 1);
    func_00260458(&D_00346488, view, value);
    func_002008F8(&D_00346488);
}
#endif

INCLUDE_ASM("object/objnodes", func_0017DF00__14cModelsObjNode);
#ifdef SKIP_ASM
void cModelsObjNode::func_0017DF00()
{
    func_00200390(&D_00346488);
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

    sprintf(name, "%s_sky", func_00186350(&D_00337C58->Unknown64, D_00337C58->Unknown730->Unknown10));
    char* key = name;
    for (;;) {
        if (stricmp_(key, D_00337CB8[i]) == 0) {
            index = i;
            break;
        }
        i++;
        if (i >= 12) {
            index = -1;
            break;
        }
    }
    Data = static_cast<tModelRecord*>(D_00337CE8.func_00185D68(index));
}
#endif

INCLUDE_ASM("object/objnodes", _$_14cSkyBoxObjNode);
#ifdef SKIP_ASM
cSkyBoxObjNode::~cSkyBoxObjNode()
{
}
#endif

INCLUDE_ASM("object/objnodes", func_0017DF00__14cSkyBoxObjNode);
#ifdef SKIP_ASM
// Draws the sky box around the current view, in full ambient light and behind everything else.
void cSkyBoxObjNode::func_0017DF00()
{
    if (Data == 0) {
        return;
    }
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    t4Matrix transform = t4Matrix::Identity;
    transform.Rows[3].Quad = D_00337C58->Unknown730->func_00181D28()->View.Position.Quad;
    tLightMats lights;
    t4Vector direction0(0.0f, 0.0f, 0.0f, 0.0f);
    t4Vector direction1(0.0f, 0.0f, 0.0f, 0.0f);
    t4Vector direction2(0.0f, 0.0f, 0.0f, 0.0f);
    t4Vector colour0(0.0f, 0.0f, 0.0f, 0.0f);
    t4Vector colour1(0.0f, 0.0f, 0.0f, 0.0f);
    t4Vector colour2(0.0f, 0.0f, 0.0f, 0.0f);
    t4Vector ambient(1.0f, 1.992f, 1.992f, 1.992f);
    func_001CE140(&lights, &ambient, &direction0, &colour0, &direction1, &colour1, &direction2, &colour2);
    int previous = graphics->func_001E9448();
    graphics->func_001E9458(0);
    graphics->func_001E9338(1, 0);
    graphics->func_001E94E8(1);
    graphics->func_001E9478(2, 0, 0.08f);
    graphics->RenderModel(Data, Data->UnknownC, transform, &lights.Matrix0, 0, 0);
    graphics->func_001E9478(0, 2, 0.08f);
    graphics->func_001E94E8(0);
    graphics->func_001E9338(0, 0);
    graphics->func_001E9458(previous);
}
#endif

INCLUDE_ASM("object/objnodes", _GLOBAL_$I$func_0017DF00__15cTerrainObjNode);

INCLUDE_RODATA("object/objnodes", _vt$14cSkyBoxObjNode);

INCLUDE_RODATA("object/objnodes", _vt$14cModelsObjNode);

INCLUDE_RODATA("object/objnodes", _vt$15cTerrainObjNode);

INCLUDE_ASM("object/objnodes", __tf14cSkyBoxObjNode);

INCLUDE_ASM("object/objnodes", _$_14cModelsObjNode);
#ifdef SKIP_ASM
cModelsObjNode::~cModelsObjNode()
{
}
#endif

INCLUDE_ASM("object/objnodes", __14cModelsObjNodei);

INCLUDE_ASM("object/objnodes", __tf14cModelsObjNode);

INCLUDE_ASM("object/objnodes", _$_15cTerrainObjNode);
#ifdef SKIP_ASM
cTerrainObjNode::~cTerrainObjNode()
{
}
#endif

INCLUDE_ASM("object/objnodes", __15cTerrainObjNodei);

INCLUDE_ASM("object/objnodes", __tf15cTerrainObjNode);
