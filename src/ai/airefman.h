#ifndef AI_AIREFMAN_H
#define AI_AIREFMAN_H

#include "math/matrix.h"
#include "bx/bxobjnode.h"
#include "math/matrix.h"

// The inline accessors of cAIUnknownRefMan have out-of-line copies in main/courseresolve_common.
#pragma interface

// An entry of the table at 0x50 of cPatchGroupTable (unnamed, 0x54 bytes).
struct tAIUnknownRefEntry {
    /* 0x00 */ char Unknown00[0x54];
};

// The game's table of reference-counted objects: its first member leads to a
// block whose pointer at 0x4C is the array objects are looked up in by id.
// Descriptive name: The course's grid of patch groups: its origin, its cell size and the pointers to the groups.
class cPatchGroupTable {
public:
    /* 0x00 */ char Unknown00[4];
    /* 0x04 */ float Unknown04; // the origin of a grid of cells the riders are placed in (rider function 0x11D438)
    /* 0x08 */ float Unknown08;
    /* 0x0C */ float Unknown0C; // the lowest place of the course: riders 10000 below it are put back
    /* 0x10 */ char Unknown10[0x18];
    /* 0x28 */ float Unknown28; // the size of a cell
    /* 0x2C */ int Unknown2C; // the cells across
    /* 0x30 */ int Unknown30; // the cells down
    /* 0x34 */ int Count;
    /* 0x38 */ char Unknown38[0xC];
    /* 0x44 */ int INodeWide; // this name and the next are the course resolver's debug strings
    /* 0x48 */ int NumINodes;
    /* 0x4C */ void** Objects;
    /* 0x50 */ tAIUnknownRefEntry* Entries;
};
// An entry of the table the header at 0x4 points to: 0x100 bytes (unnamed).
class cAIUnknownRefItem {
public:
    /* 0x00 */ char Unknown00[0xC0];
    /* 0xC0 */ union {
        int ModelIndex; // resolved to a pointer
        void* Model;
    };
    /* 0xC4 */ union {
        int UnknownC4; // the index of another item or -1, resolved to a pointer or 0
        cAIUnknownRefItem* UnknownC4Item;
    };
    /* 0xC8 */ union {
        int UnknownC8; // the same
        cAIUnknownRefItem* UnknownC8Item;
    };
    /* 0xCC */ char UnknownCC[0x18];
    /* 0xE4 */ cBxObjNode* UnknownE4;
    /* 0xE8 */ int UnknownE8;
    /* 0xEC */ char UnknownEC[4];
    /* 0xF0 */ union {
        int MaterialBlockIndex; // resolved to a pointer
        void* MaterialBlock;
    };
    /* 0xF4 */ int UnknownF4;
    /* 0xF8 */ char UnknownF8[8];
};

// The tables of a header (unnamed): patches, particle instances, materials, lights, splines and spline segments, by
// the course resolver's debug strings.
struct tAIUnknownRef0C { char Unknown00[0xC]; };
struct tAIUnknownRef1C0 {
    /* 0x000 */ char Unknown000[0x1AC];
    /* 0x1AC */ int Unknown1AC; // the kind of each entry of Unknown1B0, three bits each
    /* 0x1B0 */ short Unknown1B0[4]; // texture indices, -1 for none
    /* 0x1B8 */ char Unknown1B8[8];
};
// A counted list of texture indices.
// Descriptive name: A counted list of texture indices.
struct tTextureList {
    /* 0x0 */ int Count;
    /* 0x4 */ int Textures[1];
};
struct tPS2ParticleModel;
struct tAIUnknownRef70 { // SSX 3's tParticleInstanceRecord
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
struct tAIUnknownRef5C {
    /* 0x00 */ int Unknown00; // the kind of light: 0 directional, 1 a spotlight, 2 a point light, 3 ambient
    /* 0x04 */ int Unknown04; // flags; 0x100: it tints the other lights, 0x200: it isn't tinted
    /* 0x08 */ char Unknown08[8];
    /* 0x10 */ t3Vector Unknown10; // the colour
    /* 0x1C */ t3Vector Unknown1C; // the direction
    /* 0x28 */ t3Vector Unknown28; // the position
    /* 0x34 */ char Unknown34[0x18];
    /* 0x4C */ float Unknown4C; // the cosine of a spotlight's angle
    /* 0x50 */ int Unknown50; // how it falls off with the distance: 1 linear, 2 with its square, 3 with its cube
    /* 0x54 */ float Unknown54; // the power of the cosine a spotlight falls off with
    /* 0x58 */ char Unknown58[4];
};
struct tAIUnknownRef48 {
    /* 0x00 */ short Unknown00[4]; // texture indices, -1 for none
    /* 0x08 */ char Unknown08[0x3C];
    /* 0x44 */ union {
        int Unknown44; // an offset, resolved to a pointer or 0
        tTextureList* Unknown44Textures;
    };
};
struct tAIUnknownRef80;
// A spline of the course (unnamed).
struct tAIUnknownRef28 {
    /* 0x00 */ t3Vector BoundMin; // descriptive names; the box around the spline
    /* 0x0C */ t3Vector BoundMax;
    /* 0x18 */ int Unknown18; // flags; bit 0: it can be hit
    /* 0x1C */ int NumSegments;
    /* 0x20 */ union {
        int SegmentIndex; // resolved to a pointer
        tAIUnknownRef80* Segment;
    };
    /* 0x24 */ int Unknown24; // the surface type

