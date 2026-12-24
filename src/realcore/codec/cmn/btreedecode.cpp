#include "common.h"

#ifdef SKIP_ASM
#include "refpack.h"

// The state of the byte pair decoder.
// Descriptive name: What each byte of the pair-packed data is.
static signed char* gUnpackKinds;   // per byte: 0 a plain byte, negative a pair, 1 the escape byte
// Descriptive name: The left half of each byte pair.
static unsigned char* gUnpackLeft; // the left half of each pair
// Descriptive name: The right half of each byte pair.
static unsigned char* gUnpackRight; // the right half
// Descriptive name: The next byte of the packed data being unpacked.
static const unsigned char* gUnpackSource; // the packed data
// Descriptive name: Where the next unpacked byte goes.
static unsigned char* gUnpackDest; // where the next byte goes
#endif

INCLUDE_ASM("realcore/codec/cmn/btreedecode", func_002C34D8);
#ifdef SKIP_ASM
// Writes out a byte: a pair as its two halves, each of which can be a pair too.
void func_002C34D8(unsigned char node)
{
    if (gUnpackKinds[node]) {
        func_002C34D8(gUnpackLeft[node]);
        func_002C34D8(gUnpackRight[node]);
    } else {
        *gUnpackDest++ = node;
    }
}
#endif

INCLUDE_ASM("realcore/codec/cmn/btreedecode", func_002C3540);
#ifdef SKIP_ASM
// Unpacks byte pair data (type 0x46) into dest and returns the unpacked size.
int func_002C3540(const void* src, void* dest, int unpack)
{
    signed char kinds[256];
    unsigned char left[256];
    unsigned char right[256];
    int size = 0;

    gUnpackSource = static_cast<const unsigned char*>(src);
    gUnpackDest = static_cast<unsigned char*>(dest);
    gUnpackKinds = kinds;
    gUnpackLeft = left;
    gUnpackRight = right;
    if (src != 0) {
        int type = *gUnpackSource++;
        type = (type << 8) + *gUnpackSource++;
        if (type == 0x47FB) {
            gUnpackSource += 3;
        }
        size = *gUnpackSource++;
        size = (size << 8) + *gUnpackSource++;
        size = (size << 8) + *gUnpackSource++;
        if (unpack) {
            unsigned char node;
            int i;

            for (i = 0; i < 256; i++) {
                gUnpackKinds[i] = 0;
            }
            // The byte that marks an unpacked one; the match needs its name (99.0% without).
            unsigned char escape = *gUnpackSource++;
            gUnpackKinds[escape] = 1;
            int count = *gUnpackSource++;
            for (i = 0; i < count; i++) {
                node = *gUnpackSource++;
                gUnpackLeft[node] = *gUnpackSource++;
                gUnpackRight[node] = *gUnpackSource++;
                gUnpackKinds[node] = -1;
            }
            while (true) {
                node = *gUnpackSource++;
                int kind = gUnpackKinds[node];
                if (kind == 0) {
                    *gUnpackDest++ = node;
                } else if (kind < 0) {
                    func_002C34D8(gUnpackLeft[node]);
                    func_002C34D8(gUnpackRight[node]);
                } else {
                    node = *gUnpackSource++;
                    if (node == 0) {
                        break;
                    }
                    *gUnpackDest++ = node;
                }
            }
        }
    }
    return size;
}
#endif
