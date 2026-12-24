#ifndef SOUND_BANKMANAGER_H
#define SOUND_BANKMANAGER_H

#include "realmemlib.h"
#include "common.h"
#include "snd.h"
#include "snd2.h"
#include "sound/asyncsys.h"

// The values of cBankInstance::mBankStatus (SSX 3's PSP names).
enum eBankStatus {
    EMPTY = 0,
    USED = 1,
    LOADING = 2,
};

// Where a bank's data was allocated (SSX 3's PSP names).
enum eSoundMemLocation {
    keSoundMemLocation_Dynamic = 0,
    keSoundMemLocation_Main = 1,
    keSoundMemLocation_Sound = 2,
};

// One loaded sound bank. Size 0x60. The layout is SSX 3's.
class cBankInstance {
public:
    cBankInstance();
    ~cBankInstance();
    int IsBankLoaded(char* pFilename);
    void DeallocMem();
    void* OnAsyncMainMemAlloc(int size, int memflags);
    void AllocMem(int mainMemSize, int soundMemSize, int memflags);
    void Unload();
    void SharedUnload();
    void UnshareBank();
    void ShareBank(cBankInstance* other);
    void OnBeginAsyncLoad();
    void SyncLoad(char* Filename, int mainMemFlag);
    void OnEndAsyncLoad(int soundHandle, eAsyncSysEndState endState, char* pFilename, void* pBuffer, int dataSize);
    // SSX 3's PSP names; inline.
    int GetStatus() { return mBankStatus; }
    int Handle() { return mBankHandle; }

    /* 0x00 */ int mBankStatus; // eBankStatus
    /* 0x04 */ int mBankHandle;
    /* 0x08 */ eSoundMemLocation mAllocLocation;
    /* 0x0C */ int mSoundMemHandle;
    /* 0x10 */ char* mpMainMemData;
    /* 0x14 */ int mMainMemDataSize;
    /* 0x18 */ cBankInstance* mpNext;
    /* 0x1C */ cBankInstance* mpPrev;
    /* 0x20 */ char mBankFilename[64];
};

// The sound banks. Only the members used by decompiled code are declared.
class cBankManager : public cAsyncSys {
public:
    cBankManager(int MaxBanks, eSOUNDDEF_MODE audioMode);
    ~cBankManager();
    void BANK_ShareBank(int Bank, int otherBank);
    void BANK_UnshareBank(int Bank);
    virtual void ASYNCSYS_OnBeginAsyncLoad(int userHandle);
    virtual void* ASYNCSYS_OnAsyncMainMemAlloc(int userHandle, int size, int memflags);
    virtual void ASYNCSYS_OnEndAsyncLoad(int userHandle, int soundHandle, eAsyncSysEndState endState, char* pFilename,
                                         void* pBuffer, int dataSize);
    void BANK_AllocMem(int Bank, int mainMemSize, int soundMemSize, int memflags);
    void BANK_UnLoad(int Bank);
    void BANK_SyncLoad(int Bank, char* Filename, int mainMemFlag);
    void BANK_DeallocMem(int Bank);
    void BANK_AsyncLoad(int Bank, char* pFilename, int memflags);
    int BANK_Status(int Bank) { return mBank[Bank].mBankStatus; } // SSX 3's PSP name; inline
    int BANK_Used(int Bank) { return mBank[Bank].GetStatus() == USED; } // SSX 3's PSP name; inline
    int BANK_Loading(int Bank) { return mBank[Bank].mBankStatus == LOADING; } // SSX 3's PSP name; inline
    // Whether a sound of the loaded bank is still playing (SSX 3's PSP name; inline). It comes before BANK_Handle, as
    // in SSX 3: retail calls BANK_Handle from it instead of inlining it.
    int BANK_InUse(int Bank)
    {
        SNDSYS_entercritical();
        int inUse = 0;
        if (BANK_Used(Bank)) {
            inUse = SNDbankinuse(BANK_Handle(Bank)) == 1;
        }
        SNDSYS_leavecritical();
        return inUse;
    }
    // The bank's handle, or -1 while it isn't loaded (inline: retail's copy follows sound/bankmanager).
    int BANK_Handle(int Bank)
    {
        if (BANK_Used(Bank)) {
            return mBank[Bank].Handle();
        }
        return -1;
    }

    /* 0xA38 */ int mMaxBanks;
    /* 0xA3C */ cBankInstance* mBank;
};

// The one bank manager (set by its constructor).
extern cBankManager* gpBankManager;

#endif /* SOUND_BANKMANAGER_H */
