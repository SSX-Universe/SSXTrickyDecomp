#include "common.h"

#ifdef SKIP_ASM
#include "object/scriptnode.h"
#include "object/railmannode.h"
#include "main/courseresolve_ps2.h"
#include "main/gamedata.h"

extern tAIUnknownRoster D_0032DB6C;
int func_002609D0(cAIUnknownRefMan* man, const char* name, int** textures);
void func_002606F8(cAIUnknownRefMan* man, const char* name);
void func_00260898(cAIUnknownRefMan* man, const char* name);
int func_002609A8();
#endif

INCLUDE_ASM("_Unknown/tu_0025EDF0", func_0025EDF0);

INCLUDE_ASM("_Unknown/tu_0025EDF0", func_0025F498);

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

INCLUDE_ASM("_Unknown/tu_0025EDF0", func_00260458__FP17cObjUnknown346488PC14cAIUnknownViewf);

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
