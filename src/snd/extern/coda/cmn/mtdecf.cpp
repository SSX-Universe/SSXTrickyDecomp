#include "common.h"

#include "sndcoda.h"

#ifdef SKIP_ASM
#include "snd_internal.h"

#define SUBFRAME 108 // samples; descriptive name

namespace Snd {
extern unsigned int bitmask[9];           // the bit masks by count
extern float coeff_table[64];             // the reflection coefficient values
extern unsigned char index_table[2][256]; // the code for the next 8 bits, by table
extern DECODETABLEENTRY decode_table[29]; // the codes
}

#endif

INCLUDE_ASM("snd/extern/coda/cmn/mtdecf", getbits__3SndPQ23Snd15UTALKSTATE_CODAi);
#ifdef SKIP_ASM
// Reads count bits.
unsigned int Snd::getbits(UTALKSTATE_CODA* state, int count)
{
    unsigned int result = state->shiftreg & bitmask[count];

    state->shiftreg >>= count;
    state->bitcount -= count;
    if (state->bitcount < 8) {
        state->shiftreg |= *state->dataptr++ << state->bitcount;
        state->bitcount += 8;
    }
    return result;
}
#endif

INCLUDE_ASM("snd/extern/coda/cmn/mtdecf", discardbits__3SndPQ23Snd15UTALKSTATE_CODAi);
#ifdef SKIP_ASM
// Drops count bits, refilling a byte when fewer than 8 are left.
void Snd::discardbits(UTALKSTATE_CODA* state, int count)
{
    state->shiftreg >>= count;
    state->bitcount -= count;
    if (state->bitcount < 8) {
        state->shiftreg |= *state->dataptr++ << state->bitcount;
        state->bitcount += 8;
    }
}
#endif

INCLUDE_ASM("snd/extern/coda/cmn/mtdecf", readsamples__3SndPQ23Snd15UTALKSTATE_CODAiPf);
#ifdef SKIP_ASM
// Decodes the excitation of one MicroTalk subframe, every other of 108 samples. Voiced frames use the variable-length
// code: symbols 4 and up are values, 2-3 a run of 7 to 70 zeros, 0-1 an escape (7 plus a unary count, then a sign bit).
// Unvoiced frames use 2-bit codes: -2, +2, or 0 in a single bit.
void Snd::readsamples(UTALKSTATE_CODA* state, int voiced, float* sample)
{
    int decode_state;
    int index;
    int code;
    int run;
    int i;

    if (voiced != 0) {
        decode_state = 0;
        index = 0;
        do {
            code = index_table[decode_state][state->shiftreg & 0xFF];
            decode_state = decode_table[code].next;
            discardbits(state, decode_table[code].bits);
            if (code >= 4) {
                sample[index] = decode_table[code].value;
                index += 2;
            } else if (code >= 2) {
                run = getbits(state, 6) + 7;
                if (index + run * 2 > SUBFRAME) {
                    run = (SUBFRAME - index) >> 1;
                }
                for (i = 0; i < run; i++) {
                    sample[index] = 0.0f;
                    index += 2;
                }
            } else {
                i = 7;
                while (getbits(state, 1) == 1) {
                    i++;
                }
                if (getbits(state, 1) == 1) {
                    sample[index] = (float)i;
                } else {
                    sample[index] = (float)-i;
                }
                index += 2;
            }
        } while (index < SUBFRAME);
    } else {
        for (i = 0; i < SUBFRAME; i += 2) {
            index = state->shiftreg & 3;
            if (index == 1) {
                sample[i] = -2.0f;
                discardbits(state, 2);
            } else if (index == 3) {
                sample[i] = 2.0f;
                discardbits(state, 2);
            } else {
                sample[i] = 0.0f;
                discardbits(state, 1);
            }
        }
    }
}
#endif

INCLUDE_ASM("snd/extern/coda/cmn/mtdecf", interpolate__3SndPf);
#ifdef SKIP_ASM
// A symmetric six-tap smoothing filter run in place over every other float of a buffer (54 outputs).
void Snd::interpolate(float* sample)
{
    int i;

    for (i = SUBFRAME - 2; i >= 0; i -= 2) {
        sample[0] = (sample[-1] + sample[1]) * 0.597385943f + (sample[-3] + sample[3]) * -0.114591561f +
                    (sample[-5] + sample[5]) * 0.0180326793f;
        sample += 2;
    }
}
#endif

