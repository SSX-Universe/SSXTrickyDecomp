// Descriptive file name (the real one isn't known).
#include "common.h"
#include "sound/bxaudio.h"
#include "bx/bxutil.h"
#include "realmem.h"
#include "realthread.h"
#include <string.h>
#include <stdio.h>
#include "sound/fileparser.h"
#include "ai/ai.h"
#include "sound/sndplayopts.h"
#include "sound/icepick/worldtriggermanager.h"
#include "object/counternode.h"
#include "fe/fe3dscene.h"

// The volume controls' scale factors (unnamed).
extern float D_00343054;
extern float D_00343058;
extern float D_0034305C;
extern float D_00343060;
extern float D_00343064;
extern float D_00343068;
extern const char* D_00343070; // paths of sound .INF files
extern const char* D_00343074;
extern int D_0034308C;
extern int D_0032DE88; // the current track number
extern int D_00343118; // the app's tick (Unknown10) of the last punch sound
int func_0020D9F0(int); // unnamed
int bxStringHash(char* name);
cListNode* func_0026FE50(cList* list, unsigned int hash); // unnamed: finds a node by its name's hash
int func_0017F1F0(cAIUnknown730* game, int index); // unnamed
int func_00193CE0(cReplay* replay, cBoarder* rider); // unnamed
cBankMonitorInstance* func_0020BD68(cBankMonitor* monitor, int handle, int volume, int type); // unnamed
void func_0020ABB8(cBankMonitorInstance* instance, int stream, const char* name, int offset); // unnamed
int func_0022A2B8(cStreamSys* streams, int stream); // unnamed: the stream's instance
int func_0021A6A8(cBoarder* rider); // VU0, not decompiled
int func_0020D928(int, int); // unnamed
void func_002334B0(cBXAudio* audio); // unnamed
void func_00230D78(cBXAudio* audio); // unnamed
void func_002CFBB0(int); // unnamed
void func_0021AE90(tAudioUnknown50* program, cBoarder* rider, int* vol, int* pitch); // unnamed

INCLUDE_ASM("sound/bxaudio", SSXAUDIO_Init__Fi);

INCLUDE_ASM("sound/bxaudio", SSXAUDIO_DeInit__Fv);
#ifdef SKIP_ASM
void SSXAUDIO_DeInit()
{
    delete D_00343050;
    D_00343050 = 0;
}
#endif

INCLUDE_ASM("sound/bxaudio", __8cBXAudioii14eSOUNDDEF_MODE);

INCLUDE_ASM("sound/bxaudio", func_0020DDB0);

