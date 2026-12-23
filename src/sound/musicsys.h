#ifndef SOUND_MUSICSYS_H
#define SOUND_MUSICSYS_H

#include "common.h"
#include "snd.h"

class cBoarder;
#include "sound/streamsys.h"
#include "sound/banksys.h"
#include "sound/monitor.h"
#include "sound/fileparser.h"

class cMusicSys;
class cBankManager;

// One song as the music system plays it (SSX 3's cMusicStream, which holds a separate cSongConfiguration; here the
// song's settings are part of the object). Size 0x7134; the allocation tag is "SongInstance". Only the members used
// by decompiled code are declared.
class cMusicStream {
public:
    cMusicStream(const char* path, const char* name, cMonitor* monitor, signed char volume, float* volControl, int bank);
    ~cMusicStream();
    int GetHandle(); // the stream's handle in the player table
    int GetRandomBank(); // a random number below mNumBankData
    int GetStatus(SNDSTREAMSTATUS* overhead);
    void GetRequestStatus(SNDREQUESTSTATUS* status);
    float GetCurrentTime(); // the request's current time, or 0
    float GetTimeToEnd(); // the request's time to end, or GetBarLength()
    float GetBeatLength(); // the length of a beat in ms
    float GetBarLength(); // GetBeatLength() times mBeatsPerMeasure and mMeasuresPerBar
    float GetTimeRemaining();
    float GetTimeToNextBeat(); // the time left in the current beat
    int GetCurrentBeat(); // the current beat number
    void FadeOut(float seconds);
    void SetVolume(signed char value) { mVolume = value; }
    // Unnamed members, each a call into the PATH library on the stream's handle.
    void func_002243E8();
    void func_00224420();
    void func_00224458(int value);
    void func_00224470(int value);
    void func_00224488(int arg);
    void func_00224490(int latency);
    void func_00224498();
    int IsLoopBankBusy(cBankManager* banks);
    int func_00224768();
    int func_002246A8(int a, int b);
    void ApplyDelay(cMusicSys* sys); // copies the song's delay settings into the system's play options

    /* 0x000 */ int mHandle;
    /* 0x004 */ char* mpStreamBuffer;
    /* 0x008 */ int mBank;
    /* 0x00C */ float* mpVolControl;
    /* 0x010 */ signed char mVolume;
    /* 0x014 */ int mFadingOut;
    /* 0x018 */ char mPathData[0x20]; // the song's file names, under the music directory
    /* 0x038 */ char mMusData[0x20];
    /* 0x058 */ char mLoopData[5][0x20]; // the loop bank file names, mNumBankData of them
    /* 0x0F8 */ unsigned int mNumBankData;
    /* 0x0FC */ int mTransitioning; // while a loop bank is loading or the beat monitor runs
    /* 0x100 */ float mBPM; // divides 60.0f in GetBeatLength: a tempo in beats per minute
    /* 0x104 */ int mBeatsPerMeasure;
    /* 0x108 */ int mMeasuresPerBar;
    /* 0x10C */ unsigned int mPhrasesPerBank;
    /* 0x110 */ unsigned int Unknown110;
    /* 0x114 */ int Unknown114;
    /* 0x118 */ int mPhraseAlign;
    /* 0x11C */ int mDelayCount;
    /* 0x120 */ int mDelayFeedback;
    /* 0x124 */ int mDelayTime;
    /* 0x128 */ int Unknown128;
    /* 0x12C */ int mPathLevel;
    /* 0x130 */ int Unknown130; // the beats' level, in percent
    /* 0x134 */ char mPathFile[0x7000]; // the path file mPathData names
};

