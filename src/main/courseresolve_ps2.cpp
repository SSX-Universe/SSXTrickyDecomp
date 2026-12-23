// Descriptive file name (the real one isn't known).
#include "common.h"
#include "main/courseresolve_ps2.h"

INCLUDE_ASM("main/courseresolve_ps2", _$_18cCourseResolve_PS2);
#ifdef SKIP_ASM
cCourseResolve_PS2::~cCourseResolve_PS2()
{
    cCourseResolve_Common::InitCopy2_();
}
#endif

INCLUDE_ASM("main/courseresolve_ps2", ResolveDataHeader__18cCourseResolve_PS2P12tResolveFile);

INCLUDE_ASM("main/courseresolve_ps2", ResolveMeshContext__18cCourseResolve_PS2P15tPS2MeshContext);
#ifdef SKIP_ASM
int cCourseResolve_PS2::ResolveMeshContext(tPS2MeshContext* context)
{
    ResolveDebugPrint("### RESOLVING PS2 MESH CONTEXT");
    ResolveDebugPrint("%-24s  %-6d", "Length", context->Length);
    ResolveDebugPrint("%-24s  %-6d", "Material Index", context->MaterialIndex);
    ResolveDebugPrint("%-24s  %-6d", "VIF Offset", context->VifOffset);
    context->VifOffset += reinterpret_cast<tResolveFile*>(RefMan.Header)->Unknown84;
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_ps2", ResolveParticleMesh__18cCourseResolve_PS2P16tPS2ParticleMesh);
#ifdef SKIP_ASM
int cCourseResolve_PS2::ResolveParticleMesh(tPS2ParticleMesh* mesh)
{
    ResolveDebugPrint("### RESOLVING MESH");
    ResolveDebugPrint("%-24s  %-6d", "Length", mesh->Length);
    ResolveDebugPrint("%-24s  (%-5.2f, %-5.2f, %-5.2f)", "BBox Min", static_cast<double>(mesh->BBoxMin[0]),
                      static_cast<double>(mesh->BBoxMin[1]), static_cast<double>(mesh->BBoxMin[2]));
    ResolveDebugPrint("%-24s  (%-5.2f, %-5.2f, %-5.2f)", "BBox Max", static_cast<double>(mesh->BBoxMax[0]),
                      static_cast<double>(mesh->BBoxMax[1]), static_cast<double>(mesh->BBoxMax[2]));
    ResolveDebugPrint("%-24s  %-6d", "Flags", mesh->Flags);
    ResolveDebugPrint("%-24s  %-6d", "Num Volumes", mesh->NumVolumes);
    mesh->VolumeOffset += reinterpret_cast<int>(mesh);
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_ps2", func_00255DF0__FP18cCourseResolve_PS2PC14tPS2CourseData);
#ifdef SKIP_ASM
// 83%, see doc/problematic_functions.md
int func_00255DF0(cCourseResolve_PS2* resolve, const tPS2CourseData* data)
{
    if (data == 0) {
        return 4;
    }
    if (data->NumModels > 4000) {
        return 6;
    }
    if (data->Models == 0) {
        return 0;
    }
    if (func_00255E48(resolve, data->NumModels, data->Models)) {
        return 0;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/courseresolve_ps2", func_00255E48__FP18cCourseResolve_PS2iP12tPS2ModelDMA);
#ifdef SKIP_ASM
int func_00255E48(cCourseResolve_PS2* resolve, int count, tPS2ModelDMA* models)
{
    ResolveDebugPrint("### RESOLVING MODELS DMA");
    if (count > 0) {
        do {
            func_00255EB8(resolve, models);
            count--;
            models = reinterpret_cast<tPS2ModelDMA*>(reinterpret_cast<char*>(models) + models->Length);
        } while (count != 0);
    }
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_ps2", func_00255EB8__FP18cCourseResolve_PS2P12tPS2ModelDMA);
#ifdef SKIP_ASM
int func_00255EB8(cCourseResolve_PS2* resolve, tPS2ModelDMA* model)
{
    ResolveDebugPrint("### RESOLVING MODEL DMA");
    func_00255F08(resolve, model->NumHierarchies, model->HierarchiesDMA, model->Flags);
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_ps2", func_00255F08__FP18cCourseResolve_PS2iP16tPS2HierarchyDMAi);
#ifdef SKIP_ASM
int func_00255F08(cCourseResolve_PS2* resolve, int count, tPS2HierarchyDMA* hierarchies, int flags)
{
    ResolveDebugPrint("### RESOLVING MODEL DMA HEIRARCHIES");
    int i = 0;
    tPS2HierarchyDMA* hierarchy = hierarchies;
    if (i < count) {
        do {
            ResolveDebugPrint("### RESOLVING MODEL DMA HEIRARCHY");
            if (hierarchy->First != 0) {
                func_00255FF0(resolve, hierarchy->First, flags);
            }
            if (hierarchy->Second != 0 && hierarchy->First != hierarchy->Second) {
                func_00255FF0(resolve, hierarchy->Second, flags);
            }
            if (hierarchy->Third != 0 && hierarchy->First != hierarchy->Third
                && hierarchy->Second != hierarchy->Third) {
                func_00255FF0(resolve, hierarchy->Third, flags);
            }
            i++;
            hierarchy++;
        } while (i < count);
    }
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_ps2", func_00255FF0__FP18cCourseResolve_PS2P15tPS2MeshListDMAi);
#ifdef SKIP_ASM
int func_00255FF0(cCourseResolve_PS2* resolve, tPS2MeshListDMA* list, int flags)
{
    ResolveDebugPrint("### RESOLVING MESH DMA ");
    tPS2MeshDMA** mesh = list->Meshes;
    for (int i = 0; i < list->NumMeshes; i++) {
        func_00256080(resolve, *mesh, flags);
        mesh++;
    }
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_ps2", func_00256080__FP18cCourseResolve_PS2P11tPS2MeshDMAi);
#ifdef SKIP_ASM
int func_00256080(cCourseResolve_PS2* resolve, tPS2MeshDMA* mesh, int flags)
{
    ResolveDebugPrint("### RESOLVING PS2 MESH CONTEXT DMA ");
    if (flags & 0x10) {
        func_00240C78(mesh->Unknown0C, mesh->Unknown14, mesh->Unknown18, mesh->Unknown10);
    } else {
        func_00240A98(mesh->Unknown0C, mesh->Unknown14, mesh->Unknown18, mesh->Unknown10);
    }
    mesh->Unknown10 = mesh->Unknown0C + mesh->Unknown10;
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_ps2", func_00256100__FPCce);
#ifdef SKIP_ASM
void func_00256100(const char* format, ...)
{
}
#endif

INCLUDE_ASM("main/courseresolve_ps2", func_00256128__FP18cCourseResolve_PS2);
#ifdef SKIP_ASM
int func_00256128(cCourseResolve_PS2* resolve)
{
    return reinterpret_cast<tResolveFile*>(resolve->RefMan.Header)->Unknown84;
}
#endif

INCLUDE_ASM("main/courseresolve_ps2", cCourseResolve_PS2___rtti_init);
