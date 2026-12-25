#ifndef SND_INTERNAL_H
#define SND_INTERNAL_H

#include "smath64.h"
#include "snd.h"
#include "snd2.h"
#include "sndsysopts.h"

typedef struct BANKVER5 {
    /* 0x00 */ int id;
    /* 0x04 */ unsigned char ver;
    /* 0x05 */ char resolved;
    /* 0x06 */ unsigned short numpatches;
    /* 0x08 */ int hdrsize; // the IOP part, then the SPU part, follow the header at this offset
    /* 0x0C */ int spusize;
    /* 0x10 */ int iopcpusize; // from version 5 on
    /* 0x14 */ int patch[1];
} BANKVER5;

typedef struct BANKLIST {
    /* 0x00 */ BANKVER5* phdr;
    /* 0x04 */ char* piopcpumem; // descriptive: the bank's part in IOP memory
    /* 0x08 */ char* pspumem;    // descriptive: the bank's part in SPU memory
    /* 0x0C */ signed char locked;
    /* 0x0D */ char Unknown0D[3];
} BANKLIST;

// How a sample is stored (samplerep, tag 160 of a patch). Descriptive names; the numbers are the bank format's.
#define SAMPLEREP_MICROTALK 4 // speech
#define SAMPLEREP_VAG 5       // the SPU's own ADPCM, the default
#define SAMPLEREP_16BIT 8
#define SAMPLEREP_8BIT 9
#define SAMPLEREP_XA 10 // EA-XA ADPCM
#define SAMPLEREP_MPEG 15

// CHANPUB::status. Descriptive names.
#define CHANSTATUS_FREE 0
#define CHANSTATUS_PLAYING 1
#define CHANSTATUS_ENDED 2 // the master of a multi-key patch, kept until the patch's other channels have ended

// CHANPUB::priority: a packet player's channel, which no other sound may take. The others' are at most 100. Descriptive name.
#define PRIORITY_NEVERTAKEN 101

// SNDUSERDATACBINFO::type: what the user data comes with. Descriptive names.
#define USERDATA_BANKADDED 0
#define USERDATA_PATCHPLAYED 1
#define USERDATA_BANKREMOVED 2
#define USERDATA_STREAM 3

typedef struct SNDMEMREC {
    /* 0x00 */ unsigned int addr;
    /* 0x04 */ int size;
} SNDMEMREC;

typedef struct SNDMEMSTATE {
    /* 0x00 */ char* pheap;
    /* 0x04 */ SNDMEMREC* r;
    /* 0x08 */ int heapsize;
    /* 0x0C */ unsigned int endaddr;
    /* 0x10 */ int lowmark;
    /* 0x14 */ int nummallocs; // counts down from 0
} SNDMEMSTATE;

// A user data block of a patch, as the user-data clients get it (the PSP debug info's type).
typedef struct SNDUSERDATACBINFO {
    /* 0x00 */ int type; // USERDATA_...
    /* 0x04 */ void* pdata;
    /* 0x08 */ int size;
    /* 0x0C */ int shandle;
    /* 0x10 */ int sndstrmrequest;
} SNDUSERDATACBINFO;

// One step of a volume envelope.
typedef struct ENVELOPE {
    /* 0x0 */ int duration; // 100 Hz ticks
    /* 0x4 */ int targetvol;
} ENVELOPE;

// How a sound is played: CHANPUB, SNDIPATCHHEADER and SNDSAMPLEATTR's rendermode has a processor's bit, which is also the
// kind of memory that its samples are in, and one for the speakers. Descriptive names; the numbers are the bank format's.
#define RENDERMODE_MAINCPU 0x4 // the software mixer
#define RENDERMODE_SPU 0x8
#define RENDERMODE_PAN 0x20
#define RENDERMODE_SURROUND 0x40 // two speakers, with the channels behind the listener out of phase
#define RENDERMODE_IOPCPU 0x100
#define RENDERMODE_PLAYERS 0x71C // every bit that says who plays it
#define RENDERMODE_SPEAKERS 0xE0 // and every one for the speakers