// The music system. Only the members used by decompiled code are declared.
class cMusicSys : public cStreamSys {
public:
    cMusicSys(int MaxBanks, int numStreams, eSOUNDDEF_MODE audioMode); // not decompiled yet; declared for the base
    ~cMusicSys();
    // Unnamed members that forward to the current song.
    void func_00225240();
    void func_00225A90();
    void func_00225AC8();
    void func_00225B10();
    void func_00225B58();
    void func_00225BA0();
    void func_00225BE8();
    void func_00225C30();
    void func_00225C40(cBoarder* rider); // starts the beat monitor (unnamed)
    int func_00225CE0(); // how many songs have been played (the set bits of PlayedSongMask, unnamed)
    void MUSIC_Play(const char* name, int bank, float* volControl); // plays a song by name (SSX 3's name)
    void MUSIC_Start(const char* name, int bank); // (SSX 3's name)
    void func_00225CA8(); // stops the beat monitor if one runs (unnamed)
    void func_00225260();
    void func_002253E8(int arg);
    void func_00225408(int latency);
    void func_00225428(signed char volume);
    void func_00225448(float seconds);
    void func_00225318(int value);
    void func_00225380(int value);
    int func_00225588();
    void func_00225618();
    void func_00225660();
    void func_002256A0();
    void MUSIC_ClearBeatMonitor();
    // Monitor callback: goes on to the pure virtual slot 13, which the audio layer above fills.
    int MUSIC_BeatCallback(cMonitorInstance* instance);
    int MUSIC_FadeVolumeCallback(cMonitorInstance* instance); // the fade's monitor callback
    void MUSIC_FadeVolume(signed char value, float seconds); // fades the song's volume to value over the given time
    virtual int MusicBeatCallback(cMonitorInstance* cue) = 0;
    void func_002255C0(int count);
    int MUSIC_BeatMonitorCallback(cMonitorInstance* instance);
    int MUSIC_LoopBankFreeCallback(cMonitorInstance* instance);
    void MUSIC_StartBeatMonitor(int force);
    void MUSIC_StopBeatMonitor(int force);
    void MUSIC_Stop();
    void func_00225E40(); // unnamed
    // SSX 3's names.
    int MUSIC_GetNumSongs();
    int MUSIC_GetCurrentSongNum();
    char* MUSIC_SongName();
    int MUSIC_GetStreamHandle(); // -1 without a song
    cMusicStream* MUSIC_Current();
    // Unnamed.
    char* func_00225D20(int index); // a played song's loop bank file
    char* func_00225E58(); // the current song's
    int func_00225E00();
    int func_00225E08();
    void func_00225E10(int value);
    int func_00225E18();
    void func_00225E20();
    int func_00225E28();
    cBoarder* func_00225E30();
    int func_00225E38();
    int func_00225E88();
    void MUSIC_LoadLoopBank();
    void MUSIC_QueueBeat(cMusicStream* stream);
    void func_00224CF8(const char* section); // marks the songs the section of music.inf lists as played

    /* 0xA54 */ FileParser mParser; // reads data/config/music.inf
    /* 0x1260 */ char mBasePath[0x80]; // the music directory (SSX 3's name)
    /* 0x12E0 */ char SongNames[32][0x20];
    /* 0x16E0 */ char mLoopPaths[32][0x100]; // each song's loop bank file
    /* 0x36E0 */ int mNumSongs;
    /* 0x36E4 */ int Unknown36E4;
    /* 0x36E8 */ int CurrentSong;
    /* 0x36EC */ int PlayedSongMask; // one bit per song
    /* 0x36F0 */ cMusicStream* mSongInstance;
    /* 0x36F4 */ float mFadeStep; // volume fade: step per callback
    /* 0x36F8 */ float mFadeVolume; // the volume reached
    /* 0x36FC */ int mFadeTarget;
    /* 0x3700 */ int Unknown3700;
    /* 0x3704 */ int Unknown3704;
    /* 0x3708 */ bool Unknown3708;
    /* 0x370C */ cBoarder* Unknown370C; // the rider func_00225C40 was called for
    /* 0x3710 */ int Unknown3710;
    /* 0x3714 */ int Unknown3714;
};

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
int func_00222FB0(); // the first free slot, or 24

#endif /* SOUND_MUSICSYS_H */
