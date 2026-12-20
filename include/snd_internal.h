#ifndef SND_INTERNAL_H
#define SND_INTERNAL_H

#include "snd2.h"

struct BANKVER5 {
    /* 0x00 */ char pad0[8];
    /* 0x08 */ int hdrsize;
};

struct BankEntry {
    /* 0x00 */ BANKVER5* phdr;
    /* 0x04 */ char pad4[8];
    /* 0x0C */ signed char locked;
    /* 0x0D */ char padD[3];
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
    /* 0x00 */ char pad0[4];
    /* 0x04 */ short voices[64];
    /* 0x84 */ char pad84[4];
};

struct SoundGlobals {
    /* 0x000 */ char pad0[0x24];
    /* 0x024 */ unsigned short maxbanks;
    /* 0x026 */ char pad26[0x1D8 - 0x26];
    /* 0x1D8 */ signed char installed;
    /* 0x1D9 */ char pad1D9[3];
    /* 0x1DC */ signed char numserverclients100hz;
    /* 0x1DD */ signed char numserverclients;
    /* 0x1DE */ char pad1DE[0x1EC - 0x1DE];
    /* 0x1EC */ void (*serverclient100hz[6])(void);
    /* 0x204 */ void (*serverclient[6])(void);
    /* 0x21C */ char pad21C[0x240 - 0x21C];
    /* 0x240 */ SoundChannel* chan;
    /* 0x244 */ BankEntry* banklist;
    /* 0x248 */ char pad248[0x10];
    /* 0x258 */ SNDMEMSTATE* mm;
};

extern SoundGlobals D_00350FB8;

extern "C" {
int func_002DF8C0(void);
int func_002D0510(void);
int SNDMEMI_percentused(void);
unsigned int iSNDdivu64(tSndU64 x, unsigned int divisor);
int SNDBANKI_valid(int bank);
}

#endif
