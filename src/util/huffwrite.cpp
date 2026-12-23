#include "common.h"
#include "huff.h"
#include "memfill.h"

// EA Canada's Huffman codec (the encoder half). The same code is in the C&C Generals source release
// (Compression/EAC/huffencode.cpp); this version takes (source, size, dest, opts) and allocates with operator new.
// Repeated stores and assignments are EA's own: SSX 3's copy of the file has them too.

struct HUFFMemStruct
{
    char *ptr;
    int len;
};

#define HUFFBIGNUM                    32000
#define HUFFTREESIZE                520
#define HUFFCODES                    256
#define HUFFMAXBITS                    16
#define HUFFREPTBL                    252

struct HuffEncodeContext
{
    char qleapcode[HUFFCODES];
    unsigned int count[768];
    unsigned int bitnum[HUFFMAXBITS+1];
    unsigned int repbits[HUFFREPTBL];
    unsigned int repbase[HUFFREPTBL];
    unsigned int tree_left[HUFFTREESIZE];
    unsigned int tree_right[HUFFTREESIZE];
    unsigned int bitsarray[HUFFCODES];
    unsigned int patternarray[HUFFCODES];
    unsigned int masks[17];
    unsigned int packbits;
    unsigned int workpattern;
    unsigned char *buffer;
    unsigned char *bufptr;
    int flen;
    unsigned int csum;
    unsigned int mostbits;
    unsigned int codes;
    unsigned int chainused;
    unsigned int clue;
    unsigned int dclue;
    unsigned int clues;
    unsigned int dclues;
    int mindelta;
    int maxdelta;
    unsigned int plen;
    unsigned int ulen;
    unsigned int sortptr[HUFFCODES];
};

INCLUDE_ASM("util/huffwrite", HUFF_deltabytes__FPUcT0i);
#ifdef SKIP_ASM
// Replaces each byte by its difference from the previous one (the first is kept as is).
void HUFF_deltabytes(unsigned char* src, unsigned char* dst, int len)
{
    unsigned char* end = src + len;
    int prev = 0;
    while (src < end) {
        int c = *src++;
        *dst++ = c - prev;
        prev = c;
    }
}
#endif

INCLUDE_ASM("util/huffwrite", HUFF_writebits__FP17HuffEncodeContextP13HUFFMemStructUiUi);
#ifdef SKIP_ASM
void HUFF_writebits(HuffEncodeContext* EC, HUFFMemStruct* dest, unsigned int bitpattern, unsigned int len)
{
    if (len > 16) {
        HUFF_writebits(EC, dest, (unsigned int) (bitpattern>>16), len-16);
        HUFF_writebits(EC, dest, (unsigned int) bitpattern, 16);
    } else {
        EC->packbits += len;
        EC->workpattern += (bitpattern & EC->masks[len]) << (24-EC->packbits);
        while (EC->packbits > 7) {
            *(dest->ptr+dest->len) = (unsigned char) (EC->workpattern >> 16);
            ++dest->len;

            EC->workpattern = EC->workpattern << 8;
            EC->packbits -= 8;
            ++EC->plen;
        }
    }
}
#endif

INCLUDE_ASM("util/huffwrite", HUFF_treechase__FP17HuffEncodeContextUiUi);
#ifdef SKIP_ASM
void HUFF_treechase(HuffEncodeContext* EC, unsigned int node, unsigned int bits)
{
    if (node < HUFFCODES) {
        EC->bitsarray[node] = bits;
    } else {
        HUFF_treechase(EC, EC->tree_left[node], bits+1);
        HUFF_treechase(EC, EC->tree_right[node], bits+1);
    }
}
#endif

