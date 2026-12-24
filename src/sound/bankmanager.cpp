#include "common.h"
#ifdef SKIP_ASM
#include "gamevecdelete.h"
#endif
#include "filesys_internal.h"
#include "memclass.h"
#include "realmem.h"
#include "snd2.h"
#include "string.h"
#include "sound/bankmanager.h"

INCLUDE_ASM("sound/bankmanager", __13cBankInstance);
#ifdef SKIP_ASM
cBankInstance::cBankInstance()
{
    mBankStatus = EMPTY;
    mBankHandle = -1;
    mAllocLocation = keSoundMemLocation_Dynamic;
    mSoundMemHandle = -1;
    mpMainMemData = 0;
    mMainMemDataSize = 0;
    mpNext = 0;
    mpPrev = 0;
    mBankFilename[0] = 0;
}
#endif

INCLUDE_ASM("sound/bankmanager", _$_13cBankInstance);
#ifdef SKIP_ASM
cBankInstance::~cBankInstance()
{
    Unload();
    UnshareBank();
    DeallocMem();
}
#endif

INCLUDE_ASM("sound/bankmanager", SharedUnload__13cBankInstance);
#ifdef SKIP_ASM
// Unloads every other instance in this bank's share ring.
void cBankInstance::SharedUnload()
{
    if (mpNext != 0) {
        for (cBankInstance* instance = mpNext; instance != this; instance = instance->mpNext) {
            instance->Unload();
        }
    }
}
#endif

INCLUDE_ASM("sound/bankmanager", SyncLoad__13cBankInstancePci);
#ifdef SKIP_ASM
// Loads the bank file into the bank's memory and adds it to the sound library.
void cBankInstance::SyncLoad(char* pFilename, int memflags)
{
    Unload();
    SharedUnload();
    char* bankData = 0;
    switch (mAllocLocation) {
    case keSoundMemLocation_Dynamic:
        bankData = static_cast<char*>(FILE_loadz(pFilename, memflags));
        if (!bankData) {
            return;
        }
        break;
    case keSoundMemLocation_Sound:
        bankData = static_cast<char*>(FILE_loadz(pFilename, MEMF_FROMTOP));
        if (!bankData) {
            return;
        }
        break;
    case keSoundMemLocation_Main:
        if (!FILE_loadatz(pFilename, mpMainMemData, mMainMemDataSize)) {
            return;
        }
        bankData = mpMainMemData;
        break;
    }
    if (mAllocLocation == keSoundMemLocation_Sound) {
        gpBankManager->pManager->SetSoundMemLoadLimits(mSoundMemHandle);
    }
    switch (SNDbankadd(&mBankHandle, bankData)) {
    case SNDBANKADD_KEEPHEADER: {
        int size = SNDbankheadersize(mBankHandle);
        if (mAllocLocation == keSoundMemLocation_Sound) {
            SNDbankheadercopy(mpMainMemData, mBankHandle);
        } else {
            mpMainMemData = bankData;
            _MEM_resize(bankData, size);
            mMainMemDataSize = size;
        }
        mBankStatus = USED;
        break;
    }
    case SNDBANKADD_KEEPALL:
        if (mAllocLocation == keSoundMemLocation_Dynamic) {
            mpMainMemData = bankData;
            mMainMemDataSize = MEM_size(bankData);
        }
        mBankStatus = USED;
        break;
    default:
        if (mAllocLocation != keSoundMemLocation_Main) {
            REAL__MEM_free(bankData);
        }
        mBankStatus = EMPTY;
        break;
    }
    gpBankManager->pManager->RestoreSoundMemLoadLimits();
    libc__strcpy_newlib_(mBankFilename, pFilename);
}
#endif

INCLUDE_ASM("sound/bankmanager", Unload__13cBankInstance);
#ifdef SKIP_ASM
// Removes a loaded bank and frees its main memory if the bank owns it there.
void cBankInstance::Unload()
{
    if (mBankStatus == USED) {
        mBankStatus = EMPTY;
        SNDbankremove(mBankHandle);
        mBankHandle = -1;
        if (mAllocLocation == keSoundMemLocation_Dynamic) {
            REAL__MEM_free(mpMainMemData);
            mpMainMemData = 0;
            mMainMemDataSize = 0;
        }
    }
}
#endif

INCLUDE_RODATA("sound/bankmanager", D_0039E6B8);

INCLUDE_ASM("sound/bankmanager", AllocMem__13cBankInstanceiii);
#ifdef SKIP_ASM
// Allocates the bank's sound memory and main memory. If the sound manager returns -3, which the
// PS2's never does, the sound part is added to the main memory block instead.
void cBankInstance::AllocMem(int mainMemSize, int soundMemSize, int memflags)
{
    if (mainMemSize == 0 && soundMemSize == 0) {
        return;
    }
    mAllocLocation = keSoundMemLocation_Main;
    if (soundMemSize != 0) {
        int handle = gpBankManager->pManager->AllocSoundMem(soundMemSize);
        if (handle >= 0) {
            mSoundMemHandle = handle;
            mAllocLocation = keSoundMemLocation_Sound;
        } else if (handle == -3) {
            mainMemSize += soundMemSize;
        }
    }
    mMainMemDataSize = mainMemSize;
    mpMainMemData = static_cast<char*>(REAL__MEM_alloc("StaticSoundMem", mainMemSize, memflags));
}
#endif

