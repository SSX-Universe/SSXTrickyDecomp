// Descriptive file name (the real one isn't known).
#ifdef SKIP_ASM
#pragma implementation "airefman.h"
#endif

#include "common.h"
#include "ai/airefman.h"
#include "main/courseresolve_ps2.h"
#include "math/matrix.h"
#include "render/fogman.h"

INCLUDE_ASM("main/courseresolve_common", _$_21cCourseResolve_Common);
#ifdef SKIP_ASM
cCourseResolve_Common::~cCourseResolve_Common()
{
    InitCopy2_();
}
#endif

INCLUDE_ASM("main/courseresolve_common", InitCopy___21cCourseResolve_Common);
#ifdef SKIP_ASM
void cCourseResolve_Common::InitCopy_()
{
    Init_();
}
#endif

INCLUDE_ASM("main/courseresolve_common", Init___21cCourseResolve_Common);
#ifdef SKIP_ASM
void cCourseResolve_Common::Init_()
{
    RefMan.Table = 0;
    RefMan.Header = 0;
    RefMan.Unknown08 = 0;
    RefMan.Unknown0C = 0;
}
#endif

INCLUDE_ASM("main/courseresolve_common", InitCopy2___21cCourseResolve_Common);
#ifdef SKIP_ASM
void cCourseResolve_Common::InitCopy2_()
{
    Init_();
}
#endif

INCLUDE_ASM("main/courseresolve_common", func_002522E0__21cCourseResolve_Commoni);
#ifdef SKIP_ASM
void* cCourseResolve_Common::func_002522E0(int index)
{
    if (index >= 4000) {
        return 0;
    }
    if (!RefMan.Header) {
        return 0;
    }
    if (!RefMan.Header->Unknown68) {
        return 0;
    }
    return RefMan.Header->Unknown68[index];
}
#endif

INCLUDE_ASM("main/courseresolve_common", func_00252318__FP17cObjUnknown346488i);
#ifdef SKIP_ASM
tFogVolumeData* func_00252318(cObjUnknown346488* data, int index)
{
    if (index >= 4000) {
        return 0;
    }
    if (!data->Head) {
        return 0;
    }
    if (!data->Head->Unknown70) {
        return 0;
    }
    return static_cast<tFogVolumeData*>(data->Head->Unknown70[index]);
}
#endif

