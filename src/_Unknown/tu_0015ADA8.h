#ifndef UNKNOWN_TU_0015ADA8_H
#define UNKNOWN_TU_0015ADA8_H

#include "common.h"

class cBoarder;

// Which of the tables below has a sequence's animation. Descriptive names. An enum, as the order of the stores in
// initAnimMap needs a type of its own (99.2% with an int).
enum tRiderSequenceKind {
    KIND_BOARD = 0,  // gBoardSequenceAnims
    KIND_RIDER = 1,  // gRiderSequenceAnims
    KIND_SINGLE = 2, // gSequenceAnims
    KIND_RANDOM = 3, // gSequenceVariants
    KIND_NONE = 4,   // not filled in yet
};

// How a rider sequence is played; the numbers of the sequences are the index. Descriptive name.
struct tRiderSequenceInfo {
    /* 0x00 */ int Unknown00; // what kind of sequence it is (getCurrentAnimCategory)
    /* 0x04 */ tRiderSequenceKind Kind; // descriptive name
    /* 0x08 */ int UpdateType;
    /* 0x0C */ int EndType; // descriptive name: what follows when it has ended
    /* 0x10 */ int Layer;
    /* 0x14 */ int Unknown14; // frames to fade in over
    /* 0x18 */ int Unknown18;
};
// Descriptive name: The kind and data of each rider animation sequence.
extern tRiderSequenceInfo gRiderSequenceInfo[];

// The variants of a sequence of kind 3, one of which is picked at random. Descriptive name. mapAIDToGAD loads both halves with one
// lw, which takes an int's alignment; initAnimMap counts as with a short.
struct tRiderSequenceVariants {
    /* 0x0 */ int First : 16;
    /* 0x2 */ short Count;
};

// Descriptive name: The animation of each sequence, for each kind of board.
extern int gBoardSequenceAnims[767][3];                  // kind 0: the animation for each value of cBoarder's 0x420
// Descriptive name: The animation of each rider, by sequence.
extern int gRiderSequenceAnims[767][12];                 // kind 1: the animation for each rider
// Descriptive name: The animation of each sequence that has only one.
extern int gSequenceAnims[767];                     // kind 2: the animation
// Descriptive name: The variants of each sequence that has several.
extern tRiderSequenceVariants gSequenceVariants[767];  // kind 3: its variants in gVariantAnims
// Descriptive name: The animation of each variant, for each kind of board.
extern int gVariantAnims[49][3];                   // like gBoardSequenceAnims, for each variant

int mapAIDToGAD(int id, cBoarder* rider); // the animation of a sequence for a rider
// Descriptive name: fills the tables that say which animation plays for each animation id.
void initAnimMap();                       // fills the tables

#endif /* UNKNOWN_TU_0015ADA8_H */
