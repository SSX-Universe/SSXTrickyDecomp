#ifndef SOUND_ASYNCSYS_H
#define SOUND_ASYNCSYS_H

#include "common.h"
#include "realmem.h"
#include "sound/bankmonitor.h"

// How an asynchronous load ended (the PSP build's DWARF names, via the SSX 3 decomp).
enum eAsyncSysEndState {
    keAsyncSysEndState_Complete = 0,
    keAsyncSysEndState_Cancelled = 1,
    keAsyncSysEndState_Error = 2,
};

// A circular FIFO of ints (SSX 3's cCircBuffer). Size 0x10.
class cCircBuffer {
public:
    // Retail has this string once for every file that includes the header. In the build made of retail's asm those
    // copies are in the data already, so the body is left out there.
#ifdef SKIP_ASM
    cCircBuffer(int Size)
    {
        ArraySize = Size;
        Head = 0;
        Tail = 0;
        Array = new ("CircFIFOBuff", 0) int[ArraySize];
    }
#else
    cCircBuffer(int Size);
#endif
    ~cCircBuffer() { delete[] Array; }
    bool Empty() const { return Head == Tail; }
    bool Full() const { return (Head + 1) % ArraySize == Tail; }
    int Used() const { return (Head - Tail + ArraySize) % ArraySize; }
    void Push(int value)
    {
        if (!Full()) {
            Array[Head] = value;
            if (++Head >= ArraySize) {
                Head = 0;
            }
        }
    }
    int Peek() const
    {
        if (Empty()) {
            return -1;
        }
        return Array[Tail];
    }
    int Peek(int index) const
    {
        if (Empty()) {
            return -1;
        }
        if (index >= Used()) {
            return -1;
        }
        return Array[(Tail + index) % ArraySize];
    }
    int Pop()
    {
        if (Empty()) {
            return -1;
        }
        int value = Array[Tail];
        if (++Tail >= ArraySize) {
            Tail = 0;
        }
        return value;
    }

    void Clear() { Tail = Head; }

    /* 0x0 */ int ArraySize;
    /* 0x4 */ int* Array;
    /* 0x8 */ int Head;
    /* 0xC */ int Tail;
};

// Asynchronous sound file loading. Only the members used by decompiled code are declared.
class cAsyncSys : public cBankMonitor {
public:
    cAsyncSys(eSOUNDDEF_MODE audioMode);
    ~cAsyncSys();
    // Callbacks for the user of the loader (cBankManager); vtable slots 9 to 11.
    virtual void ASYNCSYS_OnBeginAsyncLoad(int userHandle) = 0;
    virtual void* ASYNCSYS_OnAsyncMainMemAlloc(int userHandle, int size, int memflags) = 0;
    virtual void ASYNCSYS_OnEndAsyncLoad(int userHandle, int soundHandle, eAsyncSysEndState endState, char* pFilename,
                                         void* pBuffer, int dataSize) = 0;
    void ASYNCSYS_QueueLoad(int userHandle, char* pFilename, int allocLocation, int memflags);
    void ASYNCSYS_Cancel(int bankID);
    void DoCancel(bool bAll);
    void ASYNCSYS_StartLoad();
    void ASYNCSYS_DeInit();
    void ASYNCSYS_Update();
    int ASYNCSYS_Busy() { return mBusy; }
    // The user handle of the load in progress, or -1.
    int ASYNCSYS_GetCurrOperationUserHandle()
    {
        if (mBusy) {
            return mUserHandle.Peek();
        }
        return -1;
    }
    void ASYNCSYS_CancelCurrent() { DoCancel(false); }
    void ASYNCSYS_CancelAll() { DoCancel(true); }
    void ASYNCSYS_Init(unsigned int bufferSize, int memType); // allocates the load buffer

    /* 0x8E4 */ int mHandle; // the load's file handle (SSX 3's name)
    /* 0x8E8 */ int mBusy; // SSX 3's name
    /* 0x8EC */ int mFileIndex; // SSX 3's name
    /* 0x8F0 */ char mFilename[4][64]; // SSX 3's name
    /* 0x9F0 */ cCircBuffer mUserHandle;
    /* 0xA00 */ cCircBuffer mFilenameIndex;
    /* 0xA10 */ cCircBuffer mMemType;
    /* 0xA20 */ cCircBuffer mMainMemFlags;
    /* 0xA30 */ char* mpBuffer;
    /* 0xA34 */ unsigned int mBufferSize;
};

// The one loader, set by the constructor.
extern cAsyncSys* gpAsyncSys;

#endif /* SOUND_ASYNCSYS_H */
