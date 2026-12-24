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

INCLUDE_ASM("_Unknown/tu_00186268", __14cModelNameList);
#ifdef SKIP_ASM
cModelNameList::cModelNameList()
{
    clear();
}
#endif

INCLUDE_ASM("_Unknown/tu_00186268", _$_14cModelNameList);
#ifdef SKIP_ASM
cModelNameList::~cModelNameList()
{
    clear();
}
#endif

INCLUDE_ASM("_Unknown/tu_00186268", fill__14cModelNameList);
#ifdef SKIP_ASM
// Fills the list with the models of the character table, all but the one at index 12.
int cModelNameList::fill()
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

INCLUDE_ASM("_Unknown/tu_00186268", clear__14cModelNameList);
#ifdef SKIP_ASM
// Empties the list.
void cModelNameList::clear()
{
    Unknown000 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00186268", getModelEntryName__FP14cModelNameListi);
#ifdef SKIP_ASM
const char* getModelEntryName(cModelNameList* list, int index)
{
    return list->Unknown004[index].Name;
}
#endif

INCLUDE_ASM("_Unknown/tu_00186268", getPath__14cModelNameListi);
#ifdef SKIP_ASM
char* cModelNameList::getPath(int index)
{
    return Unknown004[index].Path;
}
#endif

INCLUDE_ASM("_Unknown/tu_00186268", findName__14cModelNameListPCc);
#ifdef SKIP_ASM
// The index of the entry with this name, or the number of entries when there is none.
int cModelNameList::findName(const char* name)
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

INCLUDE_ASM("_Unknown/tu_00186268", findId__14cModelNameListi);
#ifdef SKIP_ASM
// The index of the entry with this id, or -1.
int cModelNameList::findId(int value)
{
    for (int i = 0; i < Unknown000; i++) {
        if (Unknown004[i].Unknown80 == value) {
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00186268", getId__14cModelNameListi);
#ifdef SKIP_ASM
// The id of an entry, at most 13.
int cModelNameList::getId(int index)
{
    int id = Unknown004[index].Unknown80;
    if (id >= 14) {
        id = 13;
    }
    return id;
}
#endif

INCLUDE_ASM("_Unknown/tu_00186268", func_00186460__FPv);
