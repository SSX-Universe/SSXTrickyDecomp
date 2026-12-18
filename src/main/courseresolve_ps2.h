#ifndef MAIN_COURSERESOLVE_PS2_H
#define MAIN_COURSERESOLVE_PS2_H

#include "common.h"

// The course data resolver: it turns the offsets in a loaded course file into pointers. The hierarchy is the RTTI's
// (cCourseResolve_Common <- cCourseResolve_PS2 <- cCourseResolve); the member names are the upstream decomp's. Only
// what decompiled code uses is declared; the virtuals are in the order of the retail vtable (the slot is in the
// comment, the type-info entry not counted).

// A texture group of the course data (unnamed).
struct tPS2TGroup;

// The head of the texture group data (unnamed): the bounds, the sizes and the offset of the texture groups.
struct tPS2TGroupData {
    /* 0x00 */ char Unknown00[4];
    /* 0x04 */ float BBoxMin[3];
    /* 0x10 */ float BBoxMax[3];
    /* 0x1C */ float BBoxCenter[3];
    /* 0x28 */ float TGroupSize;
    /* 0x2C */ int TGroupWidth;
    /* 0x30 */ int TGroupHeigth;
    /* 0x34 */ int NumTGroups;
    /* 0x38 */ int NumUsed;
    /* 0x3C */ int NumEmpty;
    /* 0x40 */ float INodeSize;
    /* 0x44 */ int INodeWide;
    /* 0x48 */ int NumINodes;
    /* 0x4C */ tPS2TGroup** TGroups; // offsets of the texture groups from the data, 0 for none; an offset until resolved
    /* 0x50 */ int TGroupOffset;
};

// The file the resolver works on, as far as the PS2 functions read it (unnamed).
struct tResolveFile {
    /* 0x00 */ char Version[3];
    /* 0x03 */ char BigEndian;
    /* 0x04 */ char Unknown04[0x28];
    /* 0x2C */ int NumModels;
    /* 0x30 */ char Unknown30[0x38];
    /* 0x68 */ void** Unknown68; // a table of pointers, 4000 at most
    /* 0x6C */ char Unknown6C[0x4];
    /* 0x70 */ char Unknown70[0x14];
    /* 0x84 */ int Unknown84; // added to the offsets of a mesh context
};

// A mesh context of the course data (unnamed): the offsets that follow are resolved against the file.
struct tPS2MeshContext {
    /* 0x00 */ int Length;
    /* 0x04 */ int MaterialIndex;
    /* 0x08 */ int Unknown08;
    /* 0x0C */ int VifOffset;
};

// An animation of the course data (unnamed): its channel offsets are resolved against the animation itself.
struct tPS2Animation {
    /* 0x00 */ char Unknown00[0x1C];
    /* 0x1C */ int NumChannels;
    /* 0x20 */ int* Channels; // offsets of the channels
};

// A particle model of the course data (unnamed). The models follow each other, each starting with its length.
struct tPS2ParticleModel {
    /* 0x00 */ int Length;
    /* 0x04 */ int NumHierarchies;
    /* 0x08 */ int HierarchyOffset; // resolved to a pointer
    /* 0x0C */ char Unknown0C[4];
    /* 0x10 */ float AnimTime;
};

// One hierarchy of a particle model (unnamed, 0x10 bytes): offsets from the hierarchy itself.
struct tPS2ParticleHierarchy {
    /* 0x00 */ int ParentId;
    /* 0x04 */ int MeshOffset;
    /* 0x08 */ int AnimationOffset;
    /* 0x0C */ unsigned int MatrixOffset; // -1 for the identity matrix
};

// A camera of the course data (unnamed). The cameras follow each other, each starting with its length.
struct tPS2Camera {
    /* 0x00 */ int Length;
    /* 0x04 */ float Translation[3];
    /* 0x10 */ float Rotation[3];
    /* 0x1C */ int Type;
    /* 0x20 */ int FocalLength;
    /* 0x24 */ float AspectRatio;
    /* 0x28 */ float Aperture[2];
    /* 0x30 */ float ClipPlane[2];
    /* 0x38 */ float InterestPoint[3];
    /* 0x44 */ float UpVector[3];
    /* 0x50 */ char Unknown50[4];
    /* 0x54 */ int AnimationOffset; // resolved to a pointer
};

