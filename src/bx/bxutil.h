#ifndef BX_BXUTIL_H
#define BX_BXUTIL_H

// Pseudo-random number generator: a 192-bit add-with-carry state, as in the SSX 3 decomp's bx/bxutil.h. The
// game keeps one per stream (BXrandom, AIrandom, GMrandom) so replays and network games can save and restore
// each one.
class cRandom {
public:
    unsigned int random();

    /* 0x00 */ unsigned int Seed[6];
};

extern cRandom BXrandom; // 0x00345E58

unsigned int BXrand();

#endif /* BX_BXUTIL_H */
