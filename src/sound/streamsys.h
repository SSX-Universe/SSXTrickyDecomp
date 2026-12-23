#ifndef SOUND_STREAMSYS_H
#define SOUND_STREAMSYS_H

#include "common.h"
#include "snd.h"
#include "sound/midisys.h"

// One playing audio stream (SSX 3's cStreamInstance, whose functions these are). Size 0x80; Tricky has no
// external-buffer flag, so the layout is shorter than SSX 3's.
class cStreamInstance {
public:
    cStreamInstance(int handle);
    cStreamInstance(class cSndPlayOpts* opts, int memflags, int size);
    ~cStreamInstance();
    void SetBigFile(const char* path);
    void Set3DPosition(int Azimuth, int Elevation);
    void SetBaseVolume(int Vol);
    void SetPitch(int Pitch);
    void Update();
    int GetStatus(SNDSTREAMSTATUS* status);
    int GetRequestStatus(SNDREQUESTSTATUS* request, SNDSTREAMSTATUS* status);
    float GetTime();
    float GetTimeRemaining();
    bool IsBufferFilled(int count);
    bool IsCurrRequestedRead();
    bool Playing();
    void ReleaseHold();
    int GetCurrActiveSampleHandle();
    void ReleaseHold(int request);
    float GetRequestLength();
    void Pause();
    void Resume();
    int Queue(int priority, const char* name, int offset);
    int Queue(int priority, int index, int offset);
    void Purge();
    int Requests();

    /* 0x00 */ char* mBuffer;
    /* 0x04 */ int mHandle;
    /* 0x08 */ signed char mBaseVol;
    /* 0x0C */ float* mVolumeScale; // when set, the volume is mBaseVol times this
    /* 0x10 */ char mFileName[0x60];
    /* 0x70 */ void* mFileHeader; // freed with REAL__MEM_free
    /* 0x74 */ int mBigHandle;
    /* 0x78 */ int mMemAllocType;
    /* 0x7C */ int mQueuedTimeout; // the stream is purged once this passes 0x78
};

// The streaming system, the base of cSpeechSys. Only the members used by decompiled code are declared.
class cStreamSys : public cMidiSys {
public:
    cStreamSys(int MaxBanks, int numStreams, eSOUNDDEF_MODE audioMode);
    ~cStreamSys();
    // Stop a stream's playback and ask whether it is playing (SSX 3's names: STREAM_Purge, STREAM_Playing).
    void STREAM_CreateInstance(int stream, int memflags, int size);
    // Creates a stream under its own level of play options, with the given volume control.
    void STREAM_Create(int stream, float* volumeScale, int memflags, int size);
    void STREAM_Purge(int stream);
    int STREAM_Playing(int stream);
    // Unnamed members of the same family, in asm outside the unit: the stream's request count, its time
    // remaining, and its destruction.
    int func_00229F60(int stream);
    void STREAM_Pause(); // pauses every stream (SSX 3's name)
    void func_00229D98(); // unnamed
    void func_0022A228(int stream, int volume); // unnamed
    void STREAM_Resume(); // resumes every stream (SSX 3's name)
    float func_00229FC8(int stream);
    int func_0022A2D0(cMonitorInstance* instance); // monitor callback: releases the hold on request mData1 (unnamed)
    float func_0022A008(int stream); // the length of the stream's current request (unnamed)
    void STREAM_Destroy(int stream); // deletes the stream's instance (SSX 3's name)
    void STREAM_SetBigFile(int stream, const char* path); // (SSX 3's name)
    int STREAM_Queue(int stream, int priority, const char* name, int offset); // (SSX 3's name)
    int STREAM_Queue(int stream, int priority, int index, int offset); // (SSX 3's name)

    /* 0xA4C */ int mNumStreams;
    /* 0xA50 */ cStreamInstance** mStreamInstance; // "StreamArray"
};

#endif /* SOUND_STREAMSYS_H */
