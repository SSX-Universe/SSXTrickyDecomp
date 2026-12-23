// Descriptive file name (the real one isn't known).
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "objnodes.h"
#endif
#include "object/objnodes.h"
#include <stdio.h>
#include "stricmp.h"
#ifdef SKIP_ASM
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
    Data = static_cast<cSkyBoxData*>(D_00337CE8.func_00185D68(index));
}
#endif

INCLUDE_ASM("object/objnodes", _$_14cSkyBoxObjNode);
#ifdef SKIP_ASM
cSkyBoxObjNode::~cSkyBoxObjNode()
{
}
#endif

INCLUDE_ASM("object/objnodes", func_0017DF00__14cSkyBoxObjNode);

INCLUDE_ASM("object/objnodes", _GLOBAL_$I$func_0017DF00__15cTerrainObjNode);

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