INCLUDE_ASM("snd/extern/coda/cmn/mtdecf", reftolpc__3SndPfT1);
#ifdef SKIP_ASM
// Converts MicroTalk's 12 reflection coefficients into the 12 coefficients of the synthesis filter (lattice to direct
// form, done through the impulse response).
void Snd::reftolpc(float* ref, float* lpc)
{
    float u[12];
    float y[12];
    int i;
    int j;
    float s;

    for (j = 10; j >= 0; j--) {
        u[j + 1] = ref[j];
    }
    u[0] = 1.0f;
    for (i = 0; i < 12; i++) {
        s = -ref[11] * u[11];
        for (j = 10; j >= 0; j--) {
            s -= ref[j] * u[j];
            u[j + 1] = ref[j] * s + u[j];
        }
        u[0] = s;
        y[i] = s;
        for (j = 0; j < i; j++) {
            s -= lpc[j] * y[i - j - 1];
        }
        lpc[i] = s;
    }
}
#endif

INCLUDE_ASM("snd/extern/coda/cmn/mtdecf", filter__3SndPQ23Snd15UTALKSTATE_CODAii);
#ifdef SKIP_ASM
// Runs the synthesis filter over count 12-sample blocks of the frame from index.
void Snd::filter(UTALKSTATE_CODA* state, int index, int count)
{
    float lpc[12];

    reftolpc(state->coeff, lpc);
    lpcsynthesis(count, lpc, state->output, &state->data[index]);
}
#endif

INCLUDE_ASM("snd/extern/coda/cmn/mtdecf", initmut__3SndPUcPQ23Snd15UTALKSTATE_CODA);
#ifdef SKIP_ASM
// Starts the MicroTalk bit reader on new data: loads its first byte, reads the stream header (the reduced-bandwidth
// flag, the voicing threshold and the 64-entry fixed-gain table) and clears the reflection coefficients, filter history
// and adaptive codebook.
void Snd::initmut(unsigned char* data, UTALKSTATE_CODA* state)
{
    float gainstep;
    int i;

    state->shiftreg = *data;
    state->bitcount = 8;
    state->dataptr = data + 1;
    getbits(state, 1);
    state->voicing_threshold = 32 - getbits(state, 4);
    state->stepval[0] = (float)(getbits(state, 4) + 1) * 8.0f;
    gainstep = (float)getbits(state, 6) * 0.001f + 1.04f;
    for (i = 1; i < 64; i++) {
        state->stepval[i] = state->stepval[i - 1] * gainstep;
    }
    for (i = 0; i < 12; i++) {
        state->coeff[i] = 0;
        state->output[i] = 0;
    }
    for (i = 323; i >= 0; i--) {
        state->history[i] = 0;
    }
}
#endif

