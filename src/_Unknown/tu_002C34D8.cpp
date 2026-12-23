#include "common.h"

#ifdef SKIP_ASM
#include "refpack.h"

// The state of the byte pair decoder.
extern signed char* D_003BBB00;   // per byte: 0 a plain byte, negative a pair, 1 the escape byte
extern unsigned char* D_003BBB04; // the left half of each pair
extern unsigned char* D_003BBB08; // the right half
extern const unsigned char* D_003BBB0C; // the packed data
extern unsigned char* D_003BBB10; // where the next byte goes
#endif

INCLUDE_ASM("_Unknown/tu_002C34D8", func_002C34D8);
#ifdef SKIP_ASM
// Writes out a byte: a pair as its two halves, each of which can be a pair too.
void func_002C34D8(unsigned char node)
{
    if (D_003BBB00[node]) {
        func_002C34D8(D_003BBB04[node]);
        func_002C34D8(D_003BBB08[node]);
    } else {
        *D_003BBB10++ = node;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002C34D8", func_002C3540);
#ifdef SKIP_ASM
// Unpacks byte pair data (type 0x46) into dest and returns the unpacked size.
int func_002C3540(const void* src, void* dest, int unpack)
{
    signed char kinds[256];
    unsigned char left[256];
    unsigned char right[256];
    int size = 0;

    D_003BBB0C = static_cast<const unsigned char*>(src);
    D_003BBB10 = static_cast<unsigned char*>(dest);
    D_003BBB00 = kinds;
    D_003BBB04 = left;
    D_003BBB08 = right;
    if (src != 0) {
        int type = *D_003BBB0C++;
        type = (type << 8) + *D_003BBB0C++;
        if (type == 0x47FB) {
            D_003BBB0C += 3;
        }
        size = *D_003BBB0C++;
        size = (size << 8) + *D_003BBB0C++;
        size = (size << 8) + *D_003BBB0C++;
        if (unpack) {
            unsigned char node;
            int i;

            for (i = 0; i < 256; i++) {
                D_003BBB00[i] = 0;
            }
            // The byte that marks an unpacked one; the match needs its name (99.0% without).
            unsigned char escape = *D_003BBB0C++;
            D_003BBB00[escape] = 1;
            int count = *D_003BBB0C++;
            for (i = 0; i < count; i++) {
                node = *D_003BBB0C++;
                D_003BBB04[node] = *D_003BBB0C++;
                D_003BBB08[node] = *D_003BBB0C++;
                D_003BBB00[node] = -1;
            }
            while (true) {
                node = *D_003BBB0C++;
                int kind = D_003BBB00[node];
                if (kind == 0) {
                    *D_003BBB10++ = node;
                } else if (kind < 0) {
                    func_002C34D8(D_003BBB04[node]);
                    func_002C34D8(D_003BBB08[node]);
                } else {
                    node = *D_003BBB0C++;
                    if (node == 0) {
                        break;
                    }
                    *D_003BBB10++ = node;
                }
            }
        }
    }
    return size;
}
#endif
