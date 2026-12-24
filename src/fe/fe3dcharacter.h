#ifndef FE_FE3DCHARACTER_H
#define FE_FE3DCHARACTER_H

#include "ui/uidef.h"

class cBoarder;
class tRosterEntry;

// The front end's character thing (unit `fe/fe3dcharacter`): a rider shown in a menu. The class name, base and
// 28 vtable slots come from the RTTI; SSX 3 has no 3D front end, so the member names are placeholders.

// Which rider a character shows: an index into gRiderRecords. A type of its own, or fillEntry doesn't match.
// Descriptive name: the real one isn't known.
enum tFE3DCharacterRider {
    FE3D_CHARACTER_RIDER_COUNT = 12 // descriptive
};

// Descriptive name: which animation a character plays in the front end.
enum tFE3DCharacterAnim {
    kCharacterAnim_Init = 0,       // stands still
    kCharacterAnim_Transition = 1, // one of four, then on to the cycle
    kCharacterAnim_Cycle = 2,
    kCharacterAnim_None = 3
};

// The lights of a character: an ambient colour and three coloured lights, whose directions are worked out from the angles
// in degrees. The member names are descriptive.
struct tFE3DCharacterLights {
    /* 0x00 */ tARGB Ambient;
    /* 0x10 */ float Pitch[3];
    /* 0x1C */ float Yaw[3];
    /* 0x28 */ tARGB Colors[3];
    /* 0x60 */ t4Vector Directions[3];
};

// A rider with a board in a menu. Size 0x170 or more.
class cFE3DCharacter : public cFE3DThing {
public:
    cFE3DCharacter(int rider);
    virtual ~cFE3DCharacter();
    virtual void render(int parentMatrix);
    virtual void update();

    // Descriptive name: gives the board and the outfit shown to the player.
    void applyLooks(int player);
    // Descriptive name: fills in what the boarder is loaded with, from the rider and the looks.
    void fillEntry();
    // Descriptive name: starts to load the boarder with the looks shown.
    void startLoad();
    // Descriptive name: cancels the boarder's load and frees the models.
    void cancelLoad();
    // Descriptive name: makes the boarder's textures.
    void createTextures();
    // Descriptive name: moves the blend between the two light rigs and works out the lights' directions.
    void updateLights();
    // Descriptive name: sets the animation to play next, a tFE3DCharacterAnim.
    void setAnim(char anim);
    // Descriptive name: stops the animation.
    void resetAnim();
    // Descriptive name: whether the boarder's models are loaded.
    int isLoaded();
    // Descriptive name: fills in the plain light rig.
    void getPlainLights(tFE3DCharacterLights* lights);
    // Descriptive name: fills in the bright light rig.
    void getBrightLights(tFE3DCharacterLights* lights);
    // Descriptive name: Blends two sets of lights by an amount.
    void blendLights(tFE3DCharacterLights* out, const tFE3DCharacterLights* a, const tFE3DCharacterLights* b, float amount);
    // Descriptive name: whether a player can't take an outfit: another has it on the same rider, or it isn't unlocked.
    int isBodyBlocked(char slot, char otherSlot, char body);
    // Descriptive name: whether a player has this rider in this outfit.
    int isSameBody(char slot, char otherSlot, char body);
    // Descriptive name: the next outfit that no other player has on the same rider.
    char findFreeBody(char player, char body, char step);
    // Descriptive name: whether a player has a board.
    int hasBoard(int player, char board);
    // Descriptive name: whether a player has an outfit that no other player wears on the same rider.
    int canUseBody(int player, char body);
    // Descriptive name: takes the player's board and outfit over, if they are unlocked and free.
    void takeLooks(char player);
    // Descriptive name: sets whether the character is lit by the bright lights.
    void setBright(int bright);
    // Descriptive name: Changes the character's board and asks for a reload.
    void setBoard(char board);
    // Descriptive name: Changes the character's body and asks for a reload.
    void setOutfit(char body);
    // Descriptive name: Returns which rider the character is.
    int getRider() { return Rider; }
    // Descriptive name: Sets the character's place on the circle of the selection screen.
    void setPlace(int place) { Place = place; }
    // Descriptive name: Returns the character's board.
    char getBoard() { return Board; }
    // Descriptive name: Returns the character's body.
    char getOutfit() { return Body; }

    // Descriptive name: The animation that plays, a tFE3DCharacterAnim.
    /* 0xA0 */ char Anim;
    // Descriptive name: The animation to change to.
    /* 0xA1 */ char NextAnim;
    // Descriptive name: Whether the board is drawn at the rider's feet; otherwise it is moved out of view.
    /* 0xA4 */ int ShowBoard;
    // Descriptive name: The roster entry the boarder is loaded with.
    /* 0xA8 */ tRosterEntry* Entry;
    // Descriptive name: The rider object that is drawn.
    /* 0xAC */ cBoarder* Boarder;
    // Descriptive name: Which rider it is.
    /* 0xB0 */ tFE3DCharacterRider Rider;
    // Descriptive name: The handle of the boarder's load, -1 for none.
    /* 0xB4 */ int LoadHandle;
    // Descriptive name: The place on the circle of twelve in the selection screen, -1 for none.
    /* 0xB8 */ int Place;
    /* 0xC0 */ tFE3DCharacterLights Lights;
    // Descriptive name: How far the lights are between plain (0) and bright (1).
    /* 0x150 */ float LightBlend;
    // Descriptive name: Whether the lights go towards bright.
    /* 0x154 */ int Bright;
    // Descriptive name: The board shown.
    /* 0x158 */ char Board;
    // Descriptive name: The outfit shown.
    /* 0x159 */ char Body;
    // Descriptive name: Whether another board has to be loaded.
    /* 0x15C */ int BoardChanged;
    // Descriptive name: Whether another outfit has to be loaded.
    /* 0x160 */ int BodyChanged;
};


#endif /* FE_FE3DCHARACTER_H */
