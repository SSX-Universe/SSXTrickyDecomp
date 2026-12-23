#ifndef SND_INTERNAL_H
#define SND_INTERNAL_H

#include "smath64.h"
#include "snd2.h"

struct BANKVER5 {
    /* 0x00 */ char Unknown00[6];
    /* 0x06 */ unsigned short numpatches;
    /* 0x08 */ int hdrsize;
    /* 0x0C */ char Unknown0C[8];
    /* 0x14 */ int patch[1];
};

struct BankEntry {
    /* 0x00 */ BANKVER5* phdr;
    /* 0x04 */ char Unknown04[8];
    /* 0x0C */ signed char locked;
    /* 0x0D */ char Unknown0D[3];
};

struct SNDMEMREC {
    /* 0x00 */ unsigned int addr;
    /* 0x04 */ int size;
};

struct SNDMEMSTATE {
    /* 0x00 */ char* pheap;
    /* 0x04 */ SNDMEMREC* r;
    /* 0x08 */ int heapsize;
    /* 0x0C */ unsigned int endaddr;
    /* 0x10 */ int lowmark;
    /* 0x14 */ int Unknown14;
};

// One step of a volume envelope.
struct ENVELOPE {
    /* 0x0 */ int duration; // 100 Hz ticks
    /* 0x4 */ int targetvol;
};

// One queued request of a stream.
struct SNDSTREAMREQUEST {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ int sndrequesthandle; // the low byte is the stream
    /* 0x08 */ char Unknown08[0x24];
};

// A stream.
struct SNDSTREAMCHANNEL {
    /* 0x00 */ SNDSTREAMREQUEST* Unknown00; // the requests
    /* 0x04 */ char Unknown04[0x12];
    /* 0x16 */ signed char Unknown16; // how many there are
};

// One effect bus record.
struct SNDFXBUS {
    /* 0x0 */ int Unknown00;
    /* 0x4 */ signed char Unknown04; // three levels
    /* 0x5 */ signed char Unknown05;
    /* 0x6 */ signed char Unknown06;
    /* 0x7 */ char Unknown07;
    /* 0x8 */ int Unknown08; // the settings of effect type 1, or the reverb delay
    /* 0xC */ int Unknown0C; // the reverb feedback
};

struct SoundChannel {
    /* 0x00 */ int handle;
    /* 0x04 */ short voices[6];
    /* 0x10 */ short patnum;
    /* 0x12 */ short bhandle;
    /* 0x14 */ unsigned int frames;
    /* 0x18 */ int sustainend;
    /* 0x1C */ unsigned short azimuth;
    /* 0x1E */ short elevation;
    /* 0x20 */ unsigned short samplerate;
    /* 0x22 */ unsigned char samplerep;
    /* 0x23 */ unsigned char numchan;
    /* 0x24 */ unsigned short rendermode;
    /* 0x26 */ unsigned char ismaster;
    /* 0x27 */ char Unknown27;
    /* 0x28 */ short masterchan;
    /* 0x2A */ unsigned char patchkey; // nonzero for the voices of a multi-key patch
    /* 0x2B */ signed char pitchbend;
    /* 0x2C */ unsigned int timestamp; // audiotick when the channel was last taken or freed
    /* 0x30 */ int fadePer100Hz;
    /* 0x34 */ int Unknown34;
    /* 0x38 */ int programmedVol; // 16.16 fixed point
    /* 0x3C */ int envpertick;
    /* 0x40 */ int envvol;      // 16.16 fixed point
    /* 0x44 */ int envduration; // 100 Hz ticks left in the current envelope step
    /* 0x48 */ signed char builtinvol;
    /* 0x49 */ signed char finalvol;
    /* 0x4A */ unsigned short builtinazimuth;
    /* 0x4C */ unsigned char priority;
    /* 0x4D */ signed char numenvelopes;
    /* 0x4E */ signed char curenvelope;
    /* 0x4F */ signed char releaseenvelope;
    /* 0x50 */ unsigned short azimuthOffsets[6];
    /* 0x5C */ signed char Unknown5C[1];    // the patch's fx level, per fx bus
    /* 0x5D */ signed char progfxlevel[1];  // per fx bus
    /* 0x5E */ signed char Unknown5E[1];    // the levels SNDI_calcfxlevel works out, per fx bus
    /* 0x5F */ signed char Unknown5F[1];
    /* 0x60 */ signed char Unknown60[1];
    /* 0x61 */ unsigned char vollfolength;
    /* 0x62 */ unsigned char pitchlfolength;
    /* 0x63 */ unsigned char curvollfoentry;
    /* 0x64 */ unsigned char curpitchlfoentry;
    /* 0x65 */ signed char status;
    /* 0x66 */ unsigned short timemult;
    /* 0x68 */ ENVELOPE* paenvelope;
    /* 0x6C */ signed char* pvoltable;
    /* 0x70 */ signed char* pbendtable;
    /* 0x74 */ signed char* pvollfo;
    /* 0x78 */ signed char* ppitchlfo;
    /* 0x7C */ short pitchlfodepth;
    /* 0x7E */ short bendrange;
    /* 0x80 */ short initialdetune;
    /* 0x82 */ unsigned short detunepitch; // iSNDcalcpitch caches the linear detune here
    /* 0x84 */ unsigned short progpitch;
    /* 0x86 */ unsigned short finalpitch; // detunepitch * progpitch >> 12
};