// An azimuth from degrees: clockwise from the front, 0x10000 to the circle. Descriptive name.
#define AZIMUTH(degrees) ((degrees) * 0x10000 / 360)

// SNDSYSSET::outputspdifmode. Descriptive names.
#define SPDIF_PCM 1 // two channels
#define SPDIF_DTS 2 // four, or five and the subwoofer

// The flags of the effect functions: a bus's number and the kinds of voices whose effect is meant, all without any.
// Descriptive names.
#define FXFLAG_MAINCPU 0x10
#define FXFLAG_IOPCPU 0x20
#define FXFLAG_SPU 0x40
#define FXFLAG_ALL 0xF8

// SNDFXBUS::type. Descriptive names; the reverbs are the SPU's, which SNDDRV_reverbmode turns into Sony's mode numbers.
#define FXTYPE_NONE 0
#define FXTYPE_CUSTOM 1 // param1 points to the settings
#define FXTYPE_ROOM 5
#define FXTYPE_STUDIOA 10
#define FXTYPE_STUDIOB 20
#define FXTYPE_STUDIOC 30
#define FXTYPE_HALL 40
#define FXTYPE_SPACE 50
#define FXTYPE_PIPE 100
#define FXTYPE_DELAY 110
#define FXTYPE_ECHO 120

// One effect bus record. The members' names are descriptive.
typedef struct SNDFXBUS {
    /* 0x0 */ int type;
    /* 0x4 */ signed char spulevel; // for each kind of voice, 127 for full
    /* 0x5 */ signed char maincpulevel;
    /* 0x6 */ signed char iopcpulevel;
    /* 0x7 */ char Unknown07;
    /* 0x8 */ int param1; // the reverb's delay, or the SNDFXCONFIG of FXTYPE_CUSTOM
    /* 0xC */ int param2; // the reverb's feedback
} SNDFXBUS;

typedef struct CHANPUB {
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
    /* 0x34 */ int fadeTargetVol; // 16.16 fixed point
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
    /* 0x5C */ signed char builtinfxlevel[1]; // descriptive: the patch's level, per fx bus
    /* 0x5D */ signed char progfxlevel[1];    // per fx bus
    // Descriptive: what SNDI_calcfxlevel works out for each kind of voice, per fx bus.
    /* 0x5E */ signed char spufxlevel[1];
    /* 0x5F */ signed char maincpufxlevel[1];
    /* 0x60 */ signed char iopcpufxlevel[1];
    /* 0x61 */ unsigned char vollfolength;
    /* 0x62 */ unsigned char pitchlfolength;
    /* 0x63 */ unsigned char curvollfoentry;
    /* 0x64 */ unsigned char curpitchlfoentry;
    /* 0x65 */ signed char status; // CHANSTATUS_...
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
} CHANPUB;

// The library's globals. Names from the PSP debug info, lined up by offset and use; the volatile members are volatile
// there too.
typedef struct SNDGLOBALSTATE {
    /* 0x000 */ SNDSYSOPTS sso;
    /* 0x108 */ SNDSYSSET prevset; // the settings before the last change
    /* 0x1D8 */ signed char installed;
    /* 0x1D9 */ signed char mastervol;
    /* 0x1DA */ unsigned char inserver; // descriptive: set while the timer service runs
    /* 0x1DB */ volatile unsigned char incritical;
    /* 0x1DC */ signed char numserverclients100hz;
    /* 0x1DD */ signed char numserverclients;
    /* 0x1DE */ signed char numuserdataclients;
    /* 0x1DF */ unsigned char cputypes; // what the mixer's decoders and resampler get
    /* 0x1E0 */ short voicestotal;
    /* 0x1E2 */ char Unknown1E2[2];
    /* 0x1E4 */ volatile unsigned int audiotick; // counts the 100 Hz server's runs
    /* 0x1E8 */ void (*server100hz)(void); // descriptive: what the timer service calls, SNDSYSI_100hzserver unless set
    /* 0x1EC */ void (*serverclient100hz[6])(void);
    /* 0x204 */ void (*serverclient[6])(void);
    /* 0x21C */ void (*userdataclient[4])(struct SNDUSERDATACBINFO* info);
    /* 0x22C */ void (*aemsrestore)(void); // SNDSYS_restore calls the restore functions that are set
    /* 0x230 */ int (*bankremove)(int handle);
    /* 0x234 */ int (*midirestore)(void);
    /* 0x238 */ void (*aemsstreamrestore)(void);
    /* 0x23C */ int (*streamrestore)(void);
    /* 0x240 */ CHANPUB* chan;
    /* 0x244 */ BANKLIST* banklist;
    /* 0x248 */ SNDFXBUS fxbus[1];
    /* 0x258 */ SNDMEMSTATE* mm;
    /* 0x25C */ unsigned short srcchancfg3d[6][6]; // azimuths of a sound's channels, by channel count - 1
    /* 0x2A4 */ void (*profileenter)(void); // the sound thread calls these around each frame, when set
    /* 0x2A8 */ void (*profileleave)(void);
    /* 0x2AC */ volatile unsigned int servertick; // counts the timer service's runs
    /* 0x2B0 */ volatile short currenttimerhz; // the rate servertick counts at
    /* 0x2B2 */ short numskipped; // descriptive: how often the timer service found the library in its critical section
} SNDGLOBALSTATE;