INCLUDE_ASM("snd/extern/coda/cmn/mtdecf", decodemut__3SndPQ23Snd15UTALKSTATE_CODA);
#ifdef SKIP_ASM
// Decodes one MicroTalk frame (432 samples) in 4 subframes. Each is a part of the last three subframes again, at the pitch
// that the frame gives, plus the new samples that readsamples decodes: every other one, the ones between are interpolated
// or 0. The reflection coefficients move to the frame's new ones in four steps, over its first 36 samples.
void Snd::decodemut(UTALKSTATE_CODA* state)
{
    float sample[118];
    float delta[12];
    int i;
    int j;
    int lar;
    int voiced;
    int offset;
    float hgain;
    float sgain;
    int imaging;
    int subwin;
    int base;

    lar = getbits(state, 6);
    delta[0] = (coeff_table[lar] - state->coeff[0]) * 0.25f;
    voiced = lar < state->voicing_threshold;
    for (j = 1; j < 4; j++) {
        delta[j] = (coeff_table[getbits(state, 6)] - state->coeff[j]) * 0.25f;
    }
    for (j = 4; j < 12; j++) {
        delta[j] = (coeff_table[getbits(state, 5) + 16] - state->coeff[j]) * 0.25f;
    }
    for (i = 0; i < 4; i++) {
        offset = (i + 2) * SUBFRAME - getbits(state, 8);
        hgain = (float)getbits(state, 4) * 0.06666667f;
        sgain = state->stepval[getbits(state, 6)];
        imaging = getbits(state, 1);
        subwin = getbits(state, 1);
        readsamples(state, voiced, &sample[5 + imaging]);
        if (subwin) {
            for (j = 0; j < SUBFRAME; j += 2) {
                sample[j + 6 - imaging] = 0.0f;
            }
        } else {
            for (j = 0; j < 5; j++) {
                sample[j] = 0.0f;
            }
            for (j = 113; j < 118; j++) {
                sample[j] = 0.0f;
            }
            interpolate(sample + 6 - imaging);
            sgain *= 0.5f;
        }
        base = i * SUBFRAME;
        for (j = 0; j < SUBFRAME; j++) {
            state->data[base + j] = hgain * state->history[offset + j] + sgain * sample[5 + j];
        }
    }

    SNDI_memcpy(state->history, &state->data[SUBFRAME], sizeof(state->history));

    for (j = 0; j < 12; j++) {
        state->coeff[j] += delta[j];
    }
    filter(state, 0, 1);
    for (j = 0; j < 12; j++) {
        state->coeff[j] += delta[j];
    }
    filter(state, 12, 1);
    for (j = 0; j < 12; j++) {
        state->coeff[j] += delta[j];
    }
    filter(state, 24, 1);
    for (j = 0; j < 12; j++) {
        state->coeff[j] += delta[j];
    }
    filter(state, 36, 33);
}
#endif

