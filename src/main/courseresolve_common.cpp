// Descriptive file name (the real one isn't known).
#ifdef SKIP_ASM
#pragma implementation "airefman.h"
#endif

#include "common.h"
#include "ai/aiworld.h"
#include "main/courseresolve_ps2.h"
#include "math/matrix.h"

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
    Unknown00 = 0;
    File = 0;
    Unknown08 = 0;
    Unknown0C = 0;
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
    if (!File) {
        return 0;
    }
    if (!File->Unknown68) {
        return 0;
    }
    return File->Unknown68[index];
}
#endif

INCLUDE_ASM("main/courseresolve_common", func_00252318__FP17cObjUnknown346488i);

INCLUDE_ASM("main/courseresolve_common", ResolveData___21cCourseResolve_CommonP14tPS2TGroupDataP12tResolveFile);
#ifdef SKIP_ASM
int cCourseResolve_Common::ResolveData_(tPS2TGroupData* data, tResolveFile* file)
{
    int models[4000];
    int pointers[1000];
    if (!data) {
        return 3;
    }
    if (!file) {
        return 4;
    }
    if (file->NumModels > 4000) {
        return 6;
    }
    Unknown00 = data;
    File = file;
    Unknown08 = models;
    Unknown0C = pointers;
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
    int models[4000];
    int pointers[1000];
    if (!file) {
        return 4;
    }
    if (file->NumModels > 4000) {
        return 6;
    }
    File = file;
    Unknown08 = models;
    Unknown0C = pointers;
    return ResolveDataHeader(file) == 0;
}
#endif

