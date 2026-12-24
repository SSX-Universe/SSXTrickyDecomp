#ifndef ANIMATION_BOARDERMODEL_H
#define ANIMATION_BOARDERMODEL_H

#include "ai/animbank.h"
#include "math/matrix.h"
#include "math/vector.h"
#include "render/mdfblendedmatrix.h"

class cBoarderModel;

struct SHAPE;
class cBoarderSkeleton;

// A block of memory handed out from the front in 128-byte pieces ("MdfMemBank" is the name of its
// allocation). The rider keeps a pair of them at 0x79C.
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

// What a rider keeps at 0x4838 (0x228 bytes up to the matrix at 0x4A60): the four-letter names of its
// textures and the ids the graphics manager gave them.
// Descriptive name: The names and ids of a rider's textures.
class cBoarderTextures {
public:
    cBoarderTextures();
    ~cBoarderTextures();
    // Descriptive name: Clears the texture table.
    void reset();
    // Descriptive name: Creates the textures of the table.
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
    /* 0x004 */ char Names[60][5];
    /* 0x130 */ int TextureIds[60]; // -1 when there is none
    /* 0x220 */ char Unknown220[8];
};

// A DMA tag of a model's packet (its low 16 bits are the quadwords that follow, bits 28-30 the kind, 6 ending the
// packet, and the high 32 an address) in the quadword it fills. Unnamed.
// Descriptive name: A DMA tag of a model's packet.
struct tDmaTag {
    /* 0x0 */ unsigned long Tag;
    /* 0x8 */ unsigned long Unknown8;
};
// A run of vertices of a packet.
// Descriptive name: A run of vertices of a packet.
struct tVertexRun {
    /* 0x0 */ int NumVertices;
    /* 0x4 */ int Unknown4; // the vertices func_00204B80 and func_00204E00 scale
    /* 0x8 */ int Unknown8; // the vertices func_00204B80 steps over
    /* 0xC */ int UnknownC;
};
// The runs at the start of a packet's data.
// Descriptive name: The runs of vertices at the start of a packet's data.
struct tVertexRuns {
    /* 0x00 */ char Unknown00[0x20];
    /* 0x20 */ int NumRuns;
    /* 0x24 */ char Unknown24[0xC];
    /* 0x30 */ tVertexRun Runs[1]; // NumRuns of them
};
// These walk a packet's tags, scale its vertices and return the tag after it (unnamed).
tDmaTag* func_00204638(tDmaTag* packet, float scale);
tDmaTag* func_00204810(tDmaTag* tag, float scale);
// Descriptive name: scales the vertices of a track's packet.
tDmaTag* scaleTrackVertices(tDmaTag* tag, float scale, int count);
tDmaTag* func_00204B80(tDmaTag* packet, float scale);
tDmaTag* func_00204CB8(tDmaTag* packet, float scale);
tDmaTag* func_00204E00(tDmaTag* packet, float scale);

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
    void scaleTracks(int unused, int count, float scale);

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

