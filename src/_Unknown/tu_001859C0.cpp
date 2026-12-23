#include "common.h"
#include "util/courseresolve.h"

// The sky models' file names, by file id. No initialiser is named after this table (retail's in util/courseresolve is
// named after its first function), so it belongs to this unit.
const char* D_00337CB8[12] = {
    "gari_sky", "snow_sky", "elysium_sky", "mesa_sky", "merquer_sky", "aloha_sky",
    "pipe_sky", "untrack_sky", "megaple_sky", "bigair_sky", "trick_sky", "alaska_sky",
};

INCLUDE_ASM("_Unknown/tu_001859C0", func_001859C0__21cCourseResolveUnknown);
#ifdef SKIP_ASM
// Empties every resolver (slot 1) and forgets the loaded courses.
void cCourseResolveUnknown::func_001859C0()
{
    for (int i = 0; i < 10; i++) {
        func_00185D50(i)->InitCopy_();
    }
    func_00185DC8(0);
}
#endif

INCLUDE_ASM("_Unknown/tu_001859C0", func_00185A28__21cCourseResolveUnknown);
#ifdef SKIP_ASM
// Frees every loaded course, the last one first.
void cCourseResolveUnknown::func_00185A28()
{
    for (int i = 9; i >= 0; i--) {
        func_00185A78(i);
    }
    func_00185DC8(0);
}
#endif

INCLUDE_ASM("_Unknown/tu_001859C0", func_00185A78__21cCourseResolveUnknowni);
#ifdef SKIP_ASM
// Frees the data of one course.
void cCourseResolveUnknown::func_00185A78(int index)
{
    cCourseResolve* resolve = func_00185D50(index);
    delete[] reinterpret_cast<char*>(resolve->RefMan.Header);
    resolve->InitCopy_();
    if (index == func_00185DC0() - 1) {
        func_00185DC8(func_00185DC0() - 1);
    }
}
#endif

