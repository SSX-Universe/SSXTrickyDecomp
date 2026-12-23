#ifndef UI_OVERLAYMAN_H
#define UI_OVERLAYMAN_H

// The in-game screen overlays (RTTI names) and the manager that owns them. This is the header of the unit
// `ui/overlayman` (the file's real name is unknown; SSX 3 has no such classes).
// Inline functions have out-of-line copies in that unit (#pragma implementation in the .cpp): retail has them at
// 0x1C0018-0x1C01E8, the destructor last, in the reverse of the declaration order.
#pragma interface

#include "bx/bxobjnode.h"
#include "bx/appman.h"
#include "fe3d_callees.h"

class cPadDevice;
class cReplayOverlay;
class cPauseMenuOverlay;
class cRaceResultsOverlay;
class cPopFinishOverlay;
class cPointDistributionOverlay;
class cSelectNextEventOverlay;
class cSelectNextVenueOverlay;
class cNextRaceOverlay;
class cHelpRaceOverlay;
extern cPadDevice* D_003381E0; // the pad of the overlay that read the input last
void func_0014EED0(void* record, float a, float b, int arg, float c, float d);

// What the overlays' Unknown04 and Unknown08 point to (the application's objects at 0x60 and 0x5C): they have a
// float at 0x20 that the backdrops write.
class tOverlayTarget {
public:
    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ char Unknown10[0x10];
    /* 0x20 */ float Unknown20;
};

// Descriptive name: what func_001C0020 returns, a picture of the application's 0x728 member.
struct tOverlayPicture {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ float Unknown04; // its width
    /* 0x08 */ float Unknown08; // its height
};

// The base of the overlays. Size 0x2C: the data, then a vtable pointer at 0x28. Flags has a bit per kind of
// request (func_001A7DB8 sets the bit of its argument and func_001A7E70 clears it; -1 is every bit).
class cScreenOverlay {
public:
    cScreenOverlay();
    virtual ~cScreenOverlay() {}
    // Each of these is overridden by one class only, which returns itself.
    virtual cReplayOverlay* func_001C01E0() { return 0; }
    virtual cPauseMenuOverlay* func_001C01D8() { return 0; }
    virtual cRaceResultsOverlay* func_001C01D0() { return 0; }
    virtual cPopFinishOverlay* func_001C01C8() { return 0; }
    virtual cPointDistributionOverlay* func_001C01C0() { return 0; }
    virtual cSelectNextEventOverlay* func_001C01B8() { return 0; }
    virtual cSelectNextVenueOverlay* func_001C01B0() { return 0; }
    virtual cNextRaceOverlay* func_001C01A8() { return 0; }
    virtual cHelpRaceOverlay* func_001C01A0() { return 0; }
    virtual void func_001C0190() { Unknown24 = Flags; }
    virtual void func_001C0180() { Flags = Unknown24; }
    void func_001C0148() // calls the update of an overlay with Flags set
    {
        if (Flags) {
            func_001A88F8();
        }
    }
    void func_001C0138(cPadDevice* pad) { D_003381E0 = pad; }
    void func_001C0128(int a, int b)
    {
        Unknown10 = a;
        Unknown14 = b;
    }
    bool func_001C0108() const { return Flags && Unknown10; }
    bool func_001C00E8() const { return Flags && Unknown14; }
    bool func_001C00D8() const { return Flags != 0; }
    // Runs func_0014EED0 on a record of the application's 0x728 member.
    void func_001C0068(int index, float a, float b, int arg, float c, float d)
    {
        func_0014EED0(func_001C0020(index), a, b, arg, c, d);
    }
    virtual void func_001C0060() {}
    virtual void func_001C0058() {}
    virtual void func_001A88F8();
    virtual void func_001C0050(int arg) {}
    virtual void func_001C0048(int arg) {}
    virtual bool func_001C0040() { return false; }
    void* func_001C0020(int index) { return func_001F9E50(Unknown00, index); }
    int func_001C0018() const { return Unknown18; }

    void func_001A8628();
    void func_001A8638();
    void func_001A8648();
    void func_001A8658();
    void func_001A8668();
    void func_001A8678();
    int func_001A8688(int pad);
    int func_001A87A0(int pad);
    void func_001A7DB8(int arg);
    void func_001A7E70(int arg);
    void func_001A7F40(); // draws the overlay (slot 12) for the current view
    void func_001A8110(); // the same for slot 13

