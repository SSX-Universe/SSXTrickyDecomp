#ifndef UI_RESULTSOVERLAY_H
#define UI_RESULTSOVERLAY_H

// The results screen of the unit `ui/overlayman` (RTTI name cResultsOverlay: the string "15cResultsOverlay" in the
// type-info function at 0x1BFD70, which follows its destructor at 0x1BFC70; the destructor has an in-charge flag, so
// cBackdropOverlay is a virtual base). Its inline members format and read the text and number
// tables the results screens fill in (D_003385C0 and D_0033C5C0 are 16-bit text, 0x80 bytes per entry, the first in
// groups of 16; D_0033C9C0 is one more text; the others are number tables). Retail has out-of-line copies of them in
// the unit (#pragma implementation in the .cpp), in the reverse of the declaration order.
#pragma interface

#include "main/memcard.h"
#include "ui/backdropoverlay.h"
#include "ui/overlayman_callees.h"
#include "ui/saveoverlay.h"

// The classes derived from cResultsOverlay keep their data first (the virtual base cBackdropOverlay follows it, so
// the object starts with the pointer to it) and have no vtable of their own: they override slots of cScreenOverlay.

extern const unsigned short* D_003384C0[3];
extern float D_003385BC;
extern unsigned short D_003385C0[8][16][64];
extern unsigned short D_0033C5C0[8][64];
extern unsigned short D_0033C9C0[];
// Descriptive names: where a column of the results puts its text (func_001C0058 of cResultsOverlay). An enum and not an
// int: retail moves the stores of these past the ones around them, which func_001C0050__21cHiScoreRecordOverlayi shows.
enum tResultsAlign {
    kResultsAlignLeft = 0,
    kResultsAlignCentre = 1,
    kResultsAlignRight = 2,
};
extern tResultsAlign D_003384D0[8];
// Descriptive names, from the colours func_001C0058 of cResultsOverlay draws them in. The higher of a cell's row and column
// counts. An enum and not an int: in func_001C0050__20cViewHiScoresOverlayi the stores don't stop a load of an int.
enum tResultsColour {
    kResultsColourNone = -1, // white, like kResultsColourWhite
    kResultsColourYellow = 0,
    kResultsColourOrange = 1,
    kResultsColourWhite = 2,
};
extern tResultsColour D_003384F0[8];   // of each column
extern tResultsColour D_00338510[16];  // of each row
extern float D_00338598[];
extern float D_00338550[17];

// A line of the results screens: a flag and its text.
struct tResultsEntry {
    // Descriptive name: fills in the line. Retail only has it inlined, in every place that fills one.
    void Set(int value, const unsigned short* text)
    {
        Unknown00 = value;
        Unknown04 = text;
    }

    /* 0x00 */ int Unknown00;
    /* 0x04 */ const unsigned short* Unknown04;
};

class cResultsOverlay : public virtual cBackdropOverlay {
public:
    cResultsOverlay();
    virtual ~cResultsOverlay() {}
    void func_001AAE10(float x, float spacing);
    void func_001AAEC0(float x);
    void func_001AB028();
    virtual void func_001C0058();
    void func_001AAE88(); // clears the text tables
    virtual void func_001A88F8(); // the update every results overlay shares

