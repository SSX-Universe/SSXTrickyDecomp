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
    /* 0x004 */ unsigned short Type; // SSX 3's name
    /* 0x006 */ unsigned short LineFeed;
    /* 0x008 */ unsigned int Unknown008; // SSX 3 calls it unknown, too
    /* 0x00C */ unsigned int Transparency;
    /* 0x010 */ int Background[4][4];
    /* 0x050 */ float LightDirection[3][4];
    /* 0x080 */ float LightColor[3][4];
    /* 0x0B0 */ float Ambient[4];
    /* 0x0C0 */ unsigned short Title[34];
    /* 0x104 */ char ListIcon[0x40];
    /* 0x144 */ char CopyIcon[0x40];
    /* 0x184 */ char DeleteIcon[0x40];
    /* 0x1C4 */ char Unknown1C4[0x200]; // SSX 3 calls it unknown, too
};
// Descriptive names, from here to the end of the declarations, as SSX 3 has them.
extern tMemCardIconSys gMemCardIconSys;
char* kMemCardIconFiles[3] = { "ssx1.ico", "ssx1.ico", "ssx1.ico" }; // for the list, for copying and for deleting
extern int kMemCardIconBgColour[4][4];
extern float kMemCardIconLightDir[3][4];
extern float kMemCardIconLightColour[3][4];
extern float kMemCardIconAmbient[4];

// Descriptive names.
#ifdef SKIP_ASM
static const int kSaveFileSizes[4] = { 0x1F788, 0, 0, 0 }; // the icon files' sizes
static const char kIconSysName[] = "icon.sys"; // the file with the save's title and icons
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
    TitleLineFeed = 22;
    Device = 0;
    gMcInfoType = 0;
    gMcInfoFree = 0;
    gLastMcSyncResult = 0;
    State = kMC_Idle;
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
    MEM_fill(FileName, 0, sizeof(FileName));
    MEM_fill(FilePath, 0, sizeof(FilePath));
    MEM_fill(IconPath, 0, sizeof(IconPath));
    MEM_fill(DirName, 0, sizeof(DirName));
    for (int i = 0; i < 2; i++) {
        Devices[i].Type = 0;
        Devices[i].FreeSpace = 0;
        Devices[i].Result = 0;
        Devices[i].Formatted = 0;
        Devices[i].Changed = 0;
    }
    MEM_fill(&SaveEntry, 0, sizeof(SaveEntry));
    MEM_fill(Files, 0, sizeof(Files));
    MEM_fill(DirEntries, 0, sizeof(DirEntries));
    MEM_fill(mSourceIconPath, 0, sizeof(mSourceIconPath));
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
    SetState(kMC_StartGetDir);
}
#endif