// The texture names of a material.
// Descriptive name: The texture names of a material.
struct tMaterialTextures {
    /* 0x00 */ char Names[5][4];
    /* 0x14 */ float Unknown14;
    /* 0x18 */ char Unknown18[8];
};
struct tUnknown205080Unknown1C {
    /* 0x0 */ t3Vector Unknown0;
    /* 0xC */ int UnknownC;
};
struct tUnknown205080Unknown20 {
    /* 0x0 */ int Unknown0;
    /* 0x4 */ int Unknown4; // an offset in the model's data
};
// The header of a model in its file (SSX 3's names; its layout is a little different): offsets in the data that follows, then
// counts.
struct tMdfModelHeader {
    /* 0x00 */ char Name[0x10];
    /* 0x10 */ int Unknown10; // where its data starts in the archive's
    /* 0x14 */ int DataSize;
    /* 0x18 */ int Unknown18;
    /* 0x1C */ int Unknown1C;
    /* 0x20 */ int MaterialOffset;
    /* 0x24 */ int Unknown24;
    /* 0x28 */ int Unknown28;
    /* 0x2C */ int Unknown2C;
    /* 0x30 */ int Unknown30;
    /* 0x34 */ char Unknown34[8];
    /* 0x3C */ short Unknown3C;
    /* 0x3E */ short Unknown3E;
    /* 0x40 */ short mNumMaterialGroups;
    /* 0x42 */ short mNumBones;
    /* 0x44 */ short NumNames;
    /* 0x46 */ short Unknown46;
    /* 0x48 */ short mNumMorphTargs;
    /* 0x4A */ signed char mPartId; // 1 when the model goes in the second memory block
    /* 0x4B */ char Unknown4B[5];
};
// A model of a rider.
// Descriptive name: One part of a rider's model.
class cBoarderModelPart {
public:
    cBoarderModelPart(cMdfMemBank* first, cMdfMemBank* second)
        : Skeleton(0), Matrices(0), Header(0), IsScaled(0), Unknown40(first), Unknown44(second)
    {
    }
    ~cBoarderModelPart();
    // Descriptive name: Drops the model header and sets the scale to 1.
    void clear();
    // Descriptive name: Loads the model part from its header and data.
    void load(const tMdfModelHeader* header, const void* data);
    char* func_002054C8(int index, int* unknown0);
    // Descriptive name: Scales the model part.
    void setScale(float scale);
    // Descriptive name: Adds the names of the part's textures to the texture list.
    void addTextureNames(cBoarderTextures* textures);
    // Descriptive name: Replaces the materials' name indices with texture ids, and marks the boots.
    void resolveTextures(cBoarderTextures* textures);
    // Descriptive name: Works out the matrices of the child bones.
    void poseChildren(int parent, t4Matrix* matrix);
    // Descriptive name: turns one of the part's hot spots by the matrix of its bone.
    t4Vector transformHotSpot(int index, t4Matrix* matrices);
    // Descriptive name: Poses the bones from the matrix, with the two legs or arms solved to reach two points.
    void poseWithIK(t4Matrix* matrix, const t4Vector* first, const t4Vector* second);
    // Descriptive name: Bends a two-bone chain so that its end reaches a target.
    void solveTwoBoneIK(int joint, int joint2, int joint3, const t4Vector* target, t4Matrix* matrices);
    // Descriptive name: Takes the bone matrices of the parts that this part hangs on.
    void copyBones(cBoarderModelPart** parts);

    // Descriptive name: The skeleton the part is posed with.
    /* 0x00 */ cBoarderSkeleton* Skeleton; // the skeleton it is posed with
    // Descriptive name: The matrices of the part's joints.
    /* 0x04 */ t4Matrix* Matrices;      // the joints' matrices
    /* 0x08 */ t4Matrix* Unknown08;
    /* 0x0C */ tMdfModelHeader* Header;
    /* 0x10 */ char* Data;
    /* 0x14 */ tMaterialTextures* Names; // at the start of Data
    // Descriptive name: The part's joints.
    /* 0x18 */ tAnimJoint* Joints;
    /* 0x1C */ tUnknown205080Unknown1C* Unknown1C;
    /* 0x20 */ tUnknown205080Unknown20* Unknown20;
    /* 0x24 */ char Unknown24[8];
    /* 0x2C */ tMdfBlendedMatrix* BlendedMatrices;
    /* 0x30 */ tMpfMatrixBlock* MatrixBlocks; // one for each track of each material
    /* 0x34 */ tMdfMaterial* Materials;
    /* 0x38 */ float Scale;
    /* 0x3C */ int IsScaled;
    /* 0x40 */ cMdfMemBank* Unknown40;
    /* 0x44 */ cMdfMemBank* Unknown44;
};

// Drops what the parts with ID 1 loaded, and all that is in the second block.
// Descriptive name: Drops the board parts of every model and empties the second pool.
void resetBoards(cBoarderModel* model);

#endif /* ANIMATION_BOARDERMODEL_H */
