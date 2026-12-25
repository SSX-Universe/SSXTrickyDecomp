#include "common.h"
#include "huff.h"
#include "memfill.h"
#include <string.h>

// EA Canada's Huffman codec, the decoder half (hufread.c, codex 1.03 by Frank Barchard). A later version is in the
// C&C Generals source release (Compression/EAC/huffdecode.cpp, huffabout.cpp).
// Repeated stores and assignments are EA's own.

// The codex information block (the older, version 100 layout: 0x84 bytes).
struct CODEXABOUT {
    /* 0x00 */ int signature;
    /* 0x04 */ int size;
    /* 0x08 */ int version;
    /* 0x0C */ unsigned int decode : 1;
    unsigned int encode : 1;
    unsigned int flag2 : 1;
    unsigned int flag3 : 1;
    unsigned int size32 : 1;
    unsigned int pad : 27;
    /* 0x10 */ int Unknown10;
    /* 0x14 */ int Unknown14;
    /* 0x18 */ int Unknown18;
    /* 0x1C */ int Unknown1C;
    /* 0x20 */ int Unknown20;
    /* 0x24 */ char authorstr[0x20];
    /* 0x44 */ char versionstr[8];
    /* 0x4C */ char shorttypestr[8];
    /* 0x54 */ char longtypestr[16];
    /* 0x64 */ char formatstr[0x20];
};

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
    if ((int)bits<0)\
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
            while ((int)bits>=0);\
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

/* note:  requires 'amt' be a multiple of 16 */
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

INCLUDE_ASM("util/huffread", HUFF_decompress__FPUcT0);
#ifdef SKIP_ASM
// Unpacks a 30fb to 35fb file and returns the unpacked size.
int HUFF_decompress(unsigned char* packbuf, unsigned char* unpackbuf)
{
    unsigned int type;
    unsigned char clue;
    int ulen;
    unsigned int cmp;
    int bitnum=0;
    int cluelen=0;
    unsigned char *qs;
    unsigned char *qd;
    unsigned int bits;
    unsigned int bitsunshifted=0;
    int numbits;
    int bitsleft;
    unsigned int v;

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

            bitsleft = -16; /* init bit stream */
            bits = 0;
            SQrefill();

            SQgetbits(type, 16);

            /* (skip nothing for 0x30fb) */
            if (type&0x100) { /* skip ulen */
                SQgetbits(v, 8);
                SQgetbits(v, 16);
            }
            type &= ~0x100;

            SQgetbits(v, 8); /* unpack len */
            SQgetbits(ulen, 16);
            ulen |= (v<<16);

            {
                {
                    int numchars;

                    {
                        unsigned int basecmp;

                        {
                            unsigned int t;
                            SQgetbits(t, 8); /* clue byte */
                            clue = (unsigned char)t;
                        }

                        numchars = 0;
                        numbits = 1;
                        basecmp = (unsigned int) 0;

                        /* decode bitnums */

                        do
                        {
                            basecmp <<= 1;
                            deltatbl[numbits] = basecmp-numchars;

                            SQgetnum(bitnum); /* # of codes of n bits */
                            bitnumtbl[numbits] = bitnum;

                            numchars += bitnum;
                            basecmp += bitnum;

                            cmp = 0;
                            if (bitnum) { /* left justify cmp */
                                cmp = (basecmp << (16-numbits) & 0xffff);
                            }

                            cmptbl[numbits++] = cmp;

                        }
                        while (!bitnum || cmp); /* n+1 bits in cmp? */
                    }
                    cmptbl[numbits-1] = 0xffffffff; /* force match on most bits */

                    mostbits = numbits-1;

                    /* decode leapfrog code table */

                    {
                        signed char leap[256];
                        unsigned char nextchar;

                        SQmemset(leap, 0, 256);
                        nextchar = (unsigned char) -1;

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

                /****************************************************************/
                /*  Make fast 8 tables                                          */
                /****************************************************************/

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
                                nextlen = 96; /* will force out of main loop */
                            }
                            for (i=0; i<numbitentries; ++i) {
                                *quickcodeptr++ = (unsigned char) nextcode;
                                *quicklenptr++ = (unsigned char) nextlen;
                            }
                        }
                    }
                }
            }

            /****************************************************************/
            /*  Main decoder                                                */
            /****************************************************************/

            for (;;) {
                unsigned char *quickcodeptr = quickcodetbl;
                unsigned char *quicklenptr = quicklentbl;

                for (;;) {
                    /* quick 8 decode */

                    numbits = quicklenptr[bits>>24];
                    bitsleft -= numbits;

                    if (bitsleft>=0) {
                        do
                        {
                            *qd++ = quickcodeptr[bits>>24];
                            bits <<= numbits;

                            numbits = quicklenptr[bits>>24];
                            bitsleft -= numbits;
                            if (bitsleft<0) break;
                            *qd++ = quickcodeptr[bits>>24];
                            bits <<= numbits;

                            numbits = quicklenptr[bits>>24];
                            bitsleft -= numbits;
                            if (bitsleft<0) break;
                            *qd++ = quickcodeptr[bits>>24];
                            bits <<= numbits;

                            numbits = quicklenptr[bits>>24];
                            bitsleft -= numbits;
                            if (bitsleft<0) break;
                            *qd++ = quickcodeptr[bits>>24];
                            bits <<= numbits;

                            numbits = quicklenptr[bits>>24];
                            bitsleft -= numbits;

                        } while (bitsleft>=0);
                    }
                    bitsleft += 16;
                    if (bitsleft<0) break; /* would fetching 16 bits do it? */

                    /* quick 8 fetch */

                    *qd++ = quickcodeptr[bits>>24];
                    GET16BITS();
                    bits = bitsunshifted<<(16-bitsleft);
                }

                bitsleft = bitsleft-16+numbits; /* back to normal */

                /****************************************************************/
                /*  16 bit decoder                                              */
                /****************************************************************/

                {
                    unsigned char code;

                    if (numbits!=96) {
                        cmp = (unsigned int) (bits>>16); /* 16 bit left justified compare */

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

                    code = codetbl[cmp-deltatbl[numbits]]; /* the code */

                    if (code!=clue && bitsleft>=0) {
                        *qd++ = code;
                        continue; /* back to the quick decoder */
                    }

                    if (bitsleft<0) {
                        GET16BITS();
                        bits = bitsunshifted<<-bitsleft;
                        bitsleft += 16;
                    }

                    if (code!=clue) {
                        *qd++ = code;
                        continue; /* back to the quick decoder */
                    }

                    /* handle clue */

                    {
                        int runlen=0;
                        unsigned char *d=qd;
                        unsigned char *dest;

                        SQgetnum(runlen);
                        if (runlen) { /* runlength sequence */
                            dest = d+runlen;
                            code = *(d-1);
                            do
                            {
                                *d++ = code;
                            } while (d<dest);

                            qd = d;
                            continue; /* back to the quick decoder */
                        }
                    }

                    SQgetbits(v, 1); /* End Of File */
                    if (v) {
                        break;
                    }

                    {
                        unsigned int t;
                        SQgetbits(t, 8); /* explicite byte */
                        code = (unsigned char)t;
                    }
                    *qd++ = code;
                    continue; /* back to the quick decoder */
                }

            }

            /****************************************************************/
            /*  Undelta                                                     */
            /****************************************************************/

            {
                int i;
                int nextchar;

                if (type==0x32fb) { /* deltaed? */
                    i = 0;
                    qd = unpackbuf;
                    while (qd<unpackbuf+ulen) {
                        i += (int) *qd;
                        *qd++ = (unsigned char) i;
                    }
                } else if (type==0x34fb) { /* accelerated? */

                    i = 0;
                    nextchar = 0;
                    qd = unpackbuf;
                    while (qd<unpackbuf+ulen) {
                        i += (int) *qd;
                        nextchar += i;
                        *qd++ = (unsigned char) nextchar;
                    }
                }
            }
        }
    }
    return(ulen);
}
#endif

