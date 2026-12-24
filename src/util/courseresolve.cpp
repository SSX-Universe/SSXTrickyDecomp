// Descriptive file name (the real one isn't known).
#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#include "gamevecdelete.h"
#endif
#include "bx/appman.h"
#include "util/courseresolve.h"
#include "filesys_internal.h"
#include "object/objunknown346488.h"
#include "stdio.h"
#include "realmem.h"

// Descriptive name: the extension of the course's polygon model files.
extern const char kPolyModelExtension[];
int loadShapeTextures(cAIUnknownRefMan* man, const char* name, int** textures);

// The sky models' file names, by file id.
const char* kCourseFileNames[12] = {
    "gari_sky", "snow_sky", "elysium_sky", "mesa_sky", "merquer_sky", "aloha_sky",
    "pipe_sky", "untrack_sky", "megaple_sky", "bigair_sky", "trick_sky", "alaska_sky",
};

INCLUDE_ASM("util/courseresolve", init__16cCourseResolvers);
#ifdef SKIP_ASM
// Empties every resolver (slot 1) and forgets the loaded courses.
void cCourseResolvers::init()
{
    for (int i = 0; i < 10; i++) {
        getResolver(i)->InitCopy_();
    }
    setNumLoaded(0);
}
#endif

INCLUDE_ASM("util/courseresolve", freeAll__16cCourseResolvers);
#ifdef SKIP_ASM
// Frees every loaded course, the last one first.
void cCourseResolvers::freeAll()
{
    for (int i = 9; i >= 0; i--) {
        free(i);
    }
    setNumLoaded(0);
}
#endif

INCLUDE_ASM("util/courseresolve", free__16cCourseResolversi);
#ifdef SKIP_ASM
// Frees the data of one course.
void cCourseResolvers::free(int index)
{
    cCourseResolve* resolve = getResolver(index);
    delete[] reinterpret_cast<char*>(resolve->RefMan.Header);
    resolve->InitCopy_();
    if (index == getNumLoaded() - 1) {
        setNumLoaded(getNumLoaded() - 1);
    }
}
#endif

INCLUDE_ASM("util/courseresolve", loadCourse__16cCourseResolversi);
#ifdef SKIP_ASM
// Loads the files of the course with this id into the slots.
void cCourseResolvers::loadCourse(int id)
{
    const tCourseEntry* course = 0;
    for (int i = 0; kCourseFiles[i].Id >= 0; i++) {
        if (kCourseFiles[i].Id == id) {
            course = &kCourseFiles[i];
            break;
        }
    }
    if (course) {
        for (int j = 0; j < course->Count; j++) {
            Slots[course->Files[j]] = load(kCourseFileNames[course->Files[j]]);
        }
    }
}
#endif

