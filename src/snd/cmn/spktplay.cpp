#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"

struct tPacketPlayer {
    /* 0x00 */ char Unknown00[0x28];
    /* 0x28 */ int Unknown28;
    /* 0x2C */ int Unknown2C;
};

extern tPacketPlayer* D_00358C38[];
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAYI_gethighchannel__Fii);
#ifdef SKIP_ASM
int SNDPKTPLAYI_gethighchannel(int key, int numchan)
{
    int high = -1;
    int index = -1;

    for (int i = 0; i < numchan; i++) {
        if (D_00350FB8.chan[key].voices[i] > high) {
            high = D_00350FB8.chan[key].voices[i];
            index = i;
        }
    }
    return index;
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAYI_overhead__Fi);
#ifdef SKIP_ASM
int SNDPKTPLAYI_overhead(int channels)
{
    return channels * 0x20 + 0x7C;
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", func_002DF248);

INCLUDE_ASM("snd/cmn/spktplay", func_002DF278);

INCLUDE_ASM("snd/cmn/spktplay", func_002DF3B0);

INCLUDE_ASM("snd/cmn/spktplay", func_002DF6F8);

INCLUDE_ASM("snd/cmn/spktplay", func_002DF840);

INCLUDE_ASM("snd/cmn/spktplay", func_002DF878);
#ifdef SKIP_ASM
int func_002DF878(int index)
{
    return D_00358C38[index]->Unknown2C + D_00358C38[index]->Unknown28;
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", func_002DF8A0);
#ifdef SKIP_ASM
int func_002DF8A0(int index)
{
    return D_00358C38[index]->Unknown2C;
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", func_002DF8C0);
#ifdef SKIP_ASM
int func_002DF8C0(void)
{
    return -15;
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", func_002DF8C8);

INCLUDE_ASM("snd/cmn/spktplay", func_002DF978);

INCLUDE_ASM("snd/cmn/spktplay", func_002DF9B8);

INCLUDE_ASM("snd/cmn/spktplay", func_002DFC08);

INCLUDE_ASM("snd/cmn/spktplay", func_002DFC70);
