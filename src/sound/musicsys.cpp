#include "common.h"
#include "file_stubs.h"
#include "filesys_internal.h"
#include "realmem.h"
#include "snd.h"
#include "snd2.h"
#include "stdio.h"
#include "string.h"
#include "sound/musicsys.h"
#include "sound/controller.h"
#include "sound/soundsys.h"

// The PATH player table (unnamed): one slot per player, 24 in all. Size 0x3C.
struct tPathSlot {
    /* 0x00 */ int Handle;          // the SND stream, or -1
    /* 0x04 */ int Stream;          // the bank player's stream
    /* 0x08 */ int Request;         // the stream's current request
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ int Pending;
    /* 0x14 */ unsigned short SavedPitch; // the pitch to restore after a pause
    /* 0x16 */ signed char IsBank;  // set when the slot plays a bank sound rather than a stream
    /* 0x17 */ char Name[9];        // the file's name, without its extension
    /* 0x20 */ void* Buffer;        // freed with REAL__MEM_free
    /* 0x24 */ SNDPLAYOPTS Opts;
};
extern tPathSlot D_00343158[24];
int func_00222FB0(); // a free slot, or a negative number
void* func_00223098(const char* file); // reads a file into a new block
int func_00223128(); // the library timer callback
extern int (*D_0034313C)();
extern void (*D_00343140)(); // the callback the library calls at 100 Hz
extern void (*D_00343144)(); // called at shutdown
extern float D_00343058; // the music volume scale
extern cMusicSys* D_00343150;


int func_002FD260(const char* text); // strlen

INCLUDE_ASM("sound/musicsys", func_00222FE8__FiPCc);
#ifdef SKIP_ASM
// 97.3%, see doc/problematic_functions.md
int func_00222FE8(int index, const char* file)
{
    int handle = -1;
    void* buffer = func_00223098(file);
    void** slotBuffer = &D_00343158[index].Buffer;
    *slotBuffer = buffer;
    if (!buffer) {
        return -0x27;
    }
    if (func_002D0F98(&handle, buffer) == 7) {
        int size = SNDbankheadersize(handle);
        void* block = func_002CCF98("PATHXbkh", size, 0);
        if (block) {
            func_002D1448(block, handle);
            *slotBuffer = block;
        }
    }
    return handle;
}
#endif

INCLUDE_ASM("sound/musicsys", func_00223098__FPCc);
#ifdef SKIP_ASM
void* func_00223098(const char* file)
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

