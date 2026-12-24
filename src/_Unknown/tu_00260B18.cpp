#include "common.h"
#ifdef SKIP_ASM
#include "main/courseresolve_ps2.h"
#include "math/eamath.h"
#include "object/scriptnode.h"
#include "string.h"
#include "ui/basiccolours.h"
#include "ui/overlaycolours.h"

// Descriptive name: a value kept inside a range, as in tu_0025EDF0.
inline int clampCell(int value, int low, int high)
{
    return value < low ? low : high < value ? high : value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00260B18", getINodeAt__17cObjUnknown346488RC8t4VectorPiT2);
#ifdef SKIP_ASM
tPS2INode* cObjUnknown346488::getINodeAt(const t4Vector& position, int* x, int* y)
{
    cAIUnknownRefTable* table = Resolver.RefMan.Table;
    if (!table) {
        return 0;
    }
    int nodeSize = static_cast<int>(table->Unknown28 / table->INodeWide);
    *x = static_cast<int>((position.Vector.X - table->Unknown04) / nodeSize);
    *y = static_cast<int>((position.Vector.Y - table->Unknown08) / nodeSize);
    return getINode(*x, *y);
}
#endif

INCLUDE_ASM("_Unknown/tu_00260B18", getINode__17cObjUnknown346488ii);
#ifdef SKIP_ASM
tPS2INode* cObjUnknown346488::getINode(int x, int y)
{
    if (x < 0 || x >= Resolver.RefMan.Table->Unknown2C * Resolver.RefMan.Table->INodeWide || !Resolver.RefMan.Table || y < 0 ||
        y >= Resolver.RefMan.Table->Unknown30 * Resolver.RefMan.Table->INodeWide) {
        return 0;
    }
    int groupX = x / Resolver.RefMan.Table->INodeWide;
    int groupY = y / Resolver.RefMan.Table->INodeWide;
    int index = clampCell(groupX, 0, Resolver.RefMan.Table->Unknown2C - 1) +
                clampCell(groupY, 0, Resolver.RefMan.Table->Unknown30 - 1) * Resolver.RefMan.Table->Unknown2C;
    tPS2TGroup* group = static_cast<tPS2TGroup*>(Resolver.RefMan.Table->Objects[index]);
    if (!group) {
        return 0;
    }
    return &group->Unknown38INodes[(y - groupY * Resolver.RefMan.Table->INodeWide) * Resolver.RefMan.Table->INodeWide +
                                   (x - groupX * Resolver.RefMan.Table->INodeWide)];
}
#endif

INCLUDE_ASM("_Unknown/tu_00260B18", getSphereTreeInfo__17cObjUnknown346488PC15tInstanceRecord);
#ifdef SKIP_ASM
tSphereTreeList* cObjUnknown346488::getSphereTreeInfo(const tInstanceRecord* inst)
{
    return &SphereTrees[inst->UnknownEC->Unknown12];
}
#endif

INCLUDE_ASM("_Unknown/tu_00260B18", getGroupPatch__FP16cAIUnknownRefManiii);
#ifdef SKIP_ASM
// 83.1%, see doc/problematic_functions.md
// Descriptive name: Returns a patch by its group, node and number, 0 for group 0xFFFF.
void* getGroupPatch(cAIUnknownRefMan* man, int group, int node, int patch)
{
    if (group == 0xFFFF) {
        return 0;
    }
    tPS2TGroup* entry = static_cast<tPS2TGroup*>(man->Table->Objects[group]);
    tPS2INode* inode = &entry->INodes[node];
    return inode->Patches[patch].Pointer;
}
#endif

INCLUDE_ASM("_Unknown/tu_00260B18", func_00260D00__Fv);
#ifdef SKIP_ASM
int func_00260D00()
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00260B18", getINodeInGroup__17cObjUnknown346488PC10tPS2TGroupff);
#ifdef SKIP_ASM
tPS2INode* cObjUnknown346488::getINodeInGroup(const tPS2TGroup* group, float x, float y)
{
    int column = clampCell(static_cast<int>(Resolver.RefMan.Table->INodeWide * (x + Resolver.RefMan.Table->Unknown28 * 0.5f) /
                                            Resolver.RefMan.Table->Unknown28),
                           0, Resolver.RefMan.Table->INodeWide - 1);
    int row = clampCell(static_cast<int>(Resolver.RefMan.Table->INodeWide * (y + Resolver.RefMan.Table->Unknown28 * 0.5f) /
                                         Resolver.RefMan.Table->Unknown28),
                        0, Resolver.RefMan.Table->INodeWide - 1);
    return &group->Unknown38INodes[row * Resolver.RefMan.Table->INodeWide + column];
}
#endif

INCLUDE_ASM("_Unknown/tu_00260B18", findNamedScript__FP17cObjUnknown346488PCc);
#ifdef SKIP_ASM
int findNamedScript(cObjUnknown346488* table, const char* name)
{
    if (table->Scripts) {
        for (int i = 0; i < table->Scripts->NumNamedScripts; i++) {
            if (stricmp_(name, table->Scripts->NamedScripts[i].Name) == 0) {
                return i;
            }
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00260B18", getNamedScript__FP17cObjUnknown346488i);
#ifdef SKIP_ASM
tScriptData* getNamedScript(cObjUnknown346488* table, int script)
{
    if (table->Scripts && script >= 0) {
        return &table->Scripts->NamedScripts[script].Script;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00260B18", _GLOBAL_$D$getINodeAt__17cObjUnknown346488RC8t4VectorPiT2);

INCLUDE_ASM("_Unknown/tu_00260B18", _GLOBAL_$I$getINodeAt__17cObjUnknown346488RC8t4VectorPiT2);

INCLUDE_ASM("_Unknown/tu_00260B18", clearGroups__17cObjUnknown346488);
#ifdef SKIP_ASM
void cObjUnknown346488::clearGroups()
{
    Unknown3C.clear();
}
#endif

INCLUDE_ASM("_Unknown/tu_00260B18", addGroup__17cObjUnknown346488P10tPS2TGroup);
#ifdef SKIP_ASM
void cObjUnknown346488::addGroup(tPS2TGroup* group)
{
    Unknown3C.addGroup(group);
}
#endif

#ifdef SKIP_ASM
cObjUnknown346488 gCourseData;
#endif

INCLUDE_ASM("_Unknown/tu_00260B18", _$_15tSphereTreeList);
#ifdef SKIP_ASM
tSphereTreeList::~tSphereTreeList()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00260B18", _$_14cUnknown25EC60);
#ifdef SKIP_ASM
cUnknown25EC60::~cUnknown25EC60()
{
}
#endif
