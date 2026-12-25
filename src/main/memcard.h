#ifndef MAIN_MEMCARD_H
#define MAIN_MEMCARD_H

#include "common.h"
#include "util/bxustr.h"

// Copies the game's product code ("BASLUS-20326") into the buffer.
void getProductCode(char* dest, int size);
// Descriptive name: copies "REP", the replays' part of a file name.
void copyReplayFileName(char* dest, int size);
// Descriptive name: copies "SET", the settings' part of a file name.
void copySettingsFileName(char* dest, int size);

// The memory card device interface (RTTI name cMemCard), its virtuals in the vtable's order. The names are those of SSX 3's
// cMemCard where the function does the same job; Tricky has no GetFileDate, GetFileTime, GetLastSavedFile, IsDeviceChanged
// group, IsUsable, SetBrokenFile, IsWrongDevice or FileExistsError.
class cMemCard {
public:
    static cMemCard* CreateInstance();
    static void DeleteInstance(cMemCard* pMemCard);

    virtual ~cMemCard() {}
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
};

enum { kDeviceNameSize = 33 }; // descriptive name

// A memory card device's status (the SSX 3 decomp's sdevice, in Tricky's older layout). Size 0x58.
struct sdevice {
    /* 0x00 */ bool bValid;
    /* 0x04 */ bool bFormatted;
    /* 0x08 */ bool bCorrectEncoding;
    /* 0x0C */ bool bPluggedIn;
    /* 0x10 */ int iFreeSpace;
    /* 0x14 */ unsigned short szName[kDeviceNameSize];
};
// Descriptive name: Set when the message that deleting failed was left.
extern int gDeleteFailedPressed;
// Descriptive name: Set when a file to load was chosen.
extern int gLoadPressed;
// Descriptive name: Set when a file was to be deleted on the load screen.
extern int gLoadDeletePressed;
// Descriptive name: Set when back was pressed on the load screen.
extern int gLoadBackPressed;
// Descriptive name: Set when back was pressed on an invalid card.
extern int gCardInvalidBackPressed;
// Descriptive name: Set when a new try was asked for on an invalid card.
extern int gCardInvalidRetryPressed;
// Descriptive name: Set when the deletion was confirmed.
extern int gDeleteConfirmed;
// Descriptive name: Set when the deletion was cancelled.
extern int gDeleteCancelled;
// Descriptive name: Set when the overwriting was confirmed.
extern int gOverwriteConfirmed;
// Descriptive name: Set when the format was confirmed.
extern int gFormatConfirmed;
// Descriptive name: Set when the message that loading failed was left.
extern int gLoadFailedPressed;
// Descriptive name: Set when a new try was asked for on a full card.
extern int gNoBlocksRetryPressed;
// Descriptive name: Set when a place to save to was chosen.
extern int gSavePressed;
// Descriptive name: Set when a file was to be deleted on the save screen.
extern int gSaveDeletePressed;
// Descriptive name: Set when back was pressed on the save screen.
extern int gSaveBackPressed;
// Descriptive name: Set when back was pressed on a full card.
extern int gNoBlocksBackPressed;
// Descriptive name: Set when back was pressed while no card was found.
extern int gNoCardsBackPressed;
// Descriptive name: Set when a new try was asked for while no card was found.
extern int gNoCardsRetryPressed;
// Descriptive name: Set when the message that saving failed was left.
extern int gSaveFailedPressed;
// Descriptive name: Set when the message that the save is too big was left.
extern int gSaveTooBigPressed;

// Descriptive name: how much a flashing text fades or comes back in an update, about 1/60.
static const float kFlashStep = 0.01667f;

// What the memory card screens save and load. SSX 3's names; its Profile has no counterpart here.
enum tMCFileType {
    kMCFileType_Replay = 0,
    kMCFileType_Settings = 1,
};

// The two screens of the memory card overlay, SSX 3's names.
enum tMCOverlayManagerAction {
    kMCOVAction_LoadSave = 0,
    kMCOVAction_DeviceSelect = 1,
};

