#ifndef SOUND_SPEECHSYS_H
#define SOUND_SPEECHSYS_H

#include "common.h"
#include "sound/musicsys.h"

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

// The speech library's callback for a sample request: the bank holding it, or -1.
int findSpeechBank(int request);

// Loads a speech bank, or returns 0.
cSpeechBank* LoadSpeechBank(const char* name, void* data);

class cSpeechInstance;

// The speech system. Only what decompiled code uses is declared.
class cSpeechSys : public cMusicSys {
public:
    cSpeechSys(int MaxBanks, int numStreams, eSOUNDDEF_MODE audioMode); // not decompiled yet; declared for the base
    ~cSpeechSys();
    void SPEECH_Init(); // starts the speech library and gives it its bank memory
    void func_002288D8();
    void func_00228B88(int index, int value); // calls func_002286D8 of the channel's instance
    int func_00228958(int index);
    void func_00228998();
    void func_00228A00(int index, int a2, int a3, int a4, int a5);

    /* 0x3718 */ cSpeechInstance** mSpeechInstance; // a two-pointer new[] array
    /* 0x371C */ void* mBankMem; // "bank mem", set by the speech library start-up
    /* 0x3720 */ void (*mQueueSpeechCallback)(int);
    /* 0x3724 */ int mCallbackIndex;
};

// The speech system, set by its constructor.
extern cSpeechSys* D_00343700;
// The number of banks loaded by all channels.
extern int D_00343704;

// One speaking channel ("SpeechInstance" is its allocation tag). Tricky's layout, not SSX 3's. Only what
// decompiled code uses is declared.
class cSpeechInstance {
public:
    cSpeechInstance(int index, int stream, int section, int volControl, int a5);
    void LoadConfig(int index, int section); // reads the channel's section of the speech config (not decompiled)
    ~cSpeechInstance();
    int func_002282E0();
    void func_00228370(int value);
    void AddBank(const char* name, void* data);
    void Purge();
    int IsPlaying();
    void func_002286D8(int value);
    void func_002286E0(int value);

    /* 0x000 */ int mStream;
    /* 0x004 */ int Unknown004;
    /* 0x008 */ char Unknown008[0xC0];
    /* 0x0C8 */ struct {
        void* mData;
        int mLoaded;
    } mSlots[4];
    /* 0x0E8 */ int mNumSlots;
    /* 0x0EC */ int mNumBanks;
    /* 0x0F0 */ cSpeechBank* mBanks[150];
    /* 0x348 */ int Unknown348;
    /* 0x34C */ int Unknown34C;
    /* 0x350 */ int Unknown350;
    /* 0x354 */ int Unknown354;
    /* 0x358 */ void* mSlotData[4]; // freed with REAL__MEM_free
    /* 0x368 */ int Unknown368; // size 0x36C
};

#endif /* SOUND_SPEECHSYS_H */
