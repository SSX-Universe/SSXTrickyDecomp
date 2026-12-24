#include "common.h"

#ifdef SKIP_ASM
#include "refpack.h"

// The state of the byte pair decoder. A byte of the packed data is itself, or stands for a pair of bytes, each of which can
// be a pair again; the escape byte comes before one that is to be taken as it is. Descriptive names.
static signed char* gUnpackKinds; // per byte: 0 a plain byte, negative a pair, 1 the escape byte
static unsigned char* gUnpackLeft;
static unsigned char* gUnpackRight;
static const unsigned char* gUnpackSource;
static unsigned char* gUnpackDest;
#endif

INCLUDE_ASM("realcore/codec/cmn/btreedecode", BTREE_chase);
#ifdef SKIP_ASM
// Writes out a byte: a pair as its two halves, each of which can be a pair too.
void BTREE_chase(unsigned char node)
{
    if (gUnpackKinds[node]) {
        BTREE_chase(gUnpackLeft[node]);
        BTREE_chase(gUnpackRight[node]);
    } else {
        *gUnpackDest++ = node;
    }
}
#endif

INCLUDE_ASM("realcore/codec/cmn/btreedecode", BTREE_decompress);
#ifdef SKIP_ASM
// Unpacks byte pair data (type 0x46) into dest and returns the unpacked size.
int BTREE_decompress(const void* src, void* dest, int unpack)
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
            gUnpackSource += 3; // the packed size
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
                    BTREE_chase(gUnpackLeft[node]);
                    BTREE_chase(gUnpackRight[node]);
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
