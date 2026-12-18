#ifndef MAIN_MEMCARD_H
#define MAIN_MEMCARD_H

#include "common.h"

// The memory card device interface (RTTI name cMemCard). Its virtuals are declared in retail vtable order;
// doc/evidence/vtables_ntsc.tsv numbers them from the destructor (slot 0). Names follow the SSX 3 decomp's
// cMemCard where the Tricky function does the same job. Tricky's vtable has no GetFileDate, GetFileTime,
// GetLastSavedFile, the IsDeviceChanged group, IsUsable, SetBrokenFile, IsWrongDevice or FileExistsError.
class cMemCard {
public:
    virtual ~cMemCard();
    virtual void Init() = 0;
    virtual void Update() = 0;
    virtual int GetDevice() = 0;
    virtual void CheckDevice(int device) = 0;
    virtual void GetDir(const char* dir) = 0;
    virtual void GetDir(const unsigned short* dir) = 0;
    virtual void Format() = 0;
    virtual bool DidFormatFail() = 0;
    virtual void DeleteFileSlot(int slot) = 0;
    virtual bool IsBusy() = 0;
    virtual void CleanUp() = 0;
    virtual int GetNumFiles() = 0;
    virtual void GetTitleString(int slot, unsigned short* title) = 0;
    virtual int GetDataSize() = 0;
    virtual void SetDataSize(int size) = 0;
    virtual int GetFreeSpace() = 0;
    virtual int GetTotalSpace() = 0;
    virtual int SpaceRequired(int size) = 0;
    virtual int SpaceRequired() = 0;
    virtual int GetBlockSize() = 0;
    virtual int GetFreeDirEntries() = 0;
    virtual void StartFileSlotRead(int slot, char* data, int size) = 0;
    virtual void ReadData(char* data, int size) = 0;
    virtual int IsReadWaiting() = 0;
    virtual void SetReadClose() = 0;
    virtual void SetReadFailed() = 0;
    virtual void CreateFileSlot(const char* name) = 0;
    virtual void CreateFileSlot(const unsigned short* name) = 0;
    virtual void StartFileSlotWrite(const char* name, char* data, int size) = 0;
    virtual void StartFileSlotWrite(const unsigned short* name, char* data, int size) = 0;
    virtual void StartFileSlotWrite(int slot, char* data, int size) = 0;
    virtual void SetFileSlotInfo(const char* name, int unknown) = 0;
    virtual void WriteData(char* data, int size) = 0;
    virtual int IsWriteWaiting() = 0;
    virtual void SetWriteClose() = 0;
    virtual void SetWriteFailed() = 0;
    virtual void SetTitleString(const unsigned short* title) = 0;
    virtual void SetTitleString(int) = 0;
    virtual void ClearCardChanged() = 0;
    virtual bool IsInvalid(int device) = 0;
    virtual bool IsInvalid() = 0;
    virtual bool IsDamaged(int device) = 0;
    virtual bool IsDamaged() = 0;
    virtual bool IsAvailable(int device) = 0;
    virtual bool IsAvailable() = 0;
    virtual bool IsFormatted() = 0;
    virtual bool IsFormatted(int device) = 0;
    virtual bool IsEncodingCorrect(int device) = 0;
    virtual bool IsEncodingCorrect() = 0;
    virtual bool IsRemovable(int device) = 0;
    virtual bool IsRemovable() = 0;
    virtual bool CardChanged() = 0;
    virtual void GetStatus(unsigned short* text) = 0;
    virtual bool IsFileSlotBroken(int slot) = 0;
    virtual bool IsFileSlotDisabled(int slot) = 0;
    virtual bool HasFileName(int slot) = 0;
    virtual int GetMaxFiles() = 0;
    virtual int GetMaxDevices() = 0;
    virtual void GetDeviceName(int device, unsigned short* name, int size) = 0;
    virtual bool DidErrorOccur() = 0;
    virtual void RequestDeleteSlot(int slot) = 0;
};

// The memory card overlay. The vtable pointer sits at the end (0x428). Only the members used by decompiled code
// are declared; Tricky's callbacks are virtuals here (SSX 3 has function pointers), still unnamed. Member names
// are the SSX 3 decomp's where the Tricky function does the same job.
class cMCOverlayManager {
public:
    virtual ~cMCOverlayManager();
    virtual void func_001D0EC8();

    bool isManagerDone();
    bool isManagerLoaded();
    bool isManagerSaved();
    static bool isSaveInProgress();
    void readFile(int file, char* data, int size);
    void readClose();
    void readSetSize(int size);
    void writeClose();
    void writeSetSize(int size);
    void WriteFile(const char* name, char* data, int size);
    void WriteFile(const unsigned short* name, char* data, int size);
    void WriteFile(int slot, char* data, int size);
    void cleanUp();
    void WriteData(char* data, int size);
    void ReadData(char* data, int size);
    int GetMaxFiles();
    void OnHighlightPrevDevice();
    void OnHighlightNextDevice();
    void OnHighlightPrevFile();
    void OnHighlightNextFile();

    static bool mSaveInProgress;

    /* 0x000 */ int Unknown00[8];
    /* 0x020 */ bool mSaved;
    /* 0x024 */ int mSavedSize;
    /* 0x028 */ int mLoadedSize;
    /* 0x02C */ int mMaxFiles;
    /* 0x030 */ int mSize;
    /* 0x034 */ int Unknown34;
    /* 0x038 */ int mFileCursor;
    /* 0x03C */ int mWrapItems;
    /* 0x040 */ int Unknown40[5];
    /* 0x054 */ int mState;
    /* 0x058 */ char Unknown58[0x1C0];
    /* 0x218 */ int Unknown218;
    /* 0x21C */ int Unknown21C;
    /* 0x220 */ int Unknown220;
    /* 0x224 */ cMemCard* mpMemCard;
    /* 0x228 */ char Unknown228[0x200];
};

#endif /* MAIN_MEMCARD_H */
