#include "common.h"

#ifdef SKIP_ASM
#include "sndmix.h"
#include "snd_internal.h"
#include "string.h"
#endif

INCLUDE_ASM("snd/mix/sfxrevc", MIX_initreverb);
#ifdef SKIP_ASM
// Sets the effect up from its settings: works out each delay line's gains and allocates its buffer.
void MIX_initreverb(int rate, SNDFXCONFIG* config)
{
    SNDFXDELAYCONFIG* pconfig = config->delay;
    int stage;
    int i;
    int line;
    int size;

    MIX_restorereverb();
    line = 0;
    for (stage = 0; stage < 3; stage++) {
        sndfxnumdelays[stage] = config->numdelays[stage];
        for (i = 0; i < sndfxnumdelays[stage]; i++) {
            sndfxdelaylines[line].leakage = pconfig[line].leakage * 128 / 127;
            sndfxdelaylines[line].inverse = 128 - sndfxdelaylines[line].leakage;
            sndfxdelaylines[line].leakage = sndfxdelaylines[line].leakage * (config->gain + 100) / 350;
            sndfxdelaylines[line].inverse = sndfxdelaylines[line].inverse * (config->gain + 100) / 350;
            sndfxdelaylines[line].feedback = pconfig[line].feedback * 128 / 127;
            sndfxdelaylines[line].negfeedback = -sndfxdelaylines[line].feedback;
            size = SNDI_findprime(rate, SNDI_getb(pconfig[line].time, 2));
            sndfxdelaylines[line].pbuf = static_cast<int*>(SNDMEMI_allocz(size * sizeof(int)));
            memset(sndfxdelaylines[line].pbuf, 0, size * sizeof(int));
            sndfxdelaylines[line].size = size;
            sndfxdelaylines[line].readpos = size;
            sndfxdelaylines[line].writepos = 0;
            sndfxdelaylines[line].accumulator = 0;
            line++;
        }
    }
    MIXI_clearfx();
}
#endif

