// Descriptive file name (the real one isn't known).
#include "common.h"
#include "bx/core/hashname.h"
#include "gamevecdelete.h"
#include "gamedelete.h"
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

// Descriptive names, after what plays them: the sounds of the front end's main bank. A race loads another main bank, so
// the same number is another sound there.
enum tFrontEndBankSound {
    kFrontEndSound_TitleTransition = 0,
    kFrontEndSound_CharacterTransition = 1,
    kFrontEndSound_VenueTransition = 2,
    kFrontEndSound_CharacterMove = 0x10,
    kFrontEndSound_Move = 0x11,
    kFrontEndSound_LetterMove = 0x12,
    kFrontEndSound_PanelClose = 0x20,
    kFrontEndSound_PanelOpen = 0x21,
    kFrontEndSound_Back = 0x30,
    kFrontEndSound_Refused = 0x31,
    kFrontEndSound_Select = 0x32,
    kFrontEndSound_VoiceSample = 0x40
};

// Descriptive names, after what plays them: the sounds of the Tricky bank.
enum tUberSound { kUberSound_Landed = 0, kUberSound_Ending = 1, kUberSound_Expired = 2 };

// Descriptive names, after what plays them: the sounds of the loading screens' bank.
enum tLoadingSound { kLoadingSound_Course = 0, kLoadingSound_FrontEnd = 1, kLoadingSound_TextTyping = 16 };

// Descriptive name: the steps that a sound setting has in the menus.
enum { VOLUME_STEPS = 11 };

// Descriptive name: how far away, in metres, a camera hears the riders.
static const float kRiderSoundRadius = 40.0f;

// Descriptive name: how long the same rider or object makes no second sound, in hundredths of a second.
enum { SOUND_REPEAT_DELAY = 50 };

#ifdef SKIP_ASM
// The colours come first, for the match.
#include "ui/overlaycolours.h"
#include "ui/overlaydefaults.h"
#include "sound/ssxSpeech.h"
#include "util/loadstep.h"
#endif

// The volume controls' scale factors.
extern float gSFXScaling;
extern float gCharSpchScaling;
extern float gPASpchScaling;
// Descriptive name: Scales the volume of the jukebox.
extern float gJukeboxScaling;
// Descriptive name: Scales the volume that the sound settings call uber.
extern float gUberScaling;
// Descriptive name: the path of the sound levels' .INF file.
extern const char* kpAudioConfigFilename;
extern const char* kpSoundBankConfigFilename;
// Descriptive name: Set while the wind of a long jump fades the music.
extern int gWindFadesMusic;
// Descriptive name: the application tick of the last punch sound.
extern int gLastPunchSoundTick;
// Descriptive name: The level the music goes down to during the introduction.
extern float gIntroDuckLevel;
// The board sound's language, as data/config/snow.inf explains it: a small assembler with one value and a stack.
// The instructions and game values have the file's words.
enum tBoardOp {
    BOARD_OP_LOAD, BOARD_OP_LOAD_CONST, BOARD_OP_MAP, BOARD_OP_SQUARE, BOARD_OP_SQRT, BOARD_OP_LOG, BOARD_OP_ADD,
    BOARD_OP_SUB, BOARD_OP_MUL, BOARD_OP_DIV, BOARD_OP_NEG, BOARD_OP_ABS, BOARD_OP_BOUND, BOARD_OP_PUSH,
    BOARD_OP_POP, BOARD_OP_SADD, BOARD_OP_SSUB, BOARD_OP_SMUL, BOARD_OP_SDIV, BOARD_OP_ASSIGN_VOL,
    BOARD_OP_ASSIGN_BEND, BOARD_OP_END = 0x7F
};
enum tBoardInput {
    BOARD_INPUT_SLIP, BOARD_INPUT_DIG, BOARD_INPUT_LEAN, BOARD_INPUT_BOARD, BOARD_INPUT_BEND
};
// The surfaces that snow.inf has sections for, in the order of the programs.
enum tSoundSurface {
    SOUND_SURFACE_PACK, SOUND_SURFACE_POWDER, SOUND_SURFACE_LOOSE, SOUND_SURFACE_ICE, SOUND_SURFACE_METAL,
    SOUND_SURFACE_WOOD, SOUND_SURFACE_RAIL, SOUND_SURFACE_ROCK, SOUND_SURFACE_GLASS, SOUND_SURFACE_CHUTE
};

// Descriptive name: compiles the surface's section for a sound into the byte program that RunBoardProgram runs.
tBoardProg* CompileBoardProgram(tBoardProg* program, FileParser* file, const char* surface,
    const char* sound);
// Descriptive name: the size of the rider's speed along their slip direction, as a whole number.
int GetSlipSpeed(cBoarder* rider);
// Descriptive name: runs a surface's sound program for the rider and gives the volume and the bend.
void RunBoardProgram(tBoardProg* program, cBoarder* rider, int* vol, int* pitch);