// The settings block (SSX 3's SNDSYSOPTS.set); SoundGlobals' members from 0x20 name its fields.
struct SNDSYSSET {
    /* 0x00 */ char Unknown00[4];
    /* 0x04 */ unsigned short maxbanks;
    /* 0x06 */ unsigned short outputrate;
    /* 0x08 */ unsigned short outputrateiopcpu;
    /* 0x0A */ unsigned char voicesmaincpu;
    /* 0x0B */ unsigned char voicesiopcpu;
    /* 0x0C */ unsigned char voicesspu;
    /* 0x0D */ char Unknown0D[8];
    /* 0x15 */ unsigned char resamplequality;
    /* 0x16 */ unsigned char iopcpuresamplequality;
    /* 0x17 */ char Unknown17[3];
    /* 0x1A */ unsigned char maxstreams;
    /* 0x1B */ unsigned char outputchannels;
    /* 0x1C */ unsigned char outputlfe;
    /* 0x1D */ unsigned char outputspdifmode;
    /* 0x1E */ unsigned char dtsquality;
    /* 0x1F */ char Unknown1F[0x34 - 0x1F];
    /* 0x34 */ unsigned int fastramaddr;
    /* 0x38 */ int fastramsize;
    /* 0x3C */ char Unknown3C[0xD0 - 0x3C];
};

struct SoundGlobals {
    // The output capabilities (SSX 3's SNDSYSCAP).
    /* 0x000 */ unsigned short outputratemin;
    /* 0x002 */ unsigned short outputratemax;
    /* 0x004 */ unsigned char outputchannelsmin;
    /* 0x005 */ unsigned char outputchannelsmax;
    /* 0x006 */ unsigned char voicesmaincpumax;
    /* 0x007 */ unsigned char voicesiopcpumax;
    /* 0x008 */ unsigned char voicesspumax;
    /* 0x009 */ char Unknown09[3];
    /* 0x00C */ unsigned char Unknown0C;
    /* 0x00D */ char Unknown0D[6];
    /* 0x013 */ unsigned char capnumrendermodes;
    /* 0x014 */ unsigned short caprendermode[6];
    // The settings, up to 0xF0: a SNDSYSSET as a whole.
    /* 0x020 */ char Unknown20[4];
    /* 0x024 */ unsigned short maxbanks;
    /* 0x026 */ unsigned short outputrate;
    /* 0x028 */ unsigned short outputrateiopcpu;
    /* 0x02A */ unsigned char voicesmaincpu;
    /* 0x02B */ unsigned char voicesiopcpu;
    /* 0x02C */ unsigned char voicesspu;
    /* 0x02D */ char Unknown2D[0x32 - 0x2D];
    /* 0x032 */ unsigned char Unknown32;
    /* 0x033 */ unsigned char loadiopmodules;
    /* 0x034 */ unsigned char Unknown34;
    /* 0x035 */ unsigned char resamplequality;
    /* 0x036 */ unsigned char iopcpuresamplequality;
    /* 0x037 */ unsigned char Unknown37; // the mixer's effect send goes to the IOP; picks which of a bus's levels SNDI_calcfxlevel uses
    /* 0x038 */ char Unknown38[2];
    /* 0x03A */ unsigned char maxstreams;
    /* 0x03B */ unsigned char outputchannels;
    /* 0x03C */ unsigned char outputlfe;
    /* 0x03D */ unsigned char outputspdifmode;
    /* 0x03E */ unsigned char dtsquality;
    /* 0x03F */ unsigned char numrendermodes;
    /* 0x040 */ unsigned short rendermode[6];
    /* 0x04C */ char Unknown4C[0x54 - 0x4C];
    /* 0x054 */ unsigned int fastramaddr;
    /* 0x058 */ int fastramsize;
    /* 0x05C */ char* iopmodulepath;
    /* 0x060 */ unsigned short virtualspkrcfg3d[6][6]; // speaker azimuths, by output channel count - 1
    /* 0x0A8 */ char UnknownA8[0x108 - 0xA8];
    /* 0x108 */ SNDSYSSET prevset; // the settings before the last change
    /* 0x1D8 */ signed char installed;
    /* 0x1D9 */ signed char mastervol;
    /* 0x1DA */ char Unknown1DA;
    /* 0x1DB */ volatile unsigned char incritical; // shared with the sound thread
    /* 0x1DC */ signed char numserverclients100hz;
    /* 0x1DD */ signed char numserverclients;
    /* 0x1DE */ char Unknown1DE;
    /* 0x1DF */ unsigned char Unknown1DF; // the CPU byte the mixer's decoders and resampler get
    /* 0x1E0 */ short voicestotal;
    /* 0x1E2 */ char Unknown1E2[2];
    /* 0x1E4 */ volatile unsigned int audiotick; // counts the 100 Hz server's runs; shared with the sound thread
    /* 0x1E8 */ char Unknown1E8[4];
    /* 0x1EC */ void (*serverclient100hz[6])(void);
    /* 0x204 */ void (*serverclient[6])(void);
    /* 0x21C */ char Unknown21C[0x240 - 0x21C];
    /* 0x240 */ SoundChannel* chan;
    /* 0x244 */ BankEntry* banklist;
    /* 0x248 */ SNDFXBUS fxbus[1];
    /* 0x258 */ SNDMEMSTATE* mm;
    /* 0x25C */ unsigned short srcchancfg3d[6][6]; // azimuths of a sound's channels, by channel count - 1
    /* 0x2A4 */ void (*profileenter)(void); // the sound thread calls these around each frame, when set
    /* 0x2A8 */ void (*profileleave)(void);
    /* 0x2AC */ volatile unsigned int servertick; // shared with the sound thread
};

