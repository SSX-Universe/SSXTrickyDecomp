#include "common.h"

#ifdef SKIP_ASM
#include "object/scriptnode.h"
#include "object/railmannode.h"
#include "main/courseresolve_ps2.h"
#include "main/gamedata.h"
#include "math/eamath.h"
#include "ai/ai.h"
#include "bx/appman.h"
#include "render/ps2graphicsman.h"
#include "main/loadmodules.h"
#include "filesys.h"
#include "filesys_internal.h"
#include "realmem.h"
#include "shape.h"
#include <string.h>

extern tAIUnknownRoster D_0032DB6C;
int func_002609D0(cAIUnknownRefMan* man, const char* name, int** textures);
void func_002606F8(cAIUnknownRefMan* man, const char* name);
void func_00260898(cAIUnknownRefMan* man, const char* name);
int func_002609A8();
#endif

INCLUDE_ASM("_Unknown/tu_0025EDF0", func_0025EDF0__FP17cObjUnknown346488i);

INCLUDE_ASM("_Unknown/tu_0025EDF0", func_0025F498__FP17cObjUnknown346488i);

INCLUDE_ASM("_Unknown/tu_0025EDF0", func_0025F598);

INCLUDE_ASM("_Unknown/tu_0025EDF0", func_0025FD40);

INCLUDE_ASM("_Unknown/tu_0025EDF0", func_0025FE78__FP17cObjUnknown346488P15tInstanceRecordi);
#ifdef SKIP_ASM
// 97.2%, see doc/problematic_functions.md
int func_0025FE78(cObjUnknown346488* table, tInstanceRecord* inst, int index)
{
    if (!inst->UnknownEC) {
        return -1;
    }
    tCourseScripts* scripts = reinterpret_cast<tCourseScripts*>(table->ScriptBase);
    int row = inst->UnknownEC->Index;
    if (!scripts || row < 0) {
        return -1;
    }
    return scripts->Indices[row][index];
}
#endif

INCLUDE_ASM("_Unknown/tu_0025EDF0", func_0025FEB8__FP17cObjUnknown346488i);
#ifdef SKIP_ASM
tScriptData* func_0025FEB8(cObjUnknown346488* table, int script)
{
    tCourseScripts* scripts = reinterpret_cast<tCourseScripts*>(table->ScriptBase);
    return &scripts->Scripts[script];
}
#endif

