#ifndef SNDMIX_H
#define SNDMIX_H

#include "sndcoda.h"

/* EA SND's software mixer and its filter chain. Each filter's state starts with its chain node. */

struct SFILTERNODE {
    /* 0x00 */ SFILTERNODE* pfnnext; // the next node (the input it pulls from)
    /* 0x04 */ int (*filterfn)(void* pstate, int frames, short* psrc, short* pdst, int requester);
    /* 0x08 */ void (*restorefn)(void* pstate); // run when the node is removed or the chain released
    /* 0x0C */ short priority;                  // the order nodes are linked in
    /* 0x0E */ short requester;
};

// What MIX_playinit hands a decoder's init function.
struct UNPACKINITPARAMS {
    /* 0x00 */ void* psample;
    /* 0x04 */ int numchan;
    /* 0x08 */ int totalframes;
    /* 0x0C */ int sustainstart;
    /* 0x10 */ int sustainend;
    /* 0x14 */ int bits16;
    /* 0x18 */ int voice;
    /* 0x1C */ int cpu;
    /* 0x20 */ int (*unpackgetframe)(void* pstate); // out: the decoder's current-frame function
};

struct UNPACKFSTATE {
    /* 0x00 */ SFILTERNODE sfn;
    /* 0x10 */ short* psample;
    /* 0x14 */ unsigned int curframe;
    /* 0x18 */ unsigned int totalframes;
    /* 0x1C */ int bits16;
};

struct UNPACKLFSTATE {
    /* 0x00 */ SFILTERNODE sfn;
    /* 0x10 */ short* psample;
    /* 0x14 */ unsigned int curframe;
    /* 0x18 */ int sustainstart;
    /* 0x1C */ unsigned int sustainend;
    /* 0x20 */ int bits16;
};

// The 16-bit PCM packet filter's state.
struct UNPACKPFSTATE {
    /* 0x00 */ SFILTERNODE sfn;
    /* 0x10 */ short* psample;  // the current packet
    /* 0x14 */ int totalframes; // its frames
    /* 0x18 */ int curframe;    // the position in it
    /* 0x1C */ int packetinstancehandle;
    /* 0x20 */ int prevframesunpacked; // frames played since the last report
    /* 0x24 */ unsigned char bits16;
    /* 0x25 */ unsigned char samplechan;
};

// The float to 16-bit output filter's state.
struct FT16STATE {
    /* 0x00 */ SFILTERNODE sfn;
};

// The MicroTalk one-shot decoder filter's state.
struct UNPACKMTFSTATE {
    /* 0x000 */ SFILTERNODE sfn;
    /* 0x010 */ Snd::UTALKSTATE_CODA mutstate;
    /* 0xD50 */ FT16STATE ft16s;
    /* 0xD60 */ unsigned int totalframes;
    /* 0xD64 */ int bufframes; // decoded frames not yet used
    /* 0xD68 */ unsigned int curframe;
};

// The MicroTalk packet decoder filter's state.
struct UNPACKMTPFSTATE {
    /* 0x000 */ SFILTERNODE sfn;
    /* 0x010 */ Snd::UTALKSTATE_CODA mutstate;
    /* 0xD50 */ FT16STATE ft16s;
    /* 0xD60 */ unsigned char* psample; // the packet being decoded
    /* 0xD64 */ int totalframes;        // its frames
    /* 0xD68 */ int packetinstancehandle;
    /* 0xD6C */ int prevframesunpacked; // frames used and not yet freed
    /* 0xD70 */ unsigned short curframe;
    /* 0xD72 */ unsigned short bufframes;
    /* 0xD74 */ unsigned char samplechan;
};

// What the EA-XA block decoder (func_002E28C8) works on.
struct XADECODE { // descriptive name
    /* 0x0 */ int frames; // to decode; what is left when it returns (negative when it wrote more than asked)
    /* 0x4 */ short sample1; // the last two samples
    /* 0x6 */ short sample2;
    /* 0x8 */ unsigned char* psrc;
    /* 0xC */ short* pdst;
};