// The tags of a patch: a number, the size, then the value or the data. The common ones are below SNDTAG_PLATFORM. The names
// are descriptive, after the members that get the values; the numbers are the bank format's.
#define SNDTAG_VELMIN 1
#define SNDTAG_VELMAX 2
#define SNDTAG_KEYMIN 3
#define SNDTAG_KEYMAX 4
#define SNDTAG_PRIORITY 6
#define SNDTAG_BASEKEY 7
#define SNDTAG_RELEASEENVELOPE 8
#define SNDTAG_NUMENVELOPES 9
#define SNDTAG_BENDRANGE 10
#define SNDTAG_PAN 12
#define SNDTAG_RANDPAN 13
#define SNDTAG_VOL 14
#define SNDTAG_RANDVOL 15
#define SNDTAG_DETUNE 16
#define SNDTAG_RANDDETUNE 17
#define SNDTAG_VOLTABLE 18
#define SNDTAG_FXLEVEL 19
#define SNDTAG_USERDATA 20
#define SNDTAG_BENDTABLE 23
#define SNDTAG_ENVELOPE 25
#define SNDTAG_INITIALENVVOL 28
#define SNDTAG_LFOVOL 29
#define SNDTAG_LFOVOLLENGTH 30
#define SNDTAG_LFOVOLRAND 31
#define SNDTAG_LFOPITCH 32
#define SNDTAG_LFOPITCHLENGTH 33
#define SNDTAG_LFOPITCHDEPTH 34
#define SNDTAG_LFOPITCHRAND 35
#define SNDTAG_MASTERRANDDETUNE 36
#define SNDTAG_PANMULT 37
#define SNDTAG_PLATFORM 0x80
#define SNDTAG_PLATFORMVER 0x80
#define SNDTAG_CHANNELS 0x82
#define SNDTAG_SAMPLERATE 0x84
#define SNDTAG_TOTALFRAMES 0x85
#define SNDTAG_SUSTAINSTART 0x86
#define SNDTAG_SUSTAINEND 0x87
#define SNDTAG_SAMPLE0 0x88 // each channel's samples
#define SNDTAG_SAMPLE1 0x89
#define SNDTAG_AUDIORAMADDR 0x8A // the samples' address once they are loaded
#define SNDTAG_RENDERMODE 0x8C
#define SNDTAG_SAMPLE2 0x94
#define SNDTAG_SAMPLE3 0x95
#define SNDTAG_TSDATA0 0x98 // each channel's time stretching data
#define SNDTAG_TSDATA1 0x99
#define SNDTAG_TSDATA2 0x9A
#define SNDTAG_TSDATA3 0x9B
#define SNDTAG_AZIMUTH0 0x9C // each channel's, added to the usual one
#define SNDTAG_AZIMUTH1 0x9D
#define SNDTAG_AZIMUTH2 0x9E
#define SNDTAG_AZIMUTH3 0x9F
#define SNDTAG_SAMPLEREP 0xA0
#define SNDTAG_OLDRENDERMODES 0xA1 // an older version's, OLDRENDERMODE_...
#define SNDTAG_SAMPLE4 0xA2
#define SNDTAG_SAMPLE5 0xA3
#define SNDTAG_TSDATA4 0xA4
#define SNDTAG_TSDATA5 0xA5
#define SNDTAG_AZIMUTH4 0xA6
#define SNDTAG_AZIMUTH5 0xA7
// These have no size and no value.
#define SNDTAG_PADDING 0xFC
#define SNDTAG_NEXTTIMBRE 0xFE
#define SNDTAG_END 0xFF