// An INode of the course data (unnamed): the bounds of a part of the course and the offsets of what it holds.
struct tPS2INode {
    /* 0x00 */ float BBoxMin[3];
    /* 0x0C */ float BBoxMax[3];
    /* 0x18 */ float BBoxCenter[3];
    /* 0x24 */ short NumPatchesInside;
    /* 0x26 */ short NumModelsInside;
    /* 0x28 */ short NumModelsAndGemsInside;
    /* 0x2A */ short NumSplinesInside;
    /* 0x2C */ short NumLightsInside;
    /* 0x2E */ short NumLightsCrossing;
    /* 0x30 */ short NumParticleModelsInside;
    /* 0x32 */ char Unknown32[2];
    /* 0x34 */ int PatchesOffset;
    /* 0x38 */ int ModelsOffset;
    /* 0x3C */ int SplinesOffset;
    /* 0x40 */ int LightsInsideOffset;
    /* 0x44 */ int LightsCrossingOffset;
    /* 0x48 */ int ParticleModelsOffset;
};

// A material of the course data (unnamed, 0x48 bytes): its index is resolved to a pointer.
struct tPS2Material {
    /* 0x00 */ char Unknown00[0x44];
    /* 0x44 */ int Unknown44;
};

// A channel of an animation (unnamed): its second word is an offset from the channel itself.
struct tPS2Channel {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Offset;
};

// A particle mesh of the course data (unnamed).
struct tPS2ParticleMesh {
    /* 0x00 */ int Length;
    /* 0x04 */ float BBoxMin[3];
    /* 0x10 */ float BBoxMax[3];
    /* 0x1C */ int Flags;
    /* 0x20 */ int NumVolumes;
    /* 0x24 */ int VolumeOffset; // resolved to a pointer
};

// A mesh of a model hierarchy (unnamed): the packets it holds are read through its fields.
struct tPS2MeshDMA {
    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ int Unknown0C; // the offset resolved by the mesh context
    /* 0x10 */ int Unknown10;
    /* 0x14 */ int Unknown14;
    /* 0x18 */ int Unknown18;
};

// A model hierarchy's list of meshes (unnamed).
struct tPS2MeshListDMA {
    /* 0x00 */ char Unknown00[0x20];
    /* 0x20 */ int NumMeshes;
    /* 0x24 */ char Unknown24[4];
    /* 0x28 */ tPS2MeshDMA** Meshes;
};

// One entry of a model's hierarchy list (unnamed, 0x18 bytes): up to three lists, equal ones are done once.
struct tPS2HierarchyDMA {
    /* 0x00 */ char Unknown00[4];
    /* 0x04 */ tPS2MeshListDMA* First;
    /* 0x08 */ tPS2MeshListDMA* Second;
    /* 0x0C */ tPS2MeshListDMA* Third;
    /* 0x10 */ char Unknown10[8];
};

// A model of the course data (unnamed). The models follow each other, each starting with its length.
struct tPS2ModelDMA {
    /* 0x00 */ int Length;
    /* 0x04 */ int NumHierarchies;
    /* 0x08 */ tPS2HierarchyDMA* Hierarchies;
    /* 0x0C */ int MaterialBlockOffset; // an index into the resolver's table, resolved to the entry
    /* 0x10 */ int Flags;
    /* 0x14 */ float AnimTime;
    /* 0x18 */ float VertexScale[3];
    /* 0x24 */ int NumContexts;
    /* 0x28 */ char Unknown28[4];
    /* 0x2C */ int NumStrips;
    /* 0x30 */ int NumStripVerts;
};

// One hierarchy of a model as the generic resolver reads it (unnamed, 0x18 bytes): offsets from the hierarchy itself.
struct tPS2Hierarchy {
    /* 0x00 */ int ParentId;
    /* 0x04 */ int MeshLodHiOffset;
    /* 0x08 */ int MeshLodMedOffset;
    /* 0x0C */ int MeshLodLoOffset;
    /* 0x10 */ int AnimationOffset;
    /* 0x14 */ unsigned int MatrixOffset; // -1 for the identity matrix
};

// A mesh of the course data as the generic resolver reads it (unnamed): its contexts are resolved against themselves.
struct tPS2Mesh {
    /* 0x00 */ int Length;
    /* 0x04 */ float BBoxMin[3];
    /* 0x10 */ float BBoxMax[3];
    /* 0x1C */ int Flags;
    /* 0x20 */ int NumContexts;
    /* 0x24 */ int NumFaces;
    /* 0x28 */ int* ContextOffsets; // resolved to a pointer; each entry is an offset from itself
};

// The head of the course data the models are resolved from (unnamed): its model count and the model list.
struct tPS2CourseData {
    /* 0x00 */ char Unknown00[0x2C];
    /* 0x2C */ int NumModels;
    /* 0x30 */ char Unknown30[0x3C];
    /* 0x6C */ tPS2ModelDMA* Models;
};

