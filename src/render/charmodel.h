// Descriptive file name (the real one isn't known).
#ifndef RENDER_CHARMODEL_H
#define RENDER_CHARMODEL_H

#include "math/matrix.h"
#include "render/mdfblendedmatrix.h"
#include "_Unknown/tu_00203E98.h"

// A rider's model as the graphics manager draws it. The tMdf types are SSX 3's (its archive's layouts are a little
// different); the others and the members without an SSX 3 name are descriptive.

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
    // Descriptive name: Finds the model by name in the archive and adds it to a character model.
    void addModelPart(const char* name, tCharModel* model); // adds the part with this name to the model

    /* 0x0 */ const tMdfArchive* ArchiveHeader;
    /* 0x4 */ const tMdfModelHeader* ModelHeaders;
    /* 0x8 */ const char* Data;
};

// Size 0x5900: the code at 0x00207238 steps through cAIUnknown79C::Unknown3F18 with it. Only what decompiled code uses is
// declared.
struct tCharModel {
    tCharModel() : NumParts(0), Parts(0), Unknown4C(0), NumBlendedMatrices(0), Unknown4C60(1) {}
    ~tCharModel();
    // Descriptive name: Adds a part to the character model.
    void addPart(const tMdfModelHeader* header, const void* data);
    // Descriptive name: Gives equal blended matrices of the parts one shared index.
    void mergeBlendedMatrices();
    // Descriptive name: Allocates the parts of the character model.
    void allocParts(int numParts); // makes the parts, which are empty
    // Descriptive name: Sets the scale of every part.
    void setScale(float scale);
    // Descriptive name: Adds the texture names of every part to the texture list.
    void addTextureNames(cAIUnknown4838* textures);
    // Descriptive name: Finds the texture ids of every part.
    void resolveTextures(cAIUnknown4838* textures);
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

// Descriptive name: The bones' matrices of the model being drawn (50).
extern t4Matrix gBoneMatrices[50]; // the bones' matrices of the model that is drawn

#endif /* RENDER_CHARMODEL_H */