// The EA-XA one-shot decoder filter's state.
struct UNPACKXAFSTATE {
    /* 0x00 */ SFILTERNODE sfn;
    /* 0x10 */ XADECODE xa;
    /* 0x20 */ unsigned char* psample;
    /* 0x24 */ int totalframes;
    /* 0x28 */ int curframe;
    /* 0x2C */ int bufframes; // decoded frames kept for the next call
    /* 0x30 */ short buf[28];
    /* 0x68 */ void (*decode)(XADECODE* pxa);
};

// The EA-XA looped decoder filter's state.
struct UNPACKXALFSTATE {
    /* 0x00 */ SFILTERNODE sfn;
    /* 0x10 */ XADECODE xa;
    /* 0x20 */ unsigned char* psample;
    /* 0x24 */ int totalframes;
    /* 0x28 */ int curframe;
    /* 0x2C */ int sustainstart;
    /* 0x30 */ int sustainend;
    /* 0x34 */ int bufframes;
    /* 0x38 */ void (*decode)(XADECODE* pxa);
    /* 0x3C */ short sustainstarts1; // the history at the sustain start
    /* 0x3E */ short sustainstarts2;
    /* 0x40 */ int Unknown40;
    /* 0x44 */ short buf[56];
};

// The EA-XA packet decoder filter's state.
struct UNPACKXAPFSTATE {
    /* 0x00 */ SFILTERNODE sfn;
    /* 0x10 */ XADECODE xa;
    /* 0x20 */ unsigned char* psample; // the packet being decoded
    /* 0x24 */ int totalframes;        // its frames
    /* 0x28 */ int curframe;
    /* 0x2C */ int packetinstancehandle;
    /* 0x30 */ int prevframesunpacked; // frames written since the last report
    /* 0x34 */ void (*decode)(XADECODE* pxa);
    /* 0x38 */ signed char bufframes;
    /* 0x39 */ unsigned char samplechan;
    /* 0x3A */ char Unknown3A[2];
    /* 0x3C */ short buf[28];
};

typedef void (*UnpackInit)(void*, UNPACKINITPARAMS*);

struct CLIPSTATE {
    /* 0x00 */ SFILTERNODE sfn;
    /* 0x10 */ short Min[8];
    /* 0x20 */ short Max[8];
    /* 0x30 */ short Gain[8];
};

// A one-pole RC low-pass filter.
struct LPFRC {
    /* 0x0 */ short accumulator;
    /* 0x2 */ char Unknown02[2];
    /* 0x4 */ unsigned short leakage;
    /* 0x6 */ unsigned short inverse;
    /* 0x8 */ void (*filter)(LPFRC* plpf, int frames, short* pdata);
};

struct LPFRCSTATE {
    /* 0x00 */ SFILTERNODE sfn;
    /* 0x10 */ LPFRC lpf;
};

// A symmetric 9-tap FIR filter.
struct FIRSTATE { // descriptive name
    /* 0x00 */ int Unknown00;
    /* 0x04 */ float gain;
    /* 0x08 */ float cutoff; // 2 * frequency / rate
    /* 0x0C */ float coef[5];
    /* 0x20 */ int order;
    /* 0x24 */ float history[8]; // the last 8 input samples, the newest first
};

// The high-pass filter's state.
struct HPFSTATE {
    /* 0x00 */ SFILTERNODE sfn;
    /* 0x10 */ FIRSTATE fir;
};