INCLUDE_ASM("util/bxps2memcard", StartGetSaveDir__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::StartGetSaveDir()
{
    MEM_fill(DirEntries, 0, sizeof(DirEntries));
    gLastMcSyncResult = sceMcGetDir(Device, 0, DirName, 0, 4, DirEntries);
    if (gLastMcSyncResult < 0) {
        SetState(kMC_Error);
    } else {
        SetState(kMC_WaitForDir);
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", GetNumFiles__11cPS2MemCard);
#ifdef SKIP_ASM
int cPS2MemCard::GetNumFiles()
{
    int count = 0;
    for (int i = 0; i < MaxFiles; i++) {
        if (libc__strlen(Files[i].Name)) {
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
    SetState(kMC_StartFindSlot);
}
#endif

INCLUDE_ASM("util/bxps2memcard", StartDeleteLookup__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::StartDeleteLookup()
{
    libc__strcpy_newlib_(FileName, Files[DeleteSlot].Name);
    sprintf(FilePath, "/%s/%s", FileName, FileName);
    gLastMcSyncResult = sceMcGetDir(Device, 0, FilePath, 0, 1, &SaveEntry);
    if (gLastMcSyncResult < 0) {
        SetState(kMC_Error);
    } else {
        SetState(kMC_WaitForFindSlot);
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", Format__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::Format()
{
    SetState(kMC_StartFormat);
}
#endif

INCLUDE_ASM("util/bxps2memcard", StartFormat__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::StartFormat()
{
    gLastMcSyncResult = sceMcFormat(Device, 0);
    if (gLastMcSyncResult < 0) {
        SetState(kMC_Error);
    } else {
        SetState(kMC_WaitForFormat);
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", DeleteFileSlot__11cPS2MemCardi);
#ifdef SKIP_ASM
void cPS2MemCard::DeleteFileSlot(int slot)
{
    DeleteSlot = slot;
    SetState(kMC_StartDelete);
}
#endif

INCLUDE_ASM("util/bxps2memcard", GetDataSize__11cPS2MemCard);
#ifdef SKIP_ASM
int cPS2MemCard::GetDataSize()
{
    return SaveEntry.Size;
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
    SetState(kMC_DeleteSaveData);
}
#endif

INCLUDE_ASM("util/bxps2memcard", CheckDevice__11cPS2MemCardi);
#ifdef SKIP_ASM
void cPS2MemCard::CheckDevice(int device)
{
    Device = device;
    SetState(kMC_GetInfo);
}
#endif

INCLUDE_ASM("util/bxps2memcard", ClearCardChanged__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::ClearCardChanged()
{
    Devices[Device].Changed = 0;
    if (Devices[Device].Result == sceMcResChangedCard) {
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
    SetState(kMC_StartCreate);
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
    SetState(kMC_StartWrite);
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
    SetState(kMC_Write);
}
#endif

INCLUDE_ASM("util/bxps2memcard", IsWriteWaiting__11cPS2MemCard);
#ifdef SKIP_ASM
int cPS2MemCard::IsWriteWaiting()
{
    return State == kMC_WriteWaiting;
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
    SetState(kMC_CloseWrite);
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
    SetState(kMC_StartRead);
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
    SetState(kMC_Read);
}
#endif

INCLUDE_ASM("util/bxps2memcard", IsReadWaiting__11cPS2MemCard);
#ifdef SKIP_ASM
int cPS2MemCard::IsReadWaiting()
{
    return State == kMC_ReadWaiting;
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
    SetState(kMC_CloseRead);
}
#endif

INCLUDE_ASM("util/bxps2memcard", SetState__11cPS2MemCardi);
#ifdef SKIP_ASM
// Descriptive name: starts a call of the memory card library and keeps its answer; if it refuses, goes to another state.
#define START_CARD_CALL(call, lastResult, refusedState) \
    {                                                   \
        int result = call;                              \
        lastResult = result;                            \
        if (result < 0) {                               \
            SetState(refusedState);                     \
        }                                               \
    }

// Descriptive name: the same for a call that opens or closes a file, after which there is no handle for now.
#define START_CARD_FILE_CALL(call, lastResult, handle, refusedState) \
    {                                                                \
        int result = call;                                           \
        lastResult = result;                                         \
        if (result < 0) {                                            \
            handle = -1;                                             \
            SetState(refusedState);                                  \
        } else {                                                     \
            handle = -1;                                             \
        }                                                            \
    }

// Starts what the state is for. If the library refuses at once, the next state is kMC_Error, or kMC_NextFile while the saves
// are looked at.
void cPS2MemCard::SetState(int state)
{
    State = state;
    switch (state) {
    case kMC_Error: {
        Devices[Device].Result = gLastMcSyncResult;
        if (LoadBuffer) {
            REAL__MEM_free(LoadBuffer);
            LoadBuffer = 0;
        }
        if (FileHandle >= 0) {
            int result = sceMcClose(FileHandle);
            gLastMcSyncResult = result;
            if (result >= 0) {
                SetState(kMC_CloseAfterError);
            }
            FileHandle = -1;
        }
        TransferData = 0;
        DeleteSlot = -1;
        TransferSize = 0;
        break;
    }
    case kMC_GetInfo:
        StartGetInfo();
        break;
    case kMC_MakeDir:
        WriteFailed = 0;
        START_CARD_CALL(sceMcMkdir(Device, 0, FilePath), gLastMcSyncResult, kMC_Error);
        break;
    case kMC_CreateIconSys: {
        char* path = IconPath;
        sprintf(path, "%s/%s", FilePath, kIconSysName);
        int result = sceMcOpen(Device, 0, path, SCE_RDWR | SCE_CREAT);
        gLastMcSyncResult = result;
        FileHandle = -1;
        if (result < 0) {
            SetState(kMC_Error);
        }
        break;
    }
    case kMC_WriteIconSys: {
        char* title = TitleString;
        MEM_fill(&gMemCardIconSys, 0, sizeof(gMemCardIconSys));
        strcpy(gMemCardIconSys.Head, "PS2D");
        AsciiToShiftJIS(this, gMemCardIconSys.Title, title);
        if (TitleLineFeed > 0) {
            gMemCardIconSys.LineFeed = TitleLineFeed;
        } else {
            gMemCardIconSys.LineFeed = libc__strlen(title) * 2;
        }
        gMemCardIconSys.Transparency = 0x60;
        MEM_copy(gMemCardIconSys.Background, kMemCardIconBgColour, sizeof(kMemCardIconBgColour));
        MEM_copy(gMemCardIconSys.LightDirection, kMemCardIconLightDir, sizeof(kMemCardIconLightDir));
        MEM_copy(gMemCardIconSys.LightColor, kMemCardIconLightColour, sizeof(kMemCardIconLightColour));
        MEM_copy(gMemCardIconSys.Ambient, kMemCardIconAmbient, sizeof(kMemCardIconAmbient));
        libc__strcpy_newlib_(gMemCardIconSys.ListIcon, kMemCardIconFiles[0]);
        libc__strcpy_newlib_(gMemCardIconSys.CopyIcon, kMemCardIconFiles[1]);
        libc__strcpy_newlib_(gMemCardIconSys.DeleteIcon, kMemCardIconFiles[2]);
        START_CARD_CALL(sceMcWrite(FileHandle, &gMemCardIconSys, sizeof(gMemCardIconSys)), gLastMcSyncResult, kMC_Error);
        break;
    }
    case kMC_CloseNewIconSys:
        START_CARD_FILE_CALL(sceMcClose(FileHandle), gLastMcSyncResult, FileHandle, kMC_Error);
        break;
    case kMC_LoadListIcon:
    case kMC_LoadCopyIcon:
    case kMC_LoadDeleteIcon: {
        char path[64];
        if (LoadBuffer) {
            REAL__MEM_free(LoadBuffer);
            LoadBuffer = 0;
        }
        int icon = State == kMC_LoadCopyIcon ? 1 : (State == kMC_LoadDeleteIcon ? 2 : 0);
        sprintf(path, "%s/%s", mSourceIconPath, kMemCardIconFiles[icon]);
        LoadHandle = ASYNCFILE_load(path, MEMF_FROMTOP);
        break;
    }
    case kMC_CreateListIcon:
    case kMC_CreateCopyIcon:
    case kMC_CreateDeleteIcon: {
        int icon = State == kMC_CreateCopyIcon ? 1 : (State == kMC_CreateDeleteIcon ? 2 : 0);
        char* path = IconPath;
        sprintf(path, "/%s/%s", FileName, kMemCardIconFiles[icon]);
        START_CARD_FILE_CALL(sceMcOpen(Device, 0, path, SCE_RDWR | SCE_CREAT), gLastMcSyncResult, FileHandle, kMC_Error);
        break;
    }
    case kMC_WriteListIcon:
    case kMC_WriteCopyIcon:
    case kMC_WriteDeleteIcon:
        START_CARD_CALL(sceMcWrite(FileHandle, LoadBuffer, LoadSize), gLastMcSyncResult, kMC_Error);
        break;
    case kMC_CloseListIcon:
    case kMC_CloseCopyIcon:
    case kMC_CloseDeleteIcon: {
        if (LoadBuffer) {
            REAL__MEM_free(LoadBuffer);
            LoadBuffer = 0;
        }
        START_CARD_FILE_CALL(sceMcClose(FileHandle), gLastMcSyncResult, FileHandle, kMC_Error);
        break;
    }
    case kMC_OpenForWrite:
        START_CARD_FILE_CALL(sceMcOpen(Device, 0, FilePath, SCE_RDWR | SCE_CREAT), gLastMcSyncResult, FileHandle, kMC_Error);
        break;
    case kMC_Write: {
        gLastMcSyncResult = sceMcWrite(FileHandle, TransferData, TransferSize);
        TransferData = 0;
        TransferSize = 0;
        if (gLastMcSyncResult < 0) {
            SetState(kMC_Error);
        }
        break;
    }
    case kMC_CloseWrite:
        if (FileHandle >= 0) {
            START_CARD_FILE_CALL(sceMcClose(FileHandle), gLastMcSyncResult, FileHandle, kMC_Error);
        } else {
            SetState(kMC_WriteDone);
        }
        break;
    case kMC_OpenForRead: {
        ReadFailed = 0;
        int result = sceMcOpen(Device, 0, FilePath, SCE_RDONLY);
        gLastMcSyncResult = result;
        FileHandle = -1;
        if (result != 0) {
            SetState(kMC_Error);
        }
        break;
    }
    case kMC_Read: {
        int result = sceMcRead(FileHandle, TransferData, TransferSize);
        gLastMcSyncResult = result;
        if (result != 0) {
            SetState(kMC_Error);
        }
        break;
    }
    case kMC_CloseRead:
        if (FileHandle >= 0) {
            START_CARD_FILE_CALL(sceMcClose(FileHandle), gLastMcSyncResult, FileHandle, kMC_Error);
        } else {
            SetState(kMC_ReadDone);
        }
        break;
    case kMC_DeleteSaveData:
        Devices[Device].Result = 0;
        START_CARD_CALL(sceMcDelete(Device, 0, FilePath), gLastMcSyncResult, kMC_Error);
        break;
    case kMC_DeleteListIcon:
    case kMC_DeleteCopyIcon:
    case kMC_DeleteDeleteIcon: {
        int icon = State == kMC_DeleteCopyIcon ? 1 : (State == kMC_DeleteDeleteIcon ? 2 : 0);
        char* path = IconPath;
        sprintf(path, "/%s/%s", FileName, kMemCardIconFiles[icon]);
        START_CARD_CALL(sceMcDelete(Device, 0, path), gLastMcSyncResult, kMC_Error);
        break;
    }
    case kMC_DeleteIconSys: {
        char* path = IconPath;
        sprintf(path, "/%s/%s", FileName, kIconSysName);
        START_CARD_CALL(sceMcDelete(Device, 0, path), gLastMcSyncResult, kMC_Error);
        break;
    }
    case kMC_DeleteDir:
        START_CARD_CALL(sceMcDelete(Device, 0, FileName), gLastMcSyncResult, kMC_Error);
        break;
    case kMC_CheckFiles:
        for (FileSlot = 0; FileSlot < MaxFiles; FileSlot++) {
            if (HasFileName(FileSlot)) {
                sprintf(IconPath, "/%s/%s", Files[FileSlot].Name, kIconSysName);
                SetState(kMC_OpenIconSys);
                break;
            }
        }
        break;
    case kMC_OpenIconSys: {
        int result = sceMcOpen(Device, 0, IconPath, SCE_RDONLY);
        gLastMcSyncResult = result;
        if (result < 0) {
            FileHandle = -1;
            SetBadFile(FileSlot);
            SetState(kMC_NextFile);
        } else {
            FileHandle = -1;
        }
        break;
    }
    case kMC_ReadIconSys: {
        int result = sceMcRead(FileHandle, &gMemCardIconSys, sizeof(gMemCardIconSys));
        gLastMcSyncResult = result;
        if (result < 0) {
            SetBadFile(FileSlot);
            SetState(kMC_CloseBadIconSys);
        }
        break;
    }
    case kMC_CloseIconSys: {
        int result = sceMcClose(FileHandle);
        gLastMcSyncResult = result;
        if (result < 0) {
            SetState(kMC_NextFile);
        } else {
            FileHandle = -1;
        }
        break;
    }
    case kMC_FindSaveData: {
        char* path = FilePath;
        tMemCardDirEntry* entry = &SaveEntry;
        char* name = Files[FileSlot].Name;
        sprintf(path, "/%s/%s", name, name);
        MEM_fill(entry, 0, sizeof(*entry));
        START_CARD_CALL(sceMcGetDir(Device, 0, path, 0, 1, entry), gLastMcSyncResult, kMC_NextFile);
        break;
    }
    case kMC_FindListIcon:
    case kMC_FindCopyIcon:
    case kMC_FindDeleteIcon: {
        int icon = State == kMC_FindCopyIcon ? 1 : (State == kMC_FindDeleteIcon ? 2 : 0);
        char* path = IconPath;
        tMemCardDirEntry* entry = &SaveEntry;
        sprintf(path, "/%s/%s", Files[FileSlot].Name, kMemCardIconFiles[icon]);
        MEM_fill(entry, 0, sizeof(*entry));
        START_CARD_CALL(sceMcGetDir(Device, 0, path, 0, 1, entry), gLastMcSyncResult, kMC_NextFile);
        break;
    }
    case kMC_CloseBadIconSys:
        START_CARD_FILE_CALL(sceMcClose(FileHandle), gLastMcSyncResult, FileHandle, kMC_NextFile);
        break;
    case kMC_CloseAfterError:
    case kMC_WaitForInfo:
    case kMC_WaitForDir:
    case kMC_NextFile:
    case kMC_WaitForFormat:
    case kMC_StartWrite:
    case kMC_WriteDone:
    case kMC_StartRead:
    case kMC_ReadDone:
    case kMC_WaitForFindSlot:
    case kMC_WriteWaiting:
    case kMC_ReadWaiting:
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
    InfoPending = sceMcGetInfo(Device, 0, &gMcInfoType, &gMcInfoFree, &gMcInfoFormat) == 0;
    return InfoPending;
}
#endif

INCLUDE_ASM("util/bxps2memcard", IsBusy__11cPS2MemCard);
#ifdef SKIP_ASM
bool cPS2MemCard::IsBusy()
{
    if (State != kMC_Idle || InfoPending) {
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("util/bxps2memcard", DidFormatFail__11cPS2MemCard);
#ifdef SKIP_ASM
// The numbers without a name here and below are results of the memory card library whose meaning the game doesn't show.
bool cPS2MemCard::DidFormatFail()
{
    switch (Devices[Device].Result) {
    case kMCResult_WrongCardType:
    case kMCResult_ReadIncomplete:
    case kMCResult_SystemError:
    case -9:
    case -8:
    case -3:
    case sceMcResChangedCard:
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("util/bxps2memcard", GetResult__11cPS2MemCardi);
#ifdef SKIP_ASM
// What the library last answered for a card, with kMCResult_SystemError for everything the game doesn't tell apart.
int cPS2MemCard::GetResult(int device)
{
    switch (Devices[device].Result) {
    case -7 ... 0:
    case kMCResult_WrongCardType:
    case kMCResult_ReadIncomplete:
        return Devices[device].Result;
    case -10 ... -8:
    default:
        return kMCResult_SystemError;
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
    Devices[Device].Type = 0;
    Devices[Device].FreeSpace = 0;
}
#endif

INCLUDE_ASM("util/bxps2memcard", ClearFiles__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::ClearFiles()
{
    NumDirEntries = 0;
    MEM_fill(&SaveEntry, 0, sizeof(SaveEntry));
    MEM_fill(Files, 0, sizeof(Files));
    MEM_fill(DirEntries, 0, sizeof(DirEntries));
    ClearDirEntry();
}
#endif

INCLUDE_ASM("util/bxps2memcard", ClearDirEntry__11cPS2MemCard);
#ifdef SKIP_ASM
void cPS2MemCard::ClearDirEntry()
{
    MEM_fill(&SaveEntry, 0, sizeof(SaveEntry));
}
#endif

INCLUDE_ASM("util/bxps2memcard", IsInvalid__11cPS2MemCardi);
#ifdef SKIP_ASM
bool cPS2MemCard::IsInvalid(int device)
{
    return Devices[device].Result == kMCResult_WrongCardType;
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
    case kMCResult_ReadIncomplete:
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
        copyText(text, LOCALE_getstr(cAppMan::TheAppMan->TextTable, kOVUnFormatted));
        return;
    }
    switch (Devices[device].Result) {
    case sceMcResNoFormat:
        copyText(text, LOCALE_getstr(cAppMan::TheAppMan->TextTable, kOVUnFormatted));
        break;
    case 0: {
        int space = GetFreeSpace(device);
        if (space < 0) {
            space = 0;
        }
        formatText(text, LOCALE_getstr(cAppMan::TheAppMan->TextTable, kMemFree), space);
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
    return libc__strlen(Files[slot].Name) != 0;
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
    Files[slot].Bad = true;
}
#endif

INCLUDE_ASM("util/bxps2memcard", IsFileSlotBroken__11cPS2MemCardi);
#ifdef SKIP_ASM
bool cPS2MemCard::IsFileSlotBroken(int slot)
{
    if (Files[slot].Bad || Files[slot].Broken) {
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
// Waits for the library to finish what the state started, then goes to the next one.
void cPS2MemCard::Update()
{
    if (Devices[Device].Formatted == 0) {
        NumDirEntries = 0;
        MEM_fill(Files, 0, sizeof(Files));
    }
    // The answer about the card itself.
    if (InfoPending) {
        gLastMcSyncResult = 0;
        if (sceMcSync(1, 0, &gLastMcSyncResult) == 0) {
            return;
        }
        if (gLastMcSyncResult == sceMcResChangedCard) {
            Devices[Device].Changed = 1;
        }
        // The library's errors of the card's hardware.
        if ((gLastMcSyncResult >= -19 && gLastMcSyncResult <= -11) ||
            (gLastMcSyncResult >= -49 && gLastMcSyncResult <= -40) ||
            (gLastMcSyncResult >= -59 && gLastMcSyncResult <= -50) ||
            (gLastMcSyncResult >= -79 && gLastMcSyncResult <= -70)) {
            gLastMcSyncResult = kMCResult_SystemError;
        }
        if (!IsSystemError(gLastMcSyncResult)) {
            if (gMcInfoType != sceMcTypePS2) {
                gLastMcSyncResult = kMCResult_WrongCardType;
            } else if (gMcInfoFormat == 0) {
                gLastMcSyncResult = sceMcResNoFormat;
            }
        }
        Devices[Device].Result = gLastMcSyncResult;
        InfoPending = false;
        Devices[Device].Type = gMcInfoType;
        Devices[Device].FreeSpace = gMcInfoFree;
        Devices[Device].Formatted = gMcInfoFormat;
    }
    // The states that wait for a call. An error ends the work, but a save that can't be read only counts as broken.
    switch (State) {
    case kMC_CloseAfterError:
    case kMC_WaitForDir:
    case kMC_OpenIconSys ... kMC_CloseBadIconSys:
    case kMC_WaitForFormat:
    case kMC_OpenForWrite ... kMC_CloseWrite:
    case kMC_OpenForRead ... kMC_CloseRead:
    case kMC_WaitForFindSlot ... kMC_CloseNewIconSys:
    case kMC_CreateListIcon ... kMC_CloseListIcon:
    case kMC_CreateCopyIcon ... kMC_CloseCopyIcon:
    case kMC_CreateDeleteIcon ... kMC_CloseDeleteIcon:
    case kMC_DeleteSaveData ... kMC_DeleteDir:
        gLastMcSyncResult = 0;
        if (sceMcSync(1, 0, &gLastMcSyncResult) == 0) {
            return;
        }
        if (gLastMcSyncResult == sceMcResChangedCard) {
            Devices[Device].Changed = 1;
        }
        if (gLastMcSyncResult < 0) {
            if (State == kMC_MakeDir || (State >= kMC_DeleteSaveData && State <= kMC_DeleteDir)) {
                if (gLastMcSyncResult == sceMcResNoEntry) {
                    gLastMcSyncResult = 0;
                }
            } else if (State >= kMC_OpenIconSys && State <= kMC_CloseBadIconSys &&
                       gLastMcSyncResult != sceMcResChangedCard && !IsSystemError(gLastMcSyncResult)) {
                SetBrokenFile(FileSlot);
                SetState(kMC_NextFile);
                return;
            }
            if (gLastMcSyncResult < 0) {
                if (State == kMC_WaitForFindSlot || State == kMC_CheckFiles) {
                    ClearDirEntry();
                }
                if (State == kMC_WaitForDir) {
                    ClearFiles();
                }
                if (State == kMC_StartDelete) {
                    DeleteSlot = -1;
                }
                SetState(kMC_Error);
                return;
            }
        }
        Devices[Device].Result = 0;
        break;
    }
    if (ReadFailed != 0) {
        ReadFailed = 0;
        SetState(kMC_CloseRead);
        return;
    }
    if (WriteFailed != 0) {
        WriteFailed = 0;
        SetState(kMC_CloseWrite);
        return;
    }
    // Go on to the next state. What breaks out of the switch is done and becomes kMC_Idle.
    switch (State) {
    case kMC_Idle:
    case kMC_Error:
        break;
    case kMC_CloseAfterError:
        gLastMcSyncResult = 0;
        if (sceMcSync(1, 0, &gLastMcSyncResult) == 0) {
            return;
        }
        if (gLastMcSyncResult == sceMcResChangedCard) {
            Devices[Device].Changed = 1;
        }
        break;
    case kMC_GetInfo:
        SetState(kMC_WaitForInfo);
        break;
    case kMC_StartGetDir:
        if (!DidErrorOccur()) {
            StartGetSaveDir();
            return;
        }
        break;
    case kMC_StartFindSlot:
        if (!DidErrorOccur()) {
            StartDeleteLookup();
            return;
        }
        break;
    case kMC_WaitForDir:
        NumDirEntries = gLastMcSyncResult;
        if (NumDirEntries > MaxFiles) {
            NumDirEntries = MaxFiles;
        }
        MEM_fill(Files, 0, sizeof(Files));
        // A save's name ends in the number of its place.
        for (int i = 0; i < MaxFiles; i++) {
            unsigned char digit = i + '1';
            for (int j = 0; j < NumDirEntries; j++) {
                int length = libc__strlen(DirEntries[j].Name);
                if (length != 0 && static_cast<unsigned char>(DirEntries[j].Name[length - 1]) == digit) {
                    libc__strcpy_newlib_(Files[i].Name, DirEntries[j].Name);
                    break;
                }
            }
        }
        gLastMcSyncResult = 0;
        SetState(kMC_CheckFiles);
        return;
    case kMC_OpenIconSys:
        FileHandle = gLastMcSyncResult;
        SetState(kMC_ReadIconSys);
        return;
    case kMC_ReadIconSys:
        ShiftJISToAscii(this, Files[FileSlot].Title, reinterpret_cast<const short*>(gMemCardIconSys.Title));
        SetState(kMC_CloseIconSys);
        return;
    case kMC_CloseIconSys:
        SetState(kMC_FindSaveData);
        return;
    case kMC_FindSaveData:
        if (SaveEntry.Size != SaveDataSize) {
            SetBrokenFile(FileSlot);
            SetState(kMC_NextFile);
        }
        // Also for a broken save: nothing returns above.
        SetState(kMC_FindListIcon);
        return;
    case kMC_FindListIcon:
    case kMC_FindCopyIcon:
    case kMC_FindDeleteIcon: {
        int icon = State == kMC_FindCopyIcon ? 1 : (State == kMC_FindDeleteIcon ? 2 : 0);
        if (SaveEntry.Size != kSaveFileSizes[icon]) {
            SetBadFile(FileSlot);
            SetState(kMC_NextFile);
            return;
        }
    }
        // fall through: the next file
    case kMC_CloseBadIconSys:
    case kMC_NextFile:
        while (++FileSlot < MaxFiles) {
            if (HasFileName(FileSlot)) {
                sprintf(IconPath, "/%s/%s", Files[FileSlot].Name, kIconSysName);
                SetState(kMC_OpenIconSys);
                return;
            }
        }
        // fall through: no more files
    case kMC_CheckFiles:
        DisableFullSlots();
        break;
    case kMC_WaitForFindSlot:
        if (gLastMcSyncResult != 1) {
            ClearDirEntry();
        }
        gLastMcSyncResult = 0;
        break;
    case kMC_StartFormat:
        if (Devices[Device].Formatted == 0) {
            StartFormat();
            return;
        }
        break;
    case kMC_StartDelete:
        if (!DidErrorOccur()) {
            StartDeleteIcon();
            return;
        }
        break;
    case kMC_LoadListIcon:
    case kMC_LoadCopyIcon:
    case kMC_LoadDeleteIcon:
        if (ASYNCFILE_getstatus(LoadHandle) != kAsyncFile_Done) {
            return;
        }
        LoadBuffer = 0;
        LoadSize = 0;
        ASYNCFILE_release(LoadHandle, &LoadBuffer, &LoadSize);
        SetState(State + 1);
        return;
    case kMC_OpenForWrite:
    case kMC_OpenForRead:
    case kMC_CreateIconSys:
    case kMC_CreateListIcon:
    case kMC_CreateCopyIcon:
    case kMC_CreateDeleteIcon:
        FileHandle = gLastMcSyncResult;
        SetState(State + 1);
        return;
    case kMC_StartCreate:
        if (!DidErrorOccur()) {
            SetState(kMC_MakeDir);
            return;
        }
        break;
    case kMC_MakeDir:
    case kMC_WriteIconSys:
    case kMC_CloseNewIconSys:
    case kMC_WriteListIcon:
    case kMC_WriteCopyIcon:
    case kMC_WriteDeleteIcon:
        SetState(State + 1);
        return;
    case kMC_StartRead:
        if (!DidErrorOccur()) {
            SetState(kMC_OpenForRead);
            return;
        }
        break;
    case kMC_DeleteSaveData:
        SetState(State + 1);
        return;
    case kMC_DeleteListIcon:
        SetState(kMC_DeleteIconSys);
        return;
    case kMC_DeleteCopyIcon:
        SetState(kMC_DeleteIconSys);
        return;
    case kMC_DeleteDeleteIcon:
    case kMC_DeleteIconSys:
        SetState(State + 1);
        return;
    case kMC_StartWrite:
        if (!DidErrorOccur()) {
            SetState(kMC_OpenForWrite);
            return;
        }
        break;
    case kMC_Write:
        SetState(kMC_WriteWaiting);
        return;
    case kMC_Read:
        if (gLastMcSyncResult != TransferSize) {
            gLastMcSyncResult = kMCResult_ReadIncomplete;
            SetState(kMC_Error);
            return;
        }
        SetState(kMC_ReadWaiting);
        return;
    case kMC_WriteDone:
        Files[DeleteSlot].Bad = false;
        Files[DeleteSlot].Broken = false;
        Files[DeleteSlot].Disabled = false;
        libc__strcpy_newlib_(Files[DeleteSlot].Name, FileName);
        libc__strcpy_newlib_(Files[DeleteSlot].Title, TitleString);
        break;
    case kMC_WriteWaiting:
    case kMC_ReadWaiting:
        return;
    case kMC_DeleteDir:
        break;
    }
    if (GetResult(Device) == kMCResult_SystemError || GetResult(Device) == sceMcResChangedCard) {
        ClearDeviceInfo();
    }
    if (GetResult(Device) == kMCResult_SystemError || GetResult(Device) == sceMcResNoFormat) {
        ClearFiles();
    }
    if (State != kMC_Idle) {
        SetState(kMC_Idle);
    }
}
#endif

INCLUDE_ASM("util/bxps2memcard", GetTitleString__11cPS2MemCardiPUs);
#ifdef SKIP_ASM
void cPS2MemCard::GetTitleString(int slot, unsigned short* title)
{
    unsigned short buffer[64];
    if (State >= kMC_StartGetDir && State <= kMC_NextFile) {
        widenText(buffer, "");
    } else if (!IsAvailable()) {
        copyText(buffer, LOCALE_getstr(cAppMan::TheAppMan->TextTable, kOVEmpty));
    } else if (!IsFormatted()) {
        copyText(buffer, LOCALE_getstr(cAppMan::TheAppMan->TextTable, kOVUnAvailable));
    } else if (Files[slot].Broken) {
        copyText(buffer, LOCALE_getstr(cAppMan::TheAppMan->TextTable, kOVBrokenData));
    } else if (Files[slot].Bad) {
        copyText(buffer, LOCALE_getstr(cAppMan::TheAppMan->TextTable, kOVBrokenData));
    } else if (Files[slot].Disabled) {
        copyText(buffer, LOCALE_getstr(cAppMan::TheAppMan->TextTable, kOVNoFreeSpace));
    } else if (!HasFileName(slot)) {
        copyText(buffer, LOCALE_getstr(cAppMan::TheAppMan->TextTable, kOVEmpty));
    } else {
        widenText(buffer, Files[slot].Title);
    }
    buffer[32] = 0;
    copyText(title, buffer);
}
#endif

INCLUDE_ASM("util/bxps2memcard", DisableFullSlots__11cPS2MemCard);
#ifdef SKIP_ASM
// Marks the empty places that the card has no room for.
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
        sceMcSync(0, 0, &gLastMcSyncResult);
        if (gLastMcSyncResult == sceMcResChangedCard) {
            Devices[Device].Changed = 1;
        }
    }
    InfoPending = false;
    Device = 0;
    Devices[0].Type = 0;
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
            copyText(name, LOCALE_getstr(cAppMan::TheAppMan->TextTable, kOVMemDeviceTitle));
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
// In KB: the save's data, rounded up, and 131 for the rest of its folder (the icon alone takes 126).
int cPS2MemCard::SpaceRequired(int size)
{
    return (size + 1023) / 1024 + 131;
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

int gMcInfoType = 0;
int gMcInfoFree = 0;
int gLastMcSyncResult = 0;
int gMcInfoFormat = 0;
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
