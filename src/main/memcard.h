#ifndef MAIN_MEMCARD_H
#define MAIN_MEMCARD_H

#include "common.h"

// The memory card device interface (RTTI name cMemCard). Its virtuals are declared in retail vtable order;
// doc/evidence/vtables_ntsc.tsv numbers them from the destructor (slot 0). Names follow the SSX 3 decomp's
// cMemCard where the Tricky function does the same job. Tricky's vtable has no GetFileDate, GetFileTime,
// GetLastSavedFile, the IsDeviceChanged group, IsUsable, SetBrokenFile, IsWrongDevice or FileExistsError.
// Copies the game's product code ("BASLUS-20326") into the buffer.
void getProductCode(char* dest, int size);
int func_0017CC48(const unsigned short* text); // the length of a 16-bit string
void func_001D2FA0(char* dest, int size); // copies "REP" (the replay file name part)
void func_001D2FC8(char* dest, int size); // copies "SET" (the settings file name part)

class cMemCard {
public:
    static cMemCard* CreateInstance();
    static void DeleteInstance(cMemCard* pMemCard);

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
// are declared. Tricky's callbacks are virtuals here (SSX 3 has function pointers): slots 2 to 53 are the default
// callbacks and the screen's own events, in retail vtable order, named after their default implementation
// (func_XXXXXXXX); slots 54 and 55 are SSX 3's SetState and SetAction. Member names are the SSX 3 decomp's where the
// Tricky function does the same job; Tricky's layout is older and smaller (it has no device table).
class cUnknownTextTable;

// A memory card device's status (the SSX 3 decomp's sdevice, in Tricky's older layout). Size 0x58.
struct sdevice {
    /* 0x00 */ bool bValid;
    /* 0x04 */ bool bFormatted;
    /* 0x08 */ bool bCorrectEncoding;
    /* 0x0C */ bool bPluggedIn;
    /* 0x10 */ int iFreeSpace;
    /* 0x14 */ unsigned short szName[33];
};
extern int D_0033F008;
extern int D_0033EFF4;
extern int D_0033EFF8;
extern int D_0033EFFC;
extern int D_0033EFC8;
extern int D_0033EFCC;
extern int D_0033F000;
extern int D_0033F004;
extern int D_0033F00C;
extern int D_0033EFD0;
extern int D_0033EFF0;
extern int D_0033EFE0;
extern int D_0033EFE4;
extern int D_0033EFE8;
extern int D_0033EFEC;
extern int D_0033EFDC;
extern int D_0033EFC0;
extern int D_0033EFC4;
extern int D_0033EFD4;
extern int D_0033EFD8;

class cMCOverlayManager {
public:
    cMCOverlayManager();
    virtual ~cMCOverlayManager();
    virtual void func_001D0EC8();
    virtual int func_001D3B00();
    virtual void func_001D3AF8();
    virtual int callbackWriteUpdate(int remaining);
    virtual void callbackWriteEnd();
    virtual void func_001D3AE0();
    virtual void func_001D3AD8();
    virtual void func_001D3AD0();
    virtual int callbackReadUpdate(int remaining);
    virtual int callbackReadEnd();
    virtual void callbackReadFailed();
    virtual void func_001D11B0();
    virtual void func_001D3AB0(const unsigned short* title, const unsigned short* text, const unsigned short* other, int flag);
    virtual void func_001D2CF0();
    virtual void func_001D3AA8(const unsigned short* text);
    virtual void func_001D3AA0();
    virtual void func_001D22C8();
    virtual void func_001D2320();
    virtual void func_001D23B0();
    virtual void func_001D2428();
    virtual void func_001D3A98();
    virtual void func_001D24A0();
    virtual void func_001D3A90();
    virtual void func_001D24F8();
    virtual void func_001D2588();
    virtual void func_001D3A88();
    virtual void func_001D2600();
    virtual void func_001D2648();
    virtual void func_001D2690();
    virtual void func_001D26D8();
    virtual void func_001D2770();
    virtual void func_001D2808();
    virtual void func_001D28A0();
    virtual void func_001D2938();
    virtual void func_001D29D0();
    virtual void func_001D2A28();
    virtual void func_001D2AA0();
    virtual void func_001D2B38();
    virtual void func_001D2B90();
    virtual void func_001D2BE8();
    virtual void func_001D2C78();
    virtual void func_001D3A80();
    virtual void func_001D3A78();
    virtual void func_001D3A70(int device);
    virtual void func_001D3A68();
    virtual void func_001D3A60();
    virtual void OnHighlightNextDevice();
    virtual void OnHighlightPrevDevice();
    virtual void func_001D3A58();
    virtual void OnHighlightNextFile();
    virtual void OnHighlightPrevFile();
    virtual void func_001D3A50();
    virtual void func_001D3A48();
    virtual void SetState(int state);
    virtual void SetAction(int action);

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
    void SettingsWriteStart();
    void WriteData(char* data, int size);
    void ReadData(char* data, int size);
    int GetMaxFiles();
    void ManagerGainState();
    void ManagerLoseState();
    void update();
    void GetDeviceDisplayString(int device, unsigned short* pString);
    void func_001D1498();
    void UpdateReadingCard();
    void func_001CFCF8();
    void GatherDeviceInfo();
    void UpdateCheckCards();
    void UpdateSaveProgress();
    void func_001D17C8();
    void UpdateLoadProgress();
    void ReadFailed();
    void func_001D1C30();
    void func_001D1720();
    void func_001D0150();
    void func_001D0A38();
    void func_001D0F20();
    void func_001D0FF0();
    void func_001D10B8();
    void setTitleString(int file);
    void readSetFileType(int filetype);
    void writeSetFileType(int filetype);
    void func_001D04D8();
    void func_001CFAA8();
    void CheckForCard(bool proceed);
    void UpdateDeleteDoneWait();
    void UpdatePreSaveFileDelete();
    void UpdateCreateFile();
    void UpdatePreSaveFile();
    void func_001D05F8();
    void func_001D0358();
    void func_001D0420();
    void UpdateFormatProgress();
    void UpdateSaveFile();
    void func_001CF8D0();
    void func_001CF628();
    void func_001CF648();
    void func_001CF698();
    void func_001CF6E8();
    void ManagerStart();
    void WriteFailed();
    void func_001D1268();
    void UpdateDeleteProgress();
    void func_001D1A10();
    void func_001D02E8();
    void func_001D1BC0();
    void ManagerLoadSaveUpdate();
    void managerDeviceSelectUpdate();
    void GetMessage(unsigned short* pString, int iNumberOfChars);

