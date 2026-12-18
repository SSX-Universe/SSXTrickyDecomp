#ifndef MAIN_COURSERESOLVE_PS2_H
#define MAIN_COURSERESOLVE_PS2_H

#include "common.h"

// The course data resolver: it turns the offsets in a loaded course file into pointers. The hierarchy is the RTTI's
// (cCourseResolve_Common <- cCourseResolve_PS2 <- cCourseResolve); the member names are the upstream decomp's. Only
// what decompiled code uses is declared; the virtuals are in the order of the retail vtable (the slot is in the
// comment, the type-info entry not counted).

// The file the resolver works on, as far as the PS2 functions read it (unnamed).
struct tResolveFile {
    /* 0x00 */ char Unknown00[0x84];
    /* 0x84 */ int Unknown84; // added to the offsets of a mesh context
};

// A mesh context of the course data (unnamed): the offsets that follow are resolved against the file.
struct tPS2MeshContext {
    /* 0x00 */ int Length;
    /* 0x04 */ int MaterialIndex;
    /* 0x08 */ int Unknown08;
    /* 0x0C */ int VifOffset;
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
    /* 0x0C */ char Unknown0C[4];
    /* 0x10 */ int Flags;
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
    virtual void InitCopy_(); // slot 1 (signature unknown, declared to keep the vtable order)
    virtual void Init_(); // slot 2 (signature unknown, declared to keep the vtable order)
    virtual void InitCopy2_(); // slot 3
    virtual void ResolveData_(); // slot 4 (signature unknown, declared to keep the vtable order)
    virtual void ResolveGrouplessData_(); // slot 5 (signature unknown, declared to keep the vtable order)
    virtual void ResolveTGroupHeader(); // slot 6 (signature unknown, declared to keep the vtable order)
    virtual void ResolveTGroups(); // slot 7 (signature unknown, declared to keep the vtable order)
    virtual void ResolveTGroup(); // slot 8 (signature unknown, declared to keep the vtable order)
    virtual void ResolveINode(); // slot 9 (signature unknown, declared to keep the vtable order)
    virtual void ResolveDataHeader(); // slot 10 (signature unknown, declared to keep the vtable order)
    virtual void ResolveInstances(); // slot 11 (signature unknown, declared to keep the vtable order)
    virtual void ResolveModelPointers(); // slot 12 (signature unknown, declared to keep the vtable order)
    virtual void ResolveModels(); // slot 13 (signature unknown, declared to keep the vtable order)
    virtual void ResolveModel(); // slot 14 (signature unknown, declared to keep the vtable order)
    virtual void ResolveModelHierarchies(); // slot 15 (signature unknown, declared to keep the vtable order)
    virtual void ResolveMesh(); // slot 16 (signature unknown, declared to keep the vtable order)
    virtual int ResolveMeshContext(tPS2MeshContext* context); // slot 17
    virtual void ResolveMaterialBlocks(); // slot 18 (signature unknown, declared to keep the vtable order)
    virtual void ResolveAnimation(); // slot 19 (signature unknown, declared to keep the vtable order)
    virtual void ResolveChannel(); // slot 20 (signature unknown, declared to keep the vtable order)
    virtual void ResolveParticleInstances(); // slot 21 (signature unknown, declared to keep the vtable order)
    virtual void ResolveParticleModelPointers(); // slot 22 (signature unknown, declared to keep the vtable order)
    virtual void ResolveParticleModels(); // slot 23 (signature unknown, declared to keep the vtable order)
    virtual void ResolveParticleModel(); // slot 24 (signature unknown, declared to keep the vtable order)
    virtual void ResolveParticleModelHierarchies(); // slot 25 (signature unknown, declared to keep the vtable order)
    virtual int ResolveParticleMesh(tPS2ParticleMesh* mesh); // slot 26
    virtual void ResolveSplines(); // slot 27 (signature unknown, declared to keep the vtable order)
    virtual void ResolveSplineSegments(); // slot 28 (signature unknown, declared to keep the vtable order)
    virtual void ResolveCameraPointers(); // slot 29 (signature unknown, declared to keep the vtable order)
    virtual void ResolveCameras(); // slot 30 (signature unknown, declared to keep the vtable order)
    virtual void ResolveCamera(); // slot 31 (signature unknown, declared to keep the vtable order)
    virtual void ResolveMaterials(); // slot 32 (signature unknown, declared to keep the vtable order)
    virtual void ResolveMaterial(); // slot 33 (signature unknown, declared to keep the vtable order)
    virtual void ResolveHashTable(); // slot 34 (signature unknown, declared to keep the vtable order)

    void* func_002522E0(int index);

    /* 0x00 */ char Unknown00[4];
    /* 0x04 */ tResolveFile* File;
    /* 0x08 */ char Unknown08[8];
    // vtable pointer at 0x10
};

class cCourseResolve_PS2 : public cCourseResolve_Common {
public:
    cCourseResolve_PS2();
    virtual ~cCourseResolve_PS2();
    virtual void ResolveDataHeader(); // slot 10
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
