#include "common.h"

#ifdef SKIP_ASM
#include "sndmix.h"
#include "snd_internal.h"
#include "string.h"
#endif

INCLUDE_ASM("_Unknown/tu_002E4CA0", func_002E4CA0);
#ifdef SKIP_ASM
// 77.4%, see doc/problematic_functions.md
// Sets the effect up from its settings: works out each delay line's gains and allocates its buffer.
void func_002E4CA0(int rate, SNDFXCONFIG* config)
{
    SNDFXDELAYCONFIG* pconfig = config->delay;
    int stage;
    int i;
    int line;
    int size;

    func_002E4EC0();
    line = 0;
    for (stage = 0; stage < 3; stage++) {
        D_0035AD28[stage] = config->numdelays[stage];
        for (i = 0; i < D_0035AD28[stage]; i++) {
            D_0035AB98[line].Unknown1C = pconfig[line].Unknown3 * 128 / 127;
            D_0035AB98[line].Unknown20 = 128 - D_0035AB98[line].Unknown1C;
            D_0035AB98[line].Unknown1C = D_0035AB98[line].Unknown1C * (config->Unknown7 + 100) / 350;
            D_0035AB98[line].Unknown20 = D_0035AB98[line].Unknown20 * (config->Unknown7 + 100) / 350;
            D_0035AB98[line].Unknown10 = pconfig[line].Unknown2 * 128 / 127;
            D_0035AB98[line].Unknown14 = -D_0035AB98[line].Unknown10;
            size = SNDI_findprime(rate, SNDI_getb(pconfig[line].time, 2));
            D_0035AB98[line].pbuf = (int*)SNDMEMI_allocz(size * 4);
            libc__unoptimized_memset(D_0035AB98[line].pbuf, 0, size * 4);
            D_0035AB98[line].size = size;
            D_0035AB98[line].Unknown04 = size;
            D_0035AB98[line].Unknown00 = 0;
            D_0035AB98[line].Unknown18 = 0;
            line++;
        }
    }
    func_002E0C10();
}
#endif

INCLUDE_ASM("_Unknown/tu_002E4CA0", func_002E4EC0);
#ifdef SKIP_ASM
// 79.1%, see doc/problematic_functions.md
// Frees the delay lines' buffers.
void func_002E4EC0(void)
{
    int i;

    for (i = 0; i < 11; i++) {
        if (D_0035AB98[i].pbuf != 0) {
            SNDMEMI_free(D_0035AB98[i].pbuf);
            D_0035AB98[i].pbuf = 0;
        }
    }
}
#endif

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): stays asm.
INCLUDE_ASM("_Unknown/tu_002E4CA0", func_002E4F18);

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): stays asm.
INCLUDE_ASM("_Unknown/tu_002E4CA0", func_002E4F98);
