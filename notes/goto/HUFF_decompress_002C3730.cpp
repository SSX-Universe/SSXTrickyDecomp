// HUFF_decompress (0x2C3730, w15), matching version: the goto enters the main decode loop in the middle, at the quick
// decode, so the first turn skips the 16-bit fetch at the loop's top.
#include "common.h"

#ifdef SKIP_ASM
#include "refpack.h"

// EA Canada's Huffman decoder (SSX 3's util/huffread.cpp, an older version here). The bit reader's macros are SSX 3's.
#define GET16BITS() \
    bitsunshifted =  qs[0] | (bitsunshifted << 8);\
    bitsunshifted =  qs[1] | (bitsunshifted << 8);\
    qs += 2;

#define SQrefill()\
    if (bitsleft<0)\
    {\
        GET16BITS() \
\
        bits = bitsunshifted<<(-bitsleft);\
        bitsleft += 16;\
    }

#define SQgetbits(v,n)\
    v = bits >> (32-(n));\
    bits <<= (n);\
    bitsleft -= (n);\
    SQrefill()

#define SQgetnum(v) \
    if (static_cast<int>(bits)<0)\
    {\
        SQgetbits(v,3);\
        v -= 4;\
    }\
    else\
    {\
        int             n;\
        unsigned int   v1;\
\
        if (bits>>16)\
        {\
            n=2;\
            do\
            {\
                bits <<= 1; \
                ++n;\
            }\
            while (static_cast<int>(bits)>=0);\
            bits <<= 1;\
            bitsleft -= (n-1);\
            SQrefill();\
        }\
        else\
        {\
            n=2;\
            do\
            {\
                ++n;\
                SQgetbits(v,1);\
            }\
            while (!v);\
        }\
        if (n>16)\
        {\
            SQgetbits(v,n-16);\
            SQgetbits(v1,16);\
            v = (v1|(v<<16))+(1<<n)-4;\
        }\
        else\
        {\
            SQgetbits(v,n);\
            v = (v+(1<<n)-4);\
        }\
    }

// note:  requires 'amt' be a multiple of 16
#define SQmemset(ptr, val, amt) \
{\
    int i = amt/16;\
    int intval = (val<<24)|(val<<16)|(val<<8)|val;\
    int* lptr = reinterpret_cast<int*>(ptr);\
\
    while (i)\
    {\
        lptr[0] = intval;\
        lptr[1] = intval;\
        lptr[2] = intval;\
        lptr[3] = intval;\
        lptr += 4;\
        --i;\
    }\
}\

#endif

