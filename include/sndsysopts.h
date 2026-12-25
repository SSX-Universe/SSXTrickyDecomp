#ifndef SNDSYSOPTS_H
#define SNDSYSOPTS_H

// The sound library's set-up values: SNDSYS_getopts fills them with the defaults, SNDSYS_setopts applies them. Type and
// member names from EA's PSP debug info (SNDSYSOPTS), lined up by offset and use; the rest stays Unknown.

// The settings.
typedef struct SNDSYSSET {
    /* 0x00 */ char Unknown00[4]; // nothing uses it
    /* 0x04 */ unsigned short maxbanks;
    /* 0x06 */ unsigned short outputrate;
    /* 0x08 */ unsigned short outputrateiopcpu;
    /* 0x0A */ unsigned char voicesmaincpu;
    /* 0x0B */ unsigned char voicesiopcpu;
    /* 0x0C */ unsigned char voicesspu;
    /* 0x0D */ char Unknown0D[5]; // nothing uses it
    /* 0x12 */ unsigned char Unknown12; // this and 0x14 are 0 in the default settings
    /* 0x13 */ unsigned char loadiopmodules;
    /* 0x14 */ unsigned char Unknown14; // see 0x12
    /* 0x15 */ unsigned char resamplequality;
    /* 0x16 */ unsigned char iopcpuresamplequality;
    /* 0x17 */ unsigned char routemaincpufxtoiopcpu; // the mixer's effect send goes to the IOP
    /* 0x18 */ char Unknown18[2]; // nothing uses it
    /* 0x1A */ unsigned char maxstreams;
    /* 0x1B */ unsigned char outputchannels;
    /* 0x1C */ unsigned char outputlfe;
    /* 0x1D */ unsigned char outputspdifmode;
    /* 0x1E */ unsigned char dtsquality;
    /* 0x1F */ unsigned char numrendermodes;
    /* 0x20 */ unsigned short rendermode[6];
    // The PSP's names for the two members in this place; nothing uses them.
    /* 0x2C */ unsigned int arampooladdr;
    /* 0x30 */ int arampoolsize;
    /* 0x34 */ unsigned int fastramaddr;
    /* 0x38 */ int fastramsize;
    /* 0x3C */ char* iopmodulepath;
    /* 0x40 */ unsigned short virtualspkrcfg3d[6][6]; // speaker azimuths, by output channel count - 1
    /* 0x88 */ char Unknown88[0x48]; // nothing uses it
} SNDSYSSET;

// The output capabilities.
typedef struct SNDSYSCAP {
    /* 0x00 */ unsigned short outputratemin;
    /* 0x02 */ unsigned short outputratemax;
    /* 0x04 */ unsigned char outputchannelsmin;
    /* 0x05 */ unsigned char outputchannelsmax;
    /* 0x06 */ unsigned char voicesmaincpumax;
    /* 0x07 */ unsigned char voicesiopcpumax;
    /* 0x08 */ unsigned char voicesspumax;
    /* 0x09 */ char Unknown09[3]; // nothing uses it
    /* 0x0C */ unsigned char Unknown0C; // SNDPLATFORM_outputcaps sets it to 0
    /* 0x0D */ char Unknown0D[6]; // nothing uses it
    /* 0x13 */ unsigned char numrendermodes;
    /* 0x14 */ unsigned short rendermode[6];
} SNDSYSCAP;

// The callbacks.
typedef struct SNDSYSVEC {
    // The PSP's names for the first two and the last two members; nothing uses them.
    /* 0x00 */ void* aramalloc;
    /* 0x04 */ void* aramfree;
    /* 0x08 */ int (*Unknown08)(void); // the game sets it to a function that returns 0
    /* 0x0C */ void (*abortmsg)(char* msg); // where SNDSYS_vectortoreal puts SNDREAL_abortmsg; 0x08 in the PSP's struct
    /* 0x10 */ void* profileenter;
    /* 0x14 */ void* profileleave;
} SNDSYSVEC;

typedef struct SNDSYSOPTS {
    /* 0x00 */ struct SNDSYSCAP cap;
    /* 0x20 */ struct SNDSYSSET set;
    /* 0xF0 */ struct SNDSYSVEC vec;
} SNDSYSOPTS;

#endif /* SNDSYSOPTS_H */
