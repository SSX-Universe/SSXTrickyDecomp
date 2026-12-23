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

INCLUDE_ASM("snd/cmn/smidi", SNDI_midiupdatefade__Fi);

INCLUDE_ASM("snd/cmn/smidi", SNDI_midiseqover__Fi);

INCLUDE_ASM("snd/cmn/smidi", SNDI_midiparsenoteon__FiP11SNDMIDICHANii);

INCLUDE_ASM("snd/cmn/smidi", SNDI_midiparsenoteoff__Fiii);

INCLUDE_ASM("snd/cmn/smidi", SNDI_midiparsecontrol__FiP11SNDMIDICHANii);

INCLUDE_ASM("snd/cmn/smidi", SNDI_midiparsepitchbend__FiP11SNDMIDICHANii);

INCLUDE_ASM("snd/cmn/smidi", SNDI_midiprocesstick__Fi);

INCLUDE_ASM("snd/cmn/smidi", SNDI_midiserver__Fv);

INCLUDE_ASM("snd/cmn/smidi", func_002D4228);

INCLUDE_ASM("snd/cmn/smidi", func_002D42C8);

INCLUDE_ASM("snd/cmn/smidi", SNDmidistopall);

INCLUDE_ASM("snd/cmn/smidi", SNDseqstop);
