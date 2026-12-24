#ifndef MAIN_COURSERESOLVE_PS2_H
#define MAIN_COURSERESOLVE_PS2_H

#include "common.h"
#include "ai/airefman.h"
#include "math/matrix.h"

// The course data resolver: it turns the offsets in a loaded course file into pointers. The hierarchy is the RTTI's
// (cCourseResolve_Common <- cCourseResolve_PS2 <- cCourseResolve); the member names are early hand-given ones. Only
// what decompiled code uses is declared; the virtuals are in the order of the retail vtable (the slot is in the
// comment, the type-info entry not counted).

struct tInstanceRecord;

// The entries of a texture group's lists: an index, resolved to a pointer.
union tPatchRef {
    int Index;
    tPatchRecord* Pointer;
};
union tInstanceRef {
    int Index;
    tInstanceRecord* Pointer;
};
union tParticleInstanceRef {
    int Index;
    tParticleInstanceRecord* Pointer;
};
union tSplineSegmentRef {
    int Index;
    cSplineSegment* Pointer;
};
union tLightRef {
    int Index;
    tLightRecord* Pointer;
};
union tMaterialRef {
    int Index;
    tMaterialRecord* Pointer;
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
    /* 0x34 */ union {
        int PatchesOffset; // resolved to a pointer
        tPatchRef* Patches;
    };
    /* 0x38 */ union {
        int ModelsOffset; // resolved to a pointer
        tInstanceRecord** Models;
    };
    /* 0x3C */ union {
        int SplinesOffset; // resolved to a pointer
        tSplineSegmentRef* Splines;
    };
    /* 0x40 */ union {
        int LightsInsideOffset; // resolved to a pointer
        tLightRef* LightsInside;
    };
    /* 0x44 */ union {
        int LightsCrossingOffset; // resolved to a pointer
        tLightRef* LightsCrossing;
    };
    /* 0x48 */ union {
        int ParticleModelsOffset; // resolved to a pointer
        tParticleInstanceRef* ParticleModels;
    };

    // Descriptive name: inlined in retail's clipGroups; written in place, that function drops from a match to 91.0%.
    bool isEmpty() const
    {
        return !NumPatchesInside && !NumModelsInside && !NumModelsAndGemsInside && !NumSplinesInside && !NumLightsInside &&
               !ParticleModelsOffset;
    }
};

// A texture group of the course data (unnamed): its counts, the offsets of its lists and its 16 INodes.
struct tPS2TGroup {
    /* 0x00 */ float BBoxMin[3];
    /* 0x0C */ float BBoxMax[3];
    /* 0x18 */ float BBoxCenter[3];
    /* 0x24 */ short NumPatches;
    /* 0x26 */ short NumInstances;
    /* 0x28 */ short NumSplines;
    /* 0x2A */ short NumLightsInside;
    /* 0x2C */ short NumLightsCrossing;
    /* 0x2E */ short NumParticleInstances;
    /* 0x30 */ char Unknown30[2];
    /* 0x32 */ short NodesWhollyInView; // a bit for each node, set by clipGroups (descriptive name)
    /* 0x34 */ short NumElements;
    /* 0x36 */ short NodesInView; // the same, with the nodes partly in view (descriptive name)
    /* 0x38 */ union {
        int NodesOffset; // descriptive names: the offset of INodes, resolved to a pointer
        tPS2INode* Nodes;
    };
    /* 0x3C */ union {
        int PatchesOffset; // resolved to a pointer
        tPatchRef* Patches;
    };
    /* 0x40 */ union {
        int InstancesOffset; // resolved to a pointer
        tInstanceRef* Instances;
    };
    /* 0x44 */ union {
        int SplinesOffset; // resolved to a pointer
        tSplineSegmentRef* Splines;
    };
    /* 0x48 */ union {
        int LightsInsideOffset; // resolved to a pointer
        tLightRef* LightsInside;
    };
    /* 0x4C */ union {
        int LightsCrossingOffset; // resolved to a pointer
        tLightRef* LightsCrossing;
    };
    /* 0x50 */ union {
        int ParticleInstancesOffset; // resolved to a pointer
        tParticleInstanceRef* ParticleInstances;
    };
    /* 0x54 */ tPS2INode INodes[16];
};


struct tPS2ModelDMA;
struct tPS2ParticleModel;
struct tPS2Camera;

// A mesh context of the course data (unnamed): the offsets that follow are resolved against the file.
struct tPS2MeshContext {
    /* 0x00 */ int Length;
    /* 0x04 */ int MaterialIndex;
    /* 0x08 */ int Unknown08;
    /* 0x0C */ int VifOffset;
};

// An entry of an animation's channel table: an offset from the animation, resolved to a pointer.
struct tPS2Channel;
union tPS2ChannelRef {
    int Offset;
    tPS2Channel* Channel;
};

