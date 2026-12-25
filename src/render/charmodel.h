// Descriptive file name (the real one isn't known).
#ifndef RENDER_CHARMODEL_H
#define RENDER_CHARMODEL_H

#include "math/matrix.h"
#include "render/mdfblendedmatrix.h"
#include "animation/boardermodel.h"

// A rider's model as the graphics manager draws it. Names that don't start with tMdf, cMdf or m are descriptive.

struct tCharModel;

// The start of a rider's model file.
struct tMdfArchive {
    /* 0x0 */ int mCookie;
    /* 0x4 */ short mNumModels;
    /* 0x6 */ short mHeaderOffset;
    /* 0x8 */ int mBodyOffset;
};

// A loaded model file.
class cMdfArchive {
public:
    void linkArchive(const tMdfArchive* archive);
    // Descriptive name: Finds the model by name in the archive and adds it to a character model.
    void addModelPart(const char* name, tCharModel* model);

    /* 0x0 */ const tMdfArchive* ArchiveHeader;
    /* 0x4 */ const tMdfModelHeader* ModelHeaders;
    /* 0x8 */ const char* Data;
};

// Descriptive names: the bones of all of a rider's parts together, and the board's among them.
enum { kMaxBones = 50, kBoardMatrix = 19 };

// One of the versions of a rider's model, for a distance.
struct tCharModel {
    tCharModel() : NumParts(0), Parts(0), IsSetUp(0), NumBlendedMatrices(0), Unknown4C60(1) {}
    ~tCharModel();
    // Descriptive name: Adds a part to the character model.
    void addPart(const tMdfModelHeader* header, const void* data);
    // Descriptive name: Gives equal blended matrices of the parts one shared index.
    void mergeBlendedMatrices();
    // Descriptive name: Allocates the parts of the character model.
    void allocParts(int numParts);
    // Descriptive name: Sets the scale of every part.
    void setScale(float scale);
    // Descriptive name: Adds the texture names of every part to the texture list.
    void addTextureNames(cBoarderTextures* textures);
    // Descriptive name: Finds the texture ids of every part.
    void resolveTextures(cBoarderTextures* textures);
    // Descriptive name: the part with an ID, 0 if the model has none.
    cBoarderModelPart* getPart(int id)
    {
        int index = PartIndices[id];
        if (index < 0) {
            return 0;
        }
        return &Parts[index];
    }

    /* 0x00 */ int NumParts;
    /* 0x04 */ cBoarderModelPart* Parts;
    /* 0x08 */ int PartIndices[NUM_MODEL_PARTS]; // where each tModelPartId is in Parts, -1 for none
    /* 0x4C */ int IsSetUp; // whether the matrices below have been turned round
    /* 0x50 */ int NumBlendedMatrices;
    /* 0x0054 */ tMdfBlendedMatrix BlendedMatrices[256];
    /* 0x0C60 */ t4Matrix Unknown0C60[256]; // nothing uses it
    /* 0x4C60 */ int Unknown4C60; // 1 in a new one; nothing reads it
    /* 0x4C70 */ t4Matrix InverseStartMatrices[kMaxBones]; // see cBoarderModelPart
    /* 0x58F0 */ int Unknown58F0; // set to 0 by drawFullDetail; nothing reads it
    /* 0x58F4 */ cMdfMemBank* Bank; // the rider's two memory banks
    /* 0x58F8 */ cMdfMemBank* BoardBank;
};

// Descriptive name: the bones' matrices of the model being drawn.
extern t4Matrix gBoneMatrices[kMaxBones];

#endif /* RENDER_CHARMODEL_H */