// The resampling filter's state.
struct RSFSTATE {
    /* 0x00 */ SFILTERNODE sfn;
    /* 0x10 */ void (*resample)(RSFSTATE* prss, int frames, short* psrc, short* pdst); // four frames a pass
    /* 0x14 */ int incr16_16;     // 16.16 input samples per output sample
    /* 0x18 */ int incr16_16x2;   // twice that
    /* 0x1C */ int incr16_16x3;
    /* 0x20 */ int incr16_16x4;
    /* 0x24 */ unsigned int acc16_16;
    /* 0x28 */ signed char firstdone;
    /* 0x29 */ signed char centersample;
    /* 0x2A */ signed char numhistory;
    /* 0x2C */ short history[4];
};

// A custom filter for MIX_filteradd.
struct SNDFILTERDEF {
    /* 0x00 */ int id;
    /* 0x04 */ int statesize;
    /* 0x08 */ unsigned short priority;
    /* 0x0C */ void (*filterinit)(void* pstate, int id, int channel);
    /* 0x10 */ int (*filter)(void* pstate, int frames, short* psrc, short* pdst, int requester);
    /* 0x14 */ void (*filterrestore)(void* pstate);
};

// A mixer voice.
struct SNDMIXVOICE {
    /* 0x00 */ unsigned char status; // 1 set up, 2 playing
    /* 0x01 */ signed char gainchanged;
    /* 0x04 */ int Unknown04; // the effect send's level, a multiplier for the voice's
    /* 0x08 */ int Unknown08; // what func_002E00E0 works out from it: the effect send's gain
    /* 0x0C */ int Unknown0C; // the voice's level in use
    /* 0x10 */ int Unknown10; // the level to ramp to
    /* 0x14 */ int drybusgainprev[6]; // the gains in use, by output
    /* 0x2C */ int drybusgain[6];     // the gains to ramp to
    /* 0x44 */ SFILTERNODE* filterhead;
    /* 0x48 */ int (*unpackgetframe)(void* pstate);
    /* 0x4C */ SFILTERNODE* pups; // the decoder
    /* 0x50 */ void* Unknown50;
    /* 0x54 */ RSFSTATE* prss;
    /* 0x58 */ CLIPSTATE* Unknown58; // MIX_setclip's filter; MIX_playinit doesn't clear it
    /* 0x5C */ LPFRCSTATE* plps;     // MIX_setlowpass's filter
    /* 0x60 */ HPFSTATE* phps;       // MIX_sethighpass's filter
};

// The settings MIX_create creates the software mixer with.
struct MIXCONFIG {
    /* 0x0 */ int Unknown0;
    /* 0x4 */ unsigned char Unknown4; // the number of voices
    /* 0x5 */ unsigned char Unknown5; // the number of outputs
    /* 0x6 */ unsigned char Unknown6;
    /* 0x8 */ void (*Unknown8)(int voice); // called when a voice has stopped
};

// The software mixer's state.
struct SNDMIXSTATE {
    /* 0x000 */ MIXCONFIG mc;
    /* 0x00C */ short outputframeincr;
    /* 0x00E */ unsigned char resamplequality;
    /* 0x010 */ void (*Unknown10)(void); // clears the effect
    /* 0x014 */ void (*Unknown14)(SNDMIXVOICE* psmv, int frames, short* psrc, int offset); // adds to the effect send
    /* 0x018 */ void (*fxadd)(int frames);
    /* 0x01C */ int* Unknown1C; // when set, the effect send is copied here and no delay line runs
    /* 0x020 */ UnpackInit filterunpackinit[27]; // three play types a format: whole, looped, packets
    /* 0x08C */ int filterunpacksize[27];
    /* 0x0F8 */ void* punalignedtempbuf[2];
    /* 0x100 */ short* ptempbuf[2];
    /* 0x108 */ void* punalignedmixbuf[6];
    /* 0x120 */ int* pmixbuf[6];
    /* 0x138 */ char Unknown138[0x1C8 - 0x138];
    /* 0x1C8 */ SNDMIXVOICE* smv;
    /* 0x1CC */ void (*mix)(int frames, int gain, short* psrc, int* pdst);
};

