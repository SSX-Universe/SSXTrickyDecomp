// Descriptive file name (the real one isn't known).
#include "common.h"
#ifdef SKIP_ASM
#include "object/objunknown346488.h"
#include "main/courseresolve_ps2.h"
#endif
#include "render/dmautil.h"

INCLUDE_ASM("main/courseresolve_ps2", __18cCourseResolve_PS2);
#ifdef SKIP_ASM
cCourseResolve_PS2::cCourseResolve_PS2()
{
    cCourseResolve_Common::InitCopy_();
}
#endif

INCLUDE_ASM("main/courseresolve_ps2", _$_18cCourseResolve_PS2);
#ifdef SKIP_ASM
cCourseResolve_PS2::~cCourseResolve_PS2()
{
    cCourseResolve_Common::InitCopy2_();
}
#endif

INCLUDE_ASM("main/courseresolve_ps2", ResolveDataHeader__18cCourseResolve_PS2P12tResolveFile);
#ifdef SKIP_ASM
int cCourseResolve_PS2::ResolveDataHeader(tResolveFile* file)
{
    ResolveDebugPrint("RESOLVING PS2 DATA HEADER");
    ResolveDebugPrint("Version %c.%c.%c", file->Version[0], file->Version[1], file->Version[2]);
    switch (file->Format) {
    case 0:
        ResolveDebugPrint("Generic Format");
        break;
    case 1:
        ResolveDebugPrint("PS2 Format");
        break;
    case 2:
        ResolveDebugPrint("XBox Format");
        break;
    case 3:
        ResolveDebugPrint("NGC Format");
        break;
    default:
        return 0;
    }
    ResolveDebugPrint("%-24s  %-6d", "Num Player Starts", file->NumPlayerStarts);
    ResolveDebugPrint("%-24s  %-6d", "Num Patches", file->NumPatches);
    ResolveDebugPrint("%-24s  %-6d", "Num Instances", file->NumInstances);
    ResolveDebugPrint("%-32s  %-6d", "Num Particle Instances", file->NumParticleInstances);
    ResolveDebugPrint("%-24s  %-6d", "Num Materials", file->NumMaterials);
    ResolveDebugPrint("%-24s  %-6d", "Num Material Blocks", file->NumMaterialBlocks);
    ResolveDebugPrint("%-24s  %-6d", "Num Lights", file->NumLights);
    ResolveDebugPrint("%-24s  %-6d", "Num Splines", file->NumSplines);
    ResolveDebugPrint("%-24s  %-6d", "Num Spline Segments", file->NumSplineSegments);
    ResolveDebugPrint("%-24s  %-6d", "Num Texture Flips", file->NumTextureFlips);
    ResolveDebugPrint("%-24s  %-6d", "Num Models", file->NumModels);
    ResolveDebugPrint("%-24s  %-6d", "Num Textures", file->NumTextures);
    ResolveDebugPrint("%-24s  %-6d", "Num Cameras", file->NumCameras);
    ResolveDebugPrint("%-24s  %-6d", "Light Map Size", file->LightMapSize);
    ResolveDebugPrint("%-24s  %-6d", "Player Start Offset", file->PlayerStartOffset);
    ResolveDebugPrint("%-24s  %-6d", "Patch Offset", file->PatchOffset);
    ResolveDebugPrint("%-24s  %-6d", "Instance Offset", file->InstanceOffset);
    ResolveDebugPrint("%-24s  %-6d", "Material Offset", file->MaterialOffset);
    ResolveDebugPrint("%-24s  %-6d", "Material Blocks Offset", file->MaterialBlocksOffset);
    ResolveDebugPrint("%-24s  %-6d", "Lights Offset", file->LightsOffset);
    ResolveDebugPrint("%-24s  %-6d", "Spline Offset", file->SplineOffset);
    ResolveDebugPrint("%-24s  %-6d", "Spline Segment Offset", file->SplineSegmentOffset);
    ResolveDebugPrint("%-24s  %-6d", "Texture Flip Offset", file->TextureFlipOffset);
    ResolveDebugPrint("%-24s  %-6d", "Model Pointer Offset", reinterpret_cast<int>(file->ModelPointers));
    ResolveDebugPrint("%-24s  %-6d", "Models Offset", file->ModelsOffset);
    ResolveDebugPrint("%-32s  %-6d", "Particle Model Pointer Offset",
                      reinterpret_cast<int>(file->ParticleModelPointers));
    ResolveDebugPrint("%-32s  %-6d", "Particle Models Offset", file->ParticleModelsOffset);
    ResolveDebugPrint("%-24s  %-6d", "Camera Pointer Offset", reinterpret_cast<int>(file->CameraPointers));
    ResolveDebugPrint("%-24s  %-6d", "Cameras Offset", file->CamerasOffset);
    ResolveDebugPrint("%-24s  %-6d", "Hash Offset", file->HashOffset);
    if (file->MaterialOffset != 0) {
        file->MaterialOffset += reinterpret_cast<int>(file);
    }
    if (file->MaterialBlocksOffset != 0) {
        file->MaterialBlocksOffset += reinterpret_cast<int>(file);
        ResolveMaterialBlocks(file->NumMaterialBlocks, file->MaterialBlocks);
    }
    if (file->TextureFlipOffset != 0) {
        file->TextureFlipOffset += reinterpret_cast<int>(file);
    }
    RefMan.indexMaterialBlocks();
    RefMan.indexTextureFlips();
    if (file->MaterialOffset != 0) {
        ResolveMaterials(file->NumMaterials, file->Materials);
    }
    if (file->ModelsOffset != 0) {
        file->ModelsOffset += reinterpret_cast<int>(file);
        file->ModelPointers =
            reinterpret_cast<int*>(reinterpret_cast<int>(file->ModelPointers) + reinterpret_cast<int>(file));
        file->Unknown84 += reinterpret_cast<int>(file);
        ResolveModelPointers(file->NumModels, file->ModelPointers, file->ModelsOffset);
        ResolveModels(file->NumModels, file->Models);
    }
    if (file->ParticleModelsOffset != 0) {
        file->ParticleModelsOffset += reinterpret_cast<int>(file);
        file->ParticleModelPointers =
            reinterpret_cast<int*>(reinterpret_cast<int>(file->ParticleModelPointers) + reinterpret_cast<int>(file));
        ResolveParticleModelPointers(file->NumParticleModels, file->ParticleModelPointers, file->ParticleModelsOffset);
        ResolveParticleModels(file->NumParticleModels, file->ParticleModels);
    }
    if (file->PlayerStartOffset != 0) {
        file->PlayerStartOffset += reinterpret_cast<int>(file);
    }
    if (file->PatchOffset != 0) {
        file->PatchOffset += reinterpret_cast<int>(file);
    }
    if (file->InstanceOffset != 0) {
        file->InstanceOffset += reinterpret_cast<int>(file);
        ResolveInstances(file->NumInstances, file->Instances);
    }
    if (file->ParticleInstanceOffset != 0) {
        file->ParticleInstanceOffset += reinterpret_cast<int>(file);
        ResolveParticleInstances(file->NumParticleInstances, file->ParticleInstances);
    }
    if (file->LightsOffset != 0) {
        file->LightsOffset += reinterpret_cast<int>(file);
    }
    if (file->SplineOffset != 0) {
        file->SplineOffset += reinterpret_cast<int>(file);
        file->SplineSegmentOffset += reinterpret_cast<int>(file);
        ResolveSplines(file->NumSplines, file->Splines, file->SplineSegments);
        ResolveSplineSegments(file->NumSplineSegments, file->Splines, file->SplineSegments);
    }
    // Retail adds the address a second time.
    if (file->TextureFlipOffset != 0) {
        file->TextureFlipOffset += reinterpret_cast<int>(file);
    }
    if (file->CamerasOffset != 0) {
        file->CamerasOffset += reinterpret_cast<int>(file);
        file->CameraPointers =
            reinterpret_cast<int*>(reinterpret_cast<int>(file->CameraPointers) + reinterpret_cast<int>(file));
        ResolveCameraPointers(file->NumCameras, file->CameraPointers, file->CamerasOffset);
        ResolveCameras(file->NumCameras, file->Cameras);
    }
    if (file->HashOffset != 0) {
        file->HashOffset += reinterpret_cast<int>(file);
        ResolveHashTable(file->Hash);
    }
    ResolveDebugPrint("FINISHED RESOLVING PS2 DATA HEADER");
    return 1;
}
#endif