INCLUDE_ASM("util/huffwrite", HUFF_maketree__FP17HuffEncodeContext);
#ifdef SKIP_ASM
void HUFF_maketree(HuffEncodeContext* EC)
{
    unsigned int i, i1;
    unsigned int ptr1;
    unsigned int val1, val2;

    unsigned int ptr2, nodes;

    unsigned int list_count[HUFFCODES+2];
    unsigned int list_ptr[HUFFCODES+2];

    /* initialize tree */

    nodes = HUFFCODES;
    i1 = 0;
    list_count[i1++] = 0;
    for (i=0; i<HUFFCODES; ++i) {
        EC->bitsarray[i] = 99;
        if (EC->count[i]) {
            list_count[i1] = (unsigned int) EC->count[i];
            list_ptr[i1++] = i;
        }
    }
    EC->codes = i1-1;

    /* make tree */

    if (i1>2) {
        while (i1>2) {
            /* get 2 smallest node counts */

            i = i1;
            val1 = list_count[--i]; /* initialize 2 values */
            ptr1 = i;
            val2 = list_count[--i];
            ptr2 = i;
            if (val1 < val2) {
                val2 = val1;
                ptr2 = ptr1;
                val1 = list_count[i];
                ptr1 = i;
            }

            while (i) {
                --i;
                while (list_count[i] > val1) {
                    --i;
                }

                if (i) {
                    val1 = list_count[i];
                    ptr1 = i;
                    if (val1 <= val2) {
                        val1 = val2;
                        ptr1 = ptr2;
                        val2 = list_count[i];
                        ptr2 = i;
                    }
                }
            }

            EC->tree_left[nodes] = list_ptr[ptr1];
            EC->tree_right[nodes] = list_ptr[ptr2];
            list_count[ptr1] = val1 + val2;
            list_ptr[ptr1] = nodes;
            list_count[ptr2] = list_count[--i1];
            list_ptr[ptr2] = list_ptr[i1];
            ++nodes;
        }

        /* traverse tree */

        HUFF_treechase(EC, nodes-1, 0);
    } else {
        /* traverse tree */

        HUFF_treechase(EC, list_ptr[EC->codes], 1);
    }
}
#endif

INCLUDE_ASM("util/huffwrite", HUFF_minrep__FP17HuffEncodeContextUiUi);
#ifdef SKIP_ASM
int HUFF_minrep(HuffEncodeContext* EC, unsigned int remaining, unsigned int r)
{
    int min, min1, use, newremaining;

    if (r) {
        min = HUFF_minrep(EC, remaining, r-1);
        if (EC->count[EC->clue+r]) {
            use = remaining/r;
            newremaining = remaining-(use*r);
            min1 = HUFF_minrep(EC, newremaining, r-1)+EC->bitsarray[EC->clue+r]*use;
            if (min1<min) {
                min = min1;
            }
        }
    } else {
        min = 0;
        if (remaining) {
            min = 20;
            if (remaining<HUFFREPTBL) {
                min = EC->bitsarray[EC->clue]+3+EC->repbits[remaining]*2;
            }
        }
    }
    return(min);
}
#endif

INCLUDE_ASM("util/huffwrite", HUFF_writenum__FP17HuffEncodeContextP13HUFFMemStructUi);
#ifdef SKIP_ASM
void HUFF_writenum(HuffEncodeContext* EC, HUFFMemStruct* dest, unsigned int num)
{
    unsigned int dphuf;
    unsigned int dbase;

    if (num<HUFFREPTBL) {
        dphuf = EC->repbits[(unsigned int) num];
        dbase = (unsigned int) EC->repbase[(unsigned int) num];
    } else {
        if (num<508) {
            dphuf = 6;
            dbase = 252;
        } else if (num<1020) {
            dphuf = 7;
            dbase = 508;
        } else if (num<2044) {
            dphuf = 8;
            dbase = 1020;
        } else if (num<4092) {
            dphuf = 9;
            dbase = 2044;
        } else if (num<8188) {
            dphuf = 10;
            dbase = 4092;
        } else if (num<16380) {
            dphuf = 11;
            dbase = 8188;
        } else if (num<32764) {
            dphuf = 12;
            dbase = 16380;
        } else if (num<65532) {
            dphuf = 13;
            dbase = 32764;
        } else if (num<131068) {
            dphuf = 14;
            dbase = 65532;
        } else if (num<262140) {
            dphuf = 15;
            dbase = 131068;
        } else if (num<524288) {
            dphuf = 16;
            dbase = 262140;
        } else if (num<1048576) {
            dphuf = 17;
            dbase = 524288;
        } else {
            dphuf = 18;
            dbase = 1048576;
        }
    }
    HUFF_writebits(EC, dest, (unsigned int) 0x00000001, dphuf+1);
    HUFF_writebits(EC, dest, (unsigned int) (num - dbase), dphuf+2);
}
#endif

