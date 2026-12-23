#ifndef SHAPE_H
#define SHAPE_H

struct SHAPE;

extern "C" {
const SHAPE* SHAPE_locatez(const void* file, const char* name); // finds a shape in a shape file by name
int func_002C2B80(const unsigned char* src);
int func_002C2BB8(const unsigned char* src);
int func_002C2660(const void* header);
}

#endif