INCLUDE_ASM("sound/bxaudio", MusicBeatCallback__8cBXAudioP16cMonitorInstance);
#ifdef SKIP_ASM
// 89.8%, see doc/problematic_functions.md
// Plays the next beat of the current phrase from the song's loop bank.
int cBXAudio::MusicBeatCallback(cMonitorInstance* cue)
{
    int* beatIndex = &cue->mData2;
    int phraseStart = cue->mData1;
    int beatLength = cue->mData3;
    cMusicStream* song = static_cast<cMusicStream*>(cue->mPtr);
    int beats = song->Unknown114;
    int level = song->Unknown130;
    int bank = song->mBank;
    if (*beatIndex >= beats) {
        if (Unknown3708 == 0) {
            *beatIndex = 0;
        } else if (Unknown3710 || D_0034308C) {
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
        float volume = level;
        SFX_Begin(bank, phraseStart + beat);
        if (Unknown3708) {
            OPTS_Vol(Unknown6E84);
        }
        OPTS_VolControl(&Unknown389C);
        OPTS_ScaleVol(volume / 100.0f * 1.0f);
        func_00225E40();
        SFX_End();
        (*beatIndex)++;
        cue->mCountReset = beatLength;
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayPositional__8cBXAudioiPCciP6t4vectiPvf);
#ifdef SKIP_ASM
// 99.9%, see doc/problematic_functions.md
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
    cBankMonitorInstance* instance = func_0020BD68(this, handle, 127, MONITOR_STREAM);
    if (instance) {
        func_0020ABB8(instance, func_0022A2B8(this, stream), name, offset);
    }
    OPTS_Close();
    return handle;
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0020E730);

INCLUDE_ASM("sound/bxaudio", func_0020EA38__8cBXAudioi);
#ifdef SKIP_ASM
int cBXAudio::func_0020EA38(int viewport)
{
    int result = 3;
    cBoarder* rider = GetFocusRider(viewport);
    float value = rider->Unknown5820.func_00155410();
    if (rider->Unknown57B0.Unknown08 <= 2.0f && 0.0f < value) {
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
// 99.9%, see doc/problematic_functions.md
int cBXAudio::SFX_Play2D(int Bank, int Patch)
{
    SFX_Begin(Bank, Patch);
    OPTS_VolControl(GetCurrAppliedVolumePtr(4));
    return SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", GetFocusRider__8cBXAudioi);
#ifdef SKIP_ASM
// 88.0%, see doc/problematic_functions.md
cBoarder* cBXAudio::GetFocusRider(int viewport)
{
    int replay = ReplayMode();
    if (replay || viewport == -1) {
        for (int i = 0; i < D_00337C58->Unknown730->Unknown1C->Unknown88; i++) {
            if (replay) {
                cAIUnknown730* game = D_00337C58->Unknown730;
                if (func_00193CE0(game->Unknown40, game->func_001814A8(i))) {
                    return D_00337C58->Unknown730->func_001814A8(i);
                }
            } else if (func_0017F1F0(D_00337C58->Unknown730, i)) {
                return D_00337C58->Unknown730->func_001814A8(i);
            }
        }
    } else {
        return reinterpret_cast<cBoarder*>(D_00337C58->Unknown730->Views[viewport].Unknown14);
    }
    return D_00337C58->Unknown730->func_001814A8(0);
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0020EE58__8cBXAudioif);

INCLUDE_ASM("sound/bxaudio", func_0020F160__8cBXAudioi);
#ifdef SKIP_ASM
// Sets the front end's sound up: its volume levels, the banks its section of the bank list names (the character's
// speech bank too) and the speech channel.
void cBXAudio::func_0020F160(int character)
{
    if (Unknown6E64) {
        func_002356A0();
    }
    FileParser levels(D_00343070, 0x10);
    func_0021CA20(&levels, "FELEVELSCALING", "FE");
    Unknown6E4C = -1;
    Unknown389C = *GetCurrAppliedVolumePtr(1);
    SetAudioUpdateState(1);

    FileParser banks(D_00343074, 0x10);
    char path[0x80];
    banks.mCursor = banks.mStart;
    if (banks.FindSection("GLOBAL")) {
        while (!banks.IsEOF()) {
            banks.GetName();
            banks.AssignString("BASEPATH", path);
        }
    }
    banks.mCursor = banks.mStart;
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
    func_00228A00(0, 0, reinterpret_cast<int>("FE"), reinterpret_cast<int>(GetCurrAppliedVolumePtr(2)), -1);
    func_00228B88(0, 0);
    ASYNCSYS_Init(0, 0);
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0020F430__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_0020F430()
{
    Unknown7DCC = 0;
    Unknown7DD0 = 0;
    func_0021D610(4, 1.0f);
    ResumeAudio();
    if (Unknown3838 == 3) {
        func_00224E68("QUADMENU", 0xC, GetCurrAppliedVolumePtr(1));
    } else {
        func_00224E68("MENU", 0xC, GetCurrAppliedVolumePtr(1));
    }
    func_00225380(0);
    func_00225240();
    Unknown6E68 = 10;
    func_00229D98();
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0020F500__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_0020F500()
{
    func_00225448(1.0f);
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0020F510__8cBXAudio);
#ifdef SKIP_ASM
int cBXAudio::func_0020F510()
{
    return func_00229F60(0) == 0;
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0020F530__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_0020F530()
{
    func_00225240();
    func_00209A98();
    func_00228D10(0);
    Unknown7DCC = 0;
    Unknown7DD0 = 1;
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0020F578__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_0020F578()
{
    int bank = 0;
    func_002288D8();
    MUSIC_Stop();
    SetAudioUpdateState(0);
    func_00209A98();
    func_00208C48();
    MONITOR_DestroyAll();
    BANKMONITOR_DestroyAll();
    do {
        if (bank != 13) {
            BANK_UnLoad(bank);
        }
        bank++;
    } while (bank < 14);
    if (Unknown6E64 != 0) {
        func_002356A0();
    }
    ResumeAudio();
}
#endif

INCLUDE_ASM("sound/bxaudio", BeginWind__8cBXAudio);
#ifdef SKIP_ASM
// 99.3%, see doc/problematic_functions.md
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

INCLUDE_ASM("sound/bxaudio", Surface__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
// The surface sound type of the ground the rider is on (a raw surface code mapped to 0-9).
int cBXAudio::Surface(cBoarder* rider)
{
    int surface;
    if (rider->Unknown424 == 3) {
        surface = Unknown6E40;
    } else {
        surface = rider->Unknown290;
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

INCLUDE_ASM("sound/bxaudio", GetClosestCamera__8cBXAudioPC8cBoarder);
#ifdef SKIP_ASM
// 78.9%, see doc/problematic_functions.md
int cBXAudio::GetClosestCamera(const cBoarder* rider)
{
    if (D_00337C58->Unknown730) {
        if (rider->Unknown41C == 1) {
            return rider->Unknown38;
        }
        if (GetNumViews() != 1) {
            return GetClosestCamera(const_cast<t4vect*>(&rider->Unknown140));
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/bxaudio", BeginChatter__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
// 99.4%, see doc/problematic_functions.md
void cBXAudio::BeginChatter(cBoarder* rider)
{
    if (rider->Unknown41C == 1) {
        SFX_Begin(1, 0);
        OPTS_Vol(0);
        OPTS_VolControl(GetCurrAppliedVolumePtr(4));
        OPTS_Position(&rider->Unknown140);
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
// 99.9%, see doc/problematic_functions.md
void cBXAudio::BeginGlide(cBoarder* rider, int surface)
{
    if (rider->Unknown41C == 1) {
        SFX_Begin(1, surface * 8 + 4);
        OPTS_Vol(0);
        OPTS_VolControl(GetCurrAppliedVolumePtr(4));
        OPTS_Position(&rider->Unknown140);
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
        OPTS_Position(&rider->Unknown140);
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
// 99.4%, see doc/problematic_functions.md
void cBXAudio::BeginCarve(cBoarder* rider, int surface)
{
    if (rider->Unknown41C == 1) {
        SFX_Begin(1, surface * 8 + 3);
        OPTS_Vol(0);
        OPTS_VolControl(GetCurrAppliedVolumePtr(4));
        OPTS_Position(&rider->Unknown140);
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
    for (int i = 0; i < D_00337C58->Unknown730->Unknown1C->Unknown88; i++) {
        BeginRiderSound(D_00337C58->Unknown730->func_001814A8(i));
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

INCLUDE_ASM("sound/bxaudio", func_00210C38);

INCLUDE_ASM("sound/bxaudio", func_00211098);

INCLUDE_ASM("sound/bxaudio", func_002116D8__8cBXAudio);
#ifdef SKIP_ASM
// 95.6%, see doc/problematic_functions.md
void cBXAudio::func_002116D8()
{
    Unknown7DD0 = 1;
    func_0021D610(4, 1.0f);
    ResumeAudio();
    if (D_00337C58->Unknown730->Unknown40 && D_00337C58->Unknown730->Unknown40->Loaded) {
        SetAudioUpdateState(6);
    } else if (D_0032DE8C == 6) {
        int count = (SndRand() & 0x7FFF) * 21 / 0x7FFF;
        for (int i = 0; i < count; i++) {
            func_00225660();
        }
        func_00215220();
        func_002253E8(BXrand() % 100);
        SetAudioUpdateState(6);
    } else {
        int count = (SndRand() & 0x7FFF) * 21 / 0x7FFF;
        for (int i = 0; i < count; i++) {
            func_00225660();
        }
        func_00215220();
        func_00225240();
        func_00214E60(0);
        SetAudioUpdateState(2);
    }
    Unknown6E68 = 10;
    for (int i = 0; i < D_00337C58->Unknown730->Unknown1C->Unknown88; i++) {
        cBoarder* rider = D_00337C58->Unknown730->func_001814A8(i);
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
    func_00229D98();
}
#endif

INCLUDE_ASM("sound/bxaudio", func_00211960__8cBXAudio);
#ifdef SKIP_ASM
// 90.6%, see doc/problematic_functions.md
void cBXAudio::func_00211960()
{
    SetAudioUpdateState(0);
    func_002151C8();
    MUSIC_Stop();
    StopAllRiderSounds();
    MONITOR_DestroyAll();
    BANKMONITOR_DestroyAll();
    STREAM_Destroy(2);
    func_00209A98();
    if (Unknown8E8 != 0) {
        func_002CFBB0(2);
        func_00209A98();
    }
    if (Unknown6E48 >= 0) {
        while (BANKMONITOR_GetHandle(Unknown6E48, MONITOR_BANK) != 0) {
            func_002CED00(0);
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
    func_00208C48();
    func_002288D8();
    ResumeAudio();
    StopAllRiderSounds();
    int i = 9;
    tAudioUnknown50* entry = &Unknown745C[0][0];
    do {
        delete entry[0].Unknown00;
        entry[0].Unknown00 = 0;
        delete entry[10].Unknown00;
        entry[10].Unknown00 = 0;
        delete entry[20].Unknown00;
        entry[20].Unknown00 = 0;
        i--;
        entry++;
    } while (i >= 0);
    func_00230D78(this);
    Unknown7DCC = 0;
    Unknown7DD0 = 0;
}
#endif

INCLUDE_ASM("sound/bxaudio", func_00211B18__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_00211B18()
{
    func_00220BB8();
    if (Unknown6E64) {
        func_002356A0();
    }
    ResumeAudio();
}
#endif

INCLUDE_ASM("sound/bxaudio", func_00211B58__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_00211B58()
{
    func_0021D610(4, 1.0f);
    SetAudioUpdateState(5);
    StopAllRiderSounds();
    MONITOR_DestroyAll(static_cast<tMonitorCallback>(&cBankSys::Play2DCallback));
    BANKMONITOR_DestroyAll();
    func_002151C8();
    D_00343050->STREAM_Purge(2);
    D_00343050->func_00228D10(0);
    D_00343050->func_00228D10(1);
    D_00343050->func_0022A228(2, 0x7F);
    D_00343050->func_0022A228(0, 0x7F);
    D_00343050->func_0022A228(3, 0x7F);
    func_0021C4D0();
    func_0021D5C8();
    gWorldTriggerManager->ResetStates();
    ResumeAudio();
    if (D_0032B390.Roster.Unknown320 != 6) {
        MUSIC_Stop();
        int count = (SndRand() & 0x7FFF) * 21 / 0x7FFF;
        for (int i = 0; i < count; i++) {
            func_00225660();
        }
        func_00215220();
        func_00225240();
    }
    switch (D_0032B390.Roster.Unknown320) {
    case 4:
    case 5:
        SetAudioUpdateState(2);
        func_00214E60(1);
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

INCLUDE_ASM("sound/bxaudio", SetCurrVolume__8cBXAudioif);
#ifdef SKIP_ASM
// 96.6%, see doc/problematic_functions.md
// Sets a control's volume (0 to 1) and reapplies it.
void cBXAudio::SetCurrVolume(int control, float volume)
{
    volume = SNDOPTS_MIN(volume, 1.0f) < 0.0f ? 0.0f : SNDOPTS_MIN(volume, 1.0f);
    tSoundVolume& pCurrVolume = mSoundVolume[control];
    switch (control) {
    case 0:
        pCurrVolume.setVolume = volume;
        pCurrVolume.curVolume = volume;
        func_002D2F90(static_cast<char>(pCurrVolume.appliedVolume * 127.0f));
        break;
    case 1:
        pCurrVolume.setVolume = volume;
        pCurrVolume.curVolume = volume * D_00343058;
        func_002256A0();
        break;
    case 2:
        pCurrVolume.setVolume = volume;
        pCurrVolume.curVolume = volume * D_00343060;
        break;
    case 3:
        pCurrVolume.setVolume = volume;
        pCurrVolume.curVolume = volume * D_0034305C;
        break;
    case 4:
        pCurrVolume.setVolume = volume;
        pCurrVolume.curVolume = volume * D_00343054;
        break;
    case 5:
        pCurrVolume.setVolume = volume;
        pCurrVolume.curVolume = volume * D_00343064;
        break;
    case 6:
        pCurrVolume.setVolume = volume;
        pCurrVolume.curVolume = volume * D_00343068;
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
// 66.6%, see doc/problematic_functions.md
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
            ApplyDuck(1, mDuckCurValue);
            ApplyDuck(2, mDuckCurValue);
            ApplyDuck(3, mDuckCurValue);
            ApplyDuck(5, mDuckCurValue);
        } else if (mCurDuck == 1) {
            ApplyDuck(2, mDuckCurValue);
            ApplyDuck(3, mDuckCurValue);
            ApplyDuck(4, mDuckCurValue);
            ApplyDuck(5, mDuckCurValue);
        } else if (mCurDuck == 2) {
            ApplyDuck(1, mDuckCurValue);
            ApplyDuck(4, mDuckCurValue);
            ApplyDuck(5, mDuckCurValue);
            ApplyDuck(6, mDuckCurValue);
        } else if (mCurDuck == 3) {
            ApplyDuck(1, mDuckCurValue);
            ApplyDuck(3, mDuckCurValue);
            ApplyDuck(4, mDuckCurValue);
            ApplyDuck(5, mDuckCurValue);
            ApplyDuck(6, mDuckCurValue);
        } else if (mCurDuck == 4) {
            ApplyDuck(1, mDuckCurValue);
            ApplyDuck(2, mDuckCurValue);
            ApplyDuck(4, mDuckCurValue);
            ApplyDuck(5, mDuckCurValue);
            ApplyDuck(6, mDuckCurValue);
        }
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", func_00212210__8cBXAudiof);
#ifdef SKIP_ASM
// 75.0%, see doc/problematic_functions.md
void cBXAudio::func_00212210(float value)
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
    Unknown3844 = value;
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

INCLUDE_ASM("sound/bxaudio", func_002122C8__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_002122C8()
{
    func_00212210(Unknown383C + 1.0f / 11.0f);
}
#endif

INCLUDE_ASM("sound/bxaudio", func_002122E0__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_002122E0()
{
    func_00212210(Unknown383C - 1.0f / 11.0f);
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
// 99.9%, see doc/problematic_functions.md
void cBXAudio::func_00212428()
{
    func_002D0908();
    int over = func_002D3338(Unknown7430) != 0;
    func_002D0938();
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
// 99.9%, see doc/problematic_functions.md
void cBXAudio::func_00212680()
{
    func_002D0908();
    int over = func_002D3338(Unknown7434) != 0;
    func_002D0938();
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
        func_002D0908();
        int over = func_002D3338(Unknown7438) != 0;
        func_002D0938();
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
        func_002D0908();
        int over = func_002D3338(Unknown7438) != 0;
        func_002D0938();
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
// 99.5%, see doc/problematic_functions.md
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

INCLUDE_ASM("sound/bxaudio", func_00212E98);

INCLUDE_ASM("sound/bxaudio", func_002138F0__8cBXAudio);
#ifdef SKIP_ASM
// 99.9%, see doc/problematic_functions.md
void cBXAudio::func_002138F0()
{
    SFX_Begin(0, 0x70);
    OPTS_VolControl(GetCurrAppliedVolumePtr(4));
    OPTS_Bend(0x5C);
    Unknown6E48 = SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", func_00213B38__8cBXAudio);
#ifdef SKIP_ASM
// 99.9%, see doc/problematic_functions.md
void cBXAudio::func_00213B38()
{
    SFX_Begin(0, 0x7C);
    OPTS_VolControl(GetCurrAppliedVolumePtr(4));
    Unknown6E48 = SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", func_00213D60__8cBXAudio);
#ifdef SKIP_ASM
// 99.9%, see doc/problematic_functions.md
void cBXAudio::func_00213D60()
{
    SFX_Begin(0, 0x70);
    OPTS_VolControl(GetCurrAppliedVolumePtr(4));
    Unknown6E48 = SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", func_00213F88__8cBXAudio);
#ifdef SKIP_ASM
// 99.2%, see doc/problematic_functions.md
void cBXAudio::func_00213F88()
{
    SFX_Begin(0, 0x70);
    OPTS_VolControl(GetCurrAppliedVolumePtr(4));
    OPTS_Bend(0x18);
    Unknown6E48 = SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", func_002141D0__8cBXAudio);
#ifdef SKIP_ASM
// 99.9%, see doc/problematic_functions.md
void cBXAudio::func_002141D0()
{
    func_002D0908();
    int over = func_002D3338(Unknown6E48) != 0;
    func_002D0938();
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
// 99.9%, see doc/problematic_functions.md
void cBXAudio::func_00214428()
{
    SFX_Begin(0, 0x7D);
    OPTS_VolControl(GetCurrAppliedVolumePtr(4));
    Unknown6E48 = SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", func_00214650__8cBXAudio);
#ifdef SKIP_ASM
// 99.9%, see doc/problematic_functions.md
void cBXAudio::func_00214650()
{
    SFX_Begin(0, 0x7F);
    OPTS_VolControl(GetCurrAppliedVolumePtr(4));
    Unknown6E48 = SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", func_00214878__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_00214878()
{
    BANK_AllocMem(13, 0x28000, 0, 16);
    BANK_AsyncLoad(13, "|data\\audio\\loadingscreen.bnk", 16);
}
#endif

INCLUDE_ASM("sound/bxaudio", func_002148C8__8cBXAudio);
#ifdef SKIP_ASM
int cBXAudio::func_002148C8()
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

INCLUDE_ASM("sound/bxaudio", func_00214910__8cBXAudioi);
#ifdef SKIP_ASM
// 99.9%, see doc/problematic_functions.md
void cBXAudio::func_00214910(int flag)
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

INCLUDE_ASM("sound/bxaudio", func_00214D10__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::func_00214D10(int flag)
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

INCLUDE_ASM("sound/bxaudio", func_00214D78__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_00214D78()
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

INCLUDE_ASM("sound/bxaudio", func_00214E60__8cBXAudioi);

INCLUDE_ASM("sound/bxaudio", func_002151C8__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_002151C8()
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

INCLUDE_ASM("sound/bxaudio", func_00215220__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_00215220()
{
    int count = func_00225CE0() + 8;
    func_00224E68(0, count, GetCurrAppliedVolumePtr(1));
    func_00225380(0);
    func_002253E8(0x50);
}
#endif

INCLUDE_ASM("sound/bxaudio", func_00215288__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_00215288()
{
    Unknown3830 = 0;
    func_0021D610(4, 1.0f);
    SetAudioUpdateState(6);
    StopAllRiderSounds();
    func_002151C8();
    if (D_0032DE8C == 6) {
        func_002253E8(BXrand() % 100);
    } else {
        if (ReplayMode()) {
            func_00215220();
        }
        func_00225260();
    }
    gWorldTriggerManager->ResetStates();
    BeginAllRiderSound();
    func_002334B0(this);
    Unknown7DDC = D_00337C58->Unknown730->Unknown1C->Tick;
}
#endif

INCLUDE_ASM("sound/bxaudio", func_00215370__8cBXAudioi);
#ifdef SKIP_ASM
// 97.0%, see doc/problematic_functions.md
void cBXAudio::func_00215370(int viewport)
{
    func_002210C8(viewport);
    cBoarder* rider = GetFocusRider(viewport);
    if (rider->Unknown424 == 1 && rider->Unknown57B0.Unknown44 > 2.0f) {
        func_002210A8(viewport);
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
        func_00225240();
        STREAM_Pause();
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", func_00215458__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_00215458()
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
        func_00225260();
        BANKMONITOR_Resume();
        cMonitor::mPaused = 0;
        BANKMONITOR_CameraChange();
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", PlayHistoryExists__8cBXAudioi);

INCLUDE_ASM("sound/bxaudio", PlayHistoryUpdate__8cBXAudio);

INCLUDE_ASM("sound/bxaudio", PlayHistoryAdd__8cBXAudioiiii);

INCLUDE_ASM("sound/bxaudio", PlayHistoryTimeout__8cBXAudioi);

INCLUDE_ASM("sound/bxaudio", func_00215F18);

INCLUDE_ASM("sound/bxaudio", func_002162F0__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
// 99.9%, see doc/problematic_functions.md
void cBXAudio::func_002162F0(cBoarder* rider)
{
    if (!PlayHistoryExists(reinterpret_cast<int>(rider))) {
        SFX_Begin(0, 0x31);
        OPTS_VolControl(GetCurrAppliedVolumePtr(4));
        OPTS_Radius(40.0f, -1.0f);
        OPTS_Viewport(GetClosestCamera(&rider->Unknown140));
        OPTS_Position(&rider->Unknown140);
        int handle = SFX_End();
        PlayHistoryAdd(reinterpret_cast<int>(rider), handle, mCounter + 50, 0);
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", WorldSound__8cBXAudioP15tInstanceRecordi);
#ifdef SKIP_ASM
// 99.3%, see doc/problematic_functions.md
void cBXAudio::WorldSound(tInstanceRecord* inst, int sound)
{
    if (PlayHistoryExists(reinterpret_cast<int>(inst))) {
        return;
    }
    if (D_0032DE88 == 4 && sound == 0x7A) {
        int handle = SFX_Play2D(2, 0x7A);
        PlayHistoryAdd(reinterpret_cast<int>(inst), handle, mCounter + 50, 0);
    } else {
        t4Vector pos = t4Vector(*reinterpret_cast<t4Vector*>(&inst->Position));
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
// 91.0%, see doc/problematic_functions.md
void cBXAudio::func_002168F8(tInstanceRecord* inst)
{
    cControllerNode* node = inst->m_pActiveNode;
    if (node) {
        node->func_0013B748();
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", func_00216930__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_00216930()
{
    SFX_Play2D(0, 0x4E);
}
#endif

INCLUDE_ASM("sound/bxaudio", Punch__8cBXAudioP8cBoarderT1);
#ifdef SKIP_ASM
// 99.4%, see doc/problematic_functions.md
void cBXAudio::Punch(cBoarder* puncher, cBoarder* victim)
{
    if (puncher->Unknown41C == 1 || victim->Unknown41C == 1) {
        int now = D_00337C58->Unknown10;
        if (now - D_00343118 > 30) {
            int patch = (SndRand() & 0x7FFF) * 2 / 0x7FFF + 0x5A;
            SFX_Begin(0, patch);
            OPTS_VolControl(GetCurrAppliedVolumePtr(4));
            OPTS_Position(&puncher->Unknown140);
            OPTS_Viewport(GetClosestCamera(puncher));
            SFX_End();
            D_00343118 = now;
        }
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", func_00216C50);

INCLUDE_ASM("sound/bxaudio", func_00216D58);

INCLUDE_ASM("sound/bxaudio", func_002174F8);

INCLUDE_ASM("sound/bxaudio", Land__8cBXAudioP8cBoarderf);
#ifdef SKIP_ASM
// 98.6%, see doc/problematic_functions.md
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
            func_002210C8(view);
        } else if (speed < 0.25f) {
            func_00221068(0, view);
        } else if (speed < 0.65f) {
            func_00221068(1, view);
        } else {
            func_00221068(2, view);
        }
    }
    if (rider->Unknown41C != 1 && CameraInRange(*static_cast<const t4Vector*>(&rider->Unknown140), 40.0f) < 0) {
        return;
    }
    int curve = 0;
    if (rider->Unknown41C != 1) {
        curve = 1;
    }
    int vol = func_0020D928(curve, static_cast<int>(rider->Unknown798));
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
    OPTS_Position(&rider->Unknown140);
    OPTS_Viewport(GetClosestCamera(rider));
    SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", Wipeout__8cBXAudioP8cBoarderf);
#ifdef SKIP_ASM
// 94.6%, see doc/problematic_functions.md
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
            func_002210C8(view);
        } else if (boost < 0.25f) {
            func_00221088(0, view);
        } else if (boost < 0.65f) {
            func_00221088(1, view);
        } else {
            func_00221088(2, view);
        }
        func_00233D38(rider);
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
// 99.5%, see doc/problematic_functions.md
void cBXAudio::WipeoutHit(cBoarder* rider)
{
    func_00235090(rider);
    if (rider->Unknown41C != 1 && CameraInRange(*static_cast<const t4Vector*>(&rider->Unknown140), 40.0f) < 0) {
        return;
    }
    int vol = func_0020D928(7, static_cast<int>(rider->Unknown798));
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
    OPTS_Position(&rider->Unknown140);
    OPTS_Viewport(GetClosestCamera(rider));
    SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", WipeoutSlideStart__8cBXAudioP15cWipeOutControl);
#ifdef SKIP_ASM
// 99.5%, see doc/problematic_functions.md
void cBXAudio::WipeoutSlideStart(cWipeOutControl* wipeout)
{
    if (wipeout->Rider->Unknown5AE8 >= 0) {
        return;
    }
    if (wipeout->Rider->Unknown41C != 1 &&
        CameraInRange(*static_cast<const t4Vector*>(&wipeout->Rider->Unknown140), 40.0f) < 0) {
        return;
    }
    int vol = func_0020D928(7, static_cast<int>(wipeout->Rider->Unknown798));
    if (vol > 127) {
        vol = 127;
    }
    if (vol < 0) {
        vol = 0;
    }
    wipeout->Rider->Unknown5AEC = vol;
    SFX_Begin(0, 0x33);
    OPTS_Vol(vol);
    OPTS_VolControl(GetCurrAppliedVolumePtr(4));
    OPTS_Position(&wipeout->Rider->Unknown140);
    OPTS_Viewport(GetClosestCamera(wipeout ? wipeout->Rider : 0));
    OPTS_Ptr(wipeout);
    OPTS_Callback(reinterpret_cast<tSndPlayCallback>(&cBXAudio::HandleWipeoutSlide));
    OPTS_CloseOnEnd(false);
    wipeout->Rider->Unknown5AE8 = SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", HandleWipeoutSlide__8cBXAudioP20cBankMonitorInstancef);
#ifdef SKIP_ASM
// 95.0%, see doc/problematic_functions.md
// Silences the slide while the rider is off the ground, and lets it go once the rider has no slide sound.
void cBXAudio::HandleWipeoutSlide(cBankMonitorInstance* Inst, float Time)
{
    cWipeOutControl* wipeout = static_cast<cWipeOutControl*>(Inst->mPtr);
    if (wipeout->Rider->Unknown5AE8 < 0) {
        Inst->Reset();
    } else if (wipeout->Unknown08 > 0.1f) {
        Inst->mBaseVol = 0;
    } else {
        Inst->mBaseVol = wipeout->Rider->Unknown5AEC;
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", WipeoutSlideEnd__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::WipeoutSlideEnd(cBoarder* rider)
{
    if (rider->Unknown5AE8 >= 0) {
        D_00343050->BANKMONITOR_StopHandle(rider->Unknown5AE8, 0.75f, MONITOR_BANK);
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
// 99.3%, see doc/problematic_functions.md
void cBXAudio::Tweak(cBoarder* rider)
{
    if (func_0021E688() && rider->Unknown41C == 1) {
        SFX_Begin(0, 0x77);
        OPTS_VolControl(GetCurrAppliedVolumePtr(4));
        OPTS_Position(&rider->Unknown140);
        OPTS_Viewport(GetClosestCamera(rider));
        SFX_End();
    }
}
#endif

void func_00218E20()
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

INCLUDE_ASM("sound/bxaudio", func_00218EB0__8cBXAudio);
#ifdef SKIP_ASM
// 99.9%, see doc/problematic_functions.md
void cBXAudio::func_00218EB0()
{
    func_00233A18();
    SFX_Begin(0, 0x7B);
    OPTS_VolControl(GetCurrAppliedVolumePtr(4));
    SFX_End();
    STREAM_Purge(3);
    func_0021C4D0();
    func_0021D5C8();
}
#endif

INCLUDE_ASM("sound/bxaudio", func_002190F0__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_002190F0()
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

INCLUDE_ASM("sound/bxaudio", func_002191C0__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::func_002191C0(cBoarder* rider)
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
// 77.7%, see doc/problematic_functions.md
int cBXAudio::TurboUseCheck(cMonitorInstance* Inst)
{
    if (Unknown6E3C == 0) {
        cBoarder* rider = static_cast<cBoarder*>(Inst->mPtr);
        if (0.875f < rider->Unknown1C) {
            func_00233E10(rider);
        }
    }
    return 1;
}
#endif

INCLUDE_ASM("sound/bxaudio", func_002192A8__8cBXAudioP8cBoarderi);
#ifdef SKIP_ASM
// 98.9%, see doc/problematic_functions.md
void cBXAudio::func_002192A8(cBoarder* rider, int flag)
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

INCLUDE_ASM("sound/bxaudio", func_00219760__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::func_00219760(cBoarder* rider)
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

INCLUDE_ASM("sound/bxaudio", func_002197D8__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
// 99.8%, see doc/problematic_functions.md
void cBXAudio::func_002197D8(cBoarder* rider)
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
// 99.9%, see doc/problematic_functions.md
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
        func_002347C8(rider1, rider2);
        return;
    }
    func_002347C8(rider3, rider1);
}
#endif

INCLUDE_ASM("sound/bxaudio", func_00219D70__8cBXAudiof);
#ifdef SKIP_ASM
// 99.2%, see doc/problematic_functions.md
void cBXAudio::func_00219D70(float value)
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

INCLUDE_ASM("sound/bxaudio", func_00219FC0__8cBXAudiof);
#ifdef SKIP_ASM
// 99.2%, see doc/problematic_functions.md
void cBXAudio::func_00219FC0(float value)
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
// 99.9%, see doc/problematic_functions.md
void cBXAudio::func_0021A210()
{
    func_002D0908();
    int over = func_002D3338(Unknown742C) != 0;
    func_002D0938();
    if (!over) {
        BANKMONITOR_StopHandle(Unknown742C, 0.0f, MONITOR_BANK);
    }
    SFX_Begin(0, 0x4D);
    OPTS_VolControl(GetCurrAppliedVolumePtr(4));
    Unknown742C = SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0021A468__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_0021A468()
{
    for (int i = 199; i >= 0; i--) {
        Unknown6AE0[i] = 0;
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0021A498__8cBXAudioPc);
#ifdef SKIP_ASM
void cBXAudio::func_0021A498(char* names)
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

INCLUDE_ASM("sound/bxaudio", func_0021A548__8cBXAudioi);
#ifdef SKIP_ASM
// 78.8%, see doc/problematic_functions.md
int cBXAudio::func_0021A548(int index)
{
    if (Unknown6AE0[index] == 0) {
        int status = cBankManager::mBank[6].mBankStatus;
        if (status >= 0) {
            if (status < LOADING) {
                func_0021A468();
                BANK_UnLoad(6);
            } else if (status == LOADING) {
                return -1;
            }
        }
    }
    int status = BANK_Status(6);
    if (status == USED) {
        return 1;
    }
    if (status < LOADING) {
        if (status == EMPTY) {
            Unknown6AE0[index] = 1;
            BANK_AsyncLoad(6, Unknown38E0[index], 0x10);
        } else {
            return -1;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0021A640__8cBXAudioPc);
#ifdef SKIP_ASM
int cBXAudio::func_0021A640(char* name)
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

// VU0: the absolute value of the dot product of two of the rider's vectors (not decompiled).
INCLUDE_ASM("sound/bxaudio", func_0021A6A8__FP8cBoarder);

INCLUDE_ASM("sound/bxaudio", func_0021A6F0__FP8cBoarder);
#ifdef SKIP_ASM
// 98.7%, see doc/problematic_functions.md
int func_0021A6F0(cBoarder* rider)
{
    int value = static_cast<int>(rider->Unknown160);
    return value < 0 ? -value : value;
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0021A710__FP8cBoarder);
#ifdef SKIP_ASM
// 85.8%, see doc/problematic_functions.md
int func_0021A710(cBoarder* rider)
{
    int value = static_cast<int>(rider->Unknown214.Vector.X * 127.0f);
    return value < 0 ? -value : value;
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0021A740__FP8cBoarder);
#ifdef SKIP_ASM
int func_0021A740(cBoarder* rider)
{
    int a = func_0021A6A8(rider);
    int b = func_0021A6F0(rider);
    return (a >> 2) + (b << 1);
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0021A788__FP8cBoarder);
#ifdef SKIP_ASM
int func_0021A788(cBoarder* rider)
{
    int a = func_0021A740(rider);
    return a + func_0021A6A8(rider);
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0021A7C8);

INCLUDE_ASM("sound/bxaudio", func_0021AE90__FP15tAudioUnknown50P8cBoarderPiT2);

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
        int speed = func_0021A6A8(rider);
        vol = func_0020D928(5, speed);
        pitch = func_0020D928(6, speed);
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
    Inst->func_0021E7E0(pitch);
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
            func_0021AE90(&Unknown745C[0][surface], rider, &vol, &pitch);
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
    Inst->func_0021E7E0(pitch);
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
            func_0021AE90(&Unknown745C[1][Surface(rider)], rider, &vol, &pitch);
        }
    }
    Inst->UpdateVol(vol);
    Inst->func_0021E7E0(pitch);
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
            func_0021AE90(&Unknown745C[2][Surface(rider)], rider, &vol, &pitch);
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
    Inst->func_0021E7E0(pitch);
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0021B828);

void func_0021BC60()
{
}

INCLUDE_ASM("sound/bxaudio", func_0021BC68__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_0021BC68()
{
    if (mPreset == 0) {
        mPreset = 5;
    } else {
        mPreset--;
    }
    SetPreset(mPreset);
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0021BC88__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_0021BC88()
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
        func_00212210(kLevel);
        break;
    case 1:
        SetCurrVolume(1, kLevel);
        SetCurrVolume(4, kLevel);
        SetCurrVolume(2, 0.0f);
        SetCurrVolume(3, 0.0f);
        func_00212210(0.0f);
        func_00212270(1);
        break;
    case 2:
        SetCurrVolume(1, 0.0f);
        SetCurrVolume(4, kLevel);
        SetCurrVolume(2, kLevel);
        SetCurrVolume(3, kLevel);
        func_00212210(kLevel);
        func_00212270(1);
        break;
    case 3:
        SetCurrVolume(1, 0.0f);
        SetCurrVolume(4, kLevel);
        SetCurrVolume(2, 0.0f);
        SetCurrVolume(3, 0.0f);
        func_00212210(0.0f);
        func_00212270(1);
        break;
    case 4:
        SetCurrVolume(1, kLevel);
        SetCurrVolume(4, 0.0f);
        SetCurrVolume(2, 0.0f);
        SetCurrVolume(3, 0.0f);
        func_00212210(0.0f);
        func_00212270(1);
        break;
    case 5:
        SetCurrVolume(1, 0.0f);
        SetCurrVolume(4, 0.0f);
        SetCurrVolume(2, 0.0f);
        SetCurrVolume(3, 0.0f);
        func_00212210(0.0f);
        func_00212270(0);
        break;
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", ReplayMode__8cBXAudio);
#ifdef SKIP_ASM
int cBXAudio::ReplayMode()
{
    cReplay* replay = D_00337C58->Unknown730->Unknown40;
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
    if (D_00337C58->Unknown730) {
        return &D_00337C58->Unknown730->Views[viewport].View.Position;
    }
    cList* scene = &D_00337C58->Unknown734->Scene;
    cFE3DThing* camera = static_cast<cFE3DThing*>(func_0026FE50(scene, bxStringHash("cFE3DCameraAnimated")));
    return &camera->Unknown80;
}
#endif

INCLUDE_ASM("sound/bxaudio", GetNumViews__8cBXAudio);
#ifdef SKIP_ASM
int cBXAudio::GetNumViews()
{
    cAIUnknown730* game = D_00337C58->Unknown730;
    if (game) {
        return game->Unknown298;
    }
    return 1;
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0021C0A0__8cBXAudioP8cBoarderPii);
#ifdef SKIP_ASM
void cBXAudio::func_0021C0A0(cBoarder* rider, int* event, int start)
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
                    func_00225318(1);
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
                    func_00225318(3);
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
                    func_00225318(5);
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
                func_0021C348(event);
            }
            break;
        case 3:
            if (Unknown6E54 == 1) {
                Unknown6E60 = 0;
                func_0021C348(event);
            }
            break;
        case 4:
            if (Unknown6E50 == 2) {
                Unknown6E5C = 0;
                func_0021C348(event);
            }
            break;
        case 5:
            if (Unknown6E54 == 2) {
                Unknown6E60 = 0;
                func_0021C348(event);
            }
            break;
        case 6:
            if (Unknown6E50 == 3) {
                Unknown6E5C = 0;
                func_0021C348(event);
            }
            break;
        case 7:
            if (Unknown6E54 == 3) {
                Unknown6E60 = 0;
                func_0021C348(event);
            }
            break;
        }
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0021C348__8cBXAudioPi);
#ifdef SKIP_ASM
void cBXAudio::func_0021C348(int* event)
{
    MONITOR_Create(1000, static_cast<tMonitorCallback>(&cBXAudio::func_0021C370), 0, *event, 0, 0, 0);
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0021C370__8cBXAudioP16cMonitorInstance);
#ifdef SKIP_ASM
int cBXAudio::func_0021C370(cMonitorInstance* Inst)
{
    switch (Inst->mData1) {
    case 2:
        if (Unknown6E5C != 1 && Unknown6E54 == 0) {
            Unknown6E50 = 0;
            Unknown3704 = 0;
            func_00225318(2);
        }
        break;
    case 3:
        if (Unknown6E60 != 1) {
            Unknown6E50 = 0;
            Unknown3704 = 0;
            Unknown6E54 = 0;
            func_00225318(2);
        }
        break;
    case 4:
        if (Unknown6E5C != 2 && Unknown6E54 == 0) {
            Unknown6E50 = 0;
            Unknown3704 = 0;
            func_00225318(4);
        }
        break;
    case 5:
        if (Unknown6E60 != 2) {
            Unknown6E50 = 0;
            Unknown3704 = 0;
            Unknown6E54 = 0;
            func_00225318(4);
        }
        break;
    case 6:
        if (Unknown6E5C != 3 && Unknown6E54 == 0) {
            Unknown6E50 = 0;
            Unknown3704 = 0;
            func_00225318(6);
        }
        break;
    case 7:
        if (Unknown6E60 != 3) {
            Unknown6E50 = 0;
            Unknown3704 = 0;
            Unknown6E54 = 0;
            func_00225318(6);
        }
        break;
    }
    return 1;
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0021C4D0__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_0021C4D0()
{
    if (Unknown6E50 > 0) {
        func_00225318(Unknown6E50 * 2);
        Unknown6E50 = 0;
        Unknown3704 = 0;
        Unknown6E54 = 0;
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0021C510__8cBXAudioPCc);
#ifdef SKIP_ASM
void cBXAudio::func_0021C510(const char* path)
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
            func_00225C40(rider);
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
    func_00225CA8();
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0021C6D0__8cBXAudio);
#ifdef SKIP_ASM
// 95.7%, see doc/problematic_functions.md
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
    if (Unknown6E90 != 0 && Unknown6E94 < Unknown6E80->Unknown5820.Unknown88) {
        func_0021C6C0();
        func_0021E248();
        Unknown6E8C = 0;
        Unknown6E94 = Unknown6E80->Unknown5820.Unknown88;
        Unknown6E88 = 0;
        Unknown6E90 = 0;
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
        func_002D0908();
        int over = func_002D3338(Unknown7450) != 0;
        func_002D0938();
        if (!over) {
            BANKMONITOR_StopHandle(Unknown7450, 0.5f, MONITOR_BANK);
        }
        Unknown7450 = 0;
        Unknown7454 = 1;
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0021CA20__8cBXAudioP10FileParserPCcT2);

INCLUDE_ASM("sound/bxaudio", func_0021CE78__8cBXAudioPCc);
#ifdef SKIP_ASM
void cBXAudio::func_0021CE78(const char* path)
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

INCLUDE_ASM("sound/bxaudio", func_0021CF38__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_0021CF38()
{
    MUSIC_FadeVolume(0, 0.5f);
    STREAM_Create(2, GetCurrAppliedVolumePtr(5), 16, 0x37000);
    STREAM_SetBigFile(2, "data/audio/jukebox.big");
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0021CFA0__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::func_0021CFA0(int index)
{
    if (index < Unknown6E98) {
        char* name = Unknown6E9C[index];
        if (libc__strcmp(name, "") != 0) {
            STREAM_Queue(2, 2000, name, 0);
        }
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0021D020__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_0021D020()
{
    STREAM_Purge(2);
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0021D028__8cBXAudio);
#ifdef SKIP_ASM
int cBXAudio::func_0021D028()
{
    int result = 0;
    if (func_00229F60(2) == 0) {
        result = STREAM_Playing(2) == 0;
    }
    return result;
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0021D078__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_0021D078()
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

INCLUDE_ASM("sound/bxaudio", func_0021D0C0);

INCLUDE_ASM("sound/bxaudio", func_0021D5C8__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_0021D5C8()
{
    if (Unknown7424 >= 0) {
        D_00343050->BANKMONITOR_StopHandle(Unknown7424, 2.0f, MONITOR_BANK);
    }
    Unknown7424 = -1;
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0021D610__8cBXAudioif);
#ifdef SKIP_ASM
void cBXAudio::func_0021D610(int mode, float value)
{
    if (mode == 4) {
        if (Unknown7444 != 0) {
            DuckVolume(func_0020D9F0(Unknown743C), 1.0f, 1.0f);
            Unknown7444 = 0;
        }
    } else {
        Unknown7440 = value;
    }
    Unknown743C = mode;
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0021D680__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
// 99.4%, see doc/problematic_functions.md
void cBXAudio::func_0021D680(cBoarder* rider)
{
    if (rider->Unknown41C == 1) {
        SFX_Begin(1, 0x51);
        OPTS_Vol(127);
        OPTS_VolControl(GetCurrAppliedVolumePtr(4));
        OPTS_Position(&rider->Unknown140);
        OPTS_Viewport(GetClosestCamera(rider));
        SFX_End();
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0021D9B0__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
// 99.4%, see doc/problematic_functions.md
void cBXAudio::func_0021D9B0(cBoarder* rider)
{
    if (rider->Unknown41C == 1) {
        SFX_Begin(1, 0x50);
        OPTS_Vol(127);
        OPTS_VolControl(GetCurrAppliedVolumePtr(4));
        OPTS_Position(&rider->Unknown140);
        OPTS_Viewport(GetClosestCamera(rider));
        SFX_End();
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0021DCE0__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
// 99.6%, see doc/problematic_functions.md
void cBXAudio::func_0021DCE0(cBoarder* rider)
{
    if (ReplayMode() == 0) {
        if (rider->Unknown418 < 0) {
            cBoarder* focus = GetFocusRider(-1);
            if (focus == rider) {
                func_0021C6D0();
                Unknown6E80 = focus;
                Unknown6E94 = focus->Unknown5820.Unknown88;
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
// 99.9%, see doc/problematic_functions.md
void cBXAudio::func_0021DDC0()
{
    SFX_Begin(5, 1);
    OPTS_VolControl(GetCurrAppliedVolumePtr(6));
    Unknown7458 = SFX_End();
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0021DFE8__8cBXAudio);
#ifdef SKIP_ASM
// 99.3%, see doc/problematic_functions.md
void cBXAudio::func_0021DFE8()
{
    func_002D0908();
    int over = func_002D3338(Unknown7458) != 0;
    func_002D0938();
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
// 99.9%, see doc/problematic_functions.md
void cBXAudio::func_0021E248()
{
    func_002D0908();
    int over = func_002D3338(Unknown7458) != 0;
    func_002D0938();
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

INCLUDE_ASM("sound/bxaudio", func_0021E4F0__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_0021E4F0()
{
    func_00228D10(0);
    PauseAudio();
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0021E520__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_0021E520()
{
    ResumeAudio();
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0021E528__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::func_0021E528(cBoarder* rider)
{
    if (rider == GetFocusRider(rider->Unknown38)) {
        D_00343050->func_00221068(2, ReplayMode() ? 0 : rider->Unknown38);
    }
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0021E598);

INCLUDE_ASM("sound/bxaudio", func_0021E640__8cBXAudio);
#ifdef SKIP_ASM
int cBXAudio::func_0021E640()
{
    return Unknown6E50;
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0021E648__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::func_0021E648(int value)
{
    Unknown6E54 = value;
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0021E650__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::func_0021E650(int value)
{
    Unknown6E50 = value;
    Unknown3704 = value;
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0021E660__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_0021E660()
{
    Unknown6E00 = 0;
    Unknown6E04 = 1;
}
#endif

INCLUDE_ASM("sound/bxaudio", SetRailSurface__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::SetRailSurface(int value)
{
    Unknown6E40 = value;
}
#endif

INCLUDE_ASM("sound/bxaudio", GetAudioUpdateState__8cBXAudio);
#ifdef SKIP_ASM
int cBXAudio::GetAudioUpdateState()
{
    return Unknown6E34;
}
#endif

INCLUDE_ASM("sound/bxaudio", GetAudioMode__8cBXAudio);
#ifdef SKIP_ASM
int cBXAudio::GetAudioMode()
{
    return Unknown3838;
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0021E688__8cBXAudio);
#ifdef SKIP_ASM
int cBXAudio::func_0021E688()
{
    return Unknown3844;
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0021E690__8cBXAudio);
#ifdef SKIP_ASM
int cBXAudio::func_0021E690()
{
    return func_0021E688();
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0021E6B0__8cBXAudio);
#ifdef SKIP_ASM
float cBXAudio::func_0021E6B0()
{
    return Unknown383C;
}
#endif

INCLUDE_ASM("sound/bxaudio", func_0021E6B8__8cBXAudio);
#ifdef SKIP_ASM
int cBXAudio::func_0021E6B8()
{
    return mPreset;
}
#endif

INCLUDE_ASM("sound/bxaudio", SndRand__8cBXAudio);
#ifdef SKIP_ASM
unsigned int cBXAudio::SndRand()
{
    return BXrand();
}
#endif
