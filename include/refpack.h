#ifndef REFPACK_H
#define REFPACK_H

// The decoders REAL__unpack picks from (realcore/codec). Each takes the packed data with its header and returns the
// unpacked size. REAL__unpack passes 1 as the third argument.
int REF_decode(const void* src, void* dest, int); // RefPack
extern "C" {
int func_002C2D18(const void* src, void* dest, int);
int func_002C3540(const void* src, void* dest, int);
int func_002C3730(const void* src, void* dest, int);
}

#endif /* REFPACK_H */
