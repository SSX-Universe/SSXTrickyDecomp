#include "common.h"

#ifdef SKIP_ASM
#include "refpack.h"
#endif

INCLUDE_ASM("realcore/codec/cmn/refdecode", REF_decode__FPCvPvi);
#ifdef SKIP_ASM
// Unpacks RefPack data (EA's LZ77 format) into dest and returns the unpacked size. The header is a
// 2-byte type (bit 0x8000: 4-byte sizes, bit 0x100: a packed size comes first) and the unpacked size; then each command
// copies 0-3 (or up to 112) literal bytes and a match. The loop that copies a match runs once more than its count.
int REF_decode(const void* src, void* dest, int)
{
    const unsigned char* s = static_cast<const unsigned char*>(src);
    unsigned char* d = static_cast<unsigned char*>(dest);
    unsigned char* ref;
    unsigned char first;
    unsigned char second;
    unsigned char third;
    unsigned char fourth;
    unsigned int run;
    unsigned int type;
    int ulen = 0;
    if (s != 0) {
        type = *s++;
        type = (type << 8) + *s++;
        if (type & 0x8000) {
            if (type & 0x100) {
                s += 4;
            }
            ulen = *s++;
            ulen = (ulen << 8) + *s++;
            ulen = (ulen << 8) + *s++;
            ulen = (ulen << 8) + *s++;
        } else {
            if (type & 0x100) {
                s += 3;
            }
            ulen = *s++;
            ulen = (ulen << 8) + *s++;
            ulen = (ulen << 8) + *s++;
        }
        for (;;) {
            first = *s++;
            if (!(first & 0x80)) {
                second = *s++;
                run = first & 3;
                while (run--) {
                    *d++ = *s++;
                }
                ref = d - 1 - (((first & 0x60) << 3) + second);
                run = ((first & 0x1C) >> 2) + 3 - 1;
                do {
                    *d++ = *ref++;
                } while (run--);
                continue;
            }
            if (!(first & 0x40)) {
                second = *s++;
                third = *s++;
                run = second >> 6;
                while (run--) {
                    *d++ = *s++;
                }
                ref = d - 1 - (((second & 0x3F) << 8) + third);
                run = (first & 0x3F) + 4 - 1;
                do {
                    *d++ = *ref++;
                } while (run--);
                continue;
            }
            if (!(first & 0x20)) {
                second = *s++;
                third = *s++;
                fourth = *s++;
                run = first & 3;
                while (run--) {
                    *d++ = *s++;
                }
                ref = d - 1 - (((first & 0x10) >> 4 << 16) + (second << 8) + third);
                run = ((first & 0x0C) >> 2 << 8) + fourth + 5 - 1;
                do {
                    *d++ = *ref++;
                } while (run--);
                continue;
            }
            run = ((first & 0x1F) << 2) + 4;
            if (run <= 112) {
                while (run--) {
                    *d++ = *s++;
                }
                continue;
            }
            run = first & 3;
            while (run--) {
                *d++ = *s++;
            }
            break;
        }
    }
    return ulen;
}
#endif
