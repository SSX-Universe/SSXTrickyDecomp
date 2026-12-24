#include "common.h"
#include "util/courseresolve.h"

// The sky models' file names, by file id. No initialiser is named after this table (retail's in util/courseresolve is
// named after its first function), so it belongs to this unit.
const char* kCourseFileNames[12] = {
    "gari_sky", "snow_sky", "elysium_sky", "mesa_sky", "merquer_sky", "aloha_sky",
    "pipe_sky", "untrack_sky", "megaple_sky", "bigair_sky", "trick_sky", "alaska_sky",
};

INCLUDE_ASM("_Unknown/tu_001859C0", init__21cCourseResolveUnknown);
#ifdef SKIP_ASM
// Empties every resolver (slot 1) and forgets the loaded courses.
void cCourseResolveUnknown::init()
{
    for (int i = 0; i < 10; i++) {
        getResolver(i)->InitCopy_();
    }
    setNumLoaded(0);
}
#endif

INCLUDE_ASM("_Unknown/tu_001859C0", freeAll__21cCourseResolveUnknown);
#ifdef SKIP_ASM
// Frees every loaded course, the last one first.
void cCourseResolveUnknown::freeAll()
{
    for (int i = 9; i >= 0; i--) {
        free(i);
    }
    setNumLoaded(0);
}
#endif

INCLUDE_ASM("_Unknown/tu_001859C0", free__21cCourseResolveUnknowni);
#ifdef SKIP_ASM
// Frees the data of one course.
void cCourseResolveUnknown::free(int index)
{
    cCourseResolve* resolve = getResolver(index);
    delete[] reinterpret_cast<char*>(resolve->RefMan.Header);
    resolve->InitCopy_();
    if (index == getNumLoaded() - 1) {
        setNumLoaded(getNumLoaded() - 1);
    }
}
#endif

