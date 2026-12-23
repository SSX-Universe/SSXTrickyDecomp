#ifndef UTIL_BXPS2MEMCARD_H
#define UTIL_BXPS2MEMCARD_H

#include "main/memcard.h"

// cPS2MemCard's libmc results (the SSX 3 decomp's descriptive names; no source names).
// Descriptive name: SSX 3 (descriptive): gMcInfoType at 0x004A3938.
extern int gMcInfoType; // gMcInfoType: the card type from the last sceMcGetInfo
// Descriptive name: SSX 3 (descriptive): gMcInfoFree at 0x004A393C.
extern int gMcInfoFree; // gMcInfoFree: its free space
// Descriptive name: SSX 3 (descriptive): gLastMcSyncResult at 0x004A3940.
extern int gLastMcSyncResult; // gLastMcSyncResult: the result of the last libmc call
// Descriptive name: SSX 3 (descriptive): gMcInfoFormat at 0x004A3944.
extern int gMcInfoFormat; // gMcInfoFormat: its format flag

// A device's slot in cPS2MemCard. Size 0x14; no source name (the SSX 3 decomp's field names).
struct tMemCardDevice {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ int FreeSpace;
    /* 0x08 */ int Result; // the last libmc result for the device
    /* 0x0C */ int Formatted;
    /* 0x10 */ int Changed;
};

// A save file's entry in cPS2MemCard. Size 0x70 (0x78 in SSX 3, which keeps a date); no source name.
struct tMemCardFile {
    /* 0x00 */ bool Broken;
    /* 0x04 */ bool Unknown04; // also counts as broken
    /* 0x08 */ bool Disabled;
    /* 0x0C */ char Name[0x40];
    /* 0x4C */ char Title[0x24];
};

// A libmc directory entry, filled by sceMcGetDir. Size 0x40.
struct tMemCardDirEntry {
    /* 0x00 */ char Unknown00[0x20];
    /* 0x20 */ char Name[0x20];
};

// The PS2 memory card device. Only the members used by decompiled code are declared.
class cPS2MemCard : public cMemCard {
public:
    cPS2MemCard();
    virtual ~cPS2MemCard();
    virtual void Init();
    virtual void Update();
    virtual int GetDevice();
    virtual void CheckDevice(int device);
    virtual void GetDir(const char* dir);
    virtual void GetDir(const unsigned short* dir);
    virtual void Format();
    virtual bool DidFormatFail();
    virtual void DeleteFileSlot(int slot);
    virtual bool IsBusy();
    virtual void CleanUp();
    virtual int GetNumFiles();
    virtual void GetTitleString(int slot, unsigned short* title);
    virtual int GetDataSize();
    virtual void SetDataSize(int size);
    virtual int GetFreeSpace();
    virtual int GetTotalSpace();
    virtual int SpaceRequired(int size);
    virtual int SpaceRequired();
    virtual int GetBlockSize();
    virtual int GetFreeDirEntries();
    virtual void StartFileSlotRead(int slot, char* data, int size);
    virtual void ReadData(char* data, int size);
    virtual int IsReadWaiting();
    virtual void SetReadClose();
    virtual void SetReadFailed();
    virtual void CreateFileSlot(const char* name);
    virtual void CreateFileSlot(const unsigned short* name);
    virtual void StartFileSlotWrite(const char* name, char* data, int size);
    virtual void StartFileSlotWrite(const unsigned short* name, char* data, int size);
    virtual void StartFileSlotWrite(int slot, char* data, int size);
    virtual void SetFileSlotInfo(const char* name, int unknown);
    virtual void WriteData(char* data, int size);
    virtual int IsWriteWaiting();
    virtual void SetWriteClose();
    virtual void SetWriteFailed();
    virtual void SetTitleString(const unsigned short* title);
    virtual void SetTitleString(int);
    virtual void ClearCardChanged();
    virtual bool IsInvalid(int device);
    virtual bool IsInvalid();
    virtual bool IsDamaged(int device);
    virtual bool IsDamaged();
    virtual bool IsAvailable(int device);
    virtual bool IsAvailable();
    virtual bool IsFormatted();
    virtual bool IsFormatted(int device);
    virtual bool IsEncodingCorrect(int device);
    virtual bool IsEncodingCorrect();
    virtual bool IsRemovable(int device);
    virtual bool IsRemovable();
    virtual bool CardChanged();
    virtual void GetStatus(unsigned short* text);
    virtual bool IsFileSlotBroken(int slot);
    virtual bool IsFileSlotDisabled(int slot);
    virtual bool HasFileName(int slot);
    virtual int GetMaxFiles();
    virtual int GetMaxDevices();
    virtual void GetDeviceName(int device, unsigned short* name, int size);
    virtual bool DidErrorOccur();
    virtual void RequestDeleteSlot(int slot);