// The states of the memory card overlay. SSX 3's names, whose states call the same functions (UpdateSaveDone and so
// on); the numbers after Save differ, as SSX 3 has more states.
enum tMCOverlayManagerState {
    kMCOverlay_Idle = 0,
    kMCOverlay_Done = 1,
    kMCOverlay_CheckCardsWait = 2,
    kMCOverlay_CheckCards = 3,
    kMCOverlay_NoCardsError = 4,
    kMCOverlay_CardInvalid = 5,
    kMCOverlay_ReadingCard = 6,
    kMCOverlay_Save = 7,
    kMCOverlay_Cancel = 8,
    kMCOverlay_OverwriteConfirm = 9,
    kMCOverlay_FormatConfirm = 10,
    kMCOverlay_FormatProgress = 11,
    kMCOverlay_FormatFailed = 12,
    kMCOverlay_PreSaveFile = 13,
    kMCOverlay_PreSaveFileDelete = 14,
    kMCOverlay_CreateFile = 15,
    kMCOverlay_SaveFile = 16,
    kMCOverlay_SaveProgress = 17,
    kMCOverlay_SaveClosing = 18,
    kMCOverlay_SaveDone = 19,
    kMCOverlay_SaveFailed = 20,
    kMCOverlay_SaveTooBig = 21,
    kMCOverlay_NoFreeBlocks = 22,
    kMCOverlay_DeleteConfirm = 23,
    kMCOverlay_DeleteProgress = 24,
    kMCOverlay_DeleteDoneWait = 25,
    kMCOverlay_DeleteDone = 26,
    kMCOverlay_DeleteFailed = 27,
    kMCOverlay_Load = 28,
    kMCOverlay_LoadStart = 29,
    kMCOverlay_LoadProgress = 30,
    kMCOverlay_LoadClosing = 31,
    kMCOverlay_LoadDoneWait = 32,
    kMCOverlay_LoadDone = 33,
    kMCOverlay_LoadFailed = 34,
};