// How many tags SNDI_parsetimbre has room for: the common ones, and those from SNDTAG_PLATFORM on.
#define NUMCOMMONTAGS 38
#define NUMPLATFORMTAGS 40

// SNDTAG_OLDRENDERMODES' bits
#define OLDRENDERMODE_SPU 0x1
#define OLDRENDERMODE_MAINCPU 0x2
#define OLDRENDERMODE_SURROUND 0x40
#define OLDRENDERMODE_PAN 0x80

// One timbre of a patch, as SNDI_parsetimbre unpacks its tags.
typedef struct SNDIPATCHHEADER {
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
} SNDIPATCHHEADER;

// The start of a tagged patch in a bank; its timbres' tags follow.
typedef struct TAGGEDPATCH {
    /* 0x0 */ short id;
    /* 0x2 */ unsigned char platform;
    /* 0x3 */ unsigned char flags;
} TAGGEDPATCH;

typedef struct SNDSAMPLEFORMAT {
    /* 0x0 */ unsigned short samplerate;
    /* 0x2 */ unsigned char channels;
    /* 0x3 */ unsigned char samplerep;
} SNDSAMPLEFORMAT;

typedef struct SNDSAMPLEDESC {
    /* 0x0 */ unsigned int totalframes;
    /* 0x4 */ void* psamples[6];
} SNDSAMPLEDESC;

typedef struct SNDPACKET {
    /* 0x00 */ SNDSAMPLEFORMAT ssf;
    /* 0x04 */ unsigned int numframes : 31;
    /* 0x04 */ unsigned int continuation : 1;
    /* 0x08 */ int sizeofsamples;
    /* 0x0C */ void* psamples[6];
} SNDPACKET;

// Sample attributes.
typedef struct SNDSAMPLEATTR {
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
} SNDSAMPLEATTR;

// One tag of a tagged patch header; SNDI_gettag steps through them.
typedef struct SNDTAGINFO {
    /* 0x00 */ unsigned char* ptag;
    /* 0x04 */ int tagtype;
    /* 0x08 */ int tagval; // the value, for a tag of 4 bytes or less
    /* 0x0C */ void* tagptr;
    /* 0x10 */ unsigned int tagsize;
} SNDTAGINFO;

// A queued packet.
typedef struct SNDPACKETENTRY {
    /* 0x00 */ int handle;
    /* 0x04 */ int numframes : 31;
    /* 0x04 */ int continuation : 1;
    /* 0x08 */ void* psamples[6];
} SNDPACKETENTRY;

