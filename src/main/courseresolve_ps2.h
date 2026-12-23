#ifndef MAIN_COURSERESOLVE_PS2_H
#define MAIN_COURSERESOLVE_PS2_H

#include "common.h"
#include "ai/airefman.h"
#include "math/matrix.h"

// The course data resolver: it turns the offsets in a loaded course file into pointers. The hierarchy is the RTTI's
// (cCourseResolve_Common <- cCourseResolve_PS2 <- cCourseResolve); the member names are the upstream decomp's. Only
// what decompiled code uses is declared; the virtuals are in the order of the retail vtable (the slot is in the
// comment, the type-info entry not counted).

struct tInstanceRecord;
union tParticleInstanceRef;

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
    /* 0x38 */ union {
        int ModelsOffset; // resolved to a pointer
        tInstanceRecord** Models;
    };
    /* 0x3C */ int SplinesOffset;
    /* 0x40 */ int LightsInsideOffset;
    /* 0x44 */ int LightsCrossingOffset;
    /* 0x48 */ union {
        int ParticleModelsOffset; // resolved to a pointer
        tParticleInstanceRef* ParticleModels;
    };

    // Descriptive name: inlined in retail's func_00260458; written in place, that function drops from a match to 91.0%.
    bool isEmpty() const
    {
        return !NumPatchesInside && !NumModelsInside && !NumModelsAndGemsInside && !NumSplinesInside && !NumLightsInside &&
               !ParticleModelsOffset;
    }
};

// The entries of a texture group's lists: an index, resolved to a pointer.
union tPatchRef {
    int Index;
    tAIUnknownRef1C0* Pointer;
};
union tInstanceRef {
    int Index;
    cAIUnknownRefItem* Pointer;
};
union tParticleInstanceRef {
    int Index;
    tAIUnknownRef70* Pointer;
};
union tSplineSegmentRef {
    int Index;
    tAIUnknownRef80* Pointer;
};
union tLightRef {
    int Index;
    tAIUnknownRef5C* Pointer;
};
union tMaterialRef {
    int Index;
    tAIUnknownRef48* Pointer;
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
    /* 0x3C */ int SplinesOffset;
    /* 0x40 */ int LightsInsideOffset;
    /* 0x44 */ int LightsCrossingOffset;
    /* 0x48 */ int ParticleModelsOffset;

