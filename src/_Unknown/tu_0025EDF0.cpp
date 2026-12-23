#include "common.h"

#ifdef SKIP_ASM
#include "object/scriptnode.h"
#include "object/railmannode.h"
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

INCLUDE_ASM("_Unknown/tu_0025EDF0", func_00260108__FP16cAIUnknownRefManPv);

INCLUDE_ASM("_Unknown/tu_0025EDF0", func_00260278__FP17cObjUnknown346488PC14cAIUnknownViewi);

INCLUDE_ASM("_Unknown/tu_0025EDF0", func_00260458__FP17cObjUnknown346488PC14cAIUnknownViewf);

INCLUDE_ASM("_Unknown/tu_0025EDF0", func_002606F8);

INCLUDE_ASM("_Unknown/tu_0025EDF0", func_00260898);

void func_002609A0()
{
}

INCLUDE_ASM("_Unknown/tu_0025EDF0", func_002609A8);

INCLUDE_ASM("_Unknown/tu_0025EDF0", func_002609B0__FP16cAIUnknownRefMani);
#ifdef SKIP_ASM
tRailResource* func_002609B0(cAIUnknownRefMan* man, int id)
{
    return reinterpret_cast<tRailResource*>(man->func_00254B20(id));
}
#endif

INCLUDE_ASM("_Unknown/tu_0025EDF0", func_002609D0);