INCLUDE_ASM("util/huffwrite", HUFF_writeexp__FP17HuffEncodeContextP13HUFFMemStructUi);
#ifdef SKIP_ASM
void HUFF_writeexp(HuffEncodeContext* EC, HUFFMemStruct* dest, unsigned int code)
{
    HUFF_writebits(EC, dest, EC->patternarray[EC->clue], EC->bitsarray[EC->clue]);
    HUFF_writenum(EC, dest, 0);
    HUFF_writebits(EC, dest, (unsigned int) code, 9);
}
#endif

INCLUDE_ASM("util/huffwrite", HUFF_writecode__FP17HuffEncodeContextP13HUFFMemStructUi);
#ifdef SKIP_ASM
void HUFF_writecode(HuffEncodeContext* EC, HUFFMemStruct* dest, unsigned int code)
{
    if (code==EC->clue) {
        HUFF_writeexp(EC, dest, code);
    } else {
        HUFF_writebits(EC, dest, EC->patternarray[code], EC->bitsarray[code]);
    }
}
#endif

INCLUDE_ASM("util/huffwrite", HUFF_init__FP17HuffEncodeContext);
#ifdef SKIP_ASM
void HUFF_init(HuffEncodeContext* EC)
{
    unsigned int i;

    /* precalculate repeat field lengths */

    i = 0;
    while (i<4) {
        EC->repbits[i] = 0;
        EC->repbase[i++] = 0;
    }
    while (i<12) {
        EC->repbits[i] = 1;
        EC->repbase[i++] = 4;
    }
    while (i<28) {
        EC->repbits[i] = 2;
        EC->repbase[i++] = 12;
    }
    while (i<60) {
        EC->repbits[i] = 3;
        EC->repbase[i++] = 28;
    }
    while (i<124) {
        EC->repbits[i] = 4;
        EC->repbase[i++] = 60;
    }
    while (i<252) {
        EC->repbits[i] = 5;
        EC->repbase[i++] = 124;
    }
}
#endif