// One timbre of a patch, as SNDI_parsetimbre unpacks its tags.
struct SNDIPATCHHEADER {
    /* 0x00 */ short masterranddetune;
    /* 0x02 */ unsigned char platformver;
    /* 0x03 */ signed char numchan;
    /* 0x04 */ short detune;
    /* 0x06 */ short randdetune;
    /* 0x08 */ signed char velmin;
    /* 0x09 */ signed char velmax;
    /* 0x0A */ signed char keymin;
    /* 0x0B */ signed char keymax;
    /* 0x0C */ signed char priority;
    /* 0x0D */ signed char basekey;
    /* 0x0E */ signed char releaseenvelope;
    /* 0x0F */ signed char numenvelopes;
    /* 0x10 */ signed char bendrange;
    /* 0x11 */ signed char pan;
    /* 0x12 */ signed char randpan;
    /* 0x13 */ unsigned char samplerep;
    /* 0x14 */ signed char vol;
    /* 0x15 */ signed char randvol;
    /* 0x16 */ signed char fxlevel0;
    /* 0x17 */ signed char numuserdata;
    /* 0x18 */ unsigned short rendermode;
    /* 0x1A */ signed char initialenvvol;
    /* 0x1B */ unsigned char lfovollength;
    /* 0x1C */ signed char lfovolrand;
    /* 0x1D */ unsigned char lfopitchlength;
    /* 0x1E */ unsigned char lfopitchrand;
    /* 0x1F */ signed char panmult;
    /* 0x20 */ signed char* pvoltable;
    /* 0x24 */ signed char* pbendtable;
    /* 0x28 */ ENVELOPE* penvelope;
    /* 0x2C */ signed char* plfovol;
    /* 0x30 */ signed char* plfopitch;
    /* 0x34 */ void* puserdata[4];
    /* 0x44 */ int userdatasize[4];
    /* 0x54 */ short lfopitchdepth;
    /* 0x56 */ unsigned short samplerate;
    /* 0x58 */ unsigned int totalframes;
    /* 0x5C */ int sustainstart;
    /* 0x60 */ int sustainend;
    /* 0x64 */ int* paudioramaddr;
    /* 0x68 */ int sampleoffset[6];
    /* 0x80 */ unsigned short azimuth[6];
    /* 0x8C */ void* ptimbre;
};

// The start of a tagged patch in a bank; its timbres' tags follow.
struct TAGGEDPATCH {
    /* 0x0 */ short id;
    /* 0x2 */ unsigned char platform;
    /* 0x3 */ unsigned char flags;
};

