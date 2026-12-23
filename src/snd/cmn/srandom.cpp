#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/srandom", iSNDrandom__Fv);
#ifdef SKIP_ASM
// Six words added with carry, then a 6-word counter step.
unsigned int iSNDrandom()
{
    unsigned int result;
    unsigned int carry = 0;

    result = SNDIrandseed[5] + SNDIrandseed[4];
    if (result < SNDIrandseed[5] || result < SNDIrandseed[4]) {
        carry = 1;
    }
    SNDIrandseed[4] = result;
    result = result + SNDIrandseed[3] + carry;
    carry = result < SNDIrandseed[3];
    SNDIrandseed[3] = result;
    result = result + SNDIrandseed[2] + carry;
    carry = result < SNDIrandseed[2];
    SNDIrandseed[2] = result;
    result = result + SNDIrandseed[1] + carry;
    carry = result < SNDIrandseed[1];
    SNDIrandseed[1] = result;
    result = result + SNDIrandseed[0] + carry;
    SNDIrandseed[0] = result;
    if (++SNDIrandseed[5] == 0) {
        if (++SNDIrandseed[4] == 0) {
            if (++SNDIrandseed[3] == 0) {
                if (++SNDIrandseed[2] == 0) {
                    if (++SNDIrandseed[1] == 0) {
                        result = ++SNDIrandseed[0];
                    }
                }
            }
        }
    }
    return result;
}
#endif

// The unit's .data, at the end of the file (doc/data_sections.md).
unsigned int SNDIrandseed[6] = { 0xF22D0E56, 0x883126E9, 0xC624DD2F, 0x702C49C, 0x9E353F7D, 0x6FDF3B64 };
// Nothing refers to these.
int D_00351AB0[20] = { 0 };