INCLUDE_ASM("_Unknown/tu_002C3730", HUFF_decompress__FPCvPvi);
#ifdef SKIP_ASM
// Unpacks a 30fb to 35fb file, or one with 4-byte sizes (bit 15 of the type), and returns the unpacked size. The code
// tables are only read when tables is set; REAL__unpack always sets it.
int HUFF_decompress(const void* src, void* dest, int tables)
{
    unsigned int type;
    unsigned int clue = 0xffffffff;
    int ulen;
    unsigned int cmp;
    int bitnum=0;
    int cluelen=0;
    const unsigned char *qs;
    unsigned char *qd;
    unsigned int bits;
    unsigned int bitsunshifted=0;
    int numbits;
    int bitsleft;
    unsigned int v;

    const unsigned char* packbuf = static_cast<const unsigned char*>(src);
    unsigned char* unpackbuf = static_cast<unsigned char*>(dest);

    qs = packbuf;
    qd = unpackbuf;
    ulen = 0;

    if (qs) {
        {
            int mostbits;
            int i;
            int bitnumtbl[16];
            unsigned int deltatbl[16];
            unsigned int cmptbl[16];
            unsigned char codetbl[256];
            unsigned char quickcodetbl[256];
            unsigned char quicklentbl[256];

            bitsleft = -16; // init bit stream
            bits = 0;
            SQrefill();

            SQgetbits(type, 16);

            if (type & 0x8000) { // 4-byte sizes
                if (type & 0x100) { // skip the packed size
                    SQgetbits(v, 16);
                    SQgetbits(v, 16);
                }
                type &= ~0x100;

                SQgetbits(v, 16);
                SQgetbits(ulen, 16);
                ulen |= (v << 16);
            } else { // 3-byte sizes
                if (type & 0x100) {
                    SQgetbits(v, 8);
                    SQgetbits(v, 16);
                }
                type &= ~0x100;

                SQgetbits(v, 8);
                SQgetbits(ulen, 16);
                ulen |= (v << 16);
            }

            if (tables) {
                {
                    int numchars;

                    {
                        unsigned int basecmp;

                        {
                            SQgetbits(clue, 8); // clue byte
                        }

                        numchars = 0;
                        numbits = 1;
                        basecmp = 0;

                        // decode bitnums

                        do
                        {
                            basecmp <<= 1;
                            deltatbl[numbits] = basecmp-numchars;

                            SQgetnum(bitnum); // # of codes of n bits
                            bitnumtbl[numbits] = bitnum;

                            numchars += bitnum;
                            basecmp += bitnum;

                            cmp = 0;
                            if (bitnum) { // left justify cmp
                                cmp = (basecmp << (16-numbits) & 0xffff);
                            }

                            cmptbl[numbits++] = cmp;

                        }
                        while (!bitnum || cmp); // n+1 bits in cmp?
                    }
                    cmptbl[numbits-1] = 0xffffffff; // force match on most bits

                    mostbits = numbits-1;

                    // decode leapfrog code table

                    {
                        signed char leap[256];
                        unsigned char nextchar;

                        SQmemset(leap, 0, 256);
                        nextchar = 0xff;

                        for (i=0;i<numchars;++i) {
                            int leapdelta=0;

                            SQgetnum(leapdelta);
                            ++leapdelta;

                            do
                            {
                                ++nextchar;
                                if (!leap[nextchar]) {
                                    --leapdelta;
                                }
                            } while (leapdelta);

                            leap[nextchar] = 1;
                            codetbl[i] = nextchar;
                        }
                    }
                }

                // Make fast 8 tables

                SQmemset(quicklentbl, 64, 256);

                {
                    int bits;
                    int bitnum;
                    int numbitentries;
                    int nextcode;
                    int nextlen;
                    int i;
                    unsigned char *codeptr;
                    unsigned char *quickcodeptr;
                    unsigned char *quicklenptr;

                    codeptr = codetbl;
                    quickcodeptr = quickcodetbl;
                    quicklenptr = quicklentbl;

                    for (bits=1; bits<=mostbits; ++bits) {
                        bitnum = bitnumtbl[bits];
                        if (bits>=9) {
                            break;
                        }
                        numbitentries = 1<<(8-bits);

                        while (bitnum--) {
                            nextcode = *codeptr++;
                            nextlen = bits;
                            if (nextcode==clue) {
                                cluelen = bits;
                                nextlen = 96; // will force out of main loop
                            }
                            for (i=0; i<numbitentries; ++i) {
                                *quickcodeptr++ = nextcode;
                                *quicklenptr++ = nextlen;
                            }
                        }
                    }
                }
            }

                // Main decoder

            for (;;) {
                goto nextloop;

                // quick 8 fetch

                do
                {

                    *qd++ = quickcodetbl[bits>>24];
                    GET16BITS();
                    bits = bitsunshifted<<(16-bitsleft);

                    // quick 8 decode

                    nextloop:
                    numbits = quicklentbl[bits>>24];
                    bitsleft -= numbits;

                    if (bitsleft>=0) {
                        do
                        {
                            *qd++ = quickcodetbl[bits>>24];
                            bits <<= numbits;

                            numbits = quicklentbl[bits>>24];
                            bitsleft -= numbits;
                            if (bitsleft<0) break;
                            *qd++ = quickcodetbl[bits>>24];
                            bits <<= numbits;

                            numbits = quicklentbl[bits>>24];
                            bitsleft -= numbits;
                            if (bitsleft<0) break;
                            *qd++ = quickcodetbl[bits>>24];
                            bits <<= numbits;

                            numbits = quicklentbl[bits>>24];
                            bitsleft -= numbits;
                            if (bitsleft<0) break;
                            *qd++ = quickcodetbl[bits>>24];
                            bits <<= numbits;

                            numbits = quicklentbl[bits>>24];
                            bitsleft -= numbits;

                        } while (bitsleft>=0);
                    }
                    bitsleft += 16;

                } while (bitsleft>=0); // would fetching 16 bits do it?

                bitsleft = bitsleft-16+numbits; // back to normal

                // 16 bit decoder

                {
                    unsigned char code;

                    if (numbits!=96) {
                        cmp = bits>>16; // 16 bit left justified compare

                        numbits = 8;
                        do
                        {
                            ++numbits;
                        }
                        while (cmp>=cmptbl[numbits]);
                    } else {
                        numbits = cluelen;
                    }

                    cmp = bits >> (32-(numbits));
                    bits <<= (numbits);
                    bitsleft -= (numbits);

                    code = codetbl[cmp-deltatbl[numbits]]; // the code

                    if (code!=clue && bitsleft>=0) {
                        *qd++ = code;
                        continue; // back to the quick decoder
                    }

                    if (bitsleft<0) {
                        GET16BITS();
                        bits = bitsunshifted<<-bitsleft;
                        bitsleft += 16;
                    }

                    if (code!=clue) {
                        *qd++ = code;
                        continue; // back to the quick decoder
                    }

                    // handle clue

                    {
                        int runlen=0;
                        unsigned char *d=qd;
                        unsigned char *dest;

                        SQgetnum(runlen);
                        if (runlen) { // runlength sequence
                            dest = d+runlen;
                            code = *(d-1);
                            do
                            {
                                *d++ = code;
                            } while (d<dest);

                            qd = d;
                            continue; // back to the quick decoder
                        }
                    }

                    SQgetbits(v, 1); // End Of File
                    if (v) {
                        break;
                    }

                    SQgetbits(code, 8); // an explicit byte
                    *qd++ = code;
                    continue; // back to the quick decoder
                }

            }

                // Undelta

            {
                int i;
                int nextchar;

                if (type==0x32fb) { // deltaed?
                    i = 0;
                    qd = unpackbuf;
                    while (qd<unpackbuf+ulen) {
                        i += *qd;
                        *qd++ = i;
                    }
                } else if (type==0x34fb) { // accelerated?

                    i = 0;
                    nextchar = 0;
                    qd = unpackbuf;
                    while (qd<unpackbuf+ulen) {
                        i += *qd;
                        nextchar += i;
                        *qd++ = nextchar;
                    }
                }
            }
        }
    }
    return(ulen);
}
#endif
