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
#include "_Unknown/tu_00196128.h"
#include "render/bxps2tex.h"
#include "_Unknown/tu_00154688.h"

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
    virtual void func_001D3AB0(const unsigned short* title, const unsigned short* text, const unsigned short* other, int flag);
    virtual void func_001D3AA8(const unsigned short* text);
    virtual void func_001D3AA0();
    virtual void func_001D22C8();
    virtual void func_001D3A90();
    virtual void func_001D3A88();
    virtual void OnHighlightNextDevice();
    virtual void OnHighlightPrevDevice();
    virtual void func_001D3A58();
    virtual void OnHighlightNextFile();
    virtual void OnHighlightPrevFile();
    virtual void func_001D3A50();
    virtual void func_001D3A48();
    void func_001B8658(const tARGB& colour, float x, float y, float width, float height); // draws a rectangle
    bool func_001BFDE8() { return Unknown430 == 2; }
    void func_001BFDF8(int value) { Unknown434 = value; }

    /* 0x42C */ // pointer to the virtual base cBackdropOverlay
    /* 0x430 */ int Unknown430; // 1 when the dialogue asks to save, 2 while the memory card screen runs
    /* 0x434 */ int Unknown434; // 0x1C2 after construction
};

extern const unsigned short* D_00338230[4];

class cPauseMenuOverlay;

// Descriptive name: a line of a pause menu page. Size 0x18.
struct tPauseMenuEntry {
    // Descriptive name: fills in the line. Retail only has it inlined, in every place that fills one.
    void Set(int id, int value, int count, int flag, const unsigned short* text)
    {
        Unknown00 = id;
        Unknown0C = count;
        Unknown08 = value;
        Unknown14 = text;
        Unknown10 = flag;
    }

    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int Unknown08;
    /* 0x0C */ int Unknown0C; // the number of values (0: the line has none)
    /* 0x10 */ bool Unknown10; // the value picks a text instead of filling a bar
    /* 0x14 */ const unsigned short* Unknown14;
};

// Descriptive name: a page of the pause menu. Size 0x138: the callbacks are pointers to members of the overlay.
struct tPauseMenuPage {
    /* 0x000 */ char Unknown000[0x14];
    /* 0x014 */ int Unknown014;
    /* 0x018 */ int Unknown018;
    /* 0x01C */ tPauseMenuEntry Entries[10];
    /* 0x10C */ const unsigned short* Unknown10C;
    /* 0x110 */ void (cPauseMenuOverlay::*Unknown110)();
    /* 0x118 */ void (cPauseMenuOverlay::*Unknown118)();
    /* 0x120 */ void (cPauseMenuOverlay::*Unknown120)();
    /* 0x128 */ void (cPauseMenuOverlay::*Unknown128)();
    /* 0x130 */ void (cPauseMenuOverlay::*Unknown130)(int closing);
};

// The pause menu. The backdrop is at 0x820.
class cPauseMenuOverlay : public cSaveOverlay {
public:
    cPauseMenuOverlay();
    virtual ~cPauseMenuOverlay() {}
    virtual cPauseMenuOverlay* func_001C01D8() { return this; }
    cGameTrickInfo* func_001BE848() { return &Unknown7F8; }
    virtual void func_001D3AF8() { SettingsWriteStart(); }
    virtual int callbackWriteUpdate(int remaining) { return 0; }
    virtual void callbackWriteEnd() {}
    virtual void func_001D3AE0() {}
    virtual void func_001C0050(int arg);
    virtual void func_001C0060();
    virtual void func_001C0058();
    virtual void func_001A88F8();

    void func_001AC410(int page); // opens a page
    void func_001AC580(); // closes the open one
    void func_001AC678(); // fills in the first page
    void func_001AC7E0();
    void func_001ACE00();
    void func_001AD198(); // fills in the options page
    void func_001AD628();
    void func_001ADD28();