INCLUDE_ASM("util/huffwrite", HUFF_analysis__FP17HuffEncodeContextUiUi);
#ifdef SKIP_ASM
void HUFF_analysis(HuffEncodeContext* EC, unsigned int opt, unsigned int chainsaw)
{
    unsigned char *bptr1;
    unsigned char *bptr2;
    unsigned int i;
    unsigned int i1;
    unsigned int i2=0;
    unsigned int i3;

    unsigned int thres=0;
    int di;
    unsigned int pattern;
    unsigned int rep1;
    unsigned int repn;
    unsigned int ncode;
    unsigned int irep;
    unsigned int remaining;

    unsigned int count2[HUFFCODES];
    unsigned int dcount[HUFFCODES];

    /* count file (pass 1) */

    for (i=0; i<768; ++i) {
        EC->count[i] = 0;
    }

    bptr1 = EC->buffer;
    i1 = 256;
    i3 = 0;
    while (bptr1<EC->bufptr) {
        i = (unsigned int) *bptr1++;
        i3 = i3 + i;
        if (i == i1) {
            i2 = 0;
            bptr2 = bptr1+30000;
            if (bptr2>(EC->bufptr)) {
                bptr2 = EC->bufptr;
            }

            while ((i == i1) && (bptr1 < bptr2)) {
                ++i2;
                i = (unsigned int) *bptr1++;
                i3 = i3 + i;
            }

            if (i2 < 255) {
                ++EC->count[512+i2];
            } else {
                ++EC->count[512];
            }
        }
        ++EC->count[i];
        ++EC->count[((i+256-i1)&255)+256];
        i1 = i;
    }
    EC->csum = i3;
    if (!EC->count[512]) {
        ++EC->count[512];
    }

    /* find clue bytes */

    EC->clues = 0;
    EC->dclues = 0;
    i3 = 0;
    for (i=0;i<HUFFCODES; ++i) {
        i1 = i;
        i2 = 0;
        if (EC->count[i]<EC->count[i3]) {
            i3 = i;
        }
        while (!EC->count[i] && (i<256)) {
            ++i2;
            ++i;
        }
        if (i2 >= EC->dclues) {
            EC->dclue = i1;
            EC->dclues = i2;
            if (EC->dclues >= EC->clues) {
                EC->dclue = EC->clue;
                EC->dclues = EC->clues;
                EC->clue = i1;
                EC->clues = i2;
            }
        }
    }

    /* force a clue byte */

    if (opt & 32) {
        if (!EC->clues) {
            EC->clues = 1;
            EC->clue = i3;
        }
    }

    /* disable & split clue bytes */

    if ((~opt) & 2) {
        if (EC->clues>1) {
            EC->clues = 1;
        }
        if ((~opt) & 1) {
            EC->clues = 0;
        }
    }
    if ((~opt) & 4) {
        EC->dclues = 0;
    } else {
        if (EC->dclues > 10) {
            i1 = EC->clue;
            i2 = EC->clues;
            EC->clue = EC->dclue;
            EC->clues = EC->dclues;
            EC->dclue = i1;
            EC->dclues = i2;
        }

        if ((EC->clues*4) < EC->dclues) {
            EC->clues = EC->dclues/4;
            EC->dclues = EC->dclues-EC->clues;
            EC->clue = EC->dclue+EC->dclues;
        }
    }

    /* copy delta clue bytes */

    if (EC->dclues) {
        EC->mindelta = -((int)EC->dclues/2);
        EC->maxdelta = EC->dclues+EC->mindelta;
        thres = (int) (EC->ulen/25);

        for (i=1;i<=(unsigned int)EC->maxdelta;++i) {
            if (EC->count[256+i] > thres) {
                EC->count[EC->dclue+(i-1)*2] = EC->count[256+i];
            }
        }
        for (i=1;i<=(unsigned int)(-EC->mindelta);++i) {
            if (EC->count[512-i] > thres) {
                EC->count[EC->dclue+(i-1)*2+1] = EC->count[512-i];
            }
        }

        /* adjust delta clues */

        for (i=0, i2=0;i<EC->dclues;++i) {
            if (EC->count[EC->dclue+i]) {
                i2 = i;
            }
        }
        di = EC->dclues-i2-1;
        EC->dclues -= di;
        if (EC->clue == (EC->dclue+EC->dclues+di)) {
            EC->clue -= di;
            EC->clues += di;
        }
        EC->mindelta = -((int)EC->dclues/2);
        EC->maxdelta = EC->dclues+EC->mindelta;
    }

    /* copy rep clue bytes */

    if (EC->clues) {
        for (i=0;i<EC->clues;++i) {
            EC->count[EC->clue+i] = EC->count[512+i];
        }
    }

    /* make a first approximation tree */

    HUFF_maketree(EC);

    /* remove implied rep clues */

    if (EC->clues>1) {
        for (i=1; i<EC->clues; ++i) {
            i1 = i-1;
            if (i1>8) {
                i1 = 8;
            }
            if (EC->count[EC->clue+i]) {
                i1 = HUFF_minrep(EC, i, i1);
                if ((i1 <= EC->bitsarray[EC->clue+i]) || (EC->count[EC->clue+i]*(i1-EC->bitsarray[EC->clue+i])<(i/2))) {
                    EC->count[EC->clue+i] = 0;
                }
            }
        }
    }

    /* count file (pass 2) */

    for (i=0; i<HUFFCODES; ++i) {
        count2[i] = EC->count[i];
        dcount[i] = 0;
        EC->count[i] = 0;
        EC->count[256+i] = 0;
        EC->count[512+i] = 0;
    }

    i = 1;
    i1 = 256;
    bptr1 = EC->buffer;
    while (bptr1<EC->bufptr) {
        i = (unsigned int) *bptr1++;
        if (i == i1) {
            i2 = 0;
            bptr2 = bptr1+30000;
            if (bptr2>(EC->bufptr)) {
                bptr2 = EC->bufptr;
            }

            while ((i == i1) && (bptr1 < bptr2)) {
                i = (unsigned int) *bptr1++;
                ++i2;
            }

            repn = HUFFBIGNUM;
            irep = HUFFBIGNUM;
            ncode = i2*EC->bitsarray[i1];
            if (EC->clues) {
                if (count2[EC->clue]) {
                    repn = 20;
                    if (i2 < HUFFREPTBL) {
                        repn = EC->bitsarray[EC->clue]+3+EC->repbits[i2]*2;
                    }
                }
                if (EC->clues>1) {
                    remaining = i2;
                    irep = 0;
                    i3=EC->clues-1;
                    while (i3) {
                        if (count2[EC->clue+i3]) {
                            rep1 = remaining/i3;
                            irep = irep+rep1*EC->bitsarray[EC->clue+i3];
                            remaining = remaining-rep1*i3;
                        }
                        --i3;
                    }
                    if (remaining) {
                        irep=HUFFBIGNUM;
                    }
                }
            }

            if ((ncode<=repn) && (ncode<=irep)) {
                EC->count[i1] += i2;
            } else {
                if (repn < irep) {
                    ++EC->count[EC->clue];
                } else {
                    remaining = i2;
                    irep = 0;
                    i3=EC->clues-1;
                    while (i3) {
                        if (count2[EC->clue+i3]) {
                            rep1 = remaining/i3;
                            irep = irep+rep1*EC->bitsarray[EC->clue+i3];
                            remaining = remaining-rep1*i3;
                            EC->count[EC->clue+i3] += rep1;
                        }
                        --i3;
                    }
                }
            }
        }
        if (EC->dclues) {
            i3 = 0;
            di = i-i1;
            if (di <= EC->maxdelta) {
                if (di >= EC->mindelta) {
                    di = (i-i1-1)*2+EC->dclue;
                    if (i<i1) {
                        di = (i1-i-1)*2+EC->dclue+1;
                    }
                    if (count2[di]>thres) {
                        if (count2[i]<4) {
                            ++i3;
                        }
                        if (EC->bitsarray[di] < EC->bitsarray[i]) {
                            ++i3;
                        }
                        if (EC->bitsarray[di] == EC->bitsarray[i]) {
                            if (EC->count[di] > EC->count[i]) {
                                ++i3;
                            }
                        }
                    }
                }
            }
            if (i3) {
                ++EC->count[di];
            } else {
                ++EC->count[i];
            }
        } else {
            ++EC->count[i];
        }
        i1 = i;
    }

    /* force a clue byte */

    if (opt & 32) {
        ++EC->count[EC->clue];
    }

    /* make a second approximation tree */

    HUFF_maketree(EC);

    /* chainsaw IV branch clipping algorithm */

    /* - maintains perfect tree

    - find intest code
    - find intest branch thats shorter than maximum bits
    - graft one branch to the shorter branch
    - shorten the other code by 1
    */

    EC->chainused = 0;
    i1 = 99;
    while (i1>chainsaw) {
        i1 = 0;
        for (i=0; i<HUFFCODES; ++i) /* find intest code */ {
            if (EC->count[i]) {
                if (EC->bitsarray[i]>=i1) {
                    i3 = i2;
                    i2 = i;
                    i1 = EC->bitsarray[i];
                }
            }
        }

        if (i1>chainsaw) {
            i1 = 0;
            while (i1<HUFFCODES) {
                if (EC->count[i1]) {
                    if (EC->bitsarray[i1]<chainsaw) {
                        break;
                    }
                }
                ++i1;
            }
            for (i=i1; i<HUFFCODES; ++i) /* find code to graft to */ {
                if (EC->count[i]) {
                    if ((EC->bitsarray[i]<chainsaw) && (EC->bitsarray[i]>EC->bitsarray[i1])) {
                        i1 = i;
                    }
                }
            }

            i = EC->bitsarray[i1]+1; /* graft to short code */
            EC->bitsarray[i1] = i;
            EC->bitsarray[i2] = i;
            EC->bitsarray[i3] = EC->bitsarray[i3]-1; /* shorten other code by 1 */

            EC->chainused = chainsaw;
            i1 = 99;
        }
    }

    /* if huffman inhibited make all codes 8 bits */

    if ((~opt) & 8) {
        i1 = 8;
        for (i=0; i<HUFFCODES; ++i) {
            EC->bitsarray[i] = i1;
        }
    }

    /* count bitnums */

    for (i=0; i<=HUFFMAXBITS; ++i) {
        EC->bitnum[i] = 0;
    }
    for (i=0; i<HUFFCODES; ++i) {
        if (EC->bitsarray[i]<=HUFFMAXBITS) {
            ++EC->bitnum[EC->bitsarray[i]];
        }
    }

    /* sort codes */

    i=0;
    i3=0;
    for (i2=1; i2<=HUFFMAXBITS; ++i2) {
        if (EC->bitnum[i2]) {
            for (i1=0; i1<HUFFCODES; ++i1) {
                if (EC->bitsarray[i1] == i2) {
                    EC->sortptr[i++] = i1;
                }
            }
            i3 = i2;
        }
    }
    EC->mostbits = i3;

    /* assign bit patterns */

    pattern = 0;
    i2 = 0;
    for (i=0; i<EC->codes; ++i) {
        i1 = EC->sortptr[i];
        while (i2 < EC->bitsarray[i1]) {
            ++i2;
            pattern = pattern << 1;
        }
        EC->patternarray[i1] = pattern;
        ++pattern;
    }
}
#endif

