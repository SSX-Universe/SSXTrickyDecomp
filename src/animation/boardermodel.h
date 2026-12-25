#ifndef ANIMATION_BOARDERMODEL_H
#define ANIMATION_BOARDERMODEL_H

#include "ai/animbank.h"
#include "math/matrix.h"
#include "math/vector.h"
#include "render/mdfblendedmatrix.h"

class cBoarderModel;

struct SHAPE;
class cBoarderSkeleton;

// A block of memory handed out from the front in 128-byte pieces.
class cMdfMemBank {
public:
    cMdfMemBank();
    ~cMdfMemBank();
    // Descriptive name: Allocates the memory bank.
    void create(int size);
    // Descriptive name: Hands out the next bytes of the memory bank.
    char* alloc(int size);
    // Descriptive name: Makes the whole memory bank free again.
    void reset();

    /* 0x00 */ char* Block;
    /* 0x04 */ char* Current; // the next free piece, 128-byte aligned
    /* 0x08 */ int Used;
    /* 0x0C */ int Size;
};

enum { kMaxBoarderTextures = 60, kTextureNameLength = 4 }; // descriptive names

// Descriptive name: the four-letter names and the ids of a rider's textures.
class cBoarderTextures {
public:
    cBoarderTextures();
    ~cBoarderTextures();
    // Descriptive name: Clears the texture table.
    void reset();
    // Descriptive name: Enters the names of a rider's five textures and makes room for them.
    void createTextures();
    // Descriptive name: Loads a shape pack from the file and adds its textures.
    void loadTextureFile(const char* path);
    // Descriptive name: Adds the textures of a shape file.
    void loadTextures(void* shapes);
    // Descriptive name: Loads a shape pack from the file and replaces the data of its textures.
    void updateTextureFile(const char* path);
    // Descriptive name: Replaces the data of the textures whose names are in the shape pack.
    void updateTextures(void* shapes);
    // Descriptive name: Returns the index of a texture name, adding it if it's new.
    int addName(const char* name);
    // Descriptive name: Returns the texture id at an index.
    int getTextureId(int index);
    // Descriptive name: Returns the texture id for a name, or -1.
    int findTextureId(const char* name);

    /* 0x000 */ int NumTextures;
    /* 0x004 */ char Names[kMaxBoarderTextures][kTextureNameLength + 1];
    /* 0x130 */ int TextureIds[kMaxBoarderTextures]; // -1 when there is none
    /* 0x220 */ char Unknown220[8]; // from the size; nothing uses it
};

// Descriptive name: A DMA tag of a model's packet. It fills a quadword.
struct tDmaTag {
    /* 0x0 */ unsigned long Tag; // from the low bit: 16 bits how many quadwords follow, at bit 28 the eDmaTagId, 32 the address
    /* 0x8 */ unsigned long Unknown8; // nothing here reads it; in SSX 3 it holds two VIF codes
};
// Descriptive name: A run of vertices of a packet.
struct tVertexRun {
    /* 0x0 */ int NumVertices;
    /* 0x4 */ int NumToScale; // descriptive name: how many of them are scaled in packets for one matrix each
    /* 0x8 */ int NumToSkip; // descriptive name: how many are left as they are
    /* 0xC */ int UnknownC; // nothing reads it
};
// Descriptive name: The runs of vertices at the start of a packet's data.
struct tVertexRuns {
    /* 0x00 */ char Unknown00[0x20]; // nothing reads it
    /* 0x20 */ int NumRuns;
    /* 0x24 */ char Unknown24[0xC]; // nothing reads it
    /* 0x30 */ tVertexRun Runs[1]; // NumRuns of them
};
// Descriptive names: these scale the vertices of a packet, each for another kind, and return the tag behind it. No caller
// was found, except for scaleTrackVertices.
tDmaTag* scaleVerticesAfter4And6(tDmaTag* packet, float scale);
tDmaTag* scaleVerticesAfter8And6(tDmaTag* tag, float scale);
// Descriptive name: scales the vertices of a track's packet and steps over the tags behind them.
tDmaTag* scaleTrackVertices(tDmaTag* tag, float scale, int numTagsToSkip);
tDmaTag* scaleVerticesOfRuns(tDmaTag* packet, float scale);
tDmaTag* scaleOnlyVertices(tDmaTag* packet, float scale);
tDmaTag* scaleVerticesOfWholeRuns(tDmaTag* packet, float scale);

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

// Bits of tMdfMaterial::Flags (our names).
enum eMdfMaterialFlags {
    MDF_MATERIAL_PLAIN = 1,
    MDF_MATERIAL_MORPH = 0x100, // its meshes have morph targets
    MDF_MATERIAL_BLENDED = 0x8000, // set for "boot"
};

struct tMdfMaterial {
    // Descriptive name: Scales the vertices of every key of the material's morph tracks.
    void scaleTracks(int unused, int numTagsToSkip, float scale);

    /* 0x00 */ int Flags; // eMdfMaterialFlags
    /* 0x04 */ int TextureId; // an index of Names until resolveTextures changes it to a texture id
    /* 0x08 */ int EnvMap; // negative for the second environment texture
    /* 0x0C */ int NumTracks;
    /* 0x10 */ tMdfTrack* Tracks;
};

// The blended matrices one track uses.
struct tMpfMatrixBlock {
    /* 0x0 */ int Count;
    /* 0x4 */ int* Ids;
};

enum { NUM_MATERIAL_TEXTURES = 5 };

