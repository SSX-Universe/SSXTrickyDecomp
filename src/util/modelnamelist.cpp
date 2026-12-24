#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#include "object/objunknown346488.h"
#include "main/gamedata.h"
#include "util/modelnamelist.h"
#include "stdio.h"
#include "string.h"
#include "realmem.h"
#endif

INCLUDE_ASM("util/modelnamelist", __14cModelNameList);
#ifdef SKIP_ASM
cModelNameList::cModelNameList()
{
    clear();
}
#endif

INCLUDE_ASM("util/modelnamelist", _$_14cModelNameList);
#ifdef SKIP_ASM
cModelNameList::~cModelNameList()
{
    clear();
}
#endif

INCLUDE_ASM("util/modelnamelist", fill__14cModelNameList);
#ifdef SKIP_ASM
int cModelNameList::fill()
{
    NumEntries = 0;
    for (int i = 0; i <= kVenueFe; i++) {
        if (i != kVenueFe) { // the menus have no course
            libc__strcpy_newlib_(Entries[NumEntries].Name, gVenueRecords[i].Unknown10);
            sprintf(Entries[NumEntries].Path, "data/models/%s.big", gVenueRecords[i].Unknown14);
            Entries[NumEntries].Venue = gVenueRecords[i].Unknown00;
            NumEntries++;
        }
    }
    return 1;
}
#endif

INCLUDE_ASM("util/modelnamelist", clear__14cModelNameList);
#ifdef SKIP_ASM
void cModelNameList::clear()
{
    NumEntries = 0;
}
#endif

INCLUDE_ASM("util/modelnamelist", getModelEntryName__FP14cModelNameListi);
#ifdef SKIP_ASM
const char* getModelEntryName(cModelNameList* list, int index)
{
    return list->Entries[index].Name;
}
#endif

INCLUDE_ASM("util/modelnamelist", getPath__14cModelNameListi);
#ifdef SKIP_ASM
char* cModelNameList::getPath(int index)
{
    return Entries[index].Path;
}
#endif

INCLUDE_ASM("util/modelnamelist", findName__14cModelNameListPCc);
#ifdef SKIP_ASM
int cModelNameList::findName(const char* name)
{
    int i;
    for (i = 0; i < NumEntries; i++) {
        if (libc__strcmp(name, Entries[i].Name) == 0) {
            break;
        }
    }
    return i;
}
#endif

INCLUDE_ASM("util/modelnamelist", findId__14cModelNameListi);
#ifdef SKIP_ASM
int cModelNameList::findId(int venue)
{
    for (int i = 0; i < NumEntries; i++) {
        if (Entries[i].Venue == venue) {
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("util/modelnamelist", getId__14cModelNameListi);
#ifdef SKIP_ASM
int cModelNameList::getId(int index)
{
    int venue = Entries[index].Venue;
    if (venue >= COURSE_NONE + 1) {
        venue = COURSE_NONE;
    }
    return venue;
}
#endif

INCLUDE_ASM("util/modelnamelist", func_00186460__FPv);
