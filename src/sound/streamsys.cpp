#include "common.h"
#ifdef SKIP_ASM
#include "object/objunknown346488.h"
#include "bx/appman.h"
#include "fe/fe3dscene.h"
#include "camera/camera.h"
#include "ai/boarder.h"
#include "sound/bankmanager.h"
#include "sound/streamsys.h"
#endif
#include "filesys.h"
#include "realmem.h"
#include "snd.h"
#include "snd2.h"
#include "string.h"
#include "sound/sndplayopts.h"

INCLUDE_RODATA("sound/streamsys", D_003A0560);

INCLUDE_ASM("sound/streamsys", __15cStreamInstanceP12cSndPlayOptsii);
#ifdef SKIP_ASM
cStreamInstance::cStreamInstance(cSndPlayOpts* opts, int memflags, int size)
{
    mFileHeader = 0;
    mHandle = -1;
    mBigHandle = 0;
    mMemAllocType = memflags;
    mQueuedTimeout = 0;
    mVolumeScale = opts->OPTS_GetVolControl();
    mBaseVol = opts->OPTS_GetVol();
    if (mVolumeScale) {
        opts->OPTS_ScaleVol(*mVolumeScale);
    }
    int bytes = SNDSTRM_overhead(8, 300) + size;
    mBuffer = new ("Stream", memflags) char[bytes];
    mHandle = SNDSTRM_create(opts->OPTS_Current(), 8, 300, mBuffer, bytes);
}
#endif

INCLUDE_ASM("sound/streamsys", __15cStreamInstancei);
#ifdef SKIP_ASM
cStreamInstance::cStreamInstance(int handle)
{
    mHandle = handle;
    mBuffer = 0;
    mFileHeader = 0;
    mBigHandle = 0;
}
#endif

INCLUDE_ASM("sound/streamsys", _$_15cStreamInstance);
#ifdef SKIP_ASM
cStreamInstance::~cStreamInstance()
{
    if (mBuffer) {
        SNDSTRM_destroy(mHandle);
        if (mBuffer) {
            delete[] mBuffer;
        }
    }
    if (mFileHeader) {
        REAL__MEM_free(mFileHeader);
    }
}
#endif

INCLUDE_ASM("sound/streamsys", SetBigFile__15cStreamInstancePCc);
#ifdef SKIP_ASM
// Opens a sound file's header, if the file exists.
void cStreamInstance::SetBigFile(const char* path)
{
    if (FILE_exists(path)) {
        libc__strcpy_newlib_(mFileName, path);
        mFileHeader = FILE_loadbigheader(mFileName, mMemAllocType);
    }
}
#endif

INCLUDE_ASM("sound/streamsys", Set3DPosition__15cStreamInstanceii);
#ifdef SKIP_ASM
void cStreamInstance::Set3DPosition(int Azimuth, int Elevation)
{
    SNDSYS_entercritical();
    SNDSTRM_setazimuth(mHandle, Azimuth, Elevation);
    SNDSYS_leavecritical();
}
#endif

INCLUDE_ASM("sound/streamsys", SetBaseVolume__15cStreamInstancei);
#ifdef SKIP_ASM
void cStreamInstance::SetBaseVolume(int Vol)
{
    mBaseVol = Vol;
}
#endif

INCLUDE_ASM("sound/streamsys", SetPitch__15cStreamInstancei);
#ifdef SKIP_ASM
void cStreamInstance::SetPitch(int Pitch)
{
    SNDSYS_entercritical();
    SNDSTRM_pitchmult(mHandle, Pitch);
    SNDSYS_leavecritical();
}
#endif

INCLUDE_ASM("sound/streamsys", Update__15cStreamInstance);
#ifdef SKIP_ASM
void cStreamInstance::Update()
{
    if (0x78 < mQueuedTimeout) {
        Purge();
        mQueuedTimeout = 0;
    } else if (mVolumeScale) {
        int volume = static_cast<int>(mBaseVol * *mVolumeScale);
        if (volume > 127) {
            volume = 127;
        }
        if (volume < 0) {
            volume = 0;
        }
        SNDSYS_entercritical();
        SNDSTRM_vol(mHandle, volume);
        SNDSYS_leavecritical();
    }
}
#endif

