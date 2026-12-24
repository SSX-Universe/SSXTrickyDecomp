#ifndef AI_AIREFMAN_H
#define AI_AIREFMAN_H

#include "bx/bxobjnode.h"
#include "math/matrix.h"

// The inline accessors of cCourseRefMan have out-of-line copies in main/courseresolve_common.
#pragma interface

// The tables of a loaded course. Every cross reference in the file is an index or an offset until
// cCourseResolve_Common has turned it into a pointer.

struct tInstanceRecord; // object/counternode.h
struct tLightRecord;    // render/lightman.h
struct tMaterialRecord; // object/materialrecord.h
struct tPatchRecord;    // intersect/patchrecord.h
struct tPS2Camera;      // from here on main/courseresolve_ps2.h
struct tPS2ModelDMA;
struct tPS2ParticleModel;

// Where a rider can start; nothing reads its members. Size 0xC.
struct tPlayerStartRecord {
    /* 0x0 */ char Unknown0[0xC];
};

// Descriptive name: an entry of the table at 0x50 of tPS2TGroupData, which nothing reads. It has the size of a tPS2TGroup
// without its inodes.
struct tPS2TGroupEntry {
    /* 0x00 */ char Unknown00[0x54];
};

// An entry of the texture group table: an offset from the data, resolved to a pointer; 0 for none.
struct tPS2TGroup;
union tPS2TGroupRef {
    int Offset;
    tPS2TGroup* Group;
};

// The head of the course's terrain: its bounds and the grid of groups it is divided into. Each group is divided into
// INodeWide by INodeWide inodes. The member names are the resolver's debug strings.
struct tPS2TGroupData {
    /* 0x00 */ char Unknown00[4];
    /* 0x04 */ float BBoxMin[3]; // riders 10000 below it are put back
    /* 0x10 */ float BBoxMax[3];
    /* 0x1C */ float BBoxCenter[3];
    /* 0x28 */ float TGroupSize;  // the length of a group's side
    /* 0x2C */ int TGroupWidth;   // the groups across
    /* 0x30 */ int TGroupHeigth;  // the groups down
    /* 0x34 */ int NumTGroups;
    /* 0x38 */ int NumUsed;
    /* 0x3C */ int NumEmpty;
    /* 0x40 */ float INodeSize;
    /* 0x44 */ int INodeWide;
    /* 0x48 */ int NumINodes;
    /* 0x4C */ tPS2TGroupRef* TGroups; // an offset until resolved
    /* 0x50 */ tPS2TGroupEntry* TGroupEntries; // the resolver's debug strings have it as "TGroup Offset"
};

// A particle model placed in the course (SSX 3's name).
struct tParticleInstanceRecord {
    /* 0x00 */ t4Matrix m_fmTransform;
    /* 0x40 */ union {
        int ParticleModelIndex; // resolved to a pointer
        tPS2ParticleModel* ParticleModel;
    };
    /* 0x44 */ t3Vector m_fvMin; // the bounds, in the world
    /* 0x50 */ t3Vector m_fvMax;
    /* 0x5C */ char Unknown5C[8];
    /* 0x64 */ int Unknown64;
    /* 0x68 */ char Unknown68[8];
};
class cSplineSegment;

// A spline of the course (SSX 3's name).
struct tSplineRecord {
    /* 0x00 */ t3Vector mBoxMin; // the box around the spline
    /* 0x0C */ t3Vector mBoxMax;
    /* 0x18 */ int m_iFlags; // bit 0: it can be hit
    /* 0x1C */ int mNumSegments;
    /* 0x20 */ union {
        int StartSegmentIndex; // resolved to a pointer
        cSplineSegment* mpStartSegment;
    };
    /* 0x24 */ int m_eSurfaceType;

    bool isHidden() const { return (m_iFlags & 1) == 0; } // Descriptive name
};

// One cubic segment of a spline (SSX 3's name, as the members with an m).
class cSplineSegment {
public:
    void getPos(float distance, t4vect* position, t4vect* direction) const; // the point at a distance
    int isVisible() const; // is its box in view?

