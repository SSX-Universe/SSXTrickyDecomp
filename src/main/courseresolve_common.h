// Descriptive file name (the real one isn't known).
#ifndef MAIN_COURSERESOLVE_COMMON_H
#define MAIN_COURSERESOLVE_COMMON_H

#include "ai/airefman.h"

// The inline functions have out-of-line copies in main/courseresolve_common (#pragma implementation in the .cpp).
#pragma interface

struct tPS2TGroup;
struct tPS2TGroupData;
struct tResolveFile;
struct tPS2INode;
struct tPS2ModelDMA;
struct tPS2Hierarchy;
struct tPS2Mesh;
struct tPS2MeshContext;
struct tPS2Animation;
struct tPS2Channel;
struct tPS2ParticleModel;
struct tPS2ParticleHierarchy;
struct tPS2ParticleMesh;
struct tPS2Camera;
struct tPS2Material;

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

    // Descriptive name: Returns the model with the index, 0 if there is none.
    void* getModel(int index);

    // The tables. Retail has the copies of these in the reverse order.
    // Descriptive name: Returns the table of patch groups.
    cPatchGroupTable* getTable() { return RefMan.Table; }
    // Descriptive name: Returns the course file's header.
    cAIUnknownRefHeader* getHeader() { return RefMan.Header; }
    // Descriptive name: Returns the table's entries.
    tAIUnknownRefEntry* getEntries() { return RefMan.Table->Entries; }
    // Descriptive name: Returns the table's patch groups.
    void** getGroups() { return RefMan.Table->Objects; }
    // Descriptive name: Returns the header's player starts.
    tAIUnknownRef0C* getPlayerStarts() { return RefMan.Header->Unknown40; }
    // Descriptive name: Returns the header's number of player starts.
    int getNumPlayerStarts() { return RefMan.Header->Unknown04; }
    // Descriptive name: Returns the header's patches.
    tAIUnknownRef1C0* getPatches() { return RefMan.Header->Unknown44; }
    // Descriptive name: Returns the header's number of patches.
    int getNumPatches() { return RefMan.Header->Unknown08; }
    // Descriptive name: Returns where the header's models start.
    int getModelData() { return RefMan.Header->Unknown6C; }
    // Descriptive name: Returns the header's number of models.
    int getNumModels() { return RefMan.Header->Unknown2C; }
    // Descriptive name: Returns the header's instances.
    cAIUnknownRefItem* getInstances() { return RefMan.Header->Items; }
    // Descriptive name: Returns the header's number of instances.
    int getNumInstances() { return RefMan.Header->Count; }
    // Descriptive name: Returns where the header's particle models start.
    int getParticleModelData() { return RefMan.Header->Unknown74; }
    // Descriptive name: Returns the header's number of particle models.
    int getNumParticleModels() { return RefMan.Header->NumFogVolumes; }
    // Descriptive name: Returns the header's particle instances.
    tAIUnknownRef70* getParticleInstances() { return RefMan.Header->Unknown4C; }
    // Descriptive name: Returns the header's number of particle instances.
    int getNumParticleInstances() { return RefMan.Header->Unknown10; }
    // Descriptive name: Returns the header's lights.
    tAIUnknownRef5C* getLights() { return RefMan.Header->Unknown58; }
    int func_00255458() { return RefMan.Header->Unknown1C; }
    int func_00255448() { return RefMan.Header->Unknown1C; }
    // Descriptive name: Returns the header's materials.
    tAIUnknownRef48* getMaterials() { return RefMan.Header->Unknown50; }
    // Descriptive name: Returns the header's number of materials.
    int getNumMaterials() { return RefMan.Header->Unknown14; }
    // Descriptive name: Returns where the header's material blocks start.
    int* getMaterialBlockData() { return RefMan.Header->Unknown54; }
    // Descriptive name: Returns where the header's texture flips start.
    int* getTextureFlipData() { return RefMan.Header->Unknown64; }
    // Descriptive name: Returns the header's number of material blocks.
    int getNumMaterialBlocks() { return RefMan.Header->Unknown18; }
    // Descriptive name: Returns the header's splines.
    tAIUnknownRef28* getSplines() { return RefMan.Header->Unknown5C; }
    // Descriptive name: Returns the header's number of splines.
    int getNumSplines() { return RefMan.Header->Unknown20; }
    // Descriptive name: Returns the header's spline segments.
    tAIUnknownRef80* getSplineSegments() { return RefMan.Header->Unknown60; }
    // Descriptive name: Returns the header's number of spline segments.
    int getNumSplineSegments() { return RefMan.Header->Unknown24; }
    // Descriptive name: Returns where the header's cameras start.
    int getCameraData() { return RefMan.Header->Unknown7C; }
    // Descriptive name: Returns the header's number of cameras.
    int getNumCameras() { return RefMan.Header->Unknown38; }
    // Descriptive name: Stores the table of pointers to the material blocks.
    void setMaterialBlocks(void** ptrs) { RefMan.Unknown08 = ptrs; }
    // Descriptive name: Returns the table of pointers to the material blocks.
    void** getMaterialBlocks() { return RefMan.Unknown08; }
    // Descriptive name: Returns the material block with the index.
    void* getMaterialBlock(int index) { return RefMan.Unknown08[index]; }
    // Descriptive name: Stores the table of pointers to the texture flips.
    void setTextureFlips(void** ptrs) { RefMan.Unknown0C = ptrs; }
    // Descriptive name: Returns the table of pointers to the texture flips.
    void** getTextureFlips() { return RefMan.Unknown0C; }
    // Descriptive name: Returns the texture flip with the index.
    void* getTextureFlip(int index) { return RefMan.Unknown0C[index]; }
    // Descriptive name: Stores the table of patch groups.
    void setTable(cPatchGroupTable* table) { RefMan.Table = table; }
    // Descriptive name: Stores the course file's header.
    void setHeader(cAIUnknownRefHeader* header) { RefMan.Header = header; }

    /* 0x00 */ cAIUnknownRefMan RefMan; // the tables the data is resolved with
    // vtable pointer at 0x10
};

#endif /* MAIN_COURSERESOLVE_COMMON_H */