// A packet player's channel. Names from the PSP debug info; the volatile members are volatile there too, but for
// pending, which it doesn't have.
typedef struct SNDPACKETCHAN {
    /* 0x00 */ volatile int shandle; // the bank sound playing the channel
    /* 0x04 */ volatile int lastpackethandle;
    /* 0x08 */ volatile short playpacket[6];
    /* 0x14 */ volatile short outstandingpackets[6];
    /* 0x20 */ volatile short maxpackets;
    /* 0x22 */ volatile signed char masterpacketchan;
    // Volatile as two threads use it. Game: SNDPKTPLAY_start and SNDPKTPLAY_submit set it (SYNCTASK_run, SNDSYS_service,
    // SNDSTRMI_service). Sound thread: SNDPKTPLAYI_get reads and clears it (SNDDRV_thread, MIX_audioslice).
    /* 0x23 */ volatile unsigned char pending; // descriptive: the master channel has yet to take the last packet
    /* 0x24 */ volatile short releasepacket;
    /* 0x26 */ volatile short submitpacket;
    /* 0x28 */ volatile unsigned int totalframes;
    /* 0x2C */ volatile unsigned int outstandingframes;
    /* 0x30 */ void* pplatformmem;
    /* 0x34 */ void (*preleasefunc)(void* data, void* clientdata);
    /* 0x38 */ void (*pframesfunc)(int chan, int frames, void* clientdata);
    /* 0x3C */ void* pclientdata;
    /* 0x40 */ SNDSAMPLEFORMAT sampleformat;
    /* 0x44 */ void* ptsdata[6]; // SNDPKTPLAY_stop frees these
    /* 0x5C */ SNDPACKETENTRY pe[1];
} SNDPACKETCHAN;

// A custom filter for MIX_filteradd.
typedef struct SNDFILTERDEF {
    /* 0x00 */ int id;
    /* 0x04 */ int statesize;
    /* 0x08 */ unsigned short priority;
    /* 0x0C */ void (*filterinit)(void* pstate, int id, int channel);
    /* 0x10 */ int (*filter)(void* pstate, int frames, short* psrc, short* pdst, int requester);
    /* 0x14 */ void (*filterrestore)(void* pstate);
} SNDFILTERDEF;

// A queued stream request. Names from the PSP debug info where it has the member; those are volatile there too.
// firstpacket, lastpacket, numchunks and totalchunks aren't in it and have descriptive names. All their direct uses are on the
// game's thread, but the sound thread moves them too: SNDSTRMI_framescallback calls SNDSTRMI_removerequest, which copies whole
// requests. The match of SNDSTRMI_queue needs firstpacket, lastpacket and totalchunks volatile, but not numchunks.
typedef struct SNDSTREAMREQUEST {
    /* 0x00 */ volatile int streamrequestid;  // the file stream's request
    /* 0x04 */ volatile int sndrequesthandle; // the low byte is the stream
    /* 0x08 */ volatile int firstpacket;      // the first packet submitted, -1 before that
    /* 0x0C */ volatile int lastpacket;       // the last one
    /* 0x10 */ volatile unsigned int avgdatarate; // bytes a second
    /* 0x14 */ volatile unsigned int currentframe;
    /* 0x18 */ volatile unsigned int totalframes;
    /* 0x1C */ volatile unsigned int outstandingframes;
    /* 0x20 */ int numchunks;            // the data chunks parsed
    /* 0x24 */ volatile int totalchunks; // how many there are, from the request's count chunk
    /* 0x28 */ volatile short holdtime; // plays once this many milliseconds are buffered; negative: held
    /* 0x2A */ unsigned char continuation;
} SNDSTREAMREQUEST;

// The chunks of a stream's file, each with its size after it.
#define CHUNK_HEADER 0x6C484353 // "SCHl"
#define CHUNK_COUNT 0x6C434353  // "SCCl"
#define CHUNK_DATA 0x6C444353   // "SCDl"
#define CHUNK_END 0x6C454353    // "SCEl"

// SNDSTREAMCHANNEL::state. Descriptive names.
#define STREAMSTATE_IDLE 0
#define STREAMSTATE_PLAYING 1
#define STREAMSTATE_RESTART 2 // the next request has another format: starts again once this one has played

// What SNDSTRMI_queue queues. Descriptive names.
#define STREAMSOURCE_FILE 0
#define STREAMSOURCE_MEM 1
#define STREAMSOURCE_REQUEST 2

// The most bytes that times are worked out from: more, times 1000, wouldn't fit 32 bits. Descriptive name.
#define STREAM_MAXTIMEDBYTES 4000000

