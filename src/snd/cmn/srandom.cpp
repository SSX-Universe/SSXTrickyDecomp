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

    result = D_00351A98[5] + D_00351A98[4];
    if (result < D_00351A98[5] || result < D_00351A98[4]) {
        carry = 1;
    }
    D_00351A98[4] = result;
    result = result + D_00351A98[3] + carry;
    carry = result < D_00351A98[3];
    D_00351A98[3] = result;
    result = result + D_00351A98[2] + carry;
    carry = result < D_00351A98[2];
    D_00351A98[2] = result;
    result = result + D_00351A98[1] + carry;
    carry = result < D_00351A98[1];
    D_00351A98[1] = result;
    result = result + D_00351A98[0] + carry;
    D_00351A98[0] = result;
    if (++D_00351A98[5] == 0) {
        if (++D_00351A98[4] == 0) {
            if (++D_00351A98[3] == 0) {
                if (++D_00351A98[2] == 0) {
                    if (++D_00351A98[1] == 0) {
                        result = ++D_00351A98[0];
                    }
                }
            }
        }
    }
    return result;
}
#endif

// The unit's .data, at the end of the file (doc/data_sections.md).
unsigned int D_00351A98[6] = { 0xF22D0E56, 0x883126E9, 0xC624DD2F, 0x702C49C, 0x9E353F7D, 0x6FDF3B64 };
// Nothing refers to these.
int D_00351AB0[20] = { 0 };
