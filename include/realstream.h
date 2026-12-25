#ifndef REALSTREAM_H
#define REALSTREAM_H

// The shape helpers that go with EA's stream library (plain C).
#include "shape.h"
#include "stream.h"

#ifdef __cplusplus
extern "C" {
#endif

// Unpacks a shape into a block of its own (or returns it as it is); the caller frees the block.
void* UnpackStreamingShape(void* streamedShape);
// The same for a shape with mipmaps.
SHAPE* unpackMipmaps(SHAPE* shape);

#ifdef __cplusplus
}
#endif

#endif /* REALSTREAM_H */