INCLUDE_ASM("util/huffwrite", HUFF_pack__FP17HuffEncodeContextP13HUFFMemStructUi);
#ifdef SKIP_ASM
// 99.9%, see doc/problematic_functions.md
void HUFF_pack(HuffEncodeContext* EC, HUFFMemStruct* dest, unsigned int opt)
{
    unsigned char *bptr1;
    unsigned char *bptr2;
    unsigned int i;
    unsigned int i1;
    unsigned int i2;
    unsigned int i3;
    int uptype;
    unsigned int ibits, rladjust;
    int di;
    unsigned int rep1, repn, ncode, irep, remaining, curpc;

    /* write header */

    curpc = 0;

    uptype = 38;
    rladjust = 1;
    if (uptype==38) {
        if (uptype==34) {
            HUFF_writenum(EC, dest, (unsigned int) EC->ulen);

            ibits = 0;
            if ((opt & 16) && (!EC->chainused)) {
                ibits = 1;
            }

            i = 0; /* write options field */
            if (EC->clues) {
                i = 1;
            }
            if (ibits) {
                i += 2;
            }
            if (EC->dclues) {
                i += 4;
            }
            HUFF_writenum(EC, dest, (unsigned int) i);

            if (EC->clues) {
                HUFF_writenum(EC, dest, (unsigned int) EC->clue);
                HUFF_writenum(EC, dest, (unsigned int) EC->clues);
            }
            if (EC->dclues) {
                HUFF_writenum(EC, dest, (unsigned int) EC->dclue);
                HUFF_writenum(EC, dest, (unsigned int) EC->dclues);
            }

            if (!ibits) {
                HUFF_writenum(EC, dest, (unsigned int) EC->mostbits);
            }
        } else {
            HUFF_writebits(EC, dest, (unsigned int) EC->clue, 8); /* clue */
            rladjust = 0;
        }

        for (i=1; i <= EC->mostbits; ++i) {
            HUFF_writenum(EC, dest, (unsigned int) EC->bitnum[i]);
        }

        for (i=0; i<HUFFCODES; ++i) {
            EC->qleapcode[i] = 0;
        }

        i = 0;
        i2 = 255;
        while (i<EC->codes) {
            i1 = EC->sortptr[i];

            /* calculate leapfrog delta */

            di = -1;
            do
            {
                i2 = (i2+1)&255;
                if (!EC->qleapcode[i2]) {
                    ++di;
                }
            } while (i1!=i2);
            EC->qleapcode[i2] = 1;
            HUFF_writenum(EC, dest, (unsigned int) di);
            ++i;
        }
    }
    if (!EC->clues) {
        EC->clue = HUFFBIGNUM;
    }

    /* write packed file */

    i1 = 256;
    bptr1 = EC->buffer;
    while (bptr1<EC->bufptr) {
        i = (unsigned int) *bptr1++;

        if (i == i1) {
            i2 = 0;
            bptr2 = bptr1+30000;
            if (bptr2>(EC->bufptr)) {
                bptr2 = EC->bufptr;
            }

            while ((i == i1) && (bptr1 < bptr2)) {
                i = (unsigned int) *bptr1++;
                ++i2;
            }

            repn = HUFFBIGNUM;
            irep = HUFFBIGNUM;
            ncode = i2*EC->bitsarray[i1];
            if (EC->clues) {
                if (EC->count[EC->clue]) {
                    repn = 20;
                    if (i2 < HUFFREPTBL) {
                        repn = EC->bitsarray[EC->clue]+3+EC->repbits[i2]*2;
                    }
                }
                if (EC->clues>1) {
                    remaining = i2;
                    irep = 0;
                    i3=EC->clues-1;
                    while (i3) {
                        if (EC->count[EC->clue+i3]) {
                            rep1 = remaining/i3;
                            irep = irep+rep1*EC->bitsarray[EC->clue+i3];
                            remaining = remaining-rep1*i3;
                        }
                        --i3;
                    }
                    if (remaining) {
                        irep = HUFFBIGNUM;
                    }
                }
            }

            if ((ncode<=repn) && (ncode<=irep)) {
                while (i2--) {
                    HUFF_writecode(EC, dest, i1);
                }
            } else {
                if (repn < irep) {
                    HUFF_writebits(EC, dest, EC->patternarray[EC->clue], EC->bitsarray[EC->clue]);
                    HUFF_writenum(EC, dest, (unsigned int) (i2-rladjust));
                } else {
                    remaining = i2;
                    irep = 0;
                    i3=EC->clues-1;
                    while (i3) {
                        if (EC->count[EC->clue+i3]) {
                            rep1 = remaining/i3;
                            irep = irep+rep1*EC->bitsarray[EC->clue+i3];
                            remaining = remaining-rep1*i3;
                            while (rep1--) {
                                HUFF_writecode(EC, dest, EC->clue+i3);
                            }
                        }
                        --i3;
                    }
                }
            }
        }
        i3 = 0;
        if (EC->dclues) {
            di = i-i1;
            if ((di <= EC->maxdelta) && (di >= EC->mindelta)) {
                di = (i-i1-1)*2+EC->dclue;
                if (i<i1) {
                    di = (i1-i-1)*2+EC->dclue+1;
                }
                if (EC->bitsarray[di] < EC->bitsarray[i]) {
                    HUFF_writebits(EC, dest, EC->patternarray[di], EC->bitsarray[di]);
                    ++i3;
                }
            }
        }
        i1 = i;
        if (!i3) {
            HUFF_writecode(EC, dest, i);
        }

        if (((int) bptr1- (int) EC->buffer) >= (int)(EC->plen+curpc)) {
            curpc = (int) bptr1 - (int) EC->buffer - EC->plen;
        }
    }

    /* write EOF ([clue] 0gn [10]) */

    HUFF_writebits(EC, dest, EC->patternarray[EC->clue], EC->bitsarray[EC->clue]);
    HUFF_writenum(EC, dest, 0);
    HUFF_writebits(EC, dest, (unsigned int) 2, 2);

    /* flush bits */

    HUFF_writebits(EC, dest, (unsigned int) 0, 7);

    curpc += 2;
}
#endif