    bool isHidden() const { return (Unknown18 & 1) == 0; } // Descriptive name
};
// One segment of a spline (unnamed).
struct tAIUnknownRef80 {
    void getPos(float distance, t4vect* position, t4vect* direction) const; // the point at a distance
    int isVisible() const; // is its box in view?

    /* 0x00 */ t4Matrix Curve; // descriptive name: the point at t is this * (t^3, t^2, t, 1)
    /* 0x40 */ t4vect Unknown40; // a cubic from the distance / 100 to the curve's parameter
    /* 0x50 */ union {
        int Unknown50; // the index of another segment or -1, resolved to a pointer or 0
        tAIUnknownRef80* Unknown50Segment;
    };
    /* 0x54 */ union {
        int Unknown54; // the same
        tAIUnknownRef80* Unknown54Segment;
    };
    /* 0x58 */ union {
        int SplineIndex; // resolved to a pointer
        tAIUnknownRef28* Spline;
    };
    /* 0x5C */ t3Vector BoundMin; // descriptive names, from here on; the box around the segment
    /* 0x68 */ t3Vector BoundMax;
    /* 0x74 */ float Length;
    /* 0x78 */ float Start; // the distance along the spline where the segment starts
    /* 0x7C */ char Unknown7C[4];
};

// A sorted table of hash and value pairs.
// Descriptive name: An entry of a sorted table of hashes and values.
struct tCourseHashEntry {
    /* 0x00 */ unsigned int Key;
    /* 0x04 */ int Value;
};

// The block at 0x80 of the header: the counts and sorted hash tables of its lookups (unnamed).
struct tAIUnknownRefHashBlock {
    /* 0x00 */ int Length;
    /* 0x04 */ int Count04;
    /* 0x08 */ union {
        int Offset08; // resolved to a pointer
        tCourseHashEntry* Hashes08;
    };
    /* 0x0C */ int Count0C;
    /* 0x10 */ union {
        int Offset10; // resolved to a pointer
        tCourseHashEntry* Hashes10;
    };
    /* 0x14 */ int Count14;
    /* 0x18 */ union {
        int Offset18; // resolved to a pointer
        tCourseHashEntry* Hashes18;
    };
    /* 0x1C */ int Count1C;
    /* 0x20 */ union {
        int Offset20; // resolved to a pointer
        tCourseHashEntry* Hashes20;
    };
    /* 0x24 */ int Count24;
    /* 0x28 */ union {
        int Offset28; // resolved to a pointer
        tCourseHashEntry* Hashes28;
    };
    /* 0x2C */ int Count2C;
    /* 0x30 */ union {
        int Offset30; // resolved to a pointer
        tCourseHashEntry* Hashes30;
    };
};

class cAIUnknownRefHeader {
public:
    /* 0x00 */ char Unknown00[4];
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int Unknown08;
    /* 0x0C */ int Count;
    /* 0x10 */ int Unknown10;
    /* 0x14 */ int Unknown14;
    /* 0x18 */ int Unknown18;
    /* 0x1C */ int Unknown1C;
    /* 0x20 */ int Unknown20;
    /* 0x24 */ int Unknown24;
    /* 0x28 */ int Unknown28;
    /* 0x2C */ int Unknown2C;
    /* 0x30 */ int NumFogVolumes;
    /* 0x34 */ char Unknown34[4];
    /* 0x38 */ int Unknown38;
    /* 0x3C */ char Unknown3C[4];
    /* 0x40 */ tAIUnknownRef0C* Unknown40;
    /* 0x44 */ tAIUnknownRef1C0* Unknown44;
    /* 0x48 */ cAIUnknownRefItem* Items;
    /* 0x4C */ tAIUnknownRef70* Unknown4C;
    /* 0x50 */ tAIUnknownRef48* Unknown50;
    /* 0x54 */ int* Unknown54;
    /* 0x58 */ tAIUnknownRef5C* Unknown58;
    /* 0x5C */ tAIUnknownRef28* Unknown5C;
    /* 0x60 */ tAIUnknownRef80* Unknown60;
    /* 0x64 */ int* Unknown64;
    /* 0x68 */ void** Unknown68;
    /* 0x6C */ int Unknown6C;
    /* 0x70 */ void** Unknown70;
    /* 0x74 */ int Unknown74;
    /* 0x78 */ void** Unknown78;
    /* 0x7C */ int Unknown7C;
    /* 0x80 */ tAIUnknownRefHashBlock* HashBlock;
};

class cAIUnknownRefMan {
public:
    // Descriptive name: Returns an entry of the table, 0 past the end.
    tAIUnknownRefEntry* getEntry(int index);
    // Descriptive name: Returns the address of a patch group's pointer in the table, 0 past the end.
    void** getGroupSlot(int index);
    // Descriptive name: Returns the player start with the index, 0 past the end.
    tAIUnknownRef0C* getPlayerStart(int index);
    // Descriptive name: Returns the patch with the index, 0 past the end.
    tAIUnknownRef1C0* getPatch(int index);
    // Descriptive name: Returns the instance with the index, 0 past the end.
    cAIUnknownRefItem* getInstance(int index);
    // Descriptive name: Returns the particle instance with the index, 0 past the end.
    tAIUnknownRef70* getParticleInstance(int index);
    // Descriptive name: Returns the light with the index, 0 past the end.
    tAIUnknownRef5C* getLight(int index);
    // Descriptive name: Returns the first light.
    tAIUnknownRef5C* getFirstLight();
    // Descriptive name: Returns the light after the first one, 0 if there are no lights.
    tAIUnknownRef5C* getSecondLight();
    // Descriptive name: Returns the material with the index, 0 past the end.
    tAIUnknownRef48* getMaterial(int index);
    // Descriptive name: Returns the spline with the index, 0 past the end.
    tAIUnknownRef28* getSpline(int index);
    // Descriptive name: Returns the spline segment with the index, 0 past the end.
    tAIUnknownRef80* getSplineSegment(int index);
    // Descriptive name: Returns the camera with the index, 0 without a camera table.
    void* getCamera(int index);
    // Descriptive name: Returns the course file's hash table.
    tAIUnknownRefHashBlock* getHashTable();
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
    void setHeader(cAIUnknownRefHeader* header) { Header = header; }
    // Descriptive name: Stores the table of patch groups.
    void setTable(cPatchGroupTable* table) { Table = table; }
    // Descriptive name: Returns the texture flip with the index.
    void* getTextureFlip(int index) { return Unknown0C[index]; }
    // Descriptive name: Returns the table of pointers to the texture flips.
    void** getTextureFlips() { return Unknown0C; }
    // Descriptive name: Stores the table of pointers to the texture flips.
    void setTextureFlips(void** ptrs) { Unknown0C = ptrs; }
    // Descriptive name: Returns the material block with the index.
    void* getMaterialBlock(int index) { return Unknown08[index]; }
    // Descriptive name: Returns the table of pointers to the material blocks.
    void** getMaterialBlocks() { return Unknown08; }
    // Descriptive name: Stores the table of pointers to the material blocks.
    void setMaterialBlocks(void** ptrs) { Unknown08 = ptrs; }
    // Descriptive name: Returns the header's number of cameras.
    int getNumCameras() { return Header->Unknown38; }
    // Descriptive name: Returns where the header's cameras start.
    int getCameraData() { return Header->Unknown7C; }
    // Descriptive name: Returns the header's number of spline segments.
    int getNumSplineSegments() { return Header->Unknown24; }
    // Descriptive name: Returns the header's spline segments.
    tAIUnknownRef80* getSplineSegments() { return Header->Unknown60; }
    // Descriptive name: Returns the header's number of splines.
    int getNumSplines() { return Header->Unknown20; }
    // Descriptive name: Returns the header's splines.
    tAIUnknownRef28* getSplines() { return Header->Unknown5C; }
    // Descriptive name: Returns the header's number of material blocks.
    int getNumMaterialBlocks() { return Header->Unknown18; }
    // Descriptive name: Returns where the header's texture flips start.
    int* getTextureFlipData() { return Header->Unknown64; }
    // Descriptive name: Returns where the header's material blocks start.
    int* getMaterialBlockData() { return Header->Unknown54; }
    // Descriptive name: Returns the header's number of materials.
    int getNumMaterials() { return Header->Unknown14; }
    // Descriptive name: Returns the header's materials.
    tAIUnknownRef48* getMaterials() { return Header->Unknown50; }
    int func_00255448() { return Header->Unknown1C; }
    int func_00255458() { return Header->Unknown1C; }
    // Descriptive name: Returns the header's lights.
    tAIUnknownRef5C* getLights() { return Header->Unknown58; }
    // Descriptive name: Returns the header's number of particle instances.
    int getNumParticleInstances() { return Header->Unknown10; }
    // Descriptive name: Returns the header's particle instances.
    tAIUnknownRef70* getParticleInstances() { return Header->Unknown4C; }
    // Descriptive name: Returns the header's number of particle models.
    int getNumParticleModels() { return Header->NumFogVolumes; }
    // Descriptive name: Returns where the header's particle models start.
    int getParticleModelData() { return Header->Unknown74; }
    // Descriptive name: Returns the header's number of instances.
    int getNumInstances() { return Header->Count; }
    // Descriptive name: Returns the header's instances.
    cAIUnknownRefItem* getInstances() { return Header->Items; }
    // Descriptive name: Returns the header's number of models.
    int getNumModels() { return Header->Unknown2C; }
    // Descriptive name: Returns where the header's models start.
    int getModelData() { return Header->Unknown6C; }
    // Descriptive name: Returns the header's number of patches.
    int getNumPatches() { return Header->Unknown08; }
    // Descriptive name: Returns the header's patches.
    tAIUnknownRef1C0* getPatches() { return Header->Unknown44; }
    // Descriptive name: Returns the header's number of player starts.
    int getNumPlayerStarts() { return Header->Unknown04; }
    // Descriptive name: Returns the header's player starts.
    tAIUnknownRef0C* getPlayerStarts() { return Header->Unknown40; }
    // Descriptive name: Returns the table's patch groups.
    void** getGroups() { return Table->Objects; }
    // Descriptive name: Returns the table's entries.
    tAIUnknownRefEntry* getEntries() { return Table->Entries; }
    // Descriptive name: Returns the course file's header.
    cAIUnknownRefHeader* getHeader() { return Header; }
    // Descriptive name: Returns the table of patch groups.
    cPatchGroupTable* getTable() { return Table; }

    /* 0x00 */ cPatchGroupTable* Table;
    /* 0x04 */ cAIUnknownRefHeader* Header;
    /* 0x08 */ void** Unknown08; // filled by indexMaterialBlocks from the entries of the header at 0x54
    /* 0x0C */ void** Unknown0C; // filled by indexTextureFlips from the entries of the header at 0x64
};

// Binary search of a sorted hash table for a key: its index, or -1 (unnamed).
// Descriptive name: Finds a key in a sorted hash list by binary search and returns its index, -1 without one.
int findHash(int low, int high, unsigned int key, tCourseHashEntry* table);

#endif /* AI_AIREFMAN_H */