INCLUDE_ASM("main/courseresolve_common", ResolveTGroupHeader__21cCourseResolve_CommonP14tPS2TGroupDataP12tResolveFile);
#ifdef SKIP_ASM
int cCourseResolve_Common::ResolveTGroupHeader(tPS2TGroupData* data, tResolveFile* file)
{
    ResolveDebugPrint("RESOLVING TGROUP HEADER");
    ResolveDebugPrint("Version %c.%c.%c", file->Version[0], file->Version[1], file->Version[2]);
    ResolveDebugPrint("%s Endian", file->BigEndian == 0 ? "Little" : "Big");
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
    data->TGroups = reinterpret_cast<tPS2TGroup**>(reinterpret_cast<int>(data->TGroups) + reinterpret_cast<int>(data));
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
    tPS2TGroup** group = data->TGroups;
    for (int i = 0; i < data->NumTGroups; i++) {
        if (*group != 0) {
            *group = reinterpret_cast<tPS2TGroup*>(reinterpret_cast<int>(*group) + reinterpret_cast<int>(data));
            ResolveTGroup(*group);
        }
        group++;
    }
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_common", cCourseResolve_Common__ResolveTGroup);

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

INCLUDE_ASM("main/courseresolve_common", cCourseResolve_Common__ResolveDataHeader);

INCLUDE_ASM("main/courseresolve_common", cCourseResolve_Common__ResolveInstances);

INCLUDE_ASM("main/courseresolve_common", cCourseResolve_Common__ResolveParticleInstances);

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
    ResolveDebugPrint("%-24s  %-6d", "Heirarchy Offset", reinterpret_cast<int>(model->Hierarchies));
    ResolveDebugPrint("%-24s  %-6d", "Material Block Offset", model->MaterialBlockOffset);
    ResolveDebugPrint("%-24s  %-5.2f", "AnimTime", static_cast<double>(model->AnimTime));
    ResolveDebugPrint("%-24s  (%-5.2f, %-5.2f, %-5.2f)", "Vertex Scale", static_cast<double>(model->VertexScale[0]),
                      static_cast<double>(model->VertexScale[1]), static_cast<double>(model->VertexScale[2]));
    ResolveDebugPrint("%-24s  %-6d", "Num Contexts", model->NumContexts);
    ResolveDebugPrint("%-24s  %-6d", "Num Strips", model->NumStrips);
    ResolveDebugPrint("%-24s  %-6d", "Num Strip Verts", model->NumStripVerts);
    model->Hierarchies = reinterpret_cast<tPS2HierarchyDMA*>(reinterpret_cast<int>(model->Hierarchies) + reinterpret_cast<int>(model));
    model->MaterialBlockOffset = Unknown08[model->MaterialBlockOffset];
    ResolveModelHierarchies(model->NumHierarchies, reinterpret_cast<tPS2Hierarchy*>(model->Hierarchies));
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
                ResolveMesh(reinterpret_cast<tPS2Mesh*>(hierarchies->MeshLodHiOffset));
            }
            if (hierarchies->MeshLodMedOffset != 0) {
                hierarchies->MeshLodMedOffset += reinterpret_cast<int>(hierarchies);
                if (hierarchies->MeshLodHiOffset != hierarchies->MeshLodMedOffset) {
                    ResolveMesh(reinterpret_cast<tPS2Mesh*>(hierarchies->MeshLodMedOffset));
                }
            }
            if (hierarchies->MeshLodLoOffset != 0) {
                hierarchies->MeshLodLoOffset += reinterpret_cast<int>(hierarchies);
                if (hierarchies->MeshLodHiOffset != hierarchies->MeshLodLoOffset
                    && hierarchies->MeshLodMedOffset != hierarchies->MeshLodLoOffset) {
                    ResolveMesh(reinterpret_cast<tPS2Mesh*>(hierarchies->MeshLodLoOffset));
                }
            }
            if (hierarchies->MatrixOffset == 0xFFFFFFFF) {
                hierarchies->MatrixOffset = reinterpret_cast<unsigned int>(&t4Matrix::Identity);
            } else {
                hierarchies->MatrixOffset += reinterpret_cast<unsigned int>(hierarchies);
            }
            if (hierarchies->AnimationOffset != 0) {
                hierarchies->AnimationOffset += reinterpret_cast<int>(hierarchies);
                ResolveAnimation(reinterpret_cast<tPS2Animation*>(hierarchies->AnimationOffset));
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
    mesh->ContextOffsets = reinterpret_cast<int*>(reinterpret_cast<int>(mesh->ContextOffsets) + reinterpret_cast<int>(mesh));
    int* context = mesh->ContextOffsets;
    for (int i = 0; i < mesh->NumContexts; i++) {
        *context += reinterpret_cast<int>(context);
        ResolveMeshContext(reinterpret_cast<tPS2MeshContext*>(*context));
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
    ResolveParticleModelHierarchies(model->NumHierarchies, reinterpret_cast<tPS2ParticleHierarchy*>(model->HierarchyOffset));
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
                ResolveParticleMesh(reinterpret_cast<tPS2ParticleMesh*>(hierarchies->MeshOffset));
            }
            if (hierarchies->MatrixOffset == 0xFFFFFFFF) {
                hierarchies->MatrixOffset = reinterpret_cast<unsigned int>(&t4Matrix::Identity);
            } else {
                hierarchies->MatrixOffset += reinterpret_cast<unsigned int>(hierarchies);
            }
            if (hierarchies->AnimationOffset != 0) {
                hierarchies->AnimationOffset += reinterpret_cast<int>(hierarchies);
                ResolveAnimation(reinterpret_cast<tPS2Animation*>(hierarchies->AnimationOffset));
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

INCLUDE_ASM("main/courseresolve_common", cCourseResolve_Common__ResolveMaterialBlocks);

INCLUDE_ASM("main/courseresolve_common", ResolveAnimation__21cCourseResolve_CommonP13tPS2Animation);
#ifdef SKIP_ASM
// 88%, see doc/problematic_functions.md
int cCourseResolve_Common::ResolveAnimation(tPS2Animation* animation)
{
    ResolveDebugPrint("### RESOLVING ANIMATION");
    int i = 0;
    animation->Channels = reinterpret_cast<int*>(reinterpret_cast<int>(animation->Channels) + reinterpret_cast<int>(animation));
    int* channel = animation->Channels;
    if (i < animation->NumChannels) {
        do {
            i++;
            *channel += reinterpret_cast<int>(animation);
            ResolveChannel(reinterpret_cast<tPS2Channel*>(*channel));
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

INCLUDE_ASM("main/courseresolve_common", cCourseResolve_Common__ResolveSplines);

INCLUDE_ASM("main/courseresolve_common", cCourseResolve_Common__ResolveSplineSegments);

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
        ResolveAnimation(reinterpret_cast<tPS2Animation*>(camera->AnimationOffset));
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
        material->Unknown44 = Unknown0C[material->Unknown44];
    }
    return 1;
}
#endif

INCLUDE_ASM("main/courseresolve_common", cCourseResolve_Common__ResolveHashTable);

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
