#ifndef UTIL_BXPS2MEMCARD_H
#define UTIL_BXPS2MEMCARD_H

#include "main/memcard.h"

// Descriptive names, as SSX 3 has them: what the memory card library last answered.
extern int gMcInfoType; // the kind of card
extern int gMcInfoFree; // its free space
extern int gLastMcSyncResult;
extern int gMcInfoFormat; // whether it is formatted

// Descriptive names: the game's own results of a call to the card, beside the library's sceMcRes* (cPS2MemCard::GetResult).
enum tMemCardResult {
    kMCResult_SystemError = -10, // the library's own errors of the card's hardware all become this one
    kMCResult_ReadIncomplete = -10001, // less was read than asked for
    kMCResult_WrongCardType = -10002, // not a PS2 memory card
};

// Descriptive name: what cPS2MemCard is doing. SetState starts it, Update waits for its end and goes on.
enum tMemCardState {
    kMC_Idle = 0, // nothing to do
    kMC_Error = 1, // a call failed: closes the file
    kMC_CloseAfterError = 2,
    kMC_GetInfo = 3,
    kMC_WaitForInfo = 4,
    kMC_StartGetDir = 5, // lists the saves on the card, 6 to 16
    kMC_WaitForDir = 6,
    kMC_CheckFiles = 7, // looks at each save: is it whole?
    kMC_OpenIconSys = 8,
    kMC_CloseIconSys = 9,
    kMC_ReadIconSys = 10,
    kMC_FindSaveData = 11,
    kMC_FindListIcon = 12,
    kMC_FindCopyIcon = 13,
    kMC_FindDeleteIcon = 14,
    kMC_CloseBadIconSys = 15,
    kMC_NextFile = 16,
    kMC_StartFormat = 17, // formats the card
    kMC_WaitForFormat = 18,
    kMC_StartDelete = 19, // deletes a save, 54 to 59
    kMC_StartCreate = 20, // makes a save's folder and its icon, 36 to 43
    kMC_StartWrite = 21, // writes a save, 22 to 25 and 52
    kMC_OpenForWrite = 22,
    kMC_Write = 23,
    kMC_CloseWrite = 24,
    kMC_WriteDone = 25,
    kMC_StartRead = 27, // reads a save, 28 to 31 and 53
    kMC_OpenForRead = 28,
    kMC_Read = 29,
    kMC_CloseRead = 30,
    kMC_ReadDone = 31,
    kMC_StartFindSlot = 34, // looks for a save
    kMC_WaitForFindSlot = 35,
    kMC_MakeDir = 36,
    kMC_CreateIconSys = 37,
    kMC_WriteIconSys = 38,
    kMC_CloseNewIconSys = 39,
    kMC_LoadListIcon = 40,
    kMC_CreateListIcon = 41,
    kMC_WriteListIcon = 42,
    kMC_CloseListIcon = 43,
    kMC_LoadCopyIcon = 44, // 44 to 51: never reached, as all three icons are the same file
    kMC_CreateCopyIcon = 45,
    kMC_WriteCopyIcon = 46,
    kMC_CloseCopyIcon = 47,
    kMC_LoadDeleteIcon = 48,
    kMC_CreateDeleteIcon = 49,
    kMC_WriteDeleteIcon = 50,
    kMC_CloseDeleteIcon = 51,
    kMC_WriteWaiting = 52, // open, for more data or the end
    kMC_ReadWaiting = 53, // the same for reading
    kMC_DeleteSaveData = 54,
    kMC_DeleteListIcon = 55,
    kMC_DeleteCopyIcon = 56,
    kMC_DeleteDeleteIcon = 57,
    kMC_DeleteIconSys = 58,
    kMC_DeleteDir = 59,
};

// A slot for a card (SSX 3's member names).
struct tMemCardDevice {
    /* 0x00 */ int Type; // the kind of card (descriptive)
    /* 0x04 */ int FreeSpace;
    /* 0x08 */ int Result; // what the library last answered for it
    /* 0x0C */ int Formatted;
    /* 0x10 */ int Changed;
};

// A save on the card (SSX 3's member names).
struct tMemCardFile {
    /* 0x00 */ bool Broken; // the save itself can't be read or has the wrong size
    /* 0x04 */ bool Bad; // the same for its icon or icon.sys (descriptive)
    /* 0x08 */ bool Disabled; // an empty place that there is no room for
    /* 0x0C */ char Name[0x40];
    /* 0x4C */ char Title[0x24];
};

// An entry of a card's directory, as sceMcGetDir fills it in.
struct tMemCardDirEntry {
    /* 0x00 */ char Created[8];
    /* 0x08 */ char Modified[8];
    /* 0x10 */ int Size;
    /* 0x14 */ unsigned short Attributes;
    /* 0x16 */ unsigned short Reserved1;
    /* 0x18 */ unsigned int Reserved2;
    /* 0x1C */ unsigned int AppNumber; // of a PDA's program
    /* 0x20 */ char Name[0x20];
};

// The PS2 memory card.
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

    // Descriptive names, as SSX 3 has them.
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

    /* 0x04 */ int State; // tMemCardState
    /* 0x08 */ int Unknown08; // nothing uses it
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
    /* 0x48 */ int Unknown48; // nothing uses it
    /* 0x4C */ int NumDirEntries;
    /* 0x50 */ char TitleString[0x21];
    /* 0x71 */ char IconPath[0x40];
    /* 0xB1 */ char FileName[0x40];
    /* 0xF1 */ char FilePath[0x40];
    /* 0x131 */ char DirName[0x40];
    /* 0x174 */ tMemCardDevice Devices[2];
    /* 0x19C */ tMemCardFile Files[4];
    /* 0x35C */ char Unknown35C[0x24]; // keeps the entries below on multiples of 64
    /* 0x380 */ tMemCardDirEntry SaveEntry; // the file that was last looked for (descriptive)
    /* 0x3C0 */ tMemCardDirEntry DirEntries[4];
    /* 0x4C0 */ char mSourceIconPath[0x20];
    /* 0x4E0 */ char Unknown4E0[0x20]; // keeps the size a multiple of 64
};

// Turn a text into Shift-JIS and back (util/bxmemcard). Nothing uses the first argument.
void AsciiToShiftJIS(void*, unsigned short* dest, const char* src);
void ShiftJISToAscii(void*, char* dest, const short* src);

#endif /* UTIL_BXPS2MEMCARD_H */