struct SNDSAMPLEFORMAT {
    /* 0x0 */ unsigned short samplerate;
    /* 0x2 */ unsigned char channels;
    /* 0x3 */ unsigned char samplerep; // the codec
};

struct SNDSAMPLEDESC {
    /* 0x0 */ unsigned int totalframes;
    /* 0x4 */ void* psamples[6];
};

struct SNDPACKET {
    /* 0x00 */ SNDSAMPLEFORMAT ssf;
    /* 0x04 */ unsigned int numframes : 31;
    /* 0x04 */ unsigned int continuation : 1;
    /* 0x08 */ int sizeofsamples;
    /* 0x0C */ void* psamples[6];
};

// Sample attributes.
struct SNDSAMPLEATTR {
    /* 0x00 */ short detune;
    /* 0x02 */ signed char priority;
    /* 0x03 */ signed char vol;
    /* 0x04 */ signed char pan;
    /* 0x05 */ signed char fxlevel0;
    /* 0x06 */ signed char bendrange;
    /* 0x07 */ unsigned char platformver;
    /* 0x08 */ unsigned short rendermode;
    /* 0x0A */ char padchar[2];
    /* 0x0C */ unsigned short azimuth[6];
    /* 0x18 */ void* ptsdata[6];
    /* 0x30 */ int tsdatasize[6];
    /* 0x48 */ void* puserdata[4];
    /* 0x58 */ int userdatasize[4];
};

// One tag of a tagged patch header; SNDI_gettag steps through them.
struct SNDTAGINFO {
    /* 0x00 */ unsigned char* ptag;
    /* 0x04 */ int tagtype;
    /* 0x08 */ int tagval; // the value, for a tag of 4 bytes or less
    /* 0x0C */ void* tagptr;
    /* 0x10 */ unsigned int tagsize;
};

// A queued packet.
struct SNDPACKETENTRY {
    /* 0x00 */ int handle;
    /* 0x04 */ int numframes : 31;
    /* 0x04 */ int continuation : 1;
    /* 0x08 */ void* psamples[6];
};

// A packet player's channel. Shared with the interrupt thread: the volatile members are the ones its side
// (SNDPKTPLAYI_get, SNDPKTPLAYI_freeframes, SNDPKTPLAYI_voicetopackethandle) reads or writes.
struct SNDPACKETCHAN {
    /* 0x00 */ volatile int shandle; // the bank sound playing the channel
    /* 0x04 */ int lastpackethandle;
    /* 0x08 */ volatile short playpacket[6];
    /* 0x14 */ volatile short outstandingpackets[6];
    /* 0x20 */ volatile short maxpackets;
    /* 0x22 */ volatile signed char masterpacketchan;
    /* 0x23 */ unsigned char Unknown23; // cleared once the master channel has taken the last packet
    /* 0x24 */ volatile short releasepacket;
    /* 0x26 */ short submitpacket;
    /* 0x28 */ volatile unsigned int totalframes;
    /* 0x2C */ volatile unsigned int outstandingframes;
    /* 0x30 */ void* pplatformmem;
    /* 0x34 */ void (*preleasefunc)(void* data, void* clientdata);
    /* 0x38 */ void (*pframesfunc)(int chan, int frames, void* clientdata);
    /* 0x3C */ void* pclientdata;
    /* 0x40 */ SNDSAMPLEFORMAT sampleformat;
    /* 0x44 */ void* ptsdata[6]; // SNDPKTPLAY_stop frees these
    /* 0x5C */ SNDPACKETENTRY pe[1];
};

extern SoundGlobals D_00350FB8;
extern SNDPACKETCHAN* D_00358C38[]; // the packet players' channels
extern int D_00351270;              // the count in the high bytes of the last handle given out
extern short D_00351278[];          // the channels SNDVOICEI_alloc has picked so far
extern unsigned char D_00351288[];  // the fractional semitone steps iSNDdetunetolinear scales by
extern unsigned char D_00351390;    // the last patch key SNDBANKI_findfreekey gave out
extern signed char D_00351388[];    // the envelope of a patch that has none
extern signed char D_00351398[256][6]; // each speaker's volume by azimuth
extern unsigned int D_00351A98[6];  // the random number generator's state

