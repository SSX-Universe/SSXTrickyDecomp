#ifndef REALSTREAM_H
#define REALSTREAM_H

// The shape helpers that go with EA's stream library (plain C).
#include "stream.h"

#ifdef __cplusplus
extern "C" {
#endif

// Unpacks a shape into a block of its own (or returns it as it is); the caller frees the block.
void* UnpackStreamingShape(void* shape);
// The shape type of a pixel depth.
int SHAPE_type(int depth);
// The shape called name (four letters) of a shape file, or 0.
struct SHAPE* SHAPE_locatez(void* shapes, const char* name);

#ifdef __cplusplus
}
#endif

#endif /* REALSTREAM_H */