INCLUDE_ASM("sound/streamsys", GetStatus__15cStreamInstanceP15SNDSTREAMSTATUS);
#ifdef SKIP_ASM
int cStreamInstance::GetStatus(SNDSTREAMSTATUS* status)
{
    SNDSYS_entercritical();
    int result = SNDSTRM_status(mHandle, status);
    SNDSYS_leavecritical();
    return result;
}
#endif

INCLUDE_ASM("sound/streamsys", GetRequestStatus__15cStreamInstanceP16SNDREQUESTSTATUSP15SNDSTREAMSTATUS);
#ifdef SKIP_ASM
// The state of the request that is playing now.
int cStreamInstance::GetRequestStatus(SNDREQUESTSTATUS* request, SNDSTREAMSTATUS* status)
{
    SNDSTREAMSTATUS localStatus;
    if (!status) {
        status = &localStatus;
    }
    GetStatus(status);
    SNDSYS_entercritical();
    int result = SNDSTRM_requeststatus(status->currentrequest, request);
    SNDSYS_leavecritical();
    return result;
}
#endif

INCLUDE_ASM("sound/streamsys", GetTime__15cStreamInstance);
#ifdef SKIP_ASM
float cStreamInstance::GetTime()
{
    SNDREQUESTSTATUS request;
    GetRequestStatus(&request, 0);
    if (request.state == 2) {
        return request.currenttime;
    }
    return 0.0f;
}
#endif

INCLUDE_ASM("sound/streamsys", GetTimeRemaining__15cStreamInstance);
#ifdef SKIP_ASM
float cStreamInstance::GetTimeRemaining()
{
    SNDREQUESTSTATUS request;
    GetRequestStatus(&request, 0);
    if (request.state == 2) {
        return request.timetoend;
    }
    return 0.0f;
}
#endif

INCLUDE_ASM("sound/streamsys", IsBufferFilled__15cStreamInstancei);
#ifdef SKIP_ASM
bool cStreamInstance::IsBufferFilled(int count)
{
    SNDSTREAMSTATUS status;
    GetStatus(&status);
    return status.timebuffered >= count;
}
#endif

INCLUDE_ASM("sound/streamsys", IsCurrRequestedRead__15cStreamInstance);
#ifdef SKIP_ASM
bool cStreamInstance::IsCurrRequestedRead()
{
    SNDREQUESTSTATUS request;
    GetRequestStatus(&request, 0);
    return request.state == 1;
}
#endif

INCLUDE_ASM("sound/streamsys", Playing__15cStreamInstance);
#ifdef SKIP_ASM
bool cStreamInstance::Playing()
{
    SNDREQUESTSTATUS request;
    GetRequestStatus(&request, 0);
    return request.state == 2;
}
#endif

INCLUDE_ASM("sound/streamsys", ReleaseHold__15cStreamInstance);
#ifdef SKIP_ASM
void cStreamInstance::ReleaseHold()
{
    SNDSTREAMSTATUS status;
    GetStatus(&status);
    SNDSTRM_modifyhold(status.currentrequest, 0);
}
#endif

INCLUDE_ASM("sound/streamsys", GetCurrActiveSampleHandle__15cStreamInstance);
#ifdef SKIP_ASM
int cStreamInstance::GetCurrActiveSampleHandle()
{
    SNDSTREAMSTATUS status;
    GetStatus(&status);
    if (status.outstandingrequests) {
        return status.currentrequest;
    }
    return -1;
}
#endif

INCLUDE_ASM("sound/streamsys", ReleaseHold__15cStreamInstancei);
#ifdef SKIP_ASM
void cStreamInstance::ReleaseHold(int request)
{
    SNDSTRM_modifyhold(request, 0);
}
#endif

INCLUDE_ASM("sound/streamsys", GetRequestLength__15cStreamInstance);
#ifdef SKIP_ASM
float cStreamInstance::GetRequestLength()
{
    SNDREQUESTSTATUS request;
    GetRequestStatus(&request, 0);
    if (request.state == 2) {
        return request.currenttime + request.timetoend;
    }
    return 0.0f;
}
#endif

INCLUDE_ASM("sound/streamsys", Pause__15cStreamInstance);
#ifdef SKIP_ASM
// Stops playback by setting the pitch to zero.
void cStreamInstance::Pause()
{
    SNDSYS_entercritical();
    SNDSTRM_pitchmult(mHandle, 0);
    SNDSYS_leavecritical();
}
#endif