// A stream. Names from the PSP debug info where it has the member; those are volatile there where they are here.
// It has no counterpart of prequests, maxrequests and numrequests (descriptive names). The sound thread changes numrequests in
// SNDSTRMI_removerequest. For maxrequests no second thread is known: it is volatile as retail loads it unsigned and then
// extends its sign.
typedef struct SNDSTREAMCHANNEL {
    /* 0x000 */ SNDSTREAMREQUEST* prequests;       // the requests, in the order they play
    /* 0x004 */ int streamhandle;                  // the file stream, or its tap
    /* 0x008 */ volatile int shandle;              // the sound, -1 before it starts
    /* 0x00C */ volatile int packetinstancehandle; // the packet player
    /* 0x010 */ volatile int lastsndrequesthandle;
    /* 0x014 */ volatile signed char state;     // STREAMSTATE_...
    // lbu and a shift in both readers, SNDSTRMI_isheld and SNDSTRMI_queue
    /* 0x015 */ volatile signed char maxrequests; // how many requests there is room for
    // loaded again at 0x2D1A54, right after the store at 0x2D1A4C
    /* 0x016 */ volatile signed char numrequests; // how many there are
    // lbu and shifts, in SNDSTRMI_removerequest at 0x2D19AC
    /* 0x017 */ volatile signed char parsingrequest; // the index of the one being parsed
    /* 0x018 */ volatile signed char fromtap;   // the file stream isn't this one's to destroy
    /* 0x019 */ char Unknown19[3];
    /* 0x01C */ SNDSAMPLEFORMAT cursf;
    /* 0x020 */ SNDSAMPLEFORMAT newsf;
    /* 0x024 */ SNDSAMPLEATTR cursa;
    /* 0x08C */ SNDSAMPLEATTR newsa;
    /* 0x0F4 */ SNDPLAYOPTS po;
    /* 0x10C */ SNDFILTERDEF filter[1];
} SNDSTREAMCHANNEL;

#define MIDI_NUMSEQS 16
#define MIDI_NUMCHANNELS 16 // descriptive name
#define MIDI_NUMPARTIALS 24

// SNDSEQINSTANCE::status, and what SNDseqstatus returns. Descriptive names.
#define SEQSTATUS_FREE 0
#define SEQSTATUS_STOPPED 2
#define SEQSTATUS_PLAYING 3
#define SEQSTATUS_PAUSED 5
#define SEQSTATUS_FADING 6 // only returned

// One MIDI channel of a sequence (PSP debug info, like the three structs after it).
typedef struct SNDMIDICHAN {
    unsigned int azimuth10 : 10;
    unsigned int vol : 7;
    unsigned int bend : 7;
    int patch : 8;
} SNDMIDICHAN;

// A MIDI sequence.
typedef struct SNDSEQINSTANCE {
    /* 0x00 */ unsigned int servertick;
    /* 0x04 */ unsigned int miditick;
    /* 0x08 */ unsigned char* psongpos;
    /* 0x0C */ unsigned char* prepeatpos;
    /* 0x10 */ int seqhandle;
    /* 0x14 */ int progvol; // 16.16 fixed point
    /* 0x18 */ int fadepertick;
    /* 0x1C */ int fadetargetvol;
    /* 0x20 */ unsigned short azimuth;
    /* 0x22 */ unsigned short pitchmult;
    /* 0x24 */ unsigned short tempo;
    /* 0x26 */ unsigned char numrepeats;
    /* 0x27 */ unsigned char nextevent; // ticks until it
    /* 0x28 */ signed char status;      // SEQSTATUS_...
    /* 0x29 */ char pad[3];
    /* 0x2C */ short bhandle;
    /* 0x2E */ short drumbhandle; // negative: channel 9 uses bhandle too
    /* 0x30 */ SNDMIDICHAN smc[MIDI_NUMCHANNELS];
} SNDSEQINSTANCE;

// A note a sequence is playing.
typedef struct SNDMIDIPARTIAL {
    /* 0x0 */ int shandle; // negative when free
    /* 0x4 */ signed char seqindex;
    /* 0x5 */ signed char channel;
    /* 0x6 */ signed char key;
    /* 0x7 */ signed char velocity;
} SNDMIDIPARTIAL;