// An animation of the course data (unnamed): its channel offsets are resolved against the animation itself.
struct tPS2Animation {
    /* 0x00 */ char Unknown00[0x1C];
    /* 0x1C */ int NumChannels;
    /* 0x20 */ union {
        int ChannelsOffset; // resolved to a pointer
        tPS2ChannelRef* Channels;
    };
};

struct tPS2ParticleHierarchy;
struct tPS2ParticleMesh;
class cFogVolume;

// A particle model of the course data (unnamed). The models follow each other, each starting with its length.
struct tPS2ParticleModel {
    /* 0x00 */ int Length;
    /* 0x04 */ int NumHierarchies;
    /* 0x08 */ union {
        int HierarchyOffset; // resolved to a pointer
        tPS2ParticleHierarchy* Hierarchies;
    };
    /* 0x0C */ char Unknown0C[4];
    /* 0x10 */ float AnimTime;
    /* 0x14 */ cFogVolume* Volume; // made from it by the fog manager
};

// One hierarchy of a particle model (unnamed, 0x10 bytes): offsets from the hierarchy itself.
struct tPS2ParticleHierarchy {
    /* 0x00 */ int ParentId;
    /* 0x04 */ union {
        int MeshOffset; // resolved to a pointer
        tPS2ParticleMesh* Mesh;
    };
    /* 0x08 */ union {
        int AnimationOffset; // resolved to a pointer
        tPS2Animation* Animation;
    };
    /* 0x0C */ union {
        unsigned int MatrixOffset; // -1 for the identity matrix, else resolved to a pointer
        const t4Matrix* Matrix;
    };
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
    /* 0x54 */ union {
        int AnimationOffset; // resolved to a pointer
        tPS2Animation* Animation;
    };
};

// A channel of an animation (unnamed): its second word is an offset from the channel itself.
struct tPS2Channel {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Offset;
};

// A sphere of a particle mesh (SSX 3's record and member names).
struct tParticleVolumeRecord {
    /* 0x00 */ t3vect m_fvPos;
    /* 0x0C */ t3vect m_fvRGB;
    /* 0x18 */ float m_fRadius;
};

