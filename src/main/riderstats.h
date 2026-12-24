#ifndef MAIN_RIDERSTATS_H
#define MAIN_RIDERSTATS_H

// Descriptive names: the columns of kTrickInputs.
enum tTrickInputColumn {
    kTrickCol_Input = 0, // the grab the player asks for, an eInputStates
    kTrickCol_Grab = 1, // and its animations
    kTrickCol_Tweak = 2,
    kTrickCol_Uber = 3, // kAID_Invalid for a grab without one
    kNumTrickCols = 4,

    kNumTrickRows = 15 // the grabs of one trick set
};
// Descriptive name: the trick inputs, by trick set and board kind. The first four grabs of each are the basic ones.
extern int kTrickInputs[12][3][kNumTrickRows][kNumTrickCols];

// An outfit as the custom body screen lists it, seven for each character.
struct tFE3DOutfit {
    /* 0x0 */ const char* Name;
    /* 0x4 */ int Unknown4;
};
// Descriptive name: The seven outfits of each character.
extern tFE3DOutfit kCharacterOutfits[][7];
// Descriptive name: one of a character's outfits. The same shape as riderBoard() in main/gamedata.h: retail adds both
// offsets to each other after the table's address went to the second one, which our compiler only gives through an
// inline.
inline const tFE3DOutfit& characterOutfit(int character, int outfit)
{
    return kCharacterOutfits[character][outfit];
}

// Descriptive name: Set by the Mallora cheat.
extern int gCheatMallora;

#endif /* MAIN_RIDERSTATS_H */