    /* 0x00 */ // pointer to the virtual base cBackdropOverlay
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int Unknown08;
    /* 0x0C */ tResultsEntry Entries[5];
    /* 0x34 */ int Unknown34;
    /* 0x38 */ int Unknown38;
    /* 0x3C */ int Unknown3C;
    /* 0x40 */ int Unknown40;
    /* 0x44 */ int Unknown44;
    /* 0x48 */ int Unknown48;
    /* 0x4C */ int Unknown4C;
    /* 0x50 */ bool Unknown50;
    // Inline members, declared in the reverse of their retail address order.
    float func_001BFC40(int index) const { return D_00338550[index + 1] - D_00338550[index]; }
    void func_001BFC10(int index, float delta) { D_00338550[index + 1] = D_00338550[index] + delta; }
    float func_001BFBF8(int index) const { return D_00338598[index]; }
    void func_001BFBE0(int index, float value) { D_00338598[index] = value; }
    float func_001BFBB0(int index) const { return D_00338598[index + 1] - D_00338598[index]; }
    void func_001BFB80(int index, float delta) { D_00338598[index + 1] = D_00338598[index] + delta; }
    tResultsAlign func_001BFB68(int index) const { return D_003384D0[index]; }
    void func_001BFB50(int index, tResultsAlign value) { D_003384D0[index] = value; }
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

// The overlays derived from cResultsOverlay (RTTI names; the type-info functions call cResultsOverlay's).
// Size 0x39C.
class cHelpRaceOverlay : public cResultsOverlay {
public:
    cHelpRaceOverlay();
    virtual ~cHelpRaceOverlay() {}
    virtual cHelpRaceOverlay* func_001C01A0() { return this; }
    virtual void func_001C0060();
    virtual void func_001A88F8();
    virtual void func_001C0050(int arg);
    virtual void func_001C0048(int arg);
    virtual void func_001C0058();
};

extern const unsigned short* D_00338268[10]; // the text of each kind, for one
extern const unsigned short* D_00338240[10]; // for several

// What the players unlocked in the race. The backdrop is at 0x268.
class cUnlockedOverlay : public cResultsOverlay {
public:
    cUnlockedOverlay();
    virtual ~cUnlockedOverlay() {}
    virtual void func_001C0050(int arg);
    virtual void func_001C0048(int arg);
    virtual void func_001C0060();
    virtual void func_001C0058();
    virtual void func_001A88F8();
    void func_001B5BF8(int kind, int slot); // adds a line for what the player of the slot unlocked

    /* 0x054 */ int Unknown054[4][10]; // per player slot: how many of each kind were unlocked
    /* 0x0F4 */ int Unknown0F4[4][10]; // the last of each kind
    /* 0x194 */ bool Unknown194[4]; // nonzero: the slot unlocked something
    /* 0x1A4 */ int Unknown1A4; // the next line
    /* 0x1A8 */ int Unknown1A8;
    /* 0x1AC */ int Unknown1AC;
    /* 0x1B0 */ const char* Unknown1B0[4]; // the name func_00164918 gives for the slot
    /* 0x1C0 */ const char* Unknown1C0[4]; // the name to show for the slot
    /* 0x1D0 */ int Unknown1D0[10]; // the picture of each kind
    /* 0x1F8 */ int Unknown1F8[28]; // the picture of each line, -1 for none
};

// Size 0x39C.
class cViewHiScoresOverlay : public cResultsOverlay {
public:
    cViewHiScoresOverlay();
    virtual ~cViewHiScoresOverlay() {}
    virtual void func_001C0050(int arg);
    virtual void func_001C0060();
    virtual void func_001A88F8();
};

extern const unsigned short* D_00338290[3];
extern const int D_00390838[3]; // text ids
extern const int D_00390848[3]; // the pictures of the medals

// What the next race needs. The backdrop is at 0x258.
class cNextRaceOverlay : public cResultsOverlay {
public:
    cNextRaceOverlay();
    virtual ~cNextRaceOverlay() {}
    virtual cNextRaceOverlay* func_001C01A8() { return this; }
    virtual void func_001C0050(int arg);
    virtual void func_001C0048(int arg);
    virtual void func_001C0060();
    virtual void func_001C0058();
    virtual void func_001A88F8();
    void func_001B4250();
    void func_001B44C0();
    void func_001B4890();

