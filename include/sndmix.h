#ifndef SNDMIX_H
#define SNDMIX_H

#include "snd_internal.h"
#include "sndcoda.h"

/* EA SND's software mixer and its filter chain. Each filter's state starts with its chain node.

   A voice is a chain of filters: the first one pulls frames from the next, down to the decoder at the end. Every slice the
   mixer pulls each voice's frames, adds them to the mix buffer of each output and to the effect send, runs the effect and
   turns the mix buffers into 16-bit samples. */

// Descriptive names, all the constants here.
#define MIX_MAXFRAMES 512 // the most frames of one slice

// SNDMIXVOICE::status
#define MIXVOICE_FREE 0
#define MIXVOICE_READY 1 // MIX_playinit has set it up
#define MIXVOICE_PLAYING 2

// SFILTERNODE::priority, from the voice's output to its decoder
#define FILTERPRIORITY_LOWPASS 40
#define FILTERPRIORITY_HIGHPASS 80
#define FILTERPRIORITY_CLIP 120
#define FILTERPRIORITY_RESAMPLE 160
#define FILTERPRIORITY_UNPACK 240

// The decoders in SNDMIXSTATE::filterunpackinit: a row for each format, with an entry for each way to play it.
#define UNPACK_16BIT 3
#define UNPACK_XA 6
#define UNPACK_MICROTALK 9
#define UNPACK_WHOLE 0   // a sample in memory, from start to end
#define UNPACK_LOOPED 1  // a sample in memory with a sustain loop
#define UNPACK_PACKETS 2 // packets of a stream

// EA-XA packs 28 samples of a channel in a block of 15 bytes.
#define XA_BLOCKFRAMES 28
#define XA_BLOCKBYTES 15

#define MICROTALK_FRAMES 432 // the samples of one MicroTalk frame

#define FX_MAXDELAYS 11 // the effect's delay lines, of all three stages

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

// What the EA-XA block decoder, SNDI_decodexa, works on.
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
    /* 0x30 */ short buf[XA_BLOCKFRAMES];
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
    /* 0x40 */ int Unknown40; // nothing uses it
    /* 0x44 */ short buf[2 * XA_BLOCKFRAMES];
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
    /* 0x3A */ char Unknown3A[2]; // nothing uses it
    /* 0x3C */ short buf[XA_BLOCKFRAMES];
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
    /* 0x2 */ char Unknown02[2]; // nothing uses it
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
    /* 0x00 */ int Unknown00; // nothing uses it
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

// A mixer voice.
struct SNDMIXVOICE {
    /* 0x00 */ unsigned char status;    // MIXVOICE_...
    /* 0x01 */ signed char gainchanged; // the gains have to be ramped in the next slice
    /* 0x04 */ int fxlevel;             // descriptive: how much of the voice goes to the effect, 1.15 fixed point
    /* 0x08 */ int wetbusgain;          // the gain of the effect send: volprev times fxlevel
    /* 0x0C */ int volprev;             // descriptive: the volume in use
    /* 0x10 */ int vol;                 // descriptive: the volume to ramp to
    /* 0x14 */ int drybusgainprev[6];   // the gains in use, by output
    /* 0x2C */ int drybusgain[6];       // the gains to ramp to
    /* 0x44 */ SFILTERNODE* filterhead;
    /* 0x48 */ int (*unpackgetframe)(void* pstate);
    /* 0x4C */ SFILTERNODE* pups;    // the decoder
    /* 0x50 */ void* ptss;           // the time stretcher: always 0, this version has none
    /* 0x54 */ RSFSTATE* prss;       // MIX_setpitch's resampler
    /* 0x58 */ CLIPSTATE* pcs;       // descriptive: MIX_setclip's filter; MIX_playinit doesn't clear it
    /* 0x5C */ LPFRCSTATE* plps;     // MIX_setlowpass's filter
    /* 0x60 */ HPFSTATE* phps;       // MIX_sethighpass's filter
};

// The settings MIX_create creates the software mixer with.
struct MIXCONFIG {
    // The names are descriptive.
    /* 0x0 */ int outputrate;
    /* 0x4 */ unsigned char numvoices;
    /* 0x5 */ unsigned char numoutputs;
    /* 0x6 */ unsigned char Unknown6; // the driver sets it to 0
    /* 0x8 */ void (*voicestopped)(int voice); // told each voice that has ended
};

// The software mixer's state.
struct SNDMIXSTATE {
    /* 0x000 */ MIXCONFIG mc;
    /* 0x00C */ short outputframeincr;
    /* 0x00E */ unsigned char resamplequality;
    /* 0x010 */ void (*fxclear)(void); // descriptive: clears the effect send
    /* 0x014 */ void (*fxsend)(SNDMIXVOICE* psmv, int frames, short* psrc, int offset); // descriptive: a voice's share
    /* 0x018 */ void (*fxadd)(int frames);       // runs the effect and adds it to the outputs
    /* 0x01C */ int* pfxdest;                    // descriptive: when set, the send is copied here and no delay line runs
    /* 0x020 */ UnpackInit filterunpackinit[27]; // indexed by UNPACK_format + UNPACK_way to play it
    /* 0x08C */ int filterunpacksize[27];
    /* 0x0F8 */ void* punalignedtempbuf[2];
    /* 0x100 */ short* ptempbuf[2];
    /* 0x108 */ void* punalignedmixbuf[6];
    /* 0x120 */ int* pmixbuf[6];
    /* 0x138 */ char Unknown138[0x1C8 - 0x138]; // nothing uses it
    /* 0x1C8 */ SNDMIXVOICE* smv;
    /* 0x1CC */ void (*mix)(int frames, int gain, short* psrc, int* pdst);
};