// Descriptive name: The texture names of a material.
struct tMaterialTextures {
    /* 0x00 */ char Names[NUM_MATERIAL_TEXTURES][kTextureNameLength]; // the texture first; the last two are environment textures
    /* 0x14 */ float EnvMapStrength; // descriptive name
    /* 0x18 */ char Unknown18[8]; // nothing reads it
};
// Descriptive name: a point of the model that moves with a joint.
struct tModelHotSpot {
    /* 0x0 */ t3Vector Position;
    /* 0xC */ int Joint;
};
// Descriptive name: a block of the model's data.
struct tModelDataBlock {
    /* 0x0 */ int Unknown0; // from the file; only getDataBlock hands it out, and nothing calls that
    /* 0x4 */ int Offset;
};
// The header of a model in its file. The offsets count from the start of its data.
struct tMdfModelHeader {
    /* 0x00 */ char Name[0x10];
    /* 0x10 */ int DataOffset; // in the archive's data
    /* 0x14 */ int DataSize;
    /* 0x18 */ int JointOffset;
    /* 0x1C */ int HotSpotOffset;
    /* 0x20 */ int MaterialOffset;
    /* 0x24 */ int Unknown24; // nothing reads it; in this place SSX 3 has the offset of the mesh data
    /* 0x28 */ int DataBlockOffset;
    /* 0x2C */ int MatrixBlockOffset;
    /* 0x30 */ int BlendedMatrixOffset;
    /* 0x34 */ char Unknown34[8]; // nothing reads it
    /* 0x3C */ short NumBlendedMatrices;
    /* 0x3E */ short NumMatrixBlocks;
    /* 0x40 */ short mNumMaterialGroups;
    /* 0x42 */ short mNumBones;
    /* 0x44 */ short NumNames;
    /* 0x46 */ short NumHotSpots;
    /* 0x48 */ short mNumMorphTargs;
    /* 0x4A */ signed char mPartId; // a tModelPartId
    /* 0x4B */ char Unknown4B[5]; // nothing reads it
};
// Descriptive names: the parts of a rider's model. Those behind the board hang on the body.
enum tModelPartId { kModelPart_Body = 0, kModelPart_Board = 1, NUM_MODEL_PARTS = 17 };

// Descriptive name: One part of a rider's model.
class cBoarderModelPart {
public:
    cBoarderModelPart(cMdfMemBank* bank, cMdfMemBank* boardBank)
        : Skeleton(0), Matrices(0), Header(0), IsScaled(0), Bank(bank), BoardBank(boardBank)
    {
    }
    ~cBoarderModelPart();
    // Descriptive name: Drops the model header and sets the scale to 1.
    void clear();
    // Descriptive name: Loads the model part from its header and data.
    void load(const tMdfModelHeader* header, const void* data);
    char* getDataBlock(int index, int* unknown0); // descriptive name; the address of a data block
    // Descriptive name: Scales the places of the joints and hot spots, only once.
    void setScale(float scale);
    // Descriptive name: Adds the names of the part's textures to the texture list.
    void addTextureNames(cBoarderTextures* textures);
    // Descriptive name: Replaces the materials' name indices with texture ids, and marks the boots.
    void resolveTextures(cBoarderTextures* textures);
    // Descriptive name: Poses the joints below a joint, whose matrix is given, down to the last.
    void poseChildren(int parent, t4Matrix* matrix);
    // Descriptive name: turns one of the part's hot spots by the matrix of its bone.
    t4Vector transformHotSpot(int index, t4Matrix* matrices);
    // Descriptive name: Poses the bones from the matrix, with the two legs bent so that the feet reach two points.
    void poseWithIK(t4Matrix* matrix, const t4Vector* foot1, const t4Vector* foot0);
    // Descriptive name: Bends a chain of two bones, given by its three joints, so that the last one reaches a target.
    void solveTwoBoneIK(int first, int middle, int last, const t4Vector* target, t4Matrix* matrices);
    // Descriptive name: Poses the joints from their parents in the parts that this part hangs on.
    void poseFromParts(cBoarderModelPart** parts);

    /* 0x00 */ cBoarderSkeleton* Skeleton; // the skeleton it is posed with
    /* 0x04 */ t4Matrix* Matrices;      // the joints' matrices
    /* 0x08 */ t4Matrix* InverseStartMatrices; // take a vertex from the model's start pose to its joint
    /* 0x0C */ tMdfModelHeader* Header;
    /* 0x10 */ char* Data;
    /* 0x14 */ tMaterialTextures* Names; // at the start of Data
    /* 0x18 */ tAnimJoint* Joints;
    /* 0x1C */ tModelHotSpot* HotSpots;
    /* 0x20 */ tModelDataBlock* DataBlocks;
    /* 0x24 */ char Unknown24[8]; // nothing uses it
    /* 0x2C */ tMdfBlendedMatrix* BlendedMatrices;
    /* 0x30 */ tMpfMatrixBlock* MatrixBlocks; // one for each track of each material
    /* 0x34 */ tMdfMaterial* Materials;
    /* 0x38 */ float Scale;
    /* 0x3C */ int IsScaled;
    /* 0x40 */ cMdfMemBank* Bank;
    /* 0x44 */ cMdfMemBank* BoardBank; // for the board, which can be changed alone
};

// Descriptive name: Drops the board parts of every model and empties their memory bank.
void resetBoards(cBoarderModel* model);

#endif /* ANIMATION_BOARDERMODEL_H */
