// Descriptive file name (the real one isn't known).
#include "common.h"
#ifdef SKIP_ASM
#include "object/instancerecord.h"
#include "util/courseresolve.h"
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
    case kResolveFormat_Generic:
        ResolveDebugPrint("Generic Format");
        break;
    case kResolveFormat_PS2:
        ResolveDebugPrint("PS2 Format");
        break;
    case kResolveFormat_XBox:
        ResolveDebugPrint("XBox Format");
        break;
    case kResolveFormat_NGC:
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
    ResolveDebugPrint("%-24s  %-6d", "Player Start Offset", reinterpret_cast<int>(file->PlayerStarts));
    ResolveDebugPrint("%-24s  %-6d", "Patch Offset", reinterpret_cast<int>(file->Patches));
    ResolveDebugPrint("%-24s  %-6d", "Instance Offset", file->InstanceOffset);
    ResolveDebugPrint("%-24s  %-6d", "Material Offset", file->MaterialOffset);
    ResolveDebugPrint("%-24s  %-6d", "Material Blocks Offset", file->MaterialBlocksOffset);
    ResolveDebugPrint("%-24s  %-6d", "Lights Offset", reinterpret_cast<int>(file->Lights));
    ResolveDebugPrint("%-24s  %-6d", "Spline Offset", file->SplineOffset);
    ResolveDebugPrint("%-24s  %-6d", "Spline Segment Offset", file->SplineSegmentOffset);
    ResolveDebugPrint("%-24s  %-6d", "Texture Flip Offset", reinterpret_cast<int>(file->TextureFlips));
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
    if (file->TextureFlips != 0) {
        file->TextureFlips = addOffset(file->TextureFlips, file);
    }
    RefMan.indexMaterialBlocks();
    RefMan.indexTextureFlips();
    if (file->MaterialOffset != 0) {
        ResolveMaterials(file->NumMaterials, file->Materials);
    }
    if (file->ModelsOffset != 0) {
        file->ModelsOffset += reinterpret_cast<int>(file);
        file->ModelPointers = addOffset(file->ModelPointers, file);
        file->VifData += reinterpret_cast<int>(file);
        ResolveModelPointers(file->NumModels, reinterpret_cast<int*>(file->ModelPointers), file->ModelsOffset);
        ResolveModels(file->NumModels, file->Models);
    }
    if (file->ParticleModelsOffset != 0) {
        file->ParticleModelsOffset += reinterpret_cast<int>(file);
        file->ParticleModelPointers = addOffset(file->ParticleModelPointers, file);
        ResolveParticleModelPointers(file->NumParticleModels, reinterpret_cast<int*>(file->ParticleModelPointers),
                                     file->ParticleModelsOffset);
        ResolveParticleModels(file->NumParticleModels, file->ParticleModels);
    }
    if (file->PlayerStarts != 0) {
        file->PlayerStarts = addOffset(file->PlayerStarts, file);
    }
    if (file->Patches != 0) {
        file->Patches = addOffset(file->Patches, file);
    }
    if (file->InstanceOffset != 0) {
        file->InstanceOffset += reinterpret_cast<int>(file);
        ResolveInstances(file->NumInstances, file->Instances);
    }
    if (file->ParticleInstanceOffset != 0) {
        file->ParticleInstanceOffset += reinterpret_cast<int>(file);
        ResolveParticleInstances(file->NumParticleInstances, file->ParticleInstances);
    }
    if (file->Lights != 0) {
        file->Lights = addOffset(file->Lights, file);
    }
    if (file->SplineOffset != 0) {
        file->SplineOffset += reinterpret_cast<int>(file);
        file->SplineSegmentOffset += reinterpret_cast<int>(file);
        ResolveSplines(file->NumSplines, file->Splines, file->SplineSegments);
        ResolveSplineSegments(file->NumSplineSegments, file->Splines, file->SplineSegments);
    }
    // The original adds the address a second time.
    if (file->TextureFlips != 0) {
        file->TextureFlips = addOffset(file->TextureFlips, file);
    }
    if (file->CamerasOffset != 0) {
        file->CamerasOffset += reinterpret_cast<int>(file);
        file->CameraPointers = addOffset(file->CameraPointers, file);
        ResolveCameraPointers(file->NumCameras, reinterpret_cast<int*>(file->CameraPointers), file->CamerasOffset);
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
    context->VifOffset += reinterpret_cast<tResolveFile*>(RefMan.Header)->VifData;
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

INCLUDE_ASM("main/courseresolve_ps2", ResolveDataDMA__FP18cCourseResolve_PS2PC12tResolveFile);
#ifdef SKIP_ASM
int ResolveDataDMA(cCourseResolve_PS2* resolve, const tResolveFile* file)
{
    if (file == 0) {
        return kResolve_NoFile;
    }
    if (file->NumModels > kMaxModels) {
        return kResolve_TooManyModels;
    }
    if (file->Models != 0 && ResolveModelsDMA(resolve, file->NumModels, file->Models) != 0) {
        return kResolve_Ok;
    }
    return kResolve_Ok;
}
#endif

INCLUDE_ASM("main/courseresolve_ps2", ResolveModelsDMA__FP18cCourseResolve_PS2iP12tModelRecord);
#ifdef SKIP_ASM
int ResolveModelsDMA(cCourseResolve_PS2* resolve, int count, tModelRecord* models)
{
    ResolveDebugPrint("### RESOLVING MODELS DMA");
    for (int i = 0; i < count; i++) {
        ResolveModelDMA(resolve, models);
        models = reinterpret_cast<tModelRecord*>(reinterpret_cast<char*>(models) + models->Length);
    }
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_ps2", ResolveModelDMA__FP18cCourseResolve_PS2P12tModelRecord);
#ifdef SKIP_ASM
int ResolveModelDMA(cCourseResolve_PS2* resolve, tModelRecord* model)
{
    ResolveDebugPrint("### RESOLVING MODEL DMA");
    ResolveModelDMAHierarchies(resolve, model->m_iNumMeshes, model->m_Meshes, model->Flags);
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_ps2", ResolveModelDMAHierarchies__FP18cCourseResolve_PS2iP10tModelMeshi);
#ifdef SKIP_ASM
int ResolveModelDMAHierarchies(cCourseResolve_PS2* resolve, int count, tModelMesh* hierarchies, int modelFlags)
{
    ResolveDebugPrint("### RESOLVING MODEL DMA HEIRARCHIES");
    tModelMesh* hierarchy = hierarchies;
    for (int i = 0; i < count; i++, hierarchy++) {
        ResolveDebugPrint("### RESOLVING MODEL DMA HEIRARCHY");
        if (hierarchy->MeshLodHi != 0) {
            ResolveMeshDMA(resolve, hierarchy->MeshLodHi, modelFlags);
        }
        if (hierarchy->MeshLodMed != 0 && hierarchy->MeshLodHi != hierarchy->MeshLodMed) {
            ResolveMeshDMA(resolve, hierarchy->MeshLodMed, modelFlags);
        }
        if (hierarchy->MeshLodLo != 0 && hierarchy->MeshLodHi != hierarchy->MeshLodLo
            && hierarchy->MeshLodMed != hierarchy->MeshLodLo) {
            ResolveMeshDMA(resolve, hierarchy->MeshLodLo, modelFlags);
        }
    }
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_ps2", ResolveMeshDMA__FP18cCourseResolve_PS2P8tPS2Meshi);
#ifdef SKIP_ASM
int ResolveMeshDMA(cCourseResolve_PS2* resolve, tPS2Mesh* mesh, int modelFlags)
{
    ResolveDebugPrint("### RESOLVING MESH DMA ");
    tPS2MeshContext** context = mesh->Contexts;
    for (int i = 0; i < mesh->NumContexts; i++) {
        ResolveMeshContextDMA(resolve, *context, modelFlags);
        context++;
    }
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_ps2", ResolveMeshContextDMA__FP18cCourseResolve_PS2P15tPS2MeshContexti);
#ifdef SKIP_ASM
int ResolveMeshContextDMA(cCourseResolve_PS2* resolve, tPS2MeshContext* context, int modelFlags)
{
    ResolveDebugPrint("### RESOLVING PS2 MESH CONTEXT DMA ");
    if (modelFlags & MODEL_SPLIT_CHAIN) {
        PackChainCntBlocks(context->VifOffset, context->FirstProgramRef, context->SecondProgramRef, context->UVOffsetRef);
    } else {
        FlattenChain(context->VifOffset, context->FirstProgramRef, context->SecondProgramRef, context->UVOffsetRef);
    }
    context->UVOffsetRef = context->VifOffset + context->UVOffsetRef;
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_ps2", ResolveDebugPrint2__FPCce);
#ifdef SKIP_ASM
void ResolveDebugPrint2(const char* format, ...)
{
}
#endif

INCLUDE_ASM("main/courseresolve_ps2", getVifData__FP18cCourseResolve_PS2);
#ifdef SKIP_ASM
// Descriptive name: returns the start of the packets that the mesh contexts point into.
int getVifData(cCourseResolve_PS2* resolve)
{
    return reinterpret_cast<tResolveFile*>(resolve->RefMan.Header)->VifData;
}
#endif

INCLUDE_RODATA("main/courseresolve_ps2", _vt$18cCourseResolve_PS2);

INCLUDE_ASM("main/courseresolve_ps2", __tf18cCourseResolve_PS2);
