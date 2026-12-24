#ifndef SHAPE_H
#define SHAPE_H

// EA's shape (texture) library. The structs are EA's (PSP debug info).

// Descriptive names: the type of an image by the bits of a pixel (SHAPE_type).
enum tShapeType {
    SHAPE_TYPE_4BIT = 1,
    SHAPE_TYPE_8BIT = 2,
    SHAPE_TYPE_16BIT = 3,
    SHAPE_TYPE_24BIT = 4,
    SHAPE_TYPE_32BIT = 5
};

// One image's header, or a block attached to it.
struct SHAPE {
    /* 0x0 */ unsigned int type : 8;
    /* 0x0 */ int next : 24; // the offset of the next block, or 0
    /* 0x4 */ short width;
    /* 0x6 */ short height;
    /* 0x8 */ short centerx;
    /* 0xA */ short centery;
    /* 0xC */ int shapex : 12;
    /* 0xC */ unsigned int referenced : 1;
    /* 0xC */ unsigned int swizzled : 1;
    /* 0xC */ unsigned int transposed : 1;
    /* 0xC */ unsigned int reserved : 1;
    /* 0xC */ int shapey : 12;
    /* 0xC */ unsigned int mipmaps : 4;
};

// A shape file: its header, then a directory of the images in it.
struct SHAPETABLEENTRY {
    /* 0x0 */ char id[4];
    /* 0x4 */ int offset; // from the start of the file
};

struct SHAPEFILE {
    /* 0x00 */ char type[4];
    /* 0x04 */ int len;
    /* 0x08 */ int num;
    /* 0x0C */ char creator[4];
    /* 0x10 */ SHAPETABLEENTRY tbl[1]; // num of them
};

// Inline in retail too (SSX 3's shape.h).
inline void* INLINESHAPE_pointer(void* file, int index)
{
    return static_cast<char*>(file) + static_cast<SHAPEFILE*>(file)->tbl[index].offset;
}

// Descriptive name: the block after an image (its palette), or 0. The test on the whole first word is retail's
// (cPS2GraphicsMan::AddTexture and SetNewTextureData, both inlined).
inline const SHAPE* nextShape(const SHAPE* shape)
{
    return (*reinterpret_cast<const int*>(shape) & 0xFFFFFF00)
               ? reinterpret_cast<const SHAPE*>(reinterpret_cast<const char*>(shape) + shape->next)
               : 0;
}

// The image that entry index of the directory points to, or 0 (hand-written asm).
void* SHAPE_pointer(void* file, int index);

extern "C" {
int func_002C2B80(const unsigned char* src);
int func_002C2BB8(const unsigned char* src);
int func_002C2660(const void* file); // the number of images (hand-written asm)
// Copies the 4-character name of image index into name and returns name (hand-written asm).
char* SHAPE_name(void* file, int index, char* name);
// The long name stored in a block of type 0x70, or 0.
char* SHAPE_longname(const SHAPE* shape);
// The image of that name, or 0.
SHAPE* SHAPE_locatez(void* file, const char* name);
SHAPE* SHAPE_locate(void* file, const char* name);
// The pixel type of a palette whose colours have bpc bits.
int SHAPE_cluttype(int bpc);
// The shape type for a pixel format, or 0.
int SHAPE_type(int format);
// Decodes the 4x4 pixels of a DXT colour block into 1555 pixels.
void s3DecodeRow(unsigned short* dst, int stride, const unsigned char* src);
// Decodes DXT data into size bytes of 1555 pixels.
void ShapeUnpack(const unsigned char* src, unsigned short* dst, int width, int size, int format);
}

#endif
