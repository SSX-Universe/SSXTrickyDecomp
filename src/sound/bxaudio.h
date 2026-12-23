#ifndef SOUND_BXAUDIO_H
#define SOUND_BXAUDIO_H

#include "ai/trickname.h"
#include "common.h"
#include "sound/controller.h"
#include "sound/bankmonitor.h"
#include "sound/bankmanager.h"
#include "math/vector.h"

class cBoarder;
struct tAudioUnknown7C;
struct tInstanceRecord;
class cWipeOutMotion; // the rider's wipeout motion (RTTI name, ai/boarderhandler.h)

// One volume control's levels. Tricky's layout, not SSX 3's (tSoundVolume has no ducked level here). Size 0xC.
struct tSoundVolume {
    /* 0x0 */ float setVolume;
    /* 0x4 */ float curVolume;
    /* 0x8 */ float appliedVolume;
};

// The setting at 0x3844 of cBXAudio, 0 or 1. An enum, not an int: retail's constructor reads mPlayHistory's size before
// it stores this. It isn't a bool, as func_00212278 stores its int unchanged. The names are descriptive.
enum eAudioUnknown3844 {
    AUDIO_UNKNOWN3844_0,
    AUDIO_UNKNOWN3844_1
};

// An entry of the tables at 0x745C and 0x777C of cBXAudio (0x50 bytes, unnamed): read by func_0021AE90, which sets
// a rider's sound volume and pitch from it.
struct tAudioUnknown50 {
    tAudioUnknown50() : Unknown00(0), Unknown44(0), Unknown48(0) {}
    ~tAudioUnknown50(); // 0x0021E738
    void Free() { delete Unknown00; Unknown00 = 0; }

    /* 0x00 */ unsigned char* Unknown00; // the program's bytes ("BoardProg" is the allocation tag)
    /* 0x04 */ int Unknown04[16]; // the stack of func_0021AE90, which runs it
    /* 0x44 */ int Unknown44; // the place in the program: its length once compiled
    /* 0x48 */ int Unknown48; // the stack's depth
    /* 0x4C */ int Unknown4C; // the value being worked on
};

// The surface of the rail a rider is on: a raw surface code (descriptive name). That the member is an enum is inferred from
// cBoarder::checkRailBoardCollisions, which loads and stores ints around its store (99.9% with an int).
enum tRailSurface { kRailSurfaceNone = -1, kRailSurface0 = 0 };

// The game's audio front end (RTTI: cBXAudio : cController). SSX 3's counterpart is cSSXAudio (src/sound/ssxAudio.cpp,
// ssxSFX.cpp, ssxMusic.cpp, ssxSpeech.cpp): both sit on cController and drive the sound system for the game. Tricky's
// class is the earlier one and its layout differs from SSX 3's, so the members keep offset names until they are
// settled. Only what decompiled code uses is declared. Size 0x7DE0 as far as known.
class cBXAudio : public cController {
public:
    cBXAudio(int MaxBanks, int MaxStreams, eSOUNDDEF_MODE audioMode); // 0x0020DB18, not decompiled yet
    ~cBXAudio();
    // Slot 1 of cSoundSys, kept in the primary vtable: sets the mode, remembers it when it was applied.
    virtual eSOUNDMANAGER_SETMODE SetMode(eSOUNDDEF_MODE mode);
    virtual unsigned int SndRand();
    virtual int SFX_Play2D(int Bank, int Patch); // slot 12: plays it under volume control 4
    virtual int MusicBeatCallback(cMonitorInstance* cue); // slot 13
    virtual int PlayPositional(int stream, const char* name, int offset, t4vect* position, int priority, void* ptr,
                               float radius); // slot 14 (SSX 3's name)