    /* 0x438 */ tPauseMenuPage Unknown438[3]; // the third is unused
    /* 0x7E0 */ tPauseMenuPage* Unknown7E0[2];
    /* 0x7E8 */ int Unknown7E8; // the index of the open page in the stack, -1 for none
    /* 0x7EC */ int Unknown7EC; // the dialogue asks to leave (0: to start again)
    /* 0x7F0 */ int Unknown7F0; // the trick book is open
    /* 0x7F4 */ int Unknown7F4; // its page
    /* 0x7F8 */ cGameTrickInfo Unknown7F8;
};

// The points screen after a race. The backdrop is at 0x44C.
class cPointDistributionOverlay : public cSaveOverlay {
public:
    cPointDistributionOverlay() { Unknown440 = 0; }
    virtual ~cPointDistributionOverlay() {}
    virtual cPointDistributionOverlay* func_001C01C0() { return this; }
    virtual void func_001C0050(int arg);
    virtual void func_001C0048(int arg);
    virtual void func_001A88F8();
    virtual void func_001C0058();
    virtual void func_001D3AF8();

    int func_001BA300();

    /* 0x438 */ int Unknown438;
    /* 0x43C */ int Unknown43C;
    /* 0x440 */ int Unknown440; // the selected stat (0-3)
    /* 0x444 */ int Unknown444;
    /* 0x448 */ float Unknown448; // the time left once Unknown444 is set
};

// The screen that offers the next event. The backdrop is at 0x478.
class cSelectNextEventOverlay : public cSaveOverlay {
public:
    cSelectNextEventOverlay() { Unknown464 = false; }
    virtual ~cSelectNextEventOverlay() {}
    virtual cSelectNextEventOverlay* func_001C01B8() { return this; }
    void func_001BDA30(bool value) { Unknown464 = value; }
    virtual void func_001C0050(int arg);
    virtual void func_001A88F8();
    virtual void func_001C0058();
    virtual void func_001D3AF8();

    /* 0x438 */ const unsigned short* Unknown438[5]; // the texts of the lines
    /* 0x44C */ bool Unknown44C[5]; // nonzero: the line can be chosen
    /* 0x460 */ int Unknown460; // the selected line (0-4)
    /* 0x464 */ bool Unknown464;
    /* 0x468 */ float Unknown468;
    /* 0x46C */ float Unknown46C;
    /* 0x470 */ float Unknown470;
    /* 0x474 */ char Unknown474[4];
};

extern int D_0037ED20; // the numbers of entries of the tables func_0016B9A0, func_0016B9C8 and func_0016B9F0 read
extern int D_0037ED24;
extern int D_0037ED28;
extern unsigned short D_003CE378[][0x28]; // the texts of the venue lines
extern int D_0033D6B0[4]; // pictures

// The screen that offers the next venue (RTTI name: the string "23cSelectNextVenueOverlay" in the type-info
// function at 0x1BE088, which calls cSaveOverlay's). The backdrop is at 0x570.
class cSelectNextVenueOverlay : public cSaveOverlay {
public:
    cSelectNextVenueOverlay() { Unknown55C = false; }
    virtual ~cSelectNextVenueOverlay() {}
    virtual cSelectNextVenueOverlay* func_001C01B0() { return this; }
    void func_001BDD88(bool value) { Unknown55C = value; }
    virtual void func_001C0050(int arg);
    virtual void func_001A88F8();
    virtual void func_001C0058();
    virtual void func_001D3AF8();

    /* 0x438 */ int Unknown438; // the number of lines
    /* 0x43C */ int Unknown43C; // the number of venues
    /* 0x440 */ tVenue Unknown440[13]; // the venues
    /* 0x474 */ unsigned short* Unknown474[15]; // the text of each line, in D_003CE378
    /* 0x4B0 */ bool Unknown4B0[13]; // nonzero: the venue can be chosen
    /* 0x4E4 */ char Unknown4E4[8];
    /* 0x4EC */ int Unknown4EC[13]; // the picture of each venue
    /* 0x520 */ char Unknown520[0x38];
    /* 0x558 */ int Unknown558; // the selected line
    /* 0x55C */ bool Unknown55C;
    /* 0x560 */ float Unknown560;
    /* 0x564 */ float Unknown564;
    /* 0x568 */ char Unknown568[8];
};

#endif /* UI_SAVEOVERLAY_H */