    /* 0x00 */ t4Matrix mBasisMat; // the point at t is this * (t^3, t^2, t, 1)
    /* 0x40 */ t4vect mInv;        // a cubic from the distance / 100 to the curve's parameter
    /* 0x50 */ union {
        int PreviousIndex; // -1 for none; resolved to a pointer or 0
        cSplineSegment* mpPrevious;
    };
    /* 0x54 */ union {
        int NextIndex; // the same
        cSplineSegment* mpNext;
    };
    /* 0x58 */ union {
        int SplineIndex; // resolved to a pointer
        tSplineRecord* mpSpline;
    };
    /* 0x5C */ t3Vector mBoxMin; // the box around the segment
    /* 0x68 */ t3Vector mBoxMax;
    /* 0x74 */ float mLength;
    /* 0x78 */ float mDistance; // the distance along the spline where the segment starts
    /* 0x7C */ char Unknown7C[4];
};

// Descriptive name: An entry of a sorted table of hashes and values.
struct tCourseHashEntry {
    /* 0x00 */ unsigned int Key;
    /* 0x04 */ int Value;
};

// The course file's hash table: the names of its objects as hashes, sorted, with each object's address (its index until
// resolved). The names are the resolver's debug strings.
struct tCourseHashTable {
    /* 0x00 */ int Length;
    /* 0x04 */ int NumPatches;
    /* 0x08 */ union {
        int PatchOffset; // resolved to a pointer
        tCourseHashEntry* PatchHashes;
    };
    /* 0x0C */ int NumInstances;
    /* 0x10 */ union {
        int InstanceOffset; // resolved to a pointer
        tCourseHashEntry* InstanceHashes;
    };
    /* 0x14 */ int NumModels;
    /* 0x18 */ union {
        int ModelOffset; // resolved to a pointer
        tCourseHashEntry* ModelHashes;
    };
    /* 0x1C */ int NumLights;
    /* 0x20 */ union {
        int LightOffset; // resolved to a pointer
        tCourseHashEntry* LightHashes;
    };
    /* 0x24 */ int NumSplines;
    /* 0x28 */ union {
        int SplineOffset; // resolved to a pointer
        tCourseHashEntry* SplineHashes;
    };
    /* 0x2C */ int NumCameras;
    /* 0x30 */ union {
        int CameraOffset; // resolved to a pointer
        tCourseHashEntry* CameraHashes;
    };
};

// Descriptive name: what findObjectByHash found.
enum tCourseObjectKind {
    kCourseObject_None = -1,
    kCourseObject_Patch = 1,
    kCourseObject_Instance = 2,
    kCourseObject_Light = 4,
    kCourseObject_Spline = 5,
    kCourseObject_Camera = 6,
};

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
    /* 0x40 */ tPlayerStartRecord* PlayerStarts; // an offset until resolved
    /* 0x44 */ tPatchRecord* Patches; // the same
    /* 0x48 */ union {
        int InstanceOffset; // resolved to a pointer
        tInstanceRecord* Instances;
    };
    /* 0x4C */ union {
        int ParticleInstanceOffset; // resolved to a pointer
        tParticleInstanceRecord* ParticleInstances;
    };
    /* 0x50 */ union {
        int MaterialOffset; // resolved to a pointer
        tMaterialRecord* Materials;
    };
    /* 0x54 */ union {
        int MaterialBlocksOffset; // resolved to a pointer
        int* MaterialBlocks;
    };
    /* 0x58 */ tLightRecord* Lights; // an offset until resolved
    /* 0x5C */ union {
        int SplineOffset; // resolved to a pointer
        tSplineRecord* Splines;
    };
    /* 0x60 */ union {
        int SplineSegmentOffset; // resolved to a pointer
        cSplineSegment* SplineSegments;
    };
    /* 0x64 */ int* TextureFlips; // an offset until resolved
    /* 0x68 */ void** ModelPointers; // an offset until resolved, as the entries
    /* 0x6C */ union {
        int ModelsOffset; // resolved to a pointer
        tPS2ModelDMA* Models;
    };
    /* 0x70 */ void** ParticleModelPointers; // the same
    /* 0x74 */ union {
        int ParticleModelsOffset; // resolved to a pointer
        tPS2ParticleModel* ParticleModels;
    };
    /* 0x78 */ void** CameraPointers; // the same
    /* 0x7C */ union {
        int CamerasOffset; // resolved to a pointer
        tPS2Camera* Cameras;
    };
    /* 0x80 */ union {
        int HashOffset; // resolved to a pointer
        tCourseHashTable* Hash;
    };
    /* 0x84 */ int Unknown84; // added to the offsets of a mesh context
};