    // Volume controls (SSX 3's names); Tricky has seven controls and no character channels.
    float GetCurrSetVolume(int control);
    float* GetCurrAppliedVolumePtr(int control);
    float* GetCurrSetVolumePtr(int control);
    void IncCurrVolume(int control);
    void DecCurrVolume(int control);
    void SetCurrVolume(int control, float volume);
    int ReplayMode(); // whether a replay is playing back
    int GetNumViews(); // one outside the game
    t4vect* GetCameraPos(int viewport);
    // Which view's camera is within Dist (in metres) of Pos, or -1.
    int CameraInRange(const t4Vector& Pos, float Dist);
    // Whether some view's camera is within Dist (in metres) of Pos with Pos below it.
    int InCameraView(const t4Vector& Pos, float Dist);
    // The view whose camera is nearer to Pos (not decompiled: needs the vector subtraction).
    int GetClosestCamera(t4vect* Pos);
    int GetClosestCamera(const cBoarder* rider);
    // Starts easing the duck level to finalLevel over time seconds (SSX 3 also applies it at once when time is 0).
    void DuckVolume(unsigned int duck, float finalLevel, float time);
    // Sets one control's duck level and applies it (SSX 3's name, an inline).
    void ApplyDuck(int control, float level);
    // Steps the duck level towards its target and applies it to the ducked controls (SSX 3's name).
    void UpdateDuck();
    // Sounds a rider causes (the rider is the one the sound is for).
    void func_002336B8(cBoarder* rider, cBoarder* opponent);
    // Descriptive name: Sends the announcer's speech event for a player using the turbo.
    void SayTurboUse(cBoarder* rider);
    // Each picks one of three sounds by how big the value is (the first by 3 and 5, the second by 5 and 10).
    void TurboOff(cBoarder* rider);
    // Starts the monitor that turns the world triggers on after 250 ms (SSX 3's name).
    void DelayMonitorTriggers();
    // Its callback (SSX 3's name): turns the world triggers on.
    int HandleDelayMonitorTriggers(cMonitorInstance* Inst);
    // Plays a sound three times, at 250, 500 and 750 ms.
    void func_002190F0();
    void func_0021C610(cBoarder* rider);
    void func_002337C8(cBoarder* rider);
    virtual void Unknown_2(); // empty
    virtual float Calc3DPos(const cBankMonitorInstance* instance, SNDPLAYOPTS* opts); // SSX 3's name
    int func_0021C370(cMonitorInstance* Inst); // monitor callback
    void func_0021C0A0(cBoarder* rider, int* event, int start); // a rider's music event starts or ends
    void func_0021C348(int* event); // starts func_0021C370 after a second for the event whose number event holds
    void func_0021E528(cBoarder* rider);
    void func_0021D610(int mode, float value);
    void func_00219D70(float value);
    void func_00219FC0(float value);
    // Monitor callbacks (SSX 3's names, in the order StopAllRiderSounds passes them).
    void HandleChatter(cBankMonitorInstance* Inst, float Time);
    void HandleGlide(cBankMonitorInstance* Inst, float Time);
    void HandleAIGlide(cBankMonitorInstance* Inst, float Time);
    void HandleCarve(cBankMonitorInstance* Inst, float Time);
    void HandleWipeoutSlide(cBankMonitorInstance* Inst, float Time);
    int TurboUseCheck(cMonitorInstance* Inst);
    void PauseAudio();
    void ResumeAudio();
    void BeginWind(); // starts the wind sound under mWindVolume (SSX 3's name)
    void EndWind();
    void HandleWind(cBankMonitorInstance* Inst, float Time); // empty on the PS2
    int Surface(cBoarder* rider);
    void BeginRiderSound(cBoarder* rider);
    void BeginChatter(cBoarder* rider);
    void BeginGlide(cBoarder* rider, int snow);
    void BeginCarve(cBoarder* rider, int snow);
    void WipeoutSlideEnd(cBoarder* rider);
    // Take the rider the sound system object was called for.
    void func_00218318(cBoarder* rider);
    void func_00218B68(cBoarder* rider);
    void func_0021C6C0();
    void func_0021C6D0();
    void func_0021DDC0();
    void func_0021DFE8();
    void func_0021E248();
    void func_0021DCE0(cBoarder* rider);
    void func_00211960();
    void func_0020EE58(int a, float b); // unnamed
    // Descriptive name: Loads the song names of the jukebox.
    void LoadJukeboxNames(const char* path);
    void func_0021C510(const char* path);
    // Descriptive name: Plays a song in the jukebox.
    void PlayJukeboxSong(int index);
    void func_00218E20(cBoarder* rider);
    void func_00218E28(cBoarder* rider);
    // Descriptive name: Writes the names of the sound banks.
    void FillBankNames(char* names);
    // Descriptive name: Returns the sound bank with this name.
    int FindBank(char* name);
    // Loads the name'd bank 6 in the background: 1 once it is there, else -1.
    int func_0021A548(int index);
    // Descriptive name: Starts the jukebox.
    void StartJukebox();
    void func_0021C9A8();
    void func_0021E4F0();
    void func_00211B18();
    void func_002151C8();
    // Descriptive name: Stops the tunnel ambience.
    void StopTunnelAmbience();
    void func_0021C808();
    void func_00212210(float value);
    void func_002122C8();
    void func_002122E0();
    // The rider the sounds follow: in a replay or for viewport -1 the first local one, else the viewport's (SSX 3's
    // GetFocusRider(int viewport), Tricky's version).
    cBoarder* GetFocusRider(int viewport);
    // Descriptive name: Stops the music and the speech.
    void StopMusicAndSpeech();
    int func_0020F510();
    int func_0021E640();
    void func_0021E648(int value);
    void SetRailSurface(int value);
    int GetAudioUpdateState();
    int GetAudioMode();
    int func_0021E688();
    int func_0021E690();
    float func_0021E6B0();
    int GetPreset();
    void func_0021E6E0(int value);
    void func_00212270(int value);
    void func_00212278(int value);
    void func_00214E00();
    void SetAudioUpdateState(int value);
    // Descriptive name: Stops the song of the jukebox.
    void StopJukeboxSong();
    void func_0021E520();
    // Each plays one sound of bank 0 (or the bank given) on volume control 5 through slot 12.
    void func_00212348();
    void func_00212388();
    void func_002123C8();
    void func_002123F8();
    void func_00212428();
    void func_002129F8(int value);
    void func_00214DD0();
    void func_00215458();
    void func_00216930();
    void func_0021A210();
    void func_0021C930();
    void func_0021C868();
    void func_0021C8A8();
    void func_0021C8E8();
    void func_00212300();
    // Descriptive name: Clears the table of used sound banks.
    void ClearBankUse();
    void func_0020F500();
    void func_002191B8();
    void func_0021C928();
    // Descriptive name: Stops the current speech and plays a character's front end line.
    void SayFrontEndLine(int value);
    void func_00212378();
    // The loading screen's bank (bank 13) and its sounds.
    // Descriptive name: Loads the sound bank of the load screen.
    void LoadLoadingScreenBank();
    // Descriptive name: Tells whether the sound bank of the load screen is loaded.
    int IsLoadingScreenBankLoaded();
    void func_00214910(int flag);
    void func_00214D10(int flag);
    // Descriptive name: Unloads the sound bank of the load screen.
    void UnloadLoadingScreenBank();
    void func_00214E08();
    // Descriptive name: Plays the music of the replay.
    void PlayReplayMusic();
    void func_00215288();
    void func_0020F160(int value);
    void func_00211098(); // the same for a course
    // Descriptive name: Starts the menu music.
    void StartMenuMusic();
    void func_0020F578();
    void func_00215370(int viewport);
    // Which of four levels the focus rider's trick value gives (0-2), or 3.
    virtual int GetCrowdTrickLevel(int viewport, int* pitch, int* volume); // leaves the pitch and the volume alone
    void func_002191C0(cBoarder* rider); // starts the turbo check after 3 s
    void BeginAllRiderSound();
    void StopAllRiderSounds();
    void PrevPreset();
    void NextPreset();
    // Applies one of the six fixed volume presets and remembers it (SSX 3's name).
    void SetPreset(int Preset);
    void func_0021C4D0();
    // Descriptive name: Ends the jukebox.
    void EndJukebox();
    // Descriptive name: Tells whether the song of the jukebox has ended.
    int IsJukeboxSongDone();
    void func_0021D0B0(int value);
    void func_0021E650(int value);
    void func_0021E660();
    int func_0021C5F0(int a, int b, int c);
    void func_0021C960();
    void func_00212680();
    void func_002128D8();
    void func_00212960();
    // Called from the AI and the lessons with the sound system object.
    // Descriptive name: Stops the AI speech.
    void StopAISpeech();
    // Descriptive name: Stops the character scripts' speech and frees its queue.
    void PurgeScriptSpeech();
    // Descriptive name: Returns whether the queued line of a character script has loaded enough to play.
    bool IsScriptLineReady();
    // Descriptive name: Creates the queue for the sample handles of the character scripts' speech.
    void InitScriptSpeech();
    // Descriptive name: Requests a character script's line ahead of time and holds it.
    void QueueScriptLine(int value);
    // Descriptive name: Loads the breakpoints of the narrator's sentences.
    void LoadNarratorBreakpoints(const char* name); // reads the narrator's lines, _Unknown/tu_002307F0
    // Descriptive name: Stops the narrator's speech.
    void StopNarrator();
    // Descriptive name: Plays the narrator's line for a point in a lesson, some of them only once.
    void SayLessonLine(int value);
    void func_00235778(int id);
    // Descriptive name: Plays the sound, music event or speech line of a character script event.
    void PlayScriptEvent(cBoarder* rider, int id);
    // Sounds of a rider (called by the rider with the sound system object).
    void TurboOn(cBoarder* rider, int flag);
    void func_002197D8(cBoarder* rider);
    void func_00233EE0(cBoarder* rider);
    // The announcer (in _Unknown/tu_002307F0).
    // Descriptive name: Plays the narrator's line for the point distribution screen.
    void SayPointDistribution(int index);
    // Descriptive name: Plays the narrator's lines for the race results screen once.
    void SayResultsScreen();
    // Descriptive name: Plays the narrator's lines for the next race screen.
    void SayNextRace();
    // Descriptive name: Plays the narrator's line for a new entry in the record table.
    void SayNewRecord(int seconds);
    // Descriptive name: Plays the narrator's lines for the unlocked screen.
    void SayUnlocked();
    // Descriptive name: Sends the announcer's speech events for a player's trick, by its points and parts.
    void SayTrick(cBoarder* rider, const tTrickNameDef* trick, int points);
    void func_00233740(cBoarder* rider);
    void func_00233BA0(cBoarder* rider, int previous, int current);
    // Descriptive name: Sends the announcer's speech event for the time running out in a showoff.
    void SayTimeUp();
    void func_00234558(cBoarder* rider, int value);
    void func_00234610(cBoarder* rider, int value);
    // Called by the in-game overlays with the sound system object.
    // Descriptive name: Plays the menu's select sound.
    void PlayMenuSelect();
    void func_00213B38();
    void func_00214428();
    void func_00214650();
    // Descriptive name: Plays the menu's move sound.
    void PlayMenuMove();
    // Descriptive name: Plays the menu's back sound.
    void PlayMenuBack();
    void func_002141D0();
    void func_00211B58();
    void func_002116D8();
    void func_00214E60(int flag);
    // Descriptive name: Loads the sound programs of the boards.
    void LoadBoardPrograms();
    void func_0021B828();
    // Descriptive name: Starts the ambience sound of the tunnel or river.
    void StartTunnelAmbience();
    void FreeBoardPrograms(); // an inline, as in retail (descriptive name)
    // The history of sounds that shouldn't repeat yet, four values per entry in mPlayHistory (SSX 3's names).
    int PlayHistoryExists(int instance);
    void PlayHistoryUpdate();
    void PlayHistoryAdd(int instance, int handle, int time, int stop);
    void PlayHistoryTimeout(int instance);
    // Sounds of riders (SSX 3's names).
    void func_00215F18(cBoarder* rider, cBoarder* other);
    void func_002162F0(cBoarder* rider);
    void CollisionSound(cBoarder* rider, tInstanceRecord* inst); // a rider hits an instance with a collision sound
    void Punch(cBoarder* puncher, cBoarder* victim);
    void Wipeout(cBoarder* rider, float boost);
    void WipeoutHit(cBoarder* rider);
    void WipeoutSlideStart(cWipeOutMotion* wipeout);
    void func_0021D680(cBoarder* rider);
    void func_0021D9B0(cBoarder* rider);
    // Sounds of a world instance (WorldSound is SSX 3's name).
    void WorldSound(tInstanceRecord* inst, int sound);
    void func_002168F8(tInstanceRecord* inst);
    void func_0021CA20(FileParser* parser, const char* section, const char* name); // unnamed
    void Land(cBoarder* rider, float speed);
    void func_00235090(cBoarder* rider);
    void Tweak(cBoarder* rider);
    void ChangePosition(cBoarder* rider1, cBoarder* rider2, cBoarder* rider3, int from, int to);
    // Descriptive name: Sends the announcer's speech events for the focused player's wipeout.
    void SayWipeout(cBoarder* rider);
    // Descriptive name: Lets one of two riders speak when one passes the other.
    void PositionChangeSpeech(cBoarder* rider, cBoarder* other);
    // Descriptive name: Plays the sounds for the finish line.
    void PlayFinishLine(cBoarder* rider);
    // Descriptive name: Sends the announcer's speech event for the focused player crossing the finish line.
    void SayFinishLine(cBoarder* rider);
    void func_00233950(cBoarder* rider, int a2);
    void func_00235170(cBoarder* rider, int a2);
    void func_00212E98(int which);
    void func_00216D58(cBoarder* rider);
    void func_002174F8(cBoarder* rider, int a2);
    void func_00233E78(cBoarder* rider);

