#include "common.h"
#include "realmem.h"
#include "snd.h"
#include "snd2.h"
#include "stdio.h"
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
    /* 0x17 */ char Stopped;
    /* 0x18 */ char Unknown18[8];
    /* 0x20 */ void* Buffer;        // freed with REAL__MEM_free
    /* 0x24 */ signed char Unknown24;
    /* 0x25 */ char Unknown25[0xB];
    /* 0x30 */ unsigned short Pitch;
    /* 0x32 */ char Unknown32[0xA];
};
extern tPathSlot D_00343158[24];
void* func_00223098(int file); // reads a file into a new block
int func_00223128(); // the library timer callback
extern int (*D_0034313C)();
extern void (*D_00343140)(); // the callback the library calls at 100 Hz
extern void (*D_00343144)(); // called at shutdown
extern float D_00343058; // the music volume scale
extern cMusicSys* D_00343150;


INCLUDE_ASM("sound/musicsys", func_00222FE8__Fii);
#ifdef SKIP_ASM
// 87.6%, see doc/problematic_functions.md
int func_00222FE8(int index, int file)
{
    int handle = -1;
    void* buffer = func_00223098(file);
    void** slotBuffer = &D_00343158[index].Buffer;
    *slotBuffer = buffer;
    if (!buffer) {
        return -0x27;
    }
    if (func_002D0F98(&handle, buffer) == 7) {
        void* block = func_002CCF98("PATHXbkh", func_002D1428(handle), 0);
        if (block) {
            func_002D1448(block, handle);
            *slotBuffer = block;
        }
    }
    return handle;
}
#endif

INCLUDE_ASM("sound/musicsys", func_00223098__Fi);
#ifdef SKIP_ASM
void* func_00223098(int file)
{
    int size = func_002C7EC8(file);
    void* buffer = func_002CCF98("PATHXbnk", size, 0);
    int handle;
    func_002C8D98(file, 1, 0, &handle);
    func_002C8E08(handle, 0, buffer, size, 0);
    func_002C8E48(handle, 0);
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
// 80%, see doc/problematic_functions.md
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
        size = func_002D2AC0(requests) + 0x20000;
    }
    return size;
}
#endif

INCLUDE_ASM("sound/musicsys", func_002231D8);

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
// 91%, see doc/problematic_functions.md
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
    slot->Buffer = 0;
    slot->Pending = -1;
    slot->Handle = -1;
    slot->Stream = -1;
    slot->Request = -1;
    slot->Unknown0C = -1;
    slot->IsBank = 0;
    slot->Stopped = 0;
}
#endif

INCLUDE_ASM("sound/musicsys", func_002234E0__Fi);
#ifdef SKIP_ASM
// 99.5%, see doc/problematic_functions.md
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
    if (request.state != 2) {
        return 0;
    }
    return request.timebuffered >= request.timetoend;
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

INCLUDE_ASM("sound/musicsys", func_00223648);

INCLUDE_ASM("sound/musicsys", func_00223710__Fv);
#ifdef SKIP_ASM
void func_00223710()
{
    if (D_0034313C) {
        func_002D09A0(D_00343140);
        func_002CEC98(func_00223128);
        D_0034313C = 0;
        if (D_00343144) {
            D_00343144();
        }
        D_00343144 = 0;
        D_00343140 = 0;
    }
}
#endif

INCLUDE_ASM("sound/musicsys", func_00223780);

INCLUDE_ASM("sound/musicsys", func_00223950);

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
// 92%, see doc/problematic_functions.md
int func_00223B78(int index, signed char pause)
{
    unsigned short pitch;
    if (pause) {
        pitch = 0;
        D_00343158[index].SavedPitch = D_00343158[index].Pitch;
    } else {
        pitch = D_00343158[index].SavedPitch;
    }
    func_002D0908();
    if (D_00343158[index].IsBank) {
        func_002D31B8(D_00343158[index].Stream, pitch);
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

INCLUDE_ASM("sound/musicsys", func_00223CA8__FiiiScii);
#ifdef SKIP_ASM
cMusicStream* func_00223CA8(int a, int b, int c, signed char d, int e, int f)
{
    return new ("SongInstance", 0) cMusicStream(a, b, c, d, e, f);
}
#endif

INCLUDE_ASM("sound/musicsys", __12cMusicStreamiiiScii);

INCLUDE_ASM("sound/musicsys", _$_12cMusicStream);
#ifdef SKIP_ASM
cMusicStream::~cMusicStream()
{
    D_00343150->ASYNCSYS_Cancel(mBank);
    if (mHandle >= 0) {
        func_002C1A38(mHandle);
    }
    if (mpStreamBuffer) {
        func_0014A040(mpStreamBuffer);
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

INCLUDE_ASM("sound/musicsys", func_00224488__12cMusicStream);
#ifdef SKIP_ASM
void cMusicStream::func_00224488()
{
    func_002C1288(mHandle);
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
// 80%, see doc/problematic_functions.md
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
// 88.9%, see doc/problematic_functions.md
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
// 90.9%, see doc/problematic_functions.md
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
// 75%, see doc/problematic_functions.md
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
    return beat - func_002F2908(GetCurrentTime(), GetBeatLength());
}
#endif

INCLUDE_ASM("sound/musicsys", GetCurrentBeat__12cMusicStream);
#ifdef SKIP_ASM
// 83.3%, see doc/problematic_functions.md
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

INCLUDE_ASM("sound/musicsys", func_00224CF8);

INCLUDE_ASM("sound/musicsys", func_00224E68);

INCLUDE_ASM("sound/musicsys", func_00225090);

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

INCLUDE_ASM("sound/musicsys", func_002253E8__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::func_002253E8()
{
    if (mSongInstance) {
        mSongInstance->func_00224488();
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
// 85%, see doc/problematic_functions.md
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