// The effect send's buffers.
struct SNDFXSTATE { // descriptive name
    /* 0x0000 */ int bus[3][0x200]; // the send, then the two delay stages' outputs
    /* 0x1800 */ int idle;          // slices since something was added
};

// One delay line of the effect.
struct SNDFXDELAY { // descriptive name
    /* 0x00 */ int Unknown00; // the frames left before the write position wraps
    /* 0x04 */ int Unknown04; // and before the read position does
    /* 0x08 */ int size;      // in frames
    /* 0x0C */ int* pbuf;
    /* 0x10 */ int Unknown10; // the feedback gain
    /* 0x14 */ int Unknown14; // and its negative
    /* 0x18 */ int Unknown18; // the low pass filter's last output
    /* 0x1C */ int Unknown1C; // its feedback
    /* 0x20 */ int Unknown20; // the input's share
};

// The settings of one delay line.
struct SNDFXDELAYCONFIG { // descriptive name
    /* 0x0 */ unsigned char time[2]; // big endian
    /* 0x2 */ signed char Unknown2;  // 127ths
    /* 0x3 */ signed char Unknown3;  // 127ths
};

// The effect's settings.
struct SNDFXCONFIG { // descriptive name
    /* 0x0 */ char Unknown0[4];
    /* 0x4 */ unsigned char numdelays[3]; // by stage
    /* 0x7 */ unsigned char Unknown7;
    /* 0x8 */ SNDFXDELAYCONFIG delay[11];
};

extern SNDMIXSTATE sndmix;
extern SNDFXSTATE D_00358EC0;
extern SNDFXDELAY D_0035AB98[11];
extern int D_0035AD28[3]; // the delay lines in use, by stage