INCLUDE_ASM("_Unknown/tu_0025EDF0", func_0025FED0__FP16cAIUnknownRefManPv);
#ifdef SKIP_ASM
void func_0025FED0(cAIUnknownRefMan* man, void* object)
{
    tPS2TGroup* group = static_cast<tPS2TGroup*>(object);
    for (int i = 0; i < man->Table->NumINodes; i++) {
        tPS2INode* inode = &group->Unknown38INodes[i];
        if (inode->NumModelsAndGemsInside) {
            tInstanceRecord** refs = inode->Models;
            int count = inode->NumModelsInside;
            if (D_0032DB6C.Unknown320 == 3 || D_0032DB6C.Unknown320 == 5) {
                count = inode->NumModelsAndGemsInside;
            }
            for (int j = 0; j < count; j++, refs++) {
                tInstanceRecord* inst = *refs;
                inst->m_iFlags |= 0x100;
                if (inst->m_pActiveNode) {
                    if (inst->m_pActiveNode->func_0013B7D0() && inst->m_pActiveNode->func_0013B7B8()) {
                        inst->m_pActiveNode->func_0013B7C0();
                    }
                } else {
                    int script = func_0025FE78(reinterpret_cast<cObjUnknown346488*>(man), inst, 0);
                    if (script != -1) {
                        func_0013D538(script, inst);
                    }
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0025EDF0", func_00260060__FP16cAIUnknownRefManPv);
#ifdef SKIP_ASM
// 56.3%, see doc/problematic_functions.md
void func_00260060(cAIUnknownRefMan* man, void* object)
{
    tPS2TGroup* group = static_cast<tPS2TGroup*>(object);
    cAIUnknownRefTable* table = man->Table;
    tPS2INode* inodes = group->Unknown38INodes;
    for (int i = 0; i < table->NumINodes; i++) {
        tPS2INode* inode = &inodes[i];
        if (inode->NumModelsAndGemsInside) {
            tInstanceRecord** inst = inode->Models;
            int count = inode->NumModelsInside;
            if (D_0032B390.Roster.Unknown320 == 3 || D_0032B390.Roster.Unknown320 == 5) {
                count = inode->NumModelsAndGemsInside;
            }
            for (int j = 0; j < count; j++) {
                (*inst)->m_iFlags |= 0x100;
                inst++;
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0025EDF0", func_00260108__FP16cAIUnknownRefManPv);
#ifdef SKIP_ASM
void func_00260108(cAIUnknownRefMan* man, void* object)
{
    tPS2TGroup* group = static_cast<tPS2TGroup*>(object);
    for (int i = 0; i < man->Table->NumINodes; i++) {
        tPS2INode* inode = &group->Unknown38INodes[i];
        if (inode->NumModelsAndGemsInside) {
            tInstanceRecord** refs = inode->Models;
            int count = inode->NumModelsInside;
            if (D_0032DB6C.Unknown320 == 3 || D_0032DB6C.Unknown320 == 5) {
                count = inode->NumModelsAndGemsInside;
            }
            for (int j = 0; j < count; j++, refs++) {
                tInstanceRecord* inst = *refs;
                inst->m_iFlags &= 0xFFFFFEFF;
                if (inst->m_pActiveNode && inst->m_pActiveNode->ObjNodeType == 5) {
                    continue;
                }
                int script = func_0025FE78(reinterpret_cast<cObjUnknown346488*>(man), inst, 2);
                if (script != -1) {
                    func_0013D538(script, inst);
                } else if (inst->m_pActiveNode) {
                    inst->m_pActiveNode->loseFocus();
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0025EDF0", func_00260278__FP17cObjUnknown346488PC14cAIUnknownViewi);
#ifdef SKIP_ASM
// 96.0%, see doc/problematic_functions.md
// Descriptive name: inlined twice below.
inline int clampCell(int value, int low, int high)
{
    return value < low ? low : high < value ? high : value;
}

void func_00260278(cObjUnknown346488* obj, const cAIUnknownView* view, int count)
{
    int minX = 0x7FFFFFFF;
    int minY = 0x7FFFFFFF;
    int maxX = 0;
    int maxY = 0;
    obj->func_00260F90();
    cAIUnknownRefTable* table = D_00346488.Resolver.Table;
    float viewX = view->Position.Vector.X;
    float viewY = view->Position.Vector.Y;
    int x = EA::Math::floatToInt((viewX - table->Unknown04 + table->Unknown28) / table->Unknown28) - 1;
    int y = EA::Math::floatToInt((viewY - table->Unknown08 + table->Unknown28) / table->Unknown28) - 1;
    int lowX = x - count;
    if (lowX >= minX) {
        lowX = minX;
    }
    minY = minY <? y - count;
    maxX = maxX >? x + count;
    maxY = maxY >? y + count;
    minX = lowX >? 0;
    minY = minY >? 0;
    maxX = maxX <? table->Unknown2C - 1;
    maxY = maxY <? table->Unknown30 - 1;
    for (int i = minX; i <= maxX; i++) {
        for (int j = minY; j <= maxY; j++) {
            cAIUnknownRefTable* groups = obj->Resolver.Table;
            int column = clampCell(i, 0, groups->Unknown2C - 1);
            int row = clampCell(j, 0, groups->Unknown30 - 1);
            tPS2TGroup* group = static_cast<tPS2TGroup*>(groups->Objects[row * groups->Unknown2C + column]);
            if (group) {
                obj->func_00260F98(group);
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0025EDF0", func_00260458__FP17cObjUnknown346488PC14cAIUnknownViewf);
#ifdef SKIP_ASM
// Clips the listed groups, and the nodes of a group that is partly in view, against the view.
void func_00260458(cObjUnknown346488* obj, const cAIUnknownView* view, float value)
{
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    tPS2TGroup* group;
    for (int i = 0; i < 0xA2 && (group = obj->Unknown3C.func_0025ECB8(i)) != 0; i++) {
        t4Vector min;
        t4Vector max;
        min = t4Vector(group->BBoxMin[0], group->BBoxMin[1], group->BBoxMin[2], 1.0f);
        max = t4Vector(group->BBoxMax[0], group->BBoxMax[1], group->BBoxMax[2], 1.0f);
        int clip = graphics->func_001E1B10(min, max);
        group->NodesInView = 0;
        group->NodesWhollyInView = 0;
        switch (clip) {
        case 0:
            group->NodesWhollyInView = group->NodesInView = -1;
            break;
        case 1:
            break;
        case 2:
            for (int j = 0; j < D_00346488.Resolver.Table->NumINodes; j++) {
                tPS2INode* inode = &group->Unknown38INodes[j];
                if (!inode->isEmpty()) {
                    t4Vector nodeMin(*reinterpret_cast<const t3Vector*>(inode->BBoxMin), 1.0f);
                    t4Vector nodeMax(*reinterpret_cast<const t3Vector*>(inode->BBoxMax), 1.0f);
                    switch (graphics->func_001E1B10(nodeMin, nodeMax)) {
                    case 0:
                        group->NodesInView |= 1 << j;
                        group->NodesWhollyInView |= 1 << j;
                        break;
                    case 1:
                        break;
                    case 2:
                        group->NodesInView |= 1 << j;
                        break;
                    }
                }
            }
            break;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0025EDF0", func_002606F8__FP16cAIUnknownRefManPCc);
#ifdef SKIP_ASM
void func_002606F8(cAIUnknownRefMan* man, const char* name)
{
    int* textures;
    func_002609D0(man, name, &textures);
    int count = man->Header->Unknown14;
    for (int i = 0; i < count; i++) {
        tAIUnknownRef48* material = man->func_00254AF0(i);
        for (int j = 0; j < 4; j++) {
            if (material->Unknown00[j] >= 0) {
                material->Unknown00[j] = textures[material->Unknown00[j]];
            }
        }
        tAIUnknownRefTextures* flip = material->Unknown44Textures;
        if (flip) {
            int* texture = flip->Textures;
            for (int k = 0; k < flip->Count; k++) {
                *texture = textures[*texture];
                texture++;
            }
            material->Unknown00[0] = flip->Textures[0];
        }
    }
    int patches = man->Header->Unknown08;
    for (int n = 0; n < patches; n++) {
        tAIUnknownRef1C0* patch = man->func_002549F8(n);
        for (int m = 0; m < 4; m++) {
            if (patch->Unknown1B0[m] >= 0 && ((patch->Unknown1AC >> (m * 3)) & 7) == 1) {
                patch->Unknown1B0[m] = textures[patch->Unknown1B0[m]];
            }
        }
    }
    delete[] textures;
}
#endif

INCLUDE_ASM("_Unknown/tu_0025EDF0", func_00260898__FP16cAIUnknownRefManPCc);
#ifdef SKIP_ASM
void func_00260898(cAIUnknownRefMan* man, const char* name)
{
    int* textures;
    bool loaded = func_002609D0(man, name, &textures) != 0;
    int count = man->Header->Unknown08;
    for (int i = 0; i < count; i++) {
        tAIUnknownRef1C0* patch = man->func_002549F8(i);
        for (int j = 0; j < 4; j++) {
            if (patch->Unknown1B0[j] >= 0 && ((patch->Unknown1AC >> (j * 3)) & 7) == 5) {
                if (loaded) {
                    patch->Unknown1B0[j] = textures[patch->Unknown1B0[j]];
                } else {
                    patch->Unknown1B0[j] = -1;
                }
            }
        }
    }
    if (loaded) {
        delete[] textures;
    }
}
#endif

void func_002609A0()
{
}

INCLUDE_ASM("_Unknown/tu_0025EDF0", func_002609A8__Fv);
#ifdef SKIP_ASM
int func_002609A8()
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0025EDF0", func_002609B0__FP16cAIUnknownRefMani);
#ifdef SKIP_ASM
tRailResource* func_002609B0(cAIUnknownRefMan* man, int id)
{
    return reinterpret_cast<tRailResource*>(man->func_00254B20(id));
}
#endif

INCLUDE_ASM("_Unknown/tu_0025EDF0", func_002609D0__FP16cAIUnknownRefManPCcPPi);
#ifdef SKIP_ASM
// Loads every image of a shape file as a texture, and hands back the table from its index to the texture.
int func_002609D0(cAIUnknownRefMan* man, const char* name, int** textures)
{
    if (!FILE_exists(name)) {
        return 0;
    }
    SHAPEFILE* file = static_cast<SHAPEFILE*>(FILE_loadpack(name, 0x10));
    int* ids = new ("texidmap", 0x10) int[file->num];
    for (int i = 0; i < file->num; i++) {
        char shapeName[5];
        memset(shapeName, 0, sizeof(shapeName));
        SHAPE_name(file, i, shapeName);
        SHAPE* shape = static_cast<SHAPE*>(SHAPE_pointer(file, i));
        if (shape) {
            ids[i] = D_00337C58->Unknown724->AddTexture(shape, "wrld", static_cast<eGMTexLockType>(0));
        }
    }
    REAL__MEM_free(file);
    *textures = ids;
    return 1;
}
#endif