INCLUDE_RODATA("main/courseresolve_ps2", D_003A7220);

INCLUDE_RODATA("main/courseresolve_ps2", D_003A7230);

INCLUDE_RODATA("main/courseresolve_ps2", D_003A7248);

INCLUDE_RODATA("main/courseresolve_ps2", D_003A7258);

INCLUDE_RODATA("main/courseresolve_ps2", D_003A7268);

INCLUDE_RODATA("main/courseresolve_ps2", D_003A7278);

INCLUDE_RODATA("main/courseresolve_ps2", D_003A7290);

INCLUDE_RODATA("main/courseresolve_ps2", D_003A72A0);

INCLUDE_RODATA("main/courseresolve_ps2", D_003A72B8);

INCLUDE_RODATA("main/courseresolve_ps2", D_003A72C8);

INCLUDE_RODATA("main/courseresolve_ps2", D_003A72D8);

INCLUDE_RODATA("main/courseresolve_ps2", D_003A72F0);

INCLUDE_RODATA("main/courseresolve_ps2", D_003A7308);

INCLUDE_RODATA("main/courseresolve_ps2", D_003A7318);

INCLUDE_RODATA("main/courseresolve_ps2", D_003A7328);

INCLUDE_RODATA("main/courseresolve_ps2", D_003A7338);

INCLUDE_RODATA("main/courseresolve_ps2", D_003A7348);

INCLUDE_RODATA("main/courseresolve_ps2", D_003A7360);

INCLUDE_RODATA("main/courseresolve_ps2", D_003A7370);

