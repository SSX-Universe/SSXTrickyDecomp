#ifndef DTSENCODER_H
#define DTSENCODER_H

// The sound library's DTS encoder (snd/ps2/dtsencoder). The function names are SSX 3's.

// The encoder's modes. Descriptive names.
#define DTS_4_0 1 // four channels
#define DTS_5_1 2 // five and the subwoofer

// One word of the filter history. A struct, not a bare float: DTSENC_init clears it without rereading snddtsbitpos, which
// the compiler only does for a store it knows is to a struct. Size 0x4.
struct tDtsHistory { // descriptive name
    /* 0x0 */ float value;
};

// The encoder's per-channel block. Size 0x1C.
struct tChannel {
    /* 0x00 */ tDtsHistory* history;          // the last samples of the frame before, tDtsState::historysize of them
    /* 0x04 */ unsigned char scaleindex[24]; // a 7-bit scale factor index per band
};

// How many samples each quality's filter needs of the frame before: 32 for each step of its window but the first.
// Descriptive names.
#define DTS_HISTORY_4TAP 224
#define DTS_HISTORY_6TAP 352
#define DTS_HISTORY_8TAP 480

// The encoder state (snddtsbitpos points at it). Size 0x98.
struct tDtsState { // descriptive name
    /* 0x00 */ unsigned char mode;    // DTS_4_0 or DTS_5_1
    /* 0x01 */ unsigned char numchan; // without the subwoofer
    /* 0x02 */ char Unknown02[2]; // nothing uses it
    /* 0x04 */ unsigned short historysize; // by quality: DTS_HISTORY_...
    /* 0x06 */ unsigned short bitpos;      // where DTSENC_putbits writes next
    /* 0x08 */ unsigned char* frame;       // the output
    /* 0x0C */ float peakscale[24];        // per band: 1 over the highest code
    /* 0x6C */ float lfehistory[6];        // the LFE decimation filter's history
    /* 0x84 */ tChannel* chan[5];
};

// The work area (snddtsstate points at it; in the scratchpad when it can be).
struct tDtsWork { // descriptive name
    /* 0x000 */ float samples[24][16]; // 16 samples of each band
    /* 0x600 */ char work0[0x200];     // two blocks that the transform passes bounce between
    /* 0x800 */ char work1[0x200];
    /* 0xA00 */ unsigned short codes[16]; // the codes of one band
    /* 0xA20 */ float* pinput;            // the history and the samples after it, later the band peaks
    /* 0xA24 */ float* pwindow;           // the window table for the quality
    /* 0xA28 */ float* pcos4;             // the transform tables
    /* 0xA2C */ float* pcos8;
    /* 0xA30 */ float* pcos16;
    /* 0xA34 */ float* pcos32;
    /* 0xA38 */ float* pbandlevels;
    /* 0xA3C */ unsigned char inspr; // the work area is in the scratchpad
};

extern "C" {
// The hooks the sound driver calls the encoder through; SNDSYS_linkdtsencoder fills them in. These names and the ones of
// the tables are descriptive, as in SSX 3.
extern int (*snddtsgetsizes)(int mode, int quality, int* stateSize, int* workSize);
extern int (*snddtsinit)(int mode, int quality, char* state);
extern int (*snddtsencode)(char** data, int output, char* work);

extern float snddtsbandcos[24];        // a cosine per band
extern int snddtsscalefactors[136];    // the format's 7-bit scale factors
extern float snddtscos4[4];            // the transform tables
extern float snddtscos8[8];
extern float snddtscos16[12];
extern float snddtscos32[24];
extern float snddtsbandlevels[48];     // a level per band
extern float snddtsqmfwindow0[256];    // the window tables, one per quality
extern float snddtsqmfwindow1[384];
extern float snddtsqmfwindow2[512];
extern float snddtslfefilter[14];      // the LFE decimation filter's coefficients
extern unsigned char snddtslfescale[4]; // the scale factor index of a peak below 4

void DTSENC_dmatospr(void* source, void* dest, int count, int flags);   // DMA to the scratchpad
void DTSENC_dmafromspr(void* source, void* dest, int count, int flags); // DMA from the scratchpad
void DTSENC_putbits(int value, int n);
void DTSENC_writeheader(void);
void DTSENC_encodelfe(char* input, signed char* scaleindex, signed char* codes);
void DTSENC_filterblock(char* source, char* output, char* history);
void DTSENC_quantize40(int ch);
void DTSENC_packscales40(void);
void DTSENC_quantize51(int ch);
void DTSENC_packscales51(char** inputs);
int DTSENC_getbuffersize(int mode, int quality, int* stateSize, int* workSize);
int DTSENC_init(int mode, int quality, char* state);
int DTSENC_encodeframe(char** data, int output, char* work);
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
