#include "common.h"
#ifdef SKIP_ASM
#include "gamevecdelete.h"
#endif
#include "file_stubs.h"
#include "filesys_internal.h"
#include "realmem.h"
#include "snd.h"
#include "snd2.h"
#include "path.h"
#include "pathxsnd.h"
#include "stdio.h"
#include "string.h"
#include "sound/musicsys.h"
#include "sound/controller.h"
#include "sound/soundsys.h"
#include "math/vector.h"

// Descriptive name: Allocates a buffer the size of the file, reads the bank file into it and returns it.
void* LoadPathBank(const char* file); // reads a file into a new block
// Descriptive name: Calls the PATH library's timer hook.
int SND_update(); // the library timer callback
extern int (*D_0034313C)();
// Descriptive name: The callback the sound library calls at 100 Hz for the music.
extern void (*gMusic100HzCallback)(); // the callback the library calls at 100 Hz
// Descriptive name: Called once when the music system shuts down.
extern void (*gMusicShutdownCallback)(); // called at shutdown
extern float gMusicScaling; // the music volume scale
extern cMusicSys* gMusicSys;


INCLUDE_ASM("sound/musicsys", func_00222F88__FPce);
#ifdef SKIP_ASM
// A print that is compiled out.
void func_00222F88(char* format, ...)
{
}
#endif

INCLUDE_ASM("sound/musicsys", FindFreePathSlot__Fv);
#ifdef SKIP_ASM
int FindFreePathSlot()
{
    unsigned int slot;
    for (slot = 0; slot < 24; slot++) {
        if (gPathSlots[slot].Handle < 0) {
            break;
        }
    }
    return slot;
}
#endif

INCLUDE_RODATA("sound/musicsys", D_0039FEB8);

INCLUDE_ASM("sound/musicsys", func_00222FE8__FiPCc);
#ifdef SKIP_ASM
int func_00222FE8(int index, const char* file)
{
    int handle = -1;
    void* buffer = LoadPathBank(file);
    gPathSlots[index].Buffer = buffer;
    if (!buffer) {
        return -0x27;
    }
    if (SNDbankadd(&handle, buffer) == 7) {
        int size = SNDbankheadersize(handle);
        void* block = func_002CCF98("PATHXbkh", size, 0);
        if (block) {
            SNDbankheadercopy(block, handle);
            gPathSlots[index].Buffer = block;
        }
    }
    return handle;
}
#endif

INCLUDE_ASM("sound/musicsys", LoadPathBank__FPCc);
#ifdef SKIP_ASM
void* LoadPathBank(const char* file)
{
    int size = FILE_size(file);
    void* buffer = func_002CCF98("PATHXbnk", size, 0);
    int handle;
    FILESYS_opensync(file, 1, 0, &handle);
    FILESYS_readsync(handle, 0, buffer, size, 0);
    FILESYS_closesync(handle, 0);
    return buffer;
}
#endif

