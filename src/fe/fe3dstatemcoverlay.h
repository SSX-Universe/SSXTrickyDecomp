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

// The memory card overlay screen (RTTI: derived from cFE3DState and cMCOverlayManager, which holds the first 0x42C
// bytes; the constructor at 0x28F260 places the front-end state at 0x42C). Size 0x2C84.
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
    // Descriptive name: Returns the number of the kind of screen.
    virtual int getStateType() { return 13; }
    int func_00293220() { return Unknown480; }
    virtual int callbackReadUpdate(int remaining);
    virtual int callbackReadEnd();
    // Descriptive name: called when the player has chosen a memory card slot.
    virtual void onDeviceSelected();
    virtual void SetState(int state);
    // Descriptive name: Called once before the state is pushed; every override builds its widgets here.
    virtual void onCreateScreen();
    // Descriptive name: Called when the state is popped; deletes the widgets.
    virtual void onDestroyScreen();
    // Descriptive name: Called every frame on the top state by the stack's update.
    virtual void onUpdate();
    // Descriptive name: Called when the player goes back from a widget.
    virtual void onBack(cFE3DWidget* widget);
    // Descriptive name: Called when the player selects a widget.
    virtual void onSelect(cFE3DWidget* widget);
    int func_00290FC8();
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
    // Descriptive name: shows a text, by its id, in the box with a yes and a no.
    void showDialog(int id, bool visible, int flags);
    // Descriptive name: shows a text in the box with a yes and a no.
    void showDialog(const unsigned short* text, bool visible, int flags);
    virtual void OnHighlightNextFile();
    virtual void OnHighlightPrevFile();
    // Descriptive name: enables the buttons that can be used for the file under the cursor.
    void updateFileButtons();
    virtual void SetAction(int action);
    // Descriptive name: puts the text for an empty file in every line of the list.
    void clearFileList();
    // Descriptive name: Called with the other state when this one becomes the top of the stack.
    virtual void onGainFocus(cFE3DState* other);
    // Descriptive name: draws the warning not to remove the card while it is in use.
    virtual void drawCardWarning() {}
    // Descriptive name: Draws the screen that lists the memory card slots.
    virtual void drawDeviceSelect() {}

    /* 0x480 */ int Unknown480;
    /* 0x484 */ int Unknown484;
    /* 0x488 */ bool Unknown488; // set until the checksum of the first block read is checked
    /* 0x48C */ char Unknown48C[4];
    /* 0x490 */ int Unknown490; // a text id the constructor picks from the file type and direction
    /* 0x494 */ int Unknown494;
    /* 0x498 */ int Unknown498;
    /* 0x49C */ int Unknown49C;
    /* 0x4A0 */ char* Unknown4A0; // the address where the next bytes read go
    /* 0x4A4 */ tGameOptions Unknown4A4; // the settings block the screen reads
    /* 0x2C78 */ cFE3DWGroup* Unknown2C78;
    /* 0x2C7C */ cFE3DWText* Unknown2C7C;
    /* 0x2C80 */ cFE3DWText* Unknown2C80;
};

// Descriptive name: the widget with this id in the screen's group at 0x38.
inline cFE3DWidget* getWidget(cFE3DState* state, int id)
{
    return static_cast<cFE3DWidget*>(static_cast<cFE3DWGroup*>(state->MenuPanel)->List.getByID(id));
}

// Descriptive name: whether the memory card screen shows its choices.
extern int gMemCardPromptShown;

#endif