// The memory card overlay. Only the members used by decompiled code are declared. The callbacks are virtuals here, where SSX
// 3 has function pointers: slots 2 to 53 are the default ones and the screen's own events, slots 54 and 55 are SSX 3's
// SetState and SetAction. Member names are SSX 3's where the function does the same job; the layout is older and smaller.
class cMCOverlayManager {
public:
    cMCOverlayManager();
    virtual ~cMCOverlayManager();
    // Descriptive name: goes back to the choice of a memory card slot.
    virtual void startDeviceSelect();
    // Descriptive name: Returns the buttons that were just pressed; the base class returns none.
    virtual int getInput() { return 0; }
    // Descriptive name: Called when the manager starts to write a file; the overrides call SettingsWriteStart.
    virtual void callbackWriteStart() {}
    virtual int callbackWriteUpdate(int remaining) { return 0; }
    virtual void callbackWriteEnd() {}
    // Descriptive name: called when a write failed; the replay overlay frees its buffers.
    virtual void callbackWriteFailed() {}
    virtual void callbackLoadStart() {}
    virtual void callbackReadStart() {}
    virtual int callbackReadUpdate(int remaining) { return 0; }
    virtual int callbackReadEnd() { return 0; }
    virtual void callbackReadFailed() {}
    virtual void UpdateLoadDone();
    // Descriptive name: draws a question in a box with its two answers. crossIsYes: the cross button is for yes, not for no.
    virtual void drawQuestion(const unsigned short* title, const unsigned short* yes, const unsigned short* no,
                              int crossIsYes) {}
    // Descriptive name: draws the message for the wait before the list of memory card slots.
    virtual void drawDeviceWait();
    // Descriptive name: Draws the text in a box.
    virtual void drawMessage(const unsigned short* text) {}
    // Descriptive name: Draws the save screen.
    virtual void drawSaveScreen() {}
    // Descriptive name: Draws the message shown while a file is saved.
    virtual void drawSaving();
    // Descriptive name: Draws the message for a finished save.
    virtual void drawSaveDone();
    // Descriptive name: Draws the message for a failed save.
    virtual void drawSaveFailed();
    // Descriptive name: Draws the message for a save that doesn't fit on the card.
    virtual void drawSaveTooBig();
    // Descriptive name: Draws the load screen.
    virtual void drawLoadScreen() {}
    // Descriptive name: Draws the message shown while a file is loaded.
    virtual void drawLoading();
    // Descriptive name: Draws the screen that lists the memory card slots.
    virtual void drawDeviceSelect() {}
    // Descriptive name: Draws the message for a finished load.
    virtual void drawLoadDone();
    // Descriptive name: Draws the message for a failed load.
    virtual void drawLoadFailed();
    // Descriptive name: draws the warning not to remove the card while it is in use.
    virtual void drawCardWarning() {}
    // Descriptive name: Draws the message for the state that checks the cards.
    virtual void drawCheckCards();
    // Descriptive name: Draws the message for the state that waits for the card check.
    virtual void drawCheckCardsWait();
    // Descriptive name: Draws the message shown while the card is read.
    virtual void drawReadingCard();
    // Descriptive name: Draws the question whether to overwrite the file.
    virtual void drawOverwriteConfirm();
    // Descriptive name: Draws the message for the state without a card.
    virtual void drawNoCardsError();
    // Descriptive name: Draws the message for the state with an invalid card.
    virtual void drawCardInvalid();
    // Descriptive name: Draws the message for a card without free blocks.
    virtual void drawNoFreeBlocks();
    // Descriptive name: Draws the question whether to format the card.
    virtual void drawFormatConfirm();
    // Descriptive name: Draws the message shown while the card is formatted.
    virtual void drawFormatProgress();
    // Descriptive name: Draws the message for a failed format.
    virtual void drawFormatFailed();
    // Descriptive name: Draws the question whether to delete the file.
    virtual void drawDeleteConfirm();
    // Descriptive name: Draws the message for the wait after a delete.
    virtual void drawDeleteDoneWait();
    // Descriptive name: Draws the message shown while a file is deleted.
    virtual void drawDeleteProgress();
    // Descriptive name: Draws the message for a finished delete.
    virtual void drawDeleteDone();
    // Descriptive name: Draws the message for a failed delete.
    virtual void drawDeleteFailed();
    virtual void func_001D3A80() {}
    virtual void func_001D3A78() {}
    // Descriptive name: shows a memory card slot's name and whether it can be chosen.
    virtual void updateDeviceDisplay(int device) {}
    virtual void func_001D3A68() {}
    virtual void func_001D3A60() {}
    virtual void OnHighlightNextDevice();
    virtual void OnHighlightPrevDevice();
    // Descriptive name: called when the player has chosen a memory card slot.
    virtual void onDeviceSelected() {}
    virtual void OnHighlightNextFile();
    virtual void OnHighlightPrevFile();
    // Descriptive name: called when the player goes on; the save overlay plays the select sound.
    virtual void onAccept() {}
    // Descriptive name: called when the player gives up; the save overlay plays the back sound.
    virtual void onCancel() {}
    virtual void SetState(int state);
    virtual void SetAction(int action);

