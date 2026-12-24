#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#include "bx/appman.h"
#endif
#include "util/bxps2memcard.h"
#include "realmem.h"
#include "libmc.h"
#include "main/loadmodules.h"
#include "main/textids.h"
#include "ui/overlayman_callees.h"
#include <stdio.h>
#include <string.h>

// A save's icon.sys file (libmc's format). Size 0x3C4.
struct tMemCardIconSys {
    /* 0x000 */ char Head[4];
    /* 0x004 */ unsigned short Unknown04;
    /* 0x006 */ unsigned short LineFeed;
    /* 0x008 */ unsigned int Unknown08;
    /* 0x00C */ unsigned int Transparency;
    /* 0x010 */ int Background[4][4];
    /* 0x050 */ float LightDirection[3][4];
    /* 0x080 */ float LightColor[3][4];
    /* 0x0B0 */ float Ambient[4];
    /* 0x0C0 */ unsigned short Title[34];
    /* 0x104 */ char ListIcon[0x40];
    /* 0x144 */ char CopyIcon[0x40];
    /* 0x184 */ char DeleteIcon[0x40];
    /* 0x1C4 */ char Unknown1C4[0x200];
};
// Descriptive name: SSX 3 (descriptive): gMemCardIconSys at 0x005376F8.
extern tMemCardIconSys gMemCardIconSys;
// Descriptive name: SSX 3 (descriptive): kMemCardIconFiles at 0x004459F0. The icon file names: list, copy and delete.
char* kMemCardIconFiles[3] = { "ssx1.ico", "ssx1.ico", "ssx1.ico" };
// Descriptive name: SSX 3 (descriptive): kMemCardIconBgColour at 0x00445A00.
extern int kMemCardIconBgColour[4][4]; // the icon's background colours
// Descriptive name: SSX 3 (descriptive): kMemCardIconLightDir at 0x00445A40.
extern float kMemCardIconLightDir[3][4]; // light directions
// Descriptive name: SSX 3 (descriptive): kMemCardIconLightColour at 0x00445A70.
extern float kMemCardIconLightColour[3][4]; // light colours
// Descriptive name: SSX 3 (descriptive): kMemCardIconAmbient at 0x00445AA0.
extern float kMemCardIconAmbient[4]; // ambient light

// Descriptive name: SSX 3 (descriptive): kSaveFileSizes at 0x00487450.
// Static like the name below it: retail has both at the very end of the file's .rodata, where the compiler puts such constants.
#ifdef SKIP_ASM
static const int kSaveFileSizes[4] = { 0x1F788, 0, 0, 0 }; // the icon files' sizes
// Descriptive name: the file with the save's title and icons.
static const char kIconSysName[] = "icon.sys";
#endif

INCLUDE_ASM("util/bxps2memcard", __11cPS2MemCard);
#ifdef SKIP_ASM
cPS2MemCard::cPS2MemCard()
{
    Init();
}
#endif

