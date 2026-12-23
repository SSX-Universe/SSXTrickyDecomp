#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"

// descriptive name
struct tMidiSequence {
    /* 0x00 */ char Unknown00[0x10];
    /* 0x10 */ int seqhandle;
    /* 0x14 */ char Unknown14[0x70 - 0x14];
};

extern tMidiSequence D_003507F0[];
#endif

INCLUDE_ASM("snd/cmn/smidi", SNDI_midigetseqindex__Fi);
#ifdef SKIP_ASM
int SNDI_midigetseqindex(int handle)
{
    int index;

    if (handle < 0) {
        return -8;
    }
    index = handle & 0x1F;
    if (index < 16) {
        if (D_003507F0[index].seqhandle != handle) {
            return -8;
        }
        return index;
    }
    return -8;
}
#endif

INCLUDE_ASM("snd/cmn/smidi", func_002D3838);

INCLUDE_ASM("snd/cmn/smidi", func_002D3938);

INCLUDE_ASM("snd/cmn/smidi", func_002D39C8);

INCLUDE_ASM("snd/cmn/smidi", func_002D3B90);

INCLUDE_ASM("snd/cmn/smidi", func_002D3C30);

INCLUDE_ASM("snd/cmn/smidi", func_002D3E18);

INCLUDE_ASM("snd/cmn/smidi", func_002D3F00);

INCLUDE_ASM("snd/cmn/smidi", func_002D4108);

INCLUDE_ASM("snd/cmn/smidi", func_002D4228);

INCLUDE_ASM("snd/cmn/smidi", func_002D42C8);

INCLUDE_ASM("snd/cmn/smidi", func_002D4308);

INCLUDE_ASM("snd/cmn/smidi", func_002D4368);
