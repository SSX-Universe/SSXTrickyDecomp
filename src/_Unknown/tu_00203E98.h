#ifndef _UNKNOWN_TU_00203E98_H
#define _UNKNOWN_TU_00203E98_H

#include "ai/animbank.h"
#include "math/matrix.h"
#include "math/vector.h"
#include "render/mdfblendedmatrix.h"

struct SHAPE;
class cAIUnknown7C0;

// A block of memory handed out from the front in 128-byte pieces ("MdfMemBank" is the name of its allocation; the
// class itself is unnamed). The rider keeps a pair of them at 0x79C.
class cAIUnknown79CTimer {
public:
    cAIUnknown79CTimer();
    ~cAIUnknown79CTimer();
    void func_00203E98(int size);
    char* func_00203F60(int size);
    void func_00203FA0();

    /* 0x00 */ char* Block;
    /* 0x04 */ char* Current; // the next free piece, 128-byte aligned
    /* 0x08 */ int Used;
    /* 0x0C */ int Size;
};

// What a rider keeps at 0x4838 (unnamed, 0x228 bytes up to the matrix at 0x4A60): the four-letter names of its
// textures and the ids the graphics manager gave them.
class cAIUnknown4838 {
public:
    cAIUnknown4838();
    ~cAIUnknown4838();
    void func_00204048();
    void func_00204068();
    void func_002042A0(const char* path);
    void func_002042E8(void* shapes);
    void func_002043B0(const char* path);
    void func_002043F8(void* shapes);
    int func_002044C0(const char* name);
    int func_00204588(int index);
    int func_00204598(const char* name);

    /* 0x000 */ int NumTextures;
    /* 0x004 */ char Names[60][5];
    /* 0x130 */ int TextureIds[60]; // -1 when there is none
    /* 0x220 */ char Unknown220[8];
};

// A DMA tag of a model's packet (its low 16 bits are the quadwords that follow, bits 28-30 the kind, 6 ending the
// packet, and the high 32 an address) in the quadword it fills. Unnamed.
struct tUnknown204638 {
    /* 0x0 */ unsigned long Tag;
    /* 0x8 */ unsigned long Unknown8;
};
// A run of vertices of a packet (unnamed).
struct tUnknown204638Run {
    /* 0x0 */ int NumVertices;
    /* 0x4 */ int Unknown4; // the vertices func_00204B80 and func_00204E00 scale
    /* 0x8 */ int Unknown8; // the vertices func_00204B80 steps over
    /* 0xC */ int UnknownC;
};
// The runs at the start of a packet's data (unnamed).
struct tUnknown204638Runs {
    /* 0x00 */ char Unknown00[0x20];
    /* 0x20 */ int NumRuns;
    /* 0x24 */ char Unknown24[0xC];
    /* 0x30 */ tUnknown204638Run Runs[1]; // NumRuns of them
};
// These walk a packet's tags, scale its vertices and return the tag after it (unnamed).
tUnknown204638* func_00204638(tUnknown204638* packet, float scale);
tUnknown204638* func_00204810(tUnknown204638* tag, float scale);
tUnknown204638* func_002049B0(tUnknown204638* tag, float scale, int count);
tUnknown204638* func_00204B80(tUnknown204638* packet, float scale);
tUnknown204638* func_00204CB8(tUnknown204638* packet, float scale);
tUnknown204638* func_00204E00(tUnknown204638* packet, float scale);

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
    void func_00204F28(int unused, int count, float scale);

    /* 0x00 */ int Flags; // 1 plain meshes, 0x100 meshes with morph targets, 0x8000 blended (set for "boot")
    /* 0x04 */ int TextureId; // an index of Names until func_00205670 changes it to a texture id
    /* 0x08 */ int EnvMap; // negative for the second environment texture
    /* 0x0C */ int NumTracks;
    /* 0x10 */ tMdfTrack* Tracks;
};

// The blended matrices one track uses.
struct tMpfMatrixBlock {
    /* 0x0 */ int Count;
    /* 0x4 */ int* Ids;
};

// The texture names of a material (unnamed).
struct tUnknown205080Names {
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
// The header of a model in its file (SSX 3's names; its layout is a little different): offsets in the data that follows, then counts.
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
// A model of a rider (unnamed).
class cUnknown205018 {
public:
    cUnknown205018(cAIUnknown79CTimer* first, cAIUnknown79CTimer* second)
        : Unknown00(0), Unknown04(0), Header(0), IsScaled(0), Unknown40(first), Unknown44(second)
    {
    }
    ~cUnknown205018();
    void func_00205068();
    void func_00205080(const tMdfModelHeader* header, const void* data);
    char* func_002054C8(int index, int* unknown0);
    void func_002054F0(float scale);
    void func_002055C0(cAIUnknown4838* textures);
    void func_00205670(cAIUnknown4838* textures);
    void func_002057A0(int parent, t4Matrix* matrix);
    t4Vector func_002059F8(int index, t4Matrix* matrices);
    void func_00205A78(t4Matrix* matrix, const t4Vector* first, const t4Vector* second);
    void func_00205E98(int joint, int joint2, int joint3, const t4Vector* target, t4Matrix* matrices);
    void func_00206818(cUnknown205018** parts);

    /* 0x00 */ cAIUnknown7C0* Unknown00; // the skeleton it is posed with
    /* 0x04 */ t4Matrix* Unknown04;      // the joints' matrices
    /* 0x08 */ t4Matrix* Unknown08;
    /* 0x0C */ tMdfModelHeader* Header;
    /* 0x10 */ char* Data;
    /* 0x14 */ tUnknown205080Names* Names; // at the start of Data
    /* 0x18 */ tAnimJoint* Unknown18;
    /* 0x1C */ tUnknown205080Unknown1C* Unknown1C;
    /* 0x20 */ tUnknown205080Unknown20* Unknown20;
    /* 0x24 */ char Unknown24[8];
    /* 0x2C */ tMdfBlendedMatrix* BlendedMatrices;
    /* 0x30 */ tMpfMatrixBlock* MatrixBlocks; // one for each track of each material
    /* 0x34 */ tMdfMaterial* Materials;
    /* 0x38 */ float Scale;
    /* 0x3C */ int IsScaled;
    /* 0x40 */ cAIUnknown79CTimer* Unknown40;
    /* 0x44 */ cAIUnknown79CTimer* Unknown44;
};

#endif /* _UNKNOWN_TU_00203E98_H */
