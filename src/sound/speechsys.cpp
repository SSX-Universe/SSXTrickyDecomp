#include "common.h"
#ifdef SKIP_ASM
#include "bx/core/logprint.h"
#include "gamevecdelete.h"
#include "sound/bankmanager.h"
#include "ai/boarder.h"
#include "sound/speechsys.h"
#endif
#include "realmem.h"
#include "snd2.h"
#include "spch.h"
#include "spch_internal.h"
#include "filesys.h"
#include "filesys_internal.h"
#include "stdio.h"
#include "string.h"
#include "sound/controller.h"

cSoundSys* SoundSys = 0;
const char* kpSpeechConfigFilename = "data/config/speech.inf";
cSpeechSys* gpSpeechSys = 0;
int gNumSpeechBanksLoaded = 0;
int gPlayingOutSpeech = 0;

INCLUDE_ASM("sound/speechsys", findSpeechBank__Fi);
#ifdef SKIP_ASM
// The library's request is the address of the sample's record. Nothing plays while a channel is being played out.
int findSpeechBank(int request)
{
    if (gPlayingOutSpeech) {
        return -1;
    }
    return gpSpeechSys->SPEECH_FindBank(reinterpret_cast<tSpeechSample*>(request));
}
#endif

INCLUDE_RODATA("sound/speechsys", D_003A0388);

INCLUDE_RODATA("sound/speechsys", D_003A0398);

INCLUDE_ASM("sound/speechsys", LoadSpeechBank__FPCcPv);
#ifdef SKIP_ASM
cSpeechBank* LoadSpeechBank(const char* name, void* header)
{
    char path[256];
    int ownsData = header == 0;
    sprintf(path, "%s.hdr", name);
    if (header == 0) {
        if (!FILE_exists(path)) {
            return 0;
        }
        header = REAL__loadfileadr_(path, 0);
    }
    cSpeechBank* bank = new ("SpeechBank", 0) cSpeechBank;
    bank->mOwnsData = ownsData;
    bank->mData = header;
    bank->mBank = SPCH_AddBank(header);
    libc__strcpy_newlib_(bank->mName, name);
    return bank;
}
#endif

INCLUDE_ASM("sound/speechsys", __11cSpeechBank);
#ifdef SKIP_ASM
cSpeechBank::cSpeechBank()
{
    mOwnsData = 0;
    mBank = -1;
    mData = 0;
    mName[0] = 0;
}
#endif

INCLUDE_ASM("sound/speechsys", _$_11cSpeechBank);
#ifdef SKIP_ASM
cSpeechBank::~cSpeechBank()
{
    SPCH_FreeBank(mBank);
    if (mOwnsData) {
        REAL__MEM_free(mData);
    }
}
#endif

INCLUDE_ASM("sound/speechsys", IsBank__11cSpeechBanki);
#ifdef SKIP_ASM
int cSpeechBank::IsBank(int bank)
{
    return bank == mBank;
}
#endif

INCLUDE_ASM("sound/speechsys", __15cSpeechInstanceiiPCcPfi);
#ifdef SKIP_ASM
cSpeechInstance::cSpeechInstance(int index, int stream, const char* section, float* volControl, int syncStream)
{
    mStream = stream;
    mSyncStream = syncStream;
    mNumSlots = 0;
    mNumBanks = 0;
    mSync = 0;
    mHold = 0;
    mPosition = 0;
    mPtr = 0;
    mRadius = 0;
    Unknown008[0] = 0;
    for (int i = 0; i < 4; i++) {
        mSlots[i].mData = 0;
        mSlots[i].mLoaded = false;
    }
    gpSpeechSys->STREAM_Create(mStream, volControl, 0, 0x20000);
    LoadConfig(index, section);
}
#endif

INCLUDE_ASM("sound/speechsys", LoadConfig__15cSpeechInstanceiPCc);
#ifdef SKIP_ASM
// Descriptive name: the path of the speech's config file, as SSX 3's kpSpeechConfigFilename.
extern const char* kpSpeechConfigFilename;

