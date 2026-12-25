#ifndef OBJECT_MATERIALRECORD_H
#define OBJECT_MATERIALRECORD_H

// The materials that the instances of the course are drawn with.

// One texture of a flip. Size 0x4.
struct tTextureFlipEntry {
    /* 0x0 */ unsigned short Texture;
    /* 0x2 */ short Unknown2; // nothing reads it
};

// The textures of an animated material; the table follows the count.
struct tTextureFlipRecord {
    /* 0x0 */ int NumTextures;
    /* 0x4 */ tTextureFlipEntry Textures[1]; // NumTextures of them
};

// Descriptive name: a texture flip as the course loader reads it, with whole numbers.
struct tTextureList {
    /* 0x0 */ int Count;
    /* 0x4 */ int Textures[1];
};

// Bits of tMaterialRecord::Flags (our names).
enum eMaterialFlags {
    MATERIAL_BLENDED = 0x20000, // drawn after what isn't blended
    MATERIAL_SORTED = 0x40000, // blended, and sorted by its distance
};

// A material. Size 0x48.
struct tMaterialRecord {
    // The first is the one drawn, the others are -1. One array: cTexFlip::init clears them with a loop from 1 to 3.
    /* 0x00 */ short Textures[4];
    /* 0x08 */ char Unknown08[0x38]; // nothing reads it
    /* 0x40 */ int Flags;
    union {
        /* 0x44 */ int m_iTextureFlip; // an index or -1 until the course is resolved
        /* 0x44 */ tTextureFlipRecord* TextureFlip; // 0 for a still material
        /* 0x44 */ tTextureList* TextureFlipList;
    };
};

// A material reference: an ID until it's resolved into a pointer.
union tMaterialID {
    unsigned int m_uiID;
    tMaterialRecord* m_pMaterial;
};

// A block of material references.
struct tMaterialBlockRecord {
    /* 0x0 */ int NumMaterials;
    /* 0x4 */ tMaterialID Materials[1]; // NumMaterials of them
};

// A texture flip's own copy of an instance's materials. Size 0x264.
struct tTexFlipMaterialBlockRecord {
    /* 0x000 */ int NumMaterials;
    /* 0x004 */ tMaterialRecord* Materials[8];
    /* 0x024 */ tMaterialRecord MaterialRecords[8];
};

#endif /* OBJECT_MATERIALRECORD_H */
