// Descriptive file name (the real one isn't known).
#ifndef RENDER_CHARMODEL_H
#define RENDER_CHARMODEL_H

#include "math/matrix.h"
#include "render/mdfblendedmatrix.h"
#include "_Unknown/tu_00203E98.h"

// A rider's model as the graphics manager draws it. The tMdf types are SSX 3's (its archive's layouts are a little
// different); the others and the members without an SSX 3 name are descriptive.

// Where one piece of a track's mesh data is.
struct tMdfKey {
    /* 0x0 */ unsigned int Packet;      // the piece's DMA packet
    /* 0x4 */ unsigned int MorphPacket; // its morph targets' data, one after the other
    /* 0x8 */ int MorphSize;            // the size of one morph target's
};

struct tMdfTrack {
    /* 0x0 */ tMdfKey* Keys;
    /* 0x4 */ int NumKeys;
};

struct tMdfMaterial {
    /* 0x00 */ int Flags; // 1 plain meshes, 0x100 meshes with morph targets, 0x8000 blended
    /* 0x04 */ int TextureId;
    /* 0x08 */ int EnvMap; // negative for the second environment texture
    /* 0x0C */ int NumTracks;
    /* 0x10 */ tMdfTrack* Tracks;
};

// The blended matrices one track uses.
struct tMpfMatrixBlock {
    /* 0x0 */ int Count;
    /* 0x4 */ int* Ids;
};

// Only what decompiled code uses is declared.
struct tMdfModelHeader {
    /* 0x00 */ char Unknown00[0x40];
    /* 0x40 */ short mNumMaterialGroups;
    /* 0x42 */ short mNumBones;
    /* 0x44 */ char Unknown44[4];
    /* 0x48 */ short mNumMorphTargs;
    /* 0x4A */ signed char mPartId;
    /* 0x4B */ char Unknown4B[5];
};

struct tCharModel;

// The start of a rider's model file (SSX 3's names and layout, from the PSP build).
struct tMdfArchive {
    /* 0x0 */ int mCookie;
    /* 0x4 */ short mNumModels;
    /* 0x6 */ short mHeaderOffset;
    /* 0x8 */ int mBodyOffset;
};

// A loaded model file (SSX 3's names; there the class also keeps the file at 0x0).
class cMdfArchive {
public:
    void linkArchive(const tMdfArchive* archive);
    void func_00208488(const char* name, tCharModel* model); // adds the part with this name to the model

    /* 0x0 */ const tMdfArchive* ArchiveHeader;
    /* 0x4 */ const tMdfModelHeader* ModelHeaders;
    /* 0x8 */ const char* Data;
};

// The morph target weights of a model part. Only what decompiled code uses is declared.
struct tCharModelMorph {
    /* 0x000 */ char Unknown000[0x210];
    /* 0x210 */ float Weights[30];
    /* 0x288 */ int Unknown288; // the morph targets are drawn while it isn't 0
};

struct tCharModelPart {
    /* 0x00 */ tCharModelMorph* Morph;
    /* 0x04 */ int Unknown04;
    /* 0x08 */ t4Matrix* BoneMatrices;
    /* 0x0C */ tMdfModelHeader* Header;
    /* 0x10 */ char Unknown10[0x1C];
    /* 0x2C */ tMdfBlendedMatrix* BlendedMatrices;
    /* 0x30 */ tMpfMatrixBlock* MatrixBlocks; // one for each track of each material
    /* 0x34 */ tMdfMaterial* Materials;
    /* 0x38 */ float Scale;
    /* 0x3C */ char Unknown3C[0xC];
};

// Size 0x5900: the code at 0x00207238 steps through cAIUnknown79C::Unknown3F18 with it. Only what decompiled code uses is
// declared.
struct tCharModel {
    tCharModel() : NumParts(0), Parts(0), Unknown4C(0), NumBlendedMatrices(0), Unknown4C60(1) {}
    ~tCharModel();
    void func_00206AC0(const tUnknown205080Header* header, const void* data);
    void func_00206C10();
    void func_00206D68(int numParts); // makes the parts, which are empty
    void func_00206E30(float scale);
    void func_00206EA0(cAIUnknown4838* textures);
    void func_00206F10(cAIUnknown4838* textures);
    // Descriptive name: the part with an ID, 0 if the model has none.
    cUnknown205018* getPart(int id)
    {
        int index = Unknown08[id];
        if (index < 0) {
            return 0;
        }
        return &Parts[index];
    }

    /* 0x00 */ int NumParts;
    /* 0x04 */ cUnknown205018* Parts;
    /* 0x08 */ int Unknown08[17]; // the parts' numbers by their ID, -1 for none
    /* 0x4C */ int Unknown4C;
    /* 0x50 */ int NumBlendedMatrices;
    /* 0x0054 */ tMdfBlendedMatrix BlendedMatrices[256];
    /* 0x0C60 */ t4Matrix Unknown0C60[256];
    /* 0x4C60 */ int Unknown4C60;
    /* 0x4C70 */ t4Matrix Unknown4C70[50];
    /* 0x58F0 */ int Unknown58F0;
    /* 0x58F4 */ cAIUnknown79CTimer* Unknown58F4; // the rider's two allocators: cAIUnknown79C's First and Second
    /* 0x58F8 */ cAIUnknown79CTimer* Unknown58F8;
};

#endif /* RENDER_CHARMODEL_H */