// Reads the section's file names, and loads its headers file and banks.
void cSpeechInstance::LoadConfig(int index, const char* section)
{
    FileParser file(kpSpeechConfigFilename, MEMF_FROMTOP);
    if (file.FindPartialSection(section)) {
        file.SkipSectionNames();
        char path[256];
        char value[64];
        char directory[64];
        char bankName[32];
        char bankPath[96];
        while (!file.IsEOF()) {
            char* key = file.GetName();
            if (stricmp_("BIGFILE", key) == 0) {
                file.AssignString("BIGFILE", value);
                gpSpeechSys->STREAM_SetBigFile(mStream, value);
            }
            if (stricmp_("BASEPATH", key) == 0) {
                file.AssignString("BASEPATH", mBasePath);
                sprintf(path, "%sheaders.big", mBasePath);
                mSlotData[mNumSlots] = FILE_loadz(path, 0);
                if (mSlotData[mNumSlots]) {
                    directory[0] = 0;
                    sprintf(path, "%seventdat\\events.evt", mBasePath);
                    char* entry = path;
                    int length = libc__strlen(path);
                    for (int i = 0; i < length; i++) {
                        if (path[i] == '|') {
                            strncpy(directory, path, i + 1);
                            entry = &path[i + 1];
                            directory[i + 1] = 0;
                            break;
                        }
                    }
                    void* events = BIG_locatez(mSlotData[mNumSlots], entry);
                    mSlots[mNumSlots].mData = events;
                    mSlots[mNumSlots].mLoaded = false;
                    if (!events) {
                        REAL__MEM_free(mSlotData[mNumSlots]);
                        mSlotData[mNumSlots] = 0;
                        break;
                    }
                    SPCH_AddEventDB(static_cast<VoxDat*>(events), index);
                    int count = BIG_count(mSlotData[mNumSlots]);
                    for (int entryIndex = 0; entryIndex < count; entryIndex++) {
                        int offset;
                        char* name = BIG_locateentryz(mSlotData[mNumSlots], 0, entryIndex, &offset, 0);
                        char* header = static_cast<char*>(mSlotData[mNumSlots]) + offset;
                        if (header != mSlots[mNumSlots].mData) {
                            sprintf(bankPath, "%s%s", directory, name);
                            bankPath[libc__strlen(bankPath) - 4] = 0;
                            AddBank(bankPath, header);
                        }
                    }
                    mNumSlots++;
                } else {
                    sprintf(path, "%seventdat\\events.evt", mBasePath);
                    void* events = FILE_loadz(path, 0);
                    mSlots[mNumSlots].mData = events;
                    if (!events) {
                        break;
                    }
                    mSlots[mNumSlots].mLoaded = true;
                    SPCH_AddEventDB(static_cast<VoxDat*>(events), index);
                    mNumSlots++;
                }
            }
            if (stricmp_("BANK", key) == 0) {
                file.AssignString("BANK", value);
                sprintf(bankName, "%s%s", mBasePath, value);
                AddBank(bankName, 0);
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/speechsys", _$_15cSpeechInstance);
#ifdef SKIP_ASM
cSpeechInstance::~cSpeechInstance()
{
    int i;
    for (i = 0; i < mNumBanks; i++) {
        if (mBanks[i]) {
            delete mBanks[i];
        }
    }
    gNumSpeechBanksLoaded -= mNumBanks;
    for (i = 0; i < mNumSlots; i++) {
        if (mSlotData[i]) {
            REAL__MEM_free(mSlotData[i]);
        }
        if (mSlots[i].mLoaded) {
            REAL__MEM_free(mSlots[i].mData);
            mSlots[i].mLoaded = false;
            mSlots[i].mData = 0;
        }
    }
    gpSpeechSys->STREAM_Destroy(mStream);
}
#endif

INCLUDE_ASM("sound/speechsys", IsReady__15cSpeechInstance);
#ifdef SKIP_ASM
// Ready when nothing is queued, or when the one sample that plays ends within half a second.
int cSpeechInstance::IsReady()
{
    int numRequests = gpSpeechSys->STREAM_Requests(mStream);
    if (numRequests == 0) {
        return 1;
    }
    if (numRequests == 1) {
        if (gpSpeechSys->STREAM_Playing(mStream)) {
            if (static_cast<int>(gpSpeechSys->STREAM_TimeRemaining(mStream)) < 500) {
                return 1;
            }
            return 0;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/speechsys", Update__15cSpeechInstancei);
#ifdef SKIP_ASM
void cSpeechInstance::Update(int channel)
{
    if (IsReady()) {
        SPCH_Play(channel);
    }
}
#endif

INCLUDE_ASM("sound/speechsys", AddBank__15cSpeechInstancePCcPv);
#ifdef SKIP_ASM
void cSpeechInstance::AddBank(const char* name, void* header)
{
    mBanks[mNumBanks] = LoadSpeechBank(name, header);
    if (mBanks[mNumBanks]) {
        mNumBanks++;
        gNumSpeechBanksLoaded++;
    }
}
#endif

// Descriptive name: queues the sample held, and has it released after so many milliseconds.
#define PLAY_LATER(handle, name, sample, releaseTime) \
    handle = gpSpeechSys->PlayPositional(mStream, name, sample->mOffset, mPosition, -1, mPtr, mRadius); \
    if (handle >= 0) { \
        gpSpeechSys->MONITOR_Create( \
            releaseTime, static_cast<tMonitorCallback>(&cStreamSys::STREAM_ReleaseHoldCallback), \
            0, handle, 0, 0, 0); \
    }

// Descriptive names, in milliseconds: how long before the other stream's piece ends a stream that keeps time with it is
// let go, the shortest wait for that, and how close the two streams' ends must be for no wait at all.
enum { RELEASE_EARLY = 30, SHORTEST_WAIT = 300, SAME_TIME = 40 };

INCLUDE_ASM("sound/speechsys", FindBank__15cSpeechInstanceP13tSpeechSample);
#ifdef SKIP_ASM
// Queues the sample if one of the banks has it, and gives its handle, or -1.
int cSpeechInstance::FindBank(tSpeechSample* sample)
{
    for (int i = 0; i < mNumBanks; i++) {
        if (mBanks[i]->IsBank(sample->mBank)) {
            char name[256];
            sprintf(name, "%s.dat", mBanks[i]->mName);
            int handle = -1;
            // A stream that keeps time with another one is let go shortly before that one's piece ends, or one piece
            // later if too little time is left or it is still busy itself then.
            int length = static_cast<int>(gpSpeechSys->STREAM_RequestLength(mSyncStream));
            int releaseTime = static_cast<int>(gpSpeechSys->STREAM_TimeRemaining(mSyncStream));
            int time = static_cast<int>(gpSpeechSys->STREAM_TimeRemaining(mStream));
            int difference = abs(time - releaseTime);
            if (gpSpeechSys->STREAM_Requests(mStream) && mSync && mSyncStream != -1) {
                if (gpSpeechSys->STREAM_Playing(mStream)) {
                    if (releaseTime > SHORTEST_WAIT) {
                        if (difference >= SAME_TIME) {
                            if (releaseTime - RELEASE_EARLY < time) {
                                releaseTime += length;
                            }
                            releaseTime -= RELEASE_EARLY;
                            PLAY_LATER(handle, name, sample, releaseTime)
                            return handle;
                        }
                        return gpSpeechSys->PlayPositional(mStream, name, sample->mOffset, mPosition, mHold, mPtr,
                                                           mRadius);
                    } else {
                        releaseTime -= RELEASE_EARLY;
                        releaseTime += length;
                        PLAY_LATER(handle, name, sample, releaseTime)
                        return handle;
                    }
                } else {
                    return gpSpeechSys->PlayPositional(mStream, name, sample->mOffset, mPosition, mHold, mPtr,
                                                       mRadius);
                }
            } else if (mSync && mSyncStream != -1) {
                releaseTime -= RELEASE_EARLY;
                if (releaseTime < SHORTEST_WAIT) {
                    releaseTime += length;
                }
                PLAY_LATER(handle, name, sample, releaseTime)
                return handle;
            }
            return gpSpeechSys->PlayPositional(mStream, name, sample->mOffset, mPosition, mHold, mPtr, mRadius);
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("sound/speechsys", SetSync__15cSpeechInstancei);
#ifdef SKIP_ASM
void cSpeechInstance::SetSync(int sync)
{
    mSync = sync;
}
#endif

INCLUDE_ASM("sound/speechsys", SetHold__15cSpeechInstancei);
#ifdef SKIP_ASM
void cSpeechInstance::SetHold(int hold)
{
    mHold = hold;
}
#endif

INCLUDE_ASM("sound/speechsys", Purge__15cSpeechInstance);
#ifdef SKIP_ASM
void cSpeechInstance::Purge()
{
    gpSpeechSys->STREAM_Purge(mStream);
}
#endif

INCLUDE_ASM("sound/speechsys", IsPlaying__15cSpeechInstance);
#ifdef SKIP_ASM
int cSpeechInstance::IsPlaying()
{
    return gpSpeechSys->STREAM_Playing(mStream);
}
#endif

INCLUDE_RODATA("sound/speechsys", D_003A0420);

INCLUDE_ASM("sound/speechsys", __10cSpeechSysii14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
cSpeechSys::cSpeechSys(int MaxBanks, int numStreams, eSOUNDDEF_MODE audioMode)
    : cMusicSys(MaxBanks, numStreams, audioMode)
{
    gpSpeechSys = this;
    mBankMem = 0;
    mQueueSpeechCallback = 0;
    mCallbackIndex = -1;
    mSpeechInstance = new ("mSpeechInstance", 0) cSpeechInstance*[NUM_SPEECH_CHANNELS];
    for (int i = 0; i < NUM_SPEECH_CHANNELS; i++) {
        mSpeechInstance[i] = 0;
    }
}
#endif

INCLUDE_ASM("sound/speechsys", _$_10cSpeechSys);
#ifdef SKIP_ASM
cSpeechSys::~cSpeechSys()
{
    if (mSpeechInstance) {
        delete[] mSpeechInstance;
    }
    gpSpeechSys = 0;
}
#endif

INCLUDE_ASM("sound/speechsys", SPEECH_Init__10cSpeechSys);
#ifdef SKIP_ASM

void cSpeechSys::SPEECH_Init()
{
    int sampleDataRate = SPCH_GetSampleDataRate(22050, 16, 1);
    int random = SndRand();
    bxLogPrint("SPCH_Init: rNum=%d\n", random);
    SPCH_Init(findSpeechBank, random, sampleDataRate);
    int size = SPCH_GetBankPtrMemSize(MAX_SPEECH_BANKS);
    mBankMem = REAL__MEM_alloc("bank mem", size, 0);
    SPCH_InitBankMem(MAX_SPEECH_BANKS, mBankMem);
}
#endif

INCLUDE_ASM("sound/speechsys", SPEECH_Deinit__10cSpeechSys);
#ifdef SKIP_ASM
void cSpeechSys::SPEECH_Deinit()
{
    for (int i = 0; i < NUM_SPEECH_CHANNELS; i++) {
        if (mSpeechInstance[i]) {
            delete mSpeechInstance[i];
        }
        mSpeechInstance[i] = 0;
    }
    SPCH_Deinit();
    REAL__MEM_free(mBankMem);
    mBankMem = 0;
}
#endif

INCLUDE_ASM("sound/speechsys", SPEECH_IsReady__10cSpeechSysi);
#ifdef SKIP_ASM
int cSpeechSys::SPEECH_IsReady(int index)
{
    if (mSpeechInstance[index]) {
        return mSpeechInstance[index]->IsReady();
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/speechsys", SPEECH_Update__10cSpeechSys);
#ifdef SKIP_ASM
void cSpeechSys::SPEECH_Update()
{
    for (int i = 0; i < NUM_SPEECH_CHANNELS; i++) {
        if (mSpeechInstance[i]) {
            mSpeechInstance[i]->Update(i);
        }
    }
}
#endif

INCLUDE_ASM("sound/speechsys", SPEECH_CreateChannel__10cSpeechSysiiPCcPfi);
#ifdef SKIP_ASM
void cSpeechSys::SPEECH_CreateChannel(int index, int stream, const char* section, float* volControl, int syncStream)
{
    mSpeechInstance[index] = new ("SpeechInstance", 0) cSpeechInstance(index, stream, section, volControl, syncStream);
}
#endif

INCLUDE_ASM("sound/speechsys", SPEECH_LoadConfig__10cSpeechSysiPCc);
#ifdef SKIP_ASM
void cSpeechSys::SPEECH_LoadConfig(int index, const char* section)
{
    if (mSpeechInstance[index]) {
        mSpeechInstance[index]->LoadConfig(index, section);
    }
}
#endif

INCLUDE_ASM("sound/speechsys", SPEECH_FindBank__10cSpeechSysP13tSpeechSample);
#ifdef SKIP_ASM
// Offers the sample to each channel until one takes it; returns what that channel did.
int cSpeechSys::SPEECH_FindBank(tSpeechSample* sample)
{
    for (int i = 0; i < NUM_SPEECH_CHANNELS; i++) {
        if (mSpeechInstance[i]) {
            int result = mSpeechInstance[i]->FindBank(sample);
            if (result >= 0) {
                if (mCallbackIndex == i) {
                    mQueueSpeechCallback(result);
                }
                return result;
            }
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("sound/speechsys", SPEECH_SetSync__10cSpeechSysii);
#ifdef SKIP_ASM
void cSpeechSys::SPEECH_SetSync(int index, int sync)
{
    if (mSpeechInstance[index]) {
        mSpeechInstance[index]->SetSync(sync);
    }
}
#endif

INCLUDE_ASM("sound/speechsys", SPEECH_SetHold__10cSpeechSysii);
#ifdef SKIP_ASM
void cSpeechSys::SPEECH_SetHold(int index, int hold)
{
    if (mSpeechInstance[index]) {
        mSpeechInstance[index]->SetHold(hold);
    }
}
#endif

INCLUDE_ASM("sound/speechsys", SPEECH_SetRequest__10cSpeechSysiP6t4vectPFi_vif);
#ifdef SKIP_ASM
// Plays what the speech library has chosen on a channel, at a position.
void cSpeechSys::SPEECH_SetRequest(int index, t4vect* position, void (*callback)(int), int speaker, float radius)
{
    if (mSpeechInstance[index]) {
        mSpeechInstance[index]->SetPosition(position, reinterpret_cast<void*>(speaker));
        if (radius > 0.0f) {
            mSpeechInstance[index]->mRadius = radius;
        }
        mSpeechInstance[index]->mPtr = reinterpret_cast<void*>(speaker);
        if (callback) {
            mQueueSpeechCallback = callback;
            mCallbackIndex = index;
        }
        SPCH_Play(index);
        mCallbackIndex = -1;
        mQueueSpeechCallback = 0;
        mSpeechInstance[index]->mRadius = 0.0f;
        mSpeechInstance[index]->mPosition = 0;
        mSpeechInstance[index]->mPtr = 0;
    }
}
#endif

INCLUDE_ASM("sound/speechsys", SPEECH_ClearRequests__10cSpeechSysi);
#ifdef SKIP_ASM
// Plays out what is queued for a channel, with gPlayingOutSpeech set.
void cSpeechSys::SPEECH_ClearRequests(int index)
{
    if (mSpeechInstance[index]) {
        gPlayingOutSpeech = 1;
        for (int i = 0; i < 4; i++) {
            SPEECH_SetRequest(index, 0, 0, 0, 0.0f);
        }
        gPlayingOutSpeech = 0;
    }
}
#endif

INCLUDE_ASM("sound/speechsys", ClearAndPurge__10cSpeechSysi);
#ifdef SKIP_ASM
// The same, and stops the channel.
void cSpeechSys::ClearAndPurge(int index)
{
    if (mSpeechInstance[index]) {
        gPlayingOutSpeech = 1;
        for (int i = 0; i < 4; i++) {
            SPEECH_SetRequest(index, 0, 0, 0, 0.0f);
        }
        gPlayingOutSpeech = 0;
        mSpeechInstance[index]->Purge();
    }
}
#endif

INCLUDE_ASM("sound/speechsys", SPEECH_IsPlaying__10cSpeechSysi);
#ifdef SKIP_ASM
int cSpeechSys::SPEECH_IsPlaying(int index)
{
    if (mSpeechInstance[index]) {
        return mSpeechInstance[index]->IsPlaying();
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/speechsys", SPEECH_GetStreamHandle__10cSpeechSysi);
#ifdef SKIP_ASM
int cSpeechSys::SPEECH_GetStreamHandle(int index)
{
    if (mSpeechInstance[index]) {
        return mSpeechInstance[index]->mStream;
    }
    return -1;
}
#endif

INCLUDE_ASM("sound/speechsys", _GLOBAL_$I$SoundSys);
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#endif

INCLUDE_RODATA("sound/speechsys", _vt$10cSpeechSys);

INCLUDE_ASM("sound/speechsys", __tf10cSpeechSys);

INCLUDE_ASM("sound/speechsys", func_00228F08__FPv);

INCLUDE_ASM("sound/speechsys", func_00228F48__FPv);

INCLUDE_ASM("sound/speechsys", func_00228F88__FPce);