INCLUDE_ASM("sound/musicsys", SND_update__Fv);
#ifdef SKIP_ASM
int SND_update()
{
    if (D_0034313C) {
        D_0034313C();
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/musicsys", PATH_milliseconds);
#ifdef SKIP_ASM
int PATH_milliseconds()
{
    return static_cast<int>(static_cast<float>(TIMER_gettick()) / static_cast<float>(TIMERhz) * 1000.0f);
}
#endif

INCLUDE_ASM("sound/musicsys", func_002231A8);
#ifdef SKIP_ASM
int func_002231A8(int requests, int priority)
{
    int size = 0;
    if (priority > 0) {
        size = SNDSTRM_overhead(requests, priority) + 0x20000;
    }
    return size;
}
#endif

INCLUDE_ASM("sound/musicsys", func_002231D8);
#ifdef SKIP_ASM
// Opens a player slot on a stream, or (with no priority) on a bank file; returns the slot, or an error.
int func_002231D8(const char* name, SNDPLAYOPTS* opts, int requests, int priority, void* buffer, int size)
{
    int index = FindFreePathSlot();
    if (index < 0) {
        return -0xD;
    }
    if (opts) {
        gPathSlots[index].Opts = *opts;
    } else {
        SNDplaysetdef(&gPathSlots[index].Opts);
    }
    char path[0x100];
    libc__strcpy_newlib_(path, name);
    char* base = path + func_002FD260(path);
    while (base > path && *base != '\\' && *base != '/' && *base != ':') {
        if (*base == '.') {
            *base = 0;
        }
        base--;
    }
    sprintf(gPathSlots[index].Name, "%-8s", base + 1);
    if (priority > 0) {
        gPathSlots[index].Handle = SNDSTRM_create(&gPathSlots[index].Opts, requests, priority, buffer, size);
    } else {
        gPathSlots[index].IsBank = 1;
        gPathSlots[index].Handle = func_00222FE8(index, name);
    }
    return gPathSlots[index].Handle > -1 ? index : gPathSlots[index].Handle;
}
#endif

INCLUDE_ASM("sound/musicsys", PATHI_getplayerbank__Fi);
#ifdef SKIP_ASM
// Descriptive name: Returns the slot's handle if it plays a bank, else -1.
int PATHI_getplayerbank(int index)
{
    if (gPathSlots[index].IsBank) {
        return gPathSlots[index].Handle;
    }
    return -1;
}
#endif

INCLUDE_ASM("sound/musicsys", PATHI_getplayerstream__Fi);
#ifdef SKIP_ASM
// Descriptive name: Returns the slot's handle if it plays a stream, else -1.
int PATHI_getplayerstream(int index)
{
    if (!gPathSlots[index].IsBank) {
        return gPathSlots[index].Handle;
    }
    return -1;
}
#endif

INCLUDE_ASM("sound/musicsys", pathxSND_close);
#ifdef SKIP_ASM
void pathxSND_close(int index)
{
    tPathSlot* slot = &gPathSlots[index];
    if (slot->IsBank) {
        SNDbankremove(slot->Handle);
        if (slot->Buffer) {
            REAL__MEM_free(slot->Buffer);
        }
    } else {
        SNDSTRM_destroy(slot->Handle);
    }
    slot->Handle = -1;
    slot->Stream = -1;
    slot->Request = -1;
    slot->Unknown0C = -1;
    slot->Pending = -1;
    slot->IsBank = 0;
    slot->Name[0] = 0;
    slot->Buffer = 0;
}
#endif

INCLUDE_ASM("sound/musicsys", func_002234E0);
#ifdef SKIP_ASM
int func_002234E0(int index)
{
    tPathSlot* slot = &gPathSlots[index];
    if (slot->IsBank) {
        return 1;
    }
    SNDSTREAMSTATUS status;
    SNDSYS_entercritical();
    int result = SNDSTRM_status(slot->Handle, &status);
    SNDSYS_leavecritical();
    if (result < 0) {
        return 1;
    }
    if (status.outstandingrequests >= 2) {
        return 0;
    }
    SNDREQUESTSTATUS request;
    SNDSYS_entercritical();
    result = SNDSTRM_requeststatus(status.currentrequest, &request);
    SNDSYS_leavecritical();
    if (result < 0 || request.state == 3) {
        return 1;
    }
    if (request.state == 2 && request.timebuffered >= request.timetoend) {
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/musicsys", GetPathTimeRemaining);
#ifdef SKIP_ASM
int GetPathTimeRemaining(int index)
{
    tPathSlot* slot = &gPathSlots[index];
    int result;
    if (slot->IsBank) {
        SNDSYS_entercritical();
        result = SNDtimeremaining(gPathSlots[index].Stream) * 10;
        SNDSYS_leavecritical();
    } else {
        SNDSTREAMSTATUS status;
        SNDSYS_entercritical();
        SNDSTRM_status(slot->Handle, &status);
        SNDSYS_leavecritical();
        result = status.timebuffered;
    }
    return result < 0 ? 0 : result;
}
#endif

INCLUDE_ASM("sound/musicsys", pathxSND_create);
#ifdef SKIP_ASM
extern const char* REALabortfilename; // the PATH library's source file name and line (its assert information)
extern int REALabortlinenum;
typedef void (*tPathHook)();
extern tPathHook REALabortmessage;
extern tPathHook D_00343130;
extern tPathHook D_00343134;

// Starts the PATH player: clears the 24 slots, installs the library's callbacks and hooks.
void pathxSND_create(int (*timerCallback)(), void (*callback)(), void (*shutdown)())
{
    for (unsigned int i = 0; i < 24; i++) {
        gPathSlots[i].Handle = -1;
        gPathSlots[i].Stream = -1;
        gPathSlots[i].Request = -1;
        gPathSlots[i].Unknown0C = -1;
        gPathSlots[i].Pending = -1;
        gPathSlots[i].IsBank = 0;
        gPathSlots[i].Name[0] = 0;
        gPathSlots[i].Buffer = 0;
    }
    D_0034313C = timerCallback;
    gMusicShutdownCallback = shutdown;
    gMusic100HzCallback = callback;
    SNDSYS_add100hzclient(callback);
    SYNCTASK_add(SND_update, 5, 100);
    REALabortfilename = "libs/pathxSND.c";
    REALabortlinenum = 381;
    D_00343130 = REALabortmessage;
    D_00343134 = (tPathHook)printf;
}
#endif

INCLUDE_ASM("sound/musicsys", pathxSND_destroy);
#ifdef SKIP_ASM
void pathxSND_destroy()
{
    if (D_0034313C) {
        SNDSYS_remove100hzclient(gMusic100HzCallback);
        SYNCTASK_del(SND_update);
        D_0034313C = 0;
        if (gMusicShutdownCallback) {
            gMusicShutdownCallback();
        }
        gMusicShutdownCallback = 0;
        gMusic100HzCallback = 0;
    }
}
#endif

INCLUDE_ASM("sound/musicsys", func_00223780);
#ifdef SKIP_ASM
// Descriptive name: what SNDBANK_patchinfo fills in after the format. Size 0x20 (from the stack frame).
struct tPatchInfo {
    unsigned int Samples;
    int Unknown04[7];
};

// Gives the slot's current time and time to its end, in ms; returns its request, or an error.
int func_00223780(int index, int* currentTime, int* timeToEnd)
{
    SNDSTREAMSTATUS status;
    SNDREQUESTSTATUS request;
    int result;
    tPathSlot* slot = &gPathSlots[index];
    *currentTime = -1;
    *timeToEnd = -1;
    if (slot->Handle < 0) {
        return -8;
    }
    if (slot->IsBank) {
        if (gPathSlots[index].Unknown0C < 0) {
            return -8;
        }
        unsigned short format[8]; // the sample rate first
        char info[0x70];
        tPatchInfo patch;
        result = SNDBANK_patchinfo(slot->Handle, gPathSlots[index].Unknown0C, format, info, &patch.Samples);
        if (result >= 0) {
            SNDSYS_entercritical();
            *timeToEnd = SNDtimeremaining(gPathSlots[index].Stream);
            SNDSYS_leavecritical();
            if (*timeToEnd < 0) {
                return *timeToEnd;
            }
            *timeToEnd *= 10;
            *currentTime = static_cast<int>(static_cast<float>(patch.Samples) / format[0] * 1000.0f) - *timeToEnd;
            return gPathSlots[index].Stream;
        }
        return result;
    }
    SNDSYS_entercritical();
    result = SNDSTRM_status(slot->Handle, &status);
    if (result >= 0) {
        result = SNDSTRM_requeststatus(status.currentrequest, &request);
    }
    SNDSYS_leavecritical();
    if (result < 0) {
        return result;
    }
    *currentTime = request.currenttime;
    *timeToEnd = request.timetoend;
    return status.currentrequest;
}
#endif

INCLUDE_ASM("sound/musicsys", pathxSND_play);
#ifdef SKIP_ASM

// Queues a file on a PATH slot, or plays a bank sound on it.
int pathxSND_play(int index, int priority, const char* name, unsigned int key, signed char volume, signed char patch,
                  signed char purge)
{
    int result;
    if (volume >= 0) {
        gPathSlots[index].Opts.vol = volume;
        func_00223B70(index, volume);
    }
    if (gPathSlots[index].IsBank) {
        gPathSlots[index].Unknown0C = key + patch - 1;
        SNDSYS_entercritical();
        result = SNDBANK_play(gPathSlots[index].Handle, gPathSlots[index].Unknown0C, &gPathSlots[index].Opts);
        SNDSYS_leavecritical();
        gPathSlots[index].Stream = result;
    } else {
        if (purge) {
            SNDSTRM_purge(gPathSlots[index].Handle);
        }
        result = SNDSTRM_queuefile(gPathSlots[index].Handle, priority, name, key * 4);
        gPathSlots[index].Request = result;
    }
    return result;
}
#endif

INCLUDE_ASM("sound/musicsys", pathxSND_releasehold);
#ifdef SKIP_ASM
void pathxSND_releasehold(int index, int hold)
{
    if (!gPathSlots[index].IsBank) {
        SNDSTRM_modifyhold(gPathSlots[index].Request, hold);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", pathxSND_fade);
#ifdef SKIP_ASM
int pathxSND_fade(int index, int value, int time)
{
    SNDSYS_entercritical();
    gPathSlots[index].Pending = value;
    int result;
    if (gPathSlots[index].IsBank) {
        result = SNDautovol(gPathSlots[index].Stream, time / 10, value);
    } else {
        result = SNDSTRM_autovol(gPathSlots[index].Handle, time, value);
    }
    SNDSYS_leavecritical();
    return result;
}
#endif

INCLUDE_ASM("sound/musicsys", func_00223B70);
#ifdef SKIP_ASM
int func_00223B70(int index, int value)
{
    return 0;
}
#endif

INCLUDE_ASM("sound/musicsys", pathxSND_pause);
#ifdef SKIP_ASM
int pathxSND_pause(int index, signed char pause)
{
    unsigned short pitch;
    if (pause) {
        pitch = 0;
        gPathSlots[index].SavedPitch = gPathSlots[index].Opts.pitchmult;
    } else {
        pitch = gPathSlots[index].SavedPitch;
    }
    SNDSYS_entercritical();
    if (gPathSlots[index].IsBank) {
        SNDpitchmult(gPathSlots[index].Stream, pitch);
    } else {
        SNDSTRM_pitchmult(gPathSlots[index].Handle, pitch);
    }
    SNDSYS_leavecritical();
    return 0;
}
#endif

INCLUDE_ASM("sound/musicsys", pathxSND_stop);
#ifdef SKIP_ASM
int pathxSND_stop(int index)
{
    SNDSYS_entercritical();
    if (gPathSlots[index].IsBank) {
        SNDstop(gPathSlots[index].Stream);
    } else {
        SNDSTRM_purge(gPathSlots[index].Handle);
    }
    SNDSYS_leavecritical();
    return 0;
}
#endif

INCLUDE_RODATA("sound/musicsys", D_0039FF00);

INCLUDE_RODATA("sound/musicsys", D_0039FF18);

INCLUDE_ASM("sound/musicsys", NewSongInstance__FPCcT0P8cMonitorScPfi);
#ifdef SKIP_ASM
// Descriptive name: Creates the stream object for a song.
cMusicStream* NewSongInstance(const char* path, const char* name, cMonitor* monitor, signed char volume, float* volControl,
                            int bank)
{
    return new ("SongInstance", 0) cMusicStream(path, name, monitor, volume, volControl, bank);
}
#endif

INCLUDE_ASM("sound/musicsys", __12cMusicStreamPCcT1P8cMonitorScPfi);
#ifdef SKIP_ASM
// Reads the song's section of music.inf and starts the PATH player on its files.
cMusicStream::cMusicStream(const char* path, const char* name, cMonitor* monitor, signed char volume, float* volControl,
                           int bank)
    : mHandle(-1), mpStreamBuffer(0), mBank(bank), mpVolControl(volControl), mVolume(volume), mFadingOut(0),
      mNumBankData(0), mTransitioning(0), mBPM(120.0f), mBeatsPerMeasure(4), mMeasuresPerBar(2), mPhrasesPerBank(4),
      Unknown110(2), Unknown114(8), mPhraseAlign(16), mDelayCount(0), mDelayFeedback(90), mDelayTime(100),
      Unknown128(50), mPathLevel(100), Unknown130(100)
{
    mpStreamBuffer = new ("PathfinderStream", 0) char[0x37000];
    gMusicSys->mParser.rewind();
    if (gMusicSys->mParser.FindSection(name)) {
        while (!gMusicSys->mParser.IsEOF()) {
            char* key = gMusicSys->mParser.GetName();
            gMusicSys->mParser.AssignString("PATHDATA", mPathData);
            gMusicSys->mParser.AssignString("MUSDATA", mMusData);
            gMusicSys->mParser.AssignFloat("BPM", &mBPM);
            gMusicSys->mParser.AssignInt("BeatsPerMeasure", &mBeatsPerMeasure);
            gMusicSys->mParser.AssignInt("MeasuresPerBar", &mMeasuresPerBar);
            gMusicSys->mParser.AssignInt("PhrasesPerbank", reinterpret_cast<int*>(&mPhrasesPerBank));
            gMusicSys->mParser.AssignInt("BeatsPerPhrase", &Unknown114);
            gMusicSys->mParser.AssignInt("PhraseAlign", &mPhraseAlign);
            gMusicSys->mParser.AssignInt("DelayCount", &mDelayCount);
            gMusicSys->mParser.AssignInt("DelayTime", &mDelayTime);
            gMusicSys->mParser.AssignInt("DelayFeedback", &mDelayFeedback);
            gMusicSys->mParser.AssignInt("DelayLevel", &Unknown128);
            gMusicSys->mParser.AssignInt("PathLevel", &mPathLevel);
            gMusicSys->mParser.AssignInt("AsyncLevel", &Unknown130);
            if (gMusicSys->mParser.AssignString("LOOPDATA", mLoopData[mNumBankData])) {
                mNumBankData++;
            }
            if (stricmp_("Sixteenth", key) == 0) {
                mDelayTime = static_cast<int>(mBPM / 60.0f * 0.0625f * 1000.0f);
            }
            if (stricmp_("Eighth", key) == 0) {
                mDelayTime = static_cast<int>(mBPM / 60.0f * 0.125f * 1000.0f);
            }
            if (stricmp_("Quarter", key) == 0) {
                mDelayTime = static_cast<int>(mBPM / 60.0f * 0.25f * 1000.0f);
            }
            if (stricmp_("Whole", key) == 0) {
                mDelayTime = static_cast<int>(mBPM / 60.0f * 1000.0f);
            }
        }
    }
    char file[0x100];
    sprintf(file, "%s%s", path, mPathData);
    FILE_loadat(file, mPathFile, sizeof(mPathFile));
    PATH_addmapfile(mPathFile);
    sprintf(file, "%s%s", path, mMusData);
    monitor->OPTS_ScaleVol(mPathLevel / 100.0f);
    mHandle = PATH_createstream(0, 0, file, 500, monitor->OPTS_Current(), 2, 150, mpStreamBuffer, 0x37000);
}
#endif

INCLUDE_ASM("sound/musicsys", _$_12cMusicStream);
#ifdef SKIP_ASM
cMusicStream::~cMusicStream()
{
    gMusicSys->ASYNCSYS_Cancel(mBank);
    if (mHandle >= 0) {
        PATH_destroy(mHandle);
    }
    if (mpStreamBuffer) {
        delete[] mpStreamBuffer;
    }
}
#endif

INCLUDE_ASM("sound/musicsys", Pause__12cMusicStream);
#ifdef SKIP_ASM
void cMusicStream::Pause()
{
    SNDSYS_entercritical();
    SNDSTRM_pitchmult(GetHandle(), 0);
    SNDSYS_leavecritical();
}
#endif

INCLUDE_ASM("sound/musicsys", Resume__12cMusicStream);
#ifdef SKIP_ASM
void cMusicStream::Resume()
{
    SNDSYS_entercritical();
    SNDSTRM_pitchmult(GetHandle(), 0x1000);
    SNDSYS_leavecritical();
}
#endif

INCLUDE_ASM("sound/musicsys", func_00224458__12cMusicStreami);
#ifdef SKIP_ASM
void cMusicStream::func_00224458(int value)
{
    PATH_event(mHandle, value, 0);
}
#endif

INCLUDE_ASM("sound/musicsys", func_00224470__12cMusicStreami);
#ifdef SKIP_ASM
void cMusicStream::func_00224470(int value)
{
    PATH_event(mHandle, value, 1);
}
#endif

INCLUDE_ASM("sound/musicsys", SetControl__12cMusicStreami);
#ifdef SKIP_ASM
void cMusicStream::SetControl(int arg)
{
    PATH_control(mHandle, arg);
}
#endif

INCLUDE_ASM("sound/musicsys", SetLatency__12cMusicStreami);
#ifdef SKIP_ASM
void cMusicStream::SetLatency(int latency)
{
    PATH_latency(mHandle, latency);
}
#endif

INCLUDE_ASM("sound/musicsys", updateVolume__12cMusicStream);
#ifdef SKIP_ASM
void cMusicStream::updateVolume()
{
    if (mFadingOut == 0) {
        float volume;
        if (mpVolControl) {
            volume = mVolume * (mPathLevel / 100.0f) * *mpVolControl;
        } else {
            volume = mVolume * (mPathLevel / 100.0f);
        }
        volume *= gMusicScaling;
        SNDSYS_entercritical();
        int handle = GetHandle();
        signed char level = static_cast<signed char>(SNDOPTS_FMAX(SNDOPTS_MIN(volume, 127.0f), 0.0f));
        SNDSTRM_vol(handle, level);
        SNDSYS_leavecritical();
    }
}
#endif

INCLUDE_ASM("sound/musicsys", FadeOut__12cMusicStreamf);
#ifdef SKIP_ASM
void cMusicStream::FadeOut(float seconds)
{
    SNDSYS_entercritical();
    SNDSTRM_autovol(GetHandle(), static_cast<int>(seconds * 1000.0f), 0);
    SNDSYS_leavecritical();
    mFadingOut = 1;
}
#endif

INCLUDE_ASM("sound/musicsys", GetHandle__12cMusicStream);
#ifdef SKIP_ASM
int cMusicStream::GetHandle()
{
    int slot = PATH_getplayer(mHandle);
    return gPathSlots[slot].Handle;
}
#endif

INCLUDE_ASM("sound/musicsys", GetRandomBank__12cMusicStream);
#ifdef SKIP_ASM
int cMusicStream::GetRandomBank()
{
    return SoundSys->SndRand() % mNumBankData;
}
#endif

INCLUDE_ASM("sound/musicsys", func_002246A8__12cMusicStreamii);
#ifdef SKIP_ASM
int cMusicStream::func_002246A8(int a, int b)
{
    if (!a) {
        if (!b) {
            return (SoundSys->SndRand() % (mPhrasesPerBank - 1)) * mPhraseAlign;
        }
    } else if (!b) {
        return (SoundSys->SndRand() % Unknown110 + mPhrasesPerBank) * mPhraseAlign;
    }
    return (mPhrasesPerBank - 1) * mPhraseAlign;
}
#endif

INCLUDE_ASM("sound/musicsys", func_00224768__12cMusicStream);
#ifdef SKIP_ASM
int cMusicStream::func_00224768()
{
    PATHSTATUS info;
    PATH_status(mHandle, &info);
    return info.playingnode;
}
#endif

INCLUDE_ASM("sound/musicsys", GetStatus__12cMusicStreamP15SNDSTREAMSTATUS);
#ifdef SKIP_ASM
int cMusicStream::GetStatus(SNDSTREAMSTATUS* overhead)
{
    return SNDSTRM_status(GetHandle(), overhead);
}
#endif

INCLUDE_ASM("sound/musicsys", GetRequestStatus__12cMusicStreamP16SNDREQUESTSTATUS);
#ifdef SKIP_ASM
void cMusicStream::GetRequestStatus(SNDREQUESTSTATUS* status)
{
    SNDSTREAMSTATUS overhead;
    GetStatus(&overhead);
    SNDSTRM_requeststatus(overhead.currentrequest, status);
}
#endif

INCLUDE_ASM("sound/musicsys", GetCurrentTime__12cMusicStream);
#ifdef SKIP_ASM
float cMusicStream::GetCurrentTime()
{
    SNDREQUESTSTATUS status;
    GetRequestStatus(&status);
    if (status.state == 2) {
        return status.currenttime;
    }
    return 0.0f;
}
#endif

INCLUDE_ASM("sound/musicsys", GetTimeToEnd__12cMusicStream);
#ifdef SKIP_ASM
float cMusicStream::GetTimeToEnd()
{
    SNDREQUESTSTATUS status;
    GetRequestStatus(&status);
    if (status.state == 2) {
        return status.timetoend;
    }
    return GetBarLength();
}
#endif

INCLUDE_ASM("sound/musicsys", GetBeatLength__12cMusicStream);
#ifdef SKIP_ASM
float cMusicStream::GetBeatLength()
{
    return 60.0f / mBPM * 1000.0f;
}
#endif

INCLUDE_ASM("sound/musicsys", GetBarLength__12cMusicStream);
#ifdef SKIP_ASM
float cMusicStream::GetBarLength()
{
    return GetBeatLength() * mBeatsPerMeasure * mMeasuresPerBar;
}
#endif

INCLUDE_ASM("sound/musicsys", GetTimeRemaining__12cMusicStream);
#ifdef SKIP_ASM
float cMusicStream::GetTimeRemaining()
{
    return GetTimeToEnd();
}
#endif

INCLUDE_ASM("sound/musicsys", GetTimeToNextBeat__12cMusicStream);
#ifdef SKIP_ASM
float cMusicStream::GetTimeToNextBeat()
{
    float beat = GetBeatLength();
    return beat - fmodf(GetCurrentTime(), GetBeatLength());
}
#endif

INCLUDE_ASM("sound/musicsys", GetCurrentBeat__12cMusicStream);
#ifdef SKIP_ASM
int cMusicStream::GetCurrentBeat()
{
    return static_cast<int>(GetCurrentTime() / GetBeatLength());
}
#endif

INCLUDE_ASM("sound/musicsys", IsLoopBankBusy__12cMusicStreamP12cBankManager);
#ifdef SKIP_ASM
int cMusicStream::IsLoopBankBusy(cBankManager* banks)
{
    if (!mTransitioning) {
        if (!banks->BANK_InUse(mBank)) {
            return 0;
        }
    }
    return 1;
}
#endif

INCLUDE_ASM("sound/musicsys", ApplyDelay__12cMusicStreamP9cMusicSys);
#ifdef SKIP_ASM
void cMusicStream::ApplyDelay(cMusicSys* sys)
{
    sys->mDelay[sys->mInst].mCount = mDelayCount;
    sys->mDelay[sys->mInst].mFeedback = mDelayFeedback;
    sys->mDelay[sys->mInst].mTime = mDelayTime;
}
#endif

INCLUDE_RODATA("sound/musicsys", D_003A0030);

INCLUDE_RODATA("sound/musicsys", D_003A0040);

INCLUDE_RODATA("sound/musicsys", D_003A0050);

INCLUDE_RODATA("sound/musicsys", D_003A0058);

INCLUDE_RODATA("sound/musicsys", D_003A0060);

INCLUDE_RODATA("sound/musicsys", D_003A0068);

INCLUDE_ASM("sound/musicsys", __9cMusicSysii14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
// Descriptive name: SSX 3 (descriptive): kpMusicConfigFilename at 0x004A37E8.
extern const char* kpMusicConfigFilename; // data/config/music.inf

cMusicSys::cMusicSys(int MaxBanks, int numStreams, eSOUNDDEF_MODE audioMode)
    : cStreamSys(MaxBanks, numStreams, audioMode), mParser(kpMusicConfigFilename, 0)
{
    mNumSongs = 0;
    Unknown36E4 = 0;
    CurrentSong = 0;
    PlayedSongMask = 0;
    mSongInstance = 0;
    Unknown3700 = 0;
    Unknown3704 = 0;
    Unknown3708 = 0;
    Unknown3714 = 0;
    gMusicSys = this;
    mParser.rewind();
    if (mParser.FindSection("GLOBAL")) {
        while (!mParser.IsEOF()) {
            mParser.GetName();
            mParser.AssignString("BASEPATH", mBasePath);
        }
    }
    mParser.rewind();
    mNumSongs = 0;
    char* section;
    while (mNumSongs < 32 && (section = mParser.FindNextSection()) != 0) {
        if (stricmp_(section, "GLOBAL") == 0) {
            continue;
        }
        PlayedSongMask |= 1 << mNumSongs;
        libc__strcpy_newlib_(SongNames[mNumSongs], section);
        while (!mParser.IsEOF()) {
            if (stricmp_(mParser.GetName(), "LOOPDATA") == 0) {
                libc__strcpy_newlib_(mLoopPaths[mNumSongs], mBasePath);
                char* path = mLoopPaths[mNumSongs];
                mParser.AssignString("LOOPDATA", path + func_002FD260(path));
                break;
            }
        }
        mNumSongs++;
    }
}
#endif

INCLUDE_ASM("sound/musicsys", _$_9cMusicSys);
#ifdef SKIP_ASM
cMusicSys::~cMusicSys()
{
    if (mSongInstance) {
        delete mSongInstance;
    }
    gMusicSys = 0;
}
#endif

INCLUDE_ASM("sound/musicsys", func_00224CF8__9cMusicSysPCc);
#ifdef SKIP_ASM
extern const char* D_0034314C; // data/config/music.inf

void cMusicSys::func_00224CF8(const char* section)
{
    FileParser file(D_0034314C, 0x10);
    PlayedSongMask = 0;
    Unknown36E4 = 0;
    if (file.FindPartialSection(section)) {
        file.SkipSectionNames();
        while (!file.IsEOF() && getNumActiveSongs() < 4) {
            if (stricmp_("SONG", file.GetName()) == 0) {
                char song[0x40];
                file.AssignString("SONG", song);
                for (int i = 0; i < mNumSongs; i++) {
                    if (func_002FD7F0(SongNames[i], song)) {
                        PlayedSongMask |= 1 << i;
                        Unknown36E4++;
                        break;
                    }
                }
            }
        }
    }
    if (PlayedSongMask == 0) {
        PlayedSongMask = 1;
        Unknown36E4++;
    }
    CurrentSong = -1;
    MUSIC_NextSong();
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_Play__9cMusicSysPCciPf);
#ifdef SKIP_ASM
// Plays a song under its own play-options level, with the given volume control.
void cMusicSys::MUSIC_Play(const char* name, int bank, float* volControl)
{
    OPTS_Open();
    OPTS_VolControl(volControl);
    MUSIC_Start(name, bank);
    OPTS_Close();
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_Start__9cMusicSysPCci);
#ifdef SKIP_ASM
// Starts the named song (or the current one) with the volume the play options hold.
void cMusicSys::MUSIC_Start(const char* name, int bank)
{
    MUSIC_Stop();
    signed char volume = OPTS_GetVol();
    float* volControl = OPTS_GetVolControl();
    if (volControl) {
        OPTS_Vol(static_cast<signed char>(SNDOPTS_FMAX(SNDOPTS_MIN(volume * *volControl, 127.0f), 0.0f)));
    }
    Unknown3714 = 0;
    if (name) {
        mSongInstance = NewSongInstance(mBasePath, name, this, volume, volControl, bank);
    } else {
        mSongInstance = NewSongInstance(mBasePath, SongNames[CurrentSong], this, volume, volControl, bank);
    }
    MUSIC_LoadLoopBank();
    Unknown3700 = 1;
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_Pause__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::MUSIC_Pause()
{
    if (mSongInstance) {
        mSongInstance->Pause();
    }
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_Resume__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::MUSIC_Resume()
{
    if (mSongInstance) {
        mSongInstance->Resume();
    }
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_Stop__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::MUSIC_Stop()
{
    MONITOR_DestroyAll(static_cast<tMonitorCallback>(&cMusicSys::MUSIC_BeatMonitorCallback));
    MONITOR_DestroyAll(static_cast<tMonitorCallback>(&cMusicSys::MUSIC_BeatCallback));
    MONITOR_DestroyAll(static_cast<tMonitorCallback>(&cMusicSys::MUSIC_LoopBankFreeCallback));
    if (mSongInstance) {
        ASYNCSYS_Cancel(mSongInstance->mBank);
    }
    MUSIC_Resume();
    delete mSongInstance;
    mSongInstance = 0;
    Unknown3700 = 0;
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_Event__9cMusicSysi);
#ifdef SKIP_ASM
void cMusicSys::MUSIC_Event(int value)
{
    if (value == 10 && Unknown3700 == 0) {
        return;
    }
    if (mSongInstance) {
        mSongInstance->func_00224458(value);
    }
    if (value == 10) {
        Unknown3700 = 0;
    }
}
#endif

INCLUDE_ASM("sound/musicsys", func_00225380__9cMusicSysi);
#ifdef SKIP_ASM
void cMusicSys::func_00225380(int value)
{
    if (value == 10 && Unknown3700 == 0) {
        return;
    }
    if (mSongInstance) {
        mSongInstance->func_00224470(value);
    }
    if (value == 10) {
        Unknown3700 = 0;
    }
}
#endif

INCLUDE_ASM("sound/musicsys", SetControl__9cMusicSysi);
#ifdef SKIP_ASM
void cMusicSys::SetControl(int arg)
{
    if (mSongInstance) {
        mSongInstance->SetControl(arg);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", SetLatency__9cMusicSysi);
#ifdef SKIP_ASM
// Nothing calls this: that the argument is a latency comes from the stream's function only.
void cMusicSys::SetLatency(int latency)
{
    if (mSongInstance) {
        mSongInstance->SetLatency(latency);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_SetVolume__9cMusicSysSc);
#ifdef SKIP_ASM
void cMusicSys::MUSIC_SetVolume(signed char volume)
{
    if (mSongInstance) {
        mSongInstance->mVolume = volume;
    }
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_FadeOut__9cMusicSysf);
#ifdef SKIP_ASM
void cMusicSys::MUSIC_FadeOut(float seconds)
{
    if (mSongInstance) {
        mSongInstance->FadeOut(seconds);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_FadeVolume__9cMusicSysScf);
#ifdef SKIP_ASM
void cMusicSys::MUSIC_FadeVolume(signed char value, float seconds)
{
    if (mSongInstance && value != mSongInstance->mVolume) {
        int current = mSongInstance->mVolume;
        mFadeStep = (value - current) / 25 / seconds;
        mFadeVolume = current;
        mFadeTarget = value;
        MONITOR_Create(40, static_cast<tMonitorCallback>(&cMusicSys::MUSIC_FadeVolumeCallback), 0, 0, 0, 0, 0);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_FadeVolumeCallback__9cMusicSysP16cMonitorInstance);
#ifdef SKIP_ASM
int cMusicSys::MUSIC_FadeVolumeCallback(cMonitorInstance* instance)
{
    float step = mFadeStep;
    mFadeVolume += step;
    if ((step > 0.0f && mFadeVolume < mFadeTarget) || (step < 0.0f && mFadeVolume > mFadeTarget)) {
        mSongInstance->SetVolume(static_cast<int>(mFadeVolume));
        return 0;
    }
    mSongInstance->SetVolume(mFadeTarget);
    return 1;
}
#endif

INCLUDE_ASM("sound/musicsys", getNumActiveSongs__9cMusicSys);
#ifdef SKIP_ASM
int cMusicSys::getNumActiveSongs()
{
    int count = 0;
    unsigned int mask = PlayedSongMask;
    while (mask) {
        count += mask & 1;
        mask >>= 1;
    }
    return count;
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_SelectSong__9cMusicSysi);
#ifdef SKIP_ASM
void cMusicSys::MUSIC_SelectSong(int count)
{
    CurrentSong = -1;
    MUSIC_NextSong();
    if (count > 0) {
        do {
            MUSIC_NextSong();
        } while (--count);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_PrevSong__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::MUSIC_PrevSong()
{
    int last = mNumSongs - 1;
    int mask = PlayedSongMask;
    int song = CurrentSong;
    do {
        CurrentSong = song - 1;
        if (song - 1 < 0) {
            CurrentSong = last;
        }
        song = CurrentSong;
    } while (!((mask >> song) & 1));
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_NextSong__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::MUSIC_NextSong()
{
    int count = mNumSongs;
    int mask = PlayedSongMask;
    int song = CurrentSong;
    do {
        CurrentSong = song + 1;
        if (!(song + 1 < count)) {
            CurrentSong = 0;
        }
        song = CurrentSong;
    } while (!((mask >> song) & 1));
}
#endif

INCLUDE_ASM("sound/musicsys", updateVolume__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::updateVolume()
{
    if (mSongInstance) {
        mSongInstance->updateVolume();
    }
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_LoadLoopBank__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::MUSIC_LoadLoopBank()
{
    cMusicStream* stream = mSongInstance;
    if (stream) {
        int bank = stream->mBank;
        if (stream->mNumBankData) {
            if (stream->mNumBankData == 1 && BANK_Used(bank)) {
                return;
            }
            int index = stream->GetRandomBank();
            char path[0x100];
            sprintf(path, "%s%s", mBasePath, mSongInstance->mLoopData[index]);
            BANK_AsyncLoad(bank, path, 0x10);
        }
    }
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_StartBeatMonitor__9cMusicSysi);
#ifdef SKIP_ASM
void cMusicSys::MUSIC_StartBeatMonitor(int force)
{
    cMusicStream* stream = mSongInstance;
    if (stream && !stream->mTransitioning && (!force ? !Unknown3708 : (Unknown3710 = 1))) {
        stream->mTransitioning = 1;
        MONITOR_Create(0, static_cast<tMonitorCallback>(&cMusicSys::MUSIC_BeatMonitorCallback), 0, 0, 0, 0, 0);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_StopBeatMonitor__9cMusicSysi);
#ifdef SKIP_ASM
void cMusicSys::MUSIC_StopBeatMonitor(int force)
{
    if (mSongInstance && (force || !Unknown3708)) {
        MONITOR_DestroyAll(static_cast<tMonitorCallback>(&cMusicSys::MUSIC_BeatMonitorCallback));
        MONITOR_DestroyAll(static_cast<tMonitorCallback>(&cMusicSys::MUSIC_BeatCallback));
        MUSIC_ClearBeatMonitor();
    }
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_BeatCallback__9cMusicSysP16cMonitorInstance);
#ifdef SKIP_ASM
int cMusicSys::MUSIC_BeatCallback(cMonitorInstance* instance)
{
    return MusicBeatCallback(instance);
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_QueueBeat__9cMusicSysP12cMusicStream);
#ifdef SKIP_ASM
void cMusicSys::MUSIC_QueueBeat(cMusicStream* stream)
{
    if (mSongInstance) {
        float beatLength = stream->GetBeatLength();
        float timeLeft = stream->GetTimeToNextBeat();
        int beat = stream->GetCurrentBeat() + 1;
        int offset = stream->func_002246A8(Unknown3704, Unknown3708);
        MONITOR_Create(static_cast<int>(timeLeft), static_cast<tMonitorCallback>(&cMusicSys::MUSIC_BeatCallback), mSongInstance, offset, beat,
                       static_cast<int>(beatLength), 0);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_ClearBeatMonitor__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::MUSIC_ClearBeatMonitor()
{
    mSongInstance->mTransitioning = 0;
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_BeatMonitorCallback__9cMusicSysP16cMonitorInstance);
#ifdef SKIP_ASM
int cMusicSys::MUSIC_BeatMonitorCallback(cMonitorInstance* instance)
{
    cMusicStream* stream = mSongInstance;
    switch (cBankManager::mBank[stream->mBank].mBankStatus) {
    case USED:
        MUSIC_QueueBeat(stream);
        return 1;
    case EMPTY:
        return 1;
    case LOADING:
        return 0;
    default:
        return 1;
    }
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_LoopBankFreeCallback__9cMusicSysP16cMonitorInstance);
#ifdef SKIP_ASM
int cMusicSys::MUSIC_LoopBankFreeCallback(cMonitorInstance* instance)
{
    if (BANK_InUse(mSongInstance->mBank)) {
        return 0;
    }
    mSongInstance->mTransitioning = 0;
    if (SndRand() & 3) {
        return 1;
    }
    MUSIC_LoadLoopBank();
    return 1;
}
#endif

INCLUDE_RODATA("sound/musicsys", D_003A0090);

INCLUDE_RODATA("sound/musicsys", D_003A0098);

INCLUDE_RODATA("sound/musicsys", D_003A00A0);

INCLUDE_RODATA("sound/musicsys", D_003A00A8);

INCLUDE_RODATA("sound/musicsys", _vt$9cMusicSys);

INCLUDE_ASM("sound/musicsys", func_00225A90__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::func_00225A90()
{
    if (Unknown3714 != 0) {
        MUSIC_Event(0);
        Unknown3714 = 0;
    }
}
#endif

INCLUDE_ASM("sound/musicsys", func_00225AC8__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::func_00225AC8()
{
    if (Unknown3714 != 1) {
        MUSIC_Event(1);
        Unknown3714 = 1;
    }
}
#endif

INCLUDE_ASM("sound/musicsys", func_00225B10__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::func_00225B10()
{
    if (Unknown3714 != 2) {
        MUSIC_Event(2);
        Unknown3714 = 2;
    }
}
#endif

INCLUDE_ASM("sound/musicsys", func_00225B58__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::func_00225B58()
{
    if (Unknown3714 != 3) {
        MUSIC_Event(3);
        Unknown3714 = 3;
    }
}
#endif

INCLUDE_ASM("sound/musicsys", func_00225BA0__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::func_00225BA0()
{
    if (Unknown3714 != 5) {
        MUSIC_Event(5);
        Unknown3714 = 5;
    }
}
#endif

INCLUDE_ASM("sound/musicsys", func_00225BE8__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::func_00225BE8()
{
    if (Unknown3714 != 4) {
        MUSIC_Event(4);
        Unknown3714 = 4;
    }
}
#endif

INCLUDE_ASM("sound/musicsys", fadeOutSong__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::fadeOutSong()
{
    MUSIC_FadeOut(4.0f);
}
#endif

INCLUDE_ASM("sound/musicsys", startBeatTracking__9cMusicSysP8cBoarder);
#ifdef SKIP_ASM
void cMusicSys::startBeatTracking(cBoarder* rider)
{
    if (!Unknown3708) {
        MUSIC_StopBeatMonitor(0);
        Unknown370C = rider;
        Unknown3708 = 1;
        MUSIC_StartBeatMonitor(1);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", stopBeatTracking__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::stopBeatTracking()
{
    if (Unknown3708) {
        MUSIC_StopBeatMonitor(1);
        Unknown3708 = 0;
    }
}
#endif

INCLUDE_ASM("sound/musicsys", getCurrentSongIndex__9cMusicSys);
#ifdef SKIP_ASM
int cMusicSys::getCurrentSongIndex()
{
    int count = 0;
    for (int i = 0; i < CurrentSong; i++) {
        count += (PlayedSongMask >> i) & 1;
    }
    return count;
}
#endif

INCLUDE_ASM("sound/musicsys", func_00225D20__9cMusicSysi);
#ifdef SKIP_ASM
// The loop bank file of the played song with this index among the played ones; -1 gives the first song's.
char* cMusicSys::func_00225D20(int index)
{
    int song = 0;
    int played = -1;
    while (played != index && song < mNumSongs) {
        played += (PlayedSongMask >> song) & 1;
        if (played != index) {
            song++;
        }
    }
    return mLoopPaths[song];
}
#endif

INCLUDE_ASM("sound/musicsys", _GLOBAL_$I$func_00222F88__FPce);
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("sound/musicsys", func_00225E00__9cMusicSys);
#ifdef SKIP_ASM
int cMusicSys::func_00225E00()
{
    return Unknown3714;
}
#endif

INCLUDE_ASM("sound/musicsys", func_00225E08__9cMusicSys);
#ifdef SKIP_ASM
int cMusicSys::func_00225E08()
{
    return Unknown3700;
}
#endif

INCLUDE_ASM("sound/musicsys", func_00225E10__9cMusicSysi);
#ifdef SKIP_ASM
void cMusicSys::func_00225E10(int value)
{
    Unknown3704 = value;
}
#endif

INCLUDE_ASM("sound/musicsys", func_00225E18__9cMusicSys);
#ifdef SKIP_ASM
int cMusicSys::func_00225E18()
{
    return Unknown3704;
}
#endif

INCLUDE_ASM("sound/musicsys", func_00225E20__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::func_00225E20()
{
    Unknown3710 = 0;
}
#endif

INCLUDE_ASM("sound/musicsys", func_00225E28__9cMusicSys);
#ifdef SKIP_ASM
int cMusicSys::func_00225E28()
{
    return Unknown3710;
}
#endif

INCLUDE_ASM("sound/musicsys", getBeatRider__9cMusicSys);
#ifdef SKIP_ASM
cBoarder* cMusicSys::getBeatRider()
{
    return Unknown370C;
}
#endif

INCLUDE_ASM("sound/musicsys", isBeatTracking__9cMusicSys);
#ifdef SKIP_ASM
int cMusicSys::isBeatTracking()
{
    return Unknown3708;
}
#endif

INCLUDE_ASM("sound/musicsys", applySongDelay__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::applySongDelay()
{
    mSongInstance->ApplyDelay(this);
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_GetCurrentSongNum__9cMusicSys);
#ifdef SKIP_ASM
int cMusicSys::MUSIC_GetCurrentSongNum()
{
    return CurrentSong;
}
#endif

INCLUDE_ASM("sound/musicsys", getCurrentLoopPath__9cMusicSys);
#ifdef SKIP_ASM
char* cMusicSys::getCurrentLoopPath()
{
    return mLoopPaths[CurrentSong];
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_SongName__9cMusicSys);
#ifdef SKIP_ASM
char* cMusicSys::MUSIC_SongName()
{
    return SongNames[CurrentSong];
}
#endif

INCLUDE_ASM("sound/musicsys", func_00225E88__9cMusicSys);
#ifdef SKIP_ASM
int cMusicSys::func_00225E88()
{
    return Unknown36E4;
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_GetNumSongs__9cMusicSys);
#ifdef SKIP_ASM
int cMusicSys::MUSIC_GetNumSongs()
{
    return mNumSongs;
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_GetStreamHandle__9cMusicSys);
#ifdef SKIP_ASM
int cMusicSys::MUSIC_GetStreamHandle()
{
    if (mSongInstance) {
        return mSongInstance->GetHandle();
    }
    return -1;
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_Current__9cMusicSys);
#ifdef SKIP_ASM
cMusicStream* cMusicSys::MUSIC_Current()
{
    return mSongInstance;
}
#endif

INCLUDE_ASM("sound/musicsys", __tf9cMusicSys);

INCLUDE_ASM("sound/musicsys", func_00225F20__FPv);

INCLUDE_ASM("sound/musicsys", func_00225F60__FPv);

// The unit's .data, at the end of the file (doc/data_sections.md).
#include "sound/musicsys.h"

extern const char D_0039FF00[];
extern const char D_0039FF18[];

void (*D_00343130)() = 0;
void (*D_00343134)() = 0;
// Nothing refers to this.
int D_00343138 = 0;
int (*D_0034313C)() = 0;
void (*gMusic100HzCallback)() = 0;
void (*gMusicShutdownCallback)() = 0;
const char* kpMusicConfigFilename = D_0039FF00;
const char* D_0034314C = D_0039FF18;
cMusicSys* gMusicSys = 0;
tPathSlot gPathSlots[24] = { { 0 } };