// Descriptive name: looks up the objects of a loaded course by their indices and hashes.
class cCourseRefMan {
public:
    // Descriptive name: Returns an entry of the table, 0 past the end.
    tPS2TGroupEntry* getEntry(int index);
    // Descriptive name: Returns the address of a patch group's pointer in the table, 0 past the end.
    tPS2TGroupRef* getGroupSlot(int index);
    // Descriptive name: Returns the player start with the index, 0 past the end.
    tPlayerStartRecord* getPlayerStart(int index);
    // Descriptive name: Returns the patch with the index, 0 past the end.
    tPatchRecord* getPatch(int index);
    // Descriptive name: Returns the instance with the index, 0 past the end.
    tInstanceRecord* getInstance(int index);
    // Descriptive name: Returns the particle instance with the index, 0 past the end.
    tParticleInstanceRecord* getParticleInstance(int index);
    // Descriptive name: Returns the light with the index, 0 past the end.
    tLightRecord* getLight(int index);
    // Descriptive name: Returns the first light.
    tLightRecord* getFirstLight();
    // Descriptive name: Returns the light after the first one, 0 if there are no lights.
    tLightRecord* getSecondLight();
    // Descriptive name: Returns the material with the index, 0 past the end.
    tMaterialRecord* getMaterial(int index);
    // Descriptive name: Returns the spline with the index, 0 past the end.
    tSplineRecord* getSpline(int index);
    // Descriptive name: Returns the spline segment with the index, 0 past the end.
    cSplineSegment* getSplineSegment(int index);
    // Descriptive name: Returns the camera with the index, 0 without a camera table.
    void* getCamera(int index);
    // Descriptive name: Returns the course file's hash table.
    tCourseHashTable* getHashTable();
    // Descriptive name: Returns the number of lights in the hash table.
    int getNumLightHashes();
    // Descriptive name: Returns the lights' hashes.
    tCourseHashEntry* getLightHashes();
    // Descriptive name: Returns the number of patches in the hash table.
    int getNumPatchHashes();
    // Descriptive name: Returns the patches' hashes.
    tCourseHashEntry* getPatchHashes();
    // Descriptive name: Returns the number of models in the hash table.
    int getNumModelHashes();
    // Descriptive name: Returns the models' hashes.
    tCourseHashEntry* getModelHashes();
    // Descriptive name: Returns the number of instances in the hash table.
    int getNumInstanceHashes();
    // Descriptive name: Returns the instances' hashes.
    tCourseHashEntry* getInstanceHashes();
    // Descriptive name: Returns the number of cameras in the hash table.
    int getNumCameraHashes();
    // Descriptive name: Returns the cameras' hashes.
    tCourseHashEntry* getCameraHashes();
    // Descriptive name: Returns the number of splines in the hash table.
    int getNumSplineHashes();
    // Descriptive name: Returns the splines' hashes.
    tCourseHashEntry* getSplineHashes();
    // Descriptive name: Fills the table of pointers to the material blocks, which differ in size.
    int indexMaterialBlocks();
    // Descriptive name: Fills the table of pointers to the texture flips, which differ in size.
    int indexTextureFlips();
    // Descriptive name: Finds a light by its hash.
    int findLightByHash(unsigned int key);
    // Descriptive name: Finds a patch by its hash.
    int findPatchByHash(unsigned int key);
    // Descriptive name: Finds a model by its hash.
    int findModelByHash(unsigned int key);
    // Descriptive name: Finds an instance by its hash.
    int findInstanceByHash(unsigned int key);
    // Descriptive name: Finds a camera by its hash.
    int findCameraByHash(unsigned int key);
    // Descriptive name: Finds a spline by its hash.
    int findSplineByHash(unsigned int key);
    // Descriptive name: Looks a hash up in the patches, instances, lights, splines and cameras, and returns the object
    // and its kind.
    int findObjectByHash(unsigned int key, int* type);