    static bool mSaveInProgress;

    /* 0x000 */ int mFileType;
    /* 0x004 */ int mAction;
    /* 0x008 */ bool mSave;
    /* 0x00C */ bool mDelete;
    /* 0x010 */ int Unknown10;
    /* 0x014 */ int Unknown14;
    /* 0x018 */ int Unknown18;
    /* 0x01C */ int Unknown1C;
    /* 0x020 */ bool mSaved;
    /* 0x024 */ int mSavedSize;
    /* 0x028 */ int mLoadedSize;
    /* 0x02C */ int mMaxFiles;
    /* 0x030 */ int mSize;
    /* 0x034 */ int Unknown34;
    /* 0x038 */ int mFileCursor;
    /* 0x03C */ int mWrapItems;
    /* 0x040 */ int mStackDepth;
    /* 0x044 */ int mDisplayWaitTicks;
    /* 0x048 */ float mProgress;
    /* 0x04C */ float mFlash;
    /* 0x050 */ float mFlashStep;
    /* 0x054 */ int mState;
    /* 0x058 */ char mFileName[0x40];
    /* 0x098 */ char mMatch[0x40];
    /* 0x0D8 */ unsigned short mActiveTitleString[0x40];
    /* 0x158 */ int Unknown158;
    /* 0x15C */ bool mCheckCard;
    /* 0x160 */ int mCheckDeviceTicks;
    /* 0x164 */ bool mCheckAllowed;
    /* 0x168 */ sdevice mDevices[2];
    /* 0x218 */ int Unknown218;
    /* 0x21C */ int Unknown21C;
    /* 0x220 */ int mCurrCheckDevice;
    /* 0x224 */ cMemCard* mpMemCard;
    /* 0x228 */ char Unknown228[0x128];
    /* 0x350 */ float Unknown350;
    /* 0x354 */ float Unknown354;
    /* 0x358 */ float Unknown358;
    /* 0x35C */ char Unknown35C[0x428 - 0x35C];
};

#endif /* MAIN_MEMCARD_H */
