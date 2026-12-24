#include "common.h"
#ifdef SKIP_ASM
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
cSpeechBank* LoadSpeechBank(const char* name, void* data)
{
    char path[0x100];
    int ownsData = data == 0;
    sprintf(path, "%s.hdr", name);
    if (data == 0) {
        if (!FILE_exists(path)) {
            return 0;
        }
        data = REAL__loadfileadr_(path, 0);
    }
    cSpeechBank* bank = new ("SpeechBank", 0) cSpeechBank;
    bank->mOwnsData = ownsData;
    bank->mData = data;
    bank->mBank = SPCH_AddBank(data);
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
cSpeechInstance::cSpeechInstance(int index, int stream, const char* section, float* volControl, int a5)
{
    mStream = stream;
    Unknown004 = a5;
    mNumSlots = 0;
    mNumBanks = 0;
    Unknown348 = 0;
    Unknown34C = 0;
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
// Descriptive name: SSX 3 (descriptive): kpSpeechConfigFilename at 0x004A37B0.
extern const char* kpSpeechConfigFilename; // the speech config file

// Reads the section's file names, and loads its headers file and banks.
void cSpeechInstance::LoadConfig(int index, const char* section)
{
    FileParser file(kpSpeechConfigFilename, 0x10);
    if (file.FindPartialSection(section)) {
        file.SkipSectionNames();
        char path[0x100];
        char value[0x40];
        char directory[0x40];
        char bankName[0x20];
        char bankPath[0x60];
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
                    int length = func_002FD260(path);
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
                        char* data = static_cast<char*>(mSlotData[mNumSlots]) + offset;
                        if (data != mSlots[mNumSlots].mData) {
                            sprintf(bankPath, "%s%s", directory, name);
                            bankPath[func_002FD260(bankPath) - 4] = 0;
                            AddBank(bankPath, data);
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
int cSpeechInstance::IsReady()
{
    int state = gpSpeechSys->STREAM_Requests(mStream);
    if (state == 0) {
        return 1;
    }
    if (state == 1) {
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
void cSpeechInstance::Update(int value)
{
    if (IsReady()) {
        SPCH_Play(value);
    }
}
#endif

INCLUDE_ASM("sound/speechsys", AddBank__15cSpeechInstancePCcPv);
#ifdef SKIP_ASM
void cSpeechInstance::AddBank(const char* name, void* data)
{
    mBanks[mNumBanks] = LoadSpeechBank(name, data);
    if (mBanks[mNumBanks]) {
        mNumBanks++;
        gNumSpeechBanksLoaded++;
    }
}
#endif

INCLUDE_ASM("sound/speechsys", FindBank__15cSpeechInstanceP13tSpeechSample);
#ifdef SKIP_ASM
int cSpeechInstance::FindBank(tSpeechSample* sample)
{
    for (int i = 0; i < mNumBanks; i++) {
        if (mBanks[i]->IsBank(sample->mBank)) {
            char name[0x100];
            sprintf(name, "%s.dat", mBanks[i]->mName);
            int handle = -1;
            int length = static_cast<int>(gpSpeechSys->STREAM_RequestLength(Unknown004));
            int otherTime = static_cast<int>(gpSpeechSys->STREAM_TimeRemaining(Unknown004));
            int time = static_cast<int>(gpSpeechSys->STREAM_TimeRemaining(mStream));
            int difference = abs(time - otherTime);
            if (gpSpeechSys->STREAM_Requests(mStream) && Unknown348 && Unknown004 != -1) {
                if (gpSpeechSys->STREAM_Playing(mStream)) {
                    if (otherTime > 300) {
                        if (difference >= 40) {
                            if (otherTime - 30 < time) {
                                otherTime += length;
                            }
                            otherTime -= 30;
                            handle = gpSpeechSys->PlayPositional(mStream, name, sample->mOffset, mPosition, -1, mPtr,
                                                                mRadius);
                            if (handle >= 0) {
                                gpSpeechSys->MONITOR_Create(otherTime,
                                                           static_cast<tMonitorCallback>(&cStreamSys::STREAM_ReleaseHoldCallback), 0,
                                                           handle, 0, 0, 0);
                            }
                            return handle;
                        }
                        return gpSpeechSys->PlayPositional(mStream, name, sample->mOffset, mPosition, Unknown34C, mPtr,
                                                          mRadius);
                    } else {
                        otherTime -= 30;
                        otherTime += length;
                        handle = gpSpeechSys->PlayPositional(mStream, name, sample->mOffset, mPosition, -1, mPtr,
                                                            mRadius);
                        if (handle >= 0) {
                            gpSpeechSys->MONITOR_Create(otherTime,
                                                       static_cast<tMonitorCallback>(&cStreamSys::STREAM_ReleaseHoldCallback), 0,
                                                       handle, 0, 0, 0);
                        }
                        return handle;
                    }
                } else {
                    return gpSpeechSys->PlayPositional(mStream, name, sample->mOffset, mPosition, Unknown34C, mPtr,
                                                      mRadius);
                }
            } else if (Unknown348 && Unknown004 != -1) {
                otherTime -= 30;
                if (otherTime < 300) {
                    otherTime += length;
                }
                handle = gpSpeechSys->PlayPositional(mStream, name, sample->mOffset, mPosition, -1, mPtr, mRadius);
                if (handle >= 0) {
                    gpSpeechSys->MONITOR_Create(otherTime,
                                               static_cast<tMonitorCallback>(&cStreamSys::STREAM_ReleaseHoldCallback), 0,
                                               handle, 0, 0, 0);
                }
                return handle;
            }
            return gpSpeechSys->PlayPositional(mStream, name, sample->mOffset, mPosition, Unknown34C, mPtr, mRadius);
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("sound/speechsys", func_002286D8__15cSpeechInstancei);
#ifdef SKIP_ASM
void cSpeechInstance::func_002286D8(int value)
{
    Unknown348 = value;
}
#endif

INCLUDE_ASM("sound/speechsys", func_002286E0__15cSpeechInstancei);
#ifdef SKIP_ASM
void cSpeechInstance::func_002286E0(int value)
{
    Unknown34C = value;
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
    mSpeechInstance = new ("mSpeechInstance", 0) cSpeechInstance*[2];
    for (int i = 0; i < 2; i++) {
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
void bxLogPrint(char* format, ...);

void cSpeechSys::SPEECH_Init()
{
    int sampleDataRate = SPCH_GetSampleDataRate(0x5622, 0x10, 1);
    int random = SndRand();
    bxLogPrint("SPCH_Init: rNum=%d\n", random);
    SPCH_Init(findSpeechBank, random, sampleDataRate);
    int size = SPCH_GetBankPtrMemSize(300);
    mBankMem = REAL__MEM_alloc("bank mem", size, 0);
    SPCH_InitBankMem(300, mBankMem);
}
#endif

INCLUDE_ASM("sound/speechsys", SPEECH_Deinit__10cSpeechSys);
#ifdef SKIP_ASM
void cSpeechSys::SPEECH_Deinit()
{
    for (int i = 0; i < 2; i++) {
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
    for (int i = 0; i < 2; i++) {
        if (mSpeechInstance[i]) {
            mSpeechInstance[i]->Update(i);
        }
    }
}
#endif

INCLUDE_ASM("sound/speechsys", SPEECH_CreateChannel__10cSpeechSysiiPCcPfi);
#ifdef SKIP_ASM
void cSpeechSys::SPEECH_CreateChannel(int index, int stream, const char* section, float* volControl, int a5)
{
    mSpeechInstance[index] = new ("SpeechInstance", 0) cSpeechInstance(index, stream, section, volControl, a5);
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
    for (int i = 0; i < 2; i++) {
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

INCLUDE_ASM("sound/speechsys", func_00228B88__10cSpeechSysii);
#ifdef SKIP_ASM
void cSpeechSys::func_00228B88(int index, int value)
{
    if (mSpeechInstance[index]) {
        mSpeechInstance[index]->func_002286D8(value);
    }
}
#endif

INCLUDE_ASM("sound/speechsys", func_00228BB0__10cSpeechSysii);
#ifdef SKIP_ASM
void cSpeechSys::func_00228BB0(int index, int value)
{
    if (mSpeechInstance[index]) {
        mSpeechInstance[index]->func_002286E0(value);
    }
}
#endif

INCLUDE_ASM("sound/speechsys", SPEECH_SetRequest__10cSpeechSysiP6t4vectPFi_vif);
#ifdef SKIP_ASM
// Plays what the speech library has chosen on a channel, at a position.
// Retail stores mPtr before the radius test and again after it.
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

INCLUDE_ASM("sound/speechsys", _GLOBAL_$I$findSpeechBank__Fi);
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#endif

INCLUDE_RODATA("sound/speechsys", _vt$10cSpeechSys);

INCLUDE_ASM("sound/speechsys", __tf10cSpeechSys);

INCLUDE_ASM("sound/speechsys", func_00228F08__FPv);
#ifdef SKIP_ASM
// Gives a block back to the game's pool when it lies inside it, otherwise to REAL (a copy of operator delete).
void func_00228F08(void* block)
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

INCLUDE_ASM("sound/speechsys", func_00228F48__FPv);
#ifdef SKIP_ASM
// Gives a block back to the game's pool when it lies inside it, otherwise to REAL (a copy of operator delete).
void func_00228F48(void* block)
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
#include "sound/speechsys.h"

extern const char D_003A0398[];

cSoundSys* SoundSys = 0;
const char* kpSpeechConfigFilename = D_003A0398;
cSpeechSys* gpSpeechSys = 0;
int gNumSpeechBanksLoaded = 0;
int gPlayingOutSpeech = 0;