    bool isManagerDone();
    bool isManagerLoaded();
    bool isManagerSaved();
    static bool isSaveInProgress();
    void readFile(int slot, char* data, int size);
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
    void GetDeviceDisplayString(int device, unsigned short* pString, int size);
    void UpdateLoad();
    void UpdateReadingCard();
    void UpdateCardInvalid();
    void GatherDeviceInfo();
    void UpdateCheckCards();
    void UpdateSaveProgress();
    void UpdateDeleteConfirm();
    void UpdateLoadProgress();
    void ReadFailed();
    void UpdateOverwriteConfirm();
    void UpdateLoadClosing();
    void UpdateFormatConfirm();
    void UpdateSave();
    void UpdateSaveClosing();
    void UpdateLoadFailed();
    void UpdateLoadDoneWait();
    void setTitleString(int file);
    void readSetFileType(int filetype);
    void writeSetFileType(int filetype);
    void UpdateNoFreeBlocks();
    void UpdateNoCardsError();
    void CheckForCard(bool proceed);
    void UpdateDeleteDoneWait();
    void UpdatePreSaveFileDelete();
    void UpdateCreateFile();
    void UpdatePreSaveFile();
    void UpdateSaveDone();
    void UpdateSaveFailed();
    void UpdateSaveTooBig();
    void UpdateFormatProgress();
    void UpdateSaveFile();
    void UpdateCheckCardsWait();
    // Descriptive name: draws what belongs to the manager's state, unless the player is still choosing a device.
    void drawManager();
    // Descriptive name: draws the list of memory card slots, or the message for the wait before it.
    void drawDeviceScreen();
    // Descriptive name: draws the save screen or the load screen.
    void drawFileScreen();
    // Descriptive name: Draws the message or screen that belongs to the manager's state.
    void drawManagerState();
    void ManagerStart();
    void WriteFailed();
    void UpdateLoadStart();
    void UpdateDeleteProgress();
    void UpdateDeleteFailed();
    void UpdateFormatFailed();
    void UpdateDeleteDone();
    void ManagerLoadSaveUpdate();
    void managerDeviceSelectUpdate();
    void GetMessage(unsigned short* pString, int iNumberOfChars);

    static bool mSaveInProgress;

    /* 0x000 */ int mFileType;
    /* 0x004 */ int mAction;
    /* 0x008 */ bool mSave;
    /* 0x00C */ bool mCardChanged; // the card has to be read again
    /* 0x010 */ int mCanSaveTo; // what the selected slot can be used for
    /* 0x014 */ int mCanLoadFrom;
    /* 0x018 */ int mCanDelete;
    /* 0x01C */ int mCanCancel;
    /* 0x020 */ bool mSaved;
    /* 0x024 */ int mSavedSize;
    /* 0x028 */ int mLoadedSize;
    /* 0x02C */ int mMaxFiles;
    /* 0x030 */ int mSize;
    /* 0x034 */ int mCheckSize; // SSX 3's name for the member in this place; nothing uses it
    /* 0x038 */ int mFileCursor;
    /* 0x03C */ int mWrapItems;
    /* 0x040 */ int mStackDepth;
    /* 0x044 */ int mDisplayWaitTicks; // how many updates the state still waits, 60 a second
    /* 0x048 */ float mProgress;
    /* 0x04C */ float mFlash;
    /* 0x050 */ float mFlashStep;
    /* 0x054 */ int mState;
    /* 0x058 */ char mFileName[0x40];
    /* 0x098 */ char mMatch[0x40];
    /* 0x0D8 */ unsigned short mActiveTitleString[0x40];
    /* 0x158 */ int Unknown158; // nothing uses it
    /* 0x15C */ bool mCheckCard;
    /* 0x160 */ int mCheckDeviceTicks;
    /* 0x164 */ bool mCheckAllowed;
    /* 0x168 */ sdevice mDevices[2];
    /* 0x218 */ int mNumDevices; // the constructor sets -1, nothing else sets it
    /* 0x21C */ int mSelectedDevice;
    /* 0x220 */ int mCurrCheckDevice;
    /* 0x224 */ cMemCard* mpMemCard;
    /* 0x228 */ char Unknown228[0x128]; // nothing uses it or the four behind it
    /* 0x350 */ float Unknown350; // see above
    /* 0x354 */ float Unknown354; // see above
    /* 0x358 */ float Unknown358; // see above
    /* 0x35C */ char Unknown35C[0x428 - 0x35C]; // from the size
};

#endif /* MAIN_MEMCARD_H */
