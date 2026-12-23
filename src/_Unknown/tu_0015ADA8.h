#ifndef UNKNOWN_TU_0015ADA8_H
#define UNKNOWN_TU_0015ADA8_H

#include "common.h"

class cBoarder;

// Which of the tables below has a sequence's animation. Descriptive names. An enum, as the order of the stores in
// func_0015AEC0 needs a type of its own (99.2% with an int).
enum tRiderSequenceKind {
    KIND_BOARD = 0,  // D_003C0BD0
    KIND_RIDER = 1,  // D_003C2FC8
    KIND_SINGLE = 2, // D_003BFFD0
    KIND_RANDOM = 3, // D_003BF180
    KIND_NONE = 4,   // not filled in yet
};

// How a rider sequence is played; the numbers of the sequences are the index. Descriptive name.
struct tRiderSequenceInfo {
    /* 0x00 */ int Unknown00; // what kind of sequence it is (func_0015EEC0)
    /* 0x04 */ tRiderSequenceKind Kind; // descriptive name
    /* 0x08 */ int UpdateType;
    /* 0x0C */ int EndType; // descriptive name: what follows when it has ended
    /* 0x10 */ int Layer;
    /* 0x14 */ int Unknown14; // frames to fade in over
    /* 0x18 */ int Unknown18;
};
extern tRiderSequenceInfo D_00325FA8[];

// The variants of a sequence of kind 3, one of which is picked at random. Descriptive name. func_0015ADA8 loads both halves with one
// lw, which takes an int's alignment; func_0015AEC0 counts as with a short.
struct tRiderSequenceVariants {
    /* 0x0 */ int First : 16;
    /* 0x2 */ short Count;
};

extern int D_003C0BD0[767][3];                  // kind 0: the animation for each value of cBoarder's 0x420
extern int D_003C2FC8[767][12];                 // kind 1: the animation for each rider
extern int D_003BFFD0[767];                     // kind 2: the animation
extern tRiderSequenceVariants D_003BF180[767];  // kind 3: its variants in D_003BFD80
extern int D_003BFD80[49][3];                   // like D_003C0BD0, for each variant

int func_0015ADA8(int id, cBoarder* rider); // the animation of a sequence for a rider
void func_0015AEC0();                       // fills the tables

#endif /* UNKNOWN_TU_0015ADA8_H */
