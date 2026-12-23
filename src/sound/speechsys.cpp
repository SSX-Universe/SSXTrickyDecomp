#include "common.h"
#include "realmem.h"
#include "snd2.h"
#include "spch.h"
#include "spch_internal.h"
#include "filesys.h"
#include "filesys_internal.h"
#include "stdio.h"
#include "string.h"
#include "sound/controller.h"

int func_002FD260(const char* text); // strlen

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
    D_00343700->STREAM_Create(mStream, volControl, 0, 0x20000);
    LoadConfig(index, section);
}
#endif

INCLUDE_ASM("sound/speechsys", LoadConfig__15cSpeechInstanceiPCc);
#ifdef SKIP_ASM
extern const char* D_003436FC; // the speech config file

// Reads the section's file names, and loads its headers file and banks.
void cSpeechInstance::LoadConfig(int index, const char* section)
{
    FileParser file(D_003436FC, 0x10);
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
                D_00343700->STREAM_SetBigFile(mStream, value);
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
                    func_002BAD70(static_cast<VoxDat*>(events), index);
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
                    func_002BAD70(static_cast<VoxDat*>(events), index);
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
    D_00343704 -= mNumBanks;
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
    D_00343700->STREAM_Destroy(mStream);
}
#endif

INCLUDE_ASM("sound/speechsys", func_002282E0__15cSpeechInstance);
#ifdef SKIP_ASM
int cSpeechInstance::func_002282E0()
{
    int state = D_00343700->STREAM_Requests(mStream);
    if (state == 0) {
        return 1;
    }
    if (state == 1) {
        if (D_00343700->STREAM_Playing(mStream)) {
            if (static_cast<int>(D_00343700->STREAM_TimeRemaining(mStream)) < 500) {
                return 1;
            }
            return 0;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/speechsys", func_00228370__15cSpeechInstancei);
#ifdef SKIP_ASM
void cSpeechInstance::func_00228370(int value)
{
    if (func_002282E0()) {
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
        D_00343704++;
    }
}
#endif

INCLUDE_ASM("sound/speechsys", func_00228400__15cSpeechInstanceP13tSpeechSample);
#ifdef SKIP_ASM
int cSpeechInstance::func_00228400(tSpeechSample* sample)
{
    for (int i = 0; i < mNumBanks; i++) {
        if (mBanks[i]->IsBank(sample->mBank)) {
            char name[0x100];
            sprintf(name, "%s.dat", mBanks[i]->mName);
            int handle = -1;
            int length = static_cast<int>(D_00343700->STREAM_RequestLength(Unknown004));
            int otherTime = static_cast<int>(D_00343700->STREAM_TimeRemaining(Unknown004));
            int time = static_cast<int>(D_00343700->STREAM_TimeRemaining(mStream));
            int difference = abs(time - otherTime);
            if (D_00343700->STREAM_Requests(mStream) && Unknown348 && Unknown004 != -1) {
                if (D_00343700->STREAM_Playing(mStream)) {
                    if (otherTime > 300) {
                        if (difference >= 40) {
                            if (otherTime - 30 < time) {
                                otherTime += length;
                            }
                            otherTime -= 30;
                            handle = D_00343700->PlayPositional(mStream, name, sample->mOffset, mPosition, -1, mPtr,
                                                                mRadius);
                            if (handle >= 0) {
                                D_00343700->MONITOR_Create(otherTime,
                                                           static_cast<tMonitorCallback>(&cStreamSys::STREAM_ReleaseHoldCallback), 0,
                                                           handle, 0, 0, 0);
                            }
                            return handle;
                        }
                        return D_00343700->PlayPositional(mStream, name, sample->mOffset, mPosition, Unknown34C, mPtr,
                                                          mRadius);
                    } else {
                        otherTime -= 30;
                        otherTime += length;
                        handle = D_00343700->PlayPositional(mStream, name, sample->mOffset, mPosition, -1, mPtr,
                                                            mRadius);
                        if (handle >= 0) {
                            D_00343700->MONITOR_Create(otherTime,
                                                       static_cast<tMonitorCallback>(&cStreamSys::STREAM_ReleaseHoldCallback), 0,
                                                       handle, 0, 0, 0);
                        }
                        return handle;
                    }
                } else {
                    return D_00343700->PlayPositional(mStream, name, sample->mOffset, mPosition, Unknown34C, mPtr,
                                                      mRadius);
                }
            } else if (Unknown348 && Unknown004 != -1) {
                otherTime -= 30;
                if (otherTime < 300) {
                    otherTime += length;
                }
                handle = D_00343700->PlayPositional(mStream, name, sample->mOffset, mPosition, -1, mPtr, mRadius);
                if (handle >= 0) {
                    D_00343700->MONITOR_Create(otherTime,
                                               static_cast<tMonitorCallback>(&cStreamSys::STREAM_ReleaseHoldCallback), 0,
                                               handle, 0, 0, 0);
                }
                return handle;
            }
            return D_00343700->PlayPositional(mStream, name, sample->mOffset, mPosition, Unknown34C, mPtr, mRadius);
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
    D_00343700->STREAM_Purge(mStream);
}
#endif

INCLUDE_ASM("sound/speechsys", IsPlaying__15cSpeechInstance);
#ifdef SKIP_ASM
int cSpeechInstance::IsPlaying()
{
    return D_00343700->STREAM_Playing(mStream);
}
#endif

INCLUDE_RODATA("sound/speechsys", D_003A0420);

INCLUDE_ASM("sound/speechsys", __10cSpeechSysii14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
cSpeechSys::cSpeechSys(int MaxBanks, int numStreams, eSOUNDDEF_MODE audioMode)
    : cMusicSys(MaxBanks, numStreams, audioMode)
{
    D_00343700 = this;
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
    D_00343700 = 0;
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

INCLUDE_ASM("sound/speechsys", func_002288D8__10cSpeechSys);
#ifdef SKIP_ASM
void cSpeechSys::func_002288D8()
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

INCLUDE_ASM("sound/speechsys", func_00228958__10cSpeechSysi);
#ifdef SKIP_ASM
int cSpeechSys::func_00228958(int index)
{
    if (mSpeechInstance[index]) {
        return mSpeechInstance[index]->func_002282E0();
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/speechsys", func_00228998__10cSpeechSys);
#ifdef SKIP_ASM
void cSpeechSys::func_00228998()
{
    for (int i = 0; i < 2; i++) {
        if (mSpeechInstance[i]) {
            mSpeechInstance[i]->func_00228370(i);
        }
    }
}
#endif

INCLUDE_ASM("sound/speechsys", func_00228A00__10cSpeechSysiiPCcPfi);
#ifdef SKIP_ASM
void cSpeechSys::func_00228A00(int index, int stream, const char* section, float* volControl, int a5)
{
    mSpeechInstance[index] = new ("SpeechInstance", 0) cSpeechInstance(index, stream, section, volControl, a5);
}
#endif

INCLUDE_ASM("sound/speechsys", func_00228AC0__10cSpeechSysiPCc);
#ifdef SKIP_ASM
void cSpeechSys::func_00228AC0(int index, const char* section)
{
    if (mSpeechInstance[index]) {
        mSpeechInstance[index]->LoadConfig(index, section);
    }
}
#endif

INCLUDE_ASM("sound/speechsys", func_00228AE8__10cSpeechSysP13tSpeechSample);
#ifdef SKIP_ASM
// Offers the sample to each channel until one takes it; returns what that channel did.
int cSpeechSys::func_00228AE8(tSpeechSample* sample)
{
    for (int i = 0; i < 2; i++) {
        if (mSpeechInstance[i]) {
            int result = mSpeechInstance[i]->func_00228400(sample);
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

INCLUDE_ASM("sound/speechsys", func_00228BD8__10cSpeechSysiP6t4vectPFi_vif);
#ifdef SKIP_ASM
// Plays what the speech library has chosen on a channel, at a position.
// Retail stores mPtr before the radius test and again after it.
void cSpeechSys::func_00228BD8(int index, t4vect* position, void (*callback)(int), int speaker, float radius)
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

INCLUDE_ASM("sound/speechsys", func_00228C80__10cSpeechSysi);
#ifdef SKIP_ASM
// Plays out what is queued for a channel, with D_00343708 set.
void cSpeechSys::func_00228C80(int index)
{
    if (mSpeechInstance[index]) {
        D_00343708 = 1;
        for (int i = 0; i < 4; i++) {
            func_00228BD8(index, 0, 0, 0, 0.0f);
        }
        D_00343708 = 0;
    }
}
#endif

INCLUDE_ASM("sound/speechsys", func_00228D10__10cSpeechSysi);
#ifdef SKIP_ASM
// The same, and stops the channel.
void cSpeechSys::func_00228D10(int index)
{
    if (mSpeechInstance[index]) {
        D_00343708 = 1;
        for (int i = 0; i < 4; i++) {
            func_00228BD8(index, 0, 0, 0, 0.0f);
        }
        D_00343708 = 0;
        mSpeechInstance[index]->Purge();
    }
}
#endif

INCLUDE_ASM("sound/speechsys", func_00228DD0__10cSpeechSysi);
#ifdef SKIP_ASM
int cSpeechSys::func_00228DD0(int index)
{
    if (mSpeechInstance[index]) {
        return mSpeechInstance[index]->IsPlaying();
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/speechsys", func_00228E10__10cSpeechSysi);
#ifdef SKIP_ASM
int cSpeechSys::func_00228E10(int index)
{
    if (mSpeechInstance[index]) {
        return mSpeechInstance[index]->mStream;
    }
    return -1;
}
#endif

INCLUDE_ASM("sound/speechsys", func_00228E38__Fv);
#ifdef SKIP_ASM
// The static initialiser of three t3Vector globals, with the values of crowdsys's func_00221428.
extern t3Vector D_003D2AC8;
extern t3Vector D_003D2AD8;
extern t3Vector D_003D2AE8;

void func_00228E38()
{
    D_003D2AE8.Vector.X = 1.0f;
    D_003D2AE8.Vector.Y = 0.0758f;
    D_003D2AE8.Vector.Z = 0.002f;
    D_003D2AD8.Vector.X = 1.0f;
    D_003D2AD8.Vector.Y = 0.4746f;
    D_003D2AD8.Vector.Z = 0.0f;
    D_003D2AC8.Vector.X = 1.0f;
    D_003D2AC8.Vector.Y = 0.9645f;
    D_003D2AC8.Vector.Z = 0.0f;
}
#endif

INCLUDE_RODATA("sound/speechsys", _vt$10cSpeechSys);

INCLUDE_ASM("sound/speechsys", __tf10cSpeechSys);

INCLUDE_ASM("sound/speechsys", func_00228F08__FPv);
#ifdef SKIP_ASM
// Gives a block back to the game's pool when it lies inside it, otherwise to REAL (a copy of operator delete).
void func_00228F08(void* block)
{
    int offset = reinterpret_cast<int>(block) - D_00345E48.Start;
    int inPool = 0;
    if (offset > 0) {
        inPool = offset < D_00345E48.Size;
    }
    if (inPool) {
        func_0023D420(&D_00345E48, block);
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
    int offset = reinterpret_cast<int>(block) - D_00345E48.Start;
    int inPool = 0;
    if (offset > 0) {
        inPool = offset < D_00345E48.Size;
    }
    if (inPool) {
        func_0023D420(&D_00345E48, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