    /* 0x054 */ unsigned short Unknown054[0x60];
    /* 0x114 */ const unsigned short* Unknown114;
    /* 0x118 */ unsigned short Unknown118[3][32];
    /* 0x1D8 */ bool Unknown1D8;
    /* 0x1DC */ float Unknown1DC;
    /* 0x1E0 */ unsigned short Unknown1E0[20];
    /* 0x208 */ unsigned short Unknown208[20];
    /* 0x230 */ unsigned short Unknown230[20];
};

// A list of records a player got into (0x10 bytes).
struct tHiScoreRecord {
    /* 0x00 */ int Unknown00; // the player's pad, -1 ends the list
    /* 0x04 */ int Unknown04;
    /* 0x08 */ tAIUnknownCoursePart* Unknown08;
    /* 0x0C */ tAIUnknownCourseEntry* Unknown0C; // the player's entry in it
};
extern tHiScoreRecord D_0032ECA0[];

extern float D_00338214; // a counter from 0 to 30 for the animation of func_001A91C8
extern float D_00338218; // the width of a character's cell
extern float D_0033821C; // its height
extern float D_00338224; // the y of the first row
extern char D_003382A0[3][14]; // the characters a name can have; 0x64 deletes one and 0x65 ends

// The entry of a new record. The backdrop is at 0x118.
class cHiScoreRecordOverlay : public cResultsOverlay {
public:
    cHiScoreRecordOverlay();
    virtual ~cHiScoreRecordOverlay() {}
    virtual void func_001C0050(int arg);
    virtual void func_001C0048(int arg);
    virtual void func_001C0060();
    virtual void func_001C0058();
    virtual void func_001A88F8();
    int func_001B81B8();

    /* 0x054 */ float Unknown054;
    /* 0x058 */ int Unknown058; // the row of the selected character
    /* 0x05C */ int Unknown05C; // its column
    /* 0x060 */ int Unknown060; // the length of the name
    /* 0x064 */ char Unknown064[0xC]; // the name
    /* 0x070 */ unsigned short Unknown070[0x50];
    /* 0x110 */ int Unknown110;
    /* 0x114 */ bool Unknown114; // the next character replaces the name
};

// Descriptive name: a rider's line of the results. Size 0x78.
struct tResultsRider {
    /* 0x00 */ int Unknown00; // the player slot
    /* 0x04 */ int Unknown04; // the first text group (column)
    /* 0x08 */ char Unknown08[0x6E]; // a trick's name, from gGenTrickName
};

extern const unsigned short* D_003384B0[3];
extern tResultsRider D_003382D0[4];
extern const float D_00390810[]; // the x of the marker of each place
extern const int D_00390828[3]; // the picture of each medal

// The results of a race: it is a results screen and a memory card screen at once. The backdrop is at 0x10C, the
// cSaveOverlay part at 0x454, the cResultsOverlay part at 0x88C.
class cRaceResultsOverlay : public virtual cSaveOverlay, public virtual cResultsOverlay {
public:
    cRaceResultsOverlay();
    virtual ~cRaceResultsOverlay() {}
    virtual cRaceResultsOverlay* func_001C01D0() { return this; }
    virtual void func_001D3AF8() { SettingsWriteStart(); }
    virtual int callbackWriteUpdate(int remaining) { return 0; }
    virtual void callbackWriteEnd() {}
    virtual void func_001D3AE0() {}
    virtual void func_001C0050(int arg);
    virtual void func_001C0048(int arg);
    virtual void func_001C0060();
    virtual void func_001C0058();
    virtual void func_001A88F8();
    void func_001AF950();
    void func_001B0188();
    void func_001B07F8();
    void func_001B0BB8();
    int func_001B0998(tResultsRider* rider);
    int func_001B1278(tResultsRider* rider, int line);
    void func_001B2158(tResultsRider* rider, int align, float x, float y, float width, float height);
    void func_001B16F0();
    void func_001B1AA8();
    void func_001B1BA8();

    /* 0x00 */ // pointers to the virtual bases cResultsOverlay and cSaveOverlay
    /* 0x08 */ int Unknown08;
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ int Unknown10; // the number of lines the menu has once it can be used
    /* 0x14 */ float Unknown14;
    /* 0x18 */ float Unknown18;
    /* 0x1C */ int Unknown1C;
    /* 0x20 */ unsigned short Unknown20[0x50];
    /* 0xC0 */ int UnknownC0;
    /* 0xC4 */ int UnknownC4;
    /* 0xC8 */ bool UnknownC8;
    /* 0xCC */ int UnknownCC;
    /* 0xD0 */ int UnknownD0[4];
    /* 0xE0 */ char UnknownE0[8];
    /* 0xE8 */ int UnknownE8; // the number of entries of UnknownD0
    /* 0xEC */ char UnknownEC[0x20];
};

#endif /* UI_RESULTSOVERLAY_H */
