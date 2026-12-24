// Descriptive file name (the real one isn't known).
#ifdef SKIP_ASM
#pragma implementation "courseresolve_common.h"
#endif

#include "common.h"
#include "ai/airefman.h"
#include "main/courseresolve_ps2.h"
#include "util/courseresolve.h"
#include "math/matrix.h"

INCLUDE_ASM("main/courseresolve_common", __21cCourseResolve_Common);
#ifdef SKIP_ASM
cCourseResolve_Common::cCourseResolve_Common()
{
    InitCopy_();
}
#endif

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

INCLUDE_ASM("main/courseresolve_common", getModel__21cCourseResolve_Commoni);
#ifdef SKIP_ASM
void* cCourseResolve_Common::getModel(int index)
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

INCLUDE_ASM("main/courseresolve_common", getParticleModel__FP16cAIUnknownRefMani);
#ifdef SKIP_ASM
tPS2ParticleModel* getParticleModel(cAIUnknownRefMan* man, int index)
{
    if (index >= 4000) {
        return 0;
    }
    if (!man->Header) {
        return 0;
    }
    if (!man->Header->Unknown70) {
        return 0;
    }
    return static_cast<tPS2ParticleModel*>(man->Header->Unknown70[index]);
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
    RefMan.Table = reinterpret_cast<cPatchGroupTable*>(data);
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

INCLUDE_RODATA("main/courseresolve_common", D_003A6568);

INCLUDE_RODATA("main/courseresolve_common", D_003A6580);

INCLUDE_RODATA("main/courseresolve_common", D_003A6590);

INCLUDE_RODATA("main/courseresolve_common", D_003A6598);

INCLUDE_RODATA("main/courseresolve_common", D_003A65A0);

INCLUDE_RODATA("main/courseresolve_common", D_003A65C0);

INCLUDE_RODATA("main/courseresolve_common", D_003A65D0);

INCLUDE_RODATA("main/courseresolve_common", D_003A65E0);

INCLUDE_RODATA("main/courseresolve_common", D_003A65F0);

INCLUDE_RODATA("main/courseresolve_common", D_003A6600);

INCLUDE_RODATA("main/courseresolve_common", D_003A6610);

INCLUDE_RODATA("main/courseresolve_common", D_003A6620);

INCLUDE_RODATA("main/courseresolve_common", D_003A6630);

INCLUDE_RODATA("main/courseresolve_common", D_003A6640);

INCLUDE_RODATA("main/courseresolve_common", D_003A6650);

INCLUDE_RODATA("main/courseresolve_common", D_003A6660);

INCLUDE_RODATA("main/courseresolve_common", D_003A6670);

INCLUDE_RODATA("main/courseresolve_common", D_003A6680);

INCLUDE_RODATA("main/courseresolve_common", D_003A6690);

INCLUDE_RODATA("main/courseresolve_common", D_003A66A0);

INCLUDE_RODATA("main/courseresolve_common", D_003A66B8);

INCLUDE_RODATA("main/courseresolve_common", D_003A66C8);

INCLUDE_RODATA("main/courseresolve_common", D_003A66E8);

INCLUDE_ASM("main/courseresolve_common", ResolveTGroups__21cCourseResolve_CommonP14tPS2TGroupData);
#ifdef SKIP_ASM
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
    for (i = 0; i < 16; i++, inode++) {
        ResolveINode(reinterpret_cast<int>(group), inode);
    }
    tPatchRef* patch = group->Patches;
    for (i = 0; i < group->NumPatches; i++) {
        patch->Pointer = RefMan.getPatch(patch->Index);
        patch++;
    }
    tInstanceRef* instance = group->Instances;
    for (i = 0; i < group->NumInstances; i++) {
        instance->Pointer = RefMan.getInstance(instance->Index);
        instance++;
    }
    tParticleInstanceRef* particle = group->ParticleInstances;
    for (i = 0; i < group->NumParticleInstances; i++) {
        particle->Pointer = RefMan.getParticleInstance(particle->Index);
        particle++;
    }
    tSplineSegmentRef* spline = group->Splines;
    for (i = 0; i < group->NumSplines; i++) {
        spline->Pointer = RefMan.getSplineSegment(spline->Index);
        spline++;
    }
    tLightRef* light = group->LightsInside;
    for (i = 0; i < group->NumLightsInside; i++) {
        light->Pointer = RefMan.getLight(light->Index);
        light++;
    }
    tLightRef* crossing = group->LightsCrossing;
    for (i = 0; i < group->NumLightsCrossing; i++) {
        crossing->Pointer = RefMan.getLight(crossing->Index);
        crossing++;
    }
    return 1;
}
#endif