// A particle mesh of the course data (unnamed).
struct tPS2ParticleMesh {
    /* 0x00 */ int Length;
    /* 0x04 */ float BBoxMin[3];
    /* 0x10 */ float BBoxMax[3];
    /* 0x1C */ int Flags;
    /* 0x20 */ int NumVolumes;
    /* 0x24 */ union {
        int VolumeOffset; // resolved to a pointer
        tParticleVolumeRecord* Volumes;
    };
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

struct tPS2Hierarchy;

// A model of the course data (unnamed). The models follow each other, each starting with its length.
struct tPS2ModelDMA {
    /* 0x00 */ int Length;
    /* 0x04 */ int NumHierarchies;
    /* 0x08 */ union {
        int HierarchyOffset; // resolved to a pointer
        tPS2Hierarchy* Hierarchies;
        tPS2HierarchyDMA* HierarchiesDMA;
    };
    /* 0x0C */ union {
        int MaterialBlockOffset; // an index into the resolver's table, resolved to the entry
        void* MaterialBlock;
    };
    /* 0x10 */ int Flags;
    /* 0x14 */ float AnimTime;
    /* 0x18 */ float VertexScale[3];
    /* 0x24 */ int NumContexts;
    /* 0x28 */ char Unknown28[4];
    /* 0x2C */ int NumStrips;
    /* 0x30 */ int NumStripVerts;
};

struct tPS2Mesh;

// One hierarchy of a model as the generic resolver reads it (unnamed, 0x18 bytes): offsets from the hierarchy itself.
struct tPS2Hierarchy {
    /* 0x00 */ int ParentId;
    /* 0x04 */ union {
        int MeshLodHiOffset; // resolved to a pointer
        tPS2Mesh* MeshLodHi;
    };
    /* 0x08 */ union {
        int MeshLodMedOffset; // resolved to a pointer
        tPS2Mesh* MeshLodMed;
    };
    /* 0x0C */ union {
        int MeshLodLoOffset; // resolved to a pointer
        tPS2Mesh* MeshLodLo;
    };
    /* 0x10 */ union {
        int AnimationOffset; // resolved to a pointer
        tPS2Animation* Animation;
    };
    /* 0x14 */ union {
        unsigned int MatrixOffset; // -1 for the identity matrix, else resolved to a pointer
        const t4Matrix* Matrix;
    };
};

// A mesh of the course data as the generic resolver reads it (unnamed): its contexts are resolved against themselves.
struct tPS2Mesh {
    /* 0x00 */ int Length;
    /* 0x04 */ float BBoxMin[3];
    /* 0x10 */ float BBoxMax[3];
    /* 0x1C */ int Flags;
    /* 0x20 */ int NumContexts;
    /* 0x24 */ int NumFaces;
    /* 0x28 */ tPS2MeshContext** Contexts; // an offset until resolved; each entry is an offset from itself
};

// The head of the course data the models are resolved from (unnamed): its model count and the model list.
struct tPS2CourseData {
    /* 0x00 */ char Unknown00[0x2C];
    /* 0x2C */ int NumModels;
    /* 0x30 */ char Unknown30[0x3C];
    /* 0x6C */ tPS2ModelDMA* Models;
};

// Descriptive name: an offset from base as a pointer. The members of the course's file hold offsets until they are resolved.
template <class T>
inline T* addOffset(T* offset, const void* base)
{
    return reinterpret_cast<T*>(reinterpret_cast<int>(offset) + reinterpret_cast<int>(base));
}

class cCourseResolve_Common {
public:
    cCourseResolve_Common();
    virtual ~cCourseResolve_Common();
    virtual void InitCopy_(); // slot 1
    virtual void Init_(); // slot 2
    virtual void InitCopy2_(); // slot 3
    virtual int ResolveData_(tPS2TGroupData* data, tResolveFile* file); // slot 4
    virtual int ResolveGrouplessData_(tResolveFile* file); // slot 5
    virtual int ResolveTGroupHeader(tPS2TGroupData* data, tResolveFile* file); // slot 6
    virtual int ResolveTGroups(tPS2TGroupData* data); // slot 7
    virtual int ResolveTGroup(tPS2TGroup* group); // slot 8
    virtual int ResolveINode(int base, tPS2INode* node); // slot 9
    virtual int ResolveDataHeader(tResolveFile* file); // slot 10
    virtual int ResolveInstances(int count, tInstanceRecord* instances); // slot 11
    virtual int ResolveModelPointers(int count, int* pointers, int offset); // slot 12
    virtual int ResolveModels(int count, tPS2ModelDMA* models); // slot 13
    virtual int ResolveModel(tPS2ModelDMA* model); // slot 14
    virtual int ResolveModelHierarchies(int count, tPS2Hierarchy* hierarchies); // slot 15
    virtual int ResolveMesh(tPS2Mesh* mesh); // slot 16
    virtual int ResolveMeshContext(tPS2MeshContext* context); // slot 17
    virtual int ResolveMaterialBlocks(int count, int* blocks); // slot 18
    virtual int ResolveAnimation(tPS2Animation* animation); // slot 19
    virtual int ResolveChannel(tPS2Channel* channel); // slot 20
    virtual int ResolveParticleInstances(int count, tParticleInstanceRecord* instances); // slot 21
    virtual int ResolveParticleModelPointers(int count, int* pointers, int offset); // slot 22
    virtual int ResolveParticleModels(int count, tPS2ParticleModel* models); // slot 23
    virtual int ResolveParticleModel(tPS2ParticleModel* model); // slot 24
    virtual int ResolveParticleModelHierarchies(int count, tPS2ParticleHierarchy* hierarchies); // slot 25
    virtual int ResolveParticleMesh(tPS2ParticleMesh* mesh); // slot 26
    virtual int ResolveSplines(int count, tSplineRecord* splines, cSplineSegment* segments); // slot 27
    virtual int ResolveSplineSegments(int count, tSplineRecord* splines, cSplineSegment* segments); // slot 28
    virtual int ResolveCameraPointers(int count, int* pointers, int offset); // slot 29
    virtual int ResolveCameras(int count, tPS2Camera* cameras); // slot 30
    virtual int ResolveCamera(tPS2Camera* camera); // slot 31
    virtual int ResolveMaterials(int count, tMaterialRecord* materials); // slot 32
    virtual int ResolveMaterial(tMaterialRecord* material); // slot 33
    virtual int ResolveHashTable(tCourseHashTable* hash); // slot 34

    // Descriptive name: Returns the model with the index, 0 if there is none.
    void* getModel(int index);

    /* 0x00 */ cCourseRefMan RefMan; // the tables the data is resolved with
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
// Descriptive name: Resolves the DMA data of a model (prints "RESOLVING MODEL DMA").
int ResolveModelDMA(cCourseResolve_PS2* resolve, tPS2ModelDMA* model);
// Descriptive name: Resolves the DMA data of a model's mesh hierarchy (prints "RESOLVING MODEL DMA HEIRARCHIES").
int ResolveModelDMAHierarchies(cCourseResolve_PS2* resolve, int count, tPS2HierarchyDMA* hierarchies, int flags);
// Descriptive name: Resolves the DMA data of each mesh in a list (prints "RESOLVING MESH DMA").
int ResolveMeshDMA(cCourseResolve_PS2* resolve, tPS2MeshListDMA* list, int flags);
// Descriptive name: Resolves the DMA data of a mesh context (prints "RESOLVING PS2 MESH CONTEXT DMA").
int ResolveMeshContextDMA(cCourseResolve_PS2* resolve, tPS2MeshDMA* mesh, int flags);
// The debug output of the resolver: compiled out in retail, the call keeps its arguments in the frame.
void ResolveDebugPrint(const char* format, ...);
void func_00256100(const char* format, ...);

#endif /* MAIN_COURSERESOLVE_PS2_H */
