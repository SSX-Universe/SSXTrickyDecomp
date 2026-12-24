#ifndef SOUND_SPEECHSYS_H
#define SOUND_SPEECHSYS_H

#include "common.h"
#include "math/vector.h"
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

// A sample request for a channel: the bank and the offset in its data file (descriptive).
struct tSpeechSample {
    /* 0x0 */ int mBank;
    /* 0x4 */ int mOffset;
};

// The speech system. Only what decompiled code uses is declared.
class cSpeechSys : public cMusicSys {
public:
    cSpeechSys(int MaxBanks, int numStreams, eSOUNDDEF_MODE audioMode); // not decompiled yet; declared for the base
    ~cSpeechSys();
    // Slot 14, filled by cBXAudio (SSX 3's name): plays a file on a stream at a position.
    virtual int PlayPositional(int stream, const char* name, int offset, t4vect* position, int priority, void* ptr,
                               float radius) = 0;
    void SPEECH_Init(); // starts the speech library and gives it its bank memory
    // Descriptive name: Deletes the speech channels and frees the bank memory.
    void SPEECH_Deinit();
    // Descriptive name: Loads the settings of a speech channel.
    void SPEECH_LoadConfig(int index, const char* section); // loads another section into the channel's instance
    // Descriptive name: Finds a speech sample's bank in the channels and queues the sample.
    int SPEECH_FindBank(tSpeechSample* sample);
    // Descriptive name: turns a channel's timing against the other stream on or off..
    void SPEECH_SetSync(int index, int value);
    // Descriptive name: -1 holds a channel's samples until they are released..
    void SPEECH_SetHold(int index, int value);
    // Descriptive name: Sets the position, speaker and callback for a channel's speech request.
    void SPEECH_SetRequest(int index, t4vect* position, void (*callback)(int), int speaker, float radius);
    // Descriptive name: Clears the four requests of a speech channel.
    void SPEECH_ClearRequests(int index);
    // Descriptive name: Clears the channel's four requests, then purges its speech instance.
    void ClearAndPurge(int index);
    // Descriptive name: Tells whether a speech channel is playing.
    int SPEECH_IsPlaying(int index); // whether the channel is playing
    // Descriptive name: Returns the stream of a speech channel.
    int SPEECH_GetStreamHandle(int index); // the channel's stream, or -1
    // Descriptive name: Tells whether a speech channel has room for the next sample.
    int SPEECH_IsReady(int index);
    // Descriptive name: Updates the two speech channels.
    void SPEECH_Update();
    // Descriptive name: Creates a speech channel.
    void SPEECH_CreateChannel(int index, int stream, const char* section, float* volControl, int syncStream);

    /* 0x3718 */ cSpeechInstance** mSpeechInstance; // a two-pointer new[] array
    /* 0x371C */ void* mBankMem; // "bank mem", set by the speech library start-up
    /* 0x3720 */ void (*mQueueSpeechCallback)(int);
    /* 0x3724 */ int mCallbackIndex;
};

// The speech system, set by its constructor.
// Descriptive name: SSX 3 (descriptive): gpSpeechSys at 0x004A37B4.
extern cSpeechSys* gpSpeechSys;
// The number of banks loaded by all channels.
// Descriptive name: The number of speech banks loaded by all channels.
extern int gNumSpeechBanksLoaded;
// Set while SPEECH_ClearRequests and ClearAndPurge play out a channel.
// Descriptive name: Set while a speech channel's queue is played out.
extern int gPlayingOutSpeech;

// One speaking channel ("SpeechInstance" is its allocation tag). Tricky's layout, not SSX 3's. Only what
// decompiled code uses is declared.
class cSpeechInstance {
public:
    cSpeechInstance(int index, int stream, const char* section, float* volControl, int syncStream);
    void LoadConfig(int index, const char* section); // reads the channel's section of the speech config
    ~cSpeechInstance();
    // Descriptive name: Tells whether the channel has room for the next speech sample.
    int IsReady();
    // Descriptive name: Finds the bank of a speech sample and queues the sample.
    int FindBank(tSpeechSample* sample); // plays the sample, or times it against the other stream (unnamed)
    // Descriptive name: Plays the channel's next speech when it is ready.
    void Update(int value);
    void AddBank(const char* name, void* data);
    void Purge();
    int IsPlaying();
    // Descriptive name: turns the timing against the other stream on or off..
    void SetSync(int value);
    // Descriptive name: -1 holds the samples until they are released..
    void SetHold(int value);
    // Descriptive name. That SPEECH_SetRequest used such an inline is a guess, from its two stores of mPtr.
    void SetPosition(t4vect* position, void* ptr)
    {
        mPosition = position;
        mPtr = ptr;
    }

    /* 0x000 */ int mStream;
    /* 0x004 */ int mSyncStream; // descriptive name: the stream this one's samples are timed against, or -1
    /* 0x008 */ char Unknown008[0x60];
    /* 0x068 */ char mBasePath[0x60]; // SSX 3's name
    /* 0x0C8 */ struct {
        void* mData;
        bool mLoaded; // whether mData was loaded by itself, not found in the headers file
    } mSlots[4];
    /* 0x0E8 */ int mNumSlots;
    /* 0x0EC */ int mNumBanks;
    /* 0x0F0 */ cSpeechBank* mBanks[150];
    /* 0x348 */ int mSync; // descriptive name: whether they are
    /* 0x34C */ int mHold; // descriptive name: -1 holds the samples until they are released
    /* 0x350 */ t4vect* mPosition;
    /* 0x354 */ void* mPtr;
    /* 0x358 */ void* mSlotData[4]; // freed with REAL__MEM_free
    /* 0x368 */ float mRadius; // size 0x36C
};

#endif /* SOUND_SPEECHSYS_H */
