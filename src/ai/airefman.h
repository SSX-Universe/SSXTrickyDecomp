#ifndef AI_AIREFMAN_H
#define AI_AIREFMAN_H

#include "math/matrix.h"
#include "bx/bxobjnode.h"
#include "math/matrix.h"

// The inline accessors of cAIUnknownRefMan have out-of-line copies in main/courseresolve_common.
#pragma interface

// An entry of the table at 0x50 of cAIUnknownRefTable (unnamed, 0x54 bytes).
struct tAIUnknownRefEntry {
    /* 0x00 */ char Unknown00[0x54];
};

// The game's table of reference-counted objects (unnamed; the global D_00346488): its first member leads to a
// block whose pointer at 0x4C is the array objects are looked up in by id.
class cAIUnknownRefTable {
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
// A counted list of texture indices (unnamed).
struct tAIUnknownRefTextures {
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
        tAIUnknownRefTextures* Unknown44Textures;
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
    void func_00251390(float distance, t4vect* position, t4vect* direction) const; // the point at a distance
    int func_00251A98() const; // is its box in view?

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

// A sorted table of hash and value pairs (unnamed).
struct tAIUnknownRefHash {
    /* 0x00 */ unsigned int Key;
    /* 0x04 */ int Value;
};

// The block at 0x80 of the header: the counts and sorted hash tables of its lookups (unnamed).
struct tAIUnknownRefHashBlock {
    /* 0x00 */ int Length;
    /* 0x04 */ int Count04;
    /* 0x08 */ union {
        int Offset08; // resolved to a pointer
        tAIUnknownRefHash* Hashes08;
    };
    /* 0x0C */ int Count0C;
    /* 0x10 */ union {
        int Offset10; // resolved to a pointer
        tAIUnknownRefHash* Hashes10;
    };
    /* 0x14 */ int Count14;
    /* 0x18 */ union {
        int Offset18; // resolved to a pointer
        tAIUnknownRefHash* Hashes18;
    };
    /* 0x1C */ int Count1C;
    /* 0x20 */ union {
        int Offset20; // resolved to a pointer
        tAIUnknownRefHash* Hashes20;
    };
    /* 0x24 */ int Count24;
    /* 0x28 */ union {
        int Offset28; // resolved to a pointer
        tAIUnknownRefHash* Hashes28;
    };
    /* 0x2C */ int Count2C;
    /* 0x30 */ union {
        int Offset30; // resolved to a pointer
        tAIUnknownRefHash* Hashes30;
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
    tAIUnknownRefEntry* func_00254970(int index);
    void** func_002549A0(int index);
    tAIUnknownRef0C* func_002549C8(int index);
    tAIUnknownRef1C0* func_002549F8(int index);
    cAIUnknownRefItem* func_00254A28(int index);
    tAIUnknownRef70* func_00254A50(int index);
    tAIUnknownRef5C* func_00254A80(int index);
    tAIUnknownRef5C* func_00254AB0();
    tAIUnknownRef5C* func_00254AD0();
    tAIUnknownRef48* func_00254AF0(int index);
    tAIUnknownRef28* func_00254B20(int index);
    tAIUnknownRef80* func_00254B50(int index);
    void* func_00254B78(int index);
    tAIUnknownRefHashBlock* func_00254BA8();
    int func_00254BB8();
    tAIUnknownRefHash* func_00254BF0();
    int func_00254C28();
    tAIUnknownRefHash* func_00254C60();
    int func_00254C98();
    tAIUnknownRefHash* func_00254CD0();
    int func_00254D08();
    tAIUnknownRefHash* func_00254D40();
    int func_00254D78();
    tAIUnknownRefHash* func_00254DB0();
    int func_00254DE8();
    tAIUnknownRefHash* func_00254E20();
    int func_00254E58();
    int func_00254E98();
    int func_00254F30(unsigned int key);
    int func_00254FB8(unsigned int key);
    int func_00255040(unsigned int key);
    int func_002550C8(unsigned int key);
    int func_00255150(unsigned int key);
    int func_002551D8(unsigned int key);
    int func_00255260(unsigned int key, int* type);

    void func_00255338(cAIUnknownRefHeader* header) { Header = header; }
    void func_00255340(cAIUnknownRefTable* table) { Table = table; }
    void* func_00255348(int index) { return Unknown0C[index]; }
    void** func_00255360() { return Unknown0C; }
    void func_00255368(void** ptrs) { Unknown0C = ptrs; }
    void* func_00255370(int index) { return Unknown08[index]; }
    void** func_00255388() { return Unknown08; }
    void func_00255390(void** ptrs) { Unknown08 = ptrs; }
    int func_00255398() { return Header->Unknown38; }
    int func_002553A8() { return Header->Unknown7C; }
    int func_002553B8() { return Header->Unknown24; }
    tAIUnknownRef80* func_002553C8() { return Header->Unknown60; }
    int func_002553D8() { return Header->Unknown20; }
    tAIUnknownRef28* func_002553E8() { return Header->Unknown5C; }
    int func_002553F8() { return Header->Unknown18; }
    int* func_00255408() { return Header->Unknown64; }
    int* func_00255418() { return Header->Unknown54; }
    int func_00255428() { return Header->Unknown14; }
    tAIUnknownRef48* func_00255438() { return Header->Unknown50; }
    int func_00255448() { return Header->Unknown1C; }
    int func_00255458() { return Header->Unknown1C; }
    tAIUnknownRef5C* func_00255468() { return Header->Unknown58; }
    int func_00255478() { return Header->Unknown10; }
    tAIUnknownRef70* func_00255488() { return Header->Unknown4C; }
    int func_00255498() { return Header->NumFogVolumes; }
    int func_002554A8() { return Header->Unknown74; }
    int func_002554B8() { return Header->Count; }
    cAIUnknownRefItem* func_002554C8() { return Header->Items; }
    int func_002554D8() { return Header->Unknown2C; }
    int func_002554E8() { return Header->Unknown6C; }
    int func_002554F8() { return Header->Unknown08; }
    tAIUnknownRef1C0* func_00255508() { return Header->Unknown44; }
    int func_00255518() { return Header->Unknown04; }
    tAIUnknownRef0C* func_00255528() { return Header->Unknown40; }
    void** func_00255538() { return Table->Objects; }
    tAIUnknownRefEntry* func_00255548() { return Table->Entries; }
    cAIUnknownRefHeader* func_00255558() { return Header; }
    cAIUnknownRefTable* func_00255560() { return Table; }

    /* 0x00 */ cAIUnknownRefTable* Table;
    /* 0x04 */ cAIUnknownRefHeader* Header;
    /* 0x08 */ void** Unknown08; // filled by func_00254E58 from the entries of the header at 0x54
    /* 0x0C */ void** Unknown0C; // filled by func_00254E98 from the entries of the header at 0x64
};

// Binary search of a sorted hash table for a key: its index, or -1 (unnamed).
int func_00254ED8(int low, int high, unsigned int key, tAIUnknownRefHash* table);

#endif /* AI_AIREFMAN_H */
