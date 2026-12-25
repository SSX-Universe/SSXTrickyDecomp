#ifndef SNDCODA_H
#define SNDCODA_H

/* EA's CODA library: the MicroTalk speech decoder. */

// A code of the MicroTalk variable-length code table.
struct DECODETABLEENTRY { // descriptive name
    /* 0x0 */ int next;    // the table the next code is looked up in
    /* 0x4 */ int bits;    // the bits the code used
    /* 0x8 */ float value; // the sample it stands for
};

namespace Snd {
struct UTALKSTATE_CODA {
    /* 0x000 */ unsigned char* dataptr;
    /* 0x004 */ unsigned int shiftreg;
    /* 0x008 */ int bitcount;
    /* 0x00C */ int voicing_threshold;
    /* 0x010 */ float stepval[64]; // the fixed-gain table
    /* 0x110 */ float coeff[12];   // the reflection coefficients
    /* 0x140 */ float output[12];  // the synthesis filter's history
    /* 0x170 */ float history[324];
    /* 0x680 */ float data[432];   // the decoded frame
};

unsigned int getbits(UTALKSTATE_CODA* state, int count);
void discardbits(UTALKSTATE_CODA* state, int count);
void readsamples(UTALKSTATE_CODA* state, int voiced, float* sample);
void interpolate(float* sample);
void reftolpc(float* ref, float* lpc);
void filter(UTALKSTATE_CODA* state, int index, int count);
void initmut(unsigned char* data, UTALKSTATE_CODA* state);
void decodemut(UTALKSTATE_CODA* state);
void lpcsynthesis(int count, const float* lpc, float* history, float* samples);
} // namespace Snd

#endif
