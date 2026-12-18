#ifndef FE_FE3DCHARACTER_H
#define FE_FE3DCHARACTER_H

#pragma interface

#include "ui/uidef.h"

class cAIUnknownBoarder;

// The front end's character thing (unit `_Unknown/tu_00265ED8`): a rider shown in a menu. The class name, base and
// 28 vtable slots come from the RTTI; SSX 3 has no 3D front end, so the member names are placeholders. Inline
// functions have out-of-line copies in the unit (`#pragma implementation` in its .cpp).

// What the character keeps at 0xA8 (unnamed): a 0x84-byte record the constructor allocates, freed with the thing.
struct tFE3DCharacterData {
    /* 0x00 */ char Unknown00[0x84];
};

// A rider and board in a menu. The two bytes at 0x158 and 0x159 are the rider's looks (the screens set them one
// at a time; a changed value sets the flag after it). Size 0x170 or more.
class cFE3DCharacter : public cFE3DThing {
public:
    cFE3DCharacter(int value);
    virtual ~cFE3DCharacter();
    virtual void unknownSlot10(int value);
    virtual void unknownSlot12();

    void func_00266190(int value);
    void func_002661E8(char value);
    void func_002670E0(int value) { Unknown154 = value; }
    void func_00267C20(char value);
    void func_00267C48(char value);
    char func_00267E30() { return Unknown159; }
    char func_00267E38() { return Unknown158; }
    void func_00267E40(int value) { Unknown0B8 = value; }
    int func_00267E48() { return Unknown0B0; }

    /* 0xA0 */ char Unknown0A0;
    /* 0xA1 */ char Unknown0A1;
    /* 0xA4 */ int Unknown0A4;
    /* 0xA8 */ tFE3DCharacterData* Unknown0A8;
    /* 0xAC */ cAIUnknownBoarder* Unknown0AC;
    /* 0xB0 */ int Unknown0B0;
    /* 0xB4 */ int Unknown0B4; // a handle, -1 when none
    /* 0xB8 */ int Unknown0B8;
    /* 0xBC */ char UnknownBC[0x94];
    /* 0x150 */ float Unknown150;
    /* 0x154 */ int Unknown154;
    /* 0x158 */ char Unknown158;
    /* 0x159 */ char Unknown159;
    /* 0x15C */ int Unknown15C;
    /* 0x160 */ int Unknown160;
};

// Unnamed functions of the game data record (the global D_0032B390) the character calls.
void func_00164E78(void* game, int value, char index);
void func_00164DF8(void* game, int value, char index);

#endif /* FE_FE3DCHARACTER_H */