INCLUDE_ASM("sound/bankmanager", DeallocMem__13cBankInstance);
#ifdef SKIP_ASM
// Unloads the bank, then frees its sound memory (if it has any) and its main memory.
void cBankInstance::DeallocMem()
{
    Unload();
    if (mAllocLocation != keSoundMemLocation_Dynamic) {
        if (mAllocLocation == keSoundMemLocation_Sound) {
            gpBankManager->pManager->DeallocSoundMem(mSoundMemHandle);
            mSoundMemHandle = -1;
        }
        REAL__MEM_free(mpMainMemData);
        mpMainMemData = 0;
        mMainMemDataSize = 0;
        mAllocLocation = keSoundMemLocation_Dynamic;
    }
}
#endif

INCLUDE_ASM("sound/bankmanager", ShareBank__13cBankInstanceP13cBankInstance);
#ifdef SKIP_ASM
// Joins other's share ring and takes over its memory.
void cBankInstance::ShareBank(cBankInstance* other)
{
    if (other->mpNext != 0) {
        mpNext = other;
        mpPrev = other->mpPrev;
        other->mpPrev = this;
        mpPrev->mpNext = this;
    } else {
        other->mpNext = this;
        other->mpPrev = this;
        mpNext = other;
        mpPrev = other;
    }
    if (other->mAllocLocation != keSoundMemLocation_Dynamic) {
        mMainMemDataSize = other->mMainMemDataSize;
        mAllocLocation = other->mAllocLocation;
        mpMainMemData = other->mpMainMemData;
        mSoundMemHandle = other->mSoundMemHandle;
    }
}
#endif

INCLUDE_ASM("sound/bankmanager", UnshareBank__13cBankInstance);
#ifdef SKIP_ASM
// Takes the bank out of the ring of banks that share its sound memory and clears its memory fields.
void cBankInstance::UnshareBank()
{
    if (mpNext == 0) {
        return;
    }
    mpMainMemData = 0;
    mMainMemDataSize = 0;
    mSoundMemHandle = -1;
    mAllocLocation = keSoundMemLocation_Dynamic;
    if (mpNext == mpPrev) {
        mpNext->mpNext = 0;
        mpNext->mpPrev = 0;
    } else {
        mpNext->mpPrev = mpPrev;
        mpPrev->mpNext = mpNext;
    }
    mpPrev = 0;
    mpNext = 0;
}
#endif

INCLUDE_ASM("sound/bankmanager", IsBankLoaded__13cBankInstancePc);
#ifdef SKIP_ASM
int cBankInstance::IsBankLoaded(char* pFilename)
{
    int status = mBankStatus;
    if (status != USED) {
        return 0;
    }
    if (libc__strcmp(pFilename, mBankFilename) != 0) {
        status = 0;
    }
    return status;
}
#endif

INCLUDE_ASM("sound/bankmanager", OnBeginAsyncLoad__13cBankInstance);
#ifdef SKIP_ASM
void cBankInstance::OnBeginAsyncLoad()
{
    Unload();
    SharedUnload();
    mBankStatus = LOADING;
    if (mAllocLocation == keSoundMemLocation_Sound) {
        gpBankManager->pManager->SetSoundMemLoadLimits(mSoundMemHandle);
    }
}
#endif

INCLUDE_ASM("sound/bankmanager", OnAsyncMainMemAlloc__13cBankInstanceii);
#ifdef SKIP_ASM
// Gives an asynchronous load its main memory: allocates it unless the bank already has some.
void* cBankInstance::OnAsyncMainMemAlloc(int size, int memflags)
{
    if (mAllocLocation == keSoundMemLocation_Dynamic) {
        mpMainMemData = static_cast<char*>(REAL__MEM_alloc("DynamicSoundMem", size, memflags));
        mMainMemDataSize = size;
    }
    return mpMainMemData;
}
#endif

INCLUDE_ASM("sound/bankmanager", OnEndAsyncLoad__13cBankInstancei17eAsyncSysEndStatePcPvi);
#ifdef SKIP_ASM
// The file name is copied even when the load failed.
void cBankInstance::OnEndAsyncLoad(int soundHandle, eAsyncSysEndState endState, char* pFilename, void* pBuffer,
                                   int dataSize)
{
    gpBankManager->pManager->RestoreSoundMemLoadLimits();
    mBankHandle = soundHandle;
    if (endState == keAsyncSysEndState_Complete) {
        mBankStatus = USED;
    } else {
        mBankStatus = EMPTY;
    }
    libc__strcpy_newlib_(mBankFilename, pFilename);
}
#endif

