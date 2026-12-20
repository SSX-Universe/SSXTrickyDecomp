#include "common.h"
#include "realmem.h"
#include "spch.h"
#include "filesys.h"
#include "stdio.h"
#include "string.h"
#include "sound/speechsys.h"

INCLUDE_ASM("sound/speechsys", LoadSpeechBank__FPCcPv);
#ifdef SKIP_ASM
cSpeechBank* LoadSpeechBank(const char* name, void* data)
{
    char path[0x100];
    int ownsData = data == 0;
    sprintf(path, "%s.hdr", name);
    if (data == 0) {
        if (!func_002C7E38(path)) {
            return 0;
        }
        data = REAL__loadfileadr_(path, 0);
    }
    cSpeechBank* bank = new ("SpeechBank", 0) cSpeechBank;
    bank->mOwnsData = ownsData;
    bank->mData = data;
    bank->mBank = func_002BB4F0(data);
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

INCLUDE_ASM("sound/speechsys", __15cSpeechInstanceiiiii);
#ifdef SKIP_ASM
// 81.8%, see doc/problematic_functions.md
cSpeechInstance::cSpeechInstance(int index, int stream, int section, int volControl, int a5)
{
    mStream = stream;
    Unknown004 = a5;
    mNumSlots = 0;
    mNumBanks = 0;
    Unknown348 = 0;
    Unknown34C = 0;
    Unknown350 = 0;
    Unknown354 = 0;
    Unknown368 = 0;
    Unknown008[0] = 0;
    for (int i = 0; i < 4; i++) {
        mSlots[i].mData = 0;
        mSlots[i].mLoaded = 0;
    }
    D_00343700->STREAM_Create(mStream, reinterpret_cast<float*>(volControl), 0, 0x20000);
    LoadConfig(index, section);
}
#endif

INCLUDE_ASM("sound/speechsys", LoadConfig__15cSpeechInstanceii);

INCLUDE_ASM("sound/speechsys", _$_15cSpeechInstance);
#ifdef SKIP_ASM
// 65.8%, see doc/problematic_functions.md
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
            mSlots[i].mLoaded = 0;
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
    int state = D_00343700->func_00229F60(mStream);
    if (state == 0) {
        return 1;
    }
    if (state == 1) {
        if (D_00343700->STREAM_Playing(mStream)) {
            bool soon = static_cast<int>(D_00343700->func_00229FC8(mStream)) < 500;
            int result = 0;
            if (soon) {
                result = state;
            }
            return result;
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
        func_002BC548(value);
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

INCLUDE_ASM("sound/speechsys", func_00228400);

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
    func_002BAF38(findSpeechBank, random, sampleDataRate);
    int size = func_002BB090(300);
    mBankMem = REAL__MEM_alloc("bank mem", size, 0);
    func_002BB098(300, mBankMem);
}
#endif

INCLUDE_ASM("sound/speechsys", func_002288D8__10cSpeechSys);
#ifdef SKIP_ASM
// 85.8%, see doc/problematic_functions.md
void cSpeechSys::func_002288D8()
{
    for (int i = 0; i < 2; i++) {
        if (mSpeechInstance[i]) {
            delete mSpeechInstance[i];
        }
        mSpeechInstance[i] = 0;
    }
    func_002BB018();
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
// 84.4%, see doc/problematic_functions.md
void cSpeechSys::func_00228998()
{
    for (int i = 0; i < 2; i++) {
        if (mSpeechInstance[i]) {
            mSpeechInstance[i]->func_00228370(i);
        }
    }
}
#endif

INCLUDE_ASM("sound/speechsys", func_00228A00__10cSpeechSysiiiii);
#ifdef SKIP_ASM
void cSpeechSys::func_00228A00(int index, int a2, int a3, int a4, int a5)
{
    mSpeechInstance[index] = new ("SpeechInstance", 0) cSpeechInstance(index, a2, a3, a4, a5);
}
#endif