class cCourseResolve_Common {
public:
    virtual ~cCourseResolve_Common();
    virtual void InitCopy_(); // slot 1
    virtual void Init_(); // slot 2
    virtual void InitCopy2_(); // slot 3
    virtual int ResolveData_(tPS2TGroupData* data, tResolveFile* file); // slot 4
    virtual int ResolveGrouplessData_(tResolveFile* file); // slot 5
    virtual int ResolveTGroupHeader(tPS2TGroupData* data, tResolveFile* file); // slot 6
    virtual int ResolveTGroups(tPS2TGroupData* data); // slot 7
    virtual int ResolveTGroup(tPS2TGroup* group); // slot 8 (signature unknown, declared to keep the vtable order)
    virtual int ResolveINode(int base, tPS2INode* node); // slot 9
    virtual int ResolveDataHeader(tResolveFile* file); // slot 10
    virtual void ResolveInstances(); // slot 11 (signature unknown, declared to keep the vtable order)
    virtual int ResolveModelPointers(int count, int* pointers, int offset); // slot 12
    virtual int ResolveModels(int count, tPS2ModelDMA* models); // slot 13
    virtual int ResolveModel(tPS2ModelDMA* model); // slot 14 (signature unknown, declared to keep the vtable order)
    virtual int ResolveModelHierarchies(int count, tPS2Hierarchy* hierarchies); // slot 15
    virtual int ResolveMesh(tPS2Mesh* mesh); // slot 16
    virtual int ResolveMeshContext(tPS2MeshContext* context); // slot 17
    virtual void ResolveMaterialBlocks(); // slot 18 (signature unknown, declared to keep the vtable order)
    virtual int ResolveAnimation(tPS2Animation* animation); // slot 19
    virtual int ResolveChannel(tPS2Channel* channel); // slot 20
    virtual void ResolveParticleInstances(); // slot 21 (signature unknown, declared to keep the vtable order)
    virtual int ResolveParticleModelPointers(int count, int* pointers, int offset); // slot 22
    virtual int ResolveParticleModels(int count, tPS2ParticleModel* models); // slot 23
    virtual int ResolveParticleModel(tPS2ParticleModel* model); // slot 24 (signature unknown, declared to keep the vtable order)
    virtual int ResolveParticleModelHierarchies(int count, tPS2ParticleHierarchy* hierarchies); // slot 25
    virtual int ResolveParticleMesh(tPS2ParticleMesh* mesh); // slot 26
    virtual void ResolveSplines(); // slot 27 (signature unknown, declared to keep the vtable order)
    virtual void ResolveSplineSegments(); // slot 28 (signature unknown, declared to keep the vtable order)
    virtual int ResolveCameraPointers(int count, int* pointers, int offset); // slot 29
    virtual int ResolveCameras(int count, tPS2Camera* cameras); // slot 30
    virtual int ResolveCamera(tPS2Camera* camera); // slot 31 (signature unknown, declared to keep the vtable order)
    virtual int ResolveMaterials(int count, tPS2Material* materials); // slot 32
    virtual int ResolveMaterial(tPS2Material* material); // slot 33
    virtual void ResolveHashTable(); // slot 34 (signature unknown, declared to keep the vtable order)

    void* func_002522E0(int index);

    /* 0x00 */ tPS2TGroupData* Unknown00;
    /* 0x04 */ tResolveFile* File;
    /* 0x08 */ int* Unknown08; // a buffer of 4000 words during ResolveGrouplessData_
    /* 0x0C */ int* Unknown0C; // a buffer of 1000 words
    // vtable pointer at 0x10
};

class cCourseResolve_PS2 : public cCourseResolve_Common {
public:
    cCourseResolve_PS2();
    virtual ~cCourseResolve_PS2();
    virtual int ResolveDataHeader(tResolveFile* file); // slot 10
    virtual int ResolveMeshContext(tPS2MeshContext* context); // slot 17
    virtual int ResolveParticleMesh(tPS2ParticleMesh* mesh); // slot 26
};

class cCourseResolve_PS2;
// Resolving the DMA data of the models (unnamed). The first returns a status: 4 without data, 6 for more than 4000
// models.
int func_00255DF0(cCourseResolve_PS2* resolve, const tPS2CourseData* data);
int func_00255E48(cCourseResolve_PS2* resolve, int count, tPS2ModelDMA* models);
int func_00255EB8(cCourseResolve_PS2* resolve, tPS2ModelDMA* model);
int func_00255F08(cCourseResolve_PS2* resolve, int count, tPS2HierarchyDMA* hierarchies, int flags);
int func_00255FF0(cCourseResolve_PS2* resolve, tPS2MeshListDMA* list, int flags);
int func_00256080(cCourseResolve_PS2* resolve, tPS2MeshDMA* mesh, int flags);
// Unpack a mesh's VIF packets (unnamed; the second is the variant for flag 0x10).
void func_00240A98(int data, int a, int b, int c);
void func_00240C78(int data, int a, int b, int c);

// The debug output of the resolver: compiled out in retail, the call keeps its arguments in the frame.
void ResolveDebugPrint(const char* format, ...);
void func_00256100(const char* format, ...);

#endif /* MAIN_COURSERESOLVE_PS2_H */
