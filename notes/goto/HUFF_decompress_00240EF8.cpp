// HUFF_decompress (0x240EF8), util/huffread: SSX 3 form with one goto, 99.98%; only three spill slots differ (w16).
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

                goto nextloop;

                /* quick 8 fetch */

                do
                {

                    *qd++ = quickcodeptr[bits>>24];
                    GET16BITS();
                    bits = bitsunshifted<<(16-bitsleft);

                    /* quick 8 decode */

                    nextloop:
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

                } while (bitsleft>=0); /* would fetching 16 bits do it? */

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