INCLUDE_ASM("sound/musicsys", func_00223128__Fv);
#ifdef SKIP_ASM
int func_00223128()
{
    if (D_0034313C) {
        D_0034313C();
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/musicsys", func_00223158__Fv);
#ifdef SKIP_ASM
// 80.0%, see doc/problematic_functions.md
int func_00223158()
{
    return static_cast<int>(static_cast<float>(func_002CFAC0()) / static_cast<float>(D_003BBA9C) * 1000.0f);
}
#endif

INCLUDE_ASM("sound/musicsys", func_002231A8__Fii);
#ifdef SKIP_ASM
int func_002231A8(int requests, int priority)
{
    int size = 0;
    if (priority > 0) {
        size = func_002D2AC0(requests, priority) + 0x20000;
    }
    return size;
}
#endif

INCLUDE_ASM("sound/musicsys", func_002231D8__FPCcP11SNDPLAYOPTSiiPvi);
#ifdef SKIP_ASM
// 98.8%, see doc/problematic_functions.md
// Opens a player slot on a stream, or (with no priority) on a bank file; returns the slot, or an error.
int func_002231D8(const char* name, SNDPLAYOPTS* opts, int requests, int priority, void* buffer, int size)
{
    int index = func_00222FB0();
    if (index < 0) {
        return -0xD;
    }
    if (opts) {
        D_00343158[index].Opts = *opts;
    } else {
        func_002D4A60(&D_00343158[index].Opts);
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
    sprintf(D_00343158[index].Name, "%-8s", base + 1);
    if (priority > 0) {
        D_00343158[index].Handle = func_002D2888(&D_00343158[index].Opts, requests, priority, buffer, size);
    } else {
        D_00343158[index].IsBank = 1;
        D_00343158[index].Handle = func_00222FE8(index, reinterpret_cast<int>(name));
    }
    return D_00343158[index].Handle > -1 ? index : D_00343158[index].Handle;
}
#endif

INCLUDE_ASM("sound/musicsys", func_002233F0__Fi);
#ifdef SKIP_ASM
int func_002233F0(int index)
{
    if (D_00343158[index].IsBank) {
        return D_00343158[index].Handle;
    }
    return -1;
}
#endif

INCLUDE_ASM("sound/musicsys", func_00223420__Fi);
#ifdef SKIP_ASM
int func_00223420(int index)
{
    if (!D_00343158[index].IsBank) {
        return D_00343158[index].Handle;
    }
    return -1;
}
#endif

INCLUDE_ASM("sound/musicsys", func_00223450__Fi);
#ifdef SKIP_ASM
void func_00223450(int index)
{
    tPathSlot* slot = &D_00343158[index];
    if (slot->IsBank) {
        func_002D1200(slot->Handle);
        if (slot->Buffer) {
            REAL__MEM_free(slot->Buffer);
        }
    } else {
        func_002D28A8(slot->Handle);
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

INCLUDE_ASM("sound/musicsys", func_002234E0__Fi);
#ifdef SKIP_ASM
int func_002234E0(int index)
{
    tPathSlot* slot = &D_00343158[index];
    if (slot->IsBank) {
        return 1;
    }
    SNDSTREAMSTATUS status;
    func_002D0908();
    int result = func_002D2B08(slot->Handle, &status);
    func_002D0938();
    if (result < 0) {
        return 1;
    }
    if (status.outstandingrequests >= 2) {
        return 0;
    }
    SNDREQUESTSTATUS request;
    func_002D0908();
    result = func_002D2C10(status.currentrequest, &request);
    func_002D0938();
    if (result < 0 || request.state == 3) {
        return 1;
    }
    if (request.state == 2 && request.timebuffered >= request.timetoend) {
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/musicsys", func_002235A0__Fi);
#ifdef SKIP_ASM
int func_002235A0(int index)
{
    tPathSlot* slot = &D_00343158[index];
    int result;
    if (slot->IsBank) {
        func_002D0908();
        result = func_002D3358(D_00343158[index].Stream) * 10;
        func_002D0938();
    } else {
        SNDSTREAMSTATUS status;
        func_002D0908();
        func_002D2B08(slot->Handle, &status);
        func_002D0938();
        result = status.timebuffered;
    }
    return result < 0 ? 0 : result;
}
#endif

INCLUDE_ASM("sound/musicsys", func_00223648__FPFv_iPFv_vT1);
#ifdef SKIP_ASM
extern const char* D_003BB9B4; // the PATH library's source file name and line (its assert information)
extern int D_003BB9B8;
typedef void (*tPathHook)();
extern tPathHook D_003BBAAC;
extern tPathHook D_00343130;
extern tPathHook D_00343134;

// Starts the PATH player: clears the 24 slots, installs the library's callbacks and hooks.
void func_00223648(int (*timerCallback)(), void (*callback)(), void (*shutdown)())
{
    for (unsigned int i = 0; i < 24; i++) {
        D_00343158[i].Handle = -1;
        D_00343158[i].Stream = -1;
        D_00343158[i].Request = -1;
        D_00343158[i].Unknown0C = -1;
        D_00343158[i].Pending = -1;
        D_00343158[i].IsBank = 0;
        D_00343158[i].Name[0] = 0;
        D_00343158[i].Buffer = 0;
    }
    D_0034313C = timerCallback;
    D_00343144 = shutdown;
    D_00343140 = callback;
    SNDSYS_add100hzclient(callback);
    func_002CEBE8(func_00223128, 5, 100);
    D_003BB9B4 = "libs/pathxSND.c";
    D_003BB9B8 = 381;
    D_00343130 = D_003BBAAC;
    D_00343134 = (tPathHook)printf;
}
#endif

INCLUDE_ASM("sound/musicsys", func_00223710__Fv);
#ifdef SKIP_ASM
void func_00223710()
{
    if (D_0034313C) {
        func_002D09A0(D_00343140);
        SYNCTASK_del(func_00223128);
        D_0034313C = 0;
        if (D_00343144) {
            D_00343144();
        }
        D_00343144 = 0;
        D_00343140 = 0;
    }
}
#endif

INCLUDE_ASM("sound/musicsys", func_00223780__FiPiT1);
#ifdef SKIP_ASM
// 94.1%, see doc/problematic_functions.md
// Gives the slot's current time and time to its end, in ms; returns its request, or an error.
int func_00223780(int index, int* currentTime, int* timeToEnd)
{
    SNDSTREAMSTATUS status;
    SNDREQUESTSTATUS request;
    int result;
    tPathSlot* slot = &D_00343158[index];
    *currentTime = -1;
    *timeToEnd = -1;
    if (slot->Handle < 0) {
        return -8;
    }
    if (slot->IsBank) {
        if (D_00343158[index].Unknown0C < 0) {
            return -8;
        }
        unsigned short format[8]; // the sample rate first
        char info[0x70];
        unsigned int samples;
        result = func_002D1570(slot->Handle, D_00343158[index].Unknown0C, format, info, &samples);
        if (result < 0) {
            return result;
        }
        func_002D0908();
        *timeToEnd = func_002D3358(D_00343158[index].Stream);
        func_002D0938();
        if (*timeToEnd < 0) {
            return *timeToEnd;
        }
        *timeToEnd *= 10;
        *currentTime = static_cast<int>(static_cast<float>(samples) / format[0] * 1000.0f) - *timeToEnd;
        return D_00343158[index].Stream;
    }
    func_002D0908();
    result = func_002D2B08(slot->Handle, &status);
    if (result >= 0) {
        result = func_002D2C10(status.currentrequest, &request);
    }
    func_002D0938();
    if (result < 0) {
        return result;
    }
    *currentTime = request.currenttime;
    *timeToEnd = request.timetoend;
    return status.currentrequest;
}
#endif

INCLUDE_ASM("sound/musicsys", func_00223950__FiiPCcUiScScSc);
#ifdef SKIP_ASM
int func_00223B70(int index, int value);

// Queues a file on a PATH slot, or plays a bank sound on it.
int func_00223950(int index, int priority, const char* name, unsigned int key, signed char volume, signed char patch,
                  signed char purge)
{
    int result;
    if (volume >= 0) {
        D_00343158[index].Opts.vol = volume;
        func_00223B70(index, volume);
    }
    if (D_00343158[index].IsBank) {
        D_00343158[index].Unknown0C = key + patch - 1;
        func_002D0908();
        result = func_002D1718(D_00343158[index].Handle, D_00343158[index].Unknown0C, &D_00343158[index].Opts);
        func_002D0938();
        D_00343158[index].Stream = result;
    } else {
        if (purge) {
            func_002D2968(D_00343158[index].Handle);
        }
        result = func_002D2948(D_00343158[index].Handle, priority, name, key * 4);
        D_00343158[index].Request = result;
    }
    return result;
}
#endif

INCLUDE_ASM("sound/musicsys", func_00223A90__Fii);
#ifdef SKIP_ASM
void func_00223A90(int index, int hold)
{
    if (!D_00343158[index].IsBank) {
        func_002D2D50(D_00343158[index].Request, hold);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", func_00223AC0__Fiii);
#ifdef SKIP_ASM
int func_00223AC0(int index, int value, int time)
{
    func_002D0908();
    D_00343158[index].Pending = value;
    int result;
    if (D_00343158[index].IsBank) {
        result = func_002D3048(D_00343158[index].Stream, time / 10, value);
    } else {
        result = func_002D2E50(D_00343158[index].Handle, time, value);
    }
    func_002D0938();
    return result;
}
#endif

INCLUDE_ASM("sound/musicsys", func_00223B70__Fii);
#ifdef SKIP_ASM
int func_00223B70(int index, int value)
{
    return 0;
}
#endif

INCLUDE_ASM("sound/musicsys", func_00223B78__FiSc);
#ifdef SKIP_ASM
int func_00223B78(int index, signed char pause)
{
    unsigned short pitch;
    if (pause) {
        pitch = 0;
        D_00343158[index].SavedPitch = D_00343158[index].Opts.pitchmult;
    } else {
        pitch = D_00343158[index].SavedPitch;
    }
    func_002D0908();
    if (D_00343158[index].IsBank) {
        SNDpitchmult(D_00343158[index].Stream, pitch);
    } else {
        func_002D2F10(D_00343158[index].Handle, pitch);
    }
    func_002D0938();
    return 0;
}
#endif

INCLUDE_ASM("sound/musicsys", func_00223C40__Fi);
#ifdef SKIP_ASM
int func_00223C40(int index)
{
    func_002D0908();
    if (D_00343158[index].IsBank) {
        func_002D3260(D_00343158[index].Stream);
    } else {
        func_002D2968(D_00343158[index].Handle);
    }
    func_002D0938();
    return 0;
}
#endif

INCLUDE_ASM("sound/musicsys", func_00223CA8__FPCcT0P8cMonitorScPfi);
#ifdef SKIP_ASM
cMusicStream* func_00223CA8(const char* path, const char* name, cMonitor* monitor, signed char volume, float* volControl,
                            int bank)
{
    return new ("SongInstance", 0) cMusicStream(path, name, monitor, volume, volControl, bank);
}
#endif

INCLUDE_ASM("sound/musicsys", __12cMusicStreamPCcT1P8cMonitorScPfi);
#ifdef SKIP_ASM
// 95.8%, see doc/problematic_functions.md
// Reads the song's section of music.inf and starts the PATH player on its files.
cMusicStream::cMusicStream(const char* path, const char* name, cMonitor* monitor, signed char volume, float* volControl,
                           int bank)
    : mHandle(-1), mpStreamBuffer(0), mBank(bank), mpVolControl(volControl), mVolume(volume), mFadingOut(0),
      mNumBankData(0), mTransitioning(0), mBPM(120.0f), mBeatsPerMeasure(4), mMeasuresPerBar(2), mPhrasesPerBank(4),
      Unknown110(2), Unknown114(8), mPhraseAlign(16), mDelayCount(0), mDelayFeedback(90), mDelayTime(100),
      Unknown128(50), mPathLevel(100), Unknown130(100)
{
    mpStreamBuffer = new ("PathfinderStream", 0) char[0x37000];
    D_00343150->mParser.rewind();
    if (D_00343150->mParser.FindSection(name)) {
        while (!D_00343150->mParser.IsEOF()) {
            char* key = D_00343150->mParser.GetName();
            D_00343150->mParser.AssignString("PATHDATA", mPathData);
            D_00343150->mParser.AssignString("MUSDATA", mMusData);
            D_00343150->mParser.AssignFloat("BPM", &mBPM);
            D_00343150->mParser.AssignInt("BeatsPerMeasure", &mBeatsPerMeasure);
            D_00343150->mParser.AssignInt("MeasuresPerBar", &mMeasuresPerBar);
            D_00343150->mParser.AssignInt("PhrasesPerbank", reinterpret_cast<int*>(&mPhrasesPerBank));
            D_00343150->mParser.AssignInt("BeatsPerPhrase", &Unknown114);
            D_00343150->mParser.AssignInt("PhraseAlign", &mPhraseAlign);
            D_00343150->mParser.AssignInt("DelayCount", &mDelayCount);
            D_00343150->mParser.AssignInt("DelayTime", &mDelayTime);
            D_00343150->mParser.AssignInt("DelayFeedback", &mDelayFeedback);
            D_00343150->mParser.AssignInt("DelayLevel", &Unknown128);
            D_00343150->mParser.AssignInt("PathLevel", &mPathLevel);
            D_00343150->mParser.AssignInt("AsyncLevel", &Unknown130);
            if (D_00343150->mParser.AssignString("LOOPDATA", mLoopData[mNumBankData])) {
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
    func_002C82F0(file, mPathFile, sizeof(mPathFile));
    func_002C0B08(mPathFile);
    sprintf(file, "%s%s", path, mMusData);
    monitor->OPTS_ScaleVol(mPathLevel / 100.0f);
    mHandle = func_002C0CB0(0, 0, file, 500, monitor->OPTS_Current(), 2, 150, mpStreamBuffer, 0x37000);
}
#endif

INCLUDE_ASM("sound/musicsys", _$_12cMusicStream);
#ifdef SKIP_ASM
cMusicStream::~cMusicStream()
{
    D_00343150->ASYNCSYS_Cancel(mBank);
    if (mHandle >= 0) {
        func_002C1A38(mHandle);
    }
    if (mpStreamBuffer) {
        delete[] mpStreamBuffer;
    }
}
#endif

INCLUDE_ASM("sound/musicsys", func_002243E8__12cMusicStream);
#ifdef SKIP_ASM
void cMusicStream::func_002243E8()
{
    func_002D0908();
    func_002D2F10(GetHandle(), 0);
    func_002D0938();
}
#endif

INCLUDE_ASM("sound/musicsys", func_00224420__12cMusicStream);
#ifdef SKIP_ASM
void cMusicStream::func_00224420()
{
    func_002D0908();
    func_002D2F10(GetHandle(), 0x1000);
    func_002D0938();
}
#endif

INCLUDE_ASM("sound/musicsys", func_00224458__12cMusicStreami);
#ifdef SKIP_ASM
void cMusicStream::func_00224458(int value)
{
    func_002C15C8(mHandle, value, 0);
}
#endif

INCLUDE_ASM("sound/musicsys", func_00224470__12cMusicStreami);
#ifdef SKIP_ASM
void cMusicStream::func_00224470(int value)
{
    func_002C15C8(mHandle, value, 1);
}
#endif

INCLUDE_ASM("sound/musicsys", func_00224488__12cMusicStreami);
#ifdef SKIP_ASM
void cMusicStream::func_00224488(int arg)
{
    func_002C1288(mHandle, arg);
}
#endif

INCLUDE_ASM("sound/musicsys", func_00224490__12cMusicStream);
#ifdef SKIP_ASM
void cMusicStream::func_00224490()
{
    func_002C1130(mHandle);
}
#endif

INCLUDE_ASM("sound/musicsys", func_00224498__12cMusicStream);
#ifdef SKIP_ASM
// 80.3%, see doc/problematic_functions.md
void cMusicStream::func_00224498()
{
    if (mFadingOut == 0) {
        float volume;
        if (mpVolControl) {
            volume = mVolume * (mPathLevel / 100.0f) * *mpVolControl;
        } else {
            volume = mVolume * (mPathLevel / 100.0f);
        }
        volume *= D_00343058;
        func_002D0908();
        int handle = GetHandle();
        signed char level;
        if (volume < 127.0f) {
            if (volume < 0.0f) {
                level = 0;
            } else {
                level = static_cast<signed char>(static_cast<int>(volume));
            }
        } else {
            level = 127;
        }
        func_002D2E10(handle, level);
        func_002D0938();
    }
}
#endif

INCLUDE_ASM("sound/musicsys", FadeOut__12cMusicStreamf);
#ifdef SKIP_ASM
void cMusicStream::FadeOut(float seconds)
{
    func_002D0908();
    func_002D2E50(GetHandle(), static_cast<int>(seconds * 1000.0f), 0);
    func_002D0938();
    mFadingOut = 1;
}
#endif

INCLUDE_ASM("sound/musicsys", GetHandle__12cMusicStream);
#ifdef SKIP_ASM
int cMusicStream::GetHandle()
{
    int slot = func_002C1168(mHandle);
    return D_00343158[slot].Handle;
}
#endif

INCLUDE_ASM("sound/musicsys", GetRandomBank__12cMusicStream);
#ifdef SKIP_ASM
int cMusicStream::GetRandomBank()
{
    return D_003436F8->SndRand() % mNumBankData;
}
#endif

INCLUDE_ASM("sound/musicsys", func_002246A8__12cMusicStreamii);
#ifdef SKIP_ASM
int cMusicStream::func_002246A8(int a, int b)
{
    if (!a) {
        if (!b) {
            return (D_003436F8->SndRand() % (mPhrasesPerBank - 1)) * mPhraseAlign;
        }
    } else if (!b) {
        return (D_003436F8->SndRand() % Unknown110 + mPhrasesPerBank) * mPhraseAlign;
    }
    return (mPhrasesPerBank - 1) * mPhraseAlign;
}
#endif

INCLUDE_ASM("sound/musicsys", func_00224768__12cMusicStream);
#ifdef SKIP_ASM
int cMusicStream::func_00224768()
{
    int info[8];
    func_002C1190(mHandle, info);
    return info[0];
}
#endif

INCLUDE_ASM("sound/musicsys", GetStatus__12cMusicStreamP15SNDSTREAMSTATUS);
#ifdef SKIP_ASM
int cMusicStream::GetStatus(SNDSTREAMSTATUS* overhead)
{
    return func_002D2B08(GetHandle(), overhead);
}
#endif

INCLUDE_ASM("sound/musicsys", GetRequestStatus__12cMusicStreamP16SNDREQUESTSTATUS);
#ifdef SKIP_ASM
void cMusicStream::GetRequestStatus(SNDREQUESTSTATUS* status)
{
    SNDSTREAMSTATUS overhead;
    GetStatus(&overhead);
    func_002D2C10(overhead.currentrequest, status);
}
#endif

INCLUDE_ASM("sound/musicsys", GetCurrentTime__12cMusicStream);
#ifdef SKIP_ASM
// 88.8%, see doc/problematic_functions.md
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
// 75.0%, see doc/problematic_functions.md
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
        int bank = mBank;
        int inUse = 0;
        func_002D0908();
        if (banks->BANK_Used(bank)) {
            inUse = func_002D14D0(banks->BANK_Handle(bank)) == 1;
        }
        func_002D0938();
        if (!inUse) {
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

INCLUDE_ASM("sound/musicsys", __9cMusicSysii14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
extern const char* D_00343148; // data/config/music.inf

cMusicSys::cMusicSys(int MaxBanks, int numStreams, eSOUNDDEF_MODE audioMode)
    : cStreamSys(MaxBanks, numStreams, audioMode), mParser(D_00343148, 0)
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
    D_00343150 = this;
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
    D_00343150 = 0;
}
#endif

INCLUDE_ASM("sound/musicsys", func_00224CF8__9cMusicSysPCc);
#ifdef SKIP_ASM
// 89.5%, see doc/problematic_functions.md
extern const char* D_0034314C; // data/config/music.inf

void cMusicSys::func_00224CF8(const char* section)
{
    FileParser file(D_0034314C, 0x10);
    PlayedSongMask = 0;
    Unknown36E4 = 0;
    if (file.FindPartialSection(section)) {
        file.SkipSectionNames();
        const char* key = "SONG";
        while (!file.IsEOF() && func_00225588() < 4) {
            if (stricmp_(key, file.GetName()) == 0) {
                char song[0x40];
                file.AssignString(key, song);
                char (*name)[0x20] = SongNames;
                for (int i = 0; i < mNumSongs; i++, name++) {
                    if (func_002FD7F0(*name, song)) {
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
    func_00225660();
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_Play__9cMusicSysPCciPf);
#ifdef SKIP_ASM
// 99.2%, see doc/problematic_functions.md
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
// 96.3%, see doc/problematic_functions.md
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
        mSongInstance = func_00223CA8(mBasePath, name, this, volume, volControl, bank);
    } else {
        mSongInstance = func_00223CA8(mBasePath, SongNames[CurrentSong], this, volume, volControl, bank);
    }
    MUSIC_LoadLoopBank();
    Unknown3700 = 1;
}
#endif

INCLUDE_ASM("sound/musicsys", func_00225240__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::func_00225240()
{
    if (mSongInstance) {
        mSongInstance->func_002243E8();
    }
}
#endif

INCLUDE_ASM("sound/musicsys", func_00225260__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::func_00225260()
{
    if (mSongInstance) {
        mSongInstance->func_00224420();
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
    func_00225260();
    delete mSongInstance;
    mSongInstance = 0;
    Unknown3700 = 0;
}
#endif

INCLUDE_ASM("sound/musicsys", func_00225318__9cMusicSysi);
#ifdef SKIP_ASM
void cMusicSys::func_00225318(int value)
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

INCLUDE_ASM("sound/musicsys", func_002253E8__9cMusicSysi);
#ifdef SKIP_ASM
void cMusicSys::func_002253E8(int arg)
{
    if (mSongInstance) {
        mSongInstance->func_00224488(arg);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", func_00225408__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::func_00225408()
{
    if (mSongInstance) {
        mSongInstance->func_00224490();
    }
}
#endif

INCLUDE_ASM("sound/musicsys", func_00225428__9cMusicSysSc);
#ifdef SKIP_ASM
void cMusicSys::func_00225428(signed char volume)
{
    if (mSongInstance) {
        mSongInstance->mVolume = volume;
    }
}
#endif

INCLUDE_ASM("sound/musicsys", func_00225448__9cMusicSysf);
#ifdef SKIP_ASM
void cMusicSys::func_00225448(float seconds)
{
    if (mSongInstance) {
        mSongInstance->FadeOut(seconds);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_FadeVolume__9cMusicSysScf);
#ifdef SKIP_ASM
// 85.1%, see doc/problematic_functions.md
void cMusicSys::MUSIC_FadeVolume(signed char value, float seconds)
{
    if (mSongInstance && value != mSongInstance->mVolume) {
        int current = mSongInstance->mVolume;
        int delta = (value - current) / 25;
        mFadeTarget = value;
        mFadeVolume = current;
        mFadeStep = delta / seconds;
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

INCLUDE_ASM("sound/musicsys", func_00225588__9cMusicSys);
#ifdef SKIP_ASM
int cMusicSys::func_00225588()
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

INCLUDE_ASM("sound/musicsys", func_002255C0__9cMusicSysi);
#ifdef SKIP_ASM
void cMusicSys::func_002255C0(int count)
{
    CurrentSong = -1;
    func_00225660();
    if (count > 0) {
        do {
            func_00225660();
        } while (--count);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", func_00225618__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::func_00225618()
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

INCLUDE_ASM("sound/musicsys", func_00225660__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::func_00225660()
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

INCLUDE_ASM("sound/musicsys", func_002256A0__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::func_002256A0()
{
    if (mSongInstance) {
        mSongInstance->func_00224498();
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
    int inUse = 0;
    int bank = mSongInstance->mBank;
    func_002D0908();
    if (BANK_Used(bank)) {
        inUse = func_002D14D0(BANK_Handle(bank)) == 1;
    }
    func_002D0938();
    if (inUse) {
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