// The unit's initialised data. It follows the functions: GCC names the static initialiser after the first global
// that a file defines, and retail's is named after a function.
// The bit masks by count.
namespace Snd {
unsigned int bitmask[9] = { 0x0, 0x1, 0x3, 0x7, 0xF, 0x1F, 0x3F, 0x7F, 0xFF };
// The reflection coefficient values.
float coeff_table[64] = {
    0.0f, -0.996776f, -0.990327f, -0.983879f,
    -0.977431f, -0.970982f, -0.964534f, -0.958085f,
    -0.951637f, -0.930754f, -0.90496f, -0.879167f,
    -0.853373f, -0.827579f, -0.801786f, -0.775992f,
    -0.750198f, -0.724405f, -0.698611f, -0.670635f,
    -0.619048f, -0.56746f, -0.515873f, -0.464286f,
    -0.412698f, -0.361111f, -0.309524f, -0.257937f,
    -0.206349f, -0.154762f, -0.103175f, -0.051587f,
    0.0f, 0.051587f, 0.103175f, 0.154762f,
    0.206349f, 0.257937f, 0.309524f, 0.361111f,
    0.412698f, 0.464286f, 0.515873f, 0.56746f,
    0.619048f, 0.670635f, 0.698611f, 0.724405f,
    0.750198f, 0.775992f, 0.801786f, 0.827579f,
    0.853373f, 0.879167f, 0.90496f, 0.930754f,
    0.951637f, 0.958085f, 0.964534f, 0.970982f,
    0.977431f, 0.983879f, 0.990327f, 0.996776f
};
// The code for the next 8 bits, by table.
unsigned char index_table[2][256] = {
    {
        4, 6, 5, 9, 4, 6, 5, 13, 4, 6, 5, 10, 4, 6, 5, 17,
        4, 6, 5, 9, 4, 6, 5, 14, 4, 6, 5, 10, 4, 6, 5, 21,
        4, 6, 5, 9, 4, 6, 5, 13, 4, 6, 5, 10, 4, 6, 5, 18,
        4, 6, 5, 9, 4, 6, 5, 14, 4, 6, 5, 10, 4, 6, 5, 25,
        4, 6, 5, 9, 4, 6, 5, 13, 4, 6, 5, 10, 4, 6, 5, 17,
        4, 6, 5, 9, 4, 6, 5, 14, 4, 6, 5, 10, 4, 6, 5, 22,
        4, 6, 5, 9, 4, 6, 5, 13, 4, 6, 5, 10, 4, 6, 5, 18,
        4, 6, 5, 9, 4, 6, 5, 14, 4, 6, 5, 10, 4, 6, 5, 0,
        4, 6, 5, 9, 4, 6, 5, 13, 4, 6, 5, 10, 4, 6, 5, 17,
        4, 6, 5, 9, 4, 6, 5, 14, 4, 6, 5, 10, 4, 6, 5, 21,
        4, 6, 5, 9, 4, 6, 5, 13, 4, 6, 5, 10, 4, 6, 5, 18,
        4, 6, 5, 9, 4, 6, 5, 14, 4, 6, 5, 10, 4, 6, 5, 26,
        4, 6, 5, 9, 4, 6, 5, 13, 4, 6, 5, 10, 4, 6, 5, 17,
        4, 6, 5, 9, 4, 6, 5, 14, 4, 6, 5, 10, 4, 6, 5, 22,
        4, 6, 5, 9, 4, 6, 5, 13, 4, 6, 5, 10, 4, 6, 5, 18,
        4, 6, 5, 9, 4, 6, 5, 14, 4, 6, 5, 10, 4, 6, 5, 2
    },
    {
        4, 11, 7, 15, 4, 12, 8, 19, 4, 11, 7, 16, 4, 12, 8, 23,
        4, 11, 7, 15, 4, 12, 8, 20, 4, 11, 7, 16, 4, 12, 8, 27,
        4, 11, 7, 15, 4, 12, 8, 19, 4, 11, 7, 16, 4, 12, 8, 24,
        4, 11, 7, 15, 4, 12, 8, 20, 4, 11, 7, 16, 4, 12, 8, 1,
        4, 11, 7, 15, 4, 12, 8, 19, 4, 11, 7, 16, 4, 12, 8, 23,
        4, 11, 7, 15, 4, 12, 8, 20, 4, 11, 7, 16, 4, 12, 8, 28,
        4, 11, 7, 15, 4, 12, 8, 19, 4, 11, 7, 16, 4, 12, 8, 24,
        4, 11, 7, 15, 4, 12, 8, 20, 4, 11, 7, 16, 4, 12, 8, 3,
        4, 11, 7, 15, 4, 12, 8, 19, 4, 11, 7, 16, 4, 12, 8, 23,
        4, 11, 7, 15, 4, 12, 8, 20, 4, 11, 7, 16, 4, 12, 8, 27,
        4, 11, 7, 15, 4, 12, 8, 19, 4, 11, 7, 16, 4, 12, 8, 24,
        4, 11, 7, 15, 4, 12, 8, 20, 4, 11, 7, 16, 4, 12, 8, 1,
        4, 11, 7, 15, 4, 12, 8, 19, 4, 11, 7, 16, 4, 12, 8, 23,
        4, 11, 7, 15, 4, 12, 8, 20, 4, 11, 7, 16, 4, 12, 8, 28,
        4, 11, 7, 15, 4, 12, 8, 19, 4, 11, 7, 16, 4, 12, 8, 24,
        4, 11, 7, 15, 4, 12, 8, 20, 4, 11, 7, 16, 4, 12, 8, 3
    }
};
// The codes.
DECODETABLEENTRY decode_table[29] = {
    { 1, 8, 0.0f },
    { 1, 7, 0.0f },
    { 0, 8, 0.0f },
    { 0, 7, 0.0f },
    { 0, 2, 0.0f },
    { 0, 2, -1.0f },
    { 0, 2, 1.0f },
    { 0, 3, -1.0f },
    { 0, 3, 1.0f },
    { 1, 4, -2.0f },
    { 1, 4, 2.0f },
    { 1, 3, -2.0f },
    { 1, 3, 2.0f },
    { 1, 5, -3.0f },
    { 1, 5, 3.0f },
    { 1, 4, -3.0f },
    { 1, 4, 3.0f },
    { 1, 6, -4.0f },
    { 1, 6, 4.0f },
    { 1, 5, -4.0f },
    { 1, 5, 4.0f },
    { 1, 7, -5.0f },
    { 1, 7, 5.0f },
    { 1, 6, -5.0f },
    { 1, 6, 5.0f },
    { 1, 8, -6.0f },
    { 1, 8, 6.0f },
    { 1, 7, -6.0f },
    { 1, 7, 6.0f }
};
}