INCLUDE_ASM("sound/bankmanager", __12cBankManageri14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
cBankManager::cBankManager(int MaxBanks, eSOUNDDEF_MODE audioMode)
    : cAsyncSys(audioMode)
{
    mMaxBanks = MaxBanks;
    mBank = new ("BankInstances", 0) cBankInstance[MaxBanks];
    gpBankManager = this;
}
#endif

INCLUDE_ASM("sound/bankmanager", _$_12cBankManager);
#ifdef SKIP_ASM
cBankManager::~cBankManager()
{
    gpBankManager = 0;
    delete[] mBank;
}
#endif

INCLUDE_ASM("sound/bankmanager", BANK_SyncLoad__12cBankManageriPci);
#ifdef SKIP_ASM
// Loads the bank now, unless it's already loaded, cancelling any pending async load for it first.
void cBankManager::BANK_SyncLoad(int Bank, char* Filename, int mainMemFlag)
{
    if (!mBank[Bank].IsBankLoaded(Filename)) {
        ASYNCSYS_Cancel(Bank);
        mBank[Bank].SyncLoad(Filename, mainMemFlag);
    }
}
#endif

INCLUDE_ASM("sound/bankmanager", BANK_UnLoad__12cBankManageri);
#ifdef SKIP_ASM
void cBankManager::BANK_UnLoad(int Bank)
{
    mBank[Bank].Unload();
}
#endif

INCLUDE_ASM("sound/bankmanager", BANK_AsyncLoad__12cBankManageriPci);
#ifdef SKIP_ASM
// Queues a background load of the bank, unless it's already loaded, cancelling any pending one first.
void cBankManager::BANK_AsyncLoad(int Bank, char* pFilename, int memflags)
{
    if (!mBank[Bank].IsBankLoaded(pFilename)) {
        ASYNCSYS_Cancel(Bank);
        ASYNCSYS_QueueLoad(Bank, pFilename, mBank[Bank].mAllocLocation, memflags);
    }
}
#endif

INCLUDE_ASM("sound/bankmanager", BANK_AllocMem__12cBankManageriiii);
#ifdef SKIP_ASM
void cBankManager::BANK_AllocMem(int Bank, int mainMemSize, int soundMemSize, int memflags)
{
    mBank[Bank].AllocMem(mainMemSize, soundMemSize, memflags);
}
#endif

INCLUDE_ASM("sound/bankmanager", BANK_DeallocMem__12cBankManageri);
#ifdef SKIP_ASM
void cBankManager::BANK_DeallocMem(int Bank)
{
    mBank[Bank].DeallocMem();
}
#endif

INCLUDE_ASM("sound/bankmanager", BANK_ShareBank__12cBankManagerii);
#ifdef SKIP_ASM
void cBankManager::BANK_ShareBank(int Bank, int otherBank)
{
    mBank[Bank].ShareBank(&mBank[otherBank]);
}
#endif

INCLUDE_ASM("sound/bankmanager", BANK_UnshareBank__12cBankManageri);
#ifdef SKIP_ASM
void cBankManager::BANK_UnshareBank(int Bank)
{
    mBank[Bank].UnshareBank();
}
#endif

INCLUDE_ASM("sound/bankmanager", ASYNCSYS_OnBeginAsyncLoad__12cBankManageri);
#ifdef SKIP_ASM
void cBankManager::ASYNCSYS_OnBeginAsyncLoad(int userHandle)
{
    mBank[userHandle].OnBeginAsyncLoad();
}
#endif

INCLUDE_ASM("sound/bankmanager", ASYNCSYS_OnAsyncMainMemAlloc__12cBankManageriii);
#ifdef SKIP_ASM
// The async system asks for memory for a bank; userHandle is the bank index.
void* cBankManager::ASYNCSYS_OnAsyncMainMemAlloc(int userHandle, int size, int memflags)
{
    return mBank[userHandle].OnAsyncMainMemAlloc(size, memflags);
}
#endif

INCLUDE_ASM("sound/bankmanager", ASYNCSYS_OnEndAsyncLoad__12cBankManagerii17eAsyncSysEndStatePcPvi);
#ifdef SKIP_ASM
void cBankManager::ASYNCSYS_OnEndAsyncLoad(int userHandle, int soundHandle, eAsyncSysEndState endState, char* pFilename,
                                           void* pBuffer, int dataSize)
{
    mBank[userHandle].OnEndAsyncLoad(soundHandle, endState, pFilename, pBuffer, dataSize);
}
#endif

INCLUDE_ASM("sound/bankmanager", BANK_Handle__12cBankManageri);

INCLUDE_ASM("sound/bankmanager", BANK_InUse__12cBankManageri);

INCLUDE_ASM("sound/bankmanager", BANK_Loading__12cBankManageri);

INCLUDE_ASM("sound/bankmanager", BANK_Used__12cBankManageri);

INCLUDE_ASM("sound/bankmanager", BANK_Status__12cBankManageri);

INCLUDE_RODATA("sound/bankmanager", _vt$12cBankManager);

INCLUDE_ASM("sound/bankmanager", __tf12cBankManager);

INCLUDE_ASM("sound/bankmanager", func_0020A808);

INCLUDE_ASM("sound/bankmanager", func_0020A848);