INCLUDE_ASM("snd/mix/sfxrevc", MIX_restorereverb);
#ifdef SKIP_ASM
// Frees the delay lines' buffers.
void MIX_restorereverb(void)
{
    int i;

    for (i = 0; i < FX_MAXDELAYS; i++) {
        if (sndfxdelaylines[i].pbuf != 0) {
            SNDMEMI_free(sndfxdelaylines[i].pbuf);
            sndfxdelaylines[i].pbuf = 0;
        }
    }
}
#endif

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): inline asm.
INCLUDE_ASM("snd/mix/sfxrevc", MIXI_addbuffer);
#ifdef SKIP_ASM
// Adds psrc to pdst, 16 frames a pass, without overflow (paddsw).
void MIXI_addbuffer(int frames, int* psrc, int* pdst)
{
    // $4 is in the clobbers although the asm never writes it: retail copies the argument out of it first.
    __asm__ volatile(".set push\n"
                     ".set noreorder\n"
                     "daddu      $22, %0, $0\n"
                     "daddu      $6, %1, $0\n"
                     "daddu      $7, %2, $0\n"
                     "1:\n"
                     "lq         $8, 0x0($6)\n"
                     "lq         $9, 0x10($6)\n"
                     "lq         $10, 0x20($6)\n"
                     "lq         $11, 0x30($6)\n"
                     "lq         $12, 0x0($7)\n"
                     "lq         $13, 0x10($7)\n"
                     "addi       $22, $22, -0x10\n"
                     "addi       $6, $6, 0x40\n"
                     "lq         $14, 0x20($7)\n"
                     "lq         $15, 0x30($7)\n"
                     "paddsw     $8, $8, $12\n"
                     "paddsw     $9, $9, $13\n"
                     "paddsw     $10, $10, $14\n"
                     "paddsw     $11, $11, $15\n"
                     "sq         $8, 0x0($7)\n"
                     "sq         $9, 0x10($7)\n"
                     "sq         $10, 0x20($7)\n"
                     "sq         $11, 0x30($7)\n"
                     "addi       $7, $7, 0x40\n"
                     "bgtzl      $22, 1b\n"
                     "daddu      %0, $0, $0\n"
                     ".set pop\n"
                     : "+r"(frames)
                     : "r"(psrc), "r"(pdst)
                     : "$4", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$22", "memory");
}
#endif

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv): inline asm.
INCLUDE_ASM("snd/mix/sfxrevc", MIXI_rundelay);
#ifdef SKIP_ASM
// Runs one delay line of the reverb over a buffer: a comb filter with a low pass in its feedback. The odd frames are
// done one at a time and the rest four a pass, in asm. The step is the same in both, but the asm shifts after multiplying.
// Both pointers into the delay line go backward.
void MIXI_rundelay(SNDFXDELAY* pdelay, int frames, int* psrc, int* pdst)
{
    int odd = frames & 3;
    int* pwrite = pdelay->pbuf + pdelay->writepos;
    int* pread = pdelay->pbuf + pdelay->readpos;
    int input;
    int output;
    int i;

    if (odd != 0) {
        int rest = frames - odd;

        for (i = 0; i < odd; i++) {
            input = psrc[i];
            output = (input >> 7) * pdelay->negfeedback + *--pread;
            *--pwrite = (output >> 7) * pdelay->feedback + input;
            pdst[i] = output;
            pdelay->accumulator = pdelay->inverse * (*pwrite >> 7) + (pdelay->accumulator >> 7) * pdelay->leakage;
            *pwrite = pdelay->accumulator;
        }
        frames = rest;
        psrc += odd;
        pdst += odd;
    }
    if (frames != 0) {
        __asm__ volatile(".set push\n"
                         ".set noreorder\n"
                         "daddu      $8, %0, $0\n"
                         "daddu      $9, %1, $0\n"
                         "daddu      $10, %2, $0\n"
                         "daddu      $11, %3, $0\n"
                         "daddu      $24, %4, $0\n"
                         "daddu      $25, %5, $0\n"
                         "lw         $7, 0x18($8)\n"
                         "lw         $12, 0x10($8)\n"
                         "lw         $13, 0x14($8)\n"
                         "lw         $14, 0x1C($8)\n"
                         "lw         $15, 0x20($8)\n"
                         "sll        $12, $12, 23\n"
                         "sll        $13, $13, 23\n"
                         "sll        $14, $14, 23\n"
                         "sll        $15, $15, 23\n"
                         "1:\n"
                         "lw         $6, 0x0($9)\n"
                         "addiu      $24, $24, -0x10\n"
                         "mult       $0, $6, $13\n"
                         "addiu      $25, $25, -0x10\n"
                         "lw         $5, 0xC($25)\n"
                         "mfhi       $4\n"
                         "sll        $4, $4, 2\n"
                         "add        $4, $4, $5\n"
                         "mult       $0, $4, $12\n"
                         "mfhi       $2\n"
                         "mult       $0, $7, $14\n"
                         "sll        $2, $2, 2\n"
                         "add        $2, $2, $6\n"
                         "sw         $4, 0x0($11)\n"
                         "mfhi       $7\n"
                         "mult       $0, $2, $15\n"
                         "lw         $6, 0x4($9)\n"
                         "mfhi       $2\n"
                         "mult       $0, $6, $13\n"
                         "add        $7, $7, $2\n"
                         "lw         $5, 0x8($25)\n"
                         "sll        $7, $7, 2\n"
                         "sw         $7, 0xC($24)\n"
                         "mfhi       $4\n"
                         "sll        $4, $4, 2\n"
                         "add        $4, $4, $5\n"
                         "mult       $0, $4, $12\n"
                         "mfhi       $2\n"
                         "mult       $0, $7, $14\n"
                         "sll        $2, $2, 2\n"
                         "add        $2, $2, $6\n"
                         "sw         $4, 0x4($11)\n"
                         "mfhi       $7\n"
                         "mult       $0, $2, $15\n"
                         "lw         $6, 0x8($9)\n"
                         "mfhi       $2\n"
                         "mult       $0, $6, $13\n"
                         "add        $7, $7, $2\n"
                         "lw         $5, 0x4($25)\n"
                         "sll        $7, $7, 2\n"
                         "sw         $7, 0x8($24)\n"
                         "mfhi       $4\n"
                         "sll        $4, $4, 2\n"
                         "add        $4, $4, $5\n"
                         "mult       $0, $4, $12\n"
                         "mfhi       $2\n"
                         "mult       $0, $7, $14\n"
                         "sll        $2, $2, 2\n"
                         "add        $2, $2, $6\n"
                         "sw         $4, 0x8($11)\n"
                         "mfhi       $7\n"
                         "mult       $0, $2, $15\n"
                         "lw         $6, 0xC($9)\n"
                         "mfhi       $2\n"
                         "mult       $0, $6, $13\n"
                         "add        $7, $7, $2\n"
                         "lw         $5, 0x0($25)\n"
                         "sll        $7, $7, 2\n"
                         "sw         $7, 0x4($24)\n"
                         "mfhi       $4\n"
                         "sll        $4, $4, 2\n"
                         "add        $4, $4, $5\n"
                         "mult       $0, $4, $12\n"
                         "mfhi       $2\n"
                         "mult       $0, $7, $14\n"
                         "sll        $2, $2, 2\n"
                         "add        $2, $2, $6\n"
                         "sw         $4, 0xC($11)\n"
                         "mfhi       $7\n"
                         "mult       $0, $2, $15\n"
                         "addiu      $9, $9, 0x10\n"
                         "mfhi       $2\n"
                         "add        $7, $7, $2\n"
                         "sll        $7, $7, 2\n"
                         "sw         $7, 0x0($24)\n"
                         "bne        $9, $10, 1b\n"
                         "addiu      $11, $11, 0x10\n"
                         "sw         $7, 0x18($8)\n"
                         ".set pop\n"
                         :
                         : "r"(pdelay), "r"(psrc), "r"(psrc + frames), "r"(pdst), "r"(pwrite), "r"(pread)
                         : "$2", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$24",
                           "$25", "hi", "lo", "memory");
    }
}
#endif

// The unit's .data, at the end of the file (doc/data_sections.md).
#include "sndmix.h"

SNDFXDELAY sndfxdelaylines[FX_MAXDELAYS] = { { 0 } };
int sndfxnumdelays[3] = { 0 };
