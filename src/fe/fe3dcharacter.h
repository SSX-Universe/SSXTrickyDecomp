#ifndef FE_FE3DCHARACTER_H
#define FE_FE3DCHARACTER_H

#include "ui/uidef.h"

class cBoarder;
class tAIUnknownEntry;

// The front end's character thing (unit `fe/fe3dcharacter`): a rider shown in a menu. The class name, base and
// 28 vtable slots come from the RTTI; SSX 3 has no 3D front end, so the member names are placeholders.

// Which rider a character shows: an index into the rider table (0x331EA8, twelve entries). It has to be an enum:
// fillEntry keeps it in a register across stores to int members, which the compiler only does for a type of its own.
// Descriptive name: the real one isn't known.
enum tFE3DCharacterRider {
    FE3D_CHARACTER_RIDER_COUNT = 12 // descriptive
};

// A menu light rig: an ambient colour and three coloured directional lights, whose directions are worked out from
// the angles in degrees. getPlainLights and getBrightLights fill in two rigs and blendLights blends them. The member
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
    virtual void render(int value);
    virtual void update();

    // Descriptive name: gives the board and the outfit shown to the player.
    void applyLooks(int value);
    // Descriptive name: fills in what the boarder is loaded with, from the rider and the looks.
    void fillEntry();
    // Descriptive name: starts to load the boarder with the looks shown.
    void startLoad();
    // Descriptive name: cancels the boarder's load and frees him.
    void cancelLoad();
    // Descriptive name: makes the boarder's textures.
    void createTextures();
    // Descriptive name: moves the blend between the two light rigs and works out the lights' directions.
    void updateLights();
    void func_002661E8(char value);
    void func_002661F0();
    int func_002663E8();
    // Descriptive name: fills in the plain light rig.
    void getPlainLights(tFE3DCharacterLights* lights);
    // Descriptive name: fills in the bright light rig.
    void getBrightLights(tFE3DCharacterLights* lights);
    // Descriptive name: Blends two sets of lights by an amount.
    void blendLights(tFE3DCharacterLights* out, const tFE3DCharacterLights* a, const tFE3DCharacterLights* b, float amount);
    // Descriptive name: whether a player can't take an outfit: another has it on the same rider, or he doesn't own it.
    int isBodyBlocked(char first, char id, char bit);
    // Descriptive name: whether a player has this rider in this outfit.
    int isSameBody(char first, char id, char bit);
    // Descriptive name: the next outfit that no other player has on the same rider.
    char findFreeBody(char player, char bit, char step);
    // Descriptive name: whether a player has a board.
    int hasBoard(int player, char bit);
    // Descriptive name: whether a player has an outfit that no other player wears on the same rider.
    int canUseBody(int player, char bit);
    // Descriptive name: takes the player's board and outfit over, if he owns them and they are free.
    void takeLooks(char value);
    // Descriptive name: sets whether the character is lit by the bright lights.
    void setBright(int value);
    // Descriptive name: Changes the character's board and asks for a reload.
    void setBoard(char value);
    // Descriptive name: Changes the character's body and asks for a reload.
    void setBody(char value);
    // Descriptive name: Returns which rider the character is.
    int getRider() { return Rider; }
    void func_00267E40(int value) { Unknown0B8 = value; }
    // Descriptive name: Returns the character's board.
    char getBoard() { return Board; }
    // Descriptive name: Returns the character's body.
    char getBody() { return Body; }

    /* 0xA0 */ char Unknown0A0;
    /* 0xA1 */ char Unknown0A1;
    /* 0xA4 */ int Unknown0A4;
    // Descriptive name: The roster entry the rider's model is loaded with.
    /* 0xA8 */ tAIUnknownEntry* Entry; // what the boarder is loaded with
    // Descriptive name: The rider object that is drawn.
    /* 0xAC */ cBoarder* Boarder;
    // Descriptive name: Which rider it is.
    /* 0xB0 */ tFE3DCharacterRider Rider; // the rider
    /* 0xB4 */ int Unknown0B4; // a handle, -1 when none
    /* 0xB8 */ int Unknown0B8;
    /* 0xC0 */ tFE3DCharacterLights Lights;
    /* 0x150 */ float Unknown150;
    /* 0x154 */ int Unknown154;
    // Descriptive name: The board shown.
    /* 0x158 */ char Board;
    // Descriptive name: The outfit shown.
    /* 0x159 */ char Body;
    /* 0x15C */ int Unknown15C;
    /* 0x160 */ int Unknown160;
};


#endif /* FE_FE3DCHARACTER_H */
