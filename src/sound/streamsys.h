#ifndef SOUND_STREAMSYS_H
#define SOUND_STREAMSYS_H

#include "realmemlib.h"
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
    bool IsBufferFilled(int time); // whether that many ms are loaded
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
    /* 0x7C */ int mQueuedTimeout; // the stream is purged once this passes 120
};

// The streaming system, the base of cSpeechSys. Only the members used by decompiled code are declared.
class cStreamSys : public cMidiSys {
public:
    cStreamSys(int MaxBanks, int numStreams, eSOUNDDEF_MODE audioMode);
    ~cStreamSys();
    // Everything from here on forwards to the stream's instance and does nothing without one (SSX 3's names).
    void STREAM_CreateInstance(int stream, int memflags, int size);
    // Creates a stream under its own level of play options, with the given volume control.
    void STREAM_Create(int stream, float* volumeScale, int memflags, int size);
    void STREAM_SetBigFile(int stream, const char* path);
    void STREAM_Destroy(int stream); // deletes the stream's instance
    void STREAM_Update();
    void STREAM_Pause();  // pauses every stream
    void STREAM_Resume(); // resumes every stream
    int STREAM_Queue(int stream, int priority, const char* name, int offset);
    int STREAM_Queue(int stream, int priority, int index, int offset);
    int STREAM_Requests(int stream);
    void STREAM_Purge(int stream); // stops the stream's playback
    float STREAM_TimeRemaining(int stream);
    float STREAM_RequestLength(int stream); // of the stream's current request
    bool STREAM_IsBufferFilled(int stream, int time);
    bool STREAM_IsCurrRequestedRead(int stream);
    bool STREAM_IsRequestedDequeued(int request);
    bool STREAM_IsRequestedPlaying(int request);
    int STREAM_Playing(int stream);
    void STREAM_ReleaseHold(int stream);
    void STREAM_ReleaseHold(int stream, int request);
    void STREAM_SetVolControl(int stream, float* volumeScale);
    void STREAM_SetBaseVolume(int stream, int volume);
    int STREAM_GetHandle(int stream);
    int STREAM_GetCurrActiveSampleHandle(int stream);
    cStreamInstance* STREAM_GetInstance(int stream);
    int STREAM_ReleaseHoldCallback(cMonitorInstance* instance); // monitor callback: releases the hold on request mData1

    /* 0xA4C */ int mNumStreams;
    /* 0xA50 */ cStreamInstance** mStreamInstance; // "StreamArray"
};

#endif /* SOUND_STREAMSYS_H */