    /* 0x3830 */ bool Unknown3830;
    /* 0x3834 */ int mPreset; // SSX 3's name
    /* 0x3838 */ int Unknown3838;
    /* 0x383C */ float Unknown383C;
    /* 0x3840 */ bool Unknown3840;
    /* 0x3844 */ eAudioUnknown3844 Unknown3844;
    /* 0x3848 */ tSoundVolume mSoundVolume[7];
    /* 0x389C */ float Unknown389C; // the volume control of the music's beats
    /* 0x38A0 */ float mWindVolume; // zeroed by EndWind
    /* 0x38A4 */ bool mWindPlaying;
    /* 0x38A8 */ float mDuckLevel[7];
    /* 0x38C4 */ bool mDucking; // SSX 3's names
    /* 0x38C8 */ unsigned int mCurDuck;
    /* 0x38CC */ float mDuckStep;
    /* 0x38D0 */ float mDuckFinalValue;
    /* 0x38D4 */ float mDuckCurValue;
    /* 0x38D8 */ void* Unknown38D8; // freed by func_002151C8
    /* 0x38DC */ int Unknown38DC; // how many names Unknown38E0 holds
    /* 0x38E0 */ char Unknown38E0[200][0x40];
    /* 0x6AE0 */ int Unknown6AE0[200];
    /* 0x6E00 */ int Unknown6E00;
    /* 0x6E04 */ int Unknown6E04;
    /* 0x6E08 */ int Unknown6E08; // the handle of the last sound PlayScriptEvent played
    /* 0x6E0C */ int Unknown6E0C[6]; // a handle per rider (-1 for none)
    /* 0x6E24 */ cCircBuffer mPlayHistory; // four ints per sound: instance, handle, time, stop (SSX 3's name)
    /* 0x6E34 */ int Unknown6E34;
    /* 0x6E38 */ int Unknown6E38;
    /* 0x6E3C */ int Unknown6E3C;
    /* 0x6E40 */ tRailSurface Unknown6E40; // set by SetRailSurface
    /* 0x6E44 */ int Unknown6E44; // the next piece of the track's stream
    /* 0x6E48 */ int Unknown6E48;
    /* 0x6E4C */ int Unknown6E4C;
    /* 0x6E50 */ int Unknown6E50;
    /* 0x6E54 */ int Unknown6E54;
    /* 0x6E58 */ cBoarder* Unknown6E58;
    /* 0x6E5C */ int Unknown6E5C;
    /* 0x6E60 */ int Unknown6E60;
    /* 0x6E64 */ int Unknown6E64;
    /* 0x6E68 */ int Unknown6E68;
    /* 0x6E6C */ int Unknown6E6C[4]; // a count per rider
    /* 0x6E7C */ cBoarder* Unknown6E7C;
    /* 0x6E80 */ cBoarder* Unknown6E80;
    /* 0x6E84 */ int Unknown6E84;
    /* 0x6E88 */ int Unknown6E88;
    /* 0x6E8C */ bool Unknown6E8C;
    /* 0x6E90 */ int Unknown6E90;
    /* 0x6E94 */ int Unknown6E94;
    /* 0x6E98 */ int Unknown6E98; // how many names Unknown6E9C holds
    /* 0x6E9C */ char Unknown6E9C[22][0x40];
    /* 0x741C */ char Unknown741C[0x4];
    /* 0x7420 */ int Unknown7420;
    /* 0x7424 */ int Unknown7424;
    /* 0x7428 */ int Unknown7428;
    /* 0x742C */ int Unknown742C; // sound handles
    /* 0x7430 */ int Unknown7430;
    /* 0x7434 */ int Unknown7434;
    /* 0x7438 */ int Unknown7438; // a bank handle
    /* 0x743C */ int Unknown743C;
    /* 0x7440 */ float Unknown7440;
    /* 0x7444 */ int Unknown7444;
    /* 0x7448 */ int Unknown7448;
    /* 0x744C */ int Unknown744C;
    /* 0x7450 */ int Unknown7450;
    /* 0x7454 */ int Unknown7454;
    /* 0x7458 */ int Unknown7458; // a sound of bank 5
    // The programs of HandleGlide, HandleAIGlide and HandleCarve, one per surface type.
    /* 0x745C */ tAudioUnknown50 Unknown745C[10];
    /* 0x777C */ tAudioUnknown50 Unknown777C[10];
    /* 0x7A9C */ tAudioUnknown50 Unknown7A9C[10];
    /* 0x7DBC */ cCircBuffer* Unknown7DBC; // speech handles waiting to be played
    /* 0x7DC0 */ tAudioUnknown7C* Unknown7DC0; // an array of Unknown7DC4 entries
    /* 0x7DC4 */ int Unknown7DC4;
    /* 0x7DC8 */ int Unknown7DC8; // the last handle queued
    /* 0x7DCC */ unsigned int Unknown7DCC; // flags
    /* 0x7DD0 */ int Unknown7DD0;
    /* 0x7DD4 */ cCircBuffer* Unknown7DD4;
    /* 0x7DD8 */ int Unknown7DD8;
    /* 0x7DDC */ int Unknown7DDC; // the AI's tick when the sound was reset
};

// Descriptive name: Sends the announcer's speech event for ten seconds left in a showoff.
void SayTenSecondsLeft(cBXAudio* audio, cBoarder* rider);

// Descriptive name: The pointer to the game's cBXAudio object.
extern cBXAudio* gpBXAudio; // the audio system object

// Creates the audio system object (gpBXAudio) in a speaker mode, if it doesn't exist (SSX 3's name).
void SSXAUDIO_Init(int mode);
// Deletes the audio system object (SSX 3's name).
void SSXAUDIO_DeInit();

inline void cBXAudio::FreeBoardPrograms()
{
    for (int i = 0; i < 10; i++) {
        Unknown745C[i].Free();
        Unknown777C[i].Free();
        Unknown7A9C[i].Free();
    }
}

inline void cBXAudio::ApplyDuck(int control, float level)
{
    mDuckLevel[control] = level;
    mSoundVolume[control].appliedVolume = mSoundVolume[control].curVolume * level;
}

#endif /* SOUND_BXAUDIO_H */