INCLUDE_ASM("sound/streamsys", Resume__15cStreamInstance);
#ifdef SKIP_ASM
// Restores the normal pitch.
void cStreamInstance::Resume()
{
    SNDSYS_entercritical();
    SNDSTRM_pitchmult(mHandle, 0x1000);
    SNDSYS_leavecritical();
}
#endif

INCLUDE_ASM("sound/streamsys", Queue__15cStreamInstanceiPCci);
#ifdef SKIP_ASM
// Queues a file, or the named entry of the opened sound file.
int cStreamInstance::Queue(int priority, const char* name, int offset)
{
    if (mFileHeader) {
        int entryOffset;
        BIG_locateentry(mFileHeader, name, 0, &entryOffset, 0);
        return SNDSTRM_queuefile(mHandle, priority, mFileName, offset + entryOffset);
    }
    return SNDSTRM_queuefile(mHandle, priority, name, offset);
}
#endif

INCLUDE_ASM("sound/streamsys", Queue__15cStreamInstanceiii);
#ifdef SKIP_ASM
// Queues an entry of the opened sound file by number.
int cStreamInstance::Queue(int priority, int index, int offset)
{
    int request;
    if (mFileHeader) {
        int entryOffset;
        BIG_locateentry(mFileHeader, 0, index, &entryOffset, 0);
        request = SNDSTRM_queuefile(mHandle, priority, mFileName, offset + entryOffset);
    } else {
        request = 0;
    }
    return request;
}
#endif

INCLUDE_ASM("sound/streamsys", Purge__15cStreamInstance);
#ifdef SKIP_ASM
void cStreamInstance::Purge()
{
    SNDSTRM_purge(mHandle);
}
#endif

INCLUDE_ASM("sound/streamsys", Requests__15cStreamInstance);
#ifdef SKIP_ASM
int cStreamInstance::Requests()
{
    SNDSTREAMSTATUS status;
    GetStatus(&status);
    return status.outstandingrequests;
}
#endif

