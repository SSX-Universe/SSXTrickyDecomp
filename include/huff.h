#ifndef HUFF_H
#define HUFF_H

// EA Canada's Huffman codec (util/huffread, util/huffwrite): the C entry points, under SSX 3's names.

#ifdef __cplusplus
extern "C" {
#endif

// Compresses sourcesize bytes of source into compresseddata and returns the compressed size.
int HUFF_encode(const void* source, int sourcesize, void* compresseddata, int* opts);

struct CODEXABOUT;
struct CODEXABOUT* HUFF_about(void);
int HUFF_is(const void* compresseddata);
int HUFF_size(const void* compresseddata);

#ifdef __cplusplus
}
#endif

#endif /* HUFF_H */
