#ifndef FE_FE3DCHARACTER_H
#define FE_FE3DCHARACTER_H

#pragma interface

#include "ui/uidef.h"

class cBoarder;
class tAIUnknownEntry;

// The front end's character thing (unit `fe/fe3dcharacter`): a rider shown in a menu. The class name, base and
// 28 vtable slots come from the RTTI; SSX 3 has no 3D front end, so the member names are placeholders. Inline
// functions have out-of-line copies in the unit (`#pragma implementation` in its .cpp).

// Which rider a character shows: an index into the rider table (0x331EA8, twelve entries). It has to be an enum:
// func_00266208 keeps it in a register across stores to int members, which the compiler only does for a type of its own.
// Descriptive name: the real one isn't known.
enum tFE3DCharacterRider {
    FE3D_CHARACTER_RIDER_COUNT = 12 // descriptive
};

// A menu light rig: an ambient colour and three coloured directional lights, whose directions are worked out from
// the angles in degrees. func_002673F8 and func_00267508 fill in two rigs and blendLights blends them. The member
// names are descriptive.
struct tFE3DCharacterLights {
    /* 0x00 */ tVec4F Ambient;
    /* 0x10 */ float Pitch[3];
    /* 0x1C */ float Yaw[3];
    /* 0x28 */ tVec4F Colors[3];
    /* 0x60 */ t4Vector Directions[3];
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
    void func_00266208();
    void func_00266320();
    void func_00266390();
    void func_002670A0();
    void func_002670E8();
    void func_002661E8(char value);
    void func_002661F0();
    int func_002663E8();
    void func_002673F8(tFE3DCharacterLights* lights);
    void func_00267508(tFE3DCharacterLights* lights);
    // Descriptive name: Blends two sets of lights by an amount.
    void blendLights(tFE3DCharacterLights* out, const tFE3DCharacterLights* a, const tFE3DCharacterLights* b, float amount);
    int func_00267858(char first, char id, char bit);
    int func_00267910(char first, char id, char bit);
    char func_002679A0(char player, char bit, char step);
    int func_00267C70(int player, char bit);
    int func_00267CC0(int player, char bit);
    void func_00267B18(char value);
    void func_002670E0(int value);
    // Descriptive name: Changes the character's board and asks for a reload.
    void setBoard(char value);
    // Descriptive name: Changes the character's body and asks for a reload.
    void setBody(char value);
    // Descriptive name: Returns the character's body.
    char getBody() { return Unknown159; }
    // Descriptive name: Returns the character's board.
    char getBoard() { return Unknown158; }
    void func_00267E40(int value) { Unknown0B8 = value; }
    // Descriptive name: Returns which rider the character is.
    int getRider() { return Unknown0B0; }

    /* 0xA0 */ char Unknown0A0;
    /* 0xA1 */ char Unknown0A1;
    /* 0xA4 */ int Unknown0A4;
    /* 0xA8 */ tAIUnknownEntry* Unknown0A8; // what the boarder is loaded with
    /* 0xAC */ cBoarder* Unknown0AC;
    /* 0xB0 */ tFE3DCharacterRider Unknown0B0; // the rider
    /* 0xB4 */ int Unknown0B4; // a handle, -1 when none
    /* 0xB8 */ int Unknown0B8;
    /* 0xC0 */ tFE3DCharacterLights Lights;
    /* 0x150 */ float Unknown150;
    /* 0x154 */ int Unknown154;
    /* 0x158 */ char Unknown158;
    /* 0x159 */ char Unknown159;
    /* 0x15C */ int Unknown15C;
    /* 0x160 */ int Unknown160;
};


#endif /* FE_FE3DCHARACTER_H */