INCLUDE_ASM("sound/streamsys", __10cStreamSysii14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
cStreamSys::cStreamSys(int MaxBanks, int numStreams, eSOUNDDEF_MODE audioMode)
    : cMidiSys(MaxBanks, audioMode)
{
    mNumStreams = numStreams;
    mStreamInstance = new ("StreamArray", 0) cStreamInstance*[numStreams];
    for (int i = 0; i < mNumStreams; i++) {
        mStreamInstance[i] = 0;
    }
}
#endif

INCLUDE_ASM("sound/streamsys", _$_10cStreamSys);
#ifdef SKIP_ASM
cStreamSys::~cStreamSys()
{
    for (int i = 0; i < mNumStreams; i++) {
        if (mStreamInstance[i] != 0) {
            delete mStreamInstance[i];
        }
    }
    if (mStreamInstance) {
        delete[] mStreamInstance;
    }
}
#endif

INCLUDE_ASM("sound/streamsys", STREAM_CreateInstance__10cStreamSysiii);
#ifdef SKIP_ASM
void cStreamSys::STREAM_CreateInstance(int stream, int memflags, int size)
{
    mStreamInstance[stream] = new ("StreamBuffer", memflags) cStreamInstance(this, memflags, size);
}
#endif

INCLUDE_ASM("sound/streamsys", STREAM_Create__10cStreamSysiPfii);
#ifdef SKIP_ASM
// Creates a stream under its own level of play options, with the given volume control.
void cStreamSys::STREAM_Create(int stream, float* volumeScale, int memflags, int size)
{
    OPTS_Open();
    OPTS_VolControl(volumeScale);
    STREAM_CreateInstance(stream, memflags, size);
    OPTS_Close();
}
#endif

INCLUDE_ASM("sound/streamsys", STREAM_SetBigFile__10cStreamSysiPCc);
#ifdef SKIP_ASM
void cStreamSys::STREAM_SetBigFile(int stream, const char* path)
{
    if (mStreamInstance[stream]) {
        mStreamInstance[stream]->SetBigFile(path);
    }
}
#endif

INCLUDE_ASM("sound/streamsys", STREAM_Destroy__10cStreamSysi);
#ifdef SKIP_ASM
void cStreamSys::STREAM_Destroy(int stream)
{
    delete mStreamInstance[stream];
    mStreamInstance[stream] = 0;
}
#endif

INCLUDE_ASM("sound/streamsys", STREAM_Update__10cStreamSys);
#ifdef SKIP_ASM
void cStreamSys::STREAM_Update()
{
    for (int i = 0; i < mNumStreams; i++) {
        if (mStreamInstance[i]) {
            mStreamInstance[i]->Update();
        }
    }
}
#endif

INCLUDE_ASM("sound/streamsys", STREAM_Pause__10cStreamSys);
#ifdef SKIP_ASM
void cStreamSys::STREAM_Pause()
{
    for (int i = 0; i < mNumStreams; i++) {
        if (mStreamInstance[i]) {
            mStreamInstance[i]->Pause();
        }
    }
}
#endif

INCLUDE_ASM("sound/streamsys", STREAM_Resume__10cStreamSys);
#ifdef SKIP_ASM
void cStreamSys::STREAM_Resume()
{
    for (int i = 0; i < mNumStreams; i++) {
        if (mStreamInstance[i]) {
            mStreamInstance[i]->Resume();
        }
    }
}
#endif

INCLUDE_ASM("sound/streamsys", STREAM_Queue__10cStreamSysiiPCci);
#ifdef SKIP_ASM
int cStreamSys::STREAM_Queue(int stream, int priority, const char* name, int offset)
{
    if (mStreamInstance[stream]) {
        return mStreamInstance[stream]->Queue(priority, name, offset);
    }
    return -1;
}
#endif

INCLUDE_ASM("sound/streamsys", STREAM_Queue__10cStreamSysiiii);
#ifdef SKIP_ASM
int cStreamSys::STREAM_Queue(int stream, int priority, int index, int offset)
{
    if (mStreamInstance[stream]) {
        return mStreamInstance[stream]->Queue(priority, index, offset);
    }
    return -1;
}
#endif

INCLUDE_ASM("sound/streamsys", STREAM_Requests__10cStreamSysi);
#ifdef SKIP_ASM
int cStreamSys::STREAM_Requests(int stream)
{
    if (mStreamInstance[stream]) {
        return mStreamInstance[stream]->Requests();
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/streamsys", STREAM_Purge__10cStreamSysi);
#ifdef SKIP_ASM
void cStreamSys::STREAM_Purge(int stream)
{
    if (mStreamInstance[stream]) {
        mStreamInstance[stream]->Purge();
    }
}
#endif

INCLUDE_ASM("sound/streamsys", STREAM_TimeRemaining__10cStreamSysi);
#ifdef SKIP_ASM
float cStreamSys::STREAM_TimeRemaining(int stream)
{
    if (mStreamInstance[stream]) {
        return mStreamInstance[stream]->GetTimeRemaining();
    }
    return 0.0f;
}
#endif

INCLUDE_ASM("sound/streamsys", STREAM_RequestLength__10cStreamSysi);
#ifdef SKIP_ASM
float cStreamSys::STREAM_RequestLength(int stream)
{
    if (mStreamInstance[stream]) {
        return mStreamInstance[stream]->GetRequestLength();
    }
    return 0.0f;
}
#endif

INCLUDE_ASM("sound/streamsys", STREAM_IsBufferFilled__10cStreamSysii);
#ifdef SKIP_ASM
bool cStreamSys::STREAM_IsBufferFilled(int stream, int count)
{
    if (mStreamInstance[stream]) {
        return mStreamInstance[stream]->IsBufferFilled(count);
    }
    return false;
}
#endif

INCLUDE_ASM("sound/streamsys", STREAM_IsCurrRequestedRead__10cStreamSysi);
#ifdef SKIP_ASM
bool cStreamSys::STREAM_IsCurrRequestedRead(int stream)
{
    if (mStreamInstance[stream]) {
        return mStreamInstance[stream]->IsCurrRequestedRead();
    }
    return false;
}
#endif

INCLUDE_ASM("sound/streamsys", STREAM_IsRequestedDequeued__10cStreamSysi);
#ifdef SKIP_ASM
// True once a stream request is in state 3, or can't be queried.
bool cStreamSys::STREAM_IsRequestedDequeued(int request)
{
    SNDREQUESTSTATUS status;
    SNDSYS_entercritical();
    int result = SNDSTRM_requeststatus(request, &status);
    SNDSYS_leavecritical();
    bool done = false;
    if (status.state == 3 || result < 0) {
        done = true;
    }
    return done;
}
#endif

INCLUDE_ASM("sound/streamsys", STREAM_IsRequestedPlaying__10cStreamSysi);
#ifdef SKIP_ASM
// True while a stream request is in state 2.
bool cStreamSys::STREAM_IsRequestedPlaying(int request)
{
    SNDREQUESTSTATUS status;
    SNDSYS_entercritical();
    int result = SNDSTRM_requeststatus(request, &status);
    SNDSYS_leavecritical();
    return status.state == 2 && result >= 0;
}
#endif

INCLUDE_ASM("sound/streamsys", STREAM_Playing__10cStreamSysi);
#ifdef SKIP_ASM
int cStreamSys::STREAM_Playing(int stream)
{
    if (mStreamInstance[stream]) {
        return mStreamInstance[stream]->Playing();
    }
    return false;
}
#endif

INCLUDE_ASM("sound/streamsys", STREAM_ReleaseHold__10cStreamSysi);
#ifdef SKIP_ASM
void cStreamSys::STREAM_ReleaseHold(int stream)
{
    if (mStreamInstance[stream]) {
        mStreamInstance[stream]->ReleaseHold();
    }
}
#endif

INCLUDE_ASM("sound/streamsys", STREAM_ReleaseHold__10cStreamSysii);
#ifdef SKIP_ASM
void cStreamSys::STREAM_ReleaseHold(int stream, int request)
{
    if (mStreamInstance[stream]) {
        mStreamInstance[stream]->ReleaseHold(request);
    }
}
#endif

INCLUDE_ASM("sound/streamsys", STREAM_SetVolControl__10cStreamSysiPf);
#ifdef SKIP_ASM
void cStreamSys::STREAM_SetVolControl(int stream, float* volumeScale)
{
    if (mStreamInstance[stream]) {
        mStreamInstance[stream]->mVolumeScale = volumeScale;
    }
}
#endif

INCLUDE_ASM("sound/streamsys", STREAM_SetBaseVolume__10cStreamSysii);
#ifdef SKIP_ASM
void cStreamSys::STREAM_SetBaseVolume(int stream, int volume)
{
    if (mStreamInstance[stream]) {
        mStreamInstance[stream]->SetBaseVolume(volume);
    }
}
#endif

INCLUDE_ASM("sound/streamsys", STREAM_GetHandle__10cStreamSysi);
#ifdef SKIP_ASM
int cStreamSys::STREAM_GetHandle(int stream)
{
    if (mStreamInstance[stream]) {
        return mStreamInstance[stream]->mHandle;
    }
    return -1;
}
#endif

INCLUDE_ASM("sound/streamsys", STREAM_GetCurrActiveSampleHandle__10cStreamSysi);
#ifdef SKIP_ASM
int cStreamSys::STREAM_GetCurrActiveSampleHandle(int stream)
{
    if (mStreamInstance[stream]) {
        return mStreamInstance[stream]->GetCurrActiveSampleHandle();
    }
    return -1;
}
#endif

INCLUDE_ASM("sound/streamsys", STREAM_GetInstance__10cStreamSysi);
#ifdef SKIP_ASM
cStreamInstance* cStreamSys::STREAM_GetInstance(int stream)
{
    return mStreamInstance[stream];
}
#endif

INCLUDE_ASM("sound/streamsys", STREAM_ReleaseHoldCallback__10cStreamSysP16cMonitorInstance);
#ifdef SKIP_ASM
int cStreamSys::STREAM_ReleaseHoldCallback(cMonitorInstance* instance)
{
    SNDSTRM_modifyhold(instance->mData1, 0);
    return 1;
}
#endif

INCLUDE_RODATA("sound/streamsys", _vt$10cStreamSys);

INCLUDE_ASM("sound/streamsys", __tf10cStreamSys);

INCLUDE_ASM("sound/streamsys", func_0022A348__FPv);
#ifdef SKIP_ASM
// Gives a block back to the game's pool when it lies inside it, otherwise to REAL (a copy of operator delete).
void func_0022A348(void* block)
{
    int offset = reinterpret_cast<int>(block) - gBlockMan.Start;
    int inPool = 0;
    if (offset > 0) {
        inPool = offset < gBlockMan.Size;
    }
    if (inPool) {
        func_0023D420(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_ASM("sound/streamsys", func_0022A388__FPv);
#ifdef SKIP_ASM
// The same again.
void func_0022A388(void* block)
{
    int offset = reinterpret_cast<int>(block) - gBlockMan.Start;
    int inPool = 0;
    if (offset > 0) {
        inPool = offset < gBlockMan.Size;
    }
    if (inPool) {
        func_0023D420(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_RODATA("sound/streamsys", D_003A0824);

