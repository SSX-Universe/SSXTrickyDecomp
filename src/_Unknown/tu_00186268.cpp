#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#include "object/objunknown346488.h"
#include "main/gamedata.h"
#include "bx/appman.h"
#include "stdio.h"
#include "string.h"
#include "realmem.h"
#endif

INCLUDE_ASM("_Unknown/tu_00186268", __12cAIUnknown64);
#ifdef SKIP_ASM
cAIUnknown64::cAIUnknown64()
{
    clear();
}
#endif

INCLUDE_ASM("_Unknown/tu_00186268", _$_12cAIUnknown64);
#ifdef SKIP_ASM
cAIUnknown64::~cAIUnknown64()
{
    clear();
}
#endif

INCLUDE_ASM("_Unknown/tu_00186268", fill__12cAIUnknown64);
#ifdef SKIP_ASM
// Fills the list with the models of the character table, all but the one at index 12.
int cAIUnknown64::fill()
{
    Unknown000 = 0;
    for (int i = 0; i < 13; i++) {
        if (i != 12) {
            libc__strcpy_newlib_(Unknown004[Unknown000].Name, gVenueRecords[i].Unknown10);
            sprintf(Unknown004[Unknown000].Path, "data/models/%s.big", gVenueRecords[i].Unknown14);
            Unknown004[Unknown000].Unknown80 = gVenueRecords[i].Unknown00;
            Unknown000++;
        }
    }
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00186268", clear__12cAIUnknown64);
#ifdef SKIP_ASM
// Empties the list.
void cAIUnknown64::clear()
{
    Unknown000 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00186268", getModelEntryName__FP12cAIUnknown64i);
#ifdef SKIP_ASM
const char* getModelEntryName(cAIUnknown64* list, int index)
{
    return list->Unknown004[index].Name;
}
#endif

INCLUDE_ASM("_Unknown/tu_00186268", getPath__12cAIUnknown64i);
#ifdef SKIP_ASM
char* cAIUnknown64::getPath(int index)
{
    return Unknown004[index].Path;
}
#endif

INCLUDE_ASM("_Unknown/tu_00186268", findName__12cAIUnknown64PCc);
#ifdef SKIP_ASM
// The index of the entry with this name, or the number of entries when there is none.
int cAIUnknown64::findName(const char* name)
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

INCLUDE_ASM("_Unknown/tu_00186268", findId__12cAIUnknown64i);
#ifdef SKIP_ASM
// The index of the entry with this id, or -1.
int cAIUnknown64::findId(int value)
{
    for (int i = 0; i < Unknown000; i++) {
        if (Unknown004[i].Unknown80 == value) {
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00186268", getId__12cAIUnknown64i);
#ifdef SKIP_ASM
// The id of an entry, at most 13.
int cAIUnknown64::getId(int index)
{
    int id = Unknown004[index].Unknown80;
    if (id >= 14) {
        id = 13;
    }
    return id;
}
#endif

INCLUDE_ASM("_Unknown/tu_00186268", func_00186460__FPv);
