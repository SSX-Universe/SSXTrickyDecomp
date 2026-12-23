// Descriptive file name (the real one isn't known).
#include "common.h"
#include "util/courseresolve.h"
#include "filesys_internal.h"
#include "object/objunknown346488.h"
#include "stdio.h"
#include "realmem.h"

extern const char D_003A7B58[]; // ".pbd"
int func_002609D0(cAIUnknownRefMan* man, const char* name, int** textures);

INCLUDE_ASM("util/courseresolve", func_00185B18__21cCourseResolveUnknowni);
#ifdef SKIP_ASM
// Loads the files of the course with this id into the slots.
void cCourseResolveUnknown::func_00185B18(int id)
{
    const tCourseEntry* course = 0;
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

// The files of each course (see the header).
extern const tCourseEntry D_003880C0[13] = {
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

INCLUDE_ASM("util/courseresolve", func_00185C28__21cCourseResolveUnknownPCc);
#ifdef SKIP_ASM
// Descriptive name: resolves a loaded model file and gives it the textures of its shape file. Inlined in retail, which tests
// the status again after the two calls.
inline int resolveModel(cCourseResolveUnknown* models, cCourseResolve* resolve, void* file, const char* shapes, int index)
{
    int status = resolve->ResolveGrouplessData_(static_cast<tResolveFile*>(file));
    if (!status) {
        models->func_00185DD0(resolve, shapes);
        models->func_00185DC8(index + 1);
    }
    return status;
}

// Loads a model file into the next free resolver and returns its index, or -1.
int cCourseResolveUnknown::func_00185C28(const char* name)
{
    char path[0x80];
    char shapes[0x80];
    sprintf(path, "data/models/%s%s", name, D_003A7B58);
    sprintf(shapes, "data/models/%s%s", name, ".ssh");
    int index = func_00185DC0();
    if (index >= 10) {
        return -1;
    }
    cCourseResolve* resolve = func_00185D50(index);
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

INCLUDE_ASM("util/courseresolve", func_00185D50__21cCourseResolveUnknowni);
#ifdef SKIP_ASM
cCourseResolve* cCourseResolveUnknown::func_00185D50(int index)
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

INCLUDE_ASM("util/courseresolve", func_00185DD0__21cCourseResolveUnknownP14cCourseResolvePCc);
#ifdef SKIP_ASM
// Replaces the texture indices of a resolved file with the textures of its shape file.
void cCourseResolveUnknown::func_00185DD0(cCourseResolve* resolve, const char* path)
{
    int* textures;
    if (!func_002609D0(reinterpret_cast<cAIUnknownRefMan*>(&D_00346488), path, &textures)) {
        return;
    }
    cAIUnknownRefMan* man = reinterpret_cast<cAIUnknownRefMan*>(resolve);
    int materials = man->Header->Unknown14;
    for (int i = 0; i < materials; i++) {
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

INCLUDE_ASM("util/courseresolve", _GLOBAL_$D$func_00185B18__21cCourseResolveUnknowni);
#ifdef SKIP_ASM
// The global; the compiler writes its destructor call here and its constructor in the next function.
cCourseResolveUnknown D_00337CE8;
#endif

INCLUDE_ASM("util/courseresolve", _GLOBAL_$I$func_00185B18__21cCourseResolveUnknowni);

INCLUDE_ASM("util/courseresolve", _$_21cCourseResolveUnknown);
#ifdef SKIP_ASM
cCourseResolveUnknown::~cCourseResolveUnknown()
{
}
#endif

INCLUDE_RODATA("util/courseresolve", D_00388350);

INCLUDE_ASM("util/courseresolve", __tf14cCourseResolve);

INCLUDE_ASM("util/courseresolve", _$_14cCourseResolve);
#ifdef SKIP_ASM
// cCourseResolve has no destructor of its own: the compiler's stub jumps to cCourseResolve_PS2's.
#endif

INCLUDE_ASM("util/courseresolve", func_00186170__FPv);
#ifdef SKIP_ASM
// The same code as operator delete, once more.
void func_00186170(void* block)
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

INCLUDE_ASM("util/courseresolve", func_001861B0__FPv);
#ifdef SKIP_ASM
// And again.
void func_001861B0(void* block)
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
