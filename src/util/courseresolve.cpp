// Descriptive file name (the real one isn't known).
#include "common.h"
#include "util/courseresolve.h"

INCLUDE_ASM("util/courseresolve", func_00185B18__21cCourseResolveUnknowni);
#ifdef SKIP_ASM
// Loads the files of the course with this id into the slots.
// 83.6%, see doc/problematic_functions.md
void cCourseResolveUnknown::func_00185B18(int id)
{
    tCourseEntry* course = 0;
    for (int i = 0; D_003880C0[i].Id >= 0; i++) {
        if (D_003880C0[i].Id == id) {
            course = &D_003880C0[i];
            break;
        }
    }
    if (course) {
        for (int j = 0; j < course->Count; j++) {
            Slots[course->Files[j]] = func_00185C28(D_00337CB8[course->Files[j]]);
        }
    }
}
#endif

INCLUDE_ASM("util/courseresolve", func_00185C28__21cCourseResolveUnknownPCc);

INCLUDE_ASM("util/courseresolve", func_00185D50__21cCourseResolveUnknowni);
#ifdef SKIP_ASM
void* cCourseResolveUnknown::func_00185D50(int index)
{
    return &Resolvers[index];
}
#endif

INCLUDE_ASM("util/courseresolve", func_00185D68__21cCourseResolveUnknowni);
#ifdef SKIP_ASM
void* cCourseResolveUnknown::func_00185D68(int slot)
{
    int resolver = Slots[slot];
    if (resolver >= 0) {
        return Resolvers[resolver].func_002522E0(0);
    }
    return 0;
}
#endif

INCLUDE_ASM("util/courseresolve", func_00185DB8__Fv);
#ifdef SKIP_ASM
int func_00185DB8()
{
    return -1;
}
#endif

INCLUDE_ASM("util/courseresolve", func_00185DC0__21cCourseResolveUnknown);
#ifdef SKIP_ASM
int cCourseResolveUnknown::func_00185DC0()
{
    return NumLoaded;
}
#endif

INCLUDE_ASM("util/courseresolve", func_00185DC8__21cCourseResolveUnknowni);
#ifdef SKIP_ASM
void cCourseResolveUnknown::func_00185DC8(int value)
{
    NumLoaded = value;
}
#endif

INCLUDE_ASM("util/courseresolve", func_00185DD0);

INCLUDE_ASM("util/courseresolve", func_00185F80__Fv);
#ifdef SKIP_ASM
void func_00185F80()
{
    D_00337CE8.~cCourseResolveUnknown();
}
#endif

INCLUDE_ASM("util/courseresolve", func_00185F90__Fv);
#ifdef SKIP_ASM
// Sets up the global: constructs its ten resolvers, counts the courses and clears the slots.
// 89.2%, see doc/problematic_functions.md
void func_00185F90()
{
    cCourseResolveUnknown* p = &D_00337CE8;
    cCourseResolve* r = p->Resolvers;
    int i = 9;
    do {
        new (r) cCourseResolve;
        i--;
        r++;
    } while (i != -1);
    p->NumCourses = 0;
    tCourseEntry* e = D_003880C0;
    if (e->Count != -1) {
        int n = 0;
        do {
            e++;
            n++;
        } while (e->Count != -1);
        p->NumCourses = n;
    }
    int* slot = &p->Slots[11];
    int k = 11;
    do {
        *slot = -1;
        k--;
        slot--;
    } while (k >= 0);
}
#endif

INCLUDE_ASM("util/courseresolve", _$_21cCourseResolveUnknown);
#ifdef SKIP_ASM
// 85.6%, see doc/problematic_functions.md
cCourseResolveUnknown::~cCourseResolveUnknown()
{
}
#endif

INCLUDE_ASM("util/courseresolve", cCourseResolve___rtti_init);

INCLUDE_ASM("util/courseresolve", _$_14cCourseResolve);
#ifdef SKIP_ASM
// cCourseResolve has no destructor of its own: the compiler's stub jumps to cCourseResolve_PS2's.
#endif