INCLUDE_ASM("util/bxps2memcard", _$_11cPS2MemCard);
#ifdef SKIP_ASM
cPS2MemCard::~cPS2MemCard()
{
    CleanUp();
    if (LoadBuffer) {
        REAL__MEM_free(LoadBuffer);
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", Init__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::Init()
{
    TitleLineFeed = 0x16;
    Device = 0;
    gMcInfoType = 0;
    gMcInfoFree = 0;
    gLastMcSyncResult = 0;
    State = 0;
    InfoPending = false;
    NumDirEntries = 0;
    TransferSize = 0;
    SaveDataSize = 0;
    TransferData = 0;
    LoadBuffer = 0;
    LoadSize = 0;
    ReadFailed = 0;
    WriteFailed = 0;
    FileHandle = -1;
    DeleteSlot = -1;
    LoadHandle = -1;
    MaxFiles = 4;
    MEM_fill(FileName, 0, 0x40);
    MEM_fill(FilePath, 0, 0x40);
    MEM_fill(IconPath, 0, 0x40);
    MEM_fill(DirName, 0, 0x40);
    for (int i = 0; i < 2; i++) {
        Devices[i].Unknown00 = 0;
        Devices[i].FreeSpace = 0;
        Devices[i].Result = 0;
        Devices[i].Formatted = 0;
        Devices[i].Changed = 0;
    }
    MEM_fill(Unknown380, 0, 0x40);
    MEM_fill(Files, 0, 0x1C0);
    MEM_fill(DirEntries, 0, 0x100);
    MEM_fill(mSourceIconPath, 0, 0x20);
}
#endif

void cPS2MemCard::GetDir(const unsigned short* dir)
{
}

INCLUDE_ASM("util/bxps2memcard", GetDir__11cPS2MemCardPCc);
#ifdef SKIP_ASM
void cPS2MemCard::GetDir(const char* dir)
{
    libc__strcpy_newlib_(DirName, dir);
    SetState(5);
}
#endif

INCLUDE_ASM("util/bxps2memcard", StartGetSaveDir__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::StartGetSaveDir()
{
    MEM_fill(DirEntries, 0, 0x100);
    gLastMcSyncResult = func_002F1D88(Device, 0, DirName, 0, 4, DirEntries);
    if (gLastMcSyncResult < 0) {
        SetState(1);
    } else {
        SetState(6);
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", GetNumFiles__11cPS2MemCard);
#ifdef SKIP_ASM
int cPS2MemCard::GetNumFiles()
{
    int count = 0;
    for (int i = 0; i < MaxFiles; i++) {
        if (func_002FD260(Files[i].Name)) {
            count++;
        }
    }
    return count;
}
#endif

INCLUDE_ASM("util/bxps2memcard", RequestDeleteSlot__11cPS2MemCardi);
#ifdef SKIP_ASM
void cPS2MemCard::RequestDeleteSlot(int slot)
{
    DeleteSlot = slot;
    SetState(0x22);
}
#endif

INCLUDE_ASM("util/bxps2memcard", StartDeleteLookup__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::StartDeleteLookup()
{
    libc__strcpy_newlib_(FileName, Files[DeleteSlot].Name);
    sprintf(FilePath, "/%s/%s", FileName, FileName);
    gLastMcSyncResult = func_002F1D88(Device, 0, FilePath, 0, 1, Unknown380);
    if (gLastMcSyncResult < 0) {
        SetState(1);
    } else {
        SetState(0x23);
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", Format__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::Format()
{
    SetState(0x11);
}
#endif

INCLUDE_ASM("util/bxps2memcard", StartFormat__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::StartFormat()
{
    gLastMcSyncResult = func_002F20B8(Device, 0);
    if (gLastMcSyncResult < 0) {
        SetState(1);
    } else {
        SetState(0x12);
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", DeleteFileSlot__11cPS2MemCardi);
#ifdef SKIP_ASM
void cPS2MemCard::DeleteFileSlot(int slot)
{
    DeleteSlot = slot;
    SetState(0x13);
}
#endif

INCLUDE_ASM("util/bxps2memcard", GetDataSize__11cPS2MemCard);
#ifdef SKIP_ASM
int cPS2MemCard::GetDataSize()
{
    return FileSize;
}
#endif

INCLUDE_ASM("util/bxps2memcard", SetDataSize__11cPS2MemCardi);
#ifdef SKIP_ASM
void cPS2MemCard::SetDataSize(int size)
{
    SaveDataSize = size;
}
#endif

INCLUDE_ASM("util/bxps2memcard", StartDeleteIcon__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::StartDeleteIcon()
{
    libc__strcpy_newlib_(FileName, Files[DeleteSlot].Name);
    sprintf(FilePath, "/%s/%s", FileName, FileName);
    SetState(0x36);
}
#endif

INCLUDE_ASM("util/bxps2memcard", CheckDevice__11cPS2MemCardi);
#ifdef SKIP_ASM
void cPS2MemCard::CheckDevice(int device)
{
    Device = device;
    SetState(3);
}
#endif

INCLUDE_ASM("util/bxps2memcard", ClearCardChanged__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::ClearCardChanged()
{
    Devices[Device].Changed = 0;
    if (Devices[Device].Result == -1) {
        Devices[Device].Result = 0;
    }
}
#endif

INCLUDE_RODATA("util/bxps2memcard", D_003A42A0);

INCLUDE_ASM("util/bxps2memcard", CreateFileSlot__11cPS2MemCardPCc);
#ifdef SKIP_ASM
void cPS2MemCard::CreateFileSlot(const char* name)
{
    libc__strcpy_newlib_(FileName, name);
    sprintf(FilePath, "/%s", FileName);
    SetState(0x14);
}
#endif

void cPS2MemCard::CreateFileSlot(const unsigned short* name)
{
}

void cPS2MemCard::StartFileSlotWrite(const unsigned short* name, char* data, int size)
{
}

INCLUDE_ASM("util/bxps2memcard", StartFileSlotWrite__11cPS2MemCardPCcPci);
#ifdef SKIP_ASM
void cPS2MemCard::StartFileSlotWrite(const char* name, char* data, int size)
{
    libc__strcpy_newlib_(FileName, name);
    sprintf(FilePath, "/%s/%s", FileName, FileName);
    TransferData = data;
    TransferSize = size;
    SetState(0x15);
}
#endif

INCLUDE_ASM("util/bxps2memcard", StartFileSlotWrite__11cPS2MemCardiPci);
#ifdef SKIP_ASM
void cPS2MemCard::StartFileSlotWrite(int slot, char* data, int size)
{
    char name[0x40];
    GetFileSlotName(slot, name);
    StartFileSlotWrite(name, data, size);
}
#endif

INCLUDE_ASM("util/bxps2memcard", WriteData__11cPS2MemCardPci);
#ifdef SKIP_ASM
void cPS2MemCard::WriteData(char* data, int size)
{
    TransferData = data;
    TransferSize = size;
    SetState(0x17);
}
#endif

INCLUDE_ASM("util/bxps2memcard", IsWriteWaiting__11cPS2MemCard);
#ifdef SKIP_ASM
int cPS2MemCard::IsWriteWaiting()
{
    return State == 0x34;
}
#endif

INCLUDE_ASM("util/bxps2memcard", SetWriteFailed__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::SetWriteFailed()
{
    WriteFailed = 1;
}
#endif

INCLUDE_ASM("util/bxps2memcard", SetWriteClose__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::SetWriteClose()
{
    SetState(0x18);
}
#endif

INCLUDE_ASM("util/bxps2memcard", StartFileSlotRead__11cPS2MemCardPCcPci);
#ifdef SKIP_ASM
void cPS2MemCard::StartFileSlotRead(const char* name, char* data, int size)
{
    libc__strcpy_newlib_(FileName, name);
    sprintf(FilePath, "/%s/%s", FileName, FileName);
    TransferData = data;
    TransferSize = size;
    SetState(0x1B);
}
#endif

INCLUDE_ASM("util/bxps2memcard", StartFileSlotRead__11cPS2MemCardiPci);
#ifdef SKIP_ASM
void cPS2MemCard::StartFileSlotRead(int slot, char* data, int size)
{
    char name[0x40];
    GetFileSlotName(slot, name);
    StartFileSlotRead(name, data, size);
}
#endif

INCLUDE_ASM("util/bxps2memcard", ReadData__11cPS2MemCardPci);
#ifdef SKIP_ASM
void cPS2MemCard::ReadData(char* data, int size)
{
    TransferData = data;
    TransferSize = size;
    SetState(0x1D);
}
#endif

INCLUDE_ASM("util/bxps2memcard", IsReadWaiting__11cPS2MemCard);
#ifdef SKIP_ASM
int cPS2MemCard::IsReadWaiting()
{
    return State == 0x35;
}
#endif

INCLUDE_ASM("util/bxps2memcard", SetReadFailed__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::SetReadFailed()
{
    ReadFailed = 1;
}
#endif

INCLUDE_ASM("util/bxps2memcard", SetReadClose__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::SetReadClose()
{
    SetState(0x1E);
}
#endif

INCLUDE_ASM("util/bxps2memcard", SetState__11cPS2MemCardi);
#ifdef SKIP_ASM
// Enters a state of the card state machine and starts its libmc call. A call that fails at once moves to state 1
// (16 while listing the files).
void cPS2MemCard::SetState(int state)
{
    State = state;
    switch (state) {
    case 1: {
        Devices[Device].Result = gLastMcSyncResult;
        if (LoadBuffer) {
            REAL__MEM_free(LoadBuffer);
            LoadBuffer = 0;
        }
        if (FileHandle >= 0) {
            int result = func_002F1598(FileHandle);
            gLastMcSyncResult = result;
            if (result >= 0) {
                SetState(2);
            }
            FileHandle = -1;
        }
        TransferData = 0;
        DeleteSlot = -1;
        TransferSize = 0;
        break;
    }
    case 3:
        StartGetInfo();
        break;
    case 36: {
        WriteFailed = 0;
        int result = func_002F1560(Device, 0, FilePath);
        gLastMcSyncResult = result;
        if (result < 0) {
            SetState(1);
        }
        break;
    }
    case 37: {
        char* path = IconPath;
        sprintf(path, "%s/%s", FilePath, kIconSysName);
        int result = func_002F1428(Device, 0, path, 0x203);
        gLastMcSyncResult = result;
        FileHandle = -1;
        if (result < 0) {
            SetState(1);
        }
        break;
    }
    case 38: {
        char* title = TitleString;
        MEM_fill(&gMemCardIconSys, 0, 0x3C4);
        strcpy(gMemCardIconSys.Head, "PS2D");
        AsciiToShiftJIS(this, gMemCardIconSys.Title, title);
        if (TitleLineFeed > 0) {
            gMemCardIconSys.LineFeed = TitleLineFeed;
        } else {
            gMemCardIconSys.LineFeed = func_002FD260(title) * 2;
        }
        gMemCardIconSys.Transparency = 0x60;
        MEM_copy(gMemCardIconSys.Background, kMemCardIconBgColour, 0x40);
        MEM_copy(gMemCardIconSys.LightDirection, kMemCardIconLightDir, 0x30);
        MEM_copy(gMemCardIconSys.LightColor, kMemCardIconLightColour, 0x30);
        MEM_copy(gMemCardIconSys.Ambient, kMemCardIconAmbient, 0x10);
        libc__strcpy_newlib_(gMemCardIconSys.ListIcon, kMemCardIconFiles[0]);
        libc__strcpy_newlib_(gMemCardIconSys.CopyIcon, kMemCardIconFiles[1]);
        libc__strcpy_newlib_(gMemCardIconSys.DeleteIcon, kMemCardIconFiles[2]);
        int result = func_002F18D8(FileHandle, &gMemCardIconSys, 0x3C4);
        gLastMcSyncResult = result;
        if (result < 0) {
            SetState(1);
        }
        break;
    }
    case 39: {
        int result = func_002F1598(FileHandle);
        gLastMcSyncResult = result;
        if (result < 0) {
            FileHandle = -1;
            SetState(1);
        } else {
            FileHandle = -1;
        }
        break;
    }
    case 40:
    case 44:
    case 48: {
        char path[64];
        if (LoadBuffer) {
            REAL__MEM_free(LoadBuffer);
            LoadBuffer = 0;
        }
        int icon = State == 44 ? 1 : (State == 48 ? 2 : 0);
        sprintf(path, "%s/%s", mSourceIconPath, kMemCardIconFiles[icon]);
        LoadHandle = ASYNCFILE_load(path, 0x10);
        break;
    }
    case 41:
    case 45:
    case 49: {
        int icon = State == 45 ? 1 : (State == 49 ? 2 : 0);
        char* path = IconPath;
        sprintf(path, "/%s/%s", FileName, kMemCardIconFiles[icon]);
        int result = func_002F1428(Device, 0, path, 0x203);
        gLastMcSyncResult = result;
        if (result < 0) {
            FileHandle = -1;
            SetState(1);
        } else {
            FileHandle = -1;
        }
        break;
    }
    case 42:
    case 46:
    case 50: {
        int result = func_002F18D8(FileHandle, LoadBuffer, LoadSize);
        gLastMcSyncResult = result;
        if (result < 0) {
            SetState(1);
        }
        break;
    }
    case 43:
    case 47:
    case 51: {
        if (LoadBuffer) {
            REAL__MEM_free(LoadBuffer);
            LoadBuffer = 0;
        }
        int result = func_002F1598(FileHandle);
        gLastMcSyncResult = result;
        if (result < 0) {
            FileHandle = -1;
            SetState(1);
        } else {
            FileHandle = -1;
        }
        break;
    }
    case 22: {
        int result = func_002F1428(Device, 0, FilePath, 0x203);
        gLastMcSyncResult = result;
        if (result < 0) {
            FileHandle = -1;
            SetState(1);
        } else {
            FileHandle = -1;
        }
        break;
    }
    case 23: {
        gLastMcSyncResult = func_002F18D8(FileHandle, TransferData, TransferSize);
        TransferData = 0;
        TransferSize = 0;
        if (gLastMcSyncResult < 0) {
            SetState(1);
        }
        break;
    }
    case 24:
        if (FileHandle >= 0) {
            int result = func_002F1598(FileHandle);
            gLastMcSyncResult = result;
            if (result < 0) {
                FileHandle = -1;
                SetState(1);
            } else {
                FileHandle = -1;
            }
        } else {
            SetState(25);
        }
        break;
    case 28: {
        ReadFailed = 0;
        int result = func_002F1428(Device, 0, FilePath, 1);
        gLastMcSyncResult = result;
        FileHandle = -1;
        if (result != 0) {
            SetState(1);
        }
        break;
    }
    case 29: {
        int result = func_002F17B8(FileHandle, TransferData, TransferSize);
        gLastMcSyncResult = result;
        if (result != 0) {
            SetState(1);
        }
        break;
    }
    case 30:
        if (FileHandle >= 0) {
            int result = func_002F1598(FileHandle);
            gLastMcSyncResult = result;
            if (result < 0) {
                FileHandle = -1;
                SetState(1);
            } else {
                FileHandle = -1;
            }
        } else {
            SetState(31);
        }
        break;
    case 54: {
        Devices[Device].Result = 0;
        int result = func_002F2180(Device, 0, FilePath);
        gLastMcSyncResult = result;
        if (result < 0) {
            SetState(1);
        }
        break;
    }
    case 55:
    case 56:
    case 57: {
        int icon = State == 56 ? 1 : (State == 57 ? 2 : 0);
        char* path = IconPath;
        sprintf(path, "/%s/%s", FileName, kMemCardIconFiles[icon]);
        int result = func_002F2180(Device, 0, path);
        gLastMcSyncResult = result;
        if (result < 0) {
            SetState(1);
        }
        break;
    }
    case 58: {
        char* path = IconPath;
        sprintf(path, "/%s/%s", FileName, kIconSysName);
        int result = func_002F2180(Device, 0, path);
        gLastMcSyncResult = result;
        if (result < 0) {
            SetState(1);
        }
        break;
    }
    case 59: {
        int result = func_002F2180(Device, 0, FileName);
        gLastMcSyncResult = result;
        if (result < 0) {
            SetState(1);
        }
        break;
    }
    case 7:
        for (FileSlot = 0; FileSlot < MaxFiles; FileSlot++) {
            if (HasFileName(FileSlot)) {
                sprintf(IconPath, "/%s/%s", Files[FileSlot].Name, kIconSysName);
                SetState(8);
                break;
            }
        }
        break;
    case 8: {
        int result = func_002F1428(Device, 0, IconPath, 1);
        gLastMcSyncResult = result;
        if (result < 0) {
            FileHandle = -1;
            SetBadFile(FileSlot);
            SetState(16);
        } else {
            FileHandle = -1;
        }
        break;
    }
    case 10: {
        int result = func_002F17B8(FileHandle, &gMemCardIconSys, 0x3C4);
        gLastMcSyncResult = result;
        if (result < 0) {
            SetBadFile(FileSlot);
            SetState(15);
        }
        break;
    }
    case 9: {
        int result = func_002F1598(FileHandle);
        gLastMcSyncResult = result;
        if (result < 0) {
            SetState(16);
        } else {
            FileHandle = -1;
        }
        break;
    }
    case 11: {
        char* path = FilePath;
        char* entry = Unknown380;
        char* name = Files[FileSlot].Name;
        sprintf(path, "/%s/%s", name, name);
        MEM_fill(entry, 0, 0x40);
        int result = func_002F1D88(Device, 0, path, 0, 1, entry);
        gLastMcSyncResult = result;
        if (result < 0) {
            SetState(16);
        }
        break;
    }
    case 12:
    case 13:
    case 14: {
        int icon = State == 13 ? 1 : (State == 14 ? 2 : 0);
        char* path = IconPath;
        char* entry = Unknown380;
        sprintf(path, "/%s/%s", Files[FileSlot].Name, kMemCardIconFiles[icon]);
        MEM_fill(entry, 0, 0x40);
        int result = func_002F1D88(Device, 0, path, 0, 1, entry);
        gLastMcSyncResult = result;
        if (result < 0) {
            SetState(16);
        }
        break;
    }
    case 15: {
        int result = func_002F1598(FileHandle);
        gLastMcSyncResult = result;
        if (result < 0) {
            FileHandle = -1;
            SetState(16);
        } else {
            FileHandle = -1;
        }
        break;
    }
    case 2:
    case 4:
    case 6:
    case 16:
    case 18:
    case 21:
    case 25:
    case 27:
    case 31:
    case 35:
    case 52:
    case 53:
        break;
    default:
        if (!InfoPending) {
            StartGetInfo();
        }
        break;
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", StartGetInfo__11cPS2MemCard);
#ifdef SKIP_ASM
int cPS2MemCard::StartGetInfo()
{
    gMcInfoType = 0;
    TransferSize = 0;
    gMcInfoFormat = 0;
    gMcInfoFree = 0;
    InfoPending = func_002F1C00(Device, 0, &gMcInfoType, &gMcInfoFree, &gMcInfoFormat) == 0;
    return InfoPending;
}
#endif

INCLUDE_ASM("util/bxps2memcard", IsBusy__11cPS2MemCard);
#ifdef SKIP_ASM
bool cPS2MemCard::IsBusy()
{
    if (State != 0 || InfoPending) {
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("util/bxps2memcard", DidFormatFail__11cPS2MemCard);
#ifdef SKIP_ASM
bool cPS2MemCard::DidFormatFail()
{
    switch (Devices[Device].Result) {
    case -10002:
    case -10001:
    case -10:
    case -9:
    case -8:
    case -3:
    case -1:
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("util/bxps2memcard", GetResult__11cPS2MemCardi);
#ifdef SKIP_ASM
int cPS2MemCard::GetResult(int device)
{
    switch (Devices[device].Result) {
    case -7 ... 0:
    case -10002:
    case -10001:
        return Devices[device].Result;
    case -10 ... -8:
    default:
        return -10;
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", DidErrorOccur__11cPS2MemCard);
#ifdef SKIP_ASM
bool cPS2MemCard::DidErrorOccur()
{
    return GetResult(Device) != 0;
}
#endif

INCLUDE_ASM("util/bxps2memcard", ClearDeviceInfo__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::ClearDeviceInfo()
{
    Devices[Device].Unknown00 = 0;
    Devices[Device].FreeSpace = 0;
}
#endif

INCLUDE_ASM("util/bxps2memcard", ClearFiles__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::ClearFiles()
{
    NumDirEntries = 0;
    MEM_fill(Unknown380, 0, 0x40);
    MEM_fill(Files, 0, 0x1C0);
    MEM_fill(DirEntries, 0, 0x100);
    ClearDirEntry();
}
#endif

INCLUDE_ASM("util/bxps2memcard", ClearDirEntry__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::ClearDirEntry()
{
    MEM_fill(Unknown380, 0, 0x40);
}
#endif

INCLUDE_ASM("util/bxps2memcard", IsInvalid__11cPS2MemCardi);
#ifdef SKIP_ASM
bool cPS2MemCard::IsInvalid(int device)
{
    return Devices[device].Result == -10002;
}
#endif

INCLUDE_ASM("util/bxps2memcard", GetFreeSpace__11cPS2MemCardi);
#ifdef SKIP_ASM
int cPS2MemCard::GetFreeSpace(int device)
{
    return Devices[device].FreeSpace;
}
#endif

INCLUDE_ASM("util/bxps2memcard", GetFreeSpace__11cPS2MemCard);
#ifdef SKIP_ASM
int cPS2MemCard::GetFreeSpace()
{
    return GetFreeSpace(Device);
}
#endif

INCLUDE_ASM("util/bxps2memcard", IsAvailable__11cPS2MemCardi);
#ifdef SKIP_ASM
bool cPS2MemCard::IsAvailable(int device)
{
    switch (Devices[device].Result) {
    case -10001:
    case -7:
    case -5 ... 0:
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("util/bxps2memcard", IsFormatted__11cPS2MemCardi);
#ifdef SKIP_ASM
bool cPS2MemCard::IsFormatted(int device)
{
    return Devices[device].Formatted != 0;
}
#endif

INCLUDE_ASM("util/bxps2memcard", CardChanged__11cPS2MemCardi);
#ifdef SKIP_ASM
bool cPS2MemCard::CardChanged(int device)
{
    return Devices[device].Changed != 0;
}
#endif

INCLUDE_ASM("util/bxps2memcard", GetStatus__11cPS2MemCardiPUs);
#ifdef SKIP_ASM
void cPS2MemCard::GetStatus(int device, unsigned short* text)
{
    if (!Devices[device].Formatted) {
        copyText(text, LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kOVUnFormatted));
        return;
    }
    switch (Devices[device].Result) {
    case -2:
        copyText(text, LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kOVUnFormatted));
        break;
    case 0: {
        int space = GetFreeSpace(device);
        if (space < 0) {
            space = 0;
        }
        formatText(text, LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kMemFree), space);
        break;
    }
    default:
        *text = 0;
        break;
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", GetFileSlotName__11cPS2MemCardiPc);
#ifdef SKIP_ASM
void cPS2MemCard::GetFileSlotName(int slot, char* name)
{
    libc__strcpy_newlib_(name, Files[slot].Name);
}
#endif

INCLUDE_ASM("util/bxps2memcard", SetTitleString__11cPS2MemCardPCUs);
#ifdef SKIP_ASM
void cPS2MemCard::SetTitleString(const unsigned short* title)
{
    narrowText(TitleString, title);
}
#endif

void cPS2MemCard::SetTitleString(int)
{
}

INCLUDE_ASM("util/bxps2memcard", HasFileName__11cPS2MemCardi);
#ifdef SKIP_ASM
bool cPS2MemCard::HasFileName(int slot)
{
    return func_002FD260(Files[slot].Name) != 0;
}
#endif

INCLUDE_ASM("util/bxps2memcard", SetBrokenFile__11cPS2MemCardi);
#ifdef SKIP_ASM
void cPS2MemCard::SetBrokenFile(int slot)
{
    Files[slot].Broken = true;
}
#endif

INCLUDE_ASM("util/bxps2memcard", SetBadFile__11cPS2MemCardi);
#ifdef SKIP_ASM
void cPS2MemCard::SetBadFile(int slot)
{
    Files[slot].Unknown04 = true;
}
#endif

INCLUDE_ASM("util/bxps2memcard", IsFileSlotBroken__11cPS2MemCardi);
#ifdef SKIP_ASM
bool cPS2MemCard::IsFileSlotBroken(int slot)
{
    if (Files[slot].Unknown04 || Files[slot].Broken) {
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("util/bxps2memcard", IsFileSlotDisabled__11cPS2MemCardi);
#ifdef SKIP_ASM
bool cPS2MemCard::IsFileSlotDisabled(int slot)
{
    if (Files[slot].Disabled) {
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("util/bxps2memcard", Update__11cPS2MemCard);
#ifdef SKIP_ASM
// Runs the card state machine: waits for the libmc call of the state, then enters the next one.
void cPS2MemCard::Update()
{
    if (Devices[Device].Formatted == 0) {
        NumDirEntries = 0;
        MEM_fill(Files, 0, 0x1C0);
    }
    if (InfoPending) {
        gLastMcSyncResult = 0;
        if (func_002F1AC8(1, 0, &gLastMcSyncResult) == 0) {
            return;
        }
        if (gLastMcSyncResult == -1) {
            Devices[Device].Changed = 1;
        }
        if ((gLastMcSyncResult >= -19 && gLastMcSyncResult <= -11) || (gLastMcSyncResult >= -49 && gLastMcSyncResult <= -40) ||
            (gLastMcSyncResult >= -59 && gLastMcSyncResult <= -50) || (gLastMcSyncResult >= -79 && gLastMcSyncResult <= -70)) {
            gLastMcSyncResult = -10;
        }
        if (!IsSystemError(gLastMcSyncResult)) {
            if (gMcInfoType != 2) {
                gLastMcSyncResult = -10002;
            } else if (gMcInfoFormat == 0) {
                gLastMcSyncResult = -2;
            }
        }
        Devices[Device].Result = gLastMcSyncResult;
        InfoPending = false;
        Devices[Device].Unknown00 = gMcInfoType;
        Devices[Device].FreeSpace = gMcInfoFree;
        Devices[Device].Formatted = gMcInfoFormat;
    }
    switch (State) {
    case 2:
    case 6:
    case 8 ... 15:
    case 18:
    case 22 ... 24:
    case 28 ... 30:
    case 35 ... 39:
    case 41 ... 43:
    case 45 ... 47:
    case 49 ... 51:
    case 54 ... 59:
        gLastMcSyncResult = 0;
        if (func_002F1AC8(1, 0, &gLastMcSyncResult) == 0) {
            return;
        }
        if (gLastMcSyncResult == -1) {
            Devices[Device].Changed = 1;
        }
        if (gLastMcSyncResult < 0) {
            if (State == 36 || (State >= 54 && State <= 59)) {
                if (gLastMcSyncResult == -4) {
                    gLastMcSyncResult = 0;
                }
            } else if (State >= 8 && State <= 15 && gLastMcSyncResult != -1 && !IsSystemError(gLastMcSyncResult)) {
                SetBrokenFile(FileSlot);
                SetState(16);
                return;
            }
            if (gLastMcSyncResult < 0) {
                if (State == 35 || State == 7) {
                    ClearDirEntry();
                }
                if (State == 6) {
                    ClearFiles();
                }
                if (State == 19) {
                    DeleteSlot = -1;
                }
                SetState(1);
                return;
            }
        }
        Devices[Device].Result = 0;
        break;
    }
    if (ReadFailed != 0) {
        ReadFailed = 0;
        SetState(30);
        return;
    }
    if (WriteFailed != 0) {
        WriteFailed = 0;
        SetState(24);
        return;
    }
    switch (State) {
    case 0:
    case 1:
        break;
    case 2:
        gLastMcSyncResult = 0;
        if (func_002F1AC8(1, 0, &gLastMcSyncResult) == 0) {
            return;
        }
        if (gLastMcSyncResult == -1) {
            Devices[Device].Changed = 1;
        }
        break;
    case 3:
        SetState(4);
        break;
    case 5:
        if (!DidErrorOccur()) {
            StartGetSaveDir();
            return;
        }
        break;
    case 34:
        if (!DidErrorOccur()) {
            StartDeleteLookup();
            return;
        }
        break;
    case 6:
        NumDirEntries = gLastMcSyncResult;
        if (NumDirEntries > MaxFiles) {
            NumDirEntries = MaxFiles;
        }
        MEM_fill(Files, 0, 0x1C0);
        for (int i = 0; i < MaxFiles; i++) {
            unsigned char digit = i + '1';
            for (int j = 0; j < NumDirEntries; j++) {
                int length = func_002FD260(DirEntries[j].Name);
                if (length != 0 && static_cast<unsigned char>(DirEntries[j].Name[length - 1]) == digit) {
                    libc__strcpy_newlib_(Files[i].Name, DirEntries[j].Name);
                    break;
                }
            }
        }
        gLastMcSyncResult = 0;
        SetState(7);
        return;
    case 8:
        FileHandle = gLastMcSyncResult;
        SetState(10);
        return;
    case 10:
        ShiftJISToAscii(this, Files[FileSlot].Title, reinterpret_cast<const short*>(gMemCardIconSys.Title));
        SetState(9);
        return;
    case 9:
        SetState(11);
        return;
    case 11:
        if (FileSize != SaveDataSize) {
            SetBrokenFile(FileSlot);
            SetState(16);
        }
        SetState(12);
        return;
    case 12:
    case 13:
    case 14: {
        int icon = State == 13 ? 1 : (State == 14 ? 2 : 0);
        if (FileSize != kSaveFileSizes[icon]) {
            SetBadFile(FileSlot);
            SetState(16);
            return;
        }
    }
        // fall through: the next file
    case 15:
    case 16:
        while (++FileSlot < MaxFiles) {
            if (HasFileName(FileSlot)) {
                sprintf(IconPath, "/%s/%s", Files[FileSlot].Name, kIconSysName);
                SetState(8);
                return;
            }
        }
        // fall through: no more files
    case 7:
        DisableFullSlots();
        break;
    case 35:
        if (gLastMcSyncResult != 1) {
            ClearDirEntry();
        }
        gLastMcSyncResult = 0;
        break;
    case 17:
        if (Devices[Device].Formatted == 0) {
            StartFormat();
            return;
        }
        break;
    case 19:
        if (!DidErrorOccur()) {
            StartDeleteIcon();
            return;
        }
        break;
    case 40:
    case 44:
    case 48:
        if (ASYNCFILE_getstatus(LoadHandle) != 1) {
            return;
        }
        LoadBuffer = 0;
        LoadSize = 0;
        ASYNCFILE_release(LoadHandle, &LoadBuffer, &LoadSize);
        SetState(State + 1);
        return;
    case 22:
    case 28:
    case 37:
    case 41:
    case 45:
    case 49:
        FileHandle = gLastMcSyncResult;
        SetState(State + 1);
        return;
    case 20:
        if (!DidErrorOccur()) {
            SetState(36);
            return;
        }
        break;
    case 36:
    case 38:
    case 39:
    case 42:
    case 46:
    case 50:
        SetState(State + 1);
        return;
    case 27:
        if (!DidErrorOccur()) {
            SetState(28);
            return;
        }
        break;
    case 54:
        SetState(State + 1);
        return;
    case 55:
        SetState(58);
        return;
    case 56:
        SetState(58);
        return;
    case 57:
    case 58:
        SetState(State + 1);
        return;
    case 21:
        if (!DidErrorOccur()) {
            SetState(22);
            return;
        }
        break;
    case 23:
        SetState(52);
        return;
    case 29:
        if (gLastMcSyncResult != TransferSize) {
            gLastMcSyncResult = -10001;
            SetState(1);
            return;
        }
        SetState(53);
        return;
    case 25:
        Files[DeleteSlot].Unknown04 = false;
        Files[DeleteSlot].Broken = false;
        Files[DeleteSlot].Disabled = false;
        libc__strcpy_newlib_(Files[DeleteSlot].Name, FileName);
        libc__strcpy_newlib_(Files[DeleteSlot].Title, TitleString);
        break;
    case 52:
    case 53:
        return;
    case 59:
        break;
    }
    if (GetResult(Device) == -10 || GetResult(Device) == -1) {
        ClearDeviceInfo();
    }
    if (GetResult(Device) == -10 || GetResult(Device) == -2) {
        ClearFiles();
    }
    if (State != 0) {
        SetState(0);
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", GetTitleString__11cPS2MemCardiPUs);
#ifdef SKIP_ASM
void cPS2MemCard::GetTitleString(int slot, unsigned short* title)
{
    unsigned short buffer[64];
    if (State >= 5 && State <= 16) {
        widenText(buffer, "");
    } else if (!IsAvailable()) {
        copyText(buffer, LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kOVEmpty));
    } else if (!IsFormatted()) {
        copyText(buffer, LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kOVUnAvailable));
    } else if (Files[slot].Broken) {
        copyText(buffer, LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kOVBrokenData));
    } else if (Files[slot].Unknown04) {
        copyText(buffer, LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kOVBrokenData));
    } else if (Files[slot].Disabled) {
        copyText(buffer, LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kOVNoFreeSpace));
    } else if (!HasFileName(slot)) {
        copyText(buffer, LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kOVEmpty));
    } else {
        widenText(buffer, Files[slot].Title);
    }
    buffer[32] = 0;
    copyText(title, buffer);
}
#endif

INCLUDE_ASM("util/bxps2memcard", DisableFullSlots__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::DisableFullSlots()
{
    int freeSpace = GetFreeSpace();
    int needed = SpaceRequired(SaveDataSize);
    for (int i = 0; i < MaxFiles; i++) {
        Files[i].Disabled = false;
        if (!HasFileName(i)) {
            if (freeSpace >= needed) {
                freeSpace -= needed;
            } else {
                Files[i].Disabled = true;
            }
        }
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", CleanUp__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::CleanUp()
{
    if (InfoPending) {
        gLastMcSyncResult = 0;
        func_002F1AC8(0, 0, &gLastMcSyncResult);
        if (gLastMcSyncResult == -1) {
            Devices[Device].Changed = 1;
        }
    }
    InfoPending = false;
    Device = 0;
    Devices[0].Unknown00 = 0;
    Devices[0].FreeSpace = 0;
    Devices[0].Result = 0;
    Devices[0].Formatted = 0;
    ClearFiles();
}
#endif

INCLUDE_ASM("util/bxps2memcard", IsSystemError__11cPS2MemCardi);
#ifdef SKIP_ASM
bool cPS2MemCard::IsSystemError(int result)
{
    return result >= -9999 && result <= -10;
}
#endif

INCLUDE_ASM("util/bxps2memcard", GetDeviceName__11cPS2MemCardiPUsi);
#ifdef SKIP_ASM
void cPS2MemCard::GetDeviceName(int device, unsigned short* name, int size)
{
    if (device < 2) {
        if (device >= 0) {
            copyText(name, LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), kOVMemDeviceTitle));
        }
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", SetFileSlotInfo__11cPS2MemCardPCci);
#ifdef SKIP_ASM
void cPS2MemCard::SetFileSlotInfo(const char* name, int unknown)
{
    if (unknown == 0) {
        libc__strcpy_newlib_(mSourceIconPath, name);
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", IsEncodingCorrect__11cPS2MemCardi);
#ifdef SKIP_ASM
bool cPS2MemCard::IsEncodingCorrect(int device)
{
    return true;
}
#endif

INCLUDE_ASM("util/bxps2memcard", IsEncodingCorrect__11cPS2MemCard);
#ifdef SKIP_ASM
bool cPS2MemCard::IsEncodingCorrect()
{
    return true;
}
#endif

INCLUDE_ASM("util/bxps2memcard", IsRemovable__11cPS2MemCardi);
#ifdef SKIP_ASM
bool cPS2MemCard::IsRemovable(int device)
{
    return true;
}
#endif

INCLUDE_ASM("util/bxps2memcard", IsRemovable__11cPS2MemCard);
#ifdef SKIP_ASM
bool cPS2MemCard::IsRemovable()
{
    return IsRemovable(Device);
}
#endif

INCLUDE_ASM("util/bxps2memcard", GetBlockSize__11cPS2MemCard);
#ifdef SKIP_ASM
int cPS2MemCard::GetBlockSize()
{
    return 0x4000;
}
#endif

INCLUDE_ASM("util/bxps2memcard", GetTotalSpace__11cPS2MemCard);
#ifdef SKIP_ASM
int cPS2MemCard::GetTotalSpace()
{
    return -1;
}
#endif

INCLUDE_ASM("util/bxps2memcard", SpaceRequired__11cPS2MemCardi);
#ifdef SKIP_ASM
int cPS2MemCard::SpaceRequired(int size)
{
    return (size + 0x3FF) / 1024 + 0x83;
}
#endif

INCLUDE_ASM("util/bxps2memcard", SpaceRequired__11cPS2MemCard);
#ifdef SKIP_ASM
int cPS2MemCard::SpaceRequired()
{
    return SpaceRequired(SaveDataSize);
}
#endif

INCLUDE_ASM("util/bxps2memcard", IsDamaged__11cPS2MemCardi);
#ifdef SKIP_ASM
bool cPS2MemCard::IsDamaged(int device)
{
    return false;
}
#endif

INCLUDE_ASM("util/bxps2memcard", IsDamaged__11cPS2MemCard);
#ifdef SKIP_ASM
bool cPS2MemCard::IsDamaged()
{
    return IsDamaged(Device);
}
#endif

INCLUDE_ASM("util/bxps2memcard", GetFreeDirEntries__11cPS2MemCard);
#ifdef SKIP_ASM
int cPS2MemCard::GetFreeDirEntries()
{
    return -1;
}
#endif

INCLUDE_ASM("util/bxps2memcard", GetState__11cPS2MemCard);
#ifdef SKIP_ASM
int cPS2MemCard::GetState()
{
    return State;
}
#endif

INCLUDE_ASM("util/bxps2memcard", GetLastError__11cPS2MemCard);
#ifdef SKIP_ASM
int cPS2MemCard::GetLastError()
{
    return GetResult(Device);
}
#endif

INCLUDE_ASM("util/bxps2memcard", GetMaxDevices__11cPS2MemCard);
#ifdef SKIP_ASM
int cPS2MemCard::GetMaxDevices()
{
    return 2;
}
#endif

INCLUDE_ASM("util/bxps2memcard", GetMaxFiles__11cPS2MemCard);
#ifdef SKIP_ASM
int cPS2MemCard::GetMaxFiles()
{
    return MaxFiles;
}
#endif

INCLUDE_ASM("util/bxps2memcard", GetStatus__11cPS2MemCardPUs);
#ifdef SKIP_ASM
void cPS2MemCard::GetStatus(unsigned short* text)
{
    GetStatus(Device, text);
}
#endif

INCLUDE_ASM("util/bxps2memcard", CardChanged__11cPS2MemCard);
#ifdef SKIP_ASM
bool cPS2MemCard::CardChanged()
{
    return CardChanged(Device);
}
#endif

INCLUDE_ASM("util/bxps2memcard", IsFormatted__11cPS2MemCard);
#ifdef SKIP_ASM
bool cPS2MemCard::IsFormatted()
{
    return IsFormatted(Device);
}
#endif

INCLUDE_ASM("util/bxps2memcard", IsAvailable__11cPS2MemCard);
#ifdef SKIP_ASM
bool cPS2MemCard::IsAvailable()
{
    return IsAvailable(Device);
}
#endif

INCLUDE_ASM("util/bxps2memcard", IsInvalid__11cPS2MemCard);
#ifdef SKIP_ASM
bool cPS2MemCard::IsInvalid()
{
    return IsInvalid(Device);
}
#endif

INCLUDE_ASM("util/bxps2memcard", GetDevice__11cPS2MemCard);
#ifdef SKIP_ASM
int cPS2MemCard::GetDevice()
{
    return Device;
}
#endif

INCLUDE_RODATA("util/bxps2memcard", D_003A4590);

INCLUDE_RODATA("util/bxps2memcard", _vt$11cPS2MemCard);

INCLUDE_ASM("util/bxps2memcard", __tf11cPS2MemCard);

INCLUDE_ASM("util/bxps2memcard", _$_8cMemCard);

INCLUDE_ASM("util/bxps2memcard", __tf8cMemCard);

INCLUDE_RODATA("util/bxps2memcard", _vt$8cMemCard);

#ifndef SKIP_ASM
// For the asm functions; the C++ has it at the top, static.
extern const int kSaveFileSizes[4] = {
    0x1F788, 0, 0, 0,
};
#endif

INCLUDE_RODATA("util/bxps2memcard", D_003A49F0);

INCLUDE_ASM("util/bxps2memcard", func_00240160);

// The unit's initialised data. It follows the functions: GCC names the static initialiser after the first global
// that a file defines, and retail's is named after a function.
int gMcInfoType = 0;
int gMcInfoFree = 0;
int gLastMcSyncResult = 0;
int gMcInfoFormat = 0;
// The icon's background colours, light directions, light colours and ambient light.
int kMemCardIconBgColour[4][4] = {
    { 128, 0, 0, 0 },
    { 0, 128, 0, 0 },
    { 0, 0, 128, 0 },
    { 128, 128, 128, 0 }
};
float kMemCardIconLightDir[3][4] = {
    { 0.5f, 0.5f, 0.5f, 0.0f },
    { 0.0f, -0.4f, -0.1f, 0.0f },
    { -0.5f, -0.5f, 0.5f, 0.0f }
};
float kMemCardIconLightColour[3][4] = {
    { 0.48f, 0.48f, 0.03f, 0.0f },
    { 0.5f, 0.33f, 0.2f, 0.0f },
    { 0.14f, 0.14f, 0.38f, 0.0f }
};
float kMemCardIconAmbient[4] = { 0.5f, 0.5f, 0.5f, 0.0f };
tMemCardIconSys gMemCardIconSys = { { 0 } };