    // Descriptive name: inlined in retail's func_00260458; written in place, that function drops from a match to 91.0%.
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
    /* 0x32 */ short NodesWhollyInView; // a bit for each node, set by func_00260458 (descriptive name)
    /* 0x34 */ short NumElements;
    /* 0x36 */ short NodesInView; // the same, with the nodes partly in view (descriptive name)
    /* 0x38 */ union {
        int Unknown38; // the offset of INodes, resolved to a pointer
        tPS2INode* Unknown38INodes;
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

// An entry of the texture group table: an offset from the data, resolved to a pointer; 0 for none.
union tPS2TGroupRef {
    int Offset;
    tPS2TGroup* Group;
};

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
    /* 0x4C */ tPS2TGroupRef* TGroups; // an offset until resolved
    /* 0x50 */ int TGroupOffset;
};

struct tPS2Material;
struct tPS2ModelDMA;
struct tPS2ParticleModel;
struct tPS2Camera;

// The file the resolver works on (unnamed; the member names are the resolver's debug strings). The offsets are from
// the file's start and are resolved to pointers.
struct tResolveFile {
    /* 0x00 */ char Version[3];
    /* 0x03 */ char Format; // 0 generic, 1 PS2, 2 Xbox, 3 NGC; for texture groups, whether it is big endian
    /* 0x04 */ int NumPlayerStarts;
    /* 0x08 */ int NumPatches;
    /* 0x0C */ int NumInstances;
    /* 0x10 */ int NumParticleInstances;
    /* 0x14 */ int NumMaterials;
    /* 0x18 */ int NumMaterialBlocks;
    /* 0x1C */ int NumLights;
    /* 0x20 */ int NumSplines;
    /* 0x24 */ int NumSplineSegments;
    /* 0x28 */ int NumTextureFlips;
    /* 0x2C */ int NumModels;
    /* 0x30 */ int NumParticleModels;
    /* 0x34 */ int NumTextures;
    /* 0x38 */ int NumCameras;
    /* 0x3C */ int LightMapSize;
    /* 0x40 */ int PlayerStartOffset;
    /* 0x44 */ int PatchOffset;
    /* 0x48 */ union {
        int InstanceOffset; // resolved to a pointer
        cAIUnknownRefItem* Instances;
    };
    /* 0x4C */ union {
        int ParticleInstanceOffset; // resolved to a pointer
        tAIUnknownRef70* ParticleInstances;
    };
    /* 0x50 */ union {
        int MaterialOffset; // resolved to a pointer
        tPS2Material* Materials;
    };
    /* 0x54 */ union {
        int MaterialBlocksOffset; // resolved to a pointer
        int* MaterialBlocks;
    };
    /* 0x58 */ int LightsOffset;
    /* 0x5C */ union {
        int SplineOffset; // resolved to a pointer
        tAIUnknownRef28* Splines;
    };
    /* 0x60 */ union {
        int SplineSegmentOffset; // resolved to a pointer
        tAIUnknownRef80* SplineSegments;
    };
    /* 0x64 */ int TextureFlipOffset;
    /* 0x68 */ int* ModelPointers; // an offset until resolved
    /* 0x6C */ union {
        int ModelsOffset; // resolved to a pointer
        tPS2ModelDMA* Models;
    };
    /* 0x70 */ int* ParticleModelPointers; // an offset until resolved
    /* 0x74 */ union {
        int ParticleModelsOffset; // resolved to a pointer
        tPS2ParticleModel* ParticleModels;
    };
    /* 0x78 */ int* CameraPointers; // an offset until resolved
    /* 0x7C */ union {
        int CamerasOffset; // resolved to a pointer
        tPS2Camera* Cameras;
    };
    /* 0x80 */ union {
        int HashOffset; // resolved to a pointer
        tAIUnknownRefHashBlock* Hash;
    };
    /* 0x84 */ int Unknown84; // added to the offsets of a mesh context
};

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

// A material of the course data (unnamed, 0x48 bytes): its index is resolved to a pointer.
struct tPS2Material {
    /* 0x00 */ char Unknown00[0x44];
    /* 0x44 */ union {
        int Unknown44; // resolved to a pointer
        void* Unknown44Pointer;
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
    virtual int ResolveTGroup(tPS2TGroup* group); // slot 8
    virtual int ResolveINode(int base, tPS2INode* node); // slot 9
    virtual int ResolveDataHeader(tResolveFile* file); // slot 10
    virtual int ResolveInstances(int count, cAIUnknownRefItem* instances); // slot 11
    virtual int ResolveModelPointers(int count, int* pointers, int offset); // slot 12
    virtual int ResolveModels(int count, tPS2ModelDMA* models); // slot 13
    virtual int ResolveModel(tPS2ModelDMA* model); // slot 14
    virtual int ResolveModelHierarchies(int count, tPS2Hierarchy* hierarchies); // slot 15
    virtual int ResolveMesh(tPS2Mesh* mesh); // slot 16
    virtual int ResolveMeshContext(tPS2MeshContext* context); // slot 17
    virtual int ResolveMaterialBlocks(int count, int* blocks); // slot 18
    virtual int ResolveAnimation(tPS2Animation* animation); // slot 19
    virtual int ResolveChannel(tPS2Channel* channel); // slot 20
    virtual int ResolveParticleInstances(int count, tAIUnknownRef70* instances); // slot 21
    virtual int ResolveParticleModelPointers(int count, int* pointers, int offset); // slot 22
    virtual int ResolveParticleModels(int count, tPS2ParticleModel* models); // slot 23
    virtual int ResolveParticleModel(tPS2ParticleModel* model); // slot 24
    virtual int ResolveParticleModelHierarchies(int count, tPS2ParticleHierarchy* hierarchies); // slot 25
    virtual int ResolveParticleMesh(tPS2ParticleMesh* mesh); // slot 26
    virtual int ResolveSplines(int count, tAIUnknownRef28* splines, tAIUnknownRef80* segments); // slot 27
    virtual int ResolveSplineSegments(int count, tAIUnknownRef28* splines, tAIUnknownRef80* segments); // slot 28
    virtual int ResolveCameraPointers(int count, int* pointers, int offset); // slot 29
    virtual int ResolveCameras(int count, tPS2Camera* cameras); // slot 30
    virtual int ResolveCamera(tPS2Camera* camera); // slot 31
    virtual int ResolveMaterials(int count, tPS2Material* materials); // slot 32
    virtual int ResolveMaterial(tPS2Material* material); // slot 33
    virtual int ResolveHashTable(tAIUnknownRefHashBlock* hash); // slot 34

    void* func_002522E0(int index);

    /* 0x00 */ cAIUnknownRefMan RefMan; // the tables the data is resolved with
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