INCLUDE_ASM("util/huffwrite", HUFF_packfile__FP17HuffEncodeContextP13HUFFMemStructT1ii);
#ifdef SKIP_ASM
int HUFF_packfile(HuffEncodeContext* EC, HUFFMemStruct* infile, HUFFMemStruct* outfile, int ulen, int deltaed)
{
    unsigned int i;
    unsigned int uptype=0;
    unsigned int chainsaw;
    unsigned int opt;

    /* set defaults */

    EC->packbits = 0;
    EC->workpattern = 0;
    chainsaw = 15;
    EC->masks[0] = 0;
    for (i=1;i<17;++i) {
        EC->masks[i] = (EC->masks[i-1] << 1) + 1;
    }

    /* initialize huffman vars */

    HUFF_init(EC);

    /* read in a source file */

    EC->buffer = (unsigned char *) (infile->ptr);
    EC->flen = infile->len;

    EC->ulen = EC->flen;
    EC->bufptr = EC->buffer + EC->flen;

    /* pack a file */

    outfile->ptr = outfile->ptr;
    outfile->len = 0;

    EC->packbits = 0;
    EC->workpattern = 0;
    EC->plen = 0;

    opt = 57 | 49;

    HUFF_analysis(EC, opt, chainsaw);

    /* write standard header stuff (type/signature/ulen/adjust) */

    // Only the 24-bit header (the Generals version also writes a 32-bit one for files over 16MB).
    /* simple fb6 header */

    if (ulen==infile->len) {
        if (deltaed==0) uptype = 0x30fb;
        else if (deltaed==1) uptype = 0x32fb;
        else if (deltaed==2) uptype = 0x34fb;
        HUFF_writebits(EC, outfile, (unsigned int) uptype, 16);
        HUFF_writebits(EC, outfile, (unsigned int) infile->len, 24);
    }

    /* composite fb4 header */

    else {
        if (deltaed==0) uptype = 0x31fb;
        else if (deltaed==1) uptype = 0x33fb;
        else if (deltaed==2) uptype = 0x35fb;
        HUFF_writebits(EC, outfile, (unsigned int) uptype, 16);
        HUFF_writebits(EC, outfile, (unsigned int) ulen, 24);
        HUFF_writebits(EC, outfile, (unsigned int) infile->len, 24);
    }

    HUFF_pack(EC, outfile, opt);

    return(outfile->len);
}
#endif