    /* 0x00 */ void* Unknown00; // the application's 0x728
    /* 0x04 */ int Unknown04; // the application's 0x60
    /* 0x08 */ int Unknown08; // the application's 0x5C
    /* 0x0C */ int Flags;
    /* 0x10 */ int Unknown10;
    /* 0x14 */ int Unknown14;
    /* 0x18 */ int Unknown18;
    /* 0x1C */ int Unknown1C;
    /* 0x20 */ int Unknown20;
    /* 0x24 */ int Unknown24; // Flags saved by func_001C0190
    /* 0x28 */ // vtable pointer
};

// Fades the screen to black. Size 0x2C.
class cBlackFadeOverlay : public cScreenOverlay {
public:
    cBlackFadeOverlay() {}
    virtual ~cBlackFadeOverlay() {}
    virtual void func_001C0060();
};

// The countdown before a race. Size 0x38.
class cCountdownOverlay : public cScreenOverlay {
public:
    cCountdownOverlay() {}
    virtual ~cCountdownOverlay() {}
    virtual void func_001C0060();
    virtual void func_001A88F8();
    virtual void func_001C0050(int arg);

    /* 0x2C */ int Unknown2C;
    /* 0x30 */ int Unknown30;
    /* 0x34 */ float Unknown34;
};

// Size 0x30.
class cPopAsyncLoadOverlay : public cScreenOverlay {
public:
    cPopAsyncLoadOverlay() {}
    virtual ~cPopAsyncLoadOverlay() {}
    virtual void func_001C0060();
    virtual void func_001C0058() {}
    virtual void func_001A88F8();
    virtual void func_001C0050(int arg) { Unknown2C = 0; }

    /* 0x2C */ int Unknown2C;
};

// One of the two entries of cPopFinishOverlay. Size 0x3C.
class tPopFinishEntry {
public:
    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Unknown04; // frames until the entry fills in its text
    /* 0x08 */ int Unknown08; // it is waiting to
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ int Unknown10; // the picture, -1 for none
    /* 0x14 */ char Unknown14[2]; // the place as a character
    /* 0x16 */ unsigned short Unknown16[0x11];
    /* 0x38 */ float Unknown38; // its alpha
};

extern int D_003CE368[]; // per view: a score

// Size 0xA4.
class cPopFinishOverlay : public cScreenOverlay {
public:
    cPopFinishOverlay() {}
    virtual ~cPopFinishOverlay() {}
    virtual cPopFinishOverlay* func_001C01C8() { return this; }
    virtual void func_001C0060();
    virtual void func_001C0058();
    virtual void func_001A88F8();
    virtual void func_001C0050(int arg);
    virtual void func_001C0048(int arg);
    virtual bool func_001C0040() { return true; }

    /* 0x2C */ tPopFinishEntry Entries[2];
};

// Keeps 19 overlays (the retail constructor, 0x700 bytes, makes them in this order: the HUD, ..., the
// countdown at 4, the pop-finish at 7, the pop-async-load at 8, the lesson at 10, the black fade at 12, the
// lesson controller at 14, ...).
// The game holds it at 0x38 of the object the application keeps at 0x730. Size 0x5C.
class cOverlayMan : public cBxObjNode {
public:
    cOverlayMan(int bucket);
    virtual ~cOverlayMan();
    virtual void update();
    virtual void func_0017DF00();

    void func_001A7758();
    bool func_001A77A8();
    bool func_001A77F8();
    void func_001A7848(int index, int arg);
    void func_001A7860(int index, int arg);
    void func_001A7878(int pad);
    void func_001A7B30();
    void func_001A7B88();
    cReplayOverlay* func_001A7BE0();
    cPopFinishOverlay* func_001A7C10();
    cScreenOverlay* func_001A7C40();
    cScreenOverlay* func_001A7C48();
    cScreenOverlay* func_001A7C50();
    cPauseMenuOverlay* func_001A7C58();
    cRaceResultsOverlay* func_001A7C88();
    cPointDistributionOverlay* func_001A7CB8();
    cSelectNextEventOverlay* func_001A7CE8();
    cNextRaceOverlay* func_001A7D18();
    cSelectNextVenueOverlay* func_001A7D48();

    /* 0x08 */ // vtable pointer
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ cScreenOverlay* Items[19];
};

#endif /* UI_OVERLAYMAN_H */