    // Descriptive names (the SSX 3 decomp's) for what the card state machine starts.
    void StartGetSaveDir();
    void DisableFullSlots();
    void StartDeleteLookup();
    void StartFormat();
    int StartGetInfo();
    void StartDeleteIcon();
    void ClearDeviceInfo();
    void ClearFiles();
    void ClearDirEntry();
    void SetBadFile(int slot);
    void SetBrokenFile(int slot);
    void StartFileSlotRead(const char* name, char* data, int size);
    void SetState(int state);
    int GetResult(int device);
    int GetFreeSpace(int device);
    bool IsSystemError(int result);
    int GetState();
    int GetLastError();
    bool CardChanged(int device);
    void GetStatus(int device, unsigned short* text);
    void GetFileSlotName(int slot, char* name);

    /* 0x04 */ int State;
    /* 0x08 */ int Unknown08;
    /* 0x0C */ int TitleLineFeed;
    /* 0x10 */ int Device; // the current device
    /* 0x14 */ int MaxFiles;
    /* 0x18 */ int FileHandle; // an open libmc file, -1 for none
    /* 0x1C */ int DeleteSlot;
    /* 0x20 */ int TransferSize;
    /* 0x24 */ int SaveDataSize;
    /* 0x28 */ int FileSlot;
    /* 0x2C */ char* TransferData;
    /* 0x30 */ void* LoadBuffer;
    /* 0x34 */ int LoadSize;
    /* 0x38 */ int LoadHandle;
    /* 0x3C */ bool InfoPending; // a card info request is running
    /* 0x40 */ int ReadFailed;
    /* 0x44 */ int WriteFailed;
    /* 0x48 */ int Unknown48;
    /* 0x4C */ int NumDirEntries;
    /* 0x50 */ char TitleString[0x21];
    /* 0x71 */ char IconPath[0x40];
    /* 0xB1 */ char FileName[0x40];
    /* 0xF1 */ char FilePath[0x40];
    /* 0x131 */ char DirName[0x40];
    /* 0x171 */ char Unknown171[0x3];
    /* 0x174 */ tMemCardDevice Devices[2];
    /* 0x19C */ tMemCardFile Files[4];
    /* 0x35C */ char Unknown35C[0x24];
    /* 0x380 */ char Unknown380[0x10]; // a libmc directory entry, filled by sceMcGetDir
    /* 0x390 */ int FileSize;
    /* 0x394 */ char Unknown394[0x2C];
    /* 0x3C0 */ tMemCardDirEntry DirEntries[4];
    /* 0x4C0 */ char mSourceIconPath[0x20];
    /* 0x4E0 */ char Unknown4E0[0x20];
};

// String conversions (SSX 3's util/bxmemcard; the first argument is unused).
void AsciiToShiftJIS(void*, unsigned short* dest, const char* src);
void ShiftJISToAscii(void*, char* dest, const short* src);

#endif /* UTIL_BXPS2MEMCARD_H */