extern "C" {
void func_002E00E0(SNDMIXVOICE* psmv);
int SNDMIXI_volramp(SNDMIXVOICE* psmv, int frames);
void MIX_create(MIXCONFIG* pmc);
void MIX_destroy(void);
void MIX_reset(void);
void MIX_setresamplequality(int quality);
void MIX_playinit(int voice, int samplerep, int playtype, void* psample, void* ptsdata, int numchan, int totalframes,
                  int sustainstart, int sustainend, int requester);
void MIX_play(int voice);
void MIXI_stop(int voice);
void MIX_stop(int voice);
void func_002E0980(int voice, int level, short* gains);
void MIX_audioslice(short** poutput, int frames);
void func_002E0C10(void);
void func_002E0C40(SNDMIXVOICE* psmv, int frames, short* psrc, int offset);
void func_002E0C90(int frames);
void MIX_setfxdest(int* pbuf);
void func_002E1000(int voice, int level);
int MIX_getframe(int voice);
void MIX_setpitch(int voice, int pitch);
void MIX_settimemult(int voice, int timemult);
void MIX_setclip(int voice, int level);
void MIX_sethighpass(int voice, int cutoff);
void MIX_setlowpass(int voice, float ratio);
void MIX_filteradd(int voice, int channel, SNDFILTERDEF* desc);
void MIX_filterremove(int voice, int order);
void MIXI_mixscaled(int frames, int gain, short* psrc, int* pdst);
void SFILTER_add(SFILTERNODE** head, SFILTERNODE* node);
void SFILTER_remove(SFILTERNODE** head, SFILTERNODE* node);
void MIXI_initunpack16(void);
void MIXI_initunpackxa(void);
void MIXI_initunpackmt(void);
int SFILTER_unpackgetframemtf(void* pstate);
int SFILTER_unpackfgetframe(void* pstate);
int SFILTER_unpacklfgetframe(void* pstate);
int SFILTER_unpackgetframexaf(void* pstate);
int SFILTER_unpackgetframexalf(void* pstate);
int SFILTER_unpackmtf(void* pstate, int framestoup, short* psrc, short* pdst, int requester);
int SFILTER_unpackmtpf(void* pstate, int framestoup, short* psrc, short* pdst, int requester);
int SFILTER_unpackf(void* pstate, int framestoup, short* psrc, short* pdst, int requester);
int SFILTER_unpacklf(void* pstate, int framestoup, short* psrc, short* pdst, int requester);
int SFILTER_unpackpf(void* pstate, int framestoup, short* psrc, short* pdst, int requester);
int SFILTER_unpackxaf(void* pstate, int framestoup, short* psrc, short* pdst, int requester);
int func_002E1FF0(void* pstate, int framestoup, short* psrc, short* pdst, int requester);
int SFILTER_unpackxalf(void* pstate, int framestoup, short* psrc, short* pdst, int requester);
int SFILTER_unpackxapf(void* pstate, int framestoup, short* psrc, short* pdst, int requester);
void SFILTER_unpackmtfinit(void* pstate, UNPACKINITPARAMS* pupip);
void SFILTER_unpackmtpfinit(void* pstate, UNPACKINITPARAMS* pupip);
void SFILTER_unpackfinit(void* pstate, UNPACKINITPARAMS* pupip);
void SFILTER_unpacklfinit(void* pstate, UNPACKINITPARAMS* pupip);
void SFILTER_unpackpfinit(void* pstate, UNPACKINITPARAMS* pupip);
void SFILTER_unpackxafinit(void* pstate, UNPACKINITPARAMS* pupip);
void SFILTER_unpackxalfinit(void* pstate, UNPACKINITPARAMS* pupip);
void SFILTER_unpackxapfinit(void* pstate, UNPACKINITPARAMS* pupip);
int func_002E2848(int have, short* pbuf, int want, short** ppdst);
void func_002E28C8(XADECODE* pxa);
int SFILTER_clip(void* pstate, int frames, short* psrc, short* pdst, int requester);
void SFILTER_clipinit(CLIPSTATE* state);
void SFILTER_clipsetlevel(CLIPSTATE* state, int value);
void func_002E3A5C(int frames, float* psrc, short* pdst); // floats to 16-bit samples
void func_002E3B2C(int frames, int* psrc, short* pdst);   // mix buffer to 16-bit samples
void func_002E3BB0(LPFRC* plpf, int frames, short* pdata);
int func_002E3C00(void* pstate, int frames, short* psrc, short* pdst, int requester);
void func_002E3C90(LPFRCSTATE* plps, float ratio);
void func_002E3CC0(LPFRCSTATE* plps);
void func_002E3CE8(FIRSTATE* pfir, int frames, short* psrc, short* pdst);
void func_002E3E08(HPFSTATE* phps);
void func_002E3FE0(HPFSTATE* phps, int frequency, int rate);
void func_002E4238(HPFSTATE* phps, int frequency, int rate);
void func_002E4260(HPFSTATE* phps, int frequency, int rate, float gain);
int func_002E4280(void* pstate, int frames, short* psrc, short* pdst, int requester);
void func_002E4510(RSFSTATE* prss, int frames, short* psrc, short* pdst);
void func_002E45A0(RSFSTATE* prss, int frames, short* psrc, short* pdst);
void SFILTER_rsfsetpitch(RSFSTATE* prss, int incrementor);
int SFILTER_rsf(void* pstate, int frames, short* psrc, short* pdst, int requester);
void SFILTER_rsfinit(RSFSTATE* prss, int cpu, int method);
int SFILTER_ft16(void* pstate, int frames, short* psrc, short* pdst, int requester);
void func_002E4CA0(int rate, SNDFXCONFIG* config);
void func_002E4EC0(void);
void func_002E4F18(int frames, int* psrc, int* pdst); // adds psrc to pdst
void func_002E4F98(SNDFXDELAY* pdelay, int frames, int* psrc, int* pdst);
}

void SFILTER_ft16init(FT16STATE* ps);
void SNDMIX_setmasterlowpass(float ratio);

#endif
