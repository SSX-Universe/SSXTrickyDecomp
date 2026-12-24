// Descriptive file name (the real one isn't known).
#include "common.h"
#include "realthread.h"
#include "sound/bxaudio.h"
#include "bx/bxutil.h"
#include "math/eamath.h"
#include "realmem.h"
#include "snd_internal.h"
#include "realthread.h"
#include "realtimer.h"
#include "synctask.h"
#include <string.h>
#include <stdio.h>
#include "sound/fileparser.h"
#include "ai/ai.h"
#include "sound/sndplayopts.h"
#include "sound/icepick/worldsound.h"
#include "sound/icepick/worldtriggermanager.h"
#include "object/counternode.h"
#include "object/objnodes.h"
#include "fe/fe3dscene.h"
#include "main/gamedata.h"
#include "util/debugmenu.h"

#ifdef SKIP_ASM
// The interface defaults this file's static initialiser sets up (0x0021E598); the colours come first in retail.
#include "ui/overlaycolours.h"
#include "ui/overlaydefaults.h"
#endif

// The volume controls' scale factors (unnamed).
extern float gSFXScaling;
extern float gMusicScaling;
extern float gCharSpchScaling;
extern float gPASpchScaling;
// Descriptive name: Scales the volume of the jukebox.
extern float gJukeboxScaling;
// Descriptive name: Scales the volume that the sound settings call uber.
extern float gUberScaling;
// Descriptive name: The path of the sound levels' .INF file.
extern const char* kpAudioConfigFilename; // paths of sound .INF files
extern const char* kpSoundBankConfigFilename;
// Descriptive name: Set while the wind of a long jump fades the music.
extern int gWindFadesMusic;
// Descriptive name: The application tick of the last punch sound.
extern int gLastPunchSoundTick; // the app's tick (Unknown10) of the last punch sound
// Descriptive name: The level the music goes down to during the introduction.
extern float gIntroDuckLevel;
// Descriptive name: compiles the surface's section for a sound into the byte program that RunBoardProgram runs.
// unnamed
tAudioUnknown50* CompileBoardProgram(tAudioUnknown50* program, FileParser* file, const char* surface,
    const char* sound);
int bxStringHash(char* name);
cListNode* findByHashName(cList* list, unsigned int hash); // unnamed: finds a node by its name's hash
// Descriptive name: the size of the rider's speed along his slip direction, as a whole number.
int GetSlipSpeed(cBoarder* rider); // unnamed: defined below
void SayEventStart(cBXAudio* audio); // unnamed
void FreeNarratorBreakpoints(cBXAudio* audio); // unnamed
// Descriptive name: runs a surface's sound program for the rider and gives the volume and the bend.
void RunBoardProgram(tAudioUnknown50* program, cBoarder* rider, int* vol, int* pitch); // unnamed

// Two inline functions that are no members: the unit would have a copy of an inline member, and retail has none.
// Descriptive name: frees the sound programs of the boards.
static inline void freeBoardPrograms(cBXAudio* audio)
{
    for (int i = 0; i < 10; i++) {
        audio->Unknown745C[i].Free();
        audio->Unknown777C[i].Free();
        audio->Unknown7A9C[i].Free();
    }
}

// Sets one control's duck level and applies it (SSX 3's ApplyDuck, a member there).
static inline void applyDuck(cBXAudio* audio, int control, float level)
{
    audio->mDuckLevel[control] = level;
    audio->mSoundVolume[control].appliedVolume = audio->mSoundVolume[control].curVolume * level;
}

// A curve of four points, in rising order of input.
struct tSoundCurve {
    /* 0x0 */ short In[4];
    /* 0x8 */ short Out[4];
};
// Descriptive name: The curves that turn a value into a volume.
extern tSoundCurve kSoundCurves[];

INCLUDE_RODATA("sound/bxaudio", D_0039E970);

INCLUDE_RODATA("sound/bxaudio", D_0039E988);

INCLUDE_RODATA("sound/bxaudio", D_0039E9A0);

INCLUDE_RODATA("sound/bxaudio", D_0039E9B8);

INCLUDE_RODATA("sound/bxaudio", D_0039E9D8);

INCLUDE_RODATA("sound/bxaudio", D_0039E9F0);

INCLUDE_RODATA("sound/bxaudio", D_0039EA08);

INCLUDE_RODATA("sound/bxaudio", D_0039EA20);

INCLUDE_ASM("sound/bxaudio", interpolateSoundCurve__Fii);