// The MIDI player's state.
typedef struct SNDMIDISTATE {
    /* 0x000 */ SNDSEQINSTANCE ssi[MIDI_NUMSEQS];
    /* 0x700 */ SNDMIDIPARTIAL smp[MIDI_NUMPARTIALS];
    /* 0x7C0 */ int lasthandle;
} SNDMIDISTATE;

extern SNDSTREAMCHANNEL* sndss[32]; // the streams; SNDSYS_setopts allows 32
extern SNDMIDISTATE sndms;
extern int lastpartial; // the last partial a note was given

int SNDI_midigetseqindex(int handle);
int SNDI_midiupdatefade(int seqindex); // whether the fade stopped the sequence
int SNDI_midiseqover(int seqindex);    // whether none of the sequence's notes sounds any more
void SNDI_midiparsenoteon(int seqindex, SNDMIDICHAN* smc, int channel, int key);
void SNDI_midiparsenoteoff(int seqindex, int channel, int key);
void SNDI_midiparsecontrol(int seqindex, SNDMIDICHAN* smc, int channel, int control);
void SNDI_midiparsepitchbend(int seqindex, SNDMIDICHAN* smc, int channel, int lsb);
void SNDI_midiprocesstick(int seqindex);
void SNDI_midiserver(void);

// Also read from a .c file.
#ifdef __cplusplus
extern "C" {
#endif
extern SNDGLOBALSTATE sndgs;
#ifdef __cplusplus
}
#endif

// Descriptive name: the library's globals. SNDSYS_setopts and SNDPLATFORM_outputset need an inline function for the match.
static inline SNDGLOBALSTATE* getSndGlobals()
{
    return &sndgs;
}

extern SNDPACKETCHAN* sndpps[32]; // the packet players' channels, one for each stream
extern int lasthandle; // the count in the high bytes of the last handle given out
extern short sndvoicereserved[]; // the channels SNDVOICEI_alloc has picked so far
extern unsigned char sndcents[];  // the fractional semitone steps iSNDdetunetolinear scales by
extern unsigned char freekey; // the last patch key SNDBANKI_findfreekey gave out
extern signed char snddefaultenvelope[]; // the envelope of a patch that has none
extern signed char sndspeakervolumes[256][6]; // descriptive name: each speaker's volume by azimuth
extern unsigned int SNDIrandseed[6];  // the random number generator's state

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
void iSNDserveraddclient(void (*callback)(void));
void iSNDserverremoveclient(void (*client)(void));
int SNDpitchbend(int handle, int bend);
int SNDBANKI_findfreekey(void);
unsigned int iSNDrandom(void);
void iSNDserve(void);
void SNDSYSI_100hzserver(void); // steps the clients and the channels, 100 times a second
int randrange(int range);
int SNDI_validrendermode(int* index, SNDIPATCHHEADER* patch);
SNDSTREAMCHANNEL* SNDSTRMI_getstreamptr(int handle);
SNDSTREAMREQUEST* SNDSTRMI_getrequestptr(int handle);
void SNDMEMI_init(void* heap, int size);
void* SNDMEMI_allocz(int size);
void SNDMEMI_free(void* mem);
void SNDBANKI_userdatacallback(SNDIPATCHHEADER* patch, int type);
int SNDBANKI_alloc(void);
void* SNDBANKI_getppatch(BANKVER5* header, int patch);
int SNDBANKI_asyncresolvepatch(int type, TAGGEDPATCH* patch, char* mem, int* state);
int SNDI_gettag(SNDTAGINFO* info);
int SNDI_parsetimbre(void** cursor, SNDIPATCHHEADER* patch);
void SNDI_patchtohdr(void* bank, TAGGEDPATCH* patch, SNDSAMPLEFORMAT* format, SNDSAMPLEATTR* attr, SNDSAMPLEDESC* desc);
int SNDBANKI_playtimbre(int bhandle, int patnum, void* bank, struct SNDPLAYOPTS* options, SNDIPATCHHEADER* patch,
                        int keynum, int velocity, int detune);
