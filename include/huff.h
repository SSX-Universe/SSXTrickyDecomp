#ifndef HUFF_H
#define HUFF_H

// EA Canada's Huffman codec (util/huffread, util/huffwrite): the C entry points, under SSX 3's names.

#ifdef __cplusplus
extern "C" {
#endif

// The codex's description, in a block of its own that the caller frees.
struct CODEXABOUT;
struct CODEXABOUT* HUFF_about(void);
// 100 if the data is packed with this codex, else 0.
int HUFF_is(const void* compresseddata);
// The unpacked size, from the header.
int HUFF_size(const void* compresseddata);
// Decompresses src into dst and returns the size; the second argument is not read.
int HUFF_decode(const void* src, int unused, void* dst);
// Compresses sourcesize bytes of source into compresseddata and returns the packed size. opts[0]: 0 packs the bytes, 1
// their differences, 2 the differences of those.
int HUFF_encode(const void* source, int sourcesize, void* compresseddata, int* opts);

#ifdef __cplusplus
}
#endif

#endif /* HUFF_H */
