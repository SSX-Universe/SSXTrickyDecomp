#ifndef UI_SAVEOVERLAY_H
#define UI_SAVEOVERLAY_H

// The overlays of the unit `ui/overlayman` that also act as memory card screens. cSaveOverlay (RTTI name: the string
// "12cSaveOverlay" in the type-info function at 0x1BFF08) derives from cMCOverlayManager and has cBackdropOverlay as
// a virtual base: its constructor (0x1B8568) takes the in-charge flag in a1 and builds the backdrop at 0x438 when
// asked to, so every constructor and destructor here has a flag parameter. The vtable pointer of the memory card
// part is at 0x428, the pointer to the backdrop at 0x42C. In the pause overlay the backdrop sits at 0x820, after
// the overlay's own data.
// The inline functions have out-of-line copies in the unit (#pragma implementation in the .cpp).
#pragma interface

#include "main/memcard.h"
#include "ui/backdropoverlay.h"
#include "input/padcache.h"
#include "math/vector.h"
#include "ui/overlayman_callees.h"

// Size 0x438 without the backdrop. Overrides of cMCOverlayManager slots 2, 13, 15, 16, 17, 23, 26 and 47-53.
class cSaveOverlay : public cMCOverlayManager, public virtual cBackdropOverlay {
public:
    cSaveOverlay();
    virtual ~cSaveOverlay() {}
    // The buttons pressed on the last pad that was read; clears its Unknown2C.
    virtual int func_001D3B00()
    {
        int pressed = D_003381E0->Unknown10 & ~D_003381E0->Unknown0C;
        D_003381E0->Unknown2C = 0;
        return pressed;
    }
    virtual void OnHighlightNextDevice();
    virtual void OnHighlightPrevDevice();
    virtual void func_001D3A58();
    virtual void OnHighlightNextFile();
    virtual void OnHighlightPrevFile();
    virtual void func_001D3A50();
    virtual void func_001D3A48();
    bool func_001BFDE8() { return Unknown430 == 2; }
    void func_001BFDF8(int value) { Unknown434 = value; }

    /* 0x42C */ // pointer to the virtual base cBackdropOverlay
    /* 0x430 */ int Unknown430;
    /* 0x434 */ int Unknown434; // 0x1C2 after construction
};

// The pause menu. The backdrop is at 0x820.
class cPauseMenuOverlay : public cSaveOverlay {
public:
    virtual ~cPauseMenuOverlay();
    virtual void func_001D3AF8() { SettingsWriteStart(); }
    virtual int callbackWriteUpdate(int remaining) { return 0; }
    virtual void callbackWriteEnd() {}
    virtual void func_001D3AE0() {}
    int* func_001BE848() { return &Unknown7F8; }
    cPauseMenuOverlay* func_001BE850() { return this; }

    /* 0x438 */ char Unknown438[0x3C0];
    /* 0x7F8 */ int Unknown7F8;
    /* 0x7FC */ char Unknown7FC[0x24];
};

// The points screen after a race. Only the members used by decompiled code are declared.
class cPointDistributionOverlay : public cSaveOverlay {
public:
    virtual ~cPointDistributionOverlay();
    virtual void func_001D3AF8() { SettingsWriteStart(); }
    cPointDistributionOverlay* func_001BE0E0() { return this; }
};

// The screen that offers the next event. Only the members used by decompiled code are declared.
class cSelectNextEventOverlay : public cSaveOverlay {
public:
    virtual ~cSelectNextEventOverlay();
    virtual void func_001D3AF8() { SettingsWriteStart(); }
    void func_001BDA18(const t4Vector& v) { func_0014F5F0(v.Vector.X, v.Vector.Y, v.Vector.Z, v.Vector.W); }
    void func_001BDA30(int value) { Unknown464 = value; }
    cSelectNextEventOverlay* func_001BDA38() { return this; }

    /* 0x438 */ char Unknown438[0x2C];
    /* 0x464 */ int Unknown464;
};

// The screen that offers the next venue (RTTI name: the string "23cSelectNextVenueOverlay" in the type-info
// function at 0x1BE088, which calls cSaveOverlay's). Only the members used by decompiled code are declared.
class cSelectNextVenueOverlay : public cSaveOverlay {
public:
    virtual ~cSelectNextVenueOverlay();
    void func_001BDD88(int value) { Unknown55C = value; }
    cSelectNextVenueOverlay* func_001BDD90() { return this; }

    /* 0x438 */ char Unknown438[0x124];
    /* 0x55C */ int Unknown55C;
};

#endif /* UI_SAVEOVERLAY_H */
