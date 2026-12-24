#ifndef AI_TRICKNAME_H
#define AI_TRICKNAME_H

// The parts of a trick's name, each an index into its own string table. Class and member names are SSX 3's; the
// layout and the table each member picks from are Tricky's (gGenTrickName). Size 0x8.
struct tTrickNameDef {
    unsigned int special : 8;
    unsigned int grab : 8;
    unsigned int lateGrab : 8;
    unsigned int spin : 4;
    unsigned int postSpin : 4;
    unsigned int monster : 4;
    unsigned int railSpin : 4;
    unsigned int flip : 4;
    unsigned int rail : 4;
    unsigned int takeoff : 4;
    unsigned int land : 4;
    unsigned int reps : 3;
    unsigned int orient : 3;
    unsigned int toLate : 2;
};

// A trick of the lessons (an entry of the table gTrickKeys). Size 0x1C.
// Descriptive name: A trick of the lessons, an entry of gTrickKeys.
struct tTrickKey {
    /* 0x00 */ tTrickNameDef Name;
    /* 0x08 */ short Spins; // descriptive names: full turns and half turns, below zero the other way
    /* 0x0A */ short Flips;
    /* 0x0C */ short Rail;
    /* 0x0E */ short Unknown0E;
    /* 0x10 */ short Unknown10; // whether the first grab takes the tweak buttons
    /* 0x12 */ short Unknown12; // the same for the second
    /* 0x14 */ int Grab;        // descriptive names: inputs, 26 for none
    /* 0x18 */ int NextGrab;
};
// Descriptive name: The keys of each lesson trick, by rider and trick. In ai/trickinfo.
extern tTrickKey gTrickKeys[12][30];
// Descriptive name: a trick of the tutorial's trick file, to read.
const tTrickKey* getTrickDef(int page, int index);

void gGenTrickName(char* destBuf, const tTrickNameDef* name);

#endif /* AI_TRICKNAME_H */
