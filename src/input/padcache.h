#ifndef INPUT_PADCACHE_H
#define INPUT_PADCACHE_H

#include "common.h"

// A pad as the menu system reads it. Only the members used by decompiled code are declared.
class cPadDevice {
public:
    /* 0x00 */ char Unknown00[0x10];
    /* 0x10 */ int Unknown10;
    /* 0x14 */ char Unknown14[0x18];
    /* 0x2C */ int Unknown2C;
};

// Buffers pad input between frames. Only the members used by decompiled code are declared.
class cPadCache {
public:
    cPadDevice* GetPad(int pad);
    int func_0017A840(int* pad);

    /* 0x00 */ char Unknown00[0x14];
    /* 0x14 */ int NumPads;
    /* 0x18 */ cPadDevice* Pads[4];
};

// The object behind the game's input global (unnamed): holds the pad cache.
class cInputUnknown {
public:
    /* 0x00 */ char Unknown00[0x24];
    /* 0x24 */ cPadCache* PadCache;
    /* 0x28 */ char Unknown28[0x30];
    /* 0x58 */ int Unknown58;
};

extern cInputUnknown* D_00337C58;

#endif /* INPUT_PADCACHE_H */
