#ifndef FE_FE3DSTATEMCOVERLAY_H
#define FE_FE3DSTATEMCOVERLAY_H

#include "realmem.h"
#include "fe/fe3dstate.h"
#include "fe/fe3dwidgets.h"
#include "fe/fe3dtextentry.h"
#include "fe/fe3ddialog.h"
#include "fe/fe3dinput.h"
#include "main/gamedata.h"
#include "main/memcard.h"
#include "replay/replay.h"

// Descriptive names: the ids of the screen's widgets.
enum tMemCardWidget {
    kMemCard_Devices = 0, // the list of the memory card slots
    kMemCard_FirstDevice = 1,
    kMemCard_Files = 11, // the list of the files
    kMemCard_FirstFile = 12,
    kMemCard_DialogText = 16,
    kMemCard_Message = 17,
    kMemCard_Warning = 18,
    kMemCard_FirstButton = 19, // of the box
    kMemCard_SecondButton = 20,
    kMemCard_DeviceName = 21,
    kMemCard_DeviceDetails = 22
};

// Descriptive names, after the texts of the buttons: what the box of showDialog offers.
enum tDialogButton {
    kDialogButton_Retry = 0x1,
    kDialogButton_Cancel = 0x2,
    kDialogButton_Continue = 0x4,
    kDialogButton_Delete = 0x8,
    kDialogButton_Acknowledge = 0x10, // looks like Continue
    kDialogButton_Format = 0x20,
    kDialogButton_Yes = 0x40,
    kDialogButton_No = 0x80
};

// The front end's memory card screen (RTTI name): cMCOverlayManager does the work, this shows it. Size 0x2C84.
class cFEStateMCOverlay : public cMCOverlayManager, public cFE3DState {
public:
    cFEStateMCOverlay(int fileType, int save);
    virtual ~cFEStateMCOverlay();
    // Descriptive name: goes back to the choice of a memory card slot.
    virtual void startDeviceSelect();
    // Descriptive name: Returns the buttons that were just pressed; the base class returns none.
    virtual int getInput();
    // Descriptive name: called when a write failed; the replay overlay frees its buffers.
    virtual void callbackWriteFailed();
    virtual void callbackReadStart();
    virtual int getStateType() { return kScreen_MemoryCard; }
    // Descriptive name: whether the manager is done.
    int isFinished() { return Finished; }
    virtual int callbackReadUpdate(int remaining);
    virtual int callbackReadEnd();
    // Descriptive name: called when the player has chosen a memory card slot.
    virtual void onDeviceSelected();
    virtual void SetState(int state);
    virtual void onCreateScreen();
    virtual void onDestroyScreen();
    virtual void onUpdate();
    virtual void onBack(cFE3DWidget* widget);
    virtual void onSelect(cFE3DWidget* widget);
    // Descriptive name: whether a replay has been read.
    int isReplayLoaded();
    // Descriptive name: hides the box that showDialog shows.
    void hideDialog();
    // Descriptive name: shows or hides the list of files and the card's details.
    void showFileWidgets(bool visible);
    // Descriptive name: enables or disables the buttons for the files.
    void enableFileButtons(int visible);
    // Descriptive name: shows the warning not to remove the card.
    void showWarning();
    // Descriptive name: hides the warning not to remove the card.
    void hideWarning();
    // Descriptive name: shows a text by its id.
    void showMessage(int id);
    // Descriptive name: shows a text.
    void showMessage(const unsigned short* text);
    // Descriptive name: hides the text that showMessage shows.
    void hideMessage();
    // Descriptive name: shows the name and the details of the chosen memory card slot.
    void showDeviceInfo();
    // Descriptive name: hides what showDeviceInfo shows.
    void hideDeviceInfo();
    virtual void UpdateLoadDone();
    virtual void callbackLoadStart();
    virtual void callbackReadFailed();
    // Descriptive name: Called when the manager starts to write a file; the overrides call SettingsWriteStart.
    virtual void callbackWriteStart();
    virtual int callbackWriteUpdate(int);
    virtual void callbackWriteEnd();
    // Descriptive name: shows a memory card slot's name and whether it can be chosen.
    virtual void updateDeviceDisplay(int device);
    virtual void OnHighlightNextDevice();
    virtual void OnHighlightPrevDevice();
    // Descriptive name: shows a text, by its id, in the box, with the buttons that the flags (tDialogButton) name.
    void showDialog(int textId, bool visible, int buttons);
    // Descriptive name: shows a text in the box, with the buttons that the flags (tDialogButton) name.
    void showDialog(const unsigned short* text, bool visible, int buttons);
    virtual void OnHighlightNextFile();
    virtual void OnHighlightPrevFile();
    // Descriptive name: enables the buttons that can be used for the file under the cursor.
    void updateFileButtons();
    virtual void SetAction(int action);
    // Descriptive name: puts the text for an empty file in every line of the list.
    void clearFileList();
    virtual void onGainFocus(cFE3DState* other);
    // Descriptive name: draws the warning not to remove the card while it is in use.
    virtual void drawCardWarning() {}
    // Descriptive name: Draws the screen that lists the memory card slots.
    virtual void drawDeviceSelect() {}

    /* 0x480 */ int Finished;
    /* 0x484 */ int ReplayLoaded;
    /* 0x488 */ bool ChecksumPending; // set until the checksum of the first block read is checked
    /* 0x48C */ char Unknown48C[4];
    /* 0x490 */ int ActionTextID; // a text id the constructor picks from the file type and direction
    /* 0x494 */ int Unknown494; // only set to 0
    /* 0x498 */ int ReplayReady;
    /* 0x49C */ int OptionsLoaded;
    /* 0x4A0 */ char* ReadPosition; // the address where the next bytes read go
    /* 0x4A4 */ tGameOptions ReadOptions; // the settings block the screen reads
    /* 0x2C78 */ cFE3DWGroup* Dialog;
    /* 0x2C7C */ cFE3DWText* Message;
    /* 0x2C80 */ cFE3DWText* Warning;
};

// Descriptive name: the widget with this id in the screen's group at 0x38.
inline cFE3DWidget* getWidget(cFE3DState* state, int id)
{
    return static_cast<cFE3DWidget*>(static_cast<cFE3DWGroup*>(state->MenuPanel)->List.getByID(id));
}

// Descriptive name: whether the memory card screen shows its choices.
extern int gMemCardPromptShown;

#endif
