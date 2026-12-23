#include "common.h"
#ifdef SKIP_ASM
#include "ai/ai.h"
#include "bx/appman.h"
#include "stdio.h"
#include "string.h"
#include "realmem.h"
#endif

INCLUDE_ASM("_Unknown/tu_00186268", __12cAIUnknown64);
#ifdef SKIP_ASM
cAIUnknown64::cAIUnknown64()
{
    func_00186348();
}
#endif

INCLUDE_ASM("_Unknown/tu_00186268", _$_12cAIUnknown64);
#ifdef SKIP_ASM
cAIUnknown64::~cAIUnknown64()
{
    func_00186348();
}
#endif

INCLUDE_ASM("_Unknown/tu_00186268", func_00186268__12cAIUnknown64);
#ifdef SKIP_ASM
// Fills the list with the models of the character table, all but the one at index 12.
int cAIUnknown64::func_00186268()
{
    Unknown000 = 0;
    for (int i = 0; i < 13; i++) {
        if (i != 12) {
            libc__strcpy_newlib_(Unknown004[Unknown000].Name, D_00332F28[i].Unknown10);
            sprintf(Unknown004[Unknown000].Path, "data/models/%s.big", D_00332F28[i].Unknown14);
            Unknown004[Unknown000].Unknown80 = D_00332F28[i].Unknown00;
            Unknown000++;
        }
    }
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00186268", func_00186348__12cAIUnknown64);
#ifdef SKIP_ASM
// Empties the list.
void cAIUnknown64::func_00186348()
{
    Unknown000 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00186268", func_00186350__FP12cAIUnknown64i);
#ifdef SKIP_ASM
const char* func_00186350(cAIUnknown64* list, int index)
{
    return list->Unknown004[index].Name;
}
#endif

INCLUDE_ASM("_Unknown/tu_00186268", func_00186368__12cAIUnknown64i);
#ifdef SKIP_ASM
char* cAIUnknown64::func_00186368(int index)
{
    return Unknown004[index].Path;
}
#endif

INCLUDE_ASM("_Unknown/tu_00186268", func_00186380__12cAIUnknown64PCc);
#ifdef SKIP_ASM
// The index of the entry with this name, or the number of entries when there is none.
int cAIUnknown64::func_00186380(const char* name)
{
    int i;
    for (i = 0; i < Unknown000; i++) {
        if (libc__strcmp(name, Unknown004[i].Name) == 0) {
            break;
        }
    }
    return i;
}
#endif

INCLUDE_ASM("_Unknown/tu_00186268", func_001863F8__12cAIUnknown64i);
#ifdef SKIP_ASM
// The index of the entry with this id, or -1.
int cAIUnknown64::func_001863F8(int value)
{
    for (int i = 0; i < Unknown000; i++) {
        if (Unknown004[i].Unknown80 == value) {
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00186268", func_00186440__12cAIUnknown64i);
#ifdef SKIP_ASM
// The id of an entry, at most 13.
int cAIUnknown64::func_00186440(int index)
{
    int id = Unknown004[index].Unknown80;
    if (id >= 14) {
        id = 13;
    }
    return id;
}
#endif

INCLUDE_ASM("_Unknown/tu_00186268", func_00186460__FPv);
#ifdef SKIP_ASM
// The same code as operator delete, once more.
void func_00186460(void* block)
{
    int offset = reinterpret_cast<int>(block) - D_00345E48.Start;
    int inPool = 0;
    if (offset > 0) {
        inPool = offset < D_00345E48.Size;
    }
    if (inPool) {
        func_0023D420(&D_00345E48, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