INCLUDE_RODATA("main/courseresolve_common", D_003A6738);

INCLUDE_RODATA("main/courseresolve_common", D_003A6748);

INCLUDE_RODATA("main/courseresolve_common", D_003A6758);

INCLUDE_RODATA("main/courseresolve_common", D_003A6770);

INCLUDE_RODATA("main/courseresolve_common", D_003A6780);

INCLUDE_RODATA("main/courseresolve_common", D_003A6798);

INCLUDE_RODATA("main/courseresolve_common", D_003A67B0);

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

INCLUDE_RODATA("main/courseresolve_common", D_003A67D0);

INCLUDE_RODATA("main/courseresolve_common", D_003A67E0);

INCLUDE_RODATA("main/courseresolve_common", D_003A67F8);

INCLUDE_RODATA("main/courseresolve_common", D_003A6810);

INCLUDE_RODATA("main/courseresolve_common", D_003A6828);

INCLUDE_RODATA("main/courseresolve_common", D_003A6840);

INCLUDE_RODATA("main/courseresolve_common", D_003A6860);

INCLUDE_RODATA("main/courseresolve_common", D_003A6870);

INCLUDE_RODATA("main/courseresolve_common", D_003A6880);

INCLUDE_RODATA("main/courseresolve_common", D_003A6890);

INCLUDE_RODATA("main/courseresolve_common", D_003A68A8);

INCLUDE_RODATA("main/courseresolve_common", D_003A68C0);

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
    RefMan.indexMaterialBlocks();
    RefMan.indexTextureFlips();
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

INCLUDE_RODATA("main/courseresolve_common", D_003A6948);

INCLUDE_RODATA("main/courseresolve_common", D_003A6958);

INCLUDE_RODATA("main/courseresolve_common", D_003A6970);

INCLUDE_RODATA("main/courseresolve_common", D_003A6980);

INCLUDE_RODATA("main/courseresolve_common", D_003A6998);

INCLUDE_RODATA("main/courseresolve_common", D_003A69A8);

INCLUDE_RODATA("main/courseresolve_common", D_003A69C0);

INCLUDE_RODATA("main/courseresolve_common", D_003A69D8);

INCLUDE_RODATA("main/courseresolve_common", D_003A69E8);

INCLUDE_RODATA("main/courseresolve_common", D_003A6A00);

INCLUDE_RODATA("main/courseresolve_common", D_003A6A10);

INCLUDE_RODATA("main/courseresolve_common", D_003A6A20);

INCLUDE_RODATA("main/courseresolve_common", D_003A6A30);

INCLUDE_RODATA("main/courseresolve_common", D_003A6A48);

INCLUDE_RODATA("main/courseresolve_common", D_003A6A58);

INCLUDE_RODATA("main/courseresolve_common", D_003A6A68);

INCLUDE_RODATA("main/courseresolve_common", D_003A6A88);

INCLUDE_RODATA("main/courseresolve_common", D_003A6A98);

INCLUDE_RODATA("main/courseresolve_common", D_003A6AB0);

INCLUDE_RODATA("main/courseresolve_common", D_003A6AC0);

INCLUDE_RODATA("main/courseresolve_common", D_003A6AD0);

INCLUDE_RODATA("main/courseresolve_common", D_003A6AE8);

INCLUDE_RODATA("main/courseresolve_common", D_003A6B00);

INCLUDE_RODATA("main/courseresolve_common", D_003A6B18);

INCLUDE_RODATA("main/courseresolve_common", D_003A6B38);

INCLUDE_RODATA("main/courseresolve_common", D_003A6B50);

INCLUDE_RODATA("main/courseresolve_common", D_003A6B60);