int SNDBANKI_playpatch(void* bank, TAGGEDPATCH* patch, int bhandle, int patnum, struct SNDPLAYOPTS* options);
int SNDI_pantoazimuth(int pan);
void SNDPLATFORM_getvoicerange(int rendermode, int* first, int* end);
int SNDPKTPLAYI_gethighchannel(int key, int numchan);
int SNDPKTPLAYI_overhead(int packets);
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
int SNDPLATFORM_setfxlevel(int key, int bus);
int SNDPLATFORM_playtimbre(SNDIPATCHHEADER* patch, void* bank, int voice, int timemult, int pad2, int lowpasscutoff,
                           int highpasscutoff);

#ifdef __cplusplus
extern "C" {
#endif
int SNDSTRMI_numcreated(void);
int SNDCTRL_filteradd(int handle, SNDFILTERDEF* filter);
int SNDCTRL_filterremove(int handle, int order);
void SNDSTRMI_startstream(SNDSTREAMCHANNEL* stream);
int SNDSTRMI_calcdatarate(SNDSAMPLEFORMAT* format); // bytes a second
int SNDSTRMI_destroyall(void);
void SNDSTRMI_removerequest(int request);
void SNDSTRMI_releasecallback(void* frames, void* clientdata);
void SNDSTRMI_framescallback(int chan, int frames, void* clientdata);
int SNDSTRMI_parseheader(int handle, void* chunk);
void SNDSTRMI_parsecount(SNDSTREAMCHANNEL* stream, void* chunk); // descriptive name
void SNDSTRMI_parsedata(SNDSTREAMCHANNEL* stream, void* chunk);
void SNDSTRMI_parseend(SNDSTREAMCHANNEL* stream, void* chunk); // descriptive name
int SNDSTRMI_parsechunk(int handle, void* chunk);
int SNDSTRMI_isheld(SNDSTREAMCHANNEL* stream);
void SNDSTRMI_service(void);
int SNDSTRMI_create(SNDPLAYOPTS* opts, int requests, int packets, void* buffer, int size, int tap, int fromtap);
int SNDSTRMI_queue(int handle, int holdtime, const char* name, int offset, int type);
int SNDI_fxrestore(int flags, int level, int type, int param1, int param2);
int SNDI_fxbuslevel(int flags, int level);
void SNDI_memcpy(void* dest, const void* src, int size); // copies memory
int SNDPKTPLAY_overhead(int packets);
int SNDPKTPLAY_create(void (*preleasefunc)(void* data, void* clientdata),
                      void (*pframesfunc)(int chan, int frames, void* clientdata), void* pclientdata, void* mem,
                      int memsize);
int SNDPKTPLAY_start(int channel, SNDSAMPLEFORMAT* format, SNDSAMPLEATTR* attr, struct SNDPLAYOPTS* options);
int SNDPKTPLAY_submit(int chan, SNDPACKET* packet);
int SNDPKTPLAY_submitspace(int chan);
int SNDPKTPLAY_purge(int chan, int first, int last);
int SNDPKTPLAY_stop(int chan);
int SNDPKTPLAY_destroy(int chan);
int SNDI_curvelevel(int level); // descriptive name
void SNDI_precalcaztospkrvol(void);
void SNDI_aztospkrvol(int azimuth, short* volumes);
int SNDPKTPLAY_framesoutstanding(int index);
int SNDPKTPLAY_hardwareframesoutstanding(int index);
int SNDPLATFORM_asyncresolvetimbre(SNDIPATCHHEADER* patch, char* mem, int* start);
int SNDDRV_transferspace(void); // descriptive name
int SNDSYS_inited(void);
int SNDMEMI_percentused(void);
void SNDSYS_service(void);
void SNDstopall(void);
int SNDfxlevel(int handle, int bus, int level);
int SNDrelease(int handle);
int SND_attrsetdef(SNDSAMPLEATTR* attr);
void SNDI_calcfxlevel(int bus, int voice);
int SNDBANKI_valid(int bank);
#ifdef __cplusplus
}
#endif

// whether SNDREAL_systemtask is added yet (SSX 3's systaskadded)
extern int systaskadded;

#endif
