#ifndef SND_INTERNAL_H
#define SND_INTERNAL_H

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

struct tSndU64 {
    /* 0x00 */ unsigned int lo;
    /* 0x04 */ unsigned int hi;
};

struct SoundChannel {
    /* 0x00 */ int handle;
    /* 0x04 */ short voices[6];
    /* 0x10 */ char Unknown10[0x18];
    /* 0x28 */ short masterchan;
    /* 0x2A */ char Unknown2A[0x65 - 0x2A];
    /* 0x65 */ signed char status;
    /* 0x66 */ char Unknown66[0x88 - 0x66];
};

struct SoundGlobals {
    /* 0x000 */ char Unknown00[0x24];
    /* 0x024 */ unsigned short maxbanks;
    /* 0x026 */ char Unknown26[5];
    /* 0x02B */ unsigned char voicesiopcpu;
    /* 0x02C */ unsigned char voicesspu;
    /* 0x02D */ char Unknown2D[0x1D8 - 0x2D];
    /* 0x1D8 */ signed char installed;
    /* 0x1D9 */ char Unknown1D9[3];
    /* 0x1DC */ signed char numserverclients100hz;
    /* 0x1DD */ signed char numserverclients;
    /* 0x1DE */ char Unknown1DE[2];
    /* 0x1E0 */ short voicestotal;
    /* 0x1E2 */ char Unknown1E2[0x1EC - 0x1E2];
    /* 0x1EC */ void (*serverclient100hz[6])(void);
    /* 0x204 */ void (*serverclient[6])(void);
    /* 0x21C */ char Unknown21C[0x240 - 0x21C];
    /* 0x240 */ SoundChannel* chan;
    /* 0x244 */ BankEntry* banklist;
    /* 0x248 */ char Unknown248[0x10];
    /* 0x258 */ SNDMEMSTATE* mm;
};

struct SNDIPATCHHEADER {
    /* 0x00 */ char Unknown00[0x64];
    /* 0x64 */ int* paudioramaddr;
    /* 0x68 */ int sampleoffset[1];
};

extern SoundGlobals D_00350FB8;

extern "C" {
int func_002D24A8(void);
int func_002DF878(int index);
int func_002DF8A0(int index);
int SNDPLATFORM_asyncresolvetimbre(SNDIPATCHHEADER* patch, char* mem, int* start);
int func_002DE4A8(void);
int func_002E52D0(void);
int func_002E52D8(void);
int func_002E52E0(void);
int func_002DF8C0(void);
int func_002D0510(void);
int SNDMEMI_percentused(void);
unsigned int iSNDdivu64(tSndU64 x, unsigned int divisor);
int SNDBANKI_valid(int bank);
}

#endif