    // Descriptive name: Stores the course file's header.
    void setHeader(tResolveFile* header) { Header = header; }
    // Descriptive name: Stores the table of patch groups.
    void setTable(tPS2TGroupData* table) { Table = table; }
    // Descriptive name: Returns the texture flip with the index.
    void* getTextureFlip(int index) { return TextureFlips[index]; }
    // Descriptive name: Returns the table of pointers to the texture flips.
    void** getTextureFlips() { return TextureFlips; }
    // Descriptive name: Stores the table of pointers to the texture flips.
    void setTextureFlips(void** ptrs) { TextureFlips = ptrs; }
    // Descriptive name: Returns the material block with the index.
    void* getMaterialBlock(int index) { return MaterialBlocks[index]; }
    // Descriptive name: Returns the table of pointers to the material blocks.
    void** getMaterialBlocks() { return MaterialBlocks; }
    // Descriptive name: Stores the table of pointers to the material blocks.
    void setMaterialBlocks(void** ptrs) { MaterialBlocks = ptrs; }
    // Descriptive name: Returns the header's number of cameras.
    int getNumCameras() { return Header->NumCameras; }
    // Descriptive name: Returns where the header's cameras start.
    int getCameraData() { return Header->CamerasOffset; }
    // Descriptive name: Returns the header's number of spline segments.
    int getNumSplineSegments() { return Header->NumSplineSegments; }
    // Descriptive name: Returns the header's spline segments.
    cSplineSegment* getSplineSegments() { return Header->SplineSegments; }
    // Descriptive name: Returns the header's number of splines.
    int getNumSplines() { return Header->NumSplines; }
    // Descriptive name: Returns the header's splines.
    tSplineRecord* getSplines() { return Header->Splines; }
    // Descriptive name: Returns the header's number of material blocks.
    int getNumMaterialBlocks() { return Header->NumMaterialBlocks; }
    // Descriptive name: Returns where the header's texture flips start.
    int* getTextureFlipData() { return Header->TextureFlips; }
    // Descriptive name: Returns where the header's material blocks start.
    int* getMaterialBlockData() { return Header->MaterialBlocks; }
    // Descriptive name: Returns the header's number of materials.
    int getNumMaterials() { return Header->NumMaterials; }
    // Descriptive name: Returns the header's materials.
    tMaterialRecord* getMaterials() { return Header->Materials; }
    // Descriptive name: Returns the header's number of lights.
    int getNumLights() { return Header->NumLights; }
    int func_00255458() { return Header->NumLights; }
    // Descriptive name: Returns the header's lights.
    tLightRecord* getLights() { return Header->Lights; }
    // Descriptive name: Returns the header's number of particle instances.
    int getNumParticleInstances() { return Header->NumParticleInstances; }
    // Descriptive name: Returns the header's particle instances.
    tParticleInstanceRecord* getParticleInstances() { return Header->ParticleInstances; }
    // Descriptive name: Returns the header's number of particle models.
    int getNumParticleModels() { return Header->NumParticleModels; }
    // Descriptive name: Returns where the header's particle models start.
    int getParticleModelData() { return Header->ParticleModelsOffset; }
    // Descriptive name: Returns the header's number of instances.
    int getNumInstances() { return Header->NumInstances; }
    // Descriptive name: Returns the header's instances.
    tInstanceRecord* getInstances() { return Header->Instances; }
    // Descriptive name: Returns the header's number of models.
    int getNumModels() { return Header->NumModels; }
    // Descriptive name: Returns where the header's models start.
    int getModelData() { return Header->ModelsOffset; }
    // Descriptive name: Returns the header's number of patches.
    int getNumPatches() { return Header->NumPatches; }
    // Descriptive name: Returns the header's patches.
    tPatchRecord* getPatches() { return Header->Patches; }
    // Descriptive name: Returns the header's number of player starts.
    int getNumPlayerStarts() { return Header->NumPlayerStarts; }
    // Descriptive name: Returns the header's player starts.
    tPlayerStartRecord* getPlayerStarts() { return Header->PlayerStarts; }
    // Descriptive name: Returns the table's patch groups.
    tPS2TGroupRef* getGroups() { return Table->TGroups; }
    // Descriptive name: Returns the table's entries.
    tPS2TGroupEntry* getEntries() { return Table->TGroupEntries; }
    // Descriptive name: Returns the course file's header.
    tResolveFile* getHeader() { return Header; }
    // Descriptive name: Returns the table of patch groups.
    tPS2TGroupData* getTable() { return Table; }

    /* 0x00 */ tPS2TGroupData* Table;
    /* 0x04 */ tResolveFile* Header;
    /* 0x08 */ void** MaterialBlocks; // the address of each of the header's material blocks (indexMaterialBlocks)
    /* 0x0C */ void** TextureFlips; // the same for its texture flips (indexTextureFlips)
};

// Descriptive name: Finds a key in a sorted hash list by binary search and returns its index, -1 without one.
int findHash(int low, int high, unsigned int key, tCourseHashEntry* table);

#endif /* AI_AIREFMAN_H */
