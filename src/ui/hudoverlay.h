#ifndef UI_HUDOVERLAY_H
#define UI_HUDOVERLAY_H

#include "ui/overlayman.h"
#include "math/vector.h"

// Where and how one part of the HUD is drawn. Descriptive names.
struct tHUDEntry {
    /* 0x00 */ float X;
    /* 0x04 */ float Y;
    /* 0x08 */ int Flags;
    /* 0x0C */ float ScaleX;
    /* 0x10 */ float ScaleY;
};

// A colour of the scores and the points it starts at. Descriptive names.
struct tScoreColour {
    /* 0x00 */ float Points;
    /* 0x04 */ tARGB Colour;
};

struct tHUDTable {
    /* 0x000 */ tHUDEntry Entries[53];
};

// How one number of the HUD is drawn: D_00338008 has 14 of them. Descriptive name.
struct tHUDScale {
    /* 0x00 */ float Unknown00;
    /* 0x04 */ float Unknown04;
    /* 0x08 */ int Unknown08;
    /* 0x0C */ float Unknown0C;
    /* 0x10 */ float Unknown10; // an angle in degrees
};

// One of the six parts of the second meter: its place and its two pictures. Descriptive names.
struct tHUDLetter {
    /* 0x0 */ int Entry;
    /* 0x4 */ int OffShape;
    /* 0x8 */ int OnShape;
};

struct tHUDRiderScale {
    /* 0x0 */ float Unknown0; // starts at the tHUDScale's
    /* 0x4 */ int Unknown4;
};

// What the HUD keeps for each rider with a view. Descriptive name.
struct tHUDRider {
    /* 0x000 */ float Unknown000;
    /* 0x004 */ int Unknown004; // counts towards the rider's points, 50 at a time
    /* 0x008 */ int Unknown008;
    /* 0x00C */ tHUDRiderScale Unknown00C[14];
    /* 0x07C */ float Unknown07C;
    /* 0x080 */ float Unknown080;
    /* 0x084 */ float Unknown084;
    /* 0x088 */ float Unknown088;
    /* 0x08C */ bool Unknown08C;
    /* 0x090 */ float Unknown090;
    /* 0x094 */ int Unknown094;
    /* 0x098 */ float Unknown098;
    /* 0x09C */ int Unknown09C;
    /* 0x0A0 */ int Unknown0A0;
    /* 0x0A4 */ bool Unknown0A4;
    /* 0x0A8 */ bool Unknown0A8;
    /* 0x0AC */ float Unknown0AC;
    /* 0x0B0 */ float Unknown0B0;
    /* 0x0B4 */ int Unknown0B4;
    /* 0x0B8 */ float Unknown0B8;
    /* 0x0BC */ float Unknown0BC;
    /* 0x0C0 */ bool Unknown0C0;
    /* 0x0C4 */ float Unknown0C4[6]; // one per rider in the race
    /* 0x0DC */ float MarkerDistances[25]; // descriptive name: how far each of the overlay's markers is ahead
};

// RTTI and the vtable at 0x0038DA80 identify overrides of slots 0 and 12 through 16.
class cHUDOverlay : public cScreenOverlay {
public:
    cHUDOverlay();
    virtual ~cHUDOverlay();
    virtual void func_001C0060();
    virtual void func_001C0058();
    virtual void func_001A88F8();
    virtual void func_001C0050(int arg);
    virtual void func_001C0048(int arg);

    void func_001A1968();
    bool func_001A1E50(float position, int type); // whether a marker of this type is within 500 units
    void func_001A1EB0();
    void func_001A2C40(int index, float top, float left, float width, float height); // draws one view's shapes
    void func_001A6860(int index); // picks the layout for one of the views
    float func_001A68F8(float time, float scale); // a bounce that dies out
    void func_001A6AD0(int index);
    int func_001A6AE0();
    tHUDEntry* func_001A6AF0(int index);

    // Descriptive names. getEntry is what func_001A6AF0 does; the others mirror how retail repeats these calls.
    tHUDEntry* getEntry(int index);
    const unsigned short* getText(int id);
    void drawEntry(int shape, const tHUDEntry& entry, float x, float y)
    {
        func_001C0068(shape, x + entry.X, y + entry.Y, entry.Flags, entry.ScaleX, entry.ScaleY);
    }

    /* 0x02C */ int NumMarkers;
    /* 0x030 */ float MarkerPositions[25];
    /* 0x094 */ int MarkerTypes[25];
    /* 0x0F8 */ int Unknown0F8[3]; // three scores, by the course (descriptive)
    /* 0x104 */ unsigned int Unknown104; // one of the three below, by the number of players
    /* 0x108 */ unsigned int Unknown108;
    /* 0x10C */ unsigned int Unknown10C;
    /* 0x110 */ unsigned int Unknown110;
    /* 0x114 */ tHUDRider Riders[4];
    /* 0x614 */ float Unknown614;
};

#endif