INCLUDE_ASM("main/courseresolve_common", ResolveInstances__21cCourseResolve_CommoniP17cAIUnknownRefItem);
#ifdef SKIP_ASM
int cCourseResolve_Common::ResolveInstances(int count, cAIUnknownRefItem* instances)
{
    ResolveDebugPrint("### RESOLVING INSTANCES");
    for (int i = 0; i < count; i++) {
        instances->Model = getModel(instances->ModelIndex);
        instances->MaterialBlock = RefMan.Unknown08[instances->MaterialBlockIndex];
        instances->UnknownF4 = 0;
        if (instances->UnknownC4 < 0) {
            instances->UnknownC4 = 0;
        } else {
            instances->UnknownC4Item = RefMan.getInstance(instances->UnknownC4);
        }
        if (instances->UnknownC8 < 0) {
            instances->UnknownC8 = 0;
        } else {
            instances->UnknownC8Item = RefMan.getInstance(instances->UnknownC8);
        }
        instances++;
    }
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_common", ResolveParticleInstances__21cCourseResolve_CommoniP15tAIUnknownRef70);
#ifdef SKIP_ASM
int cCourseResolve_Common::ResolveParticleInstances(int count, tAIUnknownRef70* instances)
{
    ResolveDebugPrint("### RESOLVING PARTICLE INSTANCES");
    for (int i = 0; i < count; i++) {
        instances->ParticleModel =
            getParticleModel(&RefMan, instances->ParticleModelIndex);
        instances->Unknown64 = 0;
        instances++;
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
    for (int i = 0; i < count; i++) {
        ResolveModel(models);
        models = reinterpret_cast<tPS2ModelDMA*>(reinterpret_cast<char*>(models) + models->Length);
    }
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_common", ResolveModel__21cCourseResolve_CommonP12tPS2ModelDMA);
#ifdef SKIP_ASM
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

INCLUDE_RODATA("main/courseresolve_common", D_003A6C00);

INCLUDE_RODATA("main/courseresolve_common", D_003A6C10);

INCLUDE_RODATA("main/courseresolve_common", D_003A6C20);

INCLUDE_RODATA("main/courseresolve_common", D_003A6C38);

INCLUDE_RODATA("main/courseresolve_common", D_003A6C50);

INCLUDE_RODATA("main/courseresolve_common", D_003A6C60);

INCLUDE_RODATA("main/courseresolve_common", D_003A6C70);

INCLUDE_RODATA("main/courseresolve_common", D_003A6C80);

INCLUDE_RODATA("main/courseresolve_common", D_003A6C90);

INCLUDE_ASM("main/courseresolve_common", ResolveModelHierarchies__21cCourseResolve_CommoniP13tPS2Hierarchy);
#ifdef SKIP_ASM
int cCourseResolve_Common::ResolveModelHierarchies(int count, tPS2Hierarchy* hierarchies)
{
    ResolveDebugPrint("### RESOLVING MODEL HEIRARCHIES");
    for (int i = 0; i < count; i++) {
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
        hierarchies++;
    }
    return 1;
}
#endif

INCLUDE_RODATA("main/courseresolve_common", D_003A6CE0);

INCLUDE_RODATA("main/courseresolve_common", D_003A6CF0);

INCLUDE_RODATA("main/courseresolve_common", D_003A6D08);

INCLUDE_RODATA("main/courseresolve_common", D_003A6D20);

INCLUDE_RODATA("main/courseresolve_common", D_003A6D38);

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

INCLUDE_RODATA("main/courseresolve_common", D_003A6D68);

INCLUDE_RODATA("main/courseresolve_common", D_003A6D70);

INCLUDE_RODATA("main/courseresolve_common", D_003A6D78);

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
    for (int i = 0; i < count; i++) {
        ResolveParticleModel(models);
        models = reinterpret_cast<tPS2ParticleModel*>(reinterpret_cast<char*>(models) + models->Length);
    }
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_common", ResolveParticleModel__21cCourseResolve_CommonP17tPS2ParticleModel);
#ifdef SKIP_ASM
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
int cCourseResolve_Common::ResolveParticleModelHierarchies(int count, tPS2ParticleHierarchy* hierarchies)
{
    ResolveDebugPrint("### RESOLVING PARTICLE MODEL HEIRARCHIES");
    for (int i = 0; i < count; i++) {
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
        hierarchies++;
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
    int* block = blocks;
    for (int i = 0; i < count; i++) {
        tMaterialRef* material = reinterpret_cast<tMaterialRef*>(block + 1);
        for (int j = 0; j < *block; j++) {
            material->Pointer = RefMan.getMaterial(material->Index);
            material++;
        }
        block += *block + 1;
    }
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_common", ResolveAnimation__21cCourseResolve_CommonP13tPS2Animation);
#ifdef SKIP_ASM
int cCourseResolve_Common::ResolveAnimation(tPS2Animation* animation)
{
    ResolveDebugPrint("### RESOLVING ANIMATION");
    animation->ChannelsOffset += reinterpret_cast<int>(animation);
    tPS2ChannelRef* channel = animation->Channels;
    for (int i = 0; i < animation->NumChannels; i++) {
        channel->Offset += reinterpret_cast<int>(animation);
        ResolveChannel(channel->Channel);
        channel++;
    }
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_common", ResolveChannel__21cCourseResolve_CommonP11tPS2Channel);
#ifdef SKIP_ASM
int cCourseResolve_Common::ResolveChannel(tPS2Channel* channel)
{
    ResolveDebugPrint("### RESOLVING CHANNEL");
    channel->Offset += reinterpret_cast<int>(channel);
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_common", ResolveSplines__21cCourseResolve_CommoniP15tAIUnknownRef28P15tAIUnknownRef80);
#ifdef SKIP_ASM
int cCourseResolve_Common::ResolveSplines(int count, tAIUnknownRef28* splines, tAIUnknownRef80* segments)
{
    ResolveDebugPrint("### RESOLVING SPLINES");
    for (int i = 0; i < count; i++) {
        tAIUnknownRef28* spline = RefMan.getSpline(i);
        spline->Segment = RefMan.getSplineSegment(spline->SegmentIndex);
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
        tAIUnknownRef80* segment = RefMan.getSplineSegment(i);
        if (segment->Unknown50 != -1) {
            segment->Unknown50Segment = RefMan.getSplineSegment(segment->Unknown50);
        } else {
            segment->Unknown50Segment = 0;
        }
        if (segment->Unknown54 != -1) {
            segment->Unknown54Segment = RefMan.getSplineSegment(segment->Unknown54);
        } else {
            segment->Unknown54Segment = 0;
        }
        segment->Spline = RefMan.getSpline(segment->SplineIndex);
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
    for (int i = 0; i < count; i++) {
        ResolveCamera(cameras);
        cameras = reinterpret_cast<tPS2Camera*>(reinterpret_cast<char*>(cameras) + cameras->Length);
    }
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_common", ResolveCamera__21cCourseResolve_CommonP10tPS2Camera);
#ifdef SKIP_ASM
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
    for (int i = 0; i < count; i++, materials++) {
        ResolveMaterial(materials);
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
    hash->Offset08 += reinterpret_cast<int>(hash);
    for (i = 0; i < hash->Count04; i++) {
        hash->Hashes08[i].Value = reinterpret_cast<int>(RefMan.getPatch(hash->Hashes08[i].Value));
    }
    hash->Offset10 += reinterpret_cast<int>(hash);
    for (i = 0; i < hash->Count0C; i++) {
        hash->Hashes10[i].Value = reinterpret_cast<int>(RefMan.getInstance(hash->Hashes10[i].Value));
    }
    hash->Offset18 += reinterpret_cast<int>(hash);
    for (i = 0; i < hash->Count14; i++) {
        hash->Hashes18[i].Value = reinterpret_cast<int>(getModel(hash->Hashes18[i].Value));
    }
    hash->Offset20 += reinterpret_cast<int>(hash);
    for (i = 0; i < hash->Count1C; i++) {
        hash->Hashes20[i].Value = reinterpret_cast<int>(RefMan.getLight(hash->Hashes20[i].Value));
    }
    hash->Offset28 += reinterpret_cast<int>(hash);
    for (i = 0; i < hash->Count24; i++) {
        hash->Hashes28[i].Value = reinterpret_cast<int>(RefMan.getSpline(hash->Hashes28[i].Value));
    }
    hash->Offset30 += reinterpret_cast<int>(hash);
    for (i = 0; i < hash->Count2C; i++) {
        hash->Hashes30[i].Value = reinterpret_cast<int>(RefMan.getCamera(hash->Hashes30[i].Value));
    }
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_common", getEntry__16cAIUnknownRefMani);
#ifdef SKIP_ASM
tAIUnknownRefEntry* cAIUnknownRefMan::getEntry(int index)
{
    if (index >= Table->Count) {
        return 0;
    }
    return &Table->Entries[index];
}
#endif

INCLUDE_ASM("main/courseresolve_common", getGroupSlot__16cAIUnknownRefMani);
#ifdef SKIP_ASM
void** cAIUnknownRefMan::getGroupSlot(int index)
{
    if (index >= Table->Count) {
        return 0;
    }
    return &Table->Objects[index];
}
#endif

INCLUDE_ASM("main/courseresolve_common", getPlayerStart__16cAIUnknownRefMani);
#ifdef SKIP_ASM
tAIUnknownRef0C* cAIUnknownRefMan::getPlayerStart(int index)
{
    if (index >= Header->Unknown04) {
        return 0;
    }
    return &Header->Unknown40[index];
}
#endif

INCLUDE_ASM("main/courseresolve_common", getPatch__16cAIUnknownRefMani);
#ifdef SKIP_ASM
tAIUnknownRef1C0* cAIUnknownRefMan::getPatch(int index)
{
    if (index >= Header->Unknown08) {
        return 0;
    }
    return &Header->Unknown44[index];
}
#endif

INCLUDE_ASM("main/courseresolve_common", getInstance__16cAIUnknownRefMani);
#ifdef SKIP_ASM
cAIUnknownRefItem* cAIUnknownRefMan::getInstance(int index)
{
    if (index >= Header->Count) {
        return 0;
    }
    return &Header->Items[index];
}
#endif

INCLUDE_ASM("main/courseresolve_common", getParticleInstance__16cAIUnknownRefMani);
#ifdef SKIP_ASM
tAIUnknownRef70* cAIUnknownRefMan::getParticleInstance(int index)
{
    if (index >= Header->Unknown10) {
        return 0;
    }
    return &Header->Unknown4C[index];
}
#endif

INCLUDE_ASM("main/courseresolve_common", getLight__16cAIUnknownRefMani);
#ifdef SKIP_ASM
tAIUnknownRef5C* cAIUnknownRefMan::getLight(int index)
{
    if (index >= Header->Unknown1C) {
        return 0;
    }
    return &Header->Unknown58[index];
}
#endif

INCLUDE_ASM("main/courseresolve_common", getFirstLight__16cAIUnknownRefMan);
#ifdef SKIP_ASM
tAIUnknownRef5C* cAIUnknownRefMan::getFirstLight()
{
    if (Header->Unknown1C < 0) {
        return 0;
    }
    return Header->Unknown58;
}
#endif

INCLUDE_ASM("main/courseresolve_common", getSecondLight__16cAIUnknownRefMan);
#ifdef SKIP_ASM
tAIUnknownRef5C* cAIUnknownRefMan::getSecondLight()
{
    if (Header->Unknown1C <= 0) {
        return 0;
    }
    return &Header->Unknown58[1];
}
#endif

INCLUDE_ASM("main/courseresolve_common", getMaterial__16cAIUnknownRefMani);
#ifdef SKIP_ASM
tAIUnknownRef48* cAIUnknownRefMan::getMaterial(int index)
{
    if (index >= Header->Unknown14) {
        return 0;
    }
    return &Header->Unknown50[index];
}
#endif

INCLUDE_ASM("main/courseresolve_common", getSpline__16cAIUnknownRefMani);
#ifdef SKIP_ASM
tAIUnknownRef28* cAIUnknownRefMan::getSpline(int index)
{
    if (index >= Header->Unknown20) {
        return 0;
    }
    return &Header->Unknown5C[index];
}
#endif

INCLUDE_ASM("main/courseresolve_common", getSplineSegment__16cAIUnknownRefMani);
#ifdef SKIP_ASM
tAIUnknownRef80* cAIUnknownRefMan::getSplineSegment(int index)
{
    if (index >= Header->Unknown24) {
        return 0;
    }
    return &Header->Unknown60[index];
}
#endif

INCLUDE_ASM("main/courseresolve_common", getCamera__16cAIUnknownRefMani);
#ifdef SKIP_ASM
void* cAIUnknownRefMan::getCamera(int index)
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

INCLUDE_ASM("main/courseresolve_common", getHashTable__16cAIUnknownRefMan);
#ifdef SKIP_ASM
tAIUnknownRefHashBlock* cAIUnknownRefMan::getHashTable()
{
    return Header->HashBlock;
}
#endif

INCLUDE_ASM("main/courseresolve_common", getNumLightHashes__16cAIUnknownRefMan);
#ifdef SKIP_ASM
int cAIUnknownRefMan::getNumLightHashes()
{
    if (getHashTable()) {
        return getHashTable()->Count1C;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/courseresolve_common", getLightHashes__16cAIUnknownRefMan);
#ifdef SKIP_ASM
tCourseHashEntry* cAIUnknownRefMan::getLightHashes()
{
    if (getHashTable()) {
        return getHashTable()->Hashes20;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/courseresolve_common", getNumPatchHashes__16cAIUnknownRefMan);
#ifdef SKIP_ASM
int cAIUnknownRefMan::getNumPatchHashes()
{
    if (getHashTable()) {
        return getHashTable()->Count04;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/courseresolve_common", getPatchHashes__16cAIUnknownRefMan);
#ifdef SKIP_ASM
tCourseHashEntry* cAIUnknownRefMan::getPatchHashes()
{
    if (getHashTable()) {
        return getHashTable()->Hashes08;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/courseresolve_common", getNumModelHashes__16cAIUnknownRefMan);
#ifdef SKIP_ASM
int cAIUnknownRefMan::getNumModelHashes()
{
    if (getHashTable()) {
        return getHashTable()->Count14;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/courseresolve_common", getModelHashes__16cAIUnknownRefMan);
#ifdef SKIP_ASM
tCourseHashEntry* cAIUnknownRefMan::getModelHashes()
{
    if (getHashTable()) {
        return getHashTable()->Hashes18;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/courseresolve_common", getNumInstanceHashes__16cAIUnknownRefMan);
#ifdef SKIP_ASM
int cAIUnknownRefMan::getNumInstanceHashes()
{
    if (getHashTable()) {
        return getHashTable()->Count0C;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/courseresolve_common", getInstanceHashes__16cAIUnknownRefMan);
#ifdef SKIP_ASM
tCourseHashEntry* cAIUnknownRefMan::getInstanceHashes()
{
    if (getHashTable()) {
        return getHashTable()->Hashes10;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/courseresolve_common", getNumCameraHashes__16cAIUnknownRefMan);
#ifdef SKIP_ASM
int cAIUnknownRefMan::getNumCameraHashes()
{
    if (getHashTable()) {
        return getHashTable()->Count2C;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/courseresolve_common", getCameraHashes__16cAIUnknownRefMan);
#ifdef SKIP_ASM
tCourseHashEntry* cAIUnknownRefMan::getCameraHashes()
{
    if (getHashTable()) {
        return getHashTable()->Hashes30;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/courseresolve_common", getNumSplineHashes__16cAIUnknownRefMan);
#ifdef SKIP_ASM
int cAIUnknownRefMan::getNumSplineHashes()
{
    if (getHashTable()) {
        return getHashTable()->Count24;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/courseresolve_common", getSplineHashes__16cAIUnknownRefMan);
#ifdef SKIP_ASM
tCourseHashEntry* cAIUnknownRefMan::getSplineHashes()
{
    if (getHashTable()) {
        return getHashTable()->Hashes28;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/courseresolve_common", indexMaterialBlocks__16cAIUnknownRefMan);
#ifdef SKIP_ASM
int cAIUnknownRefMan::indexMaterialBlocks()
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

INCLUDE_ASM("main/courseresolve_common", indexTextureFlips__16cAIUnknownRefMan);
#ifdef SKIP_ASM
int cAIUnknownRefMan::indexTextureFlips()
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

INCLUDE_ASM("main/courseresolve_common", findHash__FiiUiP16tCourseHashEntry);
#ifdef SKIP_ASM
int findHash(int low, int high, unsigned int key, tCourseHashEntry* table)
{
    if (high - low < 0) {
        return -1;
    }
    do {
        int mid = (high + low) >> 1;
        if (table[mid].Key == key) {
            return mid;
        }
        if (table[mid].Key < key) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    } while (high - low >= 0);
    return -1;
}
#endif

INCLUDE_ASM("main/courseresolve_common", findLightByHash__16cAIUnknownRefManUi);
#ifdef SKIP_ASM
int cAIUnknownRefMan::findLightByHash(unsigned int key)
{
    if (!getLightHashes()) {
        return 0;
    }
    int index = findHash(0, getNumLightHashes() - 1, key, getLightHashes());
    if (index < 0) {
        return 0;
    }
    return getLightHashes()[index].Value;
}
#endif

INCLUDE_ASM("main/courseresolve_common", findPatchByHash__16cAIUnknownRefManUi);
#ifdef SKIP_ASM
int cAIUnknownRefMan::findPatchByHash(unsigned int key)
{
    if (!getPatchHashes()) {
        return 0;
    }
    int index = findHash(0, getNumPatchHashes() - 1, key, getPatchHashes());
    if (index < 0) {
        return 0;
    }
    return getPatchHashes()[index].Value;
}
#endif

INCLUDE_ASM("main/courseresolve_common", findModelByHash__16cAIUnknownRefManUi);
#ifdef SKIP_ASM
int cAIUnknownRefMan::findModelByHash(unsigned int key)
{
    if (!getModelHashes()) {
        return 0;
    }
    int index = findHash(0, getNumModelHashes() - 1, key, getModelHashes());
    if (index < 0) {
        return 0;
    }
    return getModelHashes()[index].Value;
}
#endif

INCLUDE_ASM("main/courseresolve_common", findInstanceByHash__16cAIUnknownRefManUi);
#ifdef SKIP_ASM
int cAIUnknownRefMan::findInstanceByHash(unsigned int key)
{
    if (!getInstanceHashes()) {
        return 0;
    }
    int index = findHash(0, getNumInstanceHashes() - 1, key, getInstanceHashes());
    if (index < 0) {
        return 0;
    }
    return getInstanceHashes()[index].Value;
}
#endif

INCLUDE_ASM("main/courseresolve_common", findCameraByHash__16cAIUnknownRefManUi);
#ifdef SKIP_ASM
int cAIUnknownRefMan::findCameraByHash(unsigned int key)
{
    if (!getCameraHashes()) {
        return 0;
    }
    int index = findHash(0, getNumCameraHashes() - 1, key, getCameraHashes());
    if (index < 0) {
        return 0;
    }
    return getCameraHashes()[index].Value;
}
#endif

INCLUDE_ASM("main/courseresolve_common", findSplineByHash__16cAIUnknownRefManUi);
#ifdef SKIP_ASM
int cAIUnknownRefMan::findSplineByHash(unsigned int key)
{
    if (!getSplineHashes()) {
        return 0;
    }
    int index = findHash(0, getNumSplineHashes() - 1, key, getSplineHashes());
    if (index < 0) {
        return 0;
    }
    return getSplineHashes()[index].Value;
}
#endif

INCLUDE_ASM("main/courseresolve_common", findObjectByHash__16cAIUnknownRefManUiPi);
#ifdef SKIP_ASM
int cAIUnknownRefMan::findObjectByHash(unsigned int key, int* type)
{
    if (!getSplineHashes()) {
        *type = -1;
        return 0;
    }
    int result = findPatchByHash(key);
    if (result) {
        *type = 1;
        return result;
    }
    result = findInstanceByHash(key);
    if (result) {
        *type = 2;
        return result;
    }
    result = findLightByHash(key);
    if (result) {
        *type = 4;
        return result;
    }
    result = findSplineByHash(key);
    if (result) {
        *type = 5;
        return result;
    }
    result = findCameraByHash(key);
    if (result) {
        *type = 6;
        return result;
    }
    *type = -1;
    return 0;
}
#endif

INCLUDE_ASM("main/courseresolve_common", ResolveDebugPrint__FPCce);
#ifdef SKIP_ASM
// Prints nothing in the retail build.
void ResolveDebugPrint(const char*, ...)
{
}
#endif

INCLUDE_ASM("main/courseresolve_common", setHeader__21cCourseResolve_CommonP19cAIUnknownRefHeader);

INCLUDE_ASM("main/courseresolve_common", setTable__21cCourseResolve_CommonP16cPatchGroupTable);

INCLUDE_ASM("main/courseresolve_common", getTextureFlip__21cCourseResolve_Commoni);

INCLUDE_ASM("main/courseresolve_common", getTextureFlips__21cCourseResolve_Common);

INCLUDE_ASM("main/courseresolve_common", setTextureFlips__21cCourseResolve_CommonPPv);

INCLUDE_ASM("main/courseresolve_common", getMaterialBlock__21cCourseResolve_Commoni);

INCLUDE_ASM("main/courseresolve_common", getMaterialBlocks__21cCourseResolve_Common);

INCLUDE_ASM("main/courseresolve_common", setMaterialBlocks__21cCourseResolve_CommonPPv);

INCLUDE_ASM("main/courseresolve_common", getNumCameras__21cCourseResolve_Common);

INCLUDE_ASM("main/courseresolve_common", getCameraData__21cCourseResolve_Common);

INCLUDE_ASM("main/courseresolve_common", getNumSplineSegments__21cCourseResolve_Common);

INCLUDE_ASM("main/courseresolve_common", getSplineSegments__21cCourseResolve_Common);

INCLUDE_ASM("main/courseresolve_common", getNumSplines__21cCourseResolve_Common);

INCLUDE_ASM("main/courseresolve_common", getSplines__21cCourseResolve_Common);

INCLUDE_ASM("main/courseresolve_common", getNumMaterialBlocks__21cCourseResolve_Common);

INCLUDE_ASM("main/courseresolve_common", getTextureFlipData__21cCourseResolve_Common);

INCLUDE_ASM("main/courseresolve_common", getMaterialBlockData__21cCourseResolve_Common);

INCLUDE_ASM("main/courseresolve_common", getNumMaterials__21cCourseResolve_Common);

INCLUDE_ASM("main/courseresolve_common", getMaterials__21cCourseResolve_Common);

INCLUDE_ASM("main/courseresolve_common", func_00255448__21cCourseResolve_Common);

INCLUDE_ASM("main/courseresolve_common", func_00255458__21cCourseResolve_Common);

INCLUDE_ASM("main/courseresolve_common", getLights__21cCourseResolve_Common);

INCLUDE_ASM("main/courseresolve_common", getNumParticleInstances__21cCourseResolve_Common);

INCLUDE_ASM("main/courseresolve_common", getParticleInstances__21cCourseResolve_Common);

INCLUDE_ASM("main/courseresolve_common", getNumParticleModels__21cCourseResolve_Common);

INCLUDE_ASM("main/courseresolve_common", getParticleModelData__21cCourseResolve_Common);

INCLUDE_ASM("main/courseresolve_common", getNumInstances__21cCourseResolve_Common);

INCLUDE_ASM("main/courseresolve_common", getInstances__21cCourseResolve_Common);

INCLUDE_ASM("main/courseresolve_common", getNumModels__21cCourseResolve_Common);

INCLUDE_ASM("main/courseresolve_common", getModelData__21cCourseResolve_Common);

INCLUDE_ASM("main/courseresolve_common", getNumPatches__21cCourseResolve_Common);

INCLUDE_ASM("main/courseresolve_common", getPatches__21cCourseResolve_Common);

INCLUDE_ASM("main/courseresolve_common", getNumPlayerStarts__21cCourseResolve_Common);

INCLUDE_ASM("main/courseresolve_common", getPlayerStarts__21cCourseResolve_Common);

INCLUDE_ASM("main/courseresolve_common", getGroups__21cCourseResolve_Common);

INCLUDE_ASM("main/courseresolve_common", getEntries__21cCourseResolve_Common);

INCLUDE_ASM("main/courseresolve_common", getHeader__21cCourseResolve_Common);

INCLUDE_ASM("main/courseresolve_common", getTable__21cCourseResolve_Common);

INCLUDE_RODATA("main/courseresolve_common", _vt$21cCourseResolve_Common);

INCLUDE_ASM("main/courseresolve_common", __tf21cCourseResolve_Common);