INCLUDE_ASM("util/huffread", HUFF_about);
#ifdef SKIP_ASM
// Nothing in the game reads the description, so the members without a string have no known meaning.
CODEXABOUT* HUFF_about()
{
    CODEXABOUT* info = static_cast<CODEXABOUT*>(MEM_allocsize(sizeof(CODEXABOUT)));
    if (info) {
        memset(info, 0, sizeof(CODEXABOUT));
        info->signature = 'HUFF';
        info->size = sizeof(CODEXABOUT);
        info->version = 100;
        info->decode = 1;
        info->encode = 1;
        info->flag2 = 1;
        info->flag3 = 1;
        info->size32 = 0;
        info->Unknown14 = 0;
        info->Unknown18 = 0;
        info->Unknown1C = 1;
        info->Unknown20 = 0;
        strcpy(info->authorstr, "FrANK G. Barchard");
        strcpy(info->versionstr, "1.03");
        strcpy(info->shorttypestr, "huf");
        strcpy(info->longtypestr, "Huffman");
        strcpy(info->formatstr, "Huffman RLE");
    }
    return info;
}
#endif

INCLUDE_ASM("util/huffread", ggetm__FPCvi);
#ifdef SKIP_ASM
// Reads a big-endian number of the given byte count.
unsigned int ggetm(const void* src, int bytes)
{
    const unsigned char* s = static_cast<const unsigned char*>(src);
    unsigned int value = 0;
    while (bytes--) {
        value = (value << 8) + *s++;
    }
    return value;
}
#endif

INCLUDE_ASM("util/huffread", HUFF_is);
#ifdef SKIP_ASM
int HUFF_is(const void* compresseddata)
{
    int ok = 0;
    if (ggetm(compresseddata, 2) == 0x30fb || ggetm(compresseddata, 2) == 0x31fb ||
        ggetm(compresseddata, 2) == 0x32fb || ggetm(compresseddata, 2) == 0x33fb ||
        ggetm(compresseddata, 2) == 0x34fb || ggetm(compresseddata, 2) == 0x35fb) {
        ok = 100;
    }
    return ok;
}
#endif

INCLUDE_ASM("util/huffread", HUFF_size);
#ifdef SKIP_ASM
// The unpacked size. In the types with bit 0x100 the size of the packed data stands before it.
int HUFF_size(const void* compresseddata)
{
    int len;
    int packtype = ggetm(compresseddata, 2);
    if (packtype & 0x100) { // 31fb 33fb 35fb
        len = ggetm(static_cast<const char*>(compresseddata) + 5, 3);
    } else { // 30fb 32fb 34fb
        len = ggetm(static_cast<const char*>(compresseddata) + 2, 3);
    }
    return len;
}
#endif

INCLUDE_ASM("util/huffread", HUFF_decode);
#ifdef SKIP_ASM
int HUFF_decode(const void* src, int unused, void* dst)
{
    return HUFF_decompress(static_cast<unsigned char*>(const_cast<void*>(src)), static_cast<unsigned char*>(dst));
}
#endif
