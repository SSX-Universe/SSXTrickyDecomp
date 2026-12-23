#ifndef DTSENCODER_H
#define DTSENCODER_H

// The sound library's DTS encoder (snd/ps2/dtsencoder). The function names are SSX 3's.

// One word of the filter history. A struct, not a bare float: DTSENC_init clears it without rereading snddtsbitpos, which
// the compiler only does for a store it knows is to a struct. Size 0x4.
struct tDtsHistory { // descriptive name
    /* 0x0 */ float Unknown0;
};

// The encoder's per-channel block. Size 0x1C.
struct tChannel {
    /* 0x00 */ tDtsHistory* Unknown00;      // the filter history (tDtsState::Unknown04 words)
    /* 0x04 */ unsigned char Unknown04[24]; // a 7-bit scale factor index per band
};

// The encoder state (snddtsbitpos points at it). Size 0x98.
struct tDtsState { // descriptive name
    /* 0x00 */ unsigned char Unknown00; // the mode (1: 4 channels, 2: 5.1)
    /* 0x01 */ unsigned char Unknown01; // the number of channels
    /* 0x02 */ char Unknown02[2];
    /* 0x04 */ unsigned short Unknown04; // the filter length (0xE0, 0x160 or 0x1E0 by quality)
    /* 0x06 */ unsigned short Unknown06; // the output bit position
    /* 0x08 */ unsigned char* Unknown08; // the output frame
    /* 0x0C */ float Unknown0C[24];      // a weight per band
    /* 0x6C */ float Unknown6C[6];       // the LFE decimation filter's history
    /* 0x84 */ tChannel* Unknown84[5];   // per channel
};

// The work area (snddtsstate points at it; in the scratchpad when it can be).
struct tDtsWork { // descriptive name
    /* 0x000 */ float Unknown000[24][16]; // 16 samples of each band
    /* 0x600 */ char Unknown600[0x200]; // two work blocks the transform passes bounce between
    /* 0x800 */ char Unknown800[0x200];
    /* 0xA00 */ unsigned short UnknownA00[16]; // the codes of one band
    /* 0xA20 */ char* UnknownA20;              // the line buffer, then the band peaks
    /* 0xA24 */ char* UnknownA24;              // the window table
    /* 0xA28 */ char* UnknownA28;              // the transform tables
    /* 0xA2C */ char* UnknownA2C;
    /* 0xA30 */ char* UnknownA30;
    /* 0xA34 */ char* UnknownA34;
    /* 0xA38 */ char* UnknownA38;
    /* 0xA3C */ unsigned char UnknownA3C; // the work area is in the scratchpad
};

extern "C" {
// The hooks the sound driver calls the encoder through; SNDSYS_linkdtsencoder fills them in.
extern int (*D_00353D40)(int mode, int quality, int* stateSize, int* workSize);
extern int (*D_00353D44)(int mode, int quality, char* state);
extern int (*D_00353D48)(int* data, int output, char* work);

// Descriptive name: SSX 3 (descriptive): snddtsbitpos at 0x0050AC68.
extern tDtsState* snddtsbitpos;
// Descriptive name: SSX 3 (descriptive): snddtsstate at 0x0050AC6C.
extern tDtsWork* snddtsstate;
extern float D_00351B00[24];       // a cosine per band
extern int D_00351B60[136];        // the scale factors
extern float D_00351D80[4];        // the transform tables
extern float D_00351D90[8];
extern float D_00351DB0[12];
extern float D_00351DE0[24];
extern float D_00351E40[48];       // a level per band
extern float D_00351F00[256];      // the window tables, one per quality
extern float D_00352300[384];
extern float D_00352900[512];
extern float D_00353100[14];       // the LFE decimation filter's coefficients
extern unsigned char D_00353138[4]; // the scale factor index of a peak below 4

void DTSENC_dmatospr(void* source, void* dest, int count, int flags);   // DMA to the scratchpad
void DTSENC_dmafromspr(void* source, void* dest, int count, int flags); // DMA from the scratchpad
void DTSENC_putbits(int value, int n);
void DTSENC_writeheader(void);
void DTSENC_encodelfe(int lfeInput, signed char* out, signed char* out8);
void DTSENC_filterblock(char* source, char* output, char* line);
void DTSENC_quantize40(int ch);
void DTSENC_packscales40(void);
void DTSENC_quantize51(int ch);
void DTSENC_packscales51(int* inputs);
int DTSENC_getbuffersize(int mode, int quality, int* stateSize, int* workSize);
int DTSENC_init(int mode, int quality, char* state);
int DTSENC_encodeframe(int* data, int output, char* work);
void DTSENC_copyblock(void* source, void* dest, int count);
void DTSENC_s16tofloat(void* source, void* dest, int count);
void DTSENC_window4(void* input, void* weights, void* out);
void DTSENC_window6(void* input, void* weights, void* out);
void DTSENC_window8(void* input, void* weights, void* out);
void DTSENC_transform1(void* src);
void DTSENC_transform2(void* src, void* dst);
void DTSENC_transform3(void* src, void* dst);
void DTSENC_transform4(void* src, void* dst);
void DTSENC_transform5(void* src, void* dst);
void DTSENC_transform6(char* src, void* table);
void DTSENC_transform7(char* src, void* table, char* dst);
void DTSENC_transform8(char* src, void* table, char* dst);
void DTSENC_transform9(void* src, void* table, void* dst);
void DTSENC_transform10(void* src, void* table, void* dst, int stride);
void DTSENC_bandpeaks(void* src, float* dst);
void DTSENC_quantize12bit(void* in, void* out, float scale);
void DTSENC_quantize10bit(void* in, void* out, float scale);
void DTSENC_quantize8bit(const float* samples, unsigned char* codes, float scale);
void DTSENC_quantize5bit(const float* samples, unsigned char* codes, float scale);
void DTSENC_decimatelfe(short* in, float* out, float* state, const float* coef);
void SNDSYS_linkdtsencoder(void);
}

#endif
