#ifndef AI_BOARDERSTATE_H
#define AI_BOARDERSTATE_H

#include "main/gamedata.h"
#include "math/vector.h"

// A slot of a rider: 0x20 bytes, the byte at 0x0 is read by func_0016C228.
class tAIUnknownSlot {
public:
    /* 0x00 */ signed char Unknown00;
    /* 0x01 */ signed char Unknown01;
    /* 0x02 */ signed char Unknown02;
    /* 0x03 */ signed char Unknown03;
    /* 0x04 */ signed char Unknown04;
    /* 0x05 */ unsigned char Unknown05;
    /* 0x06 */ unsigned short Unknown06;
    /* 0x08 */ unsigned short Unknown08;
    /* 0x0A */ unsigned short Unknown0A;
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ char Unknown10[0x10];
};

// The rider's second base (RTTI name "13cBoarderState", type-info function 0x123278), the object at 0x10 of the
// rider (the state constructor 0x122F10 and the rider's own code reach its members as this+0x10+offset). Its
// RTTI base is cReplayRecordHeader, whose members are listed here until that class is declared. 0x460 bytes:
// the rider's own members start at 0x470. The members keep the names of their offset in the rider (the offset
// comment is the one in the state), as the units that read them through a cBoarder do.
class cBoarderState {
public:
    /* 0x000 */ char Unknown010[0xC];
    /* 0x00C */ float Unknown1C;
    /* 0x010 */ char Unknown020[0x4];
    /* 0x014 */ float Unknown24;
    /* 0x018 */ char Unknown028[0x4];
    /* 0x01C */ int Unknown2C;
    /* 0x020 */ int Unknown30;
    /* 0x024 */ float Unknown34;
    /* 0x028 */ int Unknown38;
    /* 0x02C */ int Unknown3C;
    /* 0x030 */ char Unknown040[0x10];
    /* 0x040 */ tAIUnknownSlot Slots[6];
    /* 0x100 */ char Unknown110[0x4];
    /* 0x104 */ int Unknown114;
    /* 0x108 */ int Unknown118;
    /* 0x10C */ int Unknown11C;
    /* 0x110 */ int Unknown120; // the slot in use
    /* 0x114 */ int Unknown124;
    /* 0x118 */ int Unknown128;
    /* 0x11C */ float Unknown12C;
    /* 0x120 */ float Unknown130;
    /* 0x124 */ float Unknown134;
    /* 0x128 */ float Unknown138;
    /* 0x12C */ int Unknown13C;
    /* 0x130 */ t4vect Unknown140; // 16-byte aligned: the state starts at 0x10 of the rider, not at 4
    /* 0x140 */ t4vect Unknown150;
    /* 0x150 */ char Unknown160[0xC];
    /* 0x15C */ int Unknown16C;
    /* 0x160 */ char Unknown170[0x48];
    /* 0x1A8 */ int Unknown1B8;
    /* 0x1AC */ char Unknown1BC[0x2C];
    /* 0x1D8 */ int Unknown1E8;
    /* 0x1DC */ int Unknown1EC;
    /* 0x1E0 */ char Unknown1F0[0x150];
    /* 0x330 */ int Unknown340;
    /* 0x334 */ float Unknown344;
    /* 0x338 */ int Unknown348;
    /* 0x33C */ char Unknown34C[0x28];
    /* 0x364 */ float Unknown374;
    /* 0x368 */ char Unknown378[4];
    /* 0x36C */ float Unknown37C;
    /* 0x370 */ float Unknown380;
    /* 0x374 */ char Unknown384[0x20];
    /* 0x394 */ int Unknown3A4;
    /* 0x398 */ char Unknown3A8[0x1C];
    /* 0x3B4 */ int Unknown3C4;
    /* 0x3B8 */ char Unknown3C8[0x50];
    /* 0x408 */ int Unknown418;
    /* 0x40C */ int Unknown41C;
    /* 0x410 */ int Unknown420;
    /* 0x414 */ int Unknown424;
    /* 0x418 */ int Unknown428;
    /* 0x41C */ int Unknown42C;
    /* 0x420 */ char Unknown430[0x18];
    /* 0x438 */ float Unknown448;
    /* 0x43C */ int Unknown44C;
    /* 0x440 */ char Unknown450[0x10];
    /* 0x450 */ int Unknown460;
    /* 0x454 */ tAIUnknownEntry* Unknown464;
    /* 0x458 */ char Unknown468[8];
};

#endif /* AI_BOARDERSTATE_H */