INCLUDE_ASM("util/huffwrite", HUFF_encode);
#ifdef SKIP_ASM
int HUFF_encode(const void* source, int sourcesize, void* compresseddata, int* opts)
{
    int plen = 0;
    HUFFMemStruct infile;
    HUFFMemStruct outfile;
    HuffEncodeContext* EC;
    unsigned char* deltabuf = 0;
    int opt = 0;
    if (opts) {
        opt = opts[0];
    }

    EC = static_cast<HuffEncodeContext*>(func_002CC958(sizeof(HuffEncodeContext)));
    if (EC) {
        switch (opt) {
            default:
            case 0:
            infile.ptr = (char*)source;
            break;
            case 1:
            deltabuf = static_cast<unsigned char*>(func_002CC958(sourcesize));
            HUFF_deltabytes((unsigned char*)source, deltabuf, sourcesize);
            infile.ptr = (char*)deltabuf;
            break;
            case 2:
            deltabuf = static_cast<unsigned char*>(func_002CC958(sourcesize));
            HUFF_deltabytes((unsigned char*)source, deltabuf, sourcesize);
            HUFF_deltabytes(deltabuf, deltabuf, sourcesize);
            infile.ptr = (char*)deltabuf;
            break;
        }

        infile.len = sourcesize;
        outfile.ptr = (char*)compresseddata;
        outfile.len = sourcesize;

        plen = HUFF_packfile(EC, &infile, &outfile, sourcesize, opt);

        if (deltabuf) {
            func_002CC980(deltabuf);
        }
        func_002CC980(EC);
    }
    return plen;
}
#endif
