#ifndef SHAPE_H
#define SHAPE_H

// EA's shape (texture) library. Struct and member names are SSX 3's.

// One image's header, or a block attached to it (the low byte of Unknown00 is the type; the rest the offset of the next
// block, or 0). Only the members used by decompiled code are declared.
struct SHAPE {
    /* 0x00 */ int Unknown00;
};

// A shape file: its header, then a directory of the images in it.
struct tShapeImage {
    /* 0x0 */ char Shortname[4];
    /* 0x4 */ int Offset; // from the start of the file
};

struct tShapeFile {
    /* 0x00 */ char MagicWord[4];
    /* 0x04 */ int FileSize;
    /* 0x08 */ int ImageCount;
    /* 0x0C */ char Format[4];
    /* 0x10 */ tShapeImage ShapeImages[1]; // ImageCount of them
};

// Inline in retail too (SSX 3's shape.h).
inline void* INLINESHAPE_pointer(void* file, int index)
{
    return static_cast<char*>(file) + static_cast<tShapeFile*>(file)->ShapeImages[index].Offset;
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
