#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#endif
#include "util/bxps2memcard.h"
#include "realmem.h"
#include "libmc.h"
#include "bx/appman.h"
#include "main/loadmodules.h"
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
extern tMemCardIconSys D_00346010;
extern char* D_00345F40[3]; // the icon file names: list, copy and delete
extern int D_00345F60[4][4]; // the icon's background colours
extern float D_00345FA0[3][4]; // light directions
extern float D_00345FD0[3][4]; // light colours
extern float D_00346000[4]; // ambient light

char* func_0017CCF8(char* dest, const unsigned short* src);
int func_002FD260(const char* text); // strlen

extern const int D_003A49E0[]; // the icon files' sizes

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
// 98.7%, see doc/problematic_functions.md
void cPS2MemCard::Init()
{
    Unknown0C = 0x16;
    Device = 0;
    D_00345F4C = 0;
    D_00345F54 = 0;
    D_00345F50 = 0;
    State = 0;
    Unknown3C = 0;
    Unknown4C = 0;
    TransferSize = 0;
    SaveDataSize = 0;
    TransferData = 0;
    LoadBuffer = 0;
    Unknown34 = 0;
    ReadFailed = 0;
    WriteFailed = 0;
    Unknown18 = -1;
    DeleteSlot = -1;
    Unknown38 = -1;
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
    D_00345F54 = func_002F1D88(Device, 0, DirName, 0, 4, DirEntries);
    if (D_00345F54 < 0) {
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
    D_00345F54 = func_002F1D88(Device, 0, FilePath, 0, 1, Unknown380);
    if (D_00345F54 < 0) {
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
    D_00345F54 = func_002F20B8(Device, 0);
    if (D_00345F54 < 0) {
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

INCLUDE_RODATA("util/bxps2memcard", D_003A4290);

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
        Devices[Device].Result = D_00345F54;
        if (LoadBuffer) {
            REAL__MEM_free(LoadBuffer);
            LoadBuffer = 0;
        }
        if (Unknown18 >= 0) {
            int result = func_002F1598(Unknown18);
            D_00345F54 = result;
            if (result >= 0) {
                SetState(2);
            }
            Unknown18 = -1;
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
        D_00345F54 = result;
        if (result < 0) {
            SetState(1);
        }
        break;
    }
    case 37: {
        char* path = IconPath;
        sprintf(path, "%s/%s", FilePath, "icon.sys");
        int result = func_002F1428(Device, 0, path, 0x203);
        D_00345F54 = result;
        Unknown18 = -1;
        if (result < 0) {
            SetState(1);
        }
        break;
    }
    case 38: {
        char* title = TitleString;
        MEM_fill(&D_00346010, 0, 0x3C4);
        strcpy(D_00346010.Head, "PS2D");
        AsciiToShiftJIS(this, D_00346010.Title, title);
        if (Unknown0C > 0) {
            D_00346010.LineFeed = Unknown0C;
        } else {
            D_00346010.LineFeed = func_002FD260(title) * 2;
        }
        D_00346010.Transparency = 0x60;
        MEM_copy(D_00346010.Background, D_00345F60, 0x40);
        MEM_copy(D_00346010.LightDirection, D_00345FA0, 0x30);
        MEM_copy(D_00346010.LightColor, D_00345FD0, 0x30);
        MEM_copy(D_00346010.Ambient, D_00346000, 0x10);
        libc__strcpy_newlib_(D_00346010.ListIcon, D_00345F40[0]);
        libc__strcpy_newlib_(D_00346010.CopyIcon, D_00345F40[1]);
        libc__strcpy_newlib_(D_00346010.DeleteIcon, D_00345F40[2]);
        int result = func_002F18D8(Unknown18, &D_00346010, 0x3C4);
        D_00345F54 = result;
        if (result < 0) {
            SetState(1);
        }
        break;
    }
    case 39: {
        int result = func_002F1598(Unknown18);
        D_00345F54 = result;
        if (result < 0) {
            Unknown18 = -1;
            SetState(1);
        } else {
            Unknown18 = -1;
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
        sprintf(path, "%s/%s", mSourceIconPath, D_00345F40[icon]);
        Unknown38 = ASYNCFILE_load(path, 0x10);
        break;
    }
    case 41:
    case 45:
    case 49: {
        int icon = State == 45 ? 1 : (State == 49 ? 2 : 0);
        char* path = IconPath;
        sprintf(path, "/%s/%s", FileName, D_00345F40[icon]);
        int result = func_002F1428(Device, 0, path, 0x203);
        D_00345F54 = result;
        if (result < 0) {
            Unknown18 = -1;
            SetState(1);
        } else {
            Unknown18 = -1;
        }
        break;
    }
    case 42:
    case 46:
    case 50: {
        int result = func_002F18D8(Unknown18, LoadBuffer, Unknown34);
        D_00345F54 = result;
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
        int result = func_002F1598(Unknown18);
        D_00345F54 = result;
        if (result < 0) {
            Unknown18 = -1;
            SetState(1);
        } else {
            Unknown18 = -1;
        }
        break;
    }
    case 22: {
        int result = func_002F1428(Device, 0, FilePath, 0x203);
        D_00345F54 = result;
        if (result < 0) {
            Unknown18 = -1;
            SetState(1);
        } else {
            Unknown18 = -1;
        }
        break;
    }
    case 23: {
        D_00345F54 = func_002F18D8(Unknown18, TransferData, TransferSize);
        TransferData = 0;
        TransferSize = 0;
        if (D_00345F54 < 0) {
            SetState(1);
        }
        break;
    }
    case 24:
        if (Unknown18 >= 0) {
            int result = func_002F1598(Unknown18);
            D_00345F54 = result;
            if (result < 0) {
                Unknown18 = -1;
                SetState(1);
            } else {
                Unknown18 = -1;
            }
        } else {
            SetState(25);
        }
        break;
    case 28: {
        ReadFailed = 0;
        int result = func_002F1428(Device, 0, FilePath, 1);
        D_00345F54 = result;
        Unknown18 = -1;
        if (result != 0) {
            SetState(1);
        }
        break;
    }
    case 29: {
        int result = func_002F17B8(Unknown18, TransferData, TransferSize);
        D_00345F54 = result;
        if (result != 0) {
            SetState(1);
        }
        break;
    }
    case 30:
        if (Unknown18 >= 0) {
            int result = func_002F1598(Unknown18);
            D_00345F54 = result;
            if (result < 0) {
                Unknown18 = -1;
                SetState(1);
            } else {
                Unknown18 = -1;
            }
        } else {
            SetState(31);
        }
        break;
    case 54: {
        Devices[Device].Result = 0;
        int result = func_002F2180(Device, 0, FilePath);
        D_00345F54 = result;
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
        sprintf(path, "/%s/%s", FileName, D_00345F40[icon]);
        int result = func_002F2180(Device, 0, path);
        D_00345F54 = result;
        if (result < 0) {
            SetState(1);
        }
        break;
    }
    case 58: {
        char* path = IconPath;
        sprintf(path, "/%s/%s", FileName, "icon.sys");
        int result = func_002F2180(Device, 0, path);
        D_00345F54 = result;
        if (result < 0) {
            SetState(1);
        }
        break;
    }
    case 59: {
        int result = func_002F2180(Device, 0, FileName);
        D_00345F54 = result;
        if (result < 0) {
            SetState(1);
        }
        break;
    }
    case 7:
        for (Unknown28 = 0; Unknown28 < MaxFiles; Unknown28++) {
            if (HasFileName(Unknown28)) {
                sprintf(IconPath, "/%s/%s", Files[Unknown28].Name, "icon.sys");
                SetState(8);
                break;
            }
        }
        break;
    case 8: {
        int result = func_002F1428(Device, 0, IconPath, 1);
        D_00345F54 = result;
        if (result < 0) {
            Unknown18 = -1;
            SetBadFile(Unknown28);
            SetState(16);
        } else {
            Unknown18 = -1;
        }
        break;
    }
    case 10: {
        int result = func_002F17B8(Unknown18, &D_00346010, 0x3C4);
        D_00345F54 = result;
        if (result < 0) {
            SetBadFile(Unknown28);
            SetState(15);
        }
        break;
    }
    case 9: {
        int result = func_002F1598(Unknown18);
        D_00345F54 = result;
        if (result < 0) {
            SetState(16);
        } else {
            Unknown18 = -1;
        }
        break;
    }
    case 11: {
        char* path = FilePath;
        char* entry = Unknown380;
        char* name = Files[Unknown28].Name;
        sprintf(path, "/%s/%s", name, name);
        MEM_fill(entry, 0, 0x40);
        int result = func_002F1D88(Device, 0, path, 0, 1, entry);
        D_00345F54 = result;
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
        sprintf(path, "/%s/%s", Files[Unknown28].Name, D_00345F40[icon]);
        MEM_fill(entry, 0, 0x40);
        int result = func_002F1D88(Device, 0, path, 0, 1, entry);
        D_00345F54 = result;
        if (result < 0) {
            SetState(16);
        }
        break;
    }
    case 15: {
        int result = func_002F1598(Unknown18);
        D_00345F54 = result;
        if (result < 0) {
            Unknown18 = -1;
            SetState(16);
        } else {
            Unknown18 = -1;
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
        if (Unknown3C == 0) {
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
    D_00345F4C = 0;
    TransferSize = 0;
    D_00345F58 = 0;
    D_00345F50 = 0;
    Unknown3C = func_002F1C00(Device, 0, &D_00345F4C, &D_00345F50, &D_00345F58) == 0;
    return Unknown3C;
}
#endif

INCLUDE_ASM("util/bxps2memcard", IsBusy__11cPS2MemCard);
#ifdef SKIP_ASM
bool cPS2MemCard::IsBusy()
{
    if (State != 0 || Unknown3C != 0) {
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
    Unknown4C = 0;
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
        func_0017CC80(text, func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x1D0));
        return;
    }
    switch (Devices[device].Result) {
    case -2:
        func_0017CC80(text, func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x1D0));
        break;
    case 0: {
        int space = GetFreeSpace(device);
        if (space < 0) {
            space = 0;
        }
        func_0017CE38(text, func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x138), space);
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
    func_0017CCF8(TitleString, title);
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
// 99.8%, see doc/problematic_functions.md
void cPS2MemCard::Update()
{
    if (Devices[Device].Formatted == 0) {
        Unknown4C = 0;
        MEM_fill(Files, 0, 0x1C0);
    }
    if (Unknown3C != 0) {
        D_00345F54 = 0;
        if (func_002F1AC8(1, 0, &D_00345F54) == 0) {
            return;
        }
        if (D_00345F54 == -1) {
            Devices[Device].Changed = 1;
        }
        if ((D_00345F54 >= -19 && D_00345F54 <= -11) || (D_00345F54 >= -49 && D_00345F54 <= -40) ||
            (D_00345F54 >= -59 && D_00345F54 <= -50) || (D_00345F54 >= -79 && D_00345F54 <= -70)) {
            D_00345F54 = -10;
        }
        if (!IsSystemError(D_00345F54)) {
            if (D_00345F4C != 2) {
                D_00345F54 = -10002;
            } else if (D_00345F58 == 0) {
                D_00345F54 = -2;
            }
        }
        Devices[Device].Result = D_00345F54;
        Unknown3C = 0;
        Devices[Device].Unknown00 = D_00345F4C;
        Devices[Device].FreeSpace = D_00345F50;
        Devices[Device].Formatted = D_00345F58;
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
        D_00345F54 = 0;
        if (func_002F1AC8(1, 0, &D_00345F54) == 0) {
            return;
        }
        if (D_00345F54 == -1) {
            Devices[Device].Changed = 1;
        }
        if (D_00345F54 < 0) {
            if (State == 36 || (State >= 54 && State <= 59)) {
                if (D_00345F54 == -4) {
                    D_00345F54 = 0;
                }
            } else if (State >= 8 && State <= 15 && D_00345F54 != -1 && !IsSystemError(D_00345F54)) {
                SetBrokenFile(Unknown28);
                SetState(16);
                return;
            }
            if (D_00345F54 < 0) {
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
        D_00345F54 = 0;
        if (func_002F1AC8(1, 0, &D_00345F54) == 0) {
            return;
        }
        if (D_00345F54 == -1) {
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
        Unknown4C = D_00345F54;
        if (Unknown4C > MaxFiles) {
            Unknown4C = MaxFiles;
        }
        MEM_fill(Files, 0, 0x1C0);
        for (int i = 0; i < MaxFiles; i++) {
            unsigned char digit = i + '1';
            for (int j = 0; j < Unknown4C; j++) {
                int length = func_002FD260(DirEntries[j].Name);
                if (length != 0 && static_cast<unsigned char>(DirEntries[j].Name[length - 1]) == digit) {
                    libc__strcpy_newlib_(Files[i].Name, DirEntries[j].Name);
                    break;
                }
            }
        }
        D_00345F54 = 0;
        SetState(7);
        return;
    case 8:
        Unknown18 = D_00345F54;
        SetState(10);
        return;
    case 10:
        ShiftJISToAscii(this, Files[Unknown28].Title, reinterpret_cast<const short*>(D_00346010.Title));
        SetState(9);
        return;
    case 9:
        SetState(11);
        return;
    case 11:
        if (FileSize != SaveDataSize) {
            SetBrokenFile(Unknown28);
            SetState(16);
        }
        SetState(12);
        return;
    case 12:
    case 13:
    case 14: {
        int icon = State == 13 ? 1 : (State == 14 ? 2 : 0);
        if (FileSize != D_003A49E0[icon]) {
            SetBadFile(Unknown28);
            SetState(16);
            return;
        }
    }
        // fall through: the next file
    case 15:
    case 16:
        while (++Unknown28 < MaxFiles) {
            if (HasFileName(Unknown28)) {
                sprintf(IconPath, "/%s/%s", Files[Unknown28].Name, "icon.sys");
                SetState(8);
                return;
            }
        }
        // fall through: no more files
    case 7:
        DisableFullSlots();
        break;
    case 35:
        if (D_00345F54 != 1) {
            ClearDirEntry();
        }
        D_00345F54 = 0;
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
        if (ASYNCFILE_getstatus(Unknown38) != 1) {
            return;
        }
        LoadBuffer = 0;
        Unknown34 = 0;
        ASYNCFILE_release(Unknown38, &LoadBuffer, &Unknown34);
        SetState(State + 1);
        return;
    case 22:
    case 28:
    case 37:
    case 41:
    case 45:
    case 49:
        Unknown18 = D_00345F54;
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
        if (D_00345F54 != TransferSize) {
            D_00345F54 = -10001;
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
        func_0017CCB8(buffer, "");
    } else if (!IsAvailable()) {
        func_0017CC80(buffer, func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x15F));
    } else if (!IsFormatted()) {
        func_0017CC80(buffer, func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x1CF));
    } else if (Files[slot].Broken) {
        func_0017CC80(buffer, func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x148));
    } else if (Files[slot].Unknown04) {
        func_0017CC80(buffer, func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x148));
    } else if (Files[slot].Disabled) {
        func_0017CC80(buffer, func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x18B));
    } else if (!HasFileName(slot)) {
        func_0017CC80(buffer, func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0x15F));
    } else {
        func_0017CCB8(buffer, Files[slot].Title);
    }
    buffer[32] = 0;
    func_0017CC80(title, buffer);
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
    if (Unknown3C) {
        D_00345F54 = 0;
        func_002F1AC8(0, 0, &D_00345F54);
        if (D_00345F54 == -1) {
            Devices[Device].Changed = 1;
        }
    }
    Unknown3C = 0;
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
            func_0017CC80(name, func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0xEB1));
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
#ifdef SKIP_ASM
cMemCard::~cMemCard()
{
}
#endif

INCLUDE_ASM("util/bxps2memcard", __tf8cMemCard);

INCLUDE_RODATA("util/bxps2memcard", _vt$8cMemCard);

// The icon files' sizes.
extern const int D_003A49E0[4] = {
    0x1F788, 0, 0, 0,
};

INCLUDE_RODATA("util/bxps2memcard", D_003A49F0);

INCLUDE_ASM("util/bxps2memcard", func_00240160);

// The unit's initialised data. It follows the functions: GCC names the static initialiser after the first global
// that a file defines, and retail's is named after a function.
extern char D_003A4290[];
// The icon file names: list, copy and delete.
char* D_00345F40[3] = { D_003A4290, D_003A4290, D_003A4290 };
int D_00345F4C = 0;
int D_00345F50 = 0;
int D_00345F54 = 0;
int D_00345F58 = 0;
// The icon's background colours, light directions, light colours and ambient light.
int D_00345F60[4][4] = {
    { 128, 0, 0, 0 },
    { 0, 128, 0, 0 },
    { 0, 0, 128, 0 },
    { 128, 128, 128, 0 }
};
float D_00345FA0[3][4] = {
    { 0.5f, 0.5f, 0.5f, 0.0f },
    { 0.0f, -0.4f, -0.1f, 0.0f },
    { -0.5f, -0.5f, 0.5f, 0.0f }
};
float D_00345FD0[3][4] = {
    { 0.48f, 0.48f, 0.03f, 0.0f },
    { 0.5f, 0.33f, 0.2f, 0.0f },
    { 0.14f, 0.14f, 0.38f, 0.0f }
};
float D_00346000[4] = { 0.5f, 0.5f, 0.5f, 0.0f };
tMemCardIconSys D_00346010 = { { 0 } };