int SNDVOICEI_isreserved(int voice, int count);
int SNDVOICEI_alloc(int numchan, int priority, int* handle, int first, int end);
void SNDVOICEI_free(int voice);
int SNDVOICEI_get(int handle);
int SNDDRV_getmastervoice(int voice);
int SNDDRV_getsamplechan(int voice);
void iSNDcalcvol(int channel);
int iSNDdetunetolinear(int detune);
void iSNDcalcpitch(int key);
int iSNDpatchkey(int voice, int* key);
int SNDpitchbend(int handle, int bend);
int SNDBANKI_findfreekey(void);
unsigned int iSNDrandom(void);
int randrange(int range);
int SNDI_validrendermode(int* index, SNDIPATCHHEADER* patch);
SNDSTREAMCHANNEL* SNDSTRMI_getstreamptr(int handle);
SNDSTREAMREQUEST* SNDSTRMI_getrequestptr(int handle);
void* SNDMEMI_allocz(int size);
void SNDMEMI_free(void* mem);
int SNDBANKI_userdatacallback(SNDIPATCHHEADER* patch, int type);
int SNDI_gettag(SNDTAGINFO* info);
int SNDI_parsetimbre(void** cursor, SNDIPATCHHEADER* patch);
void SNDI_patchtohdr(void* bank, TAGGEDPATCH* patch, SNDSAMPLEFORMAT* format, SNDSAMPLEATTR* attr, SNDSAMPLEDESC* desc);
int SNDBANKI_playtimbre(int bhandle, int patnum, void* bank, struct SNDPLAYOPTS* options, SNDIPATCHHEADER* patch,
                        int keynum, int velocity, int detune);
int SNDBANKI_playpatch(void* bank, TAGGEDPATCH* patch, int bhandle, int patnum, struct SNDPLAYOPTS* options);
int SNDI_pantoazimuth(int pan);
void SNDPLATFORM_getvoicerange(int rendermode, int* first, int* end);
int SNDPKTPLAYI_gethighchannel(int key, int numchan);
int SNDPKTPLAYI_overhead(int channels);
void* SNDPKTPLAYI_get(int chan, int platchan, int* numframes, int* continuation);
void SNDPKTPLAYI_freeframes(int chan, int platchan, int frames);
int SNDPLATFORM_packetoverhead(void);
int SNDPLATFORM_packetplaycreate(int handle, void* mem);
int SNDPLATFORM_packetplaydestroy(int handle);
int SNDPLATFORM_packetplay(int chan, int voice, int timemult, int pad2, int lowpasscutoff, int highpasscutoff,
                           SNDSAMPLEFORMAT* format, void** ptsdata);
int SNDI_getb(void* data, int size);
int SNDPKTPLAYI_voicetopackethandle(int voice);
int SNDI_cheapsqrt(int value);
int SNDI_findprime(int rate, int time);
float SNDI_sin(float angle);
float SNDI_cos(float angle);
int SNDPLATFORM_stop(int key);
int SNDPLATFORM_setpitch(int key);
int SNDPLATFORM_setfxlevel(int voice, int bus);
int SNDPLATFORM_playtimbre(SNDIPATCHHEADER* patch, void* bank, int voice, int timemult, int pad2, int lowpasscutoff,
                           int highpasscutoff);

extern "C" {
int func_002D24A8(void);
void func_002DECAC(void* dest, const void* src, int size); // copies memory
int SNDPKTPLAY_overhead(int channels);
int SNDPKTPLAY_create(void (*preleasefunc)(void* data, void* clientdata),
                      void (*pframesfunc)(int chan, int frames, void* clientdata), void* pclientdata, void* mem,
                      int memsize);
int SNDPKTPLAY_start(int channel, SNDSAMPLEFORMAT* format, SNDSAMPLEATTR* attr, struct SNDPLAYOPTS* options);
int SNDPKTPLAY_submit(int chan, SNDPACKET* packet);
int SNDPKTPLAY_submitspace(int chan);
int SNDPKTPLAY_purge(int chan, int first, int last);
int SNDPKTPLAY_stop(int chan);
int SNDPKTPLAY_destroy(int chan);
int func_002D65F0(int level);
void func_002D6618(void);
void func_002D68A8(int azimuth, short* volumes);
int SNDPKTPLAY_framesoutstanding(int index);
int SNDPKTPLAY_hardwareframesoutstanding(int index);
int SNDPLATFORM_asyncresolvetimbre(SNDIPATCHHEADER* patch, char* mem, int* start);
int func_002DE4A8(void);
int func_002D0510(void);
int SNDMEMI_percentused(void);
void SNDSYS_service(void);
int SNDfxlevel(int handle, int bus, int value);
int SNDrelease(int handle);
int SND_attrsetdef(SNDSAMPLEATTR* attr);
void SNDI_calcfxlevel(int bus, int voice);
int SNDBANKI_valid(int bank);
}

#endif
