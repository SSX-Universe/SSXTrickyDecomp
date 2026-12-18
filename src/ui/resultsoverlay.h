#ifndef UI_RESULTSOVERLAY_H
#define UI_RESULTSOVERLAY_H

// The results screen of the unit `ui/overlayman` (RTTI name cResultsOverlay: the string "15cResultsOverlay" in the
// type-info function at 0x1BFD70, which follows its destructor at 0x1BFC70; the destructor has an in-charge flag, so
// cBackdropOverlay is a virtual base). Only its inline members are declared: they format and read the text and number
// tables the results screens fill in (D_003385C0 and D_0033C5C0 are 16-bit text, 0x80 bytes per entry, the first in
// groups of 16; D_0033C9C0 is one more text; the others are number tables). Retail has out-of-line copies of them in
// the unit (#pragma implementation in the .cpp), in the reverse of the declaration order.
#pragma interface

#include "main/memcard.h"
#include "ui/backdropoverlay.h"
#include "ui/overlayman_callees.h"

// The classes derived from cResultsOverlay keep their data first (the virtual base cBackdropOverlay follows it, so
// the object starts with the pointer to it) and have no vtable of their own: they override slots of cScreenOverlay.

extern float D_003385BC;
extern unsigned short D_003385C0[8][16][64];
extern unsigned short D_0033C5C0[8][64];
extern unsigned short D_0033C9C0[];
extern int D_003384D0[];
extern float D_00338598[];
extern float D_00338550[17];

// A line of the results screens: a flag and its text.
struct tResultsEntry {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ const unsigned short* Unknown04;
};

class cResultsOverlay : public virtual cBackdropOverlay {
public:
    virtual ~cResultsOverlay();
    void func_001AAE10(float x, float spacing);
    void func_001AAE88(); // clears the text tables
    virtual void func_001A88F8(); // the update every results overlay shares

    /* 0x00 */ // pointer to the virtual base cBackdropOverlay
    /* 0x04 */ char Unknown04[8];
    /* 0x0C */ tResultsEntry Entries[5];
    /* 0x34 */ int Unknown34;
    /* 0x38 */ int Unknown38;
    /* 0x3C */ int Unknown3C;
    /* 0x40 */ int Unknown40;
    // Inline members, declared in the reverse of their retail address order.
    float func_001BFC40(int index) const { return D_00338550[index + 1] - D_00338550[index]; }
    void func_001BFC10(int index, float delta) { D_00338550[index + 1] = D_00338550[index] + delta; }
    float func_001BFBF8(int index) const { return D_00338598[index]; }
    void func_001BFBE0(int index, float value) { D_00338598[index] = value; }
    float func_001BFBB0(int index) const { return D_00338598[index + 1] - D_00338598[index]; }
    void func_001BFB80(int index, float delta) { D_00338598[index + 1] = D_00338598[index] + delta; }
    int func_001BFB68(int index) const { return D_003384D0[index]; }
    void func_001BFB50(int index, int value) { D_003384D0[index] = value; }
    const unsigned short* func_001BFB40() const { return D_0033C9C0; }
    unsigned short* func_001BFB30() { return D_0033C9C0; }
    void func_001BFB20(const char* text) { func_0017CCB8(D_0033C9C0, text); }
    void func_001BFB10(const unsigned short* text) { func_0017CC80(D_0033C9C0, text); }
    const unsigned short* func_001BFAF8(int index) const { return D_0033C5C0[index]; }
    unsigned short* func_001BFAE0(int index) { return D_0033C5C0[index]; }
    void func_001BFAC8(int index, const char* text) { func_0017CCB8(D_0033C5C0[index], text); }
    void func_001BFAB0(int index, const unsigned short* text) { func_0017CC80(D_0033C5C0[index], text); }
    const unsigned short* func_001BFA90(int group, int index) const { return D_003385C0[group][index]; }
    unsigned short* func_001BFA70(int group, int index) { return D_003385C0[group][index]; }
    void func_001BFA50(int group, int index, const char* text) { func_0017CCB8(D_003385C0[group][index], text); }
    void func_001BFA30(int group, int index, const unsigned short* text)
    {
        func_0017CC80(D_003385C0[group][index], text);
    }
    // These four format a number into a text of the table; defined in the unit (their string literals would
    // otherwise be emitted in every build of it).
    void func_001BFA08(int group, int index, int value);
    void func_001BF9D8(int group, int index, int value, const char* suffix);
    void func_001BF980(int group, int index, float value);
    void func_001BF918(int group, int index, const char* suffix, float value);
};

// The overlays derived from cResultsOverlay (RTTI names; the type-info functions call cResultsOverlay's). Only their
// inline members are declared.
class cHelpRaceOverlay : public cResultsOverlay {
public:
    virtual ~cHelpRaceOverlay();
    virtual void func_001C0060();
    virtual void func_001A88F8();
    virtual void func_001C0050(int arg);
    cHelpRaceOverlay* func_001BECD0() { return this; }
};

class cUnlockedOverlay : public cResultsOverlay {
public:
    virtual ~cUnlockedOverlay();
    virtual void func_001A88F8();
};

class cViewHiScoresOverlay : public cResultsOverlay {
public:
    virtual ~cViewHiScoresOverlay();
    virtual void func_001A88F8();
};

class cNextRaceOverlay : public cResultsOverlay {
public:
    virtual ~cNextRaceOverlay();
    virtual void func_001A88F8();
    cNextRaceOverlay* func_001BEF00() { return this; }
};

#endif /* UI_RESULTSOVERLAY_H */
