#ifndef UI_SAVEOVERLAY_H
#define UI_SAVEOVERLAY_H

// The overlays of the unit `ui/overlayman` that also act as memory card screens. cSaveOverlay (RTTI name: the string
// "12cSaveOverlay" in the type-info function at 0x1BFF08) derives from cMCOverlayManager and has cBackdropOverlay as
// a virtual base: its constructor (0x1B8568) takes the in-charge flag in a1 and builds the backdrop at 0x438 when
// asked to, so every constructor and destructor here has a flag parameter. The vtable pointer of the memory card
// part is at 0x428, the pointer to the backdrop at 0x42C. In the pause overlay the backdrop sits at 0x820, after
// the overlay's own data.
// The inline functions have out-of-line copies in the unit.

#include "main/memcard.h"
#include "ui/backdropoverlay.h"
#include "input/padcache.h"
#include "math/vector.h"
#include "ui/overlayman_callees.h"
#include "ui/textblock.h"
#include "render/bxps2tex.h"
#include "ai/trickinfo.h"

// Descriptive names: how far saving from an overlay is (cSaveOverlay::SaveState).
enum tSaveState {
    SAVE_NONE,
    SAVE_ASKED,  // the question whether to save is on screen
    SAVE_RUNNING // the memory card manager runs
};

// Size 0x438 without the backdrop. Overrides of cMCOverlayManager slots 2, 13, 15, 16, 17, 23, 26 and 47-53.
class cSaveOverlay : public cMCOverlayManager, public virtual cBackdropOverlay {
public:
    cSaveOverlay();
    virtual ~cSaveOverlay() {}
    // Descriptive name: sets the title's text.
    void setTitleText(int value) { TitleText = value; }
    // Descriptive name: Tells whether the memory card manager is running for the overlay.
    bool isManagerActive() { return SaveState == SAVE_RUNNING; }
    // The buttons pressed on the last pad that was read; clears its Unknown2C.
    // Descriptive name: Returns the buttons that were just pressed; the base class returns none.
    virtual int getInput()
    {
        int pressed = gOverlayInputPad->Unknown10 & ~gOverlayInputPad->Unknown0C;
        gOverlayInputPad->Unknown2C = 0;
        return pressed;
    }
    // Descriptive name: draws a question in a box with its two answers.
    virtual void drawQuestion(const unsigned short* title, const unsigned short* yes, const unsigned short* no,
                              int flag);
    // Descriptive name: Draws the text in a box.
    virtual void drawMessage(const unsigned short* text);
    // Descriptive name: Draws the save screen.
    virtual void drawSaveScreen();
    // Descriptive name: Draws the message shown while a file is saved.
    virtual void drawSaving();
    // Descriptive name: Draws the screen that lists the memory card slots.
    virtual void drawDeviceSelect();
    // Descriptive name: draws the warning not to remove the card while it is in use.
    virtual void drawCardWarning();
    virtual void OnHighlightNextDevice();
    virtual void OnHighlightPrevDevice();
    // Descriptive name: called when the player has chosen a memory card slot.
    virtual void onDeviceSelected();
    virtual void OnHighlightNextFile();
    virtual void OnHighlightPrevFile();
    // Descriptive name: called when the player goes on; the save overlay plays the select sound.
    virtual void onAccept();
    // Descriptive name: called when the player gives up; the save overlay plays the back sound.
    virtual void onCancel();
    // Descriptive name: Draws a filled rectangle.
    void drawRect(const tARGB& colour, float x, float y, float width, float height);

    /* 0x42C */ // pointer to the virtual base cBackdropOverlay
    // Descriptive name: a tSaveState.
    /* 0x430 */ int SaveState;
    // Descriptive name: The text id of the title.
    /* 0x434 */ int TitleText;
};

// Descriptive name: Four texts of the pause menu's options page.
extern const unsigned short* gPauseOptionTexts[4];

#endif /* UI_SAVEOVERLAY_H */
