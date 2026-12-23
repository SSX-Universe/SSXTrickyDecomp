#include "common.h"

#ifdef SKIP_ASM
#include "snd_internal.h"

struct SNDSTREAMCHANNEL;
extern SNDSTREAMCHANNEL* D_00350768[];
extern unsigned char D_00350FF2;
#endif

INCLUDE_ASM("snd/cmn/sst", func_002D17B0);

INCLUDE_ASM("snd/cmn/sst", func_002D1840);

INCLUDE_ASM("snd/cmn/sst", func_002D18C8);

INCLUDE_ASM("snd/cmn/sst", SNDSTRMI_getstreamptr__Fi);
#ifdef SKIP_ASM
SNDSTREAMCHANNEL* SNDSTRMI_getstreamptr(int handle)
{
    if (handle >= D_00350FF2 || handle < 0) {
        return 0;
    }
    return D_00350768[handle];
}
#endif

INCLUDE_ASM("snd/cmn/sst", func_002D1960);

INCLUDE_ASM("snd/cmn/sst", func_002D1A80);

INCLUDE_ASM("snd/cmn/sst", func_002D1AB8);

INCLUDE_ASM("snd/cmn/sst", func_002D1B70);

INCLUDE_ASM("snd/cmn/sst", func_002D1E30);

INCLUDE_ASM("snd/cmn/sst", func_002D1E88);

INCLUDE_ASM("snd/cmn/sst", func_002D2090);

INCLUDE_ASM("snd/cmn/sst", func_002D20C8);

INCLUDE_ASM("snd/cmn/sst", func_002D2178);

INCLUDE_ASM("snd/cmn/sst", func_002D2270);

INCLUDE_ASM("snd/cmn/sst", func_002D24A8);
#ifdef SKIP_ASM
// 88.6%, see doc/problematic_functions.md
int func_002D24A8(void)
{
    int count = 0;
    for (int i = 0; i < D_00350FF2; i++) {
        if (D_00350768[i]) {
            count++;
        }
    }
    return count;
}
#endif

INCLUDE_ASM("snd/cmn/sst", func_002D24E0);

INCLUDE_ASM("snd/cmn/sst", func_002D2728);

INCLUDE_ASM("snd/cmn/sst", func_002D2888);

INCLUDE_ASM("snd/cmn/sst", func_002D28A8);

INCLUDE_ASM("snd/cmn/sst", func_002D2948);

INCLUDE_ASM("snd/cmn/sst", func_002D2968);