INCLUDE_ASM("main/courseresolve_common", ResolveData___21cCourseResolve_CommonP14tPS2TGroupDataP12tResolveFile);
#ifdef SKIP_ASM
int cCourseResolve_Common::ResolveData_(tPS2TGroupData* data, tResolveFile* file)
{
    void* models[4000];
    void* pointers[1000];
    if (!data) {
        return 3;
    }
    if (!file) {
        return 4;
    }
    if (file->NumModels > 4000) {
        return 6;
    }
    RefMan.Table = reinterpret_cast<cAIUnknownRefTable*>(data);
    RefMan.Header = reinterpret_cast<cAIUnknownRefHeader*>(file);
    RefMan.Unknown08 = models;
    RefMan.Unknown0C = pointers;
    if (ResolveDataHeader(file) != 0 && ResolveTGroupHeader(data, file) != 0) {
        return 0;
    }
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_common", ResolveGrouplessData___21cCourseResolve_CommonP12tResolveFile);
#ifdef SKIP_ASM
int cCourseResolve_Common::ResolveGrouplessData_(tResolveFile* file)
{
    void* models[4000];
    void* pointers[1000];
    if (!file) {
        return 4;
    }
    if (file->NumModels > 4000) {
        return 6;
    }
    RefMan.Header = reinterpret_cast<cAIUnknownRefHeader*>(file);
    RefMan.Unknown08 = models;
    RefMan.Unknown0C = pointers;
    return ResolveDataHeader(file) == 0;
}
#endif

INCLUDE_ASM("main/courseresolve_common", ResolveTGroupHeader__21cCourseResolve_CommonP14tPS2TGroupDataP12tResolveFile);
#ifdef SKIP_ASM
int cCourseResolve_Common::ResolveTGroupHeader(tPS2TGroupData* data, tResolveFile* file)
{
    ResolveDebugPrint("RESOLVING TGROUP HEADER");
    ResolveDebugPrint("Version %c.%c.%c", file->Version[0], file->Version[1], file->Version[2]);
    ResolveDebugPrint("%s Endian", file->Format == 0 ? "Little" : "Big");
    ResolveDebugPrint("%-24s  (%-5.2f, %-5.2f, %-5.2f)", "BBox Min", static_cast<double>(data->BBoxMin[0]),
                      static_cast<double>(data->BBoxMin[1]), static_cast<double>(data->BBoxMin[2]));
    ResolveDebugPrint("%-24s  (%-5.2f, %-5.2f, %-5.2f)", "BBox Max", static_cast<double>(data->BBoxMax[0]),
                      static_cast<double>(data->BBoxMax[1]), static_cast<double>(data->BBoxMax[2]));
    ResolveDebugPrint("%-24s  (%-5.2f, %-5.2f, %-5.2f)", "BBox Center", static_cast<double>(data->BBoxCenter[0]),
                      static_cast<double>(data->BBoxCenter[1]), static_cast<double>(data->BBoxCenter[2]));
    ResolveDebugPrint("%-24s  %-5.2f", "TGroup Size", static_cast<double>(data->TGroupSize));
    ResolveDebugPrint("%-24s  %-6d", "TGroup Width", data->TGroupWidth);
    ResolveDebugPrint("%-24s  %-6d", "TGroup Heigth", data->TGroupHeigth);
    ResolveDebugPrint("%-24s  %-6d", "TGroup Num", data->NumTGroups);
    ResolveDebugPrint("%-24s  %-6d", "TGroup NumUsed", data->NumUsed);
    ResolveDebugPrint("%-24s  %-6d", "TGroup NumEmpty", data->NumEmpty);
    ResolveDebugPrint("%-24s  %-6d", "TGroup Num", data->NumTGroups);
    ResolveDebugPrint("%-24s  %-5.2f", "INode Size", static_cast<double>(data->INodeSize));
    ResolveDebugPrint("%-24s  %-6d", "INode Wide", data->INodeWide);
    ResolveDebugPrint("%-24s  %-6d", "INode Num", data->NumINodes);
    ResolveDebugPrint("%-24s  %-6d", "TGroup Entry Offset", reinterpret_cast<int>(data->TGroups));
    ResolveDebugPrint("%-24s  %-6d", "TGroup Offset", data->TGroupOffset);
    data->TGroups = reinterpret_cast<tPS2TGroupRef*>(reinterpret_cast<int>(data->TGroups) + reinterpret_cast<int>(data));
    data->TGroupOffset += reinterpret_cast<int>(data);
    if (ResolveTGroups(data) == 0) {
        ResolveDebugPrint("ERROR RESOLVING DATA HEADER ");
        return 0;
    }
    ResolveDebugPrint("FINISHED RESOLVING DATA HEADER");
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_common", ResolveTGroups__21cCourseResolve_CommonP14tPS2TGroupData);
#ifdef SKIP_ASM
// 94%, see doc/problematic_functions.md
int cCourseResolve_Common::ResolveTGroups(tPS2TGroupData* data)
{
    ResolveDebugPrint("RESOLVING TGROUPS");
    tPS2TGroupRef* group = data->TGroups;
    for (int i = 0; i < data->NumTGroups; i++) {
        if (group->Offset != 0) {
            group->Offset += reinterpret_cast<int>(data);
            ResolveTGroup(group->Group);
        }
        group++;
    }
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_common", ResolveTGroup__21cCourseResolve_CommonP10tPS2TGroup);
#ifdef SKIP_ASM
int cCourseResolve_Common::ResolveTGroup(tPS2TGroup* group)
{
    ResolveDebugPrint("RESOLVING TGROUP");
    ResolveDebugPrint("%-24s  (%-5.2f, %-5.2f, %-5.2f)", "BBox Min", static_cast<double>(group->BBoxMin[0]),
                      static_cast<double>(group->BBoxMin[1]), static_cast<double>(group->BBoxMin[2]));
    ResolveDebugPrint("%-24s  (%-5.2f, %-5.2f, %-5.2f)", "BBox Max", static_cast<double>(group->BBoxMax[0]),
                      static_cast<double>(group->BBoxMax[1]), static_cast<double>(group->BBoxMax[2]));
    ResolveDebugPrint("%-24s  (%-5.2f, %-5.2f, %-5.2f)", "BBox Center", static_cast<double>(group->BBoxCenter[0]),
                      static_cast<double>(group->BBoxCenter[1]), static_cast<double>(group->BBoxCenter[2]));
    ResolveDebugPrint("%-24s  %-6d", "Num Patches", group->NumPatches);
    ResolveDebugPrint("%-24s  %-6d", "Num Instance", group->NumInstances);
    ResolveDebugPrint("%-24s  %-6d", "Num Particle Instance", group->NumParticleInstances);
    ResolveDebugPrint("%-24s  %-6d", "Num Splines", group->NumSplines);
    ResolveDebugPrint("%-24s  %-6d", "Num Lights Inside", group->NumLightsInside);
    ResolveDebugPrint("%-24s  %-6d", "Num Lights Crossing", group->NumLightsInside);
    ResolveDebugPrint("%-24s  %-6d", "Num Elements", group->NumElements);
    group->Unknown38 += reinterpret_cast<int>(group);
    if (group->PatchesOffset != 0) {
        group->PatchesOffset += reinterpret_cast<int>(group);
    }
    if (group->InstancesOffset != 0) {
        group->InstancesOffset += reinterpret_cast<int>(group);
    }
    if (group->ParticleInstancesOffset != 0) {
        group->ParticleInstancesOffset += reinterpret_cast<int>(group);
    }
    if (group->SplinesOffset != 0) {
        group->SplinesOffset += reinterpret_cast<int>(group);
    }
    if (group->LightsInsideOffset != 0) {
        group->LightsInsideOffset += reinterpret_cast<int>(group);
    }
    if (group->LightsCrossingOffset != 0) {
        group->LightsCrossingOffset += reinterpret_cast<int>(group);
    }
    int i;
    tPS2INode* inode = group->INodes;
    for (i = 0; i < 16; i++) {
        ResolveINode(reinterpret_cast<int>(group), inode);
        inode++;
    }
    tPatchRef* patch = group->Patches;
    for (i = 0; i < group->NumPatches; i++) {
        patch->Pointer = RefMan.func_002549F8(patch->Index);
        patch++;
    }
    tInstanceRef* instance = group->Instances;
    for (i = 0; i < group->NumInstances; i++) {
        instance->Pointer = RefMan.func_00254A28(instance->Index);
        instance++;
    }
    tParticleInstanceRef* particle = group->ParticleInstances;
    for (i = 0; i < group->NumParticleInstances; i++) {
        particle->Pointer = RefMan.func_00254A50(particle->Index);
        particle++;
    }
    tSplineSegmentRef* spline = group->Splines;
    for (i = 0; i < group->NumSplines; i++) {
        spline->Pointer = RefMan.func_00254B50(spline->Index);
        spline++;
    }
    tLightRef* light = group->LightsInside;
    for (i = 0; i < group->NumLightsInside; i++) {
        light->Pointer = RefMan.func_00254A80(light->Index);
        light++;
    }
    tLightRef* crossing = group->LightsCrossing;
    for (i = 0; i < group->NumLightsCrossing; i++) {
        crossing->Pointer = RefMan.func_00254A80(crossing->Index);
        crossing++;
    }
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_common", ResolveINode__21cCourseResolve_CommoniP9tPS2INode);
#ifdef SKIP_ASM
int cCourseResolve_Common::ResolveINode(int base, tPS2INode* node)
{
    ResolveDebugPrint("RESOLVING INODE");
    ResolveDebugPrint("%-24s  (%-5.2f, %-5.2f, %-5.2f)", "BBox Min", static_cast<double>(node->BBoxMin[0]),
                      static_cast<double>(node->BBoxMin[1]), static_cast<double>(node->BBoxMin[2]));
    ResolveDebugPrint("%-24s  (%-5.2f, %-5.2f, %-5.2f)", "BBox Max", static_cast<double>(node->BBoxMax[0]),
                      static_cast<double>(node->BBoxMax[1]), static_cast<double>(node->BBoxMax[2]));
    ResolveDebugPrint("%-24s  (%-5.2f, %-5.2f, %-5.2f)", "BBox Center", static_cast<double>(node->BBoxCenter[0]),
                      static_cast<double>(node->BBoxCenter[1]), static_cast<double>(node->BBoxCenter[2]));
    ResolveDebugPrint("%-32s  %-6d", "Num Patches Inside", node->NumPatchesInside);
    ResolveDebugPrint("%-32s  %-6d", "Num Models Inside", node->NumModelsInside);
    ResolveDebugPrint("%-32s  %-6d", "Num Models & GemsInside", node->NumModelsAndGemsInside);
    ResolveDebugPrint("%-32s  %-6d", "Num Splines Inside", node->NumSplinesInside);
    ResolveDebugPrint("%-32s  %-6d", "Num Lights Inside", node->NumLightsInside);
    ResolveDebugPrint("%-32s  %-6d", "Num Lights Crossing", node->NumLightsCrossing);
    ResolveDebugPrint("%-32s  %-6d", "Num Particle Models Inside", node->NumParticleModelsInside);
    ResolveDebugPrint("%-32s  %-6d", "Patches Offset", node->PatchesOffset);
    ResolveDebugPrint("%-32s  %-6d", "Models Offset", node->ModelsOffset);
    ResolveDebugPrint("%-32s  %-6d", "Splines Offset", node->SplinesOffset);
    ResolveDebugPrint("%-32s  %-6d", "Lights Inside Offset", node->LightsInsideOffset);
    ResolveDebugPrint("%-32s  %-6d", "Lights Crossing Offset", node->LightsCrossingOffset);
    ResolveDebugPrint("%-32s  %-6d", "Particle Models Offset", node->ParticleModelsOffset);
    if (node->PatchesOffset != 0) {
        node->PatchesOffset += base;
    }
    if (node->ModelsOffset != 0) {
        node->ModelsOffset += base;
    }
    if (node->SplinesOffset != 0) {
        node->SplinesOffset += base;
    }
    if (node->LightsInsideOffset != 0) {
        node->LightsInsideOffset += base;
    }
    if (node->LightsCrossingOffset != 0) {
        node->LightsCrossingOffset += base;
    }
    if (node->ParticleModelsOffset != 0) {
        node->ParticleModelsOffset += base;
    }
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_common", ResolveDataHeader__21cCourseResolve_CommonP12tResolveFile);
#ifdef SKIP_ASM
int cCourseResolve_Common::ResolveDataHeader(tResolveFile* file)
{
    ResolveDebugPrint("RESOLVING DATA HEADER");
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
    ResolveDebugPrint("%-32s  %-6d", "Num Player Starts", file->NumPlayerStarts);
    ResolveDebugPrint("%-32s  %-6d", "Num Patches", file->NumPatches);
    ResolveDebugPrint("%-32s  %-6d", "Num Instances", file->NumInstances);
    ResolveDebugPrint("%-32s  %-6d", "Num Particle Instances", file->NumParticleInstances);
    ResolveDebugPrint("%-32s  %-6d", "Num Materials", file->NumMaterials);
    ResolveDebugPrint("%-32s  %-6d", "Num Material Blocks", file->NumMaterialBlocks);
    ResolveDebugPrint("%-32s  %-6d", "Num Lights", file->NumLights);
    ResolveDebugPrint("%-32s  %-6d", "Num Splines", file->NumSplines);
    ResolveDebugPrint("%-32s  %-6d", "Num Spline Segments", file->NumSplineSegments);
    ResolveDebugPrint("%-32s  %-6d", "Num Texture Flips", file->NumTextureFlips);
    ResolveDebugPrint("%-32s  %-6d", "Num Models", file->NumModels);
    ResolveDebugPrint("%-32s  %-6d", "Num Particle Models", file->NumParticleModels);
    ResolveDebugPrint("%-32s  %-6d", "Num Textures", file->NumTextures);
    ResolveDebugPrint("%-32s  %-6d", "Num Cameras", file->NumCameras);
    ResolveDebugPrint("%-32s  %-6d", "Light Map Size", file->LightMapSize);
    ResolveDebugPrint("%-32s  %-6d", "Player Start Offset", file->PlayerStartOffset);
    ResolveDebugPrint("%-32s  %-6d", "Patch Offset", file->PatchOffset);
    ResolveDebugPrint("%-32s  %-6d", "Instance Offset", file->InstanceOffset);
    ResolveDebugPrint("%-32s  %-6d", "Particle Instance Offset", file->ParticleInstanceOffset);
    ResolveDebugPrint("%-32s  %-6d", "Material Offset", file->MaterialOffset);
    ResolveDebugPrint("%-32s  %-6d", "Material Blocks Offset", file->MaterialBlocksOffset);
    ResolveDebugPrint("%-32s  %-6d", "Lights Offset", file->LightsOffset);
    ResolveDebugPrint("%-32s  %-6d", "Spline Offset", file->SplineOffset);
    ResolveDebugPrint("%-32s  %-6d", "Spline Segment Offset", file->SplineSegmentOffset);
    ResolveDebugPrint("%-32s  %-6d", "Texture Flip Offset", file->TextureFlipOffset);
    ResolveDebugPrint("%-32s  %-6d", "Model Pointer Offset", reinterpret_cast<int>(file->ModelPointers));
    ResolveDebugPrint("%-32s  %-6d", "Models Offset", file->ModelsOffset);
    ResolveDebugPrint("%-32s  %-6d", "Particle Model Pointer Offset", reinterpret_cast<int>(file->ParticleModelPointers));
    ResolveDebugPrint("%-32s  %-6d", "Particle Models Offset", file->ParticleModelsOffset);
    ResolveDebugPrint("%-32s  %-6d", "Camera Pointer Offset", reinterpret_cast<int>(file->CameraPointers));
    ResolveDebugPrint("%-32s  %-6d", "Cameras Offset", file->CamerasOffset);
    ResolveDebugPrint("%-32s  %-6d", "Hash Offset", file->HashOffset);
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
    RefMan.func_00254E58();
    RefMan.func_00254E98();
    if (file->MaterialOffset != 0) {
        ResolveMaterials(file->NumMaterials, file->Materials);
    }
    if (file->ModelsOffset != 0) {
        file->ModelsOffset += reinterpret_cast<int>(file);
        file->ModelPointers = reinterpret_cast<int*>(reinterpret_cast<int>(file->ModelPointers) + reinterpret_cast<int>(file));
        ResolveModelPointers(file->NumModels, file->ModelPointers, file->ModelsOffset);
        ResolveModels(file->NumModels, file->Models);
    }
    if (file->ParticleModelsOffset != 0) {
        file->ParticleModelsOffset += reinterpret_cast<int>(file);
        file->ParticleModelPointers = reinterpret_cast<int*>(reinterpret_cast<int>(file->ParticleModelPointers) + reinterpret_cast<int>(file));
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
    if (file->CamerasOffset != 0) {
        file->CamerasOffset += reinterpret_cast<int>(file);
        file->CameraPointers = reinterpret_cast<int*>(reinterpret_cast<int>(file->CameraPointers) + reinterpret_cast<int>(file));
        ResolveCameraPointers(file->NumCameras, file->CameraPointers, file->CamerasOffset);
        ResolveCameras(file->NumCameras, file->Cameras);
    }
    if (file->HashOffset != 0) {
        file->HashOffset += reinterpret_cast<int>(file);
        ResolveHashTable(file->Hash);
    }
    ResolveDebugPrint("FINISHED RESOLVING DATA HEADER");
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_common", ResolveInstances__21cCourseResolve_CommoniP17cAIUnknownRefItem);
#ifdef SKIP_ASM
int cCourseResolve_Common::ResolveInstances(int count, cAIUnknownRefItem* instances)
{
    ResolveDebugPrint("### RESOLVING INSTANCES");
    if (count > 0) {
        do {
            instances->Model = func_002522E0(instances->ModelIndex);
            instances->MaterialBlock = RefMan.Unknown08[instances->MaterialBlockIndex];
            instances->UnknownF4 = 0;
            if (instances->UnknownC4 < 0) {
                instances->UnknownC4 = 0;
            } else {
                instances->UnknownC4Item = RefMan.func_00254A28(instances->UnknownC4);
            }
            if (instances->UnknownC8 < 0) {
                instances->UnknownC8 = 0;
            } else {
                instances->UnknownC8Item = RefMan.func_00254A28(instances->UnknownC8);
            }
            count--;
            instances++;
        } while (count != 0);
    }
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_common", ResolveParticleInstances__21cCourseResolve_CommoniP15tAIUnknownRef70);
#ifdef SKIP_ASM
int cCourseResolve_Common::ResolveParticleInstances(int count, tAIUnknownRef70* instances)
{
    ResolveDebugPrint("### RESOLVING PARTICLE INSTANCES");
    if (count > 0) {
        do {
            instances->ParticleModel =
                func_00252318(reinterpret_cast<cObjUnknown346488*>(&RefMan), instances->ParticleModelIndex);
            instances->Unknown64 = 0;
            count--;
            instances++;
        } while (count != 0);
    }
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_common", ResolveModelPointers__21cCourseResolve_CommoniPii);
#ifdef SKIP_ASM
int cCourseResolve_Common::ResolveModelPointers(int count, int* pointers, int offset)
{
    ResolveDebugPrint("### RESOLVING MODEL POINTERS");
    for (int i = 0; i < count; i++) {
        *pointers += offset;
        pointers++;
    }
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_common", ResolveModels__21cCourseResolve_CommoniP12tPS2ModelDMA);
#ifdef SKIP_ASM
int cCourseResolve_Common::ResolveModels(int count, tPS2ModelDMA* models)
{
    ResolveDebugPrint("### RESOLVING MODELS");
    if (count > 0) {
        do {
            ResolveModel(models);
            count--;
            models = reinterpret_cast<tPS2ModelDMA*>(reinterpret_cast<char*>(models) + models->Length);
        } while (count != 0);
    }
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_common", ResolveModel__21cCourseResolve_CommonP12tPS2ModelDMA);
#ifdef SKIP_ASM
// 91%, see doc/problematic_functions.md
int cCourseResolve_Common::ResolveModel(tPS2ModelDMA* model)
{
    ResolveDebugPrint("### RESOLVING MODEL");
    ResolveDebugPrint("%-24s  %-6d", "Model Length", model->Length);
    ResolveDebugPrint("%-24s  %-6d", "Num Meshes", model->NumHierarchies);
    ResolveDebugPrint("%-24s  %-6d", "Heirarchy Offset", model->HierarchyOffset);
    ResolveDebugPrint("%-24s  %-6d", "Material Block Offset", model->MaterialBlockOffset);
    ResolveDebugPrint("%-24s  %-5.2f", "AnimTime", static_cast<double>(model->AnimTime));
    ResolveDebugPrint("%-24s  (%-5.2f, %-5.2f, %-5.2f)", "Vertex Scale", static_cast<double>(model->VertexScale[0]),
                      static_cast<double>(model->VertexScale[1]), static_cast<double>(model->VertexScale[2]));
    ResolveDebugPrint("%-24s  %-6d", "Num Contexts", model->NumContexts);
    ResolveDebugPrint("%-24s  %-6d", "Num Strips", model->NumStrips);
    ResolveDebugPrint("%-24s  %-6d", "Num Strip Verts", model->NumStripVerts);
    model->HierarchyOffset += reinterpret_cast<int>(model);
    model->MaterialBlock = RefMan.Unknown08[model->MaterialBlockOffset];
    ResolveModelHierarchies(model->NumHierarchies, model->Hierarchies);
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_common", ResolveModelHierarchies__21cCourseResolve_CommoniP13tPS2Hierarchy);
#ifdef SKIP_ASM
// 95.7%, see doc/problematic_functions.md
int cCourseResolve_Common::ResolveModelHierarchies(int count, tPS2Hierarchy* hierarchies)
{
    ResolveDebugPrint("### RESOLVING MODEL HEIRARCHIES");
    int i = 0;
    if (i < count) {
        do {
            ResolveDebugPrint("### RESOLVING MODEL HEIRARCHY");
            ResolveDebugPrint("%-24s  %-6d", "Parent ID", hierarchies->ParentId);
            ResolveDebugPrint("%-24s  %-6d", "Mesh LOD HI Offset", hierarchies->MeshLodHiOffset);
            ResolveDebugPrint("%-24s  %-6d", "Mesh LOD MED Offset", hierarchies->MeshLodMedOffset);
            ResolveDebugPrint("%-24s  %-6d", "Mesh LOD LO Offset", hierarchies->MeshLodLoOffset);
            ResolveDebugPrint("%-24s  %-6d", "Animation Offset", hierarchies->AnimationOffset);
            if (hierarchies->MeshLodHiOffset != 0) {
                hierarchies->MeshLodHiOffset += reinterpret_cast<int>(hierarchies);
                ResolveMesh(hierarchies->MeshLodHi);
            }
            if (hierarchies->MeshLodMedOffset != 0) {
                hierarchies->MeshLodMedOffset += reinterpret_cast<int>(hierarchies);
                if (hierarchies->MeshLodHiOffset != hierarchies->MeshLodMedOffset) {
                    ResolveMesh(hierarchies->MeshLodMed);
                }
            }
            if (hierarchies->MeshLodLoOffset != 0) {
                hierarchies->MeshLodLoOffset += reinterpret_cast<int>(hierarchies);
                if (hierarchies->MeshLodHiOffset != hierarchies->MeshLodLoOffset
                    && hierarchies->MeshLodMedOffset != hierarchies->MeshLodLoOffset) {
                    ResolveMesh(hierarchies->MeshLodLo);
                }
            }
            if (hierarchies->MatrixOffset == 0xFFFFFFFF) {
                hierarchies->Matrix = &t4Matrix::Identity;
            } else {
                hierarchies->MatrixOffset += reinterpret_cast<unsigned int>(hierarchies);
            }
            if (hierarchies->AnimationOffset != 0) {
                hierarchies->AnimationOffset += reinterpret_cast<int>(hierarchies);
                ResolveAnimation(hierarchies->Animation);
            }
            i++;
            hierarchies++;
        } while (i < count);
    }
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_common", ResolveMesh__21cCourseResolve_CommonP8tPS2Mesh);
#ifdef SKIP_ASM
int cCourseResolve_Common::ResolveMesh(tPS2Mesh* mesh)
{
    ResolveDebugPrint("### RESOLVING MESH");
    ResolveDebugPrint("%-24s  %-6d", "Length", mesh->Length);
    ResolveDebugPrint("%-24s  (%-5.2f, %-5.2f, %-5.2f)", "BBox Min", static_cast<double>(mesh->BBoxMin[0]),
                      static_cast<double>(mesh->BBoxMin[1]), static_cast<double>(mesh->BBoxMin[2]));
    ResolveDebugPrint("%-24s  (%-5.2f, %-5.2f, %-5.2f)", "BBox Max", static_cast<double>(mesh->BBoxMax[0]),
                      static_cast<double>(mesh->BBoxMax[1]), static_cast<double>(mesh->BBoxMax[2]));
    ResolveDebugPrint("%-24s  %-6d", "Flags", mesh->Flags);
    ResolveDebugPrint("%-24s  %-6d", "Num Contexts", mesh->NumContexts);
    ResolveDebugPrint("%-24s  %-6d", "Num Faces", mesh->NumFaces);
    mesh->Contexts = reinterpret_cast<tPS2MeshContext**>(reinterpret_cast<int>(mesh->Contexts) + reinterpret_cast<int>(mesh));
    tPS2MeshContext** context = mesh->Contexts;
    for (int i = 0; i < mesh->NumContexts; i++) {
        *context = reinterpret_cast<tPS2MeshContext*>(reinterpret_cast<int>(*context) + reinterpret_cast<int>(context));
        ResolveMeshContext(*context);
        context++;
    }
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_common", ResolveMeshContext__21cCourseResolve_CommonP15tPS2MeshContext);
#ifdef SKIP_ASM
int cCourseResolve_Common::ResolveMeshContext(tPS2MeshContext* context)
{
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_common", ResolveParticleModelPointers__21cCourseResolve_CommoniPii);
#ifdef SKIP_ASM
int cCourseResolve_Common::ResolveParticleModelPointers(int count, int* pointers, int offset)
{
    ResolveDebugPrint("### RESOLVING PARTICLE MODEL POINTERS");
    for (int i = 0; i < count; i++) {
        *pointers += offset;
        pointers++;
    }
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_common", ResolveParticleModels__21cCourseResolve_CommoniP17tPS2ParticleModel);
#ifdef SKIP_ASM
int cCourseResolve_Common::ResolveParticleModels(int count, tPS2ParticleModel* models)
{
    ResolveDebugPrint("### RESOLVING PARTICLE MODELS");
    if (count > 0) {
        do {
            ResolveParticleModel(models);
            count--;
            models = reinterpret_cast<tPS2ParticleModel*>(reinterpret_cast<char*>(models) + models->Length);
        } while (count != 0);
    }
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_common", ResolveParticleModel__21cCourseResolve_CommonP17tPS2ParticleModel);
#ifdef SKIP_ASM
// 93%, see doc/problematic_functions.md
int cCourseResolve_Common::ResolveParticleModel(tPS2ParticleModel* model)
{
    ResolveDebugPrint("### RESOLVING PARTICLE MODEL");
    ResolveDebugPrint("%-24s  %-6d", "Model Length", model->Length);
    ResolveDebugPrint("%-24s  %-6d", "Num Meshes", model->NumHierarchies);
    ResolveDebugPrint("%-24s  %-6d", "Heirarchy Offset", model->HierarchyOffset);
    ResolveDebugPrint("%-24s  %-5.2f", "AnimTime", static_cast<double>(model->AnimTime));
    model->HierarchyOffset += reinterpret_cast<int>(model);
    ResolveParticleModelHierarchies(model->NumHierarchies, model->Hierarchies);
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_common", ResolveParticleModelHierarchies__21cCourseResolve_CommoniP21tPS2ParticleHierarchy);
#ifdef SKIP_ASM
// 93.1%, see doc/problematic_functions.md
int cCourseResolve_Common::ResolveParticleModelHierarchies(int count, tPS2ParticleHierarchy* hierarchies)
{
    ResolveDebugPrint("### RESOLVING PARTICLE MODEL HEIRARCHIES");
    int i = 0;
    if (i < count) {
        do {
            ResolveDebugPrint("### RESOLVING PARTICLE MODEL HEIRARCHY");
            ResolveDebugPrint("%-24s  %-6d", "Parent ID", hierarchies->ParentId);
            ResolveDebugPrint("%-24s  %-6d", "Mesh Offset", hierarchies->MeshOffset);
            ResolveDebugPrint("%-24s  %-6d", "Animation Offset", hierarchies->AnimationOffset);
            if (hierarchies->MeshOffset != 0) {
                hierarchies->MeshOffset += reinterpret_cast<int>(hierarchies);
                ResolveParticleMesh(hierarchies->Mesh);
            }
            if (hierarchies->MatrixOffset == 0xFFFFFFFF) {
                hierarchies->Matrix = &t4Matrix::Identity;
            } else {
                hierarchies->MatrixOffset += reinterpret_cast<unsigned int>(hierarchies);
            }
            if (hierarchies->AnimationOffset != 0) {
                hierarchies->AnimationOffset += reinterpret_cast<int>(hierarchies);
                ResolveAnimation(hierarchies->Animation);
            }
            i++;
            hierarchies++;
        } while (i < count);
    }
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_common", ResolveParticleMesh__21cCourseResolve_CommonP16tPS2ParticleMesh);
#ifdef SKIP_ASM
int cCourseResolve_Common::ResolveParticleMesh(tPS2ParticleMesh* mesh)
{
    ResolveDebugPrint("### RESOLVING PARTICLE MESH");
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

INCLUDE_ASM("main/courseresolve_common", ResolveMaterialBlocks__21cCourseResolve_CommoniPi);
#ifdef SKIP_ASM
int cCourseResolve_Common::ResolveMaterialBlocks(int count, int* blocks)
{
    ResolveDebugPrint("### RESOLVING MATERIAL BLOCKS");
    for (int i = 0; i < count; i++) {
        tMaterialRef* material = reinterpret_cast<tMaterialRef*>(blocks + 1);
        for (int j = 0; j < *blocks; j++) {
            material->Pointer = RefMan.func_00254AF0(material->Index);
            material++;
        }
        blocks += *blocks + 1;
    }
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_common", ResolveAnimation__21cCourseResolve_CommonP13tPS2Animation);
#ifdef SKIP_ASM
// 88%, see doc/problematic_functions.md
int cCourseResolve_Common::ResolveAnimation(tPS2Animation* animation)
{
    ResolveDebugPrint("### RESOLVING ANIMATION");
    int i = 0;
    animation->ChannelsOffset += reinterpret_cast<int>(animation);
    tPS2ChannelRef* channel = animation->Channels;
    if (i < animation->NumChannels) {
        do {
            i++;
            channel->Offset += reinterpret_cast<int>(animation);
            ResolveChannel(channel->Channel);
            channel++;
        } while (i < animation->NumChannels);
    }
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_common", ResolveChannel__21cCourseResolve_CommonP11tPS2Channel);
#ifdef SKIP_ASM
int cCourseResolve_Common::ResolveChannel(tPS2Channel* channel)
{
    ResolveDebugPrint("### RESOLVING CHANNEL");
    channel->Offset += (int)channel;
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_common", ResolveSplines__21cCourseResolve_CommoniP15tAIUnknownRef28P15tAIUnknownRef80);
#ifdef SKIP_ASM
int cCourseResolve_Common::ResolveSplines(int count, tAIUnknownRef28* splines, tAIUnknownRef80* segments)
{
    ResolveDebugPrint("### RESOLVING SPLINES");
    for (int i = 0; i < count; i++) {
        tAIUnknownRef28* spline = RefMan.func_00254B20(i);
        spline->Segment = RefMan.func_00254B50(spline->SegmentIndex);
    }
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_common", ResolveSplineSegments__21cCourseResolve_CommoniP15tAIUnknownRef28P15tAIUnknownRef80);
#ifdef SKIP_ASM
int cCourseResolve_Common::ResolveSplineSegments(int count, tAIUnknownRef28* splines, tAIUnknownRef80* segments)
{
    ResolveDebugPrint("### RESOLVING SPLINE SEGMENTS");
    for (int i = 0; i < count; i++) {
        tAIUnknownRef80* segment = RefMan.func_00254B50(i);
        if (segment->Unknown50 != -1) {
            segment->Unknown50Segment = RefMan.func_00254B50(segment->Unknown50);
        } else {
            segment->Unknown50Segment = 0;
        }
        if (segment->Unknown54 != -1) {
            segment->Unknown54Segment = RefMan.func_00254B50(segment->Unknown54);
        } else {
            segment->Unknown54Segment = 0;
        }
        segment->Spline = RefMan.func_00254B20(segment->SplineIndex);
    }
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_common", ResolveCameraPointers__21cCourseResolve_CommoniPii);
#ifdef SKIP_ASM
int cCourseResolve_Common::ResolveCameraPointers(int count, int* pointers, int offset)
{
    ResolveDebugPrint("### RESOLVING CAMERA POINTERS");
    for (int i = 0; i < count; i++) {
        *pointers += offset;
        pointers++;
    }
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_common", ResolveCameras__21cCourseResolve_CommoniP10tPS2Camera);
#ifdef SKIP_ASM
int cCourseResolve_Common::ResolveCameras(int count, tPS2Camera* cameras)
{
    ResolveDebugPrint("### RESOLVING CAMERAS");
    if (count > 0) {
        do {
            ResolveCamera(cameras);
            count--;
            cameras = reinterpret_cast<tPS2Camera*>(reinterpret_cast<char*>(cameras) + cameras->Length);
        } while (count != 0);
    }
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_common", ResolveCamera__21cCourseResolve_CommonP10tPS2Camera);
#ifdef SKIP_ASM
// 97%, see doc/problematic_functions.md
int cCourseResolve_Common::ResolveCamera(tPS2Camera* camera)
{
    ResolveDebugPrint("### RESOLVING CAMERA");
    ResolveDebugPrint("%-24s  %-6d", "Camera Length", camera->Length);
    ResolveDebugPrint("%-24s  (%-5.2f, %-5.2f, %-5.2f)", "Translation", static_cast<double>(camera->Translation[0]),
                      static_cast<double>(camera->Translation[1]), static_cast<double>(camera->Translation[2]));
    ResolveDebugPrint("%-24s  (%-5.2f, %-5.2f, %-5.2f)", "Rotation", static_cast<double>(camera->Rotation[0]),
                      static_cast<double>(camera->Rotation[1]), static_cast<double>(camera->Rotation[2]));
    ResolveDebugPrint("%-24s  %-6d", "Type", camera->Type);
    ResolveDebugPrint("%-24s  %-6d", "Focal Length", camera->FocalLength);
    ResolveDebugPrint("%-24s  %-5.2f", "Aspect Ratio", static_cast<double>(camera->AspectRatio));
    ResolveDebugPrint("%-24s  %-5.2f  %-5.2f", "Aperture", static_cast<double>(camera->Aperture[0]),
                      static_cast<double>(camera->Aperture[1]));
    ResolveDebugPrint("%-24s  %-5.2f  %-5.2f", "Clip Plane", static_cast<double>(camera->ClipPlane[0]),
                      static_cast<double>(camera->ClipPlane[1]));
    ResolveDebugPrint("%-24s  (%-5.2f, %-5.2f, %-5.2f)", "Interest Point", static_cast<double>(camera->InterestPoint[0]),
                      static_cast<double>(camera->InterestPoint[1]), static_cast<double>(camera->InterestPoint[2]));
    ResolveDebugPrint("%-24s  (%-5.2f, %-5.2f, %-5.2f)", "UpVector", static_cast<double>(camera->UpVector[0]),
                      static_cast<double>(camera->UpVector[1]), static_cast<double>(camera->UpVector[2]));
    if (camera->AnimationOffset != 0) {
        camera->AnimationOffset += reinterpret_cast<int>(camera);
        ResolveAnimation(camera->Animation);
    }
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_common", ResolveMaterials__21cCourseResolve_CommoniP12tPS2Material);
#ifdef SKIP_ASM
int cCourseResolve_Common::ResolveMaterials(int count, tPS2Material* materials)
{
    ResolveDebugPrint("### RESOLVING MATERIALS");
    if (count > 0) {
        do {
            ResolveMaterial(materials);
            count--;
            materials++;
        } while (count != 0);
    }
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_common", ResolveMaterial__21cCourseResolve_CommonP12tPS2Material);
#ifdef SKIP_ASM
int cCourseResolve_Common::ResolveMaterial(tPS2Material* material)
{
    if (material->Unknown44 == -1) {
        material->Unknown44 = 0;
    } else {
        material->Unknown44Pointer = RefMan.Unknown0C[material->Unknown44];
    }
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_common", ResolveHashTable__21cCourseResolve_CommonP22tAIUnknownRefHashBlock);
#ifdef SKIP_ASM
int cCourseResolve_Common::ResolveHashTable(tAIUnknownRefHashBlock* hash)
{
    ResolveDebugPrint("### RESOLVING HASH TABLE");
    ResolveDebugPrint("%-24s  %-6d", "Hash Length", hash->Length);
    ResolveDebugPrint("%-24s  %-6d", "Num Patches", hash->Count04);
    ResolveDebugPrint("%-24s  %-6d", "Num Instances", hash->Count0C);
    ResolveDebugPrint("%-24s  %-6d", "Num Models", hash->Count14);
    ResolveDebugPrint("%-24s  %-6d", "Num Lights", hash->Count1C);
    ResolveDebugPrint("%-24s  %-6d", "Num Splines", hash->Count24);
    ResolveDebugPrint("%-24s  %-6d", "Num Cameras", hash->Count2C);
    int i;
    hash->Hashes08 = reinterpret_cast<tAIUnknownRefHash*>(reinterpret_cast<int>(hash->Hashes08) + reinterpret_cast<int>(hash));
    for (i = 0; i < hash->Count04; i++) {
        hash->Hashes08[i].Value = reinterpret_cast<int>(RefMan.func_002549F8(hash->Hashes08[i].Value));
    }
    hash->Hashes10 = reinterpret_cast<tAIUnknownRefHash*>(reinterpret_cast<int>(hash->Hashes10) + reinterpret_cast<int>(hash));
    for (i = 0; i < hash->Count0C; i++) {
        hash->Hashes10[i].Value = reinterpret_cast<int>(RefMan.func_00254A28(hash->Hashes10[i].Value));
    }
    hash->Hashes18 = reinterpret_cast<tAIUnknownRefHash*>(reinterpret_cast<int>(hash->Hashes18) + reinterpret_cast<int>(hash));
    for (i = 0; i < hash->Count14; i++) {
        hash->Hashes18[i].Value = reinterpret_cast<int>(func_002522E0(hash->Hashes18[i].Value));
    }
    hash->Hashes20 = reinterpret_cast<tAIUnknownRefHash*>(reinterpret_cast<int>(hash->Hashes20) + reinterpret_cast<int>(hash));
    for (i = 0; i < hash->Count1C; i++) {
        hash->Hashes20[i].Value = reinterpret_cast<int>(RefMan.func_00254A80(hash->Hashes20[i].Value));
    }
    hash->Hashes28 = reinterpret_cast<tAIUnknownRefHash*>(reinterpret_cast<int>(hash->Hashes28) + reinterpret_cast<int>(hash));
    for (i = 0; i < hash->Count24; i++) {
        hash->Hashes28[i].Value = reinterpret_cast<int>(RefMan.func_00254B20(hash->Hashes28[i].Value));
    }
    hash->Hashes30 = reinterpret_cast<tAIUnknownRefHash*>(reinterpret_cast<int>(hash->Hashes30) + reinterpret_cast<int>(hash));
    for (i = 0; i < hash->Count2C; i++) {
        hash->Hashes30[i].Value = reinterpret_cast<int>(RefMan.func_00254B78(hash->Hashes30[i].Value));
    }
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_common", func_00254970__16cAIUnknownRefMani);
#ifdef SKIP_ASM
tAIUnknownRefEntry* cAIUnknownRefMan::func_00254970(int index)
{
    if (index >= Table->Count) {
        return 0;
    }
    return &Table->Entries[index];
}
#endif

INCLUDE_ASM("main/courseresolve_common", func_002549A0__16cAIUnknownRefMani);
#ifdef SKIP_ASM
void** cAIUnknownRefMan::func_002549A0(int index)
{
    if (index >= Table->Count) {
        return 0;
    }
    return &Table->Objects[index];
}
#endif

INCLUDE_ASM("main/courseresolve_common", func_002549C8__16cAIUnknownRefMani);
#ifdef SKIP_ASM
tAIUnknownRef0C* cAIUnknownRefMan::func_002549C8(int index)
{
    if (index >= Header->Unknown04) {
        return 0;
    }
    return &Header->Unknown40[index];
}
#endif

INCLUDE_ASM("main/courseresolve_common", func_002549F8__16cAIUnknownRefMani);
#ifdef SKIP_ASM
tAIUnknownRef1C0* cAIUnknownRefMan::func_002549F8(int index)
{
    if (index >= Header->Unknown08) {
        return 0;
    }
    return &Header->Unknown44[index];
}
#endif

INCLUDE_ASM("main/courseresolve_common", func_00254A28__16cAIUnknownRefMani);
#ifdef SKIP_ASM
cAIUnknownRefItem* cAIUnknownRefMan::func_00254A28(int index)
{
    if (index >= Header->Count) {
        return 0;
    }
    return &Header->Items[index];
}
#endif

INCLUDE_ASM("main/courseresolve_common", func_00254A50__16cAIUnknownRefMani);
#ifdef SKIP_ASM
tAIUnknownRef70* cAIUnknownRefMan::func_00254A50(int index)
{
    if (index >= Header->Unknown10) {
        return 0;
    }
    return &Header->Unknown4C[index];
}
#endif

INCLUDE_ASM("main/courseresolve_common", func_00254A80__16cAIUnknownRefMani);
#ifdef SKIP_ASM
tAIUnknownRef5C* cAIUnknownRefMan::func_00254A80(int index)
{
    if (index >= Header->Unknown1C) {
        return 0;
    }
    return &Header->Unknown58[index];
}
#endif

INCLUDE_ASM("main/courseresolve_common", func_00254AB0__16cAIUnknownRefMan);
#ifdef SKIP_ASM
tAIUnknownRef5C* cAIUnknownRefMan::func_00254AB0()
{
    if (Header->Unknown1C < 0) {
        return 0;
    }
    return Header->Unknown58;
}
#endif

INCLUDE_ASM("main/courseresolve_common", func_00254AD0__16cAIUnknownRefMan);
#ifdef SKIP_ASM
tAIUnknownRef5C* cAIUnknownRefMan::func_00254AD0()
{
    if (Header->Unknown1C <= 0) {
        return 0;
    }
    return &Header->Unknown58[1];
}
#endif

INCLUDE_ASM("main/courseresolve_common", func_00254AF0__16cAIUnknownRefMani);
#ifdef SKIP_ASM
tAIUnknownRef48* cAIUnknownRefMan::func_00254AF0(int index)
{
    if (index >= Header->Unknown14) {
        return 0;
    }
    return &Header->Unknown50[index];
}
#endif

INCLUDE_ASM("main/courseresolve_common", func_00254B20__16cAIUnknownRefMani);
#ifdef SKIP_ASM
tAIUnknownRef28* cAIUnknownRefMan::func_00254B20(int index)
{
    if (index >= Header->Unknown20) {
        return 0;
    }
    return &Header->Unknown5C[index];
}
#endif

INCLUDE_ASM("main/courseresolve_common", func_00254B50__16cAIUnknownRefMani);
#ifdef SKIP_ASM
tAIUnknownRef80* cAIUnknownRefMan::func_00254B50(int index)
{
    if (index >= Header->Unknown24) {
        return 0;
    }
    return &Header->Unknown60[index];
}
#endif

INCLUDE_ASM("main/courseresolve_common", func_00254B78__16cAIUnknownRefMani);
#ifdef SKIP_ASM
void* cAIUnknownRefMan::func_00254B78(int index)
{
    if (!Header) {
        return 0;
    }
    void** table = Header->Unknown78;
    if (!table) {
        return 0;
    }
    return table[index];
}
#endif

INCLUDE_ASM("main/courseresolve_common", func_00254BA8__16cAIUnknownRefMan);
#ifdef SKIP_ASM
tAIUnknownRefHashBlock* cAIUnknownRefMan::func_00254BA8()
{
    return Header->HashBlock;
}
#endif

INCLUDE_ASM("main/courseresolve_common", func_00254BB8__16cAIUnknownRefMan);
#ifdef SKIP_ASM
int cAIUnknownRefMan::func_00254BB8()
{
    if (func_00254BA8()) {
        return func_00254BA8()->Count1C;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/courseresolve_common", func_00254BF0__16cAIUnknownRefMan);
#ifdef SKIP_ASM
tAIUnknownRefHash* cAIUnknownRefMan::func_00254BF0()
{
    if (func_00254BA8()) {
        return func_00254BA8()->Hashes20;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/courseresolve_common", func_00254C28__16cAIUnknownRefMan);
#ifdef SKIP_ASM
int cAIUnknownRefMan::func_00254C28()
{
    if (func_00254BA8()) {
        return func_00254BA8()->Count04;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/courseresolve_common", func_00254C60__16cAIUnknownRefMan);
#ifdef SKIP_ASM
tAIUnknownRefHash* cAIUnknownRefMan::func_00254C60()
{
    if (func_00254BA8()) {
        return func_00254BA8()->Hashes08;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/courseresolve_common", func_00254C98__16cAIUnknownRefMan);
#ifdef SKIP_ASM
int cAIUnknownRefMan::func_00254C98()
{
    if (func_00254BA8()) {
        return func_00254BA8()->Count14;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/courseresolve_common", func_00254CD0__16cAIUnknownRefMan);
#ifdef SKIP_ASM
tAIUnknownRefHash* cAIUnknownRefMan::func_00254CD0()
{
    if (func_00254BA8()) {
        return func_00254BA8()->Hashes18;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/courseresolve_common", func_00254D08__16cAIUnknownRefMan);
#ifdef SKIP_ASM
int cAIUnknownRefMan::func_00254D08()
{
    if (func_00254BA8()) {
        return func_00254BA8()->Count0C;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/courseresolve_common", func_00254D40__16cAIUnknownRefMan);
#ifdef SKIP_ASM
tAIUnknownRefHash* cAIUnknownRefMan::func_00254D40()
{
    if (func_00254BA8()) {
        return func_00254BA8()->Hashes10;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/courseresolve_common", func_00254D78__16cAIUnknownRefMan);
#ifdef SKIP_ASM
int cAIUnknownRefMan::func_00254D78()
{
    if (func_00254BA8()) {
        return func_00254BA8()->Count2C;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/courseresolve_common", func_00254DB0__16cAIUnknownRefMan);
#ifdef SKIP_ASM
tAIUnknownRefHash* cAIUnknownRefMan::func_00254DB0()
{
    if (func_00254BA8()) {
        return func_00254BA8()->Hashes30;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/courseresolve_common", func_00254DE8__16cAIUnknownRefMan);
#ifdef SKIP_ASM
int cAIUnknownRefMan::func_00254DE8()
{
    if (func_00254BA8()) {
        return func_00254BA8()->Count24;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/courseresolve_common", func_00254E20__16cAIUnknownRefMan);
#ifdef SKIP_ASM
tAIUnknownRefHash* cAIUnknownRefMan::func_00254E20()
{
    if (func_00254BA8()) {
        return func_00254BA8()->Hashes28;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/courseresolve_common", func_00254E58__16cAIUnknownRefMan);
#ifdef SKIP_ASM
int cAIUnknownRefMan::func_00254E58()
{
    int count = Header->Unknown18;
    void** out = Unknown08;
    int* data = Header->Unknown54;
    for (int i = 0; i < count; i++) {
        *out = data;
        out++;
        data += *data + 1;
    }
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_common", func_00254E98__16cAIUnknownRefMan);
#ifdef SKIP_ASM
int cAIUnknownRefMan::func_00254E98()
{
    int count = Header->Unknown28;
    void** out = Unknown0C;
    int* data = Header->Unknown64;
    for (int i = 0; i < count; i++) {
        *out = data;
        out++;
        data += *data + 1;
    }
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_common", func_00254ED8__FiiUiP17tAIUnknownRefHash);
#ifdef SKIP_ASM
// 53%, see doc/problematic_functions.md
int func_00254ED8(int low, int high, unsigned int key, tAIUnknownRefHash* table)
{
    for (;;) {
        if (high - low < 0) {
            return -1;
        }
        int mid = (high + low) >> 1;
        if (table[mid].Key == key) {
            return mid;
        }
        if (table[mid].Key < key) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
}
#endif

INCLUDE_ASM("main/courseresolve_common", func_00254F30__16cAIUnknownRefManUi);
#ifdef SKIP_ASM
int cAIUnknownRefMan::func_00254F30(unsigned int key)
{
    if (!func_00254BF0()) {
        return 0;
    }
    int index = func_00254ED8(0, func_00254BB8() - 1, key, func_00254BF0());
    if (index < 0) {
        return 0;
    }
    return func_00254BF0()[index].Value;
}
#endif

INCLUDE_ASM("main/courseresolve_common", func_00254FB8__16cAIUnknownRefManUi);
#ifdef SKIP_ASM
int cAIUnknownRefMan::func_00254FB8(unsigned int key)
{
    if (!func_00254C60()) {
        return 0;
    }
    int index = func_00254ED8(0, func_00254C28() - 1, key, func_00254C60());
    if (index < 0) {
        return 0;
    }
    return func_00254C60()[index].Value;
}
#endif

INCLUDE_ASM("main/courseresolve_common", func_00255040__16cAIUnknownRefManUi);
#ifdef SKIP_ASM
int cAIUnknownRefMan::func_00255040(unsigned int key)
{
    if (!func_00254CD0()) {
        return 0;
    }
    int index = func_00254ED8(0, func_00254C98() - 1, key, func_00254CD0());
    if (index < 0) {
        return 0;
    }
    return func_00254CD0()[index].Value;
}
#endif

INCLUDE_ASM("main/courseresolve_common", func_002550C8__16cAIUnknownRefManUi);
#ifdef SKIP_ASM
int cAIUnknownRefMan::func_002550C8(unsigned int key)
{
    if (!func_00254D40()) {
        return 0;
    }
    int index = func_00254ED8(0, func_00254D08() - 1, key, func_00254D40());
    if (index < 0) {
        return 0;
    }
    return func_00254D40()[index].Value;
}
#endif

INCLUDE_ASM("main/courseresolve_common", func_00255150__16cAIUnknownRefManUi);
#ifdef SKIP_ASM
int cAIUnknownRefMan::func_00255150(unsigned int key)
{
    if (!func_00254DB0()) {
        return 0;
    }
    int index = func_00254ED8(0, func_00254D78() - 1, key, func_00254DB0());
    if (index < 0) {
        return 0;
    }
    return func_00254DB0()[index].Value;
}
#endif

INCLUDE_ASM("main/courseresolve_common", func_002551D8__16cAIUnknownRefManUi);
#ifdef SKIP_ASM
int cAIUnknownRefMan::func_002551D8(unsigned int key)
{
    if (!func_00254E20()) {
        return 0;
    }
    int index = func_00254ED8(0, func_00254DE8() - 1, key, func_00254E20());
    if (index < 0) {
        return 0;
    }
    return func_00254E20()[index].Value;
}
#endif

INCLUDE_ASM("main/courseresolve_common", func_00255260__16cAIUnknownRefManUiPi);
#ifdef SKIP_ASM
// 99%, see doc/problematic_functions.md
int cAIUnknownRefMan::func_00255260(unsigned int key, int* type)
{
    if (func_00254E20()) {
        int result = func_00254FB8(key);
        if (result) {
            *type = 1;
            return result;
        }
        result = func_002550C8(key);
        if (result) {
            *type = 2;
            return result;
        }
        result = func_00254F30(key);
        if (result) {
            *type = 4;
            return result;
        }
        result = func_002551D8(key);
        if (result) {
            *type = 5;
            return result;
        }
        result = func_00255150(key);
        if (result) {
            *type = 6;
            return result;
        }
    }
    *type = -1;
    return 0;
}
#endif

INCLUDE_ASM("main/courseresolve_common", ResolveDebugPrint__FPCce);

INCLUDE_ASM("main/courseresolve_common", func_00255338__16cAIUnknownRefManP19cAIUnknownRefHeader);

INCLUDE_ASM("main/courseresolve_common", func_00255340__16cAIUnknownRefManP18cAIUnknownRefTable);

INCLUDE_ASM("main/courseresolve_common", func_00255348__16cAIUnknownRefMani);

INCLUDE_ASM("main/courseresolve_common", func_00255360__16cAIUnknownRefMan);

INCLUDE_ASM("main/courseresolve_common", func_00255368__16cAIUnknownRefManPPv);

INCLUDE_ASM("main/courseresolve_common", func_00255370__16cAIUnknownRefMani);

INCLUDE_ASM("main/courseresolve_common", func_00255388__16cAIUnknownRefMan);

INCLUDE_ASM("main/courseresolve_common", func_00255390__16cAIUnknownRefManPPv);

INCLUDE_ASM("main/courseresolve_common", func_00255398__16cAIUnknownRefMan);

INCLUDE_ASM("main/courseresolve_common", func_002553A8__16cAIUnknownRefMan);

INCLUDE_ASM("main/courseresolve_common", func_002553B8__16cAIUnknownRefMan);

INCLUDE_ASM("main/courseresolve_common", func_002553C8__16cAIUnknownRefMan);

INCLUDE_ASM("main/courseresolve_common", func_002553D8__16cAIUnknownRefMan);

INCLUDE_ASM("main/courseresolve_common", func_002553E8__16cAIUnknownRefMan);

INCLUDE_ASM("main/courseresolve_common", func_002553F8__16cAIUnknownRefMan);

INCLUDE_ASM("main/courseresolve_common", func_00255408__16cAIUnknownRefMan);

INCLUDE_ASM("main/courseresolve_common", func_00255418__16cAIUnknownRefMan);

INCLUDE_ASM("main/courseresolve_common", func_00255428__16cAIUnknownRefMan);

INCLUDE_ASM("main/courseresolve_common", func_00255438__16cAIUnknownRefMan);

INCLUDE_ASM("main/courseresolve_common", func_00255448__16cAIUnknownRefMan);

INCLUDE_ASM("main/courseresolve_common", func_00255458__16cAIUnknownRefMan);

INCLUDE_ASM("main/courseresolve_common", func_00255468__16cAIUnknownRefMan);

INCLUDE_ASM("main/courseresolve_common", func_00255478__16cAIUnknownRefMan);

INCLUDE_ASM("main/courseresolve_common", func_00255488__16cAIUnknownRefMan);

INCLUDE_ASM("main/courseresolve_common", func_00255498__16cAIUnknownRefMan);

INCLUDE_ASM("main/courseresolve_common", func_002554A8__16cAIUnknownRefMan);

INCLUDE_ASM("main/courseresolve_common", func_002554B8__16cAIUnknownRefMan);

INCLUDE_ASM("main/courseresolve_common", func_002554C8__16cAIUnknownRefMan);

INCLUDE_ASM("main/courseresolve_common", func_002554D8__16cAIUnknownRefMan);

INCLUDE_ASM("main/courseresolve_common", func_002554E8__16cAIUnknownRefMan);

INCLUDE_ASM("main/courseresolve_common", func_002554F8__16cAIUnknownRefMan);

INCLUDE_ASM("main/courseresolve_common", func_00255508__16cAIUnknownRefMan);

INCLUDE_ASM("main/courseresolve_common", func_00255518__16cAIUnknownRefMan);

INCLUDE_ASM("main/courseresolve_common", func_00255528__16cAIUnknownRefMan);

INCLUDE_ASM("main/courseresolve_common", func_00255538__16cAIUnknownRefMan);

INCLUDE_ASM("main/courseresolve_common", func_00255548__16cAIUnknownRefMan);

INCLUDE_ASM("main/courseresolve_common", func_00255558__16cAIUnknownRefMan);

INCLUDE_ASM("main/courseresolve_common", func_00255560__16cAIUnknownRefMan);

INCLUDE_ASM("main/courseresolve_common", cCourseResolve_Common___rtti_init);
