#ifndef SOUND_SPEECHSYS_H
#define SOUND_SPEECHSYS_H

#include "common.h"
#include "sound/streamsys.h"

// One loaded speech bank ("SpeechBank" is its allocation tag). Size 0x8C; Tricky's layout, not SSX 3's.
class cSpeechBank {
public:
    cSpeechBank();
    ~cSpeechBank();
    int IsBank(int bank);

    /* 0x00 */ int mBank;
    /* 0x04 */ char mName[0x80];
    /* 0x84 */ void* mData;
    /* 0x88 */ int mOwnsData; // nonzero: mData is freed with the bank
};

// Loads a speech bank, or returns 0.
cSpeechBank* LoadSpeechBank(const char* name, void* data);

// The speech system. Only what decompiled code uses is declared.
class cSpeechSys : public cStreamSys {
public:
    cSpeechSys(int MaxBanks, int numStreams, eSOUNDDEF_MODE audioMode); // not decompiled yet; declared for the base
};

// The speech system, set by its constructor.
extern cSpeechSys* D_00343700;
// The number of banks loaded by all channels.
extern int D_00343704;

// One speaking channel ("SpeechInstance" is its allocation tag). Tricky's layout, not SSX 3's. Only what
// decompiled code uses is declared.
class cSpeechInstance {
public:
    void AddBank(const char* name, void* data);
    void Purge();
    int IsPlaying();
    void func_002286D8(int value);
    void func_002286E0(int value);

    /* 0x000 */ int mStream;
    /* 0x004 */ int Unknown004;
    /* 0x008 */ char Unknown008[0xE0];
    /* 0x0E8 */ int Unknown0E8;
    /* 0x0EC */ int mNumBanks;
    /* 0x0F0 */ cSpeechBank* mBanks[150];
    /* 0x348 */ int Unknown348;
    /* 0x34C */ int Unknown34C;
};

#endif /* SOUND_SPEECHSYS_H */