// The files of each course (see the header).
extern const tCourseEntry kCourseFiles[13] = {
    { 0, 1, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 1, 1, { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 2, 1, { 2, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 3, 1, { 3, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 4, 1, { 4, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 5, 1, { 5, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 6, 1, { 6, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 7, 1, { 7, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 8, 1, { 8, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 9, 1, { 9, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 10, 1, { 0xA, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 11, 1, { 0xB, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { -1, -1, { -1, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
};

INCLUDE_ASM("util/courseresolve", load__16cCourseResolversPCc);
#ifdef SKIP_ASM
// Descriptive name: resolves a loaded model file and gives it the textures of its shape file. Inlined in retail, which tests
// the status again after the two calls.
inline int resolveModel(cCourseResolvers* models, cCourseResolve* resolve, void* file, const char* shapes, int index)
{
    int status = resolve->ResolveGrouplessData_(static_cast<tResolveFile*>(file));
    if (!status) {
        models->setTextures(resolve, shapes);
        models->setNumLoaded(index + 1);
    }
    return status;
}

// Loads a model file into the next free resolver and returns its index, or -1.
int cCourseResolvers::load(const char* name)
{
    char path[0x80];
    char shapes[0x80];
    sprintf(path, "data/models/%s%s", name, kPolyModelExtension);
    sprintf(shapes, "data/models/%s%s", name, ".ssh");
    int index = getNumLoaded();
    if (index >= 10) {
        return -1;
    }
    cCourseResolve* resolve = getResolver(index);
    if (!FILE_exists(path)) {
        return -1;
    }
    void* file = FILE_loadpack(path, 0);
    if (!resolveModel(this, resolve, file, shapes, index)) {
        func_00255DF0(resolve, static_cast<tPS2CourseData*>(file));
    }
    return index;
}
#endif

INCLUDE_ASM("util/courseresolve", getResolver__16cCourseResolversi);
#ifdef SKIP_ASM
cCourseResolve* cCourseResolvers::getResolver(int index)
{
    return &Resolvers[index];
}
#endif

INCLUDE_ASM("util/courseresolve", func_00185D68__16cCourseResolversi);
#ifdef SKIP_ASM
void* cCourseResolvers::func_00185D68(int slot)
{
    int resolver = Slots[slot];
    if (resolver >= 0) {
        return Resolvers[resolver].getModel(0);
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

INCLUDE_ASM("util/courseresolve", getNumLoaded__16cCourseResolvers);
#ifdef SKIP_ASM
int cCourseResolvers::getNumLoaded()
{
    return NumLoaded;
}
#endif

INCLUDE_ASM("util/courseresolve", setNumLoaded__16cCourseResolversi);
#ifdef SKIP_ASM
void cCourseResolvers::setNumLoaded(int value)
{
    NumLoaded = value;
}
#endif

INCLUDE_ASM("util/courseresolve", setTextures__16cCourseResolversP14cCourseResolvePCc);
#ifdef SKIP_ASM
// Replaces the texture indices of a resolved file with the textures of its shape file.
void cCourseResolvers::setTextures(cCourseResolve* resolve, const char* path)
{
    int* textures;
    if (!loadShapeTextures(reinterpret_cast<cAIUnknownRefMan*>(&gCourseData), path, &textures)) {
        return;
    }
    cAIUnknownRefMan* man = reinterpret_cast<cAIUnknownRefMan*>(resolve);
    int materials = man->Header->Unknown14;
    for (int i = 0; i < materials; i++) {
        tAIUnknownRef48* material = man->getMaterial(i);
        for (int j = 0; j < 4; j++) {
            if (material->Unknown00[j] >= 0) {
                material->Unknown00[j] = textures[material->Unknown00[j]];
            }
        }
        tTextureList* flip = material->Unknown44Textures;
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
        tAIUnknownRef1C0* patch = man->getPatch(n);
        for (int m = 0; m < 4; m++) {
            if (patch->Unknown1B0[m] >= 0 && ((patch->Unknown1AC >> (m * 3)) & 7) != 5) {
                patch->Unknown1B0[m] = textures[patch->Unknown1B0[m]];
            }
        }
    }
    if (textures) {
        delete[] textures;
    }
}
#endif

INCLUDE_ASM("util/courseresolve", _GLOBAL_$D$kCourseFileNames);
#ifdef SKIP_ASM
// The global; the compiler writes its destructor call here and its constructor in the next function.
cCourseResolvers gCourseResolver;
#endif

INCLUDE_ASM("util/courseresolve", _GLOBAL_$I$kCourseFileNames);

INCLUDE_ASM("util/courseresolve", _$_16cCourseResolvers);

INCLUDE_RODATA("util/courseresolve", D_00388350);

INCLUDE_ASM("util/courseresolve", __tf14cCourseResolve);

INCLUDE_ASM("util/courseresolve", _$_14cCourseResolve);
#ifdef SKIP_ASM
// cCourseResolve has no destructor of its own: the compiler's stub jumps to cCourseResolve_PS2's.
#endif

// Copies of operator delete[] and operator delete, from gamevecdelete.h and gamedelete.h.
INCLUDE_ASM("util/courseresolve", func_00186170__FPv);

INCLUDE_ASM("util/courseresolve", func_001861B0__FPv);