INCLUDE_RODATA("main/courseresolve_ps2", D_003A7380);

INCLUDE_RODATA("main/courseresolve_ps2", D_003A7390);

INCLUDE_RODATA("main/courseresolve_ps2", D_003A73A8);

INCLUDE_RODATA("main/courseresolve_ps2", D_003A73B8);

INCLUDE_RODATA("main/courseresolve_ps2", D_003A73C8);

INCLUDE_RODATA("main/courseresolve_ps2", D_003A73E0);

INCLUDE_RODATA("main/courseresolve_ps2", D_003A73F8);

INCLUDE_RODATA("main/courseresolve_ps2", D_003A7410);

INCLUDE_RODATA("main/courseresolve_ps2", D_003A7420);

INCLUDE_RODATA("main/courseresolve_ps2", D_003A7440);

INCLUDE_RODATA("main/courseresolve_ps2", D_003A7458);

INCLUDE_RODATA("main/courseresolve_ps2", D_003A7470);

INCLUDE_RODATA("main/courseresolve_ps2", D_003A7480);

INCLUDE_RODATA("main/courseresolve_ps2", D_003A7490);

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

INCLUDE_RODATA("main/courseresolve_ps2", D_003A74D8);

INCLUDE_RODATA("main/courseresolve_ps2", D_003A74E0);

INCLUDE_RODATA("main/courseresolve_ps2", D_003A74F0);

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
int func_00255DF0(cCourseResolve_PS2* resolve, const tPS2CourseData* data)
{
    if (data == 0) {
        return 4;
    }
    if (data->NumModels > 4000) {
        return 6;
    }
    if (data->Models != 0 && func_00255E48(resolve, data->NumModels, data->Models) != 0) {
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
            ResolveModelDMA(resolve, models);
            count--;
            models = reinterpret_cast<tPS2ModelDMA*>(reinterpret_cast<char*>(models) + models->Length);
        } while (count != 0);
    }
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_ps2", ResolveModelDMA__FP18cCourseResolve_PS2P12tPS2ModelDMA);
#ifdef SKIP_ASM
int ResolveModelDMA(cCourseResolve_PS2* resolve, tPS2ModelDMA* model)
{
    ResolveDebugPrint("### RESOLVING MODEL DMA");
    ResolveModelDMAHierarchies(resolve, model->NumHierarchies, model->HierarchiesDMA, model->Flags);
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_ps2", ResolveModelDMAHierarchies__FP18cCourseResolve_PS2iP16tPS2HierarchyDMAi);
#ifdef SKIP_ASM
int ResolveModelDMAHierarchies(cCourseResolve_PS2* resolve, int count, tPS2HierarchyDMA* hierarchies, int flags)
{
    ResolveDebugPrint("### RESOLVING MODEL DMA HEIRARCHIES");
    int i = 0;
    tPS2HierarchyDMA* hierarchy = hierarchies;
    if (i < count) {
        do {
            ResolveDebugPrint("### RESOLVING MODEL DMA HEIRARCHY");
            if (hierarchy->First != 0) {
                ResolveMeshDMA(resolve, hierarchy->First, flags);
            }
            if (hierarchy->Second != 0 && hierarchy->First != hierarchy->Second) {
                ResolveMeshDMA(resolve, hierarchy->Second, flags);
            }
            if (hierarchy->Third != 0 && hierarchy->First != hierarchy->Third
                && hierarchy->Second != hierarchy->Third) {
                ResolveMeshDMA(resolve, hierarchy->Third, flags);
            }
            i++;
            hierarchy++;
        } while (i < count);
    }
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_ps2", ResolveMeshDMA__FP18cCourseResolve_PS2P15tPS2MeshListDMAi);
#ifdef SKIP_ASM
int ResolveMeshDMA(cCourseResolve_PS2* resolve, tPS2MeshListDMA* list, int flags)
{
    ResolveDebugPrint("### RESOLVING MESH DMA ");
    tPS2MeshDMA** mesh = list->Meshes;
    for (int i = 0; i < list->NumMeshes; i++) {
        ResolveMeshContextDMA(resolve, *mesh, flags);
        mesh++;
    }
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_ps2", ResolveMeshContextDMA__FP18cCourseResolve_PS2P11tPS2MeshDMAi);
#ifdef SKIP_ASM
int ResolveMeshContextDMA(cCourseResolve_PS2* resolve, tPS2MeshDMA* mesh, int flags)
{
    ResolveDebugPrint("### RESOLVING PS2 MESH CONTEXT DMA ");
    if (flags & 0x10) {
        PackChainCntBlocks(mesh->Unknown0C, mesh->Unknown14, mesh->Unknown18, mesh->Unknown10);
    } else {
        FlattenChain(mesh->Unknown0C, mesh->Unknown14, mesh->Unknown18, mesh->Unknown10);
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

INCLUDE_RODATA("main/courseresolve_ps2", _vt$18cCourseResolve_PS2);

INCLUDE_ASM("main/courseresolve_ps2", __tf18cCourseResolve_PS2);