#ifdef SKIP_ASM
// The curve's output for an input, interpolated between its points and held at the ends.
// Descriptive name: a sound curve's output for an input, interpolated between its four points.
int interpolateSoundCurve(int curve, int input)
{
    tSoundCurve* points = &kSoundCurves[curve];
    for (int i = 1; i < 4; i++) {
        if (input >= points->In[i - 1] && input < points->In[i]) {
            int range = points->In[i] - points->In[i - 1];
            int height = points->Out[i] - points->Out[i - 1];
            return points->Out[i - 1] + (input - points->In[i - 1]) * height / range;
        }
    }
    if (input < points->In[0]) {
        return points->Out[0];
    }
    if (input > points->In[3]) {
        return points->Out[3];
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/bxaudio", GetVolumeControl__Fi);
#ifdef SKIP_ASM
// Descriptive name: Returns the volume control that a kind of stream uses.
int GetVolumeControl(int value)
{
    int control = 5;
    switch (value) {
    case 0:
        control = 3;
        break;
    case 1:
        control = 3;
        break;
    case 2:
        control = 1;
        break;
    case 3:
        control = 4;
        break;
    }
    return control;
}
#endif

INCLUDE_ASM("sound/bxaudio", SSXAUDIO_Init__Fi);
#ifdef SKIP_ASM
void SSXAUDIO_Init(int mode)
{
    if (gpBXAudio == 0) {
        gpBXAudio = new ("BXAudioSystem", 0x80000040) cBXAudio(14, 4, static_cast<eSOUNDDEF_MODE>(mode));
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", SSXAUDIO_DeInit__Fv);
#ifdef SKIP_ASM
void SSXAUDIO_DeInit()
{
    delete gpBXAudio;
    gpBXAudio = 0;
}
#endif

INCLUDE_ASM("sound/bxaudio", __8cBXAudioii14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
// Descriptive name: The path of the jukebox's .INF file.
extern const char* kpJukeboxConfigFilename; // the volume scale factors' .INF file

cBXAudio::cBXAudio(int MaxBanks, int numStreams, eSOUNDDEF_MODE audioMode)
    : cController(MaxBanks, numStreams, audioMode),
      Unknown3830(0),
      Unknown3840(1),
      Unknown3844(AUDIO_UNKNOWN3844_1),
      mWindPlaying(0),
      mDucking(0),
      mDuckCurValue(1.0f),
      Unknown38D8(0),
      mPlayHistory(80),
      Unknown6E34(0),
      Unknown6E3C(0),
      Unknown6E50(0),
      Unknown6E64(0),
      Unknown6E68(10),
      Unknown6E80(0),
      Unknown6E98(0),
      Unknown7420(0),
      Unknown7424(-1),
      Unknown742C(0),
      Unknown7430(0),
      Unknown7434(0),
      Unknown7438(0),
      Unknown743C(4),
      Unknown7440(1.0f),
      Unknown7444(0),
      Unknown7448(0),
      Unknown744C(0),
      Unknown7450(0),
      Unknown7454(0),
      Unknown7DBC(0),
      Unknown7DC0(0),
      Unknown7DC4(0),
      Unknown7DCC(0),
      Unknown7DD0(0),
      Unknown7DD4(0)
{
    for (int i = 0; i < 7; i++) {
        mDuckLevel[i] = 1.0f;
    }
    SetCurrVolume(0, 0.90909094f);
    Unknown3838 = audioMode;
    mPreset = 0;
    SetPreset(0);
    LoadJukeboxNames(kpJukeboxConfigFilename);
    SetCurrVolume(5, 1.0f);
    SetCurrVolume(6, 1.0f);
    for (int i = 0; i < 4; i++) {
        Unknown6E6C[i] = 0;
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", _$_8cBXAudio);
#ifdef SKIP_ASM
cBXAudio::~cBXAudio()
{
    freeBoardPrograms(this);
    FreeNarratorBreakpoints(this);
    PurgeScriptSpeech();
}
#endif

INCLUDE_ASM("sound/bxaudio", MusicBeatCallback__8cBXAudioP16cMonitorInstance);
#ifdef SKIP_ASM
// Plays the next beat of the current phrase from the song's loop bank.
int cBXAudio::MusicBeatCallback(cMonitorInstance* cue)
{
    int* beatIndex = &cue->mData2;
    int phraseStart = cue->mData1;
    int beatLength = cue->mData3;
    cMusicStream* song = static_cast<cMusicStream*>(cue->mPtr);
    int beats = song->Unknown114;
    int bank = song->mBank;
    int level = song->Unknown130;
    if (*beatIndex >= beats) {
        if (Unknown3708 == 0) {
            *beatIndex = 0;
        } else if (Unknown3710 || gWindFadesMusic) {
            *beatIndex = 0;
            Unknown3710 = 0;
        } else {
            func_0021C6C0();
        }
    }
    if (*beatIndex < beats) {
        int beat = *beatIndex;
        while (beat < 0) {
            beat += beats;
        }
        float scale = 1.0f; // retail multiplies by it, and a literal 1.0f would be folded away
        SFX_Begin(bank, phraseStart + beat);
        if (Unknown3708) {
            OPTS_Vol(Unknown6E84);
        }
        OPTS_VolControl(&Unknown389C);
        OPTS_ScaleVol(level / 100.0f * scale);
        applySongDelay();
        SFX_End();
        (*beatIndex)++;
        cue->mCountReset = beatLength;
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayPositional__8cBXAudioiPCciP6t4vectiPvf);
#ifdef SKIP_ASM
// Queues a file on a stream and plays it at a position; returns its handle, or what the queue gave if it failed.
int cBXAudio::PlayPositional(int stream, const char* name, int offset, t4vect* position, int priority, void* ptr,
                             float radius)
{
    int handle = STREAM_Queue(stream, priority, name, offset);
    if (handle < 0) {
        return handle;
    }
    OPTS_Open();
    if (radius <= 0.0f) {
        OPTS_Radius(30.0f, -1.0f);
    } else {
        OPTS_Radius(radius, -1.0f);
    }
    OPTS_Ptr(ptr);
    if (position) {
        OPTS_Position(position);
        OPTS_Viewport(GetClosestCamera(position));
    }
    cBankMonitorInstance* instance = BANKMONITOR_Create(handle, 127, MONITOR_STREAM);
    if (instance) {
        instance->SetStream(STREAM_GetInstance(stream), name, offset);
    }
    OPTS_Close();
    return handle;
}
#endif

INCLUDE_ASM("sound/bxaudio", Calc3DPos__8cBXAudioPC20cBankMonitorInstanceP11SNDPLAYOPTS);
#ifdef SKIP_ASM

// Gives the sound its direction as its view's camera hears it, and returns the square of its distance in metres.
float cBXAudio::Calc3DPos(const cBankMonitorInstance* instance, SNDPLAYOPTS* opts)
{
    cGame* game = cAppMan::TheAppMan->Unknown730;
    if (game == 0) {
        return 1.0f;
    }
    t3Vector pos = asVector3(game->getView(instance->mViewport)->View.Matrix *
                             t4Vector(asVector3(static_cast<const t4Vector&>(*instance->mPosition)), 1.0f));
    pos.Vector.Z += -100.0f;
    pos.Vector.Y += 25.0f;
    pos *= 0.01f;
    if (D_0032B390.Options.Unknown1668 == 0) {
        opts->azimuth = 0;
        opts->elevation = 0;
    } else {
        opts->azimuth = EA::Math::floatToInt(EA::Math::fATan2(pos.Vector.X, pos.Vector.Z) * (32768.0f / 3.1415927f));
        opts->elevation = static_cast<int>(
            EA::Math::fATan2(pos.Vector.Y, EA::Math::fSqrt(pos.Vector.X * pos.Vector.X + pos.Vector.Z * pos.Vector.Z)) *
            (32768.0f / 3.1415927f));
    }
    return pos.Vector.X * pos.Vector.X + pos.Vector.Y * pos.Vector.Y + pos.Vector.Z * pos.Vector.Z;
}
#endif

INCLUDE_ASM("sound/bxaudio", GetCrowdTrickLevel__8cBXAudioiPiT2);
#ifdef SKIP_ASM
int cBXAudio::GetCrowdTrickLevel(int viewport, int* pitch, int* volume)
{
    int result = 3;
    cBoarder* rider = GetFocusRider(viewport);
    float value = rider->Unknown5820.getCurTrickPower();
    if (rider->AirPredictor.Unknown08 <= 2.0f && 0.0f < value) {
        if (value < 0.25f) {
            result = 0;
        } else if (value < 0.5f) {
            result = 1;
        } else {
            result = 2;
        }
    }
    return result;
}
#endif

INCLUDE_ASM("sound/bxaudio", SFX_Play2D__8cBXAudioii);
#ifdef SKIP_ASM
int cBXAudio::SFX_Play2D(int Bank, int Patch)
{
    SFX_Begin(Bank, Patch);
    OPTS_VolControl(GetCurrAppliedVolumePtr(4));
    return SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", GetFocusRider__8cBXAudioi);
#ifdef SKIP_ASM
cBoarder* cBXAudio::GetFocusRider(int viewport)
{
    int replay = ReplayMode();
    if (replay || viewport == -1) {
        for (int i = 0; i < cAppMan::TheAppMan->Unknown730->Unknown1C->getNumRiders(); i++) {
            if (replay) {
                cGame* game = cAppMan::TheAppMan->Unknown730;
                if (game->Unknown40->isCameraTarget(game->getRider(i))) {
                    return cAppMan::TheAppMan->Unknown730->getRider(i);
                }
            } else if (cAppMan::TheAppMan->Unknown730->isFocusRider(i)) {
                return cAppMan::TheAppMan->Unknown730->getRider(i);
            }
        }
    } else {
        return reinterpret_cast<cBoarder*>(cAppMan::TheAppMan->Unknown730->getView(viewport)->Unknown14);
    }
    return cAppMan::TheAppMan->Unknown730->getRider(0);
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0020EE58__8cBXAudioif);
#ifdef SKIP_ASM
// The audio system's update: the ducking for a playing stream, the tunnel and wind sounds, then the state's own work.
void cBXAudio::func_0020EE58(int a, float b)
{
    Update(b);
    if (a == 0) {
        return;
    }
    if (Unknown743C != 4) {
        if (STREAM_Playing(Unknown743C)) {
            if (Unknown7444 == 0) {
                DuckVolume(GetVolumeControl(Unknown743C), Unknown7440, 1.0f);
                Unknown7444 = 1;
            }
        } else if (Unknown7444) {
            DuckVolume(GetVolumeControl(Unknown743C), 1.0f, 1.0f);
            Unknown7444 = 0;
        }
    }
    UpdateDuck();
    if (!cAppMan::TheAppMan->Unknown730) {
        return;
    }
    UpdateJumpFade();
    func_0021C6D0();
    StartTunnelAmbience();
    switch (Unknown6E34) {
    case 2:
        DuckToStream(0, gIntroDuckLevel);
        if (STREAM_Requests(2) < 4) {
            SetAudioUpdateState(3);
        }
        break;
    case 3:
    case 4:
        if (STREAM_Requests(2) < 2) {
            int track = (SndRand() & 0x7FFF) * 8 / 0x7FFF + 8;
            if (D_0032B390.Roster.Unknown31C == 7 || D_0032B390.Roster.Unknown31C == 3 ||
                D_0032B390.Roster.Unknown31C == 8 || D_0032B390.Roster.Unknown31C == 0xB) {
                track = Unknown6E44++;
                if (Unknown6E44 >= 16) {
                    Unknown6E44 = 8;
                }
            }
            STREAM_Queue(2, 0, track, 0);
        }
        break;
    case 5:
        break;
    case 6: {
        int numRiders = cAppMan::TheAppMan->Unknown730->Unknown1C->getNumRiders();
        if (numRiders >= 2) {
            int level = 99 - (GetFocusRider(-1)->Unknown110 - 1) * 99 / (numRiders - 1);
            level = SNDOPTS_MAX(SNDOPTS_MIN(level, 99), 0);
            SetControl(level);
        } else if (D_0032B390.Roster.Unknown31C != 10) {
            float speed = GetFocusRider(-1)->Unknown1C * 1.5f;
            float level = SNDOPTS_FMAX(SNDOPTS_MIN(speed, 1.0f), 0.0f);
            SetControl(EA::Math::floatToInt(level * 99.0f));
        }
        PlayHistoryUpdate();
        break;
    }
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", FrontEndLoad__8cBXAudioi);
#ifdef SKIP_ASM
// Sets the front end's sound up: its volume levels, the banks its section of the bank list names (the character's
// speech bank too) and the speech channel.
void cBXAudio::FrontEndLoad(int character)
{
    if (Unknown6E64) {
        PurgeScriptSpeech();
    }
    FileParser levels(kpAudioConfigFilename, 0x10);
    ReadVolumeScaling(&levels, "FELEVELSCALING", "FE");
    Unknown6E4C = -1;
    Unknown389C = *GetCurrAppliedVolumePtr(1);
    SetAudioUpdateState(1);

    FileParser banks(kpSoundBankConfigFilename, 0x10);
    char path[0x80];
    banks.rewind();
    if (banks.FindSection("GLOBAL")) {
        while (!banks.IsEOF()) {
            banks.GetName();
            banks.AssignString("BASEPATH", path);
        }
    }
    banks.rewind();
    if (banks.FindSection("FE")) {
        char base[0x80];
        char key[0x80];
        char name[0x60];
        char file[0x40];
        sprintf(key, "CHARSPCH%d", character);
        libc__strcpy_newlib_(base, path);
        while (!banks.IsEOF()) {
            char* id = banks.GetName();
            banks.AssignString("BASEPATH", base);
            if (!stricmp_(id, "MAIN")) {
                banks.AssignString("MAIN", name);
                sprintf(file, "%s%s", base, name);
                BANK_SyncLoad(0, file, 0);
            } else if (!stricmp_(id, key)) {
                banks.AssignString(key, name);
                sprintf(file, "%s%s", base, name);
                BANK_SyncLoad(7, file, 0);
            }
        }
    }
    SPEECH_Init();
    SPEECH_CreateChannel(0, 0, "FE", GetCurrAppliedVolumePtr(2), -1);
    func_00228B88(0, 0);
    ASYNCSYS_Init(0, 0);
}
#endif

INCLUDE_RODATA("sound/bxaudio", D_0039EA80);

INCLUDE_RODATA("sound/bxaudio", D_0039EA88);

INCLUDE_RODATA("sound/bxaudio", D_0039EA98);

INCLUDE_RODATA("sound/bxaudio", D_0039EAA8);

INCLUDE_RODATA("sound/bxaudio", D_0039EAB0);

INCLUDE_ASM("sound/bxaudio", StartMenuMusic__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::StartMenuMusic()
{
    Unknown7DCC = 0;
    Unknown7DD0 = 0;
    DuckToStream(4, 1.0f);
    ResumeAudio();
    if (Unknown3838 == 3) {
        MUSIC_Play("QUADMENU", 0xC, GetCurrAppliedVolumePtr(1));
    } else {
        MUSIC_Play("MENU", 0xC, GetCurrAppliedVolumePtr(1));
    }
    func_00225380(0);
    MUSIC_Pause();
    Unknown6E68 = 10;
    STREAM_Update();
}
#endif

INCLUDE_ASM("sound/bxaudio", fadeOutMusic__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::fadeOutMusic()
{
    MUSIC_FadeOut(1.0f);
}
#endif

INCLUDE_ASM("sound/bxaudio", isMusicDone__8cBXAudio);
#ifdef SKIP_ASM
int cBXAudio::isMusicDone()
{
    return STREAM_Requests(0) == 0;
}
#endif

INCLUDE_ASM("sound/bxaudio", StopMusicAndSpeech__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::StopMusicAndSpeech()
{
    MUSIC_Pause();
    ASYNCSYS_CancelAll();
    ClearAndPurge(0);
    Unknown7DCC = 0;
    Unknown7DD0 = 1;
}
#endif

INCLUDE_ASM("sound/bxaudio", FrontEndPurge__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::FrontEndPurge()
{
    int bank = 0;
    SPEECH_Deinit();
    MUSIC_Stop();
    SetAudioUpdateState(0);
    ASYNCSYS_CancelAll();
    ASYNCSYS_DeInit();
    MONITOR_DestroyAll();
    BANKMONITOR_DestroyAll();
    do {
        if (bank != 13) {
            BANK_UnLoad(bank);
        }
        bank++;
    } while (bank < 14);
    if (Unknown6E64 != 0) {
        PurgeScriptSpeech();
    }
    ResumeAudio();
}
#endif

INCLUDE_ASM("sound/bxaudio", BeginWind__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::BeginWind()
{
    if (!mWindPlaying) {
        SFX_Begin(0, 0x20);
        OPTS_VolControl(&mWindVolume);
        OPTS_CloseOnEnd(false);
        OPTS_Callback(reinterpret_cast<tSndPlayCallback>(&cBXAudio::HandleWind));
        SFX_End();
        mWindPlaying = 1;
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", EndWind__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::EndWind()
{
    BANKMONITOR_DestroyAll(reinterpret_cast<tSndPlayCallback>(&cBXAudio::HandleWind));
    mWindVolume = 0.0f;
    mWindPlaying = 0;
}
#endif

INCLUDE_RODATA("sound/bxaudio", D_0039EAD0);

INCLUDE_ASM("sound/bxaudio", Surface__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
// The surface sound type of the ground the rider is on (a raw surface code mapped to 0-9).
int cBXAudio::Surface(cBoarder* rider)
{
    int surface;
    if (rider->Unknown424 == 3) {
        surface = Unknown6E40;
    } else {
        surface = rider->SurfaceType;
    }
    switch (surface) {
    case 0:
    case 3:
    case 4:
        return 1;
    case -1:
    case 1:
    case 7:
    case 8:
    case 20:
        return 0;
    case 2:
        return 2;
    case 5:
    case 6:
        return 3;
    case 9:
    case 10:
    case 11:
        return 7;
    case 12:
        return 5;
    case 13:
        return 4;
    case 14:
        return 8;
    case 18:
    case 19:
        return 9;
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/bxaudio", SetAudioUpdateState__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::SetAudioUpdateState(int value)
{
    if (Unknown6E34 != value) {
        Unknown6E34 = value;
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", CameraInRange__8cBXAudioRC8t4Vectorf);
#ifdef SKIP_ASM
int cBXAudio::CameraInRange(const t4Vector& Pos, float Dist)
{
    float rangeSq = Dist * 100.0f;
    rangeSq *= rangeSq;
    for (int view = 0; view < GetNumViews(); view++) {
        t4vect* camera = GetCameraPos(view);
        t3Vector offset(camera->Vector.X - Pos.Vector.X, camera->Vector.Y - Pos.Vector.Y,
                        camera->Vector.Z - Pos.Vector.Z);
        if (offset.Vector.X * offset.Vector.X + offset.Vector.Y * offset.Vector.Y + offset.Vector.Z * offset.Vector.Z <
            rangeSq) {
            return view;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("sound/bxaudio", InCameraView__8cBXAudioRC8t4Vectorf);
#ifdef SKIP_ASM
int cBXAudio::InCameraView(const t4Vector& Pos, float Dist)
{
    float rangeSq = Dist * 100.0f;
    rangeSq *= rangeSq;
    for (int view = 0; view < GetNumViews(); view++) {
        t4vect* camera = GetCameraPos(view);
        t3Vector offset(camera->Vector.X - Pos.Vector.X, camera->Vector.Y - Pos.Vector.Y,
                        camera->Vector.Z - Pos.Vector.Z);
        if (offset.Vector.X * offset.Vector.X + offset.Vector.Y * offset.Vector.Y + offset.Vector.Z * offset.Vector.Z <
                rangeSq &&
            offset.Vector.Z > 0.0f) {
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/bxaudio", GetClosestCamera__8cBXAudioP6t4vect);
#ifdef SKIP_ASM
int cBXAudio::GetClosestCamera(t4vect* Pos)
{
    const t4Vector& pos = *static_cast<t4Vector*>(Pos);
    t3Vector toFirst = asVector3(*static_cast<t4Vector*>(GetCameraPos(0)) - pos);
    t3Vector toSecond = asVector3(*static_cast<t4Vector*>(GetCameraPos(1)) - pos);
    float firstSq = toFirst.Vector.X * toFirst.Vector.X + toFirst.Vector.Y * toFirst.Vector.Y +
                    toFirst.Vector.Z * toFirst.Vector.Z;
    float secondSq = toSecond.Vector.X * toSecond.Vector.X + toSecond.Vector.Y * toSecond.Vector.Y +
                     toSecond.Vector.Z * toSecond.Vector.Z;
    if (firstSq < secondSq) {
        return 0;
    }
    return 1;
}
#endif

INCLUDE_ASM("sound/bxaudio", GetClosestCamera__8cBXAudioPC8cBoarder);
#ifdef SKIP_ASM
int cBXAudio::GetClosestCamera(const cBoarder* rider)
{
    if (cAppMan::TheAppMan->Unknown730 == 0) {
        return 0;
    }
    if (rider->Unknown41C == 1) {
        return rider->Unknown38;
    }
    if (GetNumViews() == 1) {
        return 0;
    }
    return GetClosestCamera(const_cast<t4vect*>(static_cast<const t4vect*>(&rider->Position)));
}
#endif

INCLUDE_ASM("sound/bxaudio", BeginChatter__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::BeginChatter(cBoarder* rider)
{
    if (rider->Unknown41C == 1) {
        SFX_Begin(1, 0);
        OPTS_Vol(0);
        OPTS_VolControl(GetCurrAppliedVolumePtr(4));
        OPTS_Position(&rider->Position);
        OPTS_Callback(reinterpret_cast<tSndPlayCallback>(&cBXAudio::HandleChatter));
        OPTS_Ptr(rider);
        OPTS_Viewport(GetClosestCamera(rider));
        OPTS_Radius(40.0f, -1.0f);
        OPTS_CloseOnEnd(false);
        SFX_End();
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", BeginGlide__8cBXAudioP8cBoarderi);
#ifdef SKIP_ASM
void cBXAudio::BeginGlide(cBoarder* rider, int surface)
{
    if (rider->Unknown41C == 1) {
        SFX_Begin(1, surface * 8 + 4);
        OPTS_Vol(0);
        OPTS_VolControl(GetCurrAppliedVolumePtr(4));
        OPTS_Position(&rider->Position);
        OPTS_Callback(reinterpret_cast<tSndPlayCallback>(&cBXAudio::HandleGlide));
        OPTS_Ptr(rider);
        OPTS_Viewport(GetClosestCamera(rider));
        OPTS_CloseOnEnd(false);
        OPTS_Radius(40.0f, -1.0f);
        SFX_End();
    } else {
        SFX_Begin(1, surface * 8 + 6);
        OPTS_Vol(0);
        OPTS_VolControl(GetCurrAppliedVolumePtr(4));
        OPTS_Position(&rider->Position);
        OPTS_Callback(reinterpret_cast<tSndPlayCallback>(&cBXAudio::HandleAIGlide));
        OPTS_CloseOnEnd(false);
        OPTS_Ptr(rider);
        OPTS_Radius(50.0f, -1.0f);
        SFX_End();
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", BeginCarve__8cBXAudioP8cBoarderi);
#ifdef SKIP_ASM
void cBXAudio::BeginCarve(cBoarder* rider, int surface)
{
    if (rider->Unknown41C == 1) {
        SFX_Begin(1, surface * 8 + 3);
        OPTS_Vol(0);
        OPTS_VolControl(GetCurrAppliedVolumePtr(4));
        OPTS_Position(&rider->Position);
        OPTS_Callback(reinterpret_cast<tSndPlayCallback>(&cBXAudio::HandleCarve));
        OPTS_CloseOnEnd(false);
        OPTS_Ptr(rider);
        OPTS_Viewport(GetClosestCamera(rider));
        OPTS_Radius(40.0f, -1.0f);
        SFX_End();
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", BeginAllRiderSound__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::BeginAllRiderSound()
{
    StopAllRiderSounds();
    for (int i = 0; i < cAppMan::TheAppMan->Unknown730->Unknown1C->getNumRiders(); i++) {
        BeginRiderSound(cAppMan::TheAppMan->Unknown730->getRider(i));
    }
    mWindVolume = 0.0f;
}
#endif

INCLUDE_ASM("sound/bxaudio", BeginRiderSound__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::BeginRiderSound(cBoarder* rider)
{
    int state = rider->Unknown424;
    int surface = Surface(rider);
    rider->Unknown788 = state;
    rider->Unknown78C = state;
    rider->Unknown790 = surface;
    rider->Unknown794 = surface;
    BeginChatter(rider);
    BeginGlide(rider, surface);
    BeginCarve(rider, surface);
}
#endif

INCLUDE_ASM("sound/bxaudio", StopAllRiderSounds__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::StopAllRiderSounds()
{
    EndWind();
    BANKMONITOR_DestroyAll(reinterpret_cast<tSndPlayCallback>(&cBXAudio::HandleChatter));
    BANKMONITOR_DestroyAll(reinterpret_cast<tSndPlayCallback>(&cBXAudio::HandleGlide));
    BANKMONITOR_DestroyAll(reinterpret_cast<tSndPlayCallback>(&cBXAudio::HandleAIGlide));
    BANKMONITOR_DestroyAll(reinterpret_cast<tSndPlayCallback>(&cBXAudio::HandleCarve));
    MONITOR_DestroyAll(reinterpret_cast<tMonitorCallback>(&cBXAudio::TurboUseCheck));
    BANKMONITOR_DestroyAll(reinterpret_cast<tSndPlayCallback>(&cBXAudio::HandleWipeoutSlide));
    Unknown6E8C = 0;
    Unknown6E88 = 0;
    Unknown6E90 = 0;
    Unknown6E80 = 0;
}
#endif

INCLUDE_RODATA("sound/bxaudio", D_0039EB38);

INCLUDE_RODATA("sound/bxaudio", D_0039EB40);

INCLUDE_RODATA("sound/bxaudio", D_0039EB48);

INCLUDE_RODATA("sound/bxaudio", D_0039EB50);

INCLUDE_RODATA("sound/bxaudio", D_0039EB58);

INCLUDE_RODATA("sound/bxaudio", D_0039EB60);

INCLUDE_ASM("sound/bxaudio", LoadBoardPrograms__8cBXAudio);
#ifdef SKIP_ASM
// Descriptive name: The path of the board sound programs' .inf file.
extern const char* kpBoardSoundFilename; // the board sound programs' .INF file

// Loads the programs of the glide, AI glide and carve sounds for each of the ten surfaces.
void cBXAudio::LoadBoardPrograms()
{
    FileParser file(kpBoardSoundFilename, 0x10);
    freeBoardPrograms(this);
    CompileBoardProgram(&Unknown745C[0], &file, "PACK", "GLIDE");
    CompileBoardProgram(&Unknown745C[1], &file, "POWDER", "GLIDE");
    CompileBoardProgram(&Unknown745C[2], &file, "LOOSE", "GLIDE");
    CompileBoardProgram(&Unknown745C[3], &file, "ICE", "GLIDE");
    CompileBoardProgram(&Unknown745C[4], &file, "METAL", "GLIDE");
    CompileBoardProgram(&Unknown745C[5], &file, "WOOD", "GLIDE");
    CompileBoardProgram(&Unknown745C[6], &file, "RAIL", "GLIDE");
    CompileBoardProgram(&Unknown745C[7], &file, "ROCK", "GLIDE");
    CompileBoardProgram(&Unknown745C[8], &file, "GLASS", "GLIDE");
    CompileBoardProgram(&Unknown745C[9], &file, "CHUTE", "GLIDE");
    CompileBoardProgram(&Unknown777C[0], &file, "PACK", "AIGLIDE");
    CompileBoardProgram(&Unknown777C[1], &file, "POWDER", "AIGLIDE");
    CompileBoardProgram(&Unknown777C[2], &file, "LOOSE", "AIGLIDE");
    CompileBoardProgram(&Unknown777C[3], &file, "ICE", "AIGLIDE");
    CompileBoardProgram(&Unknown777C[4], &file, "METAL", "AIGLIDE");
    CompileBoardProgram(&Unknown777C[5], &file, "WOOD", "AIGLIDE");
    CompileBoardProgram(&Unknown777C[6], &file, "RAIL", "AIGLIDE");
    CompileBoardProgram(&Unknown777C[7], &file, "ROCK", "AIGLIDE");
    CompileBoardProgram(&Unknown777C[8], &file, "GLASS", "AIGLIDE");
    CompileBoardProgram(&Unknown777C[9], &file, "CHUTE", "AIGLIDE");
    CompileBoardProgram(&Unknown7A9C[0], &file, "PACK", "CARVE");
    CompileBoardProgram(&Unknown7A9C[1], &file, "POWDER", "CARVE");
    CompileBoardProgram(&Unknown7A9C[2], &file, "LOOSE", "CARVE");
    CompileBoardProgram(&Unknown7A9C[3], &file, "ICE", "CARVE");
    CompileBoardProgram(&Unknown7A9C[4], &file, "METAL", "CARVE");
    CompileBoardProgram(&Unknown7A9C[5], &file, "WOOD", "CARVE");
    CompileBoardProgram(&Unknown7A9C[6], &file, "RAIL", "CARVE");
    CompileBoardProgram(&Unknown7A9C[7], &file, "ROCK", "CARVE");
    CompileBoardProgram(&Unknown7A9C[8], &file, "GLASS", "CARVE");
    CompileBoardProgram(&Unknown7A9C[9], &file, "CHUTE", "CARVE");
}
#endif

INCLUDE_ASM("sound/bxaudio", InGameLoad__8cBXAudio);
#ifdef SKIP_ASM
// 98.7%, see doc/problematic_functions.md
// Descriptive name: SSX 3 (descriptive): kpCrowdConfigFilename at 0x004A3558.
extern const char* kpCrowdConfigFilename; // paths of sound .INF files
// Descriptive name: The path of the crowd chants' .INF file.
extern const char* kpChantConfigFilename;

// Descriptive name.
static inline char toUpper(char c)
{
    if (c >= 'a' && c <= 'z') {
        return c - 0x20;
    }
    return c;
}

// Sets a course's sound up: its volume levels, the riders' speech and the announcer, the music, the banks its section
// of the bank list names and the crowd.
void cBXAudio::InGameLoad()
{
    if (Unknown6E64) {
        PurgeScriptSpeech();
    }
    char track[0x40];
    libc__strcpy_newlib_(track, getModelEntryName(&cAppMan::TheAppMan->Unknown64, cAppMan::TheAppMan->Unknown730->Unknown10));
    int i;
    for (i = 0; track[i]; i++) {
        track[i] = toUpper(track[i]);
    }
    FileParser levels(kpAudioConfigFilename, 0x10);
    ReadVolumeScaling(&levels, "IGLEVELSCALING", track);
    i = 5; // retail sets it before these calls
    Unknown6E48 = -1;
    ClearBankUse();
    while (i >= 0) {
        Unknown6E0C[i] = -1;
        i--;
    }
    SPEECH_Init();
    SPEECH_CreateChannel(1, 3, "CHARSPCH", GetCurrAppliedVolumePtr(3), -1);
    SPEECH_LoadConfig(1, "ANIM");
    ASYNCSYS_Init(0, 0);
    SPEECH_CreateChannel(0, 0, "NARR", GetCurrAppliedVolumePtr(2), 2);
    switch (D_0032B390.Roster.Unknown31C) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 8:
    case 9:
    case 10:
    case 11:
        SPEECH_LoadConfig(0, "MC");
        break;
    case 7:
        break;
    }
    LoadBoardPrograms();
    SetSectionSongs(track);
    cAppMan::TheAppMan->Unknown730->DebugMenu->SoundMenu.setupSongs();

    char path[0x80];
    Unknown38DC = 0;
    FileParser banks(kpSoundBankConfigFilename, 0x10);
    banks.rewind();
    if (banks.FindSection("GLOBAL")) {
        while (!banks.IsEOF()) {
            banks.GetName();
            banks.AssignString("BASEPATH", path);
        }
    }
    banks.rewind();
    char* section;
    while ((section = banks.FindNextSection()) != 0) {
        if (func_002FD7F0(section, track)) {
            char base[0x80];
            char name[0x60];
            char file[0x40];
            libc__strcpy_newlib_(base, path);
            while (!banks.IsEOF()) {
                char* id = banks.GetName();
                banks.AssignString("BASEPATH", base);
                if (!stricmp_(id, "MAIN")) {
                    banks.AssignString("MAIN", name);
                    sprintf(file, "%s%s", base, name);
                    BANK_SyncLoad(0, file, 0);
                } else if (!stricmp_(id, "BOARD")) {
                    banks.AssignString("BOARD", name);
                    sprintf(file, "%s%s", base, name);
                    BANK_SyncLoad(1, file, 0);
                } else if (!stricmp_(id, "BANK")) {
                    banks.AssignString("BANK", name);
                    sprintf(file, "%s%s", base, name);
                    BANK_SyncLoad(2, file, 0);
                } else if (!stricmp_(id, "CROWD")) {
                    banks.AssignString("CROWD", name);
                    sprintf(file, "%s%s", base, name);
                    BANK_SyncLoad(3, file, 0);
                } else if (!stricmp_(id, "AUX")) {
                    banks.AssignString("AUX", name);
                    sprintf(file, "%s%s", base, name);
                    BANK_SyncLoad(4, file, 0);
                } else if (!stricmp_(id, "TRICKY")) {
                    banks.AssignString("TRICKY", name);
                    sprintf(file, "%s%s", base, name);
                    BANK_SyncLoad(5, file, 0);
                } else if (!stricmp_(id, "SWAP")) {
                    banks.AssignString("SWAP", name);
                    sprintf(file, "%s%s", base, name);
                    libc__strcpy_newlib_(Unknown38E0[Unknown38DC++], file);
                }
            }
        }
    }
    BANK_AllocMem(6, 0x19000, 0, 0);
    BANK_AllocMem(8, 0x89800, 0, 0);
    BANK_ShareBank(9, 8);
    BANK_ShareBank(10, 8);
    BANK_ShareBank(11, 8);
    CROWD_Init(kpCrowdConfigFilename, track, GetNumViews(), 3);
    LoadAmbienceNames(kpChantConfigFilename);
    LoadNarratorBreakpoints(track);
}
#endif

INCLUDE_ASM("sound/bxaudio", InGameInit__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::InGameInit()
{
    Unknown7DD0 = 1;
    DuckToStream(4, 1.0f);
    ResumeAudio();
    if (cAppMan::TheAppMan->Unknown730->Unknown40 && cAppMan::TheAppMan->Unknown730->Unknown40->Loaded) {
        SetAudioUpdateState(6);
    } else if (D_0032B390.Roster.Unknown320 == 6) {
        int count = (SndRand() & 0x7FFF) * 21 / 0x7FFF;
        for (int i = 0; i < count; i++) {
            MUSIC_NextSong();
        }
        PlayReplayMusic();
        SetControl(BXrand() % 100);
        SetAudioUpdateState(6);
    } else {
        int count = (SndRand() & 0x7FFF) * 21 / 0x7FFF;
        for (int i = 0; i < count; i++) {
            MUSIC_NextSong();
        }
        PlayReplayMusic();
        MUSIC_Pause();
        StartAmbience(0);
        SetAudioUpdateState(2);
    }
    Unknown6E68 = 10;
    for (int i = 0; i < cAppMan::TheAppMan->Unknown730->Unknown1C->getNumRiders(); i++) {
        cBoarder* rider = cAppMan::TheAppMan->Unknown730->getRider(i);
        if (rider->Unknown41C == 1) {
            int value = rider->Unknown464->Unknown74;
            if (value < Unknown6E68) {
                Unknown6E68 = 10 - value;
            }
        }
    }
    Unknown7DCC = 0;
    Unknown6E68--;
    for (int i = 0; i < 4; i++) {
        Unknown6E6C[i] = 0;
    }
    Unknown7DDC = 0;
    STREAM_Update();
}
#endif

INCLUDE_ASM("sound/bxaudio", InGameDeInit__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::InGameDeInit()
{
    SetAudioUpdateState(0);
    StopAmbience();
    MUSIC_Stop();
    StopAllRiderSounds();
    MONITOR_DestroyAll();
    BANKMONITOR_DestroyAll();
    STREAM_Destroy(2);
    ASYNCSYS_CancelAll();
    if (mBusy != 0) {
        TIMER_waitticks(2);
        ASYNCSYS_CancelAll();
    }
    if (Unknown6E48 >= 0) {
        while (BANKMONITOR_GetHandle(Unknown6E48, MONITOR_BANK) != 0) {
            SYNCTASK_run(0);
            func_0020EE58(1, 1.0f / 60.0f);
        }
    }
    int bank = 0;
    do {
        if (bank != 13) {
            BANK_UnLoad(bank);
        }
        bank++;
    } while (bank < 14);
    BANK_DeallocMem(6);
    bank = 1;
    do {
        BANK_UnshareBank(bank + 8);
        bank++;
    } while (bank < 4);
    BANK_DeallocMem(8);
    BANK_UnLoad(0);
    ASYNCSYS_DeInit();
    SPEECH_Deinit();
    ResumeAudio();
    StopAllRiderSounds();
    freeBoardPrograms(this);
    FreeNarratorBreakpoints(this);
    Unknown7DCC = 0;
    Unknown7DD0 = 0;
}
#endif

INCLUDE_ASM("sound/bxaudio", InGamePurge__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::InGamePurge()
{
    CROWD_Free();
    if (Unknown6E64) {
        PurgeScriptSpeech();
    }
    ResumeAudio();
}
#endif

INCLUDE_ASM("sound/bxaudio", RestartEvent__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::RestartEvent()
{
    DuckToStream(4, 1.0f);
    SetAudioUpdateState(5);
    StopAllRiderSounds();
    MONITOR_DestroyAll(static_cast<tMonitorCallback>(&cBankSys::Play2DCallback));
    BANKMONITOR_DestroyAll();
    StopAmbience();
    gpBXAudio->STREAM_Purge(2);
    gpBXAudio->ClearAndPurge(0);
    gpBXAudio->ClearAndPurge(1);
    gpBXAudio->STREAM_SetBaseVolume(2, 0x7F);
    gpBXAudio->STREAM_SetBaseVolume(0, 0x7F);
    gpBXAudio->STREAM_SetBaseVolume(3, 0x7F);
    EndMusicEvent();
    StopTunnelAmbience();
    gWorldTriggerManager->ResetStates();
    ResumeAudio();
    if (D_0032B390.Roster.Unknown320 != 6) {
        MUSIC_Stop();
        int count = (SndRand() & 0x7FFF) * 21 / 0x7FFF;
        for (int i = 0; i < count; i++) {
            MUSIC_NextSong();
        }
        PlayReplayMusic();
        MUSIC_Pause();
    }
    switch (D_0032B390.Roster.Unknown320) {
    case 4:
    case 5:
        SetAudioUpdateState(2);
        StartAmbience(1);
        break;
    }
    if (Unknown6E3C > 0) {
        BANKMONITOR_StopHandle(Unknown6E38, 0.0f, MONITOR_BANK);
    }
    Unknown6E3C = 0;
    PlayHistoryTimeout(1);
    PlayHistoryAdd(1, 0, mCounter + 3000, 0);
    Unknown7DCC &= ~0x11;
    for (int i = 0; i < 4; i++) {
        Unknown6E6C[i] = 0;
    }
}
#endif

INCLUDE_RODATA("sound/bxaudio", D_0039EC78);

INCLUDE_RODATA("sound/bxaudio", D_0039EC80);

INCLUDE_RODATA("sound/bxaudio", D_0039EC88);

INCLUDE_RODATA("sound/bxaudio", D_0039EC90);

INCLUDE_RODATA("sound/bxaudio", D_0039EC98);

INCLUDE_RODATA("sound/bxaudio", D_0039ECA0);

INCLUDE_RODATA("sound/bxaudio", jtbl_0039ECC0);

INCLUDE_RODATA("sound/bxaudio", D_0039ECF0);

INCLUDE_ASM("sound/bxaudio", SetCurrVolume__8cBXAudioif);
#ifdef SKIP_ASM
// Sets a control's volume (0 to 1) and reapplies it.
void cBXAudio::SetCurrVolume(int control, float volume)
{
    volume = SNDOPTS_MIN(volume, 1.0f) < 0.0f ? 0.0f : SNDOPTS_MIN(volume, 1.0f);
    tSoundVolume& pCurrVolume = mSoundVolume[control];
    switch (control) {
    case 0:
        pCurrVolume.setVolume = volume;
        pCurrVolume.curVolume = volume;
        SNDmastervol(static_cast<char>(pCurrVolume.appliedVolume * 127.0f));
        break;
    case 1:
        pCurrVolume.setVolume = volume;
        pCurrVolume.curVolume = volume * gMusicScaling;
        updateVolume();
        break;
    case 2:
        pCurrVolume.setVolume = volume;
        pCurrVolume.curVolume = volume * gPASpchScaling;
        break;
    case 3:
        pCurrVolume.setVolume = volume;
        pCurrVolume.curVolume = volume * gCharSpchScaling;
        break;
    case 4:
        pCurrVolume.setVolume = volume;
        pCurrVolume.curVolume = volume * gSFXScaling;
        break;
    case 5:
        pCurrVolume.setVolume = volume;
        pCurrVolume.curVolume = volume * gJukeboxScaling;
        break;
    case 6:
        pCurrVolume.setVolume = volume;
        pCurrVolume.curVolume = volume * gUberScaling;
        break;
    }
    pCurrVolume.appliedVolume = pCurrVolume.curVolume * mDuckLevel[control];
}
#endif

INCLUDE_ASM("sound/bxaudio", GetCurrSetVolume__8cBXAudioi);
#ifdef SKIP_ASM
float cBXAudio::GetCurrSetVolume(int control)
{
    return mSoundVolume[control].setVolume;
}
#endif

INCLUDE_ASM("sound/bxaudio", GetCurrAppliedVolumePtr__8cBXAudioi);
#ifdef SKIP_ASM
float* cBXAudio::GetCurrAppliedVolumePtr(int control)
{
    return &mSoundVolume[control].appliedVolume;
}
#endif

INCLUDE_ASM("sound/bxaudio", GetCurrSetVolumePtr__8cBXAudioi);
#ifdef SKIP_ASM
float* cBXAudio::GetCurrSetVolumePtr(int control)
{
    return &mSoundVolume[control].setVolume;
}
#endif

INCLUDE_ASM("sound/bxaudio", IncCurrVolume__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::IncCurrVolume(int control)
{
    SetCurrVolume(control, mSoundVolume[control].setVolume + 1.0f / 11.0f);
}
#endif

INCLUDE_ASM("sound/bxaudio", DecCurrVolume__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::DecCurrVolume(int control)
{
    SetCurrVolume(control, mSoundVolume[control].setVolume - 1.0f / 11.0f);
}
#endif

INCLUDE_ASM("sound/bxaudio", DuckVolume__8cBXAudioUiff);
#ifdef SKIP_ASM
void cBXAudio::DuckVolume(unsigned int duck, float finalLevel, float time)
{
    if (time != 0.0f) {
        mCurDuck = duck;
        mDuckFinalValue = finalLevel;
        mDuckStep = (finalLevel - mDuckCurValue) / time / 60.0f;
        if (mDuckStep != 0.0f) {
            mDucking = 1;
        }
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", UpdateDuck__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::UpdateDuck()
{
    if (mDucking) {
        mDuckCurValue += mDuckStep;
        if (mDuckStep < 0.0f) {
            if (mDuckCurValue < mDuckFinalValue) {
                mDuckCurValue = mDuckFinalValue;
                mDucking = 0;
            }
        } else {
            if (mDuckFinalValue < mDuckCurValue) {
                mDuckCurValue = mDuckFinalValue;
                mDucking = 0;
            }
        }
        if (mCurDuck == 0) {
            applyDuck(this, 1, mDuckCurValue);
            applyDuck(this, 2, mDuckCurValue);
            applyDuck(this, 3, mDuckCurValue);
            applyDuck(this, 5, mDuckCurValue);
        } else if (mCurDuck == 1) {
            applyDuck(this, 2, mDuckCurValue);
            applyDuck(this, 3, mDuckCurValue);
            applyDuck(this, 4, mDuckCurValue);
            applyDuck(this, 5, mDuckCurValue);
        } else if (mCurDuck == 2) {
            applyDuck(this, 1, mDuckCurValue);
            applyDuck(this, 4, mDuckCurValue);
            applyDuck(this, 5, mDuckCurValue);
            applyDuck(this, 6, mDuckCurValue);
        } else if (mCurDuck == 3) {
            applyDuck(this, 1, mDuckCurValue);
            applyDuck(this, 3, mDuckCurValue);
            applyDuck(this, 4, mDuckCurValue);
            applyDuck(this, 5, mDuckCurValue);
            applyDuck(this, 6, mDuckCurValue);
        } else if (mCurDuck == 4) {
            applyDuck(this, 1, mDuckCurValue);
            applyDuck(this, 2, mDuckCurValue);
            applyDuck(this, 4, mDuckCurValue);
            applyDuck(this, 5, mDuckCurValue);
            applyDuck(this, 6, mDuckCurValue);
        }
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", SetSpeechAmount__8cBXAudiof);
#ifdef SKIP_ASM
void cBXAudio::SetSpeechAmount(float value)
{
    Unknown383C = SNDOPTS_MIN(value, 1.0f) < 0.0f ? 0.0f : SNDOPTS_MIN(value, 1.0f);
}
#endif

INCLUDE_ASM("sound/bxaudio", func_00212270__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::func_00212270(int value)
{
    func_00212278(value);
}
#endif

INCLUDE_ASM("sound/bxaudio", func_00212278__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::func_00212278(int value)
{
    Unknown3844 = static_cast<eAudioUnknown3844>(value);
}
#endif

INCLUDE_ASM("sound/bxaudio", SetMode__8cBXAudio14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
eSOUNDMANAGER_SETMODE cBXAudio::SetMode(eSOUNDDEF_MODE mode)
{
    eSOUNDMANAGER_SETMODE result = cSoundSys::SetMode(mode);
    if (result == keSOUNDMANAGER_SETMODE_SUCCESS) {
        Unknown3838 = mode;
    }
    return result;
}
#endif

INCLUDE_ASM("sound/bxaudio", IncSpeechAmount__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::IncSpeechAmount()
{
    SetSpeechAmount(Unknown383C + 1.0f / 11.0f);
}
#endif

INCLUDE_ASM("sound/bxaudio", DecSpeechAmount__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::DecSpeechAmount()
{
    SetSpeechAmount(Unknown383C - 1.0f / 11.0f);
}
#endif

void func_002122F8()
{
}

INCLUDE_ASM("sound/bxaudio", func_00212300__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_00212300()
{
    if (Unknown3714 >= 4) {
        SFX_Play2D(0, 0x32);
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", func_00212348__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_00212348()
{
    SFX_Play2D(0, 0x30);
}
#endif

INCLUDE_ASM("sound/bxaudio", func_00212378__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_00212378()
{
    BANKMONITOR_StopHandle(Unknown6E4C, 0.0f, MONITOR_BANK);
}
#endif

INCLUDE_ASM("sound/bxaudio", func_00212388__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_00212388()
{
    SFX_Play2D(0, 0x31);
}
#endif

void func_002123B8()
{
}

void func_002123C0()
{
}

INCLUDE_ASM("sound/bxaudio", func_002123C8__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_002123C8()
{
    SFX_Play2D(0, 0x12);
}
#endif

INCLUDE_ASM("sound/bxaudio", func_002123F8__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_002123F8()
{
    SFX_Play2D(0, 0x32);
}
#endif

INCLUDE_ASM("sound/bxaudio", func_00212428__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_00212428()
{
    SNDSYS_entercritical();
    int over = SNDover(Unknown7430) != 0;
    SNDSYS_leavecritical();
    if (!over) {
        BANKMONITOR_StopHandle(Unknown7430, 0.0f, MONITOR_BANK);
    }
    SFX_Begin(0, 0x10);
    OPTS_VolControl(GetCurrAppliedVolumePtr(4));
    Unknown7430 = SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", func_00212680__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_00212680()
{
    SNDSYS_entercritical();
    int over = SNDover(Unknown7434) != 0;
    SNDSYS_leavecritical();
    if (!over) {
        BANKMONITOR_StopHandle(Unknown7434, 0.0f, MONITOR_BANK);
    }
    SFX_Begin(0, 0x11);
    OPTS_VolControl(GetCurrAppliedVolumePtr(4));
    Unknown7434 = SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", func_002128D8__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_002128D8()
{
    if (Unknown3714) {
        SNDSYS_entercritical();
        int over = SNDover(Unknown7438) != 0;
        SNDSYS_leavecritical();
        if (!over) {
            BANKMONITOR_StopHandle(Unknown7438, 0.0f, MONITOR_BANK);
        }
        SFX_Play2D(0, 0x20);
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", func_00212960__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_00212960()
{
    if (Unknown3714 || Unknown7454) {
        SNDSYS_entercritical();
        int over = SNDover(Unknown7438) != 0;
        SNDSYS_leavecritical();
        if (!over) {
            BANKMONITOR_StopHandle(Unknown7438, 0.0f, MONITOR_BANK);
        }
        Unknown7438 = SFX_Play2D(0, 0x21);
        Unknown7454 = 0;
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", func_002129F8__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::func_002129F8(int value)
{
    switch (value) {
    case -1:
    case 0:
        func_002129F8(4);
        func_002129F8(1);
        break;
    case 2:
        SFX_Begin(0, 0x40);
        OPTS_VolControl(GetCurrAppliedVolumePtr(2));
        SFX_End();
        break;
    case 3:
        SFX_Begin(0, 0x40);
        OPTS_VolControl(GetCurrAppliedVolumePtr(3));
        SFX_End();
        break;
    case 4:
        func_00212680();
        break;
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayVolumeTick__8cBXAudioi);
#ifdef SKIP_ASM
// Plays the menu's tick, at the volume setting being changed.
void cBXAudio::PlayVolumeTick(int which)
{
    switch (which) {
    case -1:
    case 0:
        SFX_Begin(0, 0x70);
        SFX_End();
        break;
    case 2:
        SFX_Begin(0, 0x70);
        OPTS_VolControl(GetCurrSetVolumePtr(2));
        SFX_End();
        break;
    case 3:
        SFX_Begin(0, 0x70);
        OPTS_VolControl(GetCurrSetVolumePtr(3));
        SFX_End();
        break;
    case 4:
        SFX_Begin(0, 0x70);
        OPTS_VolControl(GetCurrSetVolumePtr(4));
        SFX_End();
        break;
    case 1:
        SFX_Begin(0, 0x70);
        OPTS_VolControl(GetCurrSetVolumePtr(1));
        SFX_End();
        break;
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayMenuSelect__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayMenuSelect()
{
    SFX_Begin(0, 0x70);
    OPTS_VolControl(GetCurrAppliedVolumePtr(4));
    OPTS_Bend(0x5C);
    Unknown6E48 = SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", func_00213B38__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_00213B38()
{
    SFX_Begin(0, 0x7C);
    OPTS_VolControl(GetCurrAppliedVolumePtr(4));
    Unknown6E48 = SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayMenuMove__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayMenuMove()
{
    SFX_Begin(0, 0x70);
    OPTS_VolControl(GetCurrAppliedVolumePtr(4));
    Unknown6E48 = SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayMenuBack__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayMenuBack()
{
    SFX_Begin(0, 0x70);
    OPTS_VolControl(GetCurrAppliedVolumePtr(4));
    OPTS_Bend(0x18);
    Unknown6E48 = SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", func_002141D0__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_002141D0()
{
    SNDSYS_entercritical();
    int over = SNDover(Unknown6E48) != 0;
    SNDSYS_leavecritical();
    if (!over) {
        BANKMONITOR_StopHandle(Unknown6E48, 0.0f, MONITOR_BANK);
    }
    SFX_Begin(0, 0x71);
    OPTS_VolControl(GetCurrAppliedVolumePtr(4));
    Unknown6E48 = SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", func_00214428__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_00214428()
{
    SFX_Begin(0, 0x7D);
    OPTS_VolControl(GetCurrAppliedVolumePtr(4));
    Unknown6E48 = SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", func_00214650__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_00214650()
{
    SFX_Begin(0, 0x7F);
    OPTS_VolControl(GetCurrAppliedVolumePtr(4));
    Unknown6E48 = SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", LoadLoadingScreenBank__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::LoadLoadingScreenBank()
{
    BANK_AllocMem(13, 0x28000, 0, 16);
    BANK_AsyncLoad(13, "|data\\audio\\loadingscreen.bnk", 16);
}
#endif

INCLUDE_ASM("sound/bxaudio", IsLoadingScreenBankLoaded__8cBXAudio);
#ifdef SKIP_ASM
int cBXAudio::IsLoadingScreenBankLoaded()
{
    if (cBankManager::mBank[13].mBankStatus == LOADING) {
        return 0;
    }
    if (cBankManager::mBank[13].mBankStatus == EMPTY) {
        BANK_DeallocMem(13);
    }
    return 1;
}
#endif

INCLUDE_ASM("sound/bxaudio", StartLoadingSound__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::StartLoadingSound(int flag)
{
    if (flag) {
        SFX_Begin(13, 0);
        OPTS_VolControl(GetCurrAppliedVolumePtr(1));
        Unknown744C = SFX_End();
    } else {
        SFX_Begin(13, 1);
        OPTS_VolControl(GetCurrAppliedVolumePtr(1));
        Unknown744C = SFX_End();
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", StopLoadingSound__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::StopLoadingSound(int flag)
{
    if (Unknown744C > 0) {
        if (flag) {
            BANKMONITOR_StopHandle(Unknown744C, 8.0f, MONITOR_BANK);
        } else {
            BANKMONITOR_StopHandle(Unknown744C, 3.0f, MONITOR_BANK);
        }
        Unknown744C = 0;
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", UnloadLoadingScreenBank__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::UnloadLoadingScreenBank()
{
    if (cBankManager::mBank[13].mBankStatus != EMPTY) {
        ASYNCSYS_Cancel(13);
        BANK_UnLoad(13);
        BANK_DeallocMem(13);
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", func_00214DD0__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_00214DD0()
{
    SFX_Play2D(13, 16);
}
#endif

INCLUDE_ASM("sound/bxaudio", func_00214E00__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_00214E00()
{
    SetAudioUpdateState(4);
}
#endif

INCLUDE_ASM("sound/bxaudio", func_00214E08__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_00214E08()
{
    if (Unknown7448) {
        STREAM_Purge(2);
        STREAM_Queue(2, 1000, 16, 0);
        Unknown7448 = 0;
    }
    SetAudioUpdateState(5);
}
#endif

INCLUDE_ASM("sound/bxaudio", StartAmbience__8cBXAudioi);
#ifdef SKIP_ASM
// Descriptive name: The path of the track ambience .inf file.
extern const char* kpTrackAmbienceFilename; // the track ambience .INF file

// Descriptive name: a letter in lower case.
static inline char toLower(char c)
{
    if (static_cast<unsigned int>(c - 'A') < 26) {
        return c + 0x20;
    }
    return c;
}

// Opens the stream of the ambience file listed for the current track, and queues its first pieces.
void cBXAudio::StartAmbience(int flag)
{
    int i;
    char trackName[0x40];
    libc__strcpy_newlib_(trackName, getModelEntryName(&cAppMan::TheAppMan->Unknown64, cAppMan::TheAppMan->Unknown730->Unknown10));
    for (i = 0; trackName[i]; i++) {
        trackName[i] = toLower(trackName[i]);
    }
    FileParser file(kpTrackAmbienceFilename, 0x10);
    char path[0x60];
    char value[0x40];
    int found = 0;
    char* section;
    while ((section = file.FindNextSection()) != 0) {
        for (i = 0; section[i]; i++) {
            section[i] = toLower(section[i]);
        }
        if (func_002FD7F0(trackName, section) && !file.IsEOF()) {
            if (stricmp_(file.GetName(), "SONG") == 0) {
                found = 1;
                file.AssignString("SONG", value);
                sprintf(path, "data/audio/%s", value);
            }
            break;
        }
    }
    if (!found) {
        return;
    }
    STREAM_Create(2, GetCurrAppliedVolumePtr(1), 0x10, 0x37000);
    STREAM_SetBigFile(2, path);
    Unknown6E44 = 0;
    if (D_0032B390.Roster.Unknown31C != 7 && D_0032B390.Roster.Unknown31C != 3 && D_0032B390.Roster.Unknown31C != 8 &&
        D_0032B390.Roster.Unknown31C != 0xB) {
        if (!flag) {
            STREAM_Queue(2, 1000, 0, 0);
            STREAM_Queue(2, 1000, (SndRand() & 0x7FFF) * 3 / 0x7FFF + 1, 0);
            for (i = 0; i < 2; i++) {
                STREAM_Queue(2, 1000, (SndRand() & 0x7FFF) * 4 / 0x7FFF + 4, 0);
            }
        } else {
            STREAM_Queue(2, 1000, (SndRand() & 0x7FFF) * 4 / 0x7FFF + 4, 0);
        }
    }
    Unknown7448 = 1;
}
#endif

INCLUDE_ASM("sound/bxaudio", StopAmbience__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::StopAmbience()
{
    STREAM_Destroy(2);
    func_00228B88(0, 0);
    if (Unknown38D8) {
        REAL__MEM_free(Unknown38D8);
    }
    Unknown38D8 = 0;
    Unknown7448 = 0;
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayReplayMusic__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayReplayMusic()
{
    int count = getCurrentSongIndex() + 8;
    MUSIC_Play(0, count, GetCurrAppliedVolumePtr(1));
    func_00225380(0);
    SetControl(0x50);
}
#endif

INCLUDE_ASM("sound/bxaudio", StartEvent__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::StartEvent()
{
    Unknown3830 = 0;
    DuckToStream(4, 1.0f);
    SetAudioUpdateState(6);
    StopAllRiderSounds();
    StopAmbience();
    if (D_0032B390.Roster.Unknown320 == 6) {
        SetControl(BXrand() % 100);
    } else {
        if (ReplayMode()) {
            PlayReplayMusic();
        }
        MUSIC_Resume();
    }
    gWorldTriggerManager->ResetStates();
    BeginAllRiderSound();
    SayEventStart(this);
    Unknown7DDC = cAppMan::TheAppMan->Unknown730->Unknown1C->Tick;
}
#endif

INCLUDE_ASM("sound/bxaudio", UpdateCrowdAnticipation__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::UpdateCrowdAnticipation(int viewport)
{
    CROWD_StopAnticipate(viewport);
    cBoarder* rider = GetFocusRider(viewport);
    if (rider->Unknown424 == 1 && rider->AirPredictor.getUnknown44() > 2.0f) {
        CROWD_StartAnticipate(viewport);
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", PauseAudio__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PauseAudio()
{
    if (Unknown3830 == 0) {
        Unknown3830 = 1;
        Unknown6E48 = -1;
        cMonitor::mPaused = 1;
        BANKMONITOR_Pause();
        MUSIC_Pause();
        STREAM_Pause();
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayPauseSound__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayPauseSound()
{
    SFX_Play2D(0, 0x7E);
}
#endif

INCLUDE_ASM("sound/bxaudio", ResumeAudio__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::ResumeAudio()
{
    if (Unknown3830) {
        Unknown3830 = 0;
        STREAM_Resume();
        MUSIC_Resume();
        BANKMONITOR_Resume();
        cMonitor::mPaused = 0;
        BANKMONITOR_CameraChange();
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayHistoryExists__8cBXAudioi);
#ifdef SKIP_ASM
int cBXAudio::PlayHistoryExists(int instance)
{
    int used = mPlayHistory.Used();
    for (int i = 0; i < used; i += 4) {
        if (instance == mPlayHistory.Peek(i)) {
            int handle = mPlayHistory.Peek(i + 1);
            if (handle == 0 || BANKMONITOR_GetHandle(handle, MONITOR_BANK)) {
                return 1;
            }
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayHistoryUpdate__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayHistoryUpdate()
{
    int count = mPlayHistory.Used() >> 2;
    for (int i = 0; i < count; i++) {
        int instance = mPlayHistory.Pop();
        int handle = mPlayHistory.Pop();
        int time = mPlayHistory.Pop();
        int stop = mPlayHistory.Pop();
        if (handle < 0) {
            continue;
        }
        if (handle != 0 && !BANKMONITOR_GetHandle(handle, MONITOR_BANK)) {
            continue;
        }
        if (mCounter < time) {
            mPlayHistory.Push(instance);
            mPlayHistory.Push(handle);
            mPlayHistory.Push(time);
            mPlayHistory.Push(stop);
        } else if (stop) {
            BANKMONITOR_StopHandle(handle, 0.0f, MONITOR_BANK);
        }
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayHistoryAdd__8cBXAudioiiii);
#ifdef SKIP_ASM
void cBXAudio::PlayHistoryAdd(int instance, int handle, int time, int stop)
{
    if (mPlayHistory.Full()) {
        mPlayHistory.Pop();
        BANKMONITOR_StopHandle(mPlayHistory.Pop(), 0.0f, MONITOR_BANK);
        mPlayHistory.Pop();
        mPlayHistory.Pop();
    }
    mPlayHistory.Push(instance);
    mPlayHistory.Push(handle);
    mPlayHistory.Push(time);
    mPlayHistory.Push(stop);
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayHistoryTimeout__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::PlayHistoryTimeout(int instance)
{
    int count = mPlayHistory.Used(); // as retail: not divided by the 4 words of an entry
    for (int i = 0; i < count; i++) {
        int entryInstance = mPlayHistory.Pop();
        int handle = mPlayHistory.Pop();
        int time = mPlayHistory.Pop();
        int stop = mPlayHistory.Pop();
        if (instance == entryInstance) {
            if (stop) {
                BANKMONITOR_StopHandle(handle, 0.0f, MONITOR_BANK);
            }
        } else {
            mPlayHistory.Push(entryInstance);
            mPlayHistory.Push(handle);
            mPlayHistory.Push(time);
            mPlayHistory.Push(stop);
        }
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", RiderCollision__8cBXAudioP8cBoarderT1);
#ifdef SKIP_ASM
// Two riders bump into each other: louder the faster they go together.
void cBXAudio::RiderCollision(cBoarder* rider, cBoarder* other)
{
    const t4Vector& pos = static_cast<const t4Vector&>(rider->Position);
    if (CameraInRange(pos, 40.0f) >= 0 && InCameraView(pos, 40.0f) &&
        !PlayHistoryExists(reinterpret_cast<int>(rider))) {
        t4Vector speed = static_cast<t4Vector&>(rider->Velocity) + static_cast<t4Vector&>(other->Velocity);
        int vol = interpolateSoundCurve(3, static_cast<int>(~speed));
        SFX_Begin(0, 0x32);
        OPTS_Vol(vol);
        OPTS_VolControl(GetCurrAppliedVolumePtr(4));
        OPTS_Radius(40.0f, -1.0f);
        OPTS_Viewport(GetClosestCamera(&rider->Position));
        OPTS_Position(&rider->Position);
        int handle = SFX_End();
        PlayHistoryAdd(reinterpret_cast<int>(rider), handle, mCounter + 50, 0);
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", WallCollision__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::WallCollision(cBoarder* rider)
{
    if (!PlayHistoryExists(reinterpret_cast<int>(rider))) {
        SFX_Begin(0, 0x31);
        OPTS_VolControl(GetCurrAppliedVolumePtr(4));
        OPTS_Radius(40.0f, -1.0f);
        OPTS_Viewport(GetClosestCamera(&rider->Position));
        OPTS_Position(&rider->Position);
        int handle = SFX_End();
        PlayHistoryAdd(reinterpret_cast<int>(rider), handle, mCounter + 50, 0);
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", WorldSound__8cBXAudioP15tInstanceRecordi);
#ifdef SKIP_ASM
void cBXAudio::WorldSound(tInstanceRecord* inst, int sound)
{
    if (PlayHistoryExists(reinterpret_cast<int>(inst))) {
        return;
    }
    if (D_0032B390.Roster.Unknown31C == 4 && sound == 0x7A) {
        int handle = SFX_Play2D(2, 0x7A);
        PlayHistoryAdd(reinterpret_cast<int>(inst), handle, mCounter + 50, 0);
    } else {
        t4Vector pos = inst->m_fmTransform.getOffset();
        SFX_Begin(2, sound);
        OPTS_VolControl(GetCurrAppliedVolumePtr(4));
        OPTS_Position(&pos);
        OPTS_StaticPos();
        OPTS_Radius(30.0f, -1.0f);
        OPTS_Viewport(GetClosestCamera(&pos));
        int handle = SFX_End();
        PlayHistoryAdd(reinterpret_cast<int>(inst), handle, mCounter + 50, 0);
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", func_002168F8__8cBXAudioP15tInstanceRecord);
#ifdef SKIP_ASM
void cBXAudio::func_002168F8(tInstanceRecord* inst)
{
    cControllerNode* node = inst->m_pActiveNode;
    if (node) {
        node->getBounds();
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", CountdownBeep__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::CountdownBeep()
{
    SFX_Play2D(0, 0x4E);
}
#endif

INCLUDE_ASM("sound/bxaudio", Punch__8cBXAudioP8cBoarderT1);
#ifdef SKIP_ASM
void cBXAudio::Punch(cBoarder* puncher, cBoarder* victim)
{
    if (puncher->Unknown41C == 1 || victim->Unknown41C == 1) {
        int now = cAppMan::TheAppMan->Unknown10;
        if (now - gLastPunchSoundTick > 30) {
            int patch = (SndRand() & 0x7FFF) * 2 / 0x7FFF + 0x5A;
            SFX_Begin(0, patch);
            OPTS_VolControl(GetCurrAppliedVolumePtr(4));
            OPTS_Position(&puncher->Position);
            OPTS_Viewport(GetClosestCamera(puncher));
            SFX_End();
            gLastPunchSoundTick = now;
        }
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", CollisionSound__8cBXAudioP8cBoarderP15tInstanceRecord);
#ifdef SKIP_ASM
void cBXAudio::CollisionSound(cBoarder* rider, tInstanceRecord* inst)
{
    tInstanceAudio* audio = inst->Audio;
    if (audio == 0) {
        return;
    }
    if (CameraInRange(static_cast<const t4Vector&>(rider->Position), 40.0f) < 0) {
        return;
    }
    if (!PlayHistoryExists(reinterpret_cast<int>(inst))) {
        int vol = interpolateSoundCurve(2, static_cast<int>(~static_cast<t4Vector&>(rider->Velocity)));
        vol = SNDOPTS_MAX(SNDOPTS_MIN(vol, 127), 0);
        int handle = gWorldTriggerManager->HandleCollision(
            reinterpret_cast<int>(inst), inst->Audio->Data->Unknown00, rider, vol);
        if (handle >= 0) {
            PlayHistoryAdd(reinterpret_cast<int>(inst), handle, mCounter + 50, 0);
        }
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", func_00216D58__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
#define BXAUDIO_CLAMP(value, low, high) SNDOPTS_FMAX(SNDOPTS_MIN(value, high), low)
// Descriptive name: value of range, on a volume's scale of 0 to 127.
#define BXAUDIO_SCALE(value, range) \
    BXAUDIO_CLAMP(EA::Math::floatToInt(static_cast<float>((value) * 127 / (range))), 0, 127)

// The surface's sound for the player's landing (unnamed), louder the harder the board digs in.
void cBXAudio::func_00216D58(cBoarder* rider)
{
    if (rider->Unknown41C != 1) {
        return;
    }
    int vol = BXAUDIO_CLAMP(BXAUDIO_SCALE(GetSlipSpeed(rider), 1000), 64, 127);
    SFX_Begin(1, Surface(rider) * 8 + 2);
    OPTS_Vol(vol);
    OPTS_VolControl(GetCurrAppliedVolumePtr(4));
    OPTS_Position(&rider->Position);
    OPTS_Viewport(GetClosestCamera(rider));
    SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", Lift__8cBXAudioP8cBoarderi);
#ifdef SKIP_ASM
// The rider takes off: the speech's remarks and the crowd for a long jump, then the surface's sound.
void cBXAudio::Lift(cBoarder* rider, int a2)
{
    float airTime = rider->AirPredictor.getUnknown44();
    if (airTime > 5.0f) {
        SayBigJump(rider, a2);
    }
    SayJumpRemark(rider, a2);
    int view = -1;
    if (ReplayMode()) {
        view = 0;
    } else if (rider->Unknown41C == 1) {
        view = rider->Unknown38;
    }
    if (GetFocusRider(view) != rider) {
        return;
    }
    if (airTime > 2.0f) {
        CROWD_StartAnticipate(view);
    }
    if (airTime > 1.5f) {
        MUSIC_StartBeatMonitor(0);
    }
    int vol = BXAUDIO_CLAMP(BXAUDIO_SCALE(GetSlipSpeed(rider), 1000), 64, 127);
    SFX_Begin(1, Surface(rider) * 8 + 2);
    OPTS_Vol(vol);
    OPTS_VolControl(GetCurrAppliedVolumePtr(4));
    OPTS_Position(&rider->Position);
    OPTS_Viewport(GetClosestCamera(rider));
    SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", Land__8cBXAudioP8cBoarderf);
#ifdef SKIP_ASM
void cBXAudio::Land(cBoarder* rider, float speed)
{
    int view = -1;
    if (ReplayMode()) {
        view = 0;
    } else if (rider->Unknown41C == 1) {
        view = rider->Unknown38;
    }
    if (GetFocusRider(view) == rider) {
        if (speed <= 0.0f) {
            CROWD_StopAnticipate(view);
        } else if (speed < 0.25f) {
            CROWD_PlayTrick(0, view);
        } else if (speed < 0.65f) {
            CROWD_PlayTrick(1, view);
        } else {
            CROWD_PlayTrick(2, view);
        }
    }
    if (rider->Unknown41C != 1 && CameraInRange(*static_cast<const t4Vector*>(&rider->Position), 40.0f) < 0) {
        return;
    }
    int curve = 0;
    if (rider->Unknown41C != 1) {
        curve = 1;
    }
    int vol = interpolateSoundCurve(curve, static_cast<int>(rider->Unknown798));
    if (vol > 127) {
        vol = 127;
    }
    if (vol < 0) {
        vol = 0;
    }
    int patch;
    if (rider->Unknown41C == 1) {
        patch = Surface(rider) * 8 + 1;
    } else {
        patch = Surface(rider) * 8 + 5;
    }
    SFX_Begin(1, patch);
    OPTS_Vol(vol);
    OPTS_VolControl(GetCurrAppliedVolumePtr(4));
    OPTS_Position(&rider->Position);
    OPTS_Viewport(GetClosestCamera(rider));
    SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", Wipeout__8cBXAudioP8cBoarderf);
#ifdef SKIP_ASM
void cBXAudio::Wipeout(cBoarder* rider, float boost)
{
    int view = -1;
    if (ReplayMode()) {
        view = 0;
    } else if (rider->Unknown41C == 1) {
        view = rider->Unknown38;
    }
    if (GetFocusRider(view) == rider) {
        if (boost <= 0.0f) {
            CROWD_StopAnticipate(view);
        } else if (boost < 0.25f) {
            CROWD_PlayFall(0, view);
        } else if (boost < 0.65f) {
            CROWD_PlayFall(1, view);
        } else {
            CROWD_PlayFall(2, view);
        }
        SayWipeout(rider);
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", func_00218318__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::func_00218318(cBoarder* rider)
{
    rider->func_0011F440(1);
}
#endif

INCLUDE_ASM("sound/bxaudio", WipeoutHit__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::WipeoutHit(cBoarder* rider)
{
    SayHurt(rider);
    if (rider->Unknown41C != 1 && CameraInRange(*static_cast<const t4Vector*>(&rider->Position), 40.0f) < 0) {
        return;
    }
    int vol = interpolateSoundCurve(7, static_cast<int>(rider->Unknown798));
    if (vol > 127) {
        vol = 127;
    }
    if (vol < 0) {
        vol = 0;
    }
    int patch;
    if (rider->Unknown310 == 3 || rider->Unknown310 == 4) {
        patch = 0x40;
    } else {
        patch = (SndRand() & 0x7FFF) * 3 / 0x7FFF + 0x30;
    }
    SFX_Begin(0, patch);
    OPTS_Vol(vol);
    OPTS_VolControl(GetCurrAppliedVolumePtr(4));
    OPTS_Position(&rider->Position);
    OPTS_Viewport(GetClosestCamera(rider));
    SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", WipeoutSlideStart__8cBXAudioP14cWipeOutMotion);
#ifdef SKIP_ASM
void cBXAudio::WipeoutSlideStart(cWipeOutMotion* wipeout)
{
    if (wipeout->Unknown5AE8 >= 0) {
        return;
    }
    if (wipeout->Unknown41C != 1 &&
        CameraInRange(*static_cast<const t4Vector*>(&wipeout->Position), 40.0f) < 0) {
        return;
    }
    int vol = interpolateSoundCurve(7, static_cast<int>(wipeout->Unknown798));
    if (vol > 127) {
        vol = 127;
    }
    if (vol < 0) {
        vol = 0;
    }
    wipeout->Unknown5AEC = vol;
    SFX_Begin(0, 0x33);
    OPTS_Vol(vol);
    OPTS_VolControl(GetCurrAppliedVolumePtr(4));
    OPTS_Position(&wipeout->Position);
    OPTS_Viewport(GetClosestCamera(wipeout));
    OPTS_Ptr(wipeout);
    OPTS_Callback(reinterpret_cast<tSndPlayCallback>(&cBXAudio::HandleWipeoutSlide));
    OPTS_CloseOnEnd(false);
    wipeout->Unknown5AE8 = SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", HandleWipeoutSlide__8cBXAudioP20cBankMonitorInstancef);
#ifdef SKIP_ASM
// Silences the slide while the rider is off the ground, and lets it go once the rider has no slide sound.
void cBXAudio::HandleWipeoutSlide(cBankMonitorInstance* Inst, float Time)
{
    cWipeOutMotion* wipeout = static_cast<cWipeOutMotion*>(Inst->mPtr);
    if (wipeout->Unknown5AE8 < 0) {
        Inst->Reset();
    } else if (wipeout->Unknown08 > 0.1f) {
        Inst->mBaseVol = 0;
    } else {
        Inst->mBaseVol = wipeout->Unknown5AEC;
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", WipeoutSlideEnd__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::WipeoutSlideEnd(cBoarder* rider)
{
    if (rider->Unknown5AE8 >= 0) {
        gpBXAudio->BANKMONITOR_StopHandle(rider->Unknown5AE8, 0.75f, MONITOR_BANK);
        rider->Unknown5AE8 = -1;
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", func_00218B68__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::func_00218B68(cBoarder* rider)
{
    rider->func_0011F440(0);
}
#endif

INCLUDE_ASM("sound/bxaudio", Tweak__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::Tweak(cBoarder* rider)
{
    if (func_0021E690() && rider->Unknown41C == 1) {
        SFX_Begin(0, 0x77);
        OPTS_VolControl(GetCurrAppliedVolumePtr(4));
        OPTS_Position(&rider->Position);
        OPTS_Viewport(GetClosestCamera(rider));
        SFX_End();
    }
}
#endif

void cBXAudio::func_00218E20(cBoarder* rider)
{
}

INCLUDE_ASM("sound/bxaudio", func_00218E28__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::func_00218E28(cBoarder* rider)
{
    int handle = Unknown6E0C[rider->Unknown460];
    if (handle != -1) {
        cBankMonitorInstance* instance = BANKMONITOR_GetHandle(handle, MONITOR_BANK);
        if (instance) {
            instance->Fade(0.1f, -1, false);
        }
        Unknown6E0C[rider->Unknown460] = -1;
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayFinishLine__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::PlayFinishLine(cBoarder* rider)
{
    SayFinishLine(rider);
    SFX_Begin(0, 0x7B);
    OPTS_VolControl(GetCurrAppliedVolumePtr(4));
    SFX_End();
    STREAM_Purge(3);
    EndMusicEvent();
    StopTunnelAmbience();
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayTrickGoalSound__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayTrickGoalSound()
{
    MONITOR_Create(250, static_cast<tMonitorCallback>(&cBankSys::Play2DCallback), GetCurrAppliedVolumePtr(4), 0, 0x5F,
                   0x7F, 0);
    MONITOR_Create(500, static_cast<tMonitorCallback>(&cBankSys::Play2DCallback), GetCurrAppliedVolumePtr(4), 0, 0x5F,
                   0x7F, 0);
    MONITOR_Create(750, static_cast<tMonitorCallback>(&cBankSys::Play2DCallback), GetCurrAppliedVolumePtr(4), 0, 0x5F,
                   0x7F, 0);
}
#endif

void cBXAudio::func_002191B8()
{
}

INCLUDE_ASM("sound/bxaudio", StartTurboUseCheck__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::StartTurboUseCheck(cBoarder* rider)
{
    if (ReplayMode() != 0) {
        return;
    }
    if (rider->Unknown41C == 1) {
        MONITOR_DestroyAll(reinterpret_cast<tMonitorCallback>(&cBXAudio::TurboUseCheck));
        if (Unknown6E3C == 0) {
            MONITOR_Create(3000, reinterpret_cast<tMonitorCallback>(&cBXAudio::TurboUseCheck), rider, 0, 0, 0, 0);
        }
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", TurboUseCheck__8cBXAudioP16cMonitorInstance);
#ifdef SKIP_ASM
int cBXAudio::TurboUseCheck(cMonitorInstance* Inst)
{
    cBoarder* rider = static_cast<cBoarder*>(Inst->mPtr);
    if (Unknown6E3C == 0 && rider->Unknown1C > 0.875f) {
        SayTurboUse(rider);
    }
    return 1;
}
#endif

INCLUDE_ASM("sound/bxaudio", TurboOn__8cBXAudioP8cBoarderi);
#ifdef SKIP_ASM
void cBXAudio::TurboOn(cBoarder* rider, int flag)
{
    if (!ReplayMode() && rider->Unknown41C == 1) {
        MONITOR_DestroyAll(reinterpret_cast<tMonitorCallback>(&cBXAudio::TurboUseCheck));
        int patch = 0x7A;
        if (rider->Unknown1C > 0.66599226f) {
            patch = 0x78;
        } else if (rider->Unknown1C > 0.33362994f) {
            patch = 0x79;
        }
        if (Unknown6E3C == 0) {
            SFX_Begin(0, patch);
            OPTS_VolControl(GetCurrAppliedVolumePtr(4));
            Unknown6E38 = SFX_End();
        }
        if (flag) {
            SFX_Begin(0, patch - 0x30);
            OPTS_VolControl(GetCurrAppliedVolumePtr(4));
            SFX_End();
        }
        Unknown6E3C++;
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", TurboOff__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::TurboOff(cBoarder* rider)
{
    if (!ReplayMode() && rider->Unknown41C == 1) {
        if (--Unknown6E3C <= 0) {
            if (Unknown6E3C == 0) {
                BANKMONITOR_StopHandle(Unknown6E38, 0.0f, MONITOR_BANK);
            }
            Unknown6E3C = 0;
        }
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", TurboDeny__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::TurboDeny(cBoarder* rider)
{
    if (rider->Unknown41C == 1) {
        MONITOR_DestroyAll(reinterpret_cast<tMonitorCallback>(&cBXAudio::TurboUseCheck));
        SFX_Begin(0, 0x6C);
        OPTS_VolControl(GetCurrAppliedVolumePtr(4));
        SFX_End();
        func_00233E78(rider);
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", ChangePosition__8cBXAudioP8cBoarderT1T1ii);
#ifdef SKIP_ASM
void cBXAudio::ChangePosition(cBoarder* rider1, cBoarder* rider2, cBoarder* rider3, int from, int to)
{
    if (rider1->Unknown41C != 1 && GetFocusRider(-1) != rider1) {
        return;
    }
    if (to == 0 && !PlayHistoryExists(0)) {
        SFX_Begin(0, 0x6D);
        OPTS_VolControl(GetCurrAppliedVolumePtr(4));
        int handle = SFX_End();
        PlayHistoryAdd(0, handle, mCounter + 200, 0);
    }
    if (to < from) {
        PositionChangeSpeech(rider1, rider2);
        return;
    }
    PositionChangeSpeech(rider3, rider1);
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayMultiplierSound__8cBXAudiof);
#ifdef SKIP_ASM
void cBXAudio::PlayMultiplierSound(float value)
{
    int patch = 0x74;
    if (value >= 3.0f) {
        patch = 0x75;
    }
    if (value >= 5.0f) {
        patch = 0x76;
    }
    SFX_Begin(0, patch);
    OPTS_VolControl(GetCurrAppliedVolumePtr(4));
    SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayTimeBonusSound__8cBXAudiof);
#ifdef SKIP_ASM
void cBXAudio::PlayTimeBonusSound(float value)
{
    int patch = 0x71;
    if (value >= 5.0f) {
        patch = 0x72;
    }
    if (value >= 10.0f) {
        patch = 0x73;
    }
    SFX_Begin(0, patch);
    OPTS_VolControl(GetCurrAppliedVolumePtr(4));
    SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0021A210__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_0021A210()
{
    SNDSYS_entercritical();
    int over = SNDover(Unknown742C) != 0;
    SNDSYS_leavecritical();
    if (!over) {
        BANKMONITOR_StopHandle(Unknown742C, 0.0f, MONITOR_BANK);
    }
    SFX_Begin(0, 0x4D);
    OPTS_VolControl(GetCurrAppliedVolumePtr(4));
    Unknown742C = SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", ClearBankUse__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::ClearBankUse()
{
    for (int i = 199; i >= 0; i--) {
        Unknown6AE0[i] = 0;
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", FillBankNames__8cBXAudioPc);
#ifdef SKIP_ASM
void cBXAudio::FillBankNames(char* names)
{
    int i;
    for (i = 0; i < Unknown38DC; i++) {
        libc__strcpy_newlib_(names + i * 0x40, Unknown38E0[i]);
    }
    for (i = Unknown38DC; i < 200; i++) {
        sprintf(&names[i * 0x40], "Unused bank %d", i);
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", LoadAmbienceBank__8cBXAudioi);
#ifdef SKIP_ASM
int cBXAudio::LoadAmbienceBank(int index)
{
    int bank = 6;
    if (Unknown6AE0[index] == 0) {
        switch (BANK_Status(bank)) {
        case EMPTY:
        case USED:
            ClearBankUse();
            BANK_UnLoad(bank);
            break;
        case LOADING:
            return -1;
        }
    }
    switch (BANK_Status(bank)) {
    case USED:
        return 1;
    case LOADING:
        return -1;
    case EMPTY:
        Unknown6AE0[index] = 1;
        BANK_AsyncLoad(bank, Unknown38E0[index], 0x10);
        return -1;
    }
    return -1;
}
#endif

INCLUDE_ASM("sound/bxaudio", FindBank__8cBXAudioPc);
#ifdef SKIP_ASM
int cBXAudio::FindBank(char* name)
{
    int i = 0;
    do {
        if (libc__strcmp(name, Unknown38E0[i]) == 0) {
            return i;
        }
        i++;
    } while (i < 200);
    return -1;
}
#endif

INCLUDE_ASM("sound/bxaudio", GetSlipSpeed__FP8cBoarder);
#ifdef SKIP_ASM
int GetSlipSpeed(cBoarder* rider)
{
    int value = EA::Math::floatToInt(static_cast<t4Vector&>(rider->SlipDir) *
                                     static_cast<t4Vector&>(rider->Velocity));
    return value < 0 ? -value : value;
}
#endif

INCLUDE_ASM("sound/bxaudio", GetDigForce__FP8cBoarder);
#ifdef SKIP_ASM
// Descriptive name: the size of the rider's dig force as a whole number.
int GetDigForce(cBoarder* rider)
{
    int value = EA::Math::floatToInt(rider->DigForce);
    return value < 0 ? -value : value;
}
#endif

INCLUDE_ASM("sound/bxaudio", GetLeanAmount__FP8cBoarder);
#ifdef SKIP_ASM
// Descriptive name: how far the rider leans, from 0 to 127.
int GetLeanAmount(cBoarder* rider)
{
    int value = EA::Math::floatToInt(rider->Lean.X * 127.0f);
    return value < 0 ? -value : value;
}
#endif

INCLUDE_ASM("sound/bxaudio", GetBoardAmount__FP8cBoarder);
#ifdef SKIP_ASM
// Descriptive name: the slip and the dig together.
int GetBoardAmount(cBoarder* rider)
{
    int a = GetSlipSpeed(rider);
    int b = GetDigForce(rider);
    return (a >> 2) + (b << 1);
}
#endif

INCLUDE_ASM("sound/bxaudio", GetBendAmount__FP8cBoarder);
#ifdef SKIP_ASM
// Descriptive name: the board value plus the slip.
int GetBendAmount(cBoarder* rider)
{
    int a = GetBoardAmount(rider);
    return a + GetSlipSpeed(rider);
}
#endif

INCLUDE_ASM("sound/bxaudio", CompileBoardProgram__FP15tAudioUnknown50P10FileParserPCcT2);
#ifdef SKIP_ASM
// Descriptive name: appends an int to a sound program, low byte first.
static inline void emitInt(tAudioUnknown50* program, int value)
{
    for (int i = 0; i < 4; i++) {
        program->Unknown00[program->Unknown44++] = value;
        value >>= 8;
    }
}

// Compiles the surface's section for the given sound into a byte program (RunBoardProgram runs it).
tAudioUnknown50* CompileBoardProgram(tAudioUnknown50* program, FileParser* file, const char* surface, const char* sound)
{
    unsigned char code[0x400];
    program->Unknown44 = 0;
    program->Unknown48 = 0;
    file->rewind();
    program->Unknown00 = code;
    file->FindSection(surface);
    file->FindSection(sound);
    while (!file->IsEOF()) {
        char* name = file->GetName();
        if (stricmp_("LOAD", name) == 0) {
            program->Unknown00[program->Unknown44++] = 0;
            name = file->GetName();
            if (stricmp_("SLIP", name) == 0) {
                program->Unknown00[program->Unknown44++] = 0;
            } else if (stricmp_("DIG", name) == 0) {
                program->Unknown00[program->Unknown44++] = 1;
            } else if (stricmp_("LEAN", name) == 0) {
                program->Unknown00[program->Unknown44++] = 2;
            } else if (stricmp_("BOARD", name) == 0) {
                program->Unknown00[program->Unknown44++] = 3;
            } else if (stricmp_("BEND", name) == 0) {
                program->Unknown00[program->Unknown44++] = 4;
            }
        } else if (stricmp_("LOADCONST", name) == 0) {
            program->Unknown00[program->Unknown44++] = 1;
            emitInt(program, file->GetInt());
        } else if (stricmp_("MAP", name) == 0) {
            program->Unknown00[program->Unknown44++] = 2;
            emitInt(program, file->GetInt());
        } else if (stricmp_("SQUARE", name) == 0) {
            program->Unknown00[program->Unknown44++] = 3;
        } else if (stricmp_("SQRT", name) == 0) {
            program->Unknown00[program->Unknown44++] = 4;
        } else if (stricmp_("LOG", name) == 0) {
            program->Unknown00[program->Unknown44++] = 5;
        } else if (stricmp_("ADD", name) == 0) {
            program->Unknown00[program->Unknown44++] = 6;
            emitInt(program, file->GetInt());
        } else if (stricmp_("SUB", name) == 0) {
            program->Unknown00[program->Unknown44++] = 7;
            emitInt(program, file->GetInt());
        } else if (stricmp_("MUL", name) == 0) {
            program->Unknown00[program->Unknown44++] = 8;
            emitInt(program, file->GetInt());
        } else if (stricmp_("DIV", name) == 0) {
            program->Unknown00[program->Unknown44++] = 9;
            emitInt(program, file->GetInt());
        } else if (stricmp_("NEG", name) == 0) {
            program->Unknown00[program->Unknown44++] = 10;
        } else if (stricmp_("ABS", name) == 0) {
            program->Unknown00[program->Unknown44++] = 11;
        } else if (stricmp_("BOUND", name) == 0) {
            program->Unknown00[program->Unknown44++] = 12;
            emitInt(program, file->GetInt());
            emitInt(program, file->GetInt());
        } else if (stricmp_("PUSH", name) == 0) {
            program->Unknown00[program->Unknown44++] = 13;
        } else if (stricmp_("POP", name) == 0) {
            program->Unknown00[program->Unknown44++] = 14;
        } else if (stricmp_("SADD", name) == 0) {
            program->Unknown00[program->Unknown44++] = 15;
        } else if (stricmp_("SSUB", name) == 0) {
            program->Unknown00[program->Unknown44++] = 16;
        } else if (stricmp_("SMUL", name) == 0) {
            program->Unknown00[program->Unknown44++] = 17;
        } else if (stricmp_("SDIV", name) == 0) {
            program->Unknown00[program->Unknown44++] = 18;
        } else if (stricmp_("ASSIGNVOL", name) == 0) {
            program->Unknown00[program->Unknown44++] = 19;
        } else if (stricmp_("ASSIGNBEND", name) == 0) {
            program->Unknown00[program->Unknown44++] = 20;
        }
    }
    program->Unknown00[program->Unknown44++] = 0x7F;
    unsigned char* block = new ("BoardProg", 0) unsigned char[program->Unknown44];
    memcpy(block, code, program->Unknown44);
    program->Unknown00 = block;
    return program;
}
#endif

INCLUDE_ASM("sound/bxaudio", RunBoardProgram__FP15tAudioUnknown50P8cBoarderPiT2);
#ifdef SKIP_ASM
// 99.3%, see doc/problematic_functions.md
// Descriptive name: reads the int emitInt wrote.
static inline int readInt(tAudioUnknown50* program)
{
    int value = 0;
    for (int i = 0; i < 4; i++) {
        value |= program->Unknown00[program->Unknown44++] << (i * 8);
    }
    return value;
}

// Descriptive name: puts a value on the program's stack.
static inline void push(tAudioUnknown50* program, int value)
{
    program->Unknown04[program->Unknown48++] = value;
}

// Descriptive name: takes the last value off the program's stack.
static inline int pop(tAudioUnknown50* program)
{
    return program->Unknown04[--program->Unknown48];
}

// Runs a surface's sound program (CompileBoardProgram compiles it) for the rider, giving the volume and the bend.
void RunBoardProgram(tAudioUnknown50* program, cBoarder* rider, int* vol, int* bend)
{
    int value;
    int done = 0;
    program->Unknown44 = 0;
    program->Unknown48 = 0;
    while (!done) {
        switch (program->Unknown00[program->Unknown44++]) {
        case 0:
            switch (program->Unknown00[program->Unknown44++]) {
            case 0:
                program->Unknown4C = GetSlipSpeed(rider);
                break;
            case 1:
                program->Unknown4C = GetDigForce(rider);
                break;
            case 2:
                program->Unknown4C = GetLeanAmount(rider);
                break;
            case 3:
                program->Unknown4C = GetBoardAmount(rider);
                break;
            case 4:
                program->Unknown4C = GetBendAmount(rider);
                break;
            }
            break;
        case 1:
            program->Unknown4C = readInt(program);
            break;
        case 2: {
            int range = readInt(program);
            program->Unknown4C = BXAUDIO_SCALE(program->Unknown4C, range);
            break;
        }
        case 3:
            program->Unknown4C = program->Unknown4C * program->Unknown4C;
            break;
        case 4:
            program->Unknown4C = EA::Math::floatToInt(EA::Math::fSqrt(static_cast<float>(program->Unknown4C)));
            break;
        case 5:
            break;
        case 6:
            program->Unknown4C += readInt(program);
            break;
        case 7:
            program->Unknown4C -= readInt(program);
            break;
        case 8:
            program->Unknown4C *= readInt(program);
            break;
        case 9:
            program->Unknown4C /= readInt(program);
            break;
        case 10:
            program->Unknown4C = -program->Unknown4C;
            break;
        case 11:
            value = program->Unknown4C;
            if (value < 0) {
                program->Unknown4C = -value;
            }
            break;
        case 12: {
            value = program->Unknown4C;
            int low = readInt(program);
            int high = readInt(program);
            program->Unknown4C = BXAUDIO_CLAMP(value, low, high);
            break;
        }
        case 13:
            push(program, program->Unknown4C);
            break;
        case 14:
            program->Unknown4C = pop(program);
            break;
        case 15: {
            int a = pop(program);
            int b = pop(program);
            push(program, a + b);
            break;
        }
        case 16: {
            int a = pop(program);
            int b = pop(program);
            push(program, a - b);
            break;
        }
        case 17: {
            int a = pop(program);
            int b = pop(program);
            push(program, a * b);
            break;
        }
        case 18: {
            int a = pop(program);
            int b = pop(program);
            push(program, a / b);
            break;
        }
        case 19:
            *vol = program->Unknown4C;
            break;
        case 20:
            *bend = program->Unknown4C;
            break;
        case 0x7F:
            done = 1;
            break;
        }
    }
}
#endif

// Empty on the PS2.
void cBXAudio::HandleWind(cBankMonitorInstance* Inst, float Time)
{
}

INCLUDE_ASM("sound/bxaudio", HandleChatter__8cBXAudioP20cBankMonitorInstancef);
#ifdef SKIP_ASM
void cBXAudio::HandleChatter(cBankMonitorInstance* Inst, float Time)
{
    cBoarder* rider = static_cast<cBoarder*>(Inst->mPtr);
    int vol = 0;
    int pitch = 0x40;
    if (rider->Unknown424 == 2) {
        int speed = GetSlipSpeed(rider);
        vol = interpolateSoundCurve(5, speed);
        pitch = interpolateSoundCurve(6, speed);
    }
    if (rider->Unknown5AE4 != 0) {
        vol = 0;
        pitch = 0;
    }
    int count = rider->func_0011F468();
    if (count > 0) {
        vol /= count;
    }
    Inst->UpdateVol(vol);
    Inst->SetPitchBend(pitch);
}
#endif

INCLUDE_ASM("sound/bxaudio", HandleGlide__8cBXAudioP20cBankMonitorInstancef);
#ifdef SKIP_ASM
void cBXAudio::HandleGlide(cBankMonitorInstance* Inst, float Time)
{
    cBoarder* rider = static_cast<cBoarder*>(Inst->mPtr);
    int state = rider->Unknown424;
    if (state != rider->Unknown788) {
        rider->Unknown788 = state;
        if (state != 1) {
            MUSIC_StopBeatMonitor(0);
        }
    }
    int vol = 0;
    int pitch = 0x40;
    if (state != 1) {
        int surface = Surface(rider);
        if (surface != rider->Unknown790) {
            rider->Unknown790 = surface;
            Inst->Reset();
            BeginGlide(rider, surface);
        } else {
            RunBoardProgram(&Unknown745C[surface], rider, &vol, &pitch);
        }
    }
    if (rider->Unknown5AE4 != 0) {
        vol = 0;
        pitch = 0;
    }
    int count = rider->func_0011F468();
    if (count > 0) {
        vol /= count;
    }
    Inst->UpdateVol(vol);
    Inst->SetPitchBend(pitch);
}
#endif

INCLUDE_ASM("sound/bxaudio", HandleAIGlide__8cBXAudioP20cBankMonitorInstancef);
#ifdef SKIP_ASM
void cBXAudio::HandleAIGlide(cBankMonitorInstance* Inst, float Time)
{
    cBoarder* rider = static_cast<cBoarder*>(Inst->mPtr);
    int state = rider->Unknown424;
    if (state != rider->Unknown788) {
        rider->Unknown788 = state;
    }
    int vol = 0;
    int pitch = 0x40;
    if (state < 4) {
        if (state >= 2) {
            int surface = Surface(rider);
            if (surface != rider->Unknown790) {
                rider->Unknown790 = surface;
                Inst->Reset();
                BeginGlide(rider, Surface(rider));
            }
            RunBoardProgram(&Unknown777C[Surface(rider)], rider, &vol, &pitch);
        }
    }
    Inst->UpdateVol(vol);
    Inst->SetPitchBend(pitch);
}
#endif

INCLUDE_ASM("sound/bxaudio", HandleCarve__8cBXAudioP20cBankMonitorInstancef);
#ifdef SKIP_ASM
void cBXAudio::HandleCarve(cBankMonitorInstance* Inst, float Time)
{
    cBoarder* rider = static_cast<cBoarder*>(Inst->mPtr);
    int vol = 0;
    int pitch = 0x40;
    if (rider->Unknown424 != 1) {
        int surface = Surface(rider);
        if (surface != rider->Unknown794) {
            rider->Unknown794 = surface;
            Inst->Reset();
            BeginCarve(rider, Surface(rider));
        } else {
            RunBoardProgram(&Unknown7A9C[Surface(rider)], rider, &vol, &pitch);
        }
    }
    if (rider->Unknown5AE4 != 0) {
        vol = 0;
        pitch = 0;
    }
    int count = rider->func_0011F468();
    if (count > 0) {
        vol /= count;
    }
    Inst->UpdateVol(vol);
    Inst->SetPitchBend(pitch);
}
#endif

INCLUDE_ASM("sound/bxaudio", UpdateJumpFade__8cBXAudio);
#ifdef SKIP_ASM
// Descriptive name: Whether the wind faded the music in the last update.
extern int gWindFadedMusic; // gWindFadesMusic as it was in the last update

// Fades the music out, and the wind in, while the focused rider is on a long jump.
void cBXAudio::UpdateJumpFade()
{
    cBoarder* rider = GetFocusRider(-1);
    float airTime = rider->Unknown424 == 1 ? rider->AirPredictor.getUnknown44() : 0.0f;
    if (Unknown3708 == 0) {
        Unknown389C = 0.0f;
    } else {
        Unknown389C = *GetCurrAppliedVolumePtr(6);
    }
    gWindFadedMusic = gWindFadesMusic;
    gWindFadesMusic = 0;
    if (!ReplayMode() && airTime > 1.5f) {
        int lowest = 0x10;
        if (D_0032B390.Roster.Unknown31C == 7) {
            lowest = 0x32;
        }
        cAirPredictor* jump = &rider->AirPredictor;
        float time = jump->Unknown4C;
        float fadeEnd = jump->Unknown50 * 0.5f;
        fadeEnd += time;
        gWindFadesMusic = 1;
        float level = (1.0f - (1.0f - lowest / 127.0f) * airTime * 0.5f) * 127.0f;
        level = BXAUDIO_CLAMP(level, lowest, 127.0f);
        if (time < fadeEnd) {
            float part = time / fadeEnd;
            float fade = 127.0f - (127 - lowest) * part;
            signed char vol = static_cast<signed char>(BXAUDIO_CLAMP(fade, lowest, 127.0f));
            if (Unknown3708 == 0) {
                Unknown389C = (127 - (vol - lowest)) / 127.0f * *GetCurrAppliedVolumePtr(1);
            }
            fade = 127.0f - (127.0f - level) * part;
            vol = static_cast<signed char>(BXAUDIO_CLAMP(fade, level, 127.0f));
            mWindVolume = (127 - vol) / 127.0f;
            MUSIC_SetVolume(vol);
        } else {
            mWindVolume = (127.0f - level) / 127.0f;
            MUSIC_SetVolume(static_cast<signed char>(level));
            if (Unknown3708 == 0) {
                Unknown389C = *GetCurrAppliedVolumePtr(1);
            }
        }
        mWindVolume *= *GetCurrAppliedVolumePtr(4);
        if (gWindFadedMusic == 0) {
            BeginWind();
        }
    } else {
        MUSIC_SetVolume(127);
        if (gWindFadedMusic == 1) {
            EndWind();
        }
    }
}
#endif

void cBXAudio::Unknown_2()
{
}

INCLUDE_ASM("sound/bxaudio", PrevPreset__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PrevPreset()
{
    if (mPreset == 0) {
        mPreset = 5;
    } else {
        mPreset--;
    }
    SetPreset(mPreset);
}
#endif

INCLUDE_ASM("sound/bxaudio", NextPreset__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::NextPreset()
{
    mPreset++;
    if (mPreset == 6) {
        mPreset = 0;
    }
    SetPreset(mPreset);
}
#endif

INCLUDE_ASM("sound/bxaudio", SetPreset__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::SetPreset(int Preset)
{
    const float kLevel = 10.0f / 11.0f;
    mPreset = Preset;
    switch (Preset) {
    case 0:
        SetCurrVolume(1, kLevel);
        SetCurrVolume(4, kLevel);
        SetCurrVolume(2, kLevel);
        SetCurrVolume(3, kLevel);
        func_00212270(1);
        SetSpeechAmount(kLevel);
        break;
    case 1:
        SetCurrVolume(1, kLevel);
        SetCurrVolume(4, kLevel);
        SetCurrVolume(2, 0.0f);
        SetCurrVolume(3, 0.0f);
        SetSpeechAmount(0.0f);
        func_00212270(1);
        break;
    case 2:
        SetCurrVolume(1, 0.0f);
        SetCurrVolume(4, kLevel);
        SetCurrVolume(2, kLevel);
        SetCurrVolume(3, kLevel);
        SetSpeechAmount(kLevel);
        func_00212270(1);
        break;
    case 3:
        SetCurrVolume(1, 0.0f);
        SetCurrVolume(4, kLevel);
        SetCurrVolume(2, 0.0f);
        SetCurrVolume(3, 0.0f);
        SetSpeechAmount(0.0f);
        func_00212270(1);
        break;
    case 4:
        SetCurrVolume(1, kLevel);
        SetCurrVolume(4, 0.0f);
        SetCurrVolume(2, 0.0f);
        SetCurrVolume(3, 0.0f);
        SetSpeechAmount(0.0f);
        func_00212270(1);
        break;
    case 5:
        SetCurrVolume(1, 0.0f);
        SetCurrVolume(4, 0.0f);
        SetCurrVolume(2, 0.0f);
        SetCurrVolume(3, 0.0f);
        SetSpeechAmount(0.0f);
        func_00212270(0);
        break;
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", ReplayMode__8cBXAudio);
#ifdef SKIP_ASM
int cBXAudio::ReplayMode()
{
    cReplay* replay = cAppMan::TheAppMan->Unknown730->Unknown40;
    if (replay && replay->isPlayback()) {
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/bxaudio", GetCameraPos__8cBXAudioi);
#ifdef SKIP_ASM
t4vect* cBXAudio::GetCameraPos(int viewport)
{
    if (cAppMan::TheAppMan->Unknown730) {
        return &cAppMan::TheAppMan->Unknown730->getView(viewport)->View.Position;
    }
    cList* scene = &cAppMan::TheAppMan->Unknown734->Scene;
    cFE3DThing* camera = static_cast<cFE3DThing*>(findByHashName(scene, bxStringHash("cFE3DCameraAnimated")));
    return &camera->Unknown80;
}
#endif

INCLUDE_ASM("sound/bxaudio", GetNumViews__8cBXAudio);
#ifdef SKIP_ASM
int cBXAudio::GetNumViews()
{
    cGame* game = cAppMan::TheAppMan->Unknown730;
    if (game) {
        return game->Unknown298;
    }
    return 1;
}
#endif

INCLUDE_ASM("sound/bxaudio", RiderMusicEvent__8cBXAudioP8cBoarderPii);
#ifdef SKIP_ASM
void cBXAudio::RiderMusicEvent(cBoarder* rider, int* event, int start)
{
    if (start) {
        if (rider == GetFocusRider(-1)) {
            Unknown6E58 = rider;
            switch (*event) {
            case 2:
                Unknown6E5C = 1;
                if (Unknown6E50 == 0) {
                    Unknown6E50 = 1;
                    Unknown3704 = 1;
                    MUSIC_Event(1);
                }
                break;
            case 3:
                Unknown6E60 = 1;
                if (Unknown6E50 == 1) {
                    Unknown6E54 = 1;
                }
                break;
            case 4:
                Unknown6E5C = 2;
                if (Unknown6E50 == 0) {
                    Unknown6E50 = 2;
                    Unknown3704 = 2;
                    MUSIC_Event(3);
                }
                break;
            case 5:
                Unknown6E60 = 2;
                if (Unknown6E50 == 2) {
                    Unknown6E54 = 2;
                }
                break;
            case 6:
                Unknown6E5C = 3;
                if (Unknown6E50 == 0) {
                    Unknown6E50 = 3;
                    Unknown3704 = 3;
                    MUSIC_Event(5);
                }
                break;
            case 7:
                Unknown6E60 = 3;
                if (Unknown6E50 == 3) {
                    Unknown6E54 = 3;
                }
                break;
            }
        }
    } else if (rider == Unknown6E58) {
        switch (*event) {
        case 2:
            if (Unknown6E50 == 1) {
                Unknown6E5C = 0;
                DelayMusicEvent(event);
            }
            break;
        case 3:
            if (Unknown6E54 == 1) {
                Unknown6E60 = 0;
                DelayMusicEvent(event);
            }
            break;
        case 4:
            if (Unknown6E50 == 2) {
                Unknown6E5C = 0;
                DelayMusicEvent(event);
            }
            break;
        case 5:
            if (Unknown6E54 == 2) {
                Unknown6E60 = 0;
                DelayMusicEvent(event);
            }
            break;
        case 6:
            if (Unknown6E50 == 3) {
                Unknown6E5C = 0;
                DelayMusicEvent(event);
            }
            break;
        case 7:
            if (Unknown6E54 == 3) {
                Unknown6E60 = 0;
                DelayMusicEvent(event);
            }
            break;
        }
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", DelayMusicEvent__8cBXAudioPi);
#ifdef SKIP_ASM
void cBXAudio::DelayMusicEvent(int* event)
{
    MONITOR_Create(1000, static_cast<tMonitorCallback>(&cBXAudio::MusicEventCallback), 0, *event, 0, 0, 0);
}
#endif

INCLUDE_RODATA("sound/bxaudio", D_0039F118);

INCLUDE_ASM("sound/bxaudio", MusicEventCallback__8cBXAudioP16cMonitorInstance);
#ifdef SKIP_ASM
int cBXAudio::MusicEventCallback(cMonitorInstance* Inst)
{
    switch (Inst->mData1) {
    case 2:
        if (Unknown6E5C != 1 && Unknown6E54 == 0) {
            Unknown6E50 = 0;
            Unknown3704 = 0;
            MUSIC_Event(2);
        }
        break;
    case 3:
        if (Unknown6E60 != 1) {
            Unknown6E50 = 0;
            Unknown3704 = 0;
            Unknown6E54 = 0;
            MUSIC_Event(2);
        }
        break;
    case 4:
        if (Unknown6E5C != 2 && Unknown6E54 == 0) {
            Unknown6E50 = 0;
            Unknown3704 = 0;
            MUSIC_Event(4);
        }
        break;
    case 5:
        if (Unknown6E60 != 2) {
            Unknown6E50 = 0;
            Unknown3704 = 0;
            Unknown6E54 = 0;
            MUSIC_Event(4);
        }
        break;
    case 6:
        if (Unknown6E5C != 3 && Unknown6E54 == 0) {
            Unknown6E50 = 0;
            Unknown3704 = 0;
            MUSIC_Event(6);
        }
        break;
    case 7:
        if (Unknown6E60 != 3) {
            Unknown6E50 = 0;
            Unknown3704 = 0;
            Unknown6E54 = 0;
            MUSIC_Event(6);
        }
        break;
    }
    return 1;
}
#endif

INCLUDE_ASM("sound/bxaudio", EndMusicEvent__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::EndMusicEvent()
{
    if (Unknown6E50 > 0) {
        MUSIC_Event(Unknown6E50 * 2);
        Unknown6E50 = 0;
        Unknown3704 = 0;
        Unknown6E54 = 0;
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", LoadAmbienceNames__8cBXAudioPCc);
#ifdef SKIP_ASM
void cBXAudio::LoadAmbienceNames(const char* path)
{
    char name[0x40];
    FileParser file(path, 0x10);
    if (file.FindSection("GLOBAL")) {
        while (!file.IsEOF()) {
            file.AssignString(file.GetName(), name);
            libc__strcpy_newlib_(Unknown38E0[Unknown38DC++], name);
        }
    }
    gWorldTriggerManager->LoadChantBanks(path);
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0021C5F0__8cBXAudioiii);
#ifdef SKIP_ASM
int cBXAudio::func_0021C5F0(int a, int b, int c)
{
    return a * c / b;
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0021C610__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::func_0021C610(cBoarder* rider)
{
    if (Unknown3844 && mSongInstance && Unknown3700) {
        if (ReplayMode()) {
            return;
        }
        if (rider->Unknown418 < 0 && GetFocusRider(-1) == rider) {
            Unknown6E7C = rider;
            if (Unknown6E50 == 0) {
                Unknown6E84 = 0x7F;
            } else {
                Unknown6E84 = 0x5A;
            }
            startBeatTracking(rider);
            func_002337C8(rider);
        }
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0021C6C0__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_0021C6C0()
{
    Unknown6E7C = 0;
    stopBeatTracking();
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0021C6D0__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_0021C6D0()
{
    if (Unknown3708 != 0) {
        int done = Unknown6E7C->Unknown24 <= 0.0f;
        if (done != 0) {
            func_0021C6C0();
        }
    }
    if (Unknown6E80 == 0) {
        return;
    }
    if (Unknown6E90 != 0 && Unknown6E94 < Unknown6E80->Unknown5820.Unknown74.Unknown14) {
        func_0021C6C0();
        func_0021E248();
        Unknown6E94 = Unknown6E80->Unknown5820.Unknown74.Unknown14;
        Unknown6E88 = 0;
        Unknown6E90 = 0;
        Unknown6E8C = 0;
        Unknown6E80 = 0;
    }
    if (Unknown6E88 != 0 && Unknown6E80->Unknown24 <= 0.0f) {
        func_0021DFE8();
        Unknown6E8C = 0;
        Unknown6E88 = 0;
        Unknown6E80 = 0;
    }
    if (Unknown6E8C != 0 && Unknown6E80->Unknown24 < 2.7f) {
        func_0021C6C0();
        func_0021DDC0();
        Unknown6E8C = 0;
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0021C808__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_0021C808()
{
    SFX_Play2D(0, 0x20);
    Unknown7450 = SFX_Play2D(0, 0);
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0021C868__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_0021C868()
{
    Unknown7450 = SFX_Play2D(0, 1);
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0021C8A8__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_0021C8A8()
{
    Unknown7450 = SFX_Play2D(0, 2);
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0021C8E8__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_0021C8E8()
{
    Unknown7450 = SFX_Play2D(0, 0x32);
}
#endif

void cBXAudio::func_0021C928()
{
}

INCLUDE_ASM("sound/bxaudio", func_0021C930__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_0021C930()
{
    SFX_Play2D(0, 1);
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0021C960__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_0021C960()
{
    func_00212680();
    if (Unknown3714 == 0) {
        Unknown7454 = 1;
        func_00212960();
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0021C9A8__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_0021C9A8()
{
    if (Unknown7450) {
        SNDSYS_entercritical();
        int over = SNDover(Unknown7450) != 0;
        SNDSYS_leavecritical();
        if (!over) {
            BANKMONITOR_StopHandle(Unknown7450, 0.5f, MONITOR_BANK);
        }
        Unknown7450 = 0;
        Unknown7454 = 1;
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", ReadVolumeScaling__8cBXAudioP10FileParserPCcT2);
#ifdef SKIP_ASM
// Reads the volume scale factors (percentages) from a section, then from the named one within it, and applies them.
void cBXAudio::ReadVolumeScaling(FileParser* parser, const char* section, const char* name)
{
    int sfx = -1;
    int music = -1;
    int charSpeech = -1;
    int paSpeech = -1;
    int jukebox = -1;
    int uber = -1;
    int introDuck = -1;
    gSFXScaling = 1.0f;
    gMusicScaling = 1.0f;
    gCharSpchScaling = 1.0f;
    gPASpchScaling = 1.0f;
    gJukeboxScaling = 1.0f;
    gUberScaling = 1.0f;
    gIntroDuckLevel = 0.75f;
    if (parser->FindSection(section)) {
        while (!parser->IsEOF()) {
            parser->GetName();
            parser->AssignInt("SFXLEVEL", &sfx);
            parser->AssignInt("MUSICLEVEL", &music);
            parser->AssignInt("CHARSPCHLEVEL", &charSpeech);
            parser->AssignInt("PASPCHLEVEL", &paSpeech);
            parser->AssignInt("JUKEBOXLEVEL", &jukebox);
            parser->AssignInt("UBERLEVEL", &uber);
            parser->AssignInt("INTRODUCK", &introDuck);
        }
    }
    if (parser->FindSection(name)) {
        while (!parser->IsEOF()) {
            parser->GetName();
            parser->AssignInt("SFXLEVEL", &sfx);
            parser->AssignInt("MUSICLEVEL", &music);
            parser->AssignInt("CHARSPCHLEVEL", &charSpeech);
            parser->AssignInt("PASPCHLEVEL", &paSpeech);
            parser->AssignInt("JUKEBOXLEVEL", &jukebox);
            parser->AssignInt("UBERLEVEL", &uber);
            parser->AssignInt("INTRODUCK", &introDuck);
        }
    }
    if (sfx >= 0 && sfx <= 200) {
        gSFXScaling = sfx / 100.0f;
    }
    if (music >= 0 && music <= 200) {
        gMusicScaling = music / 100.0f;
    }
    if (charSpeech >= 0 && charSpeech <= 200) {
        gCharSpchScaling = charSpeech / 100.0f;
    }
    if (paSpeech >= 0 && paSpeech <= 200) {
        gPASpchScaling = paSpeech / 100.0f;
    }
    if (jukebox >= 0 && jukebox <= 200) {
        gJukeboxScaling = jukebox / 100.0f;
    }
    if (uber >= 0 && uber <= 200) {
        gUberScaling = uber / 100.0f;
    }
    if (introDuck >= 0 && introDuck <= 100) {
        gIntroDuckLevel = introDuck / 100.0f;
    }
    SetCurrVolume(0, GetCurrSetVolume(0));
    SetCurrVolume(1, GetCurrSetVolume(1));
    SetCurrVolume(2, GetCurrSetVolume(2));
    SetCurrVolume(3, GetCurrSetVolume(3));
    SetCurrVolume(4, GetCurrSetVolume(4));
    SetCurrVolume(5, GetCurrSetVolume(5));
    SetCurrVolume(6, GetCurrSetVolume(6));
}
#endif

INCLUDE_ASM("sound/bxaudio", LoadJukeboxNames__8cBXAudioPCc);
#ifdef SKIP_ASM
void cBXAudio::LoadJukeboxNames(const char* path)
{
    char name[0x40];
    FileParser file(path, 0x10);
    if (file.FindSection("GLOBAL")) {
        while (!file.IsEOF()) {
            file.AssignString(file.GetName(), name);
            libc__strcpy_newlib_(Unknown6E9C[Unknown6E98++], name);
        }
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", StartJukebox__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::StartJukebox()
{
    MUSIC_FadeVolume(0, 0.5f);
    STREAM_Create(2, GetCurrAppliedVolumePtr(5), 16, 0x37000);
    STREAM_SetBigFile(2, "data/audio/jukebox.big");
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayJukeboxSong__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::PlayJukeboxSong(int index)
{
    if (index < Unknown6E98) {
        char* name = Unknown6E9C[index];
        if (libc__strcmp(name, "") != 0) {
            STREAM_Queue(2, 2000, name, 0);
        }
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", StopJukeboxSong__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::StopJukeboxSong()
{
    STREAM_Purge(2);
}
#endif

INCLUDE_ASM("sound/bxaudio", IsJukeboxSongDone__8cBXAudio);
#ifdef SKIP_ASM
int cBXAudio::IsJukeboxSongDone()
{
    int result = 0;
    if (STREAM_Requests(2) == 0) {
        result = STREAM_Playing(2) == 0;
    }
    return result;
}
#endif

INCLUDE_ASM("sound/bxaudio", EndJukebox__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::EndJukebox()
{
    STREAM_Destroy(2);
    MUSIC_FadeVolume(0x7F, 0.5f);
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0021D0B0__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::func_0021D0B0(int value)
{
    Unknown7428 = value;
    Unknown7420 = 1;
}
#endif

INCLUDE_ASM("sound/bxaudio", StartTunnelAmbience__8cBXAudio);
#ifdef SKIP_ASM
// Starts the tunnel or river sound that was asked for, once its bank is there.
void cBXAudio::StartTunnelAmbience()
{
    if (Unknown7420 == 0) {
        return;
    }
    int bank;
    if (Unknown7428 == 0) {
        bank = FindBank("|data\\audio\\Tunnel1.bnk");
    } else if (Unknown7428 == 1) {
        bank = FindBank("|data\\audio\\RiverSmall.bnk");
    } else if (Unknown7428 == 2) {
        SFX_Begin(2, 9);
        OPTS_VolControl(GetCurrAppliedVolumePtr(4));
        Unknown7424 = SFX_End();
        Unknown7420 = 0;
        return;
    } else {
        bank = FindBank("|data\\audio\\Tunnel1.bnk");
    }
    if (LoadAmbienceBank(bank) == 1) {
        SFX_Begin(6, 0);
        OPTS_Vol(0x23);
        OPTS_VolControl(GetCurrAppliedVolumePtr(4));
        Unknown7424 = SFX_End();
        Unknown7420 = 0;
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", StopTunnelAmbience__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::StopTunnelAmbience()
{
    if (Unknown7424 >= 0) {
        gpBXAudio->BANKMONITOR_StopHandle(Unknown7424, 2.0f, MONITOR_BANK);
    }
    Unknown7424 = -1;
}
#endif

INCLUDE_ASM("sound/bxaudio", DuckToStream__8cBXAudioif);
#ifdef SKIP_ASM
void cBXAudio::DuckToStream(int mode, float value)
{
    if (mode == 4) {
        if (Unknown7444 != 0) {
            DuckVolume(GetVolumeControl(Unknown743C), 1.0f, 1.0f);
            Unknown7444 = 0;
        }
    } else {
        Unknown7440 = value;
    }
    Unknown743C = mode;
}
#endif

INCLUDE_ASM("sound/bxaudio", BindingsOff__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::BindingsOff(cBoarder* rider)
{
    if (rider->Unknown41C == 1) {
        SFX_Begin(1, 0x51);
        OPTS_Vol(127);
        OPTS_VolControl(GetCurrAppliedVolumePtr(4));
        OPTS_Position(&rider->Position);
        OPTS_Viewport(GetClosestCamera(rider));
        SFX_End();
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", BindingsOn__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::BindingsOn(cBoarder* rider)
{
    if (rider->Unknown41C == 1) {
        SFX_Begin(1, 0x50);
        OPTS_Vol(127);
        OPTS_VolControl(GetCurrAppliedVolumePtr(4));
        OPTS_Position(&rider->Position);
        OPTS_Viewport(GetClosestCamera(rider));
        SFX_End();
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", MaxPowerEvent__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::MaxPowerEvent(cBoarder* rider)
{
    if (ReplayMode() == 0) {
        if (rider->Unknown418 < 0) {
            cBoarder* focus = GetFocusRider(-1);
            if (focus == rider) {
                func_0021C6D0();
                Unknown6E80 = focus;
                Unknown6E94 = focus->Unknown5820.Unknown74.Unknown14;
                MONITOR_Create(500, static_cast<tMonitorCallback>(&cBankSys::Play2DCallback),
                               GetCurrAppliedVolumePtr(4), 0, 0x6B, 0x7F, 0);
                if (Unknown3844 != 0) {
                    if (Unknown6E94 < 6) {
                        Unknown6E88 = 1;
                        Unknown6E8C = 1;
                    }
                    Unknown6E90 = 1;
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0021DDC0__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_0021DDC0()
{
    SFX_Begin(5, 1);
    OPTS_VolControl(GetCurrAppliedVolumePtr(6));
    Unknown7458 = SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0021DFE8__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_0021DFE8()
{
    SNDSYS_entercritical();
    int over = SNDover(Unknown7458) != 0;
    SNDSYS_leavecritical();
    if (!over) {
        BANKMONITOR_StopHandle(Unknown7458, 0.0f, MONITOR_BANK);
    }
    SFX_Begin(5, 2);
    OPTS_VolControl(GetCurrAppliedVolumePtr(6));
    SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0021E248__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_0021E248()
{
    SNDSYS_entercritical();
    int over = SNDover(Unknown7458) != 0;
    SNDSYS_leavecritical();
    if (!over) {
        BANKMONITOR_StopHandle(Unknown7458, 0.0f, MONITOR_BANK);
    }
    SFX_Begin(5, 0);
    OPTS_VolControl(GetCurrAppliedVolumePtr(6));
    SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", DelayMonitorTriggers__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::DelayMonitorTriggers()
{
    MONITOR_Create(250, static_cast<tMonitorCallback>(&cBXAudio::HandleDelayMonitorTriggers), 0, 0, 0, 0, 0);
}
#endif

INCLUDE_ASM("sound/bxaudio", HandleDelayMonitorTriggers__8cBXAudioP16cMonitorInstance);
#ifdef SKIP_ASM
int cBXAudio::HandleDelayMonitorTriggers(cMonitorInstance* Inst)
{
    gWorldTriggerManager->MonitorTriggers(true, false);
    return 1;
}
#endif

INCLUDE_ASM("sound/bxaudio", PauseMusicAndSounds__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PauseMusicAndSounds()
{
    ClearAndPurge(0);
    PauseAudio();
}
#endif

INCLUDE_ASM("sound/bxaudio", ResumeMusicAndSounds__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::ResumeMusicAndSounds()
{
    ResumeAudio();
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0021E528__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::func_0021E528(cBoarder* rider)
{
    if (rider == GetFocusRider(rider->Unknown38)) {
        gpBXAudio->CROWD_PlayTrick(2, ReplayMode() ? 0 : rider->Unknown38);
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", _GLOBAL_$I$interpolateSoundCurve__Fii);

INCLUDE_ASM("sound/bxaudio", func_0021E640__8cBXAudio);

INCLUDE_ASM("sound/bxaudio", func_0021E648__8cBXAudioi);

INCLUDE_ASM("sound/bxaudio", func_0021E650__8cBXAudioi);

INCLUDE_ASM("sound/bxaudio", func_0021E660__8cBXAudio);

INCLUDE_ASM("sound/bxaudio", SetRailSurface__8cBXAudioi);

INCLUDE_ASM("sound/bxaudio", GetAudioUpdateState__8cBXAudio);

INCLUDE_ASM("sound/bxaudio", GetAudioMode__8cBXAudio);

INCLUDE_ASM("sound/bxaudio", func_0021E688__8cBXAudio);

INCLUDE_ASM("sound/bxaudio", func_0021E690__8cBXAudio);

INCLUDE_ASM("sound/bxaudio", GetSpeechAmount__8cBXAudio);

INCLUDE_ASM("sound/bxaudio", GetPreset__8cBXAudio);

INCLUDE_ASM("sound/bxaudio", SndRand__8cBXAudio);

INCLUDE_ASM("sound/bxaudio", EnableScriptEvents__8cBXAudioi);

INCLUDE_RODATA("sound/bxaudio", D_0039F1F8);

INCLUDE_RODATA("sound/bxaudio", _vt$8cBXAudio);

INCLUDE_ASM("sound/bxaudio", __tf8cBXAudio);

INCLUDE_ASM("sound/bxaudio", _$_15tAudioUnknown50);

INCLUDE_ASM("sound/bxaudio", func_0021E788);

INCLUDE_ASM("sound/bxaudio", SetPitchBend__20cBankMonitorInstancei);

INCLUDE_ASM("sound/bxaudio", func_0021E820__FPv);
#ifdef SKIP_ASM
// Gives a block back to the game's pool when it lies inside it, otherwise to REAL (a copy of operator delete).
void func_0021E820(void* block)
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

INCLUDE_ASM("sound/bxaudio", func_0021E860__FPv);
#ifdef SKIP_ASM
// Gives a block back to the game's pool when it lies inside it, otherwise to REAL (a copy of operator delete).
void func_0021E860(void* block)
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

// The unit's .data, at the end of the file (doc/data_sections.md).
#include "sound/bxaudio.h"

extern const char D_0039E988[];
extern const char D_0039E9A0[];
extern const char D_0039E9B8[];
extern const char D_0039E9D8[];
extern const char D_0039E9F0[];
extern const char D_0039EA08[];
extern const char D_0039EA20[];
cBXAudio* gpBXAudio = 0;
float gSFXScaling = 1.0f;
float gMusicScaling = 1.0f;
float gCharSpchScaling = 1.0f;
float gPASpchScaling = 1.0f;
float gJukeboxScaling = 1.0f;
float gUberScaling = 1.0f;
float gIntroDuckLevel = 0.75f;
const char* kpAudioConfigFilename = D_0039E988;
const char* kpSoundBankConfigFilename = D_0039E9A0;
const char* kpTrackAmbienceFilename = D_0039E9B8;
const char* kpBoardSoundFilename = D_0039E9D8;
const char* kpCrowdConfigFilename = D_0039E9F0;
const char* kpChantConfigFilename = D_0039EA08;
const char* kpJukeboxConfigFilename = D_0039EA20;
int gWindFadesMusic = 0;
int gWindFadedMusic = 0;
// The curves of interpolateSoundCurve.
tSoundCurve kSoundCurves[8] = {
    { { 100, 300, 800, 1200 }, { 22, 60, 100, 127 } },
    { { 100, 300, 800, 2000 }, { 11, 30, 60, 120 } },
    { { 200, 400, 550, 800 }, { 33, 70, 100, 127 } },
    { { 100, 1000, 2000, 4000 }, { 20, 70, 100, 127 } },
    { { 500, 1000, 1500, 2000 }, { 0, 10, 20, 40 } },
    { { 10, 60, 200, 300 }, { 0, 127, 100, 0 } },
    { { 10, 30, 500, 900 }, { 0, 30, 80, 127 } },
    { { 100, 800, 1200, 1600 }, { 80, 90, 105, 127 } }
};
int gLastPunchSoundTick = 0;
