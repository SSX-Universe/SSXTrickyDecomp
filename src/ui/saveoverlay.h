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
#include "_Unknown/tu_00196128.h"
#include "render/bxps2tex.h"
#include "_Unknown/tu_00154688.h"

// Size 0x438 without the backdrop. Overrides of cMCOverlayManager slots 2, 13, 15, 16, 17, 23, 26 and 47-53.
class cSaveOverlay : public cMCOverlayManager, public virtual cBackdropOverlay {
public:
    cSaveOverlay();
    virtual ~cSaveOverlay() {}
    void func_001BFDF8(int value) { TitleText = value; }
    // Descriptive name: Tells whether the memory card manager is running for the overlay.
    bool isManagerActive() { return Unknown430 == 2; }
    // The buttons pressed on the last pad that was read; clears its Unknown2C.
    // Descriptive name: Returns the buttons that were just pressed; the base class returns none.
    virtual int getInput()
    {
        int pressed = gOverlayInputPad->Unknown10 & ~gOverlayInputPad->Unknown0C;
        gOverlayInputPad->Unknown2C = 0;
        return pressed;
    }
    // Descriptive name: Draws the text in a box with a yes and a no.
    virtual void drawQuestion(const unsigned short* title, const unsigned short* text, const unsigned short* other, int flag);
    // Descriptive name: Draws the text in a box.
    virtual void drawMessage(const unsigned short* text);
    // Descriptive name: Draws the save screen.
    virtual void drawSaveScreen();
    // Descriptive name: Draws the message shown while a file is saved.
    virtual void drawSaving();
    // Descriptive name: Draws the screen that lists the memory card slots.
    virtual void drawDeviceSelect();
    virtual void func_001D3A88();
    virtual void OnHighlightNextDevice();
    virtual void OnHighlightPrevDevice();
    virtual void func_001D3A58();
    virtual void OnHighlightNextFile();
    virtual void OnHighlightPrevFile();
    virtual void func_001D3A50();
    virtual void func_001D3A48();
    // Descriptive name: Draws a filled rectangle.
    void drawRect(const tARGB& colour, float x, float y, float width, float height); // draws a rectangle

    /* 0x42C */ // pointer to the virtual base cBackdropOverlay
    /* 0x430 */ int Unknown430; // 1 when the dialogue asks to save, 2 while the memory card screen runs
    // Descriptive name: The text id of the title.
    /* 0x434 */ int TitleText; // 0x1C2 after construction
};

// Descriptive name: Four texts of the pause menu's options page.
extern const unsigned short* gPauseOptionTexts[4];

#endif /* UI_SAVEOVERLAY_H */