// Descriptive name: frees the sound programs of the boards.
static inline void freeBoardPrograms(cBXAudio* audio)
{
    for (int i = 0; i < 10; i++) {
        audio->GlidePrograms[i].Free();
        audio->AIGlidePrograms[i].Free();
        audio->CarvePrograms[i].Free();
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
// Descriptive names, after what uses them: the curves of kSoundCurves. They turn a speed into a volume or a bend.
enum tSoundCurveId {
    kSoundCurve_PlayerLand = 0,
    kSoundCurve_AILand = 1,
    kSoundCurve_Collision = 2,
    kSoundCurve_RiderHit = 3,
    kSoundCurve_ChatterVolume = 5,
    kSoundCurve_ChatterBend = 6,
    kSoundCurve_Wipeout = 7
};

// Descriptive name: The curves that turn a value into a volume.
extern tSoundCurve kSoundCurves[];

INCLUDE_RODATA("sound/bxaudio", D_0039E960);

INCLUDE_RODATA("sound/bxaudio", D_0039E970);

cBXAudio* gpBXAudio = 0;
float gSFXScaling = 1.0f;
float gMusicScaling = 1.0f;
float gCharSpchScaling = 1.0f;
float gPASpchScaling = 1.0f;
float gJukeboxScaling = 1.0f;
float gUberScaling = 1.0f;
float gIntroDuckLevel = 0.75f;
const char* kpAudioConfigFilename = "data/config/audio.inf";
const char* kpSoundBankConfigFilename = "data/config/banks.inf";
const char* kpTrackAmbienceFilename = "data/config/intromus.inf";
const char* kpBoardSoundFilename = "data/config/snow.inf";
const char* kpCrowdConfigFilename = "data/config/crowd.inf";
const char* kpChantConfigFilename = "data/config/chant.inf";
const char* kpJukeboxConfigFilename = "data/config/jukebox.inf";

INCLUDE_ASM("sound/bxaudio", interpolateSoundCurve__Fii);

#ifdef SKIP_ASM
// Descriptive name: a sound curve's output for an input, interpolated between its four points and held at the ends.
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

INCLUDE_ASM("sound/bxaudio", StreamToDuckVolumeControl__Fi);
#ifdef SKIP_ASM
// What everything else is ducked for while the stream plays (SSX 3's name).
int StreamToDuckVolumeControl(int stream)
{
    int duck = DUCK_FOR_NOTHING;
    switch (stream) {
    case SOUND_STREAM_NARRATOR:
        duck = DUCK_FOR_PA;
        break;
    case 1: // no stream is made with this number
        duck = DUCK_FOR_PA;
        break;
    case SOUND_STREAM_AMBIENCE:
        duck = DUCK_FOR_MUSIC;
        break;
    case SOUND_STREAM_CHARACTER:
        duck = DUCK_FOR_CHARACTER;
        break;
    }
    return duck;
}
#endif

INCLUDE_ASM("sound/bxaudio", SSXAUDIO_Init__Fi);
#ifdef SKIP_ASM
void SSXAUDIO_Init(int mode)
{
    if (!gpBXAudio) {
        gpBXAudio = new ("BXAudioSystem", MEMF_ZERO | MEMF_CLASSALIGN)
            cBXAudio(SOUND_BANK_COUNT, SOUND_STREAM_COUNT, static_cast<eSOUNDDEF_MODE>(mode));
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
// Descriptive name: the path of the jukebox's .INF file.
extern const char* kpJukeboxConfigFilename;

cBXAudio::cBXAudio(int MaxBanks, int numStreams, eSOUNDDEF_MODE audioMode)
    : cController(MaxBanks, numStreams, audioMode),
      mAudioPaused(0),
      Unknown3840(1),
      mArcadeSFX(kArcadeSFXOn),
      mWindPlaying(0),
      mDucking(0),
      mDuckCurValue(1.0f),
      AmbienceMem(0),
      mPlayHistory(80),
      mAudioUpdateState(0),
      mTurboRef(0),
      MusicSection(0),
      ScriptSpeechReady(0),
      SpeechAmountLimit(10),
      MaxPowerRider(0),
      NumJukeboxSongs(0),
      TunnelSoundRequested(0),
      TunnelSoundHandle(-1),
      PointsCountHandle(0),
      CharacterMoveHandle(0),
      FrontEndMoveHandle(0),
      PanelSoundHandle(0),
      mDuckStream(SOUND_STREAM_NONE),
      mDuckScale(1.0f),
      mStreamIsDucked(0),
      AmbiencePlaying(0),
      LoadingSoundHandle(0),
      TransitionSoundHandle(0),
      PanelOpenWanted(0),
      NarratorHandles(0),
      NarratorSentences(0),
      NumNarratorSentences(0),
      LinesSaid(0),
      ScriptEventsOn(0),
      ScriptHandles(0)
{
    for (int i = 0; i < keVolumeControl_Num; i++) {
        mDuckLevel[i] = 1.0f;
    }
    SetCurrVolume(keVolumeControl_Master, 10.0f / VOLUME_STEPS);
    mAudioMode = audioMode;
    mPreset = kSoundPreset_TastyMix;
    SetPreset(kSoundPreset_TastyMix);
    LoadJukeboxNames(kpJukeboxConfigFilename);
    SetCurrVolume(keVolumeControl_Jukebox, 1.0f);
    SetCurrVolume(keVolumeControl_Uber, 1.0f);
    for (int i = 0; i < 4; i++) {
        NumCheckpoints[i] = 0;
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
    int beats = song->mBeatsPerPhrase;
    int bank = song->mBank;
    int level = song->mAsyncLevel;
    if (*beatIndex >= beats) {
        if (!BeatTracking) {
            *beatIndex = 0;
        } else if (BeatRestart || gWindFadesMusic) {
            *beatIndex = 0;
            BeatRestart = 0;
        } else {
            StopUberBeat();
        }
    }
    if (*beatIndex < beats) {
        int beat = *beatIndex;
        while (beat < 0) {
            beat += beats;
        }
        float scale = 1.0f; // never anything else
        SFX_Begin(bank, phraseStart + beat);
        if (BeatTracking) {
            OPTS_Vol(UberBeatVolume);
        }
        OPTS_VolControl(&BeatVolume);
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
    cGame* game = cAppMan::TheAppMan->Game;
    if (game == 0) {
        return 1.0f;
    }
    t3Vector pos = asVector3(game->getView(instance->mViewport)->View.Matrix *
                             t4Vector(asVector3(static_cast<const t4Vector&>(*instance->mPosition)), 1.0f));
    pos.Vector.Z += -100.0f;
    pos.Vector.Y += 25.0f;
    pos *= 0.01f;
    if (gGameData.Options.Settings.SoundMode == 0) {
        opts->azimuth = 0;
        opts->elevation = 0;
    } else {
        opts->azimuth = EA::Math::floatToInt(EA::Math::fATan2(pos.Vector.X, pos.Vector.Z) * (32768.0f / EA::Math::kPi));
        opts->elevation = static_cast<int>(
            EA::Math::fATan2(pos.Vector.Y, EA::Math::fSqrt(pos.Vector.X * pos.Vector.X + pos.Vector.Z * pos.Vector.Z)) *
            (32768.0f / EA::Math::kPi));
    }
    return pos.Vector.X * pos.Vector.X + pos.Vector.Y * pos.Vector.Y + pos.Vector.Z * pos.Vector.Z;
}
#endif

INCLUDE_ASM("sound/bxaudio", GetCrowdTrickLevel__8cBXAudioiPiT2);
#ifdef SKIP_ASM
int cBXAudio::GetCrowdTrickLevel(int viewport, int* pitch, int* volume)
{
    int level = keCrowdIntensity_Num;
    cBoarder* rider = GetFocusRider(viewport);
    float power = rider->RiderMetrix.getCurTrickPower();
    if (rider->AirPredictor.AirTimeLeft <= 2.0f && 0.0f < power) {
        if (power < 0.25f) {
            level = keCrowdIntensity_Low;
        } else if (power < 0.5f) {
            level = keCrowdIntensity_Medium;
        } else {
            level = keCrowdIntensity_High;
        }
    }
    return level;
}
#endif

INCLUDE_ASM("sound/bxaudio", SFX_Play2D__8cBXAudioii);
#ifdef SKIP_ASM
int cBXAudio::SFX_Play2D(int Bank, int Patch)
{
    SFX_Begin(Bank, Patch);
    OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_SFX));
    return SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", GetFocusRider__8cBXAudioi);
#ifdef SKIP_ASM
cBoarder* cBXAudio::GetFocusRider(int viewport)
{
    int replay = ReplayMode();
    if (replay || viewport == -1) {
        for (int i = 0; i < cAppMan::TheAppMan->getGame()->AI->NumberOfRidersAllocated; i++) {
            if (replay) {
                cGame* game = cAppMan::TheAppMan->Game;
                if (game->Replay->isCameraTarget(game->getRider(i))) {
                    return cAppMan::TheAppMan->Game->getRider(i);
                }
            } else if (cAppMan::TheAppMan->Game->isFocusRider(i)) {
                return cAppMan::TheAppMan->Game->getRider(i);
            }
        }
    } else {
        return reinterpret_cast<cBoarder*>(cAppMan::TheAppMan->Game->getView(viewport)->Boarder);
    }
    return cAppMan::TheAppMan->Game->getRider(0);
}
#endif

INCLUDE_ASM("sound/bxaudio", UpdateAudio__8cBXAudioif);
#ifdef SKIP_ASM
// The audio system's update: the ducking for a playing stream, the tunnel and wind sounds, then the state's own work.
void cBXAudio::UpdateAudio(int inGame, float seconds)
{
    Update(seconds);
    if (!inGame) {
        return;
    }
    if (mDuckStream != SOUND_STREAM_NONE) {
        if (STREAM_Playing(mDuckStream)) {
            if (!mStreamIsDucked) {
                DuckVolume(StreamToDuckVolumeControl(mDuckStream), mDuckScale, 1.0f);
                mStreamIsDucked = 1;
            }
        } else if (mStreamIsDucked) {
            DuckVolume(StreamToDuckVolumeControl(mDuckStream), 1.0f, 1.0f);
            mStreamIsDucked = 0;
        }
    }
    UpdateDuck();
    if (!cAppMan::TheAppMan->Game) {
        return;
    }
    UpdateJumpFade();
    UpdateUberBeat();
    StartTunnelAmbience();
    switch (mAudioUpdateState) {
    case MUSIC_UPDATE:
        DuckToStream(SOUND_STREAM_NARRATOR, gIntroDuckLevel);
        if (STREAM_Requests(SOUND_STREAM_AMBIENCE) < 4) {
            SetAudioUpdateState(PREGAME_UPDATE);
        }
        break;
    case PREGAME_UPDATE:
    case PRERACE_UPDATE:
        if (STREAM_Requests(SOUND_STREAM_AMBIENCE) < 2) {
            int piece = (SndRand() & 0x7FFF) * 8 / 0x7FFF + 8;
            if (gGameData.Roster.Course == kVenueUntracked || gGameData.Roster.Course == kVenueMesablanca ||
                gGameData.Roster.Course == kVenueTokyoMegaplex || gGameData.Roster.Course == kVenueAlaska) {
                piece = NextAmbiencePiece++;
                if (NextAmbiencePiece >= 16) {
                    NextAmbiencePiece = 8;
                }
            }
            STREAM_Queue(SOUND_STREAM_AMBIENCE, 0, piece, 0);
        }
        break;
    case PRECOUNT_UPDATE:
        break;
    case INGAME_UPDATE: {
        // The music follows the rider's place in the race, or the boost bar if they ride alone.
        int numRiders = cAppMan::TheAppMan->getGame()->AI->NumberOfRidersAllocated;
        if (numRiders >= 2) {
            int level = 99 - (GetFocusRider(-1)->RaceRanking - 1) * 99 / (numRiders - 1);
            level = SNDOPTS_MAX(SNDOPTS_MIN(level, 99), 0);
            SetControl(level);
        } else if (gGameData.Roster.Course != kVenueTrickTutorial) {
            float boost = GetFocusRider(-1)->BoostPowerBar * 1.5f;
            float level = SNDOPTS_FMAX(SNDOPTS_MIN(boost, 1.0f), 0.0f);
            SetControl(EA::Math::floatToInt(level * 99.0f));
        }
        PlayHistoryUpdate();
        break;
    }
    }
}
#endif

// Descriptive name: loads the sound bank that the entry `key` of the bank list names, if the entry just read, id, is
// that one. The loads of a race and of the front end use it 8 times.
#define LOAD_LISTED_BANK(banks, id, key, base, name, file, bank) \
    if (!stricmp_(id, key)) { \
        banks.AssignString(key, name); \
        sprintf(file, "%s%s", base, name); \
        BANK_SyncLoad(bank, file, 0); \
    }

INCLUDE_ASM("sound/bxaudio", FrontEndLoad__8cBXAudioi);
#ifdef SKIP_ASM
// Sets the front end's sound up: its volume levels, the banks its section of the bank list names (the characters'
// lines of set soundSet, 0 or 1, too) and the speech channel.
void cBXAudio::FrontEndLoad(int soundSet)
{
    if (ScriptSpeechReady) {
        PurgeScriptSpeech();
    }
    FileParser levels(kpAudioConfigFilename, MEMF_FROMTOP);
    ReadVolumeScaling(&levels, "FELEVELSCALING", "FE");
    Unknown6E4C = -1;
    BeatVolume = *GetCurrAppliedVolumePtr(keVolumeControl_Music);
    SetAudioUpdateState(FE_UPDATE);

    FileParser banks(kpSoundBankConfigFilename, MEMF_FROMTOP);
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
        sprintf(key, "CHARSPCH%d", soundSet);
        libc__strcpy_newlib_(base, path);
        while (!banks.IsEOF()) {
            char* id = banks.GetName();
            banks.AssignString("BASEPATH", base);
            LOAD_LISTED_BANK(banks, id, "MAIN", base, name, file, SOUND_BANK_MAIN)
            else LOAD_LISTED_BANK(banks, id, key, base, name, file, SOUND_BANK_CHARACTER)
        }
    }
    SPEECH_Init();
    SPEECH_CreateChannel(SPEECH_NARRATOR, SOUND_STREAM_NARRATOR, "FE", GetCurrAppliedVolumePtr(keVolumeControl_PA), -1);
    SPEECH_SetSync(SPEECH_NARRATOR, 0);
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
    LinesSaid = 0;
    ScriptEventsOn = 0;
    DuckToStream(SOUND_STREAM_NONE, 1.0f);
    ResumeAudio();
    if (mAudioMode == keSOUNDDEF_MODE_DTS) {
        MUSIC_Play("QUADMENU", SOUND_BANK_MENU_MUSIC, GetCurrAppliedVolumePtr(keVolumeControl_Music));
    } else {
        MUSIC_Play("MENU", SOUND_BANK_MENU_MUSIC, GetCurrAppliedVolumePtr(keVolumeControl_Music));
    }
    sendUrgentEvent(MUSIC_TITLE);
    MUSIC_Pause();
    SpeechAmountLimit = 10;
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

INCLUDE_ASM("sound/bxaudio", isNarratorDone__8cBXAudio);
#ifdef SKIP_ASM
int cBXAudio::isNarratorDone()
{
    return STREAM_Requests(SOUND_STREAM_NARRATOR) == 0;
}
#endif

INCLUDE_ASM("sound/bxaudio", StopMusicAndSpeech__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::StopMusicAndSpeech()
{
    MUSIC_Pause();
    ASYNCSYS_CancelAll();
    ClearAndPurge(SPEECH_NARRATOR);
    LinesSaid = 0;
    ScriptEventsOn = 1;
}
#endif

INCLUDE_ASM("sound/bxaudio", FrontEndPurge__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::FrontEndPurge()
{
    SPEECH_Deinit();
    MUSIC_Stop();
    SetAudioUpdateState(DEFAULT_UPDATE);
    ASYNCSYS_CancelAll();
    ASYNCSYS_DeInit();
    MONITOR_DestroyAll();
    BANKMONITOR_DestroyAll();
    for (int bank = 0; bank < SOUND_BANK_COUNT; bank++) {
        if (bank != SOUND_BANK_LOADING) {
            BANK_UnLoad(bank);
        }
    }
    if (ScriptSpeechReady) {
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
        SFX_Begin(SOUND_BANK_MAIN, kRaceSound_Wind);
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
// The sound of the surface that the rider is on, a tSoundSurface. The surfaces 6, 7, 8, 11 and 20 have no name.
int cBXAudio::Surface(cBoarder* rider)
{
    int surface;
    if (rider->MotionState == MS_Railslide) {
        surface = RailSurface;
    } else {
        surface = rider->SurfaceType;
    }
    switch (surface) {
    case eST_Reset:
    case eST_Snow_Powder:
    case eST_Snow_DeepPowder:
        return SOUND_SURFACE_POWDER;
    case eST_Undefined:
    case eST_Snow_Packed:
    case 7:
    case 8:
    case 20:
        return SOUND_SURFACE_PACK;
    case eST_Snow_Loose:
        return SOUND_SURFACE_LOOSE;
    case eST_Ice_Surface:
    case 6:
        return SOUND_SURFACE_ICE;
    case eST_Rock_Surface:
    case eST_Rock_WipeOut:
    case 11:
        return SOUND_SURFACE_ROCK;
    case eST_Wood_Surface:
        return SOUND_SURFACE_WOOD;
    case eST_Metal_Surface:
        return SOUND_SURFACE_METAL;
    case eST_Glass_Surface:
        return SOUND_SURFACE_GLASS;
    case eST_Chute:
    case eST_Chute_Plain:
        return SOUND_SURFACE_CHUTE;
    }
    return SOUND_SURFACE_PACK;
}
#endif

INCLUDE_ASM("sound/bxaudio", SetAudioUpdateState__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::SetAudioUpdateState(int state)
{
    if (mAudioUpdateState != state) {
        mAudioUpdateState = state;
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
    if (cAppMan::TheAppMan->Game == 0) {
        return 0;
    }
    if (rider->Driver == kDriver_Player) {
        return rider->ViewIndex;
    }
    if (GetNumViews() == 1) {
        return 0;
    }
    return GetClosestCamera(const_cast<t4vect*>(static_cast<const t4vect*>(&rider->Position)));
}
#endif

#ifdef SKIP_ASM
#endif

INCLUDE_ASM("sound/bxaudio", BeginChatter__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::BeginChatter(cBoarder* rider)
{
    if (rider->Driver == kDriver_Player) {
        SFX_Begin(SOUND_BANK_BOARD, 0);
        OPTS_Vol(0);
        OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_SFX));
        OPTS_Position(&rider->Position);
        OPTS_Callback(reinterpret_cast<tSndPlayCallback>(&cBXAudio::HandleChatter));
        OPTS_Ptr(rider);
        OPTS_Viewport(GetClosestCamera(rider));
        OPTS_Radius(kRiderSoundRadius, -1.0f);
        OPTS_CloseOnEnd(false);
        SFX_End();
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", BeginGlide__8cBXAudioP8cBoarderi);
#ifdef SKIP_ASM
void cBXAudio::BeginGlide(cBoarder* rider, int surface)
{
    if (rider->Driver == kDriver_Player) {
        SFX_Begin(SOUND_BANK_BOARD, surface * kBoardSoundsPerSurface + kBoardSound_PlayerGlide);
        OPTS_Vol(0);
        OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_SFX));
        OPTS_Position(&rider->Position);
        OPTS_Callback(reinterpret_cast<tSndPlayCallback>(&cBXAudio::HandleGlide));
        OPTS_Ptr(rider);
        OPTS_Viewport(GetClosestCamera(rider));
        OPTS_CloseOnEnd(false);
        OPTS_Radius(kRiderSoundRadius, -1.0f);
        SFX_End();
    } else {
        SFX_Begin(SOUND_BANK_BOARD, surface * kBoardSoundsPerSurface + kBoardSound_AIGlide);
        OPTS_Vol(0);
        OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_SFX));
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
    if (rider->Driver == kDriver_Player) {
        SFX_Begin(SOUND_BANK_BOARD, surface * kBoardSoundsPerSurface + kBoardSound_Carve);
        OPTS_Vol(0);
        OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_SFX));
        OPTS_Position(&rider->Position);
        OPTS_Callback(reinterpret_cast<tSndPlayCallback>(&cBXAudio::HandleCarve));
        OPTS_CloseOnEnd(false);
        OPTS_Ptr(rider);
        OPTS_Viewport(GetClosestCamera(rider));
        OPTS_Radius(kRiderSoundRadius, -1.0f);
        SFX_End();
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", BeginAllRiderSound__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::BeginAllRiderSound()
{
    StopAllRiderSounds();
    for (int i = 0; i < cAppMan::TheAppMan->getGame()->AI->NumberOfRidersAllocated; i++) {
        BeginRiderSound(cAppMan::TheAppMan->Game->getRider(i));
    }
    mWindVolume = 0.0f;
}
#endif

INCLUDE_ASM("sound/bxaudio", BeginRiderSound__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::BeginRiderSound(cBoarder* rider)
{
    int state = rider->MotionState;
    int surface = Surface(rider);
    rider->SoundMotionState = state;
    rider->Unknown78C = state;
    rider->GlideSurface = surface;
    rider->CarveSurface = surface;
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
    UberEndingPending = 0;
    UberExpirePending = 0;
    UberLandedPending = 0;
    MaxPowerRider = 0;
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
// Descriptive name: the path of the board sound programs' .inf file.
extern const char* kpBoardSoundFilename;

// Loads the programs of the glide, AI glide and carve sounds for each of the ten surfaces.
void cBXAudio::LoadBoardPrograms()
{
    FileParser file(kpBoardSoundFilename, MEMF_FROMTOP);
    freeBoardPrograms(this);
    CompileBoardProgram(&GlidePrograms[SOUND_SURFACE_PACK], &file, "PACK", "GLIDE");
    CompileBoardProgram(&GlidePrograms[SOUND_SURFACE_POWDER], &file, "POWDER", "GLIDE");
    CompileBoardProgram(&GlidePrograms[SOUND_SURFACE_LOOSE], &file, "LOOSE", "GLIDE");
    CompileBoardProgram(&GlidePrograms[SOUND_SURFACE_ICE], &file, "ICE", "GLIDE");
    CompileBoardProgram(&GlidePrograms[SOUND_SURFACE_METAL], &file, "METAL", "GLIDE");
    CompileBoardProgram(&GlidePrograms[SOUND_SURFACE_WOOD], &file, "WOOD", "GLIDE");
    CompileBoardProgram(&GlidePrograms[SOUND_SURFACE_RAIL], &file, "RAIL", "GLIDE");
    CompileBoardProgram(&GlidePrograms[SOUND_SURFACE_ROCK], &file, "ROCK", "GLIDE");
    CompileBoardProgram(&GlidePrograms[SOUND_SURFACE_GLASS], &file, "GLASS", "GLIDE");
    CompileBoardProgram(&GlidePrograms[SOUND_SURFACE_CHUTE], &file, "CHUTE", "GLIDE");
    CompileBoardProgram(&AIGlidePrograms[SOUND_SURFACE_PACK], &file, "PACK", "AIGLIDE");
    CompileBoardProgram(&AIGlidePrograms[SOUND_SURFACE_POWDER], &file, "POWDER", "AIGLIDE");
    CompileBoardProgram(&AIGlidePrograms[SOUND_SURFACE_LOOSE], &file, "LOOSE", "AIGLIDE");
    CompileBoardProgram(&AIGlidePrograms[SOUND_SURFACE_ICE], &file, "ICE", "AIGLIDE");
    CompileBoardProgram(&AIGlidePrograms[SOUND_SURFACE_METAL], &file, "METAL", "AIGLIDE");
    CompileBoardProgram(&AIGlidePrograms[SOUND_SURFACE_WOOD], &file, "WOOD", "AIGLIDE");
    CompileBoardProgram(&AIGlidePrograms[SOUND_SURFACE_RAIL], &file, "RAIL", "AIGLIDE");
    CompileBoardProgram(&AIGlidePrograms[SOUND_SURFACE_ROCK], &file, "ROCK", "AIGLIDE");
    CompileBoardProgram(&AIGlidePrograms[SOUND_SURFACE_GLASS], &file, "GLASS", "AIGLIDE");
    CompileBoardProgram(&AIGlidePrograms[SOUND_SURFACE_CHUTE], &file, "CHUTE", "AIGLIDE");
    CompileBoardProgram(&CarvePrograms[SOUND_SURFACE_PACK], &file, "PACK", "CARVE");
    CompileBoardProgram(&CarvePrograms[SOUND_SURFACE_POWDER], &file, "POWDER", "CARVE");
    CompileBoardProgram(&CarvePrograms[SOUND_SURFACE_LOOSE], &file, "LOOSE", "CARVE");
    CompileBoardProgram(&CarvePrograms[SOUND_SURFACE_ICE], &file, "ICE", "CARVE");
    CompileBoardProgram(&CarvePrograms[SOUND_SURFACE_METAL], &file, "METAL", "CARVE");
    CompileBoardProgram(&CarvePrograms[SOUND_SURFACE_WOOD], &file, "WOOD", "CARVE");
    CompileBoardProgram(&CarvePrograms[SOUND_SURFACE_RAIL], &file, "RAIL", "CARVE");
    CompileBoardProgram(&CarvePrograms[SOUND_SURFACE_ROCK], &file, "ROCK", "CARVE");
    CompileBoardProgram(&CarvePrograms[SOUND_SURFACE_GLASS], &file, "GLASS", "CARVE");
    CompileBoardProgram(&CarvePrograms[SOUND_SURFACE_CHUTE], &file, "CHUTE", "CARVE");
}
#endif

INCLUDE_ASM("sound/bxaudio", InGameLoad__8cBXAudio);
#ifdef SKIP_ASM
// Does not match yet, see doc/problematic_functions.md
// Descriptive name: the path of the crowd sounds' .INF file, as SSX 3's kpCrowdConfigFilename.
extern const char* kpCrowdConfigFilename;
// Descriptive name: The path of the crowd chants' .INF file.
extern const char* kpChantConfigFilename;

// Descriptive name: a letter in upper case.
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
    if (ScriptSpeechReady) {
        PurgeScriptSpeech();
    }
    char track[0x40];
    libc__strcpy_newlib_(track,
        getModelEntryName(&cAppMan::TheAppMan->ModelNames, cAppMan::TheAppMan->Game->CourseIndex));
    int i;
    for (i = 0; track[i]; i++) {
        track[i] = toUpper(track[i]);
    }
    markLoadStep("InGameLoadStart");
    FileParser levels(kpAudioConfigFilename, MEMF_FROMTOP);
    ReadVolumeScaling(&levels, "IGLEVELSCALING", track);
    i = 5; // set before these calls, as in the original
    MenuSoundHandle = -1;
    ClearBankUse();
    markLoadStep("InGameLoadA");
    while (i >= 0) {
        RiderSoundHandles[i] = -1;
        i--;
    }
    SPEECH_Init();
    SPEECH_CreateChannel(SPEECH_CHARACTER, SOUND_STREAM_CHARACTER, "CHARSPCH",
                         GetCurrAppliedVolumePtr(keVolumeControl_Character), -1);
    SPEECH_LoadConfig(SPEECH_CHARACTER, "ANIM");
    ASYNCSYS_Init(0, 0);
    markLoadStep("InGameLoadB");
    SPEECH_CreateChannel(SPEECH_NARRATOR, SOUND_STREAM_NARRATOR, "NARR",
                         GetCurrAppliedVolumePtr(keVolumeControl_PA), 2);
    markLoadStep("InGameLoadC");
    switch (gGameData.Roster.Course) {
    case kVenueGaribaldi:
    case kVenueSnowdream:
    case kVenueElysiumAlps:
    case kVenueMesablanca:
    case kVenueMerquryCity:
    case kVenueAlohaIceJam:
    case kVenuePipedream:
    case kVenueTokyoMegaplex:
    case kVenueBigAirDome:
    case kVenueTrickTutorial:
    case kVenueAlaska:
        SPEECH_LoadConfig(SPEECH_NARRATOR, "MC");
        break;
    case kVenueUntracked:
        break;
    }
    LoadBoardPrograms();
    markLoadStep("InGameLoadD");
    SetSectionSongs(track);
    markLoadStep("InGameLoadE");
    cAppMan::TheAppMan->Game->DebugMenu->SoundMenu.setupSongs();

    markLoadStep("InGameLoadF");
    char path[0x80];
    NumBankNames = 0;
    FileParser banks(kpSoundBankConfigFilename, MEMF_FROMTOP);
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
        if (libc__strstr(section, track)) {
            char base[0x80];
            char name[0x60];
            char file[0x40];
            libc__strcpy_newlib_(base, path);
            while (!banks.IsEOF()) {
                char* id = banks.GetName();
                banks.AssignString("BASEPATH", base);
                LOAD_LISTED_BANK(banks, id, "MAIN", base, name, file, SOUND_BANK_MAIN)
                else LOAD_LISTED_BANK(banks, id, "BOARD", base, name, file, SOUND_BANK_BOARD)
                else LOAD_LISTED_BANK(banks, id, "BANK", base, name, file, SOUND_BANK_TRACK)
                else LOAD_LISTED_BANK(banks, id, "CROWD", base, name, file, SOUND_BANK_CROWD)
                else LOAD_LISTED_BANK(banks, id, "AUX", base, name, file, SOUND_BANK_AUX)
                else LOAD_LISTED_BANK(banks, id, "TRICKY", base, name, file, SOUND_BANK_TRICKY)
                else if (!stricmp_(id, "SWAP")) {
                    banks.AssignString("SWAP", name);
                    sprintf(file, "%s%s", base, name);
                    libc__strcpy_newlib_(BankNames[NumBankNames++], file);
                }
            }
        }
    }
    BANK_AllocMem(SOUND_BANK_SWAP, 100 * 1024, 0, 0);
    BANK_AllocMem(SOUND_BANK_MUSIC, 550 * 1024, 0, 0);
    BANK_ShareBank(SOUND_BANK_MUSIC + 1, SOUND_BANK_MUSIC);
    BANK_ShareBank(SOUND_BANK_MUSIC + 2, SOUND_BANK_MUSIC);
    BANK_ShareBank(SOUND_BANK_MUSIC + 3, SOUND_BANK_MUSIC);
    CROWD_Init(kpCrowdConfigFilename, track, GetNumViews(), 3);
    LoadAmbienceNames(kpChantConfigFilename);
    LoadNarratorBreakpoints(track);
    markLoadStep("InGameLoadG");
}
#endif

INCLUDE_ASM("sound/bxaudio", InGameInit__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::InGameInit()
{
    ScriptEventsOn = 1;
    DuckToStream(SOUND_STREAM_NONE, 1.0f);
    ResumeAudio();
    // Outside of a replay it skips up to 21 songs, so that the music isn't the same every time.
    if (cAppMan::TheAppMan->Game->Replay && cAppMan::TheAppMan->Game->Replay->Loaded) {
        SetAudioUpdateState(INGAME_UPDATE);
    } else if (gGameData.Roster.Mode == kGameModeLesson) {
        int numSkipped = (SndRand() & 0x7FFF) * 21 / 0x7FFF;
        for (int i = 0; i < numSkipped; i++) {
            MUSIC_NextSong();
        }
        PlayReplayMusic();
        SetControl(BXrand() % 100);
        SetAudioUpdateState(INGAME_UPDATE);
    } else {
        int numSkipped = (SndRand() & 0x7FFF) * 21 / 0x7FFF;
        for (int i = 0; i < numSkipped; i++) {
            MUSIC_NextSong();
        }
        PlayReplayMusic();
        MUSIC_Pause();
        StartAmbience(0);
        SetAudioUpdateState(MUSIC_UPDATE);
    }
    SpeechAmountLimit = 10;
    for (int i = 0; i < cAppMan::TheAppMan->getGame()->AI->NumberOfRidersAllocated; i++) {
        cBoarder* rider = cAppMan::TheAppMan->Game->getRider(i);
        if (rider->Driver == kDriver_Player) {
            int rank = rider->Entry->Rank;
            if (rank < SpeechAmountLimit) {
                SpeechAmountLimit = 10 - rank;
            }
        }
    }
    LinesSaid = 0;
    SpeechAmountLimit--;
    for (int i = 0; i < 4; i++) {
        NumCheckpoints[i] = 0;
    }
    EventStartTick = 0;
    STREAM_Update();
}
#endif

INCLUDE_ASM("sound/bxaudio", InGameDeInit__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::InGameDeInit()
{
    SetAudioUpdateState(DEFAULT_UPDATE);
    StopAmbience();
    MUSIC_Stop();
    StopAllRiderSounds();
    MONITOR_DestroyAll();
    BANKMONITOR_DestroyAll();
    STREAM_Destroy(SOUND_STREAM_AMBIENCE);
    ASYNCSYS_CancelAll();
    if (mBusy) {
        TIMER_waitticks(2);
        ASYNCSYS_CancelAll();
    }
    if (MenuSoundHandle >= 0) {
        while (BANKMONITOR_GetHandle(MenuSoundHandle, MONITOR_BANK) != 0) {
            SYNCTASK_run(0);
            UpdateAudio(1, 1.0f / 60.0f);
        }
    }
    int bank;
    for (bank = 0; bank < SOUND_BANK_COUNT; bank++) {
        if (bank != SOUND_BANK_LOADING) {
            BANK_UnLoad(bank);
        }
    }
    BANK_DeallocMem(SOUND_BANK_SWAP);
    for (bank = 1; bank < MAX_ACTIVE_SONGS; bank++) {
        BANK_UnshareBank(SOUND_BANK_MUSIC + bank);
    }
    BANK_DeallocMem(SOUND_BANK_MUSIC);
    BANK_UnLoad(SOUND_BANK_MAIN);
    ASYNCSYS_DeInit();
    SPEECH_Deinit();
    ResumeAudio();
    StopAllRiderSounds();
    freeBoardPrograms(this);
    FreeNarratorBreakpoints(this);
    LinesSaid = 0;
    ScriptEventsOn = 0;
}
#endif

INCLUDE_ASM("sound/bxaudio", InGamePurge__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::InGamePurge()
{
    CROWD_Free();
    if (ScriptSpeechReady) {
        PurgeScriptSpeech();
    }
    ResumeAudio();
}
#endif

INCLUDE_ASM("sound/bxaudio", RestartEvent__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::RestartEvent()
{
    DuckToStream(SOUND_STREAM_NONE, 1.0f);
    SetAudioUpdateState(PRECOUNT_UPDATE);
    StopAllRiderSounds();
    MONITOR_DestroyAll(static_cast<tMonitorCallback>(&cBankSys::Play2DCallback));
    BANKMONITOR_DestroyAll();
    StopAmbience();
    gpBXAudio->STREAM_Purge(SOUND_STREAM_AMBIENCE);
    gpBXAudio->ClearAndPurge(SPEECH_NARRATOR);
    gpBXAudio->ClearAndPurge(SPEECH_CHARACTER);
    gpBXAudio->STREAM_SetBaseVolume(SOUND_STREAM_AMBIENCE, 127);
    gpBXAudio->STREAM_SetBaseVolume(SOUND_STREAM_NARRATOR, 127);
    gpBXAudio->STREAM_SetBaseVolume(SOUND_STREAM_CHARACTER, 127);
    EndMusicEvent();
    StopTunnelAmbience();
    gWorldTriggerManager->ResetStates();
    ResumeAudio();
    if (gGameData.Roster.Mode != kGameModeLesson) {
        MUSIC_Stop();
        int count = (SndRand() & 0x7FFF) * 21 / 0x7FFF;
        for (int i = 0; i < count; i++) {
            MUSIC_NextSong();
        }
        PlayReplayMusic();
        MUSIC_Pause();
    }
    switch (gGameData.Roster.Mode) {
    case kGameModeCircuitRace:
    case kGameModeCircuitShowoff:
        SetAudioUpdateState(MUSIC_UPDATE);
        StartAmbience(1);
        break;
    }
    if (mTurboRef > 0) {
        BANKMONITOR_StopHandle(mTurboHandle, 0.0f, MONITOR_BANK);
    }
    mTurboRef = 0;
    PlayHistoryTimeout(1);
    PlayHistoryAdd(1, 0, mCounter + 3000, 0);
    LinesSaid &= ~(LINE_SAID_RESULT | LINE_SAID_RESULTS_SCREEN);
    for (int i = 0; i < 4; i++) {
        NumCheckpoints[i] = 0;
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
    case keVolumeControl_Master:
        pCurrVolume.setVolume = volume;
        pCurrVolume.curVolume = volume;
        SNDmastervol(static_cast<char>(pCurrVolume.appliedVolume * 127.0f));
        break;
    case keVolumeControl_Music:
        pCurrVolume.setVolume = volume;
        pCurrVolume.curVolume = volume * gMusicScaling;
        updateVolume();
        break;
    case keVolumeControl_PA:
        pCurrVolume.setVolume = volume;
        pCurrVolume.curVolume = volume * gPASpchScaling;
        break;
    case keVolumeControl_Character:
        pCurrVolume.setVolume = volume;
        pCurrVolume.curVolume = volume * gCharSpchScaling;
        break;
    case keVolumeControl_SFX:
        pCurrVolume.setVolume = volume;
        pCurrVolume.curVolume = volume * gSFXScaling;
        break;
    case keVolumeControl_Jukebox:
        pCurrVolume.setVolume = volume;
        pCurrVolume.curVolume = volume * gJukeboxScaling;
        break;
    case keVolumeControl_Uber:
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
    SetCurrVolume(control, mSoundVolume[control].setVolume + 1.0f / VOLUME_STEPS);
}
#endif

INCLUDE_ASM("sound/bxaudio", DecCurrVolume__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::DecCurrVolume(int control)
{
    SetCurrVolume(control, mSoundVolume[control].setVolume - 1.0f / VOLUME_STEPS);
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
        if (mCurDuck == DUCK_FOR_SFX) {
            applyDuck(this, keVolumeControl_Music, mDuckCurValue);
            applyDuck(this, keVolumeControl_PA, mDuckCurValue);
            applyDuck(this, keVolumeControl_Character, mDuckCurValue);
            applyDuck(this, keVolumeControl_Jukebox, mDuckCurValue);
        } else if (mCurDuck == DUCK_FOR_MUSIC) {
            applyDuck(this, keVolumeControl_PA, mDuckCurValue);
            applyDuck(this, keVolumeControl_Character, mDuckCurValue);
            applyDuck(this, keVolumeControl_SFX, mDuckCurValue);
            applyDuck(this, keVolumeControl_Jukebox, mDuckCurValue);
        } else if (mCurDuck == DUCK_FOR_SPEECH) {
            applyDuck(this, keVolumeControl_Music, mDuckCurValue);
            applyDuck(this, keVolumeControl_SFX, mDuckCurValue);
            applyDuck(this, keVolumeControl_Jukebox, mDuckCurValue);
            applyDuck(this, keVolumeControl_Uber, mDuckCurValue);
        } else if (mCurDuck == DUCK_FOR_PA) {
            applyDuck(this, keVolumeControl_Music, mDuckCurValue);
            applyDuck(this, keVolumeControl_Character, mDuckCurValue);
            applyDuck(this, keVolumeControl_SFX, mDuckCurValue);
            applyDuck(this, keVolumeControl_Jukebox, mDuckCurValue);
            applyDuck(this, keVolumeControl_Uber, mDuckCurValue);
        } else if (mCurDuck == DUCK_FOR_CHARACTER) {
            applyDuck(this, keVolumeControl_Music, mDuckCurValue);
            applyDuck(this, keVolumeControl_PA, mDuckCurValue);
            applyDuck(this, keVolumeControl_SFX, mDuckCurValue);
            applyDuck(this, keVolumeControl_Jukebox, mDuckCurValue);
            applyDuck(this, keVolumeControl_Uber, mDuckCurValue);
        }
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", SetSpeechAmount__8cBXAudiof);
#ifdef SKIP_ASM
void cBXAudio::SetSpeechAmount(float amount)
{
    SpeechAmount = SNDOPTS_MIN(amount, 1.0f) < 0.0f ? 0.0f : SNDOPTS_MIN(amount, 1.0f);
}
#endif

INCLUDE_ASM("sound/bxaudio", SetArcadeSFX__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::SetArcadeSFX(int setting)
{
    setArcadeSFXSetting(setting);
}
#endif

INCLUDE_ASM("sound/bxaudio", setArcadeSFXSetting__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::setArcadeSFXSetting(int setting)
{
    mArcadeSFX = static_cast<tArcadeSFX>(setting);
}
#endif

INCLUDE_ASM("sound/bxaudio", SetMode__8cBXAudio14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
eSOUNDMANAGER_SETMODE cBXAudio::SetMode(eSOUNDDEF_MODE mode)
{
    eSOUNDMANAGER_SETMODE result = cSoundSys::SetMode(mode);
    if (result == keSOUNDMANAGER_SETMODE_SUCCESS) {
        mAudioMode = mode;
    }
    return result;
}
#endif

INCLUDE_ASM("sound/bxaudio", IncSpeechAmount__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::IncSpeechAmount()
{
    SetSpeechAmount(SpeechAmount + 1.0f / VOLUME_STEPS);
}
#endif

INCLUDE_ASM("sound/bxaudio", DecSpeechAmount__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::DecSpeechAmount()
{
    SetSpeechAmount(SpeechAmount - 1.0f / VOLUME_STEPS);
}
#endif

// Empty, as are the two below. No caller found.
void func_002122F8()
{
}

INCLUDE_ASM("sound/bxaudio", PlayFrontEndSelect__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayFrontEndSelect()
{
    if (FrontEndPart >= MUSIC_DVD_CONTENT) {
        SFX_Play2D(SOUND_BANK_MAIN, kFrontEndSound_Select);
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayFrontEndBack__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayFrontEndBack()
{
    SFX_Play2D(SOUND_BANK_MAIN, kFrontEndSound_Back);
}
#endif

INCLUDE_ASM("sound/bxaudio", func_00212378__8cBXAudio);
#ifdef SKIP_ASM
// Stops a sound of the front end. Nothing starts it, and no caller was found.
void cBXAudio::func_00212378()
{
    BANKMONITOR_StopHandle(Unknown6E4C, 0.0f, MONITOR_BANK);
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayFrontEndRefused__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayFrontEndRefused()
{
    SFX_Play2D(SOUND_BANK_MAIN, kFrontEndSound_Refused);
}
#endif

void func_002123B8()
{
}

void func_002123C0()
{
}

INCLUDE_ASM("sound/bxaudio", PlayLetterMove__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayLetterMove()
{
    SFX_Play2D(SOUND_BANK_MAIN, kFrontEndSound_LetterMove);
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayLetterChosen__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayLetterChosen()
{
    SFX_Play2D(SOUND_BANK_MAIN, kFrontEndSound_Select);
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayCharacterMove__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayCharacterMove()
{
    SNDSYS_entercritical();
    int over = SNDover(CharacterMoveHandle) != 0;
    SNDSYS_leavecritical();
    if (!over) {
        BANKMONITOR_StopHandle(CharacterMoveHandle, 0.0f, MONITOR_BANK);
    }
    SFX_Begin(SOUND_BANK_MAIN, kFrontEndSound_CharacterMove);
    OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_SFX));
    CharacterMoveHandle = SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayFrontEndMove__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayFrontEndMove()
{
    SNDSYS_entercritical();
    int over = SNDover(FrontEndMoveHandle) != 0;
    SNDSYS_leavecritical();
    if (!over) {
        BANKMONITOR_StopHandle(FrontEndMoveHandle, 0.0f, MONITOR_BANK);
    }
    SFX_Begin(SOUND_BANK_MAIN, kFrontEndSound_Move);
    OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_SFX));
    FrontEndMoveHandle = SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayPanelClose__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayPanelClose()
{
    if (FrontEndPart) {
        SNDSYS_entercritical();
        int over = SNDover(PanelSoundHandle) != 0;
        SNDSYS_leavecritical();
        if (!over) {
            BANKMONITOR_StopHandle(PanelSoundHandle, 0.0f, MONITOR_BANK);
        }
        SFX_Play2D(SOUND_BANK_MAIN, kFrontEndSound_PanelClose);
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayPanelOpen__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayPanelOpen()
{
    if (FrontEndPart || PanelOpenWanted) {
        SNDSYS_entercritical();
        int over = SNDover(PanelSoundHandle) != 0;
        SNDSYS_leavecritical();
        if (!over) {
            BANKMONITOR_StopHandle(PanelSoundHandle, 0.0f, MONITOR_BANK);
        }
        PanelSoundHandle = SFX_Play2D(SOUND_BANK_MAIN, kFrontEndSound_PanelOpen);
        PanelOpenWanted = 0;
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayVolumeSample__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::PlayVolumeSample(int control)
{
    switch (control) {
    case -1:
    case keVolumeControl_Master:
        PlayVolumeSample(keVolumeControl_SFX);
        PlayVolumeSample(keVolumeControl_Music);
        break;
    case keVolumeControl_PA:
        SFX_Begin(SOUND_BANK_MAIN, kFrontEndSound_VoiceSample);
        OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_PA));
        SFX_End();
        break;
    case keVolumeControl_Character:
        SFX_Begin(SOUND_BANK_MAIN, kFrontEndSound_VoiceSample);
        OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_Character));
        SFX_End();
        break;
    case keVolumeControl_SFX:
        PlayFrontEndMove();
        break;
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayVolumeTick__8cBXAudioi);
#ifdef SKIP_ASM
// Plays the menu's tick, at the volume setting being changed.
void cBXAudio::PlayVolumeTick(int control)
{
    switch (control) {
    case -1:
    case keVolumeControl_Master:
        SFX_Begin(SOUND_BANK_MAIN, kRaceSound_Menu);
        SFX_End();
        break;
    case keVolumeControl_PA:
        SFX_Begin(SOUND_BANK_MAIN, kRaceSound_Menu);
        OPTS_VolControl(GetCurrSetVolumePtr(keVolumeControl_PA));
        SFX_End();
        break;
    case keVolumeControl_Character:
        SFX_Begin(SOUND_BANK_MAIN, kRaceSound_Menu);
        OPTS_VolControl(GetCurrSetVolumePtr(keVolumeControl_Character));
        SFX_End();
        break;
    case keVolumeControl_SFX:
        SFX_Begin(SOUND_BANK_MAIN, kRaceSound_Menu);
        OPTS_VolControl(GetCurrSetVolumePtr(keVolumeControl_SFX));
        SFX_End();
        break;
    case keVolumeControl_Music:
        SFX_Begin(SOUND_BANK_MAIN, kRaceSound_Menu);
        OPTS_VolControl(GetCurrSetVolumePtr(keVolumeControl_Music));
        SFX_End();
        break;
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayMenuSelect__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayMenuSelect()
{
    SFX_Begin(SOUND_BANK_MAIN, kRaceSound_Menu);
    OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_SFX));
    OPTS_Bend(SOUND_BEND_NONE + 28);
    MenuSoundHandle = SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayPointMove__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayPointMove()
{
    SFX_Begin(SOUND_BANK_MAIN, kRaceSound_PointMove);
    OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_SFX));
    MenuSoundHandle = SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayMenuMove__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayMenuMove()
{
    SFX_Begin(SOUND_BANK_MAIN, kRaceSound_Menu);
    OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_SFX));
    MenuSoundHandle = SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayMenuBack__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayMenuBack()
{
    SFX_Begin(SOUND_BANK_MAIN, kRaceSound_Menu);
    OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_SFX));
    OPTS_Bend(SOUND_BEND_NONE - 40);
    MenuSoundHandle = SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayPointRefused__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayPointRefused()
{
    SNDSYS_entercritical();
    int over = SNDover(MenuSoundHandle) != 0;
    SNDSYS_leavecritical();
    if (!over) {
        BANKMONITOR_StopHandle(MenuSoundHandle, 0.0f, MONITOR_BANK);
    }
    SFX_Begin(SOUND_BANK_MAIN, kRaceSound_PointRefused);
    OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_SFX));
    MenuSoundHandle = SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayReplayPanelMove__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayReplayPanelMove()
{
    SFX_Begin(SOUND_BANK_MAIN, kRaceSound_ReplayPanelMove);
    OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_SFX));
    MenuSoundHandle = SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayReplayCameraChange__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayReplayCameraChange()
{
    SFX_Begin(SOUND_BANK_MAIN, kRaceSound_ReplayCameraChange);
    OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_SFX));
    MenuSoundHandle = SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", LoadLoadingScreenBank__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::LoadLoadingScreenBank()
{
    BANK_AllocMem(SOUND_BANK_LOADING, 0x28000, 0, MEMF_FROMTOP);
    BANK_AsyncLoad(SOUND_BANK_LOADING, "|data\\audio\\loadingscreen.bnk", MEMF_FROMTOP);
}
#endif

INCLUDE_ASM("sound/bxaudio", IsLoadingScreenBankLoaded__8cBXAudio);
#ifdef SKIP_ASM
int cBXAudio::IsLoadingScreenBankLoaded()
{
    if (cBankManager::mBank[SOUND_BANK_LOADING].mBankStatus == LOADING) {
        return 0;
    }
    if (cBankManager::mBank[SOUND_BANK_LOADING].mBankStatus == EMPTY) {
        BANK_DeallocMem(SOUND_BANK_LOADING);
    }
    return 1;
}
#endif

INCLUDE_ASM("sound/bxaudio", StartLoadingSound__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::StartLoadingSound(int isCourse)
{
    if (isCourse) {
        SFX_Begin(SOUND_BANK_LOADING, kLoadingSound_Course);
        OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_Music));
        LoadingSoundHandle = SFX_End();
    } else {
        SFX_Begin(SOUND_BANK_LOADING, kLoadingSound_FrontEnd);
        OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_Music));
        LoadingSoundHandle = SFX_End();
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", StopLoadingSound__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::StopLoadingSound(int isCourse)
{
    if (LoadingSoundHandle > 0) {
        if (isCourse) {
            BANKMONITOR_StopHandle(LoadingSoundHandle, 8.0f, MONITOR_BANK);
        } else {
            BANKMONITOR_StopHandle(LoadingSoundHandle, 3.0f, MONITOR_BANK);
        }
        LoadingSoundHandle = 0;
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", UnloadLoadingScreenBank__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::UnloadLoadingScreenBank()
{
    if (cBankManager::mBank[SOUND_BANK_LOADING].mBankStatus != EMPTY) {
        ASYNCSYS_Cancel(SOUND_BANK_LOADING);
        BANK_UnLoad(SOUND_BANK_LOADING);
        BANK_DeallocMem(SOUND_BANK_LOADING);
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayTextTyping__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayTextTyping()
{
    SFX_Play2D(SOUND_BANK_LOADING, kLoadingSound_TextTyping);
}
#endif

INCLUDE_ASM("sound/bxaudio", StartPreraceAmbience__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::StartPreraceAmbience()
{
    SetAudioUpdateState(PRERACE_UPDATE);
}
#endif

INCLUDE_ASM("sound/bxaudio", EndPreraceAmbience__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::EndPreraceAmbience()
{
    if (AmbiencePlaying) {
        STREAM_Purge(SOUND_STREAM_AMBIENCE);
        STREAM_Queue(SOUND_STREAM_AMBIENCE, 1000, 16, 0);
        AmbiencePlaying = 0;
    }
    SetAudioUpdateState(PRECOUNT_UPDATE);
}
#endif

INCLUDE_ASM("sound/bxaudio", StartAmbience__8cBXAudioi);
#ifdef SKIP_ASM
// Descriptive name: the path of the track ambience .inf file.
extern const char* kpTrackAmbienceFilename;

// Descriptive name: a letter in lower case.
static inline char toLower(char c)
{
    if (static_cast<unsigned int>(c - 'A') < 26) {
        return c + 0x20;
    }
    return c;
}

// Opens the stream of the ambience file listed for the current track, and queues its first pieces.
void cBXAudio::StartAmbience(int restart)
{
    int i;
    char trackName[0x40];
    libc__strcpy_newlib_(trackName,
        getModelEntryName(&cAppMan::TheAppMan->ModelNames, cAppMan::TheAppMan->Game->CourseIndex));
    for (i = 0; trackName[i]; i++) {
        trackName[i] = toLower(trackName[i]);
    }
    FileParser file(kpTrackAmbienceFilename, MEMF_FROMTOP);
    char path[0x60];
    char value[0x40];
    int found = 0;
    char* section;
    while ((section = file.FindNextSection()) != 0) {
        for (i = 0; section[i]; i++) {
            section[i] = toLower(section[i]);
        }
        if (libc__strstr(trackName, section) && !file.IsEOF()) {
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
    STREAM_Create(SOUND_STREAM_AMBIENCE, GetCurrAppliedVolumePtr(keVolumeControl_Music), MEMF_FROMTOP, 220 * 1024);
    STREAM_SetBigFile(SOUND_STREAM_AMBIENCE, path);
    NextAmbiencePiece = 0;
    if (gGameData.Roster.Course != kVenueUntracked && gGameData.Roster.Course != kVenueMesablanca &&
        gGameData.Roster.Course != kVenueTokyoMegaplex &&
        gGameData.Roster.Course != kVenueAlaska) {
        // The opening (0), one of the pieces 1 to 3 and two of 4 to 7. UpdateAudio goes on with 8 to 15 until the race.
        if (!restart) {
            STREAM_Queue(SOUND_STREAM_AMBIENCE, 1000, 0, 0);
            STREAM_Queue(SOUND_STREAM_AMBIENCE, 1000, (SndRand() & 0x7FFF) * 3 / 0x7FFF + 1, 0);
            for (i = 0; i < 2; i++) {
                STREAM_Queue(SOUND_STREAM_AMBIENCE, 1000, (SndRand() & 0x7FFF) * 4 / 0x7FFF + 4, 0);
            }
        } else {
            STREAM_Queue(SOUND_STREAM_AMBIENCE, 1000, (SndRand() & 0x7FFF) * 4 / 0x7FFF + 4, 0);
        }
    }
    AmbiencePlaying = 1;
}
#endif

INCLUDE_ASM("sound/bxaudio", StopAmbience__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::StopAmbience()
{
    STREAM_Destroy(SOUND_STREAM_AMBIENCE);
    SPEECH_SetSync(SPEECH_NARRATOR, 0);
    if (AmbienceMem) {
        REAL__MEM_free(AmbienceMem);
    }
    AmbienceMem = 0;
    AmbiencePlaying = 0;
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayReplayMusic__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayReplayMusic()
{
    int bank = getCurrentSongIndex() + SOUND_BANK_MUSIC;
    MUSIC_Play(0, bank, GetCurrAppliedVolumePtr(keVolumeControl_Music));
    sendUrgentEvent(RACE_MUSIC_START);
    SetControl(80);
}
#endif

INCLUDE_ASM("sound/bxaudio", StartEvent__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::StartEvent()
{
    mAudioPaused = 0;
    DuckToStream(SOUND_STREAM_NONE, 1.0f);
    SetAudioUpdateState(INGAME_UPDATE);
    StopAllRiderSounds();
    StopAmbience();
    if (gGameData.Roster.Mode == kGameModeLesson) {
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
    EventStartTick = cAppMan::TheAppMan->Game->AI->Tick;
}
#endif

INCLUDE_ASM("sound/bxaudio", UpdateCrowdAnticipation__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::UpdateCrowdAnticipation(int viewport)
{
    CROWD_StopAnticipate(viewport);
    cBoarder* rider = GetFocusRider(viewport);
    if (rider->MotionState == MS_Air && rider->AirPredictor.getTotalAirTime() > 2.0f) {
        CROWD_StartAnticipate(viewport);
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", PauseAudio__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PauseAudio()
{
    if (!mAudioPaused) {
        mAudioPaused = 1;
        MenuSoundHandle = -1;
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
    SFX_Play2D(SOUND_BANK_MAIN, kRaceSound_Pause);
}
#endif

INCLUDE_ASM("sound/bxaudio", ResumeAudio__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::ResumeAudio()
{
    if (mAudioPaused) {
        mAudioPaused = 0;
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
    int count = mPlayHistory.Used(); // counts words, not entries of 4 words, as in the original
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
    if (CameraInRange(pos, kRiderSoundRadius) >= 0 && InCameraView(pos, kRiderSoundRadius) &&
        !PlayHistoryExists(reinterpret_cast<int>(rider))) {
        t4Vector speed = static_cast<t4Vector&>(rider->Velocity) + static_cast<t4Vector&>(other->Velocity);
        int vol = interpolateSoundCurve(kSoundCurve_RiderHit, static_cast<int>(~speed));
        SFX_Begin(SOUND_BANK_MAIN, kRaceSound_RiderHit);
        OPTS_Vol(vol);
        OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_SFX));
        OPTS_Radius(kRiderSoundRadius, -1.0f);
        OPTS_Viewport(GetClosestCamera(&rider->Position));
        OPTS_Position(&rider->Position);
        int handle = SFX_End();
        PlayHistoryAdd(reinterpret_cast<int>(rider), handle, mCounter + SOUND_REPEAT_DELAY, 0);
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", WallCollision__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::WallCollision(cBoarder* rider)
{
    if (!PlayHistoryExists(reinterpret_cast<int>(rider))) {
        SFX_Begin(SOUND_BANK_MAIN, kRaceSound_WallHit);
        OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_SFX));
        OPTS_Radius(kRiderSoundRadius, -1.0f);
        OPTS_Viewport(GetClosestCamera(&rider->Position));
        OPTS_Position(&rider->Position);
        int handle = SFX_End();
        PlayHistoryAdd(reinterpret_cast<int>(rider), handle, mCounter + SOUND_REPEAT_DELAY, 0);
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
    // One sound of Merqury City is heard equally loud from everywhere.
    if (gGameData.Roster.Course == kVenueMerquryCity && sound == 0x7A) {
        int handle = SFX_Play2D(SOUND_BANK_TRACK, 0x7A);
        PlayHistoryAdd(reinterpret_cast<int>(inst), handle, mCounter + SOUND_REPEAT_DELAY, 0);
    } else {
        t4Vector pos = inst->m_fmTransform.getOffset();
        SFX_Begin(SOUND_BANK_TRACK, sound);
        OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_SFX));
        OPTS_Position(&pos);
        OPTS_StaticPos();
        OPTS_Radius(30.0f, -1.0f);
        OPTS_Viewport(GetClosestCamera(&pos));
        int handle = SFX_End();
        PlayHistoryAdd(reinterpret_cast<int>(inst), handle, mCounter + SOUND_REPEAT_DELAY, 0);
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", func_002168F8__8cBXAudioP15tInstanceRecord);
#ifdef SKIP_ASM
// Asks for the object's bounds and does nothing with them. No caller found.
void cBXAudio::func_002168F8(tInstanceRecord* inst)
{
    cControllerNode* node = inst->m_pActiveNode;
    if (node) {
        node->getBounds(); // the original asks and doesn't use the answer
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", CountdownBeep__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::CountdownBeep()
{
    SFX_Play2D(SOUND_BANK_MAIN, kRaceSound_CountdownBeep);
}
#endif

INCLUDE_ASM("sound/bxaudio", Punch__8cBXAudioP8cBoarderT1);
#ifdef SKIP_ASM
void cBXAudio::Punch(cBoarder* puncher, cBoarder* victim)
{
    if (puncher->Driver == kDriver_Player || victim->Driver == kDriver_Player) {
        int now = cAppMan::TheAppMan->TimerTick;
        if (now - gLastPunchSoundTick > 30) {
            int patch = (SndRand() & 0x7FFF) * 2 / 0x7FFF + kRaceSound_Punch;
            SFX_Begin(SOUND_BANK_MAIN, patch);
            OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_SFX));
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
    if (CameraInRange(static_cast<const t4Vector&>(rider->Position), kRiderSoundRadius) < 0) {
        return;
    }
    if (!PlayHistoryExists(reinterpret_cast<int>(inst))) {
        int vol = interpolateSoundCurve(kSoundCurve_Collision,
                                        static_cast<int>(~static_cast<t4Vector&>(rider->Velocity)));
        vol = SNDOPTS_MAX(SNDOPTS_MIN(vol, 127), 0);
        int handle = gWorldTriggerManager->HandleCollision(
            reinterpret_cast<int>(inst), inst->Audio->Data->CollisionTrigger, rider, vol);
        if (handle >= 0) {
            PlayHistoryAdd(reinterpret_cast<int>(inst), handle, mCounter + SOUND_REPEAT_DELAY, 0);
        }
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayLiftSound__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
#define BXAUDIO_CLAMP(value, low, high) SNDOPTS_FMAX(SNDOPTS_MIN(value, high), low)
// Descriptive name: value of range, on a volume's scale of 0 to 127.
#define BXAUDIO_SCALE(value, range) \
    BXAUDIO_CLAMP(EA::Math::floatToInt(static_cast<float>((value) * 127 / (range))), 0, 127)

// Louder the harder the board digs in.
void cBXAudio::PlayLiftSound(cBoarder* rider)
{
    if (rider->Driver != kDriver_Player) {
        return;
    }
    int vol = BXAUDIO_CLAMP(BXAUDIO_SCALE(GetSlipSpeed(rider), 1000), 64, 127);
    SFX_Begin(SOUND_BANK_BOARD, Surface(rider) * kBoardSoundsPerSurface + kBoardSound_Lift);
    OPTS_Vol(vol);
    OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_SFX));
    OPTS_Position(&rider->Position);
    OPTS_Viewport(GetClosestCamera(rider));
    SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", Lift__8cBXAudioP8cBoarderi);
#ifdef SKIP_ASM
// The rider takes off: the speech's remarks and the crowd for a long jump, then the surface's sound.
void cBXAudio::Lift(cBoarder* rider, int isNaturalAir)
{
    float airTime = rider->AirPredictor.getTotalAirTime();
    if (airTime > 5.0f) {
        SayBigJump(rider, isNaturalAir);
    }
    SayJumpRemark(rider, isNaturalAir);
    int view = -1;
    if (ReplayMode()) {
        view = 0;
    } else if (rider->Driver == kDriver_Player) {
        view = rider->ViewIndex;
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
    SFX_Begin(SOUND_BANK_BOARD, Surface(rider) * kBoardSoundsPerSurface + kBoardSound_Lift);
    OPTS_Vol(vol);
    OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_SFX));
    OPTS_Position(&rider->Position);
    OPTS_Viewport(GetClosestCamera(rider));
    SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", Land__8cBXAudioP8cBoarderf);
#ifdef SKIP_ASM
void cBXAudio::Land(cBoarder* rider, float trickPower)
{
    int view = -1;
    if (ReplayMode()) {
        view = 0;
    } else if (rider->Driver == kDriver_Player) {
        view = rider->ViewIndex;
    }
    if (GetFocusRider(view) == rider) {
        if (trickPower <= 0.0f) {
            CROWD_StopAnticipate(view);
        } else if (trickPower < 0.25f) {
            CROWD_PlayTrick(keCrowdIntensity_Low, view);
        } else if (trickPower < 0.65f) {
            CROWD_PlayTrick(keCrowdIntensity_Medium, view);
        } else {
            CROWD_PlayTrick(keCrowdIntensity_High, view);
        }
    }
    if (rider->Driver != kDriver_Player &&
        CameraInRange(*static_cast<const t4Vector*>(&rider->Position), kRiderSoundRadius) < 0) {
        return;
    }
    int curve = kSoundCurve_PlayerLand;
    if (rider->Driver != kDriver_Player) {
        curve = kSoundCurve_AILand;
    }
    int vol = interpolateSoundCurve(curve, static_cast<int>(rider->LastLandSpeed));
    if (vol > 127) {
        vol = 127;
    }
    if (vol < 0) {
        vol = 0;
    }
    int patch;
    if (rider->Driver == kDriver_Player) {
        patch = Surface(rider) * kBoardSoundsPerSurface + kBoardSound_PlayerLand;
    } else {
        patch = Surface(rider) * kBoardSoundsPerSurface + kBoardSound_AILand;
    }
    SFX_Begin(SOUND_BANK_BOARD, patch);
    OPTS_Vol(vol);
    OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_SFX));
    OPTS_Position(&rider->Position);
    OPTS_Viewport(GetClosestCamera(rider));
    SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", Wipeout__8cBXAudioP8cBoarderf);
#ifdef SKIP_ASM
void cBXAudio::Wipeout(cBoarder* rider, float trickPower)
{
    int view = -1;
    if (ReplayMode()) {
        view = 0;
    } else if (rider->Driver == kDriver_Player) {
        view = rider->ViewIndex;
    }
    if (GetFocusRider(view) == rider) {
        if (trickPower <= 0.0f) {
            CROWD_StopAnticipate(view);
        } else if (trickPower < 0.25f) {
            CROWD_PlayFall(keCrowdIntensity_Low, view);
        } else if (trickPower < 0.65f) {
            CROWD_PlayFall(keCrowdIntensity_Medium, view);
        } else {
            CROWD_PlayFall(keCrowdIntensity_High, view);
        }
        SayWipeout(rider);
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", MuteBoardSounds__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::MuteBoardSounds(cBoarder* rider)
{
    rider->setBoardSoundsMuted(1);
}
#endif

INCLUDE_ASM("sound/bxaudio", WipeoutHit__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::WipeoutHit(cBoarder* rider)
{
    SayHurt(rider);
    if (rider->Driver != kDriver_Player &&
        CameraInRange(*static_cast<const t4Vector*>(&rider->Position), kRiderSoundRadius) < 0) {
        return;
    }
    int vol = interpolateSoundCurve(kSoundCurve_Wipeout, static_cast<int>(rider->LastLandSpeed));
    if (vol > 127) {
        vol = 127;
    }
    if (vol < 0) {
        vol = 0;
    }
    int patch;
    if (rider->WipeoutSurfaceType == eST_Snow_Powder || rider->WipeoutSurfaceType == eST_Snow_DeepPowder) {
        patch = kRaceSound_PowderHit;
    } else {
        patch = (SndRand() & 0x7FFF) * 3 / 0x7FFF + kRaceSound_Hit;
    }
    SFX_Begin(SOUND_BANK_MAIN, patch);
    OPTS_Vol(vol);
    OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_SFX));
    OPTS_Position(&rider->Position);
    OPTS_Viewport(GetClosestCamera(rider));
    SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", WipeoutSlideStart__8cBXAudioP14cWipeOutMotion);
#ifdef SKIP_ASM
void cBXAudio::WipeoutSlideStart(cWipeOutMotion* wipeout)
{
    if (wipeout->mWipeoutSlideHandle >= 0) {
        return;
    }
    if (wipeout->Driver != kDriver_Player &&
        CameraInRange(*static_cast<const t4Vector*>(&wipeout->Position), kRiderSoundRadius) < 0) {
        return;
    }
    int vol = interpolateSoundCurve(kSoundCurve_Wipeout, static_cast<int>(wipeout->LastLandSpeed));
    if (vol > 127) {
        vol = 127;
    }
    if (vol < 0) {
        vol = 0;
    }
    wipeout->WipeoutSlideVol = vol;
    SFX_Begin(SOUND_BANK_MAIN, kRaceSound_WipeoutSlide);
    OPTS_Vol(vol);
    OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_SFX));
    OPTS_Position(&wipeout->Position);
    OPTS_Viewport(GetClosestCamera(wipeout));
    OPTS_Ptr(wipeout);
    OPTS_Callback(reinterpret_cast<tSndPlayCallback>(&cBXAudio::HandleWipeoutSlide));
    OPTS_CloseOnEnd(false);
    wipeout->mWipeoutSlideHandle = SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", HandleWipeoutSlide__8cBXAudioP20cBankMonitorInstancef);
#ifdef SKIP_ASM
// Silences the slide while the rider is off the ground, and lets it go once the rider has no slide sound.
void cBXAudio::HandleWipeoutSlide(cBankMonitorInstance* Inst, float Time)
{
    cWipeOutMotion* wipeout = static_cast<cWipeOutMotion*>(Inst->mPtr);
    if (wipeout->mWipeoutSlideHandle < 0) {
        Inst->Reset();
    } else if (wipeout->InAirSec > 0.1f) {
        Inst->mBaseVol = 0;
    } else {
        Inst->mBaseVol = wipeout->WipeoutSlideVol;
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", WipeoutSlideEnd__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::WipeoutSlideEnd(cBoarder* rider)
{
    if (rider->mWipeoutSlideHandle >= 0) {
        gpBXAudio->BANKMONITOR_StopHandle(rider->mWipeoutSlideHandle, 0.75f, MONITOR_BANK);
        rider->mWipeoutSlideHandle = -1;
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", UnmuteBoardSounds__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::UnmuteBoardSounds(cBoarder* rider)
{
    rider->setBoardSoundsMuted(0);
}
#endif

INCLUDE_ASM("sound/bxaudio", Tweak__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::Tweak(cBoarder* rider)
{
    if (GetArcadeSFX() && rider->Driver == kDriver_Player) {
        SFX_Begin(SOUND_BANK_MAIN, kRaceSound_Tweak);
        OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_SFX));
        OPTS_Position(&rider->Position);
        OPTS_Viewport(GetClosestCamera(rider));
        SFX_End();
    }
}
#endif

void cBXAudio::OnGrabHeld(cBoarder* rider)
{
}

INCLUDE_ASM("sound/bxaudio", FadeRiderSound__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::FadeRiderSound(cBoarder* rider)
{
    int handle = RiderSoundHandles[rider->AIIndex];
    if (handle != -1) {
        cBankMonitorInstance* instance = BANKMONITOR_GetHandle(handle, MONITOR_BANK);
        if (instance) {
            instance->Fade(0.1f, -1, false);
        }
        RiderSoundHandles[rider->AIIndex] = -1;
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayReset__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::PlayReset(cBoarder* rider)
{
    SayReset(rider);
    SFX_Begin(SOUND_BANK_MAIN, kRaceSound_Reset);
    OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_SFX));
    SFX_End();
    STREAM_Purge(SOUND_STREAM_CHARACTER);
    EndMusicEvent();
    StopTunnelAmbience();
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayTrickGoalSound__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayTrickGoalSound()
{
    MONITOR_Create(250, static_cast<tMonitorCallback>(&cBankSys::Play2DCallback),
                   GetCurrAppliedVolumePtr(keVolumeControl_SFX), SOUND_BANK_MAIN, kRaceSound_TrickGoal, 127, 0);
    MONITOR_Create(500, static_cast<tMonitorCallback>(&cBankSys::Play2DCallback),
                   GetCurrAppliedVolumePtr(keVolumeControl_SFX), SOUND_BANK_MAIN, kRaceSound_TrickGoal, 127, 0);
    MONITOR_Create(750, static_cast<tMonitorCallback>(&cBankSys::Play2DCallback),
                   GetCurrAppliedVolumePtr(keVolumeControl_SFX), SOUND_BANK_MAIN, kRaceSound_TrickGoal, 127, 0);
}
#endif

void cBXAudio::func_002191B8()
{
}

INCLUDE_ASM("sound/bxaudio", StartTurboUseCheck__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::StartTurboUseCheck(cBoarder* rider)
{
    if (ReplayMode()) {
        return;
    }
    if (rider->Driver == kDriver_Player) {
        MONITOR_DestroyAll(reinterpret_cast<tMonitorCallback>(&cBXAudio::TurboUseCheck));
        if (mTurboRef == 0) {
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
    if (mTurboRef == 0 && rider->BoostPowerBar > 0.875f) {
        SayTurboUse(rider);
    }
    return 1;
}
#endif

INCLUDE_ASM("sound/bxaudio", TurboOn__8cBXAudioP8cBoarderi);
#ifdef SKIP_ASM
void cBXAudio::TurboOn(cBoarder* rider, int isPressed)
{
    if (!ReplayMode() && rider->Driver == kDriver_Player) {
        MONITOR_DestroyAll(reinterpret_cast<tMonitorCallback>(&cBXAudio::TurboUseCheck));
        int patch = kRaceSound_TurboLow;
        if (rider->BoostPowerBar > kBoostLevelHigh) {
            patch = kRaceSound_TurboHigh;
        } else if (rider->BoostPowerBar > kBoostLevelMedium) {
            patch = kRaceSound_TurboMiddle;
        }
        if (mTurboRef == 0) {
            SFX_Begin(SOUND_BANK_MAIN, patch);
            OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_SFX));
            mTurboHandle = SFX_End();
        }
        if (isPressed) {
            SFX_Begin(SOUND_BANK_MAIN, patch - kRaceSound_TurboHigh + kRaceSound_TurboPress);
            OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_SFX));
            SFX_End();
        }
        mTurboRef++;
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", TurboOff__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::TurboOff(cBoarder* rider)
{
    if (!ReplayMode() && rider->Driver == kDriver_Player) {
        if (--mTurboRef <= 0) {
            if (mTurboRef == 0) {
                BANKMONITOR_StopHandle(mTurboHandle, 0.0f, MONITOR_BANK);
            }
            mTurboRef = 0;
        }
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", TurboDeny__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::TurboDeny(cBoarder* rider)
{
    if (rider->Driver == kDriver_Player) {
        MONITOR_DestroyAll(reinterpret_cast<tMonitorCallback>(&cBXAudio::TurboUseCheck));
        SFX_Begin(SOUND_BANK_MAIN, kRaceSound_TurboDeny);
        OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_SFX));
        SFX_End();
        SayTurboDeny(rider);
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", ChangePosition__8cBXAudioP8cBoarderT1T1ii);
#ifdef SKIP_ASM
void cBXAudio::ChangePosition(cBoarder* rider1, cBoarder* rider2, cBoarder* rider3, int from, int to)
{
    if (rider1->Driver != kDriver_Player && GetFocusRider(-1) != rider1) {
        return;
    }
    if (to == 0 && !PlayHistoryExists(0)) {
        SFX_Begin(SOUND_BANK_MAIN, kRaceSound_FirstPlace);
        OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_SFX));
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
void cBXAudio::PlayMultiplierSound(float multiplier)
{
    int patch = kRaceSound_Multiplier;
    if (multiplier >= 3.0f) {
        patch = kRaceSound_Multiplier3;
    }
    if (multiplier >= 5.0f) {
        patch = kRaceSound_Multiplier5;
    }
    SFX_Begin(SOUND_BANK_MAIN, patch);
    OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_SFX));
    SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayTimeBonusSound__8cBXAudiof);
#ifdef SKIP_ASM
void cBXAudio::PlayTimeBonusSound(float seconds)
{
    int patch = kRaceSound_TimeBonus;
    if (seconds >= 5.0f) {
        patch = kRaceSound_TimeBonus5;
    }
    if (seconds >= 10.0f) {
        patch = kRaceSound_TimeBonus10;
    }
    SFX_Begin(SOUND_BANK_MAIN, patch);
    OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_SFX));
    SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayPointsCount__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayPointsCount()
{
    SNDSYS_entercritical();
    int over = SNDover(PointsCountHandle) != 0;
    SNDSYS_leavecritical();
    if (!over) {
        BANKMONITOR_StopHandle(PointsCountHandle, 0.0f, MONITOR_BANK);
    }
    SFX_Begin(SOUND_BANK_MAIN, kRaceSound_PointsCount);
    OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_SFX));
    PointsCountHandle = SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", ClearBankUse__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::ClearBankUse()
{
    for (int i = MAX_AMBIENCE_BANKS - 1; i >= 0; i--) {
        BankLoaded[i] = 0;
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", FillBankNames__8cBXAudioPc);
#ifdef SKIP_ASM
void cBXAudio::FillBankNames(char* names)
{
    int i;
    for (i = 0; i < NumBankNames; i++) {
        libc__strcpy_newlib_(names + i * BANK_NAME_SIZE, BankNames[i]);
    }
    for (i = NumBankNames; i < MAX_AMBIENCE_BANKS; i++) {
        sprintf(&names[i * BANK_NAME_SIZE], "Unused bank %d", i);
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", LoadAmbienceBank__8cBXAudioi);
#ifdef SKIP_ASM
int cBXAudio::LoadAmbienceBank(int index)
{
    int bank = SOUND_BANK_SWAP;
    if (!BankLoaded[index]) {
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
        BankLoaded[index] = 1;
        BANK_AsyncLoad(bank, BankNames[index], MEMF_FROMTOP);
        return -1;
    }
    return -1;
}
#endif

INCLUDE_ASM("sound/bxaudio", FindBank__8cBXAudioPc);
#ifdef SKIP_ASM
int cBXAudio::FindBank(char* name)
{
    for (int i = 0; i < MAX_AMBIENCE_BANKS; i++) {
        if (libc__strcmp(name, BankNames[i]) == 0) {
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("sound/bxaudio", GetSlipSpeed__FP8cBoarder);
#ifdef SKIP_ASM
int GetSlipSpeed(cBoarder* rider)
{
    int speed = EA::Math::floatToInt(static_cast<t4Vector&>(rider->SlipDir) *
                                     static_cast<t4Vector&>(rider->Velocity));
    return speed < 0 ? -speed : speed;
}
#endif

INCLUDE_ASM("sound/bxaudio", GetDigForce__FP8cBoarder);
#ifdef SKIP_ASM
// Descriptive name: the size of the rider's dig force as a whole number.
int GetDigForce(cBoarder* rider)
{
    int force = EA::Math::floatToInt(rider->DigForce);
    return force < 0 ? -force : force;
}
#endif

INCLUDE_ASM("sound/bxaudio", GetLeanAmount__FP8cBoarder);
#ifdef SKIP_ASM
// Descriptive name: how far the rider leans, from 0 to 127.
int GetLeanAmount(cBoarder* rider)
{
    int lean = EA::Math::floatToInt(rider->Lean.X * 127.0f);
    return lean < 0 ? -lean : lean;
}
#endif

INCLUDE_ASM("sound/bxaudio", GetBoardAmount__FP8cBoarder);
#ifdef SKIP_ASM
// Descriptive name: the slip and the dig together.
int GetBoardAmount(cBoarder* rider)
{
    int slip = GetSlipSpeed(rider);
    int dig = GetDigForce(rider);
    return (slip >> 2) + (dig << 1);
}
#endif

INCLUDE_ASM("sound/bxaudio", GetBendAmount__FP8cBoarder);
#ifdef SKIP_ASM
// Descriptive name: the board value plus the slip.
int GetBendAmount(cBoarder* rider)
{
    int board = GetBoardAmount(rider);
    return board + GetSlipSpeed(rider);
}
#endif

INCLUDE_ASM("sound/bxaudio", CompileBoardProgram__FP10tBoardProgP10FileParserPCcT2);
#ifdef SKIP_ASM
// Descriptive name: appends a byte to a sound program.
#define EMIT(program, byte) program->Code[program->CodePos++] = byte

// Descriptive name: appends an int to a sound program, low byte first.
static inline void emitInt(tBoardProg* program, int value)
{
    for (int i = 0; i < 4; i++) {
        program->Code[program->CodePos++] = value;
        value >>= 8;
    }
}

// Compiles the surface's section for the given sound into a byte program (RunBoardProgram runs it).
tBoardProg* CompileBoardProgram(tBoardProg* program, FileParser* file, const char* surface, const char* sound)
{
    unsigned char code[0x400];
    program->CodePos = 0;
    program->StackDepth = 0;
    file->rewind();
    program->Code = code;
    file->FindSection(surface);
    file->FindSection(sound);
    while (!file->IsEOF()) {
        char* name = file->GetName();
        if (stricmp_("LOAD", name) == 0) {
            EMIT(program, BOARD_OP_LOAD);
            name = file->GetName();
            if (stricmp_("SLIP", name) == 0) {
                EMIT(program, BOARD_INPUT_SLIP);
            } else if (stricmp_("DIG", name) == 0) {
                EMIT(program, BOARD_INPUT_DIG);
            } else if (stricmp_("LEAN", name) == 0) {
                EMIT(program, BOARD_INPUT_LEAN);
            } else if (stricmp_("BOARD", name) == 0) {
                EMIT(program, BOARD_INPUT_BOARD);
            } else if (stricmp_("BEND", name) == 0) {
                EMIT(program, BOARD_INPUT_BEND);
            }
        } else if (stricmp_("LOADCONST", name) == 0) {
            EMIT(program, BOARD_OP_LOAD_CONST);
            emitInt(program, file->GetInt());
        } else if (stricmp_("MAP", name) == 0) {
            EMIT(program, BOARD_OP_MAP);
            emitInt(program, file->GetInt());
        } else if (stricmp_("SQUARE", name) == 0) {
            EMIT(program, BOARD_OP_SQUARE);
        } else if (stricmp_("SQRT", name) == 0) {
            EMIT(program, BOARD_OP_SQRT);
        } else if (stricmp_("LOG", name) == 0) {
            EMIT(program, BOARD_OP_LOG);
        } else if (stricmp_("ADD", name) == 0) {
            EMIT(program, BOARD_OP_ADD);
            emitInt(program, file->GetInt());
        } else if (stricmp_("SUB", name) == 0) {
            EMIT(program, BOARD_OP_SUB);
            emitInt(program, file->GetInt());
        } else if (stricmp_("MUL", name) == 0) {
            EMIT(program, BOARD_OP_MUL);
            emitInt(program, file->GetInt());
        } else if (stricmp_("DIV", name) == 0) {
            EMIT(program, BOARD_OP_DIV);
            emitInt(program, file->GetInt());
        } else if (stricmp_("NEG", name) == 0) {
            EMIT(program, BOARD_OP_NEG);
        } else if (stricmp_("ABS", name) == 0) {
            EMIT(program, BOARD_OP_ABS);
        } else if (stricmp_("BOUND", name) == 0) {
            EMIT(program, BOARD_OP_BOUND);
            emitInt(program, file->GetInt());
            emitInt(program, file->GetInt());
        } else if (stricmp_("PUSH", name) == 0) {
            EMIT(program, BOARD_OP_PUSH);
        } else if (stricmp_("POP", name) == 0) {
            EMIT(program, BOARD_OP_POP);
        } else if (stricmp_("SADD", name) == 0) {
            EMIT(program, BOARD_OP_SADD);
        } else if (stricmp_("SSUB", name) == 0) {
            EMIT(program, BOARD_OP_SSUB);
        } else if (stricmp_("SMUL", name) == 0) {
            EMIT(program, BOARD_OP_SMUL);
        } else if (stricmp_("SDIV", name) == 0) {
            EMIT(program, BOARD_OP_SDIV);
        } else if (stricmp_("ASSIGNVOL", name) == 0) {
            EMIT(program, BOARD_OP_ASSIGN_VOL);
        } else if (stricmp_("ASSIGNBEND", name) == 0) {
            EMIT(program, BOARD_OP_ASSIGN_BEND);
        }
    }
    EMIT(program, BOARD_OP_END);
    unsigned char* block = new ("BoardProg", 0) unsigned char[program->CodePos];
    memcpy(block, code, program->CodePos);
    program->Code = block;
    return program;
}
#endif

INCLUDE_ASM("sound/bxaudio", RunBoardProgram__FP10tBoardProgP8cBoarderPiT2);
#ifdef SKIP_ASM
// Descriptive name: reads the int emitInt wrote.
static inline int readInt(tBoardProg* program)
{
    int value = 0;
    for (int i = 0; i < 4; i++) {
        value |= program->Code[program->CodePos++] << (i * 8);
    }
    return value;
}

// Descriptive name: puts a value on the program's stack.
static inline void push(tBoardProg* program, int value)
{
    program->Stack[program->StackDepth++] = value;
}

// Descriptive name: takes the last value off the program's stack.
static inline int pop(tBoardProg* program)
{
    return program->Stack[--program->StackDepth];
}

// Runs a surface's sound program (CompileBoardProgram compiles it) for the rider, giving the volume and the bend.
void RunBoardProgram(tBoardProg* program, cBoarder* rider, int* vol, int* bend)
{
    bool done = false;
    program->CodePos = 0;
    program->StackDepth = 0;
    while (!done) {
        switch (program->Code[program->CodePos++]) {
        case BOARD_OP_LOAD:
            switch (program->Code[program->CodePos++]) {
            case BOARD_INPUT_SLIP:
                program->Value = GetSlipSpeed(rider);
                break;
            case BOARD_INPUT_DIG:
                program->Value = GetDigForce(rider);
                break;
            case BOARD_INPUT_LEAN:
                program->Value = GetLeanAmount(rider);
                break;
            case BOARD_INPUT_BOARD:
                program->Value = GetBoardAmount(rider);
                break;
            case BOARD_INPUT_BEND:
                program->Value = GetBendAmount(rider);
                break;
            }
            break;
        case BOARD_OP_LOAD_CONST:
            program->Value = readInt(program);
            break;
        case BOARD_OP_MAP: {
            int range = readInt(program);
            program->Value = BXAUDIO_SCALE(program->Value, range);
            break;
        }
        case BOARD_OP_SQUARE:
            program->Value = program->Value * program->Value;
            break;
        case BOARD_OP_SQRT:
            program->Value = EA::Math::floatToInt(EA::Math::fSqrt(static_cast<float>(program->Value)));
            break;
        case BOARD_OP_LOG:
            break;
        case BOARD_OP_ADD:
            program->Value += readInt(program);
            break;
        case BOARD_OP_SUB:
            program->Value -= readInt(program);
            break;
        case BOARD_OP_MUL:
            program->Value *= readInt(program);
            break;
        case BOARD_OP_DIV:
            program->Value /= readInt(program);
            break;
        case BOARD_OP_NEG:
            program->Value = -program->Value;
            break;
        case BOARD_OP_ABS:
            if (program->Value < 0) {
                program->Value = -program->Value;
            }
            break;
        case BOARD_OP_BOUND: {
            int low = readInt(program);
            int high = readInt(program);
            program->Value = BXAUDIO_CLAMP(program->Value, low, high);
            break;
        }
        case BOARD_OP_PUSH:
            push(program, program->Value);
            break;
        case BOARD_OP_POP:
            program->Value = pop(program);
            break;
        case BOARD_OP_SADD: {
            int a = pop(program);
            int b = pop(program);
            push(program, a + b);
            break;
        }
        case BOARD_OP_SSUB: {
            int a = pop(program);
            int b = pop(program);
            push(program, a - b);
            break;
        }
        case BOARD_OP_SMUL: {
            int a = pop(program);
            int b = pop(program);
            push(program, a * b);
            break;
        }
        case BOARD_OP_SDIV: {
            int a = pop(program);
            int b = pop(program);
            push(program, a / b);
            break;
        }
        case BOARD_OP_ASSIGN_VOL:
            *vol = program->Value;
            break;
        case BOARD_OP_ASSIGN_BEND:
            *bend = program->Value;
            break;
        case BOARD_OP_END:
            done = true;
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
    int bend = SOUND_BEND_NONE;
    if (rider->MotionState == MS_Ground) {
        int speed = GetSlipSpeed(rider);
        vol = interpolateSoundCurve(kSoundCurve_ChatterVolume, speed);
        bend = interpolateSoundCurve(kSoundCurve_ChatterBend, speed);
    }
    if (rider->BoardSoundsMuted != 0) {
        vol = 0;
        bend = 0;
    }
    int step = rider->takeBoardSoundStep();
    if (step > 0) {
        vol /= step;
    }
    Inst->UpdateVol(vol);
    Inst->SetPitchBend(bend);
}
#endif

INCLUDE_ASM("sound/bxaudio", HandleGlide__8cBXAudioP20cBankMonitorInstancef);
#ifdef SKIP_ASM
void cBXAudio::HandleGlide(cBankMonitorInstance* Inst, float Time)
{
    cBoarder* rider = static_cast<cBoarder*>(Inst->mPtr);
    int state = rider->MotionState;
    if (state != rider->SoundMotionState) {
        rider->SoundMotionState = state;
        if (state != MS_Air) {
            MUSIC_StopBeatMonitor(0);
        }
    }
    int vol = 0;
    int bend = SOUND_BEND_NONE;
    if (state != MS_Air) {
        int surface = Surface(rider);
        if (surface != rider->GlideSurface) {
            rider->GlideSurface = surface;
            Inst->Reset();
            BeginGlide(rider, surface);
        } else {
            RunBoardProgram(&GlidePrograms[surface], rider, &vol, &bend);
        }
    }
    if (rider->BoardSoundsMuted != 0) {
        vol = 0;
        bend = 0;
    }
    int step = rider->takeBoardSoundStep();
    if (step > 0) {
        vol /= step;
    }
    Inst->UpdateVol(vol);
    Inst->SetPitchBend(bend);
}
#endif

INCLUDE_ASM("sound/bxaudio", HandleAIGlide__8cBXAudioP20cBankMonitorInstancef);
#ifdef SKIP_ASM
void cBXAudio::HandleAIGlide(cBankMonitorInstance* Inst, float Time)
{
    cBoarder* rider = static_cast<cBoarder*>(Inst->mPtr);
    int state = rider->MotionState;
    if (state != rider->SoundMotionState) {
        rider->SoundMotionState = state;
    }
    int vol = 0;
    int bend = SOUND_BEND_NONE;
    if (state < MS_Static) {
        if (state >= MS_Ground) {
            int surface = Surface(rider);
            if (surface != rider->GlideSurface) {
                rider->GlideSurface = surface;
                Inst->Reset();
                BeginGlide(rider, Surface(rider));
            }
            RunBoardProgram(&AIGlidePrograms[Surface(rider)], rider, &vol, &bend);
        }
    }
    Inst->UpdateVol(vol);
    Inst->SetPitchBend(bend);
}
#endif

INCLUDE_ASM("sound/bxaudio", HandleCarve__8cBXAudioP20cBankMonitorInstancef);
#ifdef SKIP_ASM
void cBXAudio::HandleCarve(cBankMonitorInstance* Inst, float Time)
{
    cBoarder* rider = static_cast<cBoarder*>(Inst->mPtr);
    int vol = 0;
    int bend = SOUND_BEND_NONE;
    if (rider->MotionState != MS_Air) {
        int surface = Surface(rider);
        if (surface != rider->CarveSurface) {
            rider->CarveSurface = surface;
            Inst->Reset();
            BeginCarve(rider, Surface(rider));
        } else {
            RunBoardProgram(&CarvePrograms[Surface(rider)], rider, &vol, &bend);
        }
    }
    if (rider->BoardSoundsMuted != 0) {
        vol = 0;
        bend = 0;
    }
    int step = rider->takeBoardSoundStep();
    if (step > 0) {
        vol /= step;
    }
    Inst->UpdateVol(vol);
    Inst->SetPitchBend(bend);
}
#endif

INCLUDE_ASM("sound/bxaudio", UpdateJumpFade__8cBXAudio);
#ifdef SKIP_ASM
// Descriptive name: gWindFadesMusic as it was in the last update.
extern int gWindFadedMusic;

// Fades the music out, and the wind in, while the focused rider is on a long jump.
void cBXAudio::UpdateJumpFade()
{
    cBoarder* rider = GetFocusRider(-1);
    float airTime = rider->MotionState == MS_Air ? rider->AirPredictor.getTotalAirTime() : 0.0f;
    if (!BeatTracking) {
        BeatVolume = 0.0f;
    } else {
        BeatVolume = *GetCurrAppliedVolumePtr(keVolumeControl_Uber);
    }
    gWindFadedMusic = gWindFadesMusic;
    gWindFadesMusic = 0;
    if (!ReplayMode() && airTime > 1.5f) {
        // The longer the jump, the quieter the music gets. It gets there at the top.
        int lowest = 16;
        if (gGameData.Roster.Course == kVenueUntracked) {
            lowest = 50;
        }
        cAirPredictor* jump = &rider->AirPredictor;
        float time = jump->CurAirTime;
        float fadeEnd = jump->ApexTimeLeft * 0.5f;
        fadeEnd += time;
        gWindFadesMusic = 1;
        float level = (1.0f - (1.0f - lowest / 127.0f) * airTime * 0.5f) * 127.0f;
        level = BXAUDIO_CLAMP(level, lowest, 127.0f);
        if (time < fadeEnd) {
            float part = time / fadeEnd;
            float fade = 127.0f - (127 - lowest) * part;
            signed char vol = static_cast<signed char>(BXAUDIO_CLAMP(fade, lowest, 127.0f));
            if (!BeatTracking) {
                BeatVolume = (127 - (vol - lowest)) / 127.0f * *GetCurrAppliedVolumePtr(keVolumeControl_Music);
            }
            fade = 127.0f - (127.0f - level) * part;
            vol = static_cast<signed char>(BXAUDIO_CLAMP(fade, level, 127.0f));
            mWindVolume = (127 - vol) / 127.0f;
            MUSIC_SetVolume(vol);
        } else {
            mWindVolume = (127.0f - level) / 127.0f;
            MUSIC_SetVolume(static_cast<signed char>(level));
            if (!BeatTracking) {
                BeatVolume = *GetCurrAppliedVolumePtr(keVolumeControl_Music);
            }
        }
        mWindVolume *= *GetCurrAppliedVolumePtr(keVolumeControl_SFX);
        if (!gWindFadedMusic) {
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
    if (mPreset == kSoundPreset_TastyMix) {
        mPreset = kSoundPreset_NoSound;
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
    if (mPreset == kSoundPreset_Count) {
        mPreset = kSoundPreset_TastyMix;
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
    case kSoundPreset_TastyMix:
        SetCurrVolume(keVolumeControl_Music, kLevel);
        SetCurrVolume(keVolumeControl_SFX, kLevel);
        SetCurrVolume(keVolumeControl_PA, kLevel);
        SetCurrVolume(keVolumeControl_Character, kLevel);
        SetArcadeSFX(1);
        SetSpeechAmount(kLevel);
        break;
    case kSoundPreset_NoSpeech:
        SetCurrVolume(keVolumeControl_Music, kLevel);
        SetCurrVolume(keVolumeControl_SFX, kLevel);
        SetCurrVolume(keVolumeControl_PA, 0.0f);
        SetCurrVolume(keVolumeControl_Character, 0.0f);
        SetSpeechAmount(0.0f);
        SetArcadeSFX(1);
        break;
    case kSoundPreset_NoMusic:
        SetCurrVolume(keVolumeControl_Music, 0.0f);
        SetCurrVolume(keVolumeControl_SFX, kLevel);
        SetCurrVolume(keVolumeControl_PA, kLevel);
        SetCurrVolume(keVolumeControl_Character, kLevel);
        SetSpeechAmount(kLevel);
        SetArcadeSFX(1);
        break;
    case kSoundPreset_SFXOnly:
        SetCurrVolume(keVolumeControl_Music, 0.0f);
        SetCurrVolume(keVolumeControl_SFX, kLevel);
        SetCurrVolume(keVolumeControl_PA, 0.0f);
        SetCurrVolume(keVolumeControl_Character, 0.0f);
        SetSpeechAmount(0.0f);
        SetArcadeSFX(1);
        break;
    case kSoundPreset_MusicOnly:
        SetCurrVolume(keVolumeControl_Music, kLevel);
        SetCurrVolume(keVolumeControl_SFX, 0.0f);
        SetCurrVolume(keVolumeControl_PA, 0.0f);
        SetCurrVolume(keVolumeControl_Character, 0.0f);
        SetSpeechAmount(0.0f);
        SetArcadeSFX(1);
        break;
    case kSoundPreset_NoSound:
        SetCurrVolume(keVolumeControl_Music, 0.0f);
        SetCurrVolume(keVolumeControl_SFX, 0.0f);
        SetCurrVolume(keVolumeControl_PA, 0.0f);
        SetCurrVolume(keVolumeControl_Character, 0.0f);
        SetSpeechAmount(0.0f);
        SetArcadeSFX(0);
        break;
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", ReplayMode__8cBXAudio);
#ifdef SKIP_ASM
int cBXAudio::ReplayMode()
{
    cReplay* replay = cAppMan::TheAppMan->Game->Replay;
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
    if (cAppMan::TheAppMan->Game) {
        return &cAppMan::TheAppMan->Game->getView(viewport)->View.Position;
    }
    cList* scene = &cAppMan::TheAppMan->FE3D->Scene;
    cFE3DThing* camera = static_cast<cFE3DThing*>(findByHashName(scene, bxStringHash("cFE3DCameraAnimated")));
    return &camera->Position;
}
#endif

INCLUDE_ASM("sound/bxaudio", GetNumViews__8cBXAudio);
#ifdef SKIP_ASM
int cBXAudio::GetNumViews()
{
    cGame* game = cAppMan::TheAppMan->Game;
    if (game) {
        return game->NumViews;
    }
    return 1;
}
#endif

// Descriptive name: the rider comes into one of the course's three music sections; its music starts if none is on.
#define ENTER_MUSIC_SECTION(entered, section, phraseSection, number, startEvent) \
    entered = number; \
    if (section == 0) { \
        section = number; \
        phraseSection = number; \
        MUSIC_Event(startEvent); \
    }

// Descriptive name: ends the music of one of the three sections if the rider is still out of it.
#define LEAVE_MUSIC_SECTION(isOut, section, phraseSection, endEvent) \
    if (isOut) { \
        section = 0; \
        phraseSection = 0; \
        MUSIC_Event(endEvent); \
    }

INCLUDE_ASM("sound/bxaudio", RiderMusicEvent__8cBXAudioP8cBoarderPii);
#ifdef SKIP_ASM
void cBXAudio::RiderMusicEvent(cBoarder* rider, int* event, int start)
{
    if (start) {
        if (rider == GetFocusRider(-1)) {
            MusicSectionRider = rider;
            switch (*event) {
            case PE_MusicSection1:
                ENTER_MUSIC_SECTION(SectionEntered, MusicSection, PhraseSection, 1, RACE_MUSIC_SECTION1_START)
                break;
            case PE_MusicInnerSection1:
                InnerSectionEntered = 1;
                if (MusicSection == 1) {
                    MusicInnerSection = 1;
                }
                break;
            case PE_MusicSection2:
                ENTER_MUSIC_SECTION(SectionEntered, MusicSection, PhraseSection, 2, RACE_MUSIC_SECTION2_START)
                break;
            case PE_MusicInnerSection2:
                InnerSectionEntered = 2;
                if (MusicSection == 2) {
                    MusicInnerSection = 2;
                }
                break;
            case PE_MusicSection3:
                ENTER_MUSIC_SECTION(SectionEntered, MusicSection, PhraseSection, 3, RACE_MUSIC_SECTION3_START)
                break;
            case PE_MusicInnerSection3:
                InnerSectionEntered = 3;
                if (MusicSection == 3) {
                    MusicInnerSection = 3;
                }
                break;
            }
        }
    } else if (rider == MusicSectionRider) {
        switch (*event) {
        case PE_MusicSection1:
            if (MusicSection == 1) {
                SectionEntered = 0;
                DelayMusicEvent(event);
            }
            break;
        case PE_MusicInnerSection1:
            if (MusicInnerSection == 1) {
                InnerSectionEntered = 0;
                DelayMusicEvent(event);
            }
            break;
        case PE_MusicSection2:
            if (MusicSection == 2) {
                SectionEntered = 0;
                DelayMusicEvent(event);
            }
            break;
        case PE_MusicInnerSection2:
            if (MusicInnerSection == 2) {
                InnerSectionEntered = 0;
                DelayMusicEvent(event);
            }
            break;
        case PE_MusicSection3:
            if (MusicSection == 3) {
                SectionEntered = 0;
                DelayMusicEvent(event);
            }
            break;
        case PE_MusicInnerSection3:
            if (MusicInnerSection == 3) {
                InnerSectionEntered = 0;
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
    case PE_MusicSection1:
        LEAVE_MUSIC_SECTION(SectionEntered != 1 && MusicInnerSection == 0, MusicSection, PhraseSection,
                            RACE_MUSIC_SECTION1_END)
        break;
    case PE_MusicInnerSection1:
        if (InnerSectionEntered != 1) {
            MusicSection = 0;
            PhraseSection = 0;
            MusicInnerSection = 0;
            MUSIC_Event(RACE_MUSIC_SECTION1_END);
        }
        break;
    case PE_MusicSection2:
        LEAVE_MUSIC_SECTION(SectionEntered != 2 && MusicInnerSection == 0, MusicSection, PhraseSection,
                            RACE_MUSIC_SECTION2_END)
        break;
    case PE_MusicInnerSection2:
        if (InnerSectionEntered != 2) {
            MusicSection = 0;
            PhraseSection = 0;
            MusicInnerSection = 0;
            MUSIC_Event(RACE_MUSIC_SECTION2_END);
        }
        break;
    case PE_MusicSection3:
        LEAVE_MUSIC_SECTION(SectionEntered != 3 && MusicInnerSection == 0, MusicSection, PhraseSection,
                            RACE_MUSIC_SECTION3_END)
        break;
    case PE_MusicInnerSection3:
        if (InnerSectionEntered != 3) {
            MusicSection = 0;
            PhraseSection = 0;
            MusicInnerSection = 0;
            MUSIC_Event(RACE_MUSIC_SECTION3_END);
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
    if (MusicSection > 0) {
        MUSIC_Event(MusicSection * 2); // RACE_MUSIC_SECTION1_END and the other two
        MusicSection = 0;
        PhraseSection = 0;
        MusicInnerSection = 0;
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", LoadAmbienceNames__8cBXAudioPCc);
#ifdef SKIP_ASM
void cBXAudio::LoadAmbienceNames(const char* path)
{
    char name[0x40];
    FileParser file(path, MEMF_FROMTOP);
    if (file.FindSection("GLOBAL")) {
        while (!file.IsEOF()) {
            file.AssignString(file.GetName(), name);
            libc__strcpy_newlib_(BankNames[NumBankNames++], name);
        }
    }
    gWorldTriggerManager->LoadChantBanks(path);
}
#endif

INCLUDE_ASM("sound/bxaudio", ScaleByRatio__8cBXAudioiii);
#ifdef SKIP_ASM
int cBXAudio::ScaleByRatio(int value, int range, int newRange)
{
    return value * newRange / range;
}
#endif

INCLUDE_ASM("sound/bxaudio", StartUberBeat__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::StartUberBeat(cBoarder* rider)
{
    if (mArcadeSFX && mSongInstance && mSongPlaying) {
        if (ReplayMode()) {
            return;
        }
        if (rider->FinishTime < 0 && GetFocusRider(-1) == rider) {
            UberBeatRider = rider;
            if (MusicSection == 0) {
                UberBeatVolume = 127;
            } else {
                UberBeatVolume = 90;
            }
            startBeatTracking(rider);
            SayUberStart(rider);
        }
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", StopUberBeat__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::StopUberBeat()
{
    UberBeatRider = 0;
    stopBeatTracking();
}
#endif

INCLUDE_ASM("sound/bxaudio", UpdateUberBeat__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::UpdateUberBeat()
{
    if (BeatTracking) {
        int done = UberBeatRider->UberStateSec <= 0.0f;
        if (done) {
            StopUberBeat();
        }
    }
    if (!MaxPowerRider) {
        return;
    }
    if (UberLandedPending && NumUberTricks < MaxPowerRider->RiderMetrix.Totals.NumUberTricks) {
        StopUberBeat();
        PlayUberLanded();
        NumUberTricks = MaxPowerRider->RiderMetrix.Totals.NumUberTricks;
        UberExpirePending = 0;
        UberLandedPending = 0;
        UberEndingPending = 0;
        MaxPowerRider = 0;
    }
    if (UberExpirePending && MaxPowerRider->UberStateSec <= 0.0f) {
        PlayUberExpired();
        UberEndingPending = 0;
        UberExpirePending = 0;
        MaxPowerRider = 0;
    }
    if (UberEndingPending && MaxPowerRider->UberStateSec < 2.7f) {
        StopUberBeat();
        PlayUberEnding();
        UberEndingPending = 0;
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayTitleTransition__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayTitleTransition()
{
    SFX_Play2D(SOUND_BANK_MAIN, kFrontEndSound_PanelClose);
    TransitionSoundHandle = SFX_Play2D(SOUND_BANK_MAIN, kFrontEndSound_TitleTransition);
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayCharacterTransition__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayCharacterTransition()
{
    TransitionSoundHandle = SFX_Play2D(SOUND_BANK_MAIN, kFrontEndSound_CharacterTransition);
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayVenueTransition__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayVenueTransition()
{
    TransitionSoundHandle = SFX_Play2D(SOUND_BANK_MAIN, kFrontEndSound_VenueTransition);
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayDVDContentTransition__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayDVDContentTransition()
{
    TransitionSoundHandle = SFX_Play2D(SOUND_BANK_MAIN, kFrontEndSound_Select);
}
#endif

void cBXAudio::PlayTransitionBack()
{
}

INCLUDE_ASM("sound/bxaudio", PlaySongFadeSound__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlaySongFadeSound()
{
    SFX_Play2D(SOUND_BANK_MAIN, kFrontEndSound_CharacterTransition);
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayOptionsTransition__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayOptionsTransition()
{
    PlayFrontEndMove();
    if (FrontEndPart == MUSIC_TITLE) {
        PanelOpenWanted = 1;
        PlayPanelOpen();
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", StopTransitionSound__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::StopTransitionSound()
{
    if (TransitionSoundHandle) {
        SNDSYS_entercritical();
        int over = SNDover(TransitionSoundHandle) != 0;
        SNDSYS_leavecritical();
        if (!over) {
            BANKMONITOR_StopHandle(TransitionSoundHandle, 0.5f, MONITOR_BANK);
        }
        TransitionSoundHandle = 0;
        PanelOpenWanted = 1;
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
    SetCurrVolume(keVolumeControl_Master, GetCurrSetVolume(keVolumeControl_Master));
    SetCurrVolume(keVolumeControl_Music, GetCurrSetVolume(keVolumeControl_Music));
    SetCurrVolume(keVolumeControl_PA, GetCurrSetVolume(keVolumeControl_PA));
    SetCurrVolume(keVolumeControl_Character, GetCurrSetVolume(keVolumeControl_Character));
    SetCurrVolume(keVolumeControl_SFX, GetCurrSetVolume(keVolumeControl_SFX));
    SetCurrVolume(keVolumeControl_Jukebox, GetCurrSetVolume(keVolumeControl_Jukebox));
    SetCurrVolume(keVolumeControl_Uber, GetCurrSetVolume(keVolumeControl_Uber));
}
#endif

INCLUDE_ASM("sound/bxaudio", LoadJukeboxNames__8cBXAudioPCc);
#ifdef SKIP_ASM
void cBXAudio::LoadJukeboxNames(const char* path)
{
    char name[0x40];
    FileParser file(path, MEMF_FROMTOP);
    if (file.FindSection("GLOBAL")) {
        while (!file.IsEOF()) {
            file.AssignString(file.GetName(), name);
            libc__strcpy_newlib_(JukeboxSongs[NumJukeboxSongs++], name);
        }
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", StartJukebox__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::StartJukebox()
{
    MUSIC_FadeVolume(0, 0.5f);
    STREAM_Create(SOUND_STREAM_AMBIENCE, GetCurrAppliedVolumePtr(keVolumeControl_Jukebox), MEMF_FROMTOP, 220 * 1024);
    STREAM_SetBigFile(SOUND_STREAM_AMBIENCE, "data/audio/jukebox.big");
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayJukeboxSong__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::PlayJukeboxSong(int index)
{
    if (index < NumJukeboxSongs) {
        char* name = JukeboxSongs[index];
        if (libc__strcmp(name, "") != 0) {
            STREAM_Queue(SOUND_STREAM_AMBIENCE, 2000, name, 0);
        }
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", StopJukeboxSong__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::StopJukeboxSong()
{
    STREAM_Purge(SOUND_STREAM_AMBIENCE);
}
#endif

INCLUDE_ASM("sound/bxaudio", IsJukeboxSongDone__8cBXAudio);
#ifdef SKIP_ASM
int cBXAudio::IsJukeboxSongDone()
{
    int result = 0;
    if (STREAM_Requests(SOUND_STREAM_AMBIENCE) == 0) {
        result = STREAM_Playing(SOUND_STREAM_AMBIENCE) == 0;
    }
    return result;
}
#endif

INCLUDE_ASM("sound/bxaudio", EndJukebox__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::EndJukebox()
{
    STREAM_Destroy(SOUND_STREAM_AMBIENCE);
    MUSIC_FadeVolume(127, 0.5f);
}
#endif

INCLUDE_ASM("sound/bxaudio", RequestTunnelAmbience__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::RequestTunnelAmbience(int kind)
{
    TunnelSoundKind = kind;
    TunnelSoundRequested = 1;
}
#endif

INCLUDE_ASM("sound/bxaudio", StartTunnelAmbience__8cBXAudio);
#ifdef SKIP_ASM
// Starts the tunnel or river sound that was asked for, once its bank is there.
void cBXAudio::StartTunnelAmbience()
{
    if (!TunnelSoundRequested) {
        return;
    }
    int bank;
    if (TunnelSoundKind == kTunnelSound_Tunnel) {
        bank = FindBank("|data\\audio\\Tunnel1.bnk");
    } else if (TunnelSoundKind == kTunnelSound_SmallRiver) {
        bank = FindBank("|data\\audio\\RiverSmall.bnk");
    } else if (TunnelSoundKind == kTunnelSound_Track) {
        SFX_Begin(SOUND_BANK_TRACK, 9);
        OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_SFX));
        TunnelSoundHandle = SFX_End();
        TunnelSoundRequested = 0;
        return;
    } else {
        bank = FindBank("|data\\audio\\Tunnel1.bnk");
    }
    if (LoadAmbienceBank(bank) == 1) {
        SFX_Begin(SOUND_BANK_SWAP, 0);
        OPTS_Vol(35);
        OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_SFX));
        TunnelSoundHandle = SFX_End();
        TunnelSoundRequested = 0;
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", StopTunnelAmbience__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::StopTunnelAmbience()
{
    if (TunnelSoundHandle >= 0) {
        gpBXAudio->BANKMONITOR_StopHandle(TunnelSoundHandle, 2.0f, MONITOR_BANK);
    }
    TunnelSoundHandle = -1;
}
#endif

INCLUDE_ASM("sound/bxaudio", DuckToStream__8cBXAudioif);
#ifdef SKIP_ASM
void cBXAudio::DuckToStream(int stream, float level)
{
    if (stream == SOUND_STREAM_NONE) {
        if (mStreamIsDucked) {
            DuckVolume(StreamToDuckVolumeControl(mDuckStream), 1.0f, 1.0f);
            mStreamIsDucked = 0;
        }
    } else {
        mDuckScale = level;
    }
    mDuckStream = stream;
}
#endif

INCLUDE_ASM("sound/bxaudio", BindingsOff__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::BindingsOff(cBoarder* rider)
{
    if (rider->Driver == kDriver_Player) {
        SFX_Begin(SOUND_BANK_BOARD, kBoardSound_BindingsOff);
        OPTS_Vol(127);
        OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_SFX));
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
    if (rider->Driver == kDriver_Player) {
        SFX_Begin(SOUND_BANK_BOARD, kBoardSound_BindingsOn);
        OPTS_Vol(127);
        OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_SFX));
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
    if (!ReplayMode()) {
        if (rider->FinishTime < 0) {
            cBoarder* focus = GetFocusRider(-1);
            if (focus == rider) {
                UpdateUberBeat();
                MaxPowerRider = focus;
                NumUberTricks = focus->RiderMetrix.Totals.NumUberTricks;
                MONITOR_Create(500, static_cast<tMonitorCallback>(&cBankSys::Play2DCallback),
                               GetCurrAppliedVolumePtr(keVolumeControl_SFX), SOUND_BANK_MAIN, kRaceSound_MaxPower,
                               127, 0);
                if (mArcadeSFX) {
                    // Not once all six letters of TRICKY are lit.
                    if (NumUberTricks < 6) {
                        UberExpirePending = 1;
                        UberEndingPending = 1;
                    }
                    UberLandedPending = 1;
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayUberEnding__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayUberEnding()
{
    SFX_Begin(SOUND_BANK_TRICKY, kUberSound_Ending);
    OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_Uber));
    UberEndingHandle = SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayUberExpired__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayUberExpired()
{
    SNDSYS_entercritical();
    int over = SNDover(UberEndingHandle) != 0;
    SNDSYS_leavecritical();
    if (!over) {
        BANKMONITOR_StopHandle(UberEndingHandle, 0.0f, MONITOR_BANK);
    }
    SFX_Begin(SOUND_BANK_TRICKY, kUberSound_Expired);
    OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_Uber));
    SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayUberLanded__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::PlayUberLanded()
{
    SNDSYS_entercritical();
    int over = SNDover(UberEndingHandle) != 0;
    SNDSYS_leavecritical();
    if (!over) {
        BANKMONITOR_StopHandle(UberEndingHandle, 0.0f, MONITOR_BANK);
    }
    SFX_Begin(SOUND_BANK_TRICKY, kUberSound_Landed);
    OPTS_VolControl(GetCurrAppliedVolumePtr(keVolumeControl_Uber));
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
    ClearAndPurge(SPEECH_NARRATOR);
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

INCLUDE_ASM("sound/bxaudio", CheerFinish__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::CheerFinish(cBoarder* rider)
{
    if (rider == GetFocusRider(rider->ViewIndex)) {
        gpBXAudio->CROWD_PlayTrick(keCrowdIntensity_High, ReplayMode() ? 0 : rider->ViewIndex);
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", _GLOBAL_$I$gpBXAudio);

INCLUDE_ASM("sound/bxaudio", getMusicSection__8cBXAudio);

INCLUDE_ASM("sound/bxaudio", setMusicInnerSection__8cBXAudioi);

INCLUDE_ASM("sound/bxaudio", setMusicSection__8cBXAudioi);

INCLUDE_ASM("sound/bxaudio", allowTrickSpeech__8cBXAudio);

INCLUDE_ASM("sound/bxaudio", SetRailSurface__8cBXAudioi);

INCLUDE_ASM("sound/bxaudio", GetAudioUpdateState__8cBXAudio);

INCLUDE_ASM("sound/bxaudio", GetAudioMode__8cBXAudio);

INCLUDE_ASM("sound/bxaudio", getArcadeSFXSetting__8cBXAudio);

INCLUDE_ASM("sound/bxaudio", GetArcadeSFX__8cBXAudio);

INCLUDE_ASM("sound/bxaudio", GetSpeechAmount__8cBXAudio);

INCLUDE_ASM("sound/bxaudio", GetPreset__8cBXAudio);

INCLUDE_ASM("sound/bxaudio", SndRand__8cBXAudio);

INCLUDE_ASM("sound/bxaudio", EnableScriptEvents__8cBXAudioi);

INCLUDE_RODATA("sound/bxaudio", D_0039F1F8);

INCLUDE_RODATA("sound/bxaudio", _vt$8cBXAudio);

INCLUDE_ASM("sound/bxaudio", __tf8cBXAudio);

INCLUDE_ASM("sound/bxaudio", _$_10tBoardProg);

INCLUDE_ASM("sound/bxaudio", func_0021E788);

INCLUDE_ASM("sound/bxaudio", SetPitchBend__20cBankMonitorInstancei);

INCLUDE_ASM("sound/bxaudio", func_0021E820__FPv);

INCLUDE_ASM("sound/bxaudio", func_0021E860__FPv);

// The unit's .data, at the end of the file (doc/data_sections.md).
#include "sound/bxaudio.h"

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