// The effect send's buffers.
struct SNDFXSTATE { // descriptive name
    /* 0x0000 */ int bus[3][MIX_MAXFRAMES]; // the send, then the two delay stages' outputs
    /* 0x1800 */ int idle;                  // slices since something was added
};

// One delay line of the effect.
struct SNDFXDELAY { // descriptive name
    // Both positions run backward through the buffer, so each is also the number of frames before it wraps.
    /* 0x00 */ int writepos;
    /* 0x04 */ int readpos;
    /* 0x08 */ int size; // of the buffer, in frames
    /* 0x0C */ int* pbuf;
    // The gains are in 128ths.
    /* 0x10 */ int feedback;
    /* 0x14 */ int negfeedback; // -feedback
    /* 0x18 */ int accumulator; // the low-pass filter, with the names of LPFRC: its last output
    /* 0x1C */ int leakage;     // how much of it is kept
    /* 0x20 */ int inverse;     // the share of the new sample
};

// The settings of one delay line.
struct SNDFXDELAYCONFIG { // descriptive name
    /* 0x0 */ unsigned char time[2]; // the delay in milliseconds, big endian
    /* 0x2 */ signed char feedback;  // 127ths
    /* 0x3 */ signed char leakage;   // of the low-pass filter, 127ths
};

// The effect's settings.
struct SNDFXCONFIG { // descriptive name
    /* 0x0 */ char id[2]; // "FX"
    /* 0x2 */ char Unknown2[2]; // nothing reads it
    /* 0x4 */ unsigned char numdelays[3]; // by stage
    /* 0x7 */ unsigned char gain; // of all the low-pass filters: 250 leaves them as they are
    /* 0x8 */ SNDFXDELAYCONFIG delay[FX_MAXDELAYS];
};

extern SNDMIXSTATE sndmix;
extern SNDFXSTATE sndfx;
extern SNDFXDELAY sndfxdelaylines[FX_MAXDELAYS]; // descriptive name
extern int sndfxnumdelays[3];                    // descriptive name: the delay lines in use, by stage

extern "C" {
void MIXI_calcwetgain(SNDMIXVOICE* psmv); // descriptive name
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
void MIX_setvol(int voice, int vol, short* gains); // descriptive name
void MIX_audioslice(short** poutput, int frames);
void MIXI_clearfx(void); // descriptive name
void MIXI_fxsend(SNDMIXVOICE* psmv, int frames, short* psrc, int offset); // descriptive name
void MIXI_fxadd(int frames); // descriptive name
void MIX_setfxdest(int* pbuf);
void MIX_setfxlevel(int voice, int level); // descriptive name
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
int SFILTER_unpackxalfloop(void* pstate, int framestoup, short* psrc, short* pdst, int requester); // descriptive name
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
int SFILTER_takeframes(int have, short* pbuf, int want, short** ppdst); // descriptive name
void SNDI_decodexa(XADECODE* pxa); // descriptive name
int SFILTER_clip(void* pstate, int frames, short* psrc, short* pdst, int requester);
void SFILTER_clipinit(CLIPSTATE* state);
void SFILTER_clipsetlevel(CLIPSTATE* state, int level);
void MIXI_convertfloatto16(int frames, float* psrc, short* pdst); // descriptive name: floats to 16-bit samples
void MIXI_convertmixto16(int frames, int* psrc, short* pdst); // descriptive name: mix buffer to 16-bit samples
void SNDI_lpfRC(LPFRC* plpf, int frames, short* pdata); // descriptive name
int SFILTER_lpfRC(void* pstate, int frames, short* psrc, short* pdst, int requester);
void SFILTER_modifyLPFRC(LPFRCSTATE* plps, float ratio);
void SFILTER_createLPFRC(LPFRCSTATE* plps);
void SNDI_fir8(FIRSTATE* pfir, int frames, short* psrc, short* pdst);
void SFILTER_createHPFFIR8(HPFSTATE* phps);
void SFILTER_calcHPFFIR8(HPFSTATE* phps, int frequency, int rate); // descriptive name
void SFILTER_modifyHPFFIR8(HPFSTATE* phps, int frequency, int rate);
void SFILTER_modifyHPFFIR8gain(HPFSTATE* phps, int frequency, int rate, float gain); // descriptive name
int SFILTER_hpfFIR8(void* pstate, int frames, short* psrc, short* pdst, int requester);
void SFILTER_rsfnearest(RSFSTATE* prss, int frames, short* psrc, short* pdst); // descriptive name
void SFILTER_rsflinear(RSFSTATE* prss, int frames, short* psrc, short* pdst); // descriptive name
void SFILTER_rsfsetpitch(RSFSTATE* prss, int incrementor);
int SFILTER_rsf(void* pstate, int frames, short* psrc, short* pdst, int requester);
void SFILTER_rsfinit(RSFSTATE* prss, int cpu, int method);
int SFILTER_ft16(void* pstate, int frames, short* psrc, short* pdst, int requester);
void MIX_initreverb(int rate, SNDFXCONFIG* config);
void MIX_restorereverb(void);
void MIXI_addbuffer(int frames, int* psrc, int* pdst); // descriptive name: adds psrc to pdst
void MIXI_rundelay(SNDFXDELAY* pdelay, int frames, int* psrc, int* pdst); // descriptive name
}

void SFILTER_ft16init(FT16STATE* ps);
void SNDMIX_setmasterlowpass(float ratio);

#endif
