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

// A random float in [0, range), from the mantissa of a BXrand value (as in SSX 3's bx/bxutil.h).
inline float frand(float range)
{
    union {
        unsigned int i;
        float f;
    } value;
    value.i = (BXrand() & 0x7FFFFF) | 0x3F800000;
    return (value.f - 1.0f) * range;
}

// A random float in [lo, hi).
inline float frand(float lo, float hi)
{
    union {
        unsigned int i;
        float f;
    } value;
    value.i = (BXrand() & 0x7FFFFF) | 0x3F800000;
    return lo + (hi - lo) * (value.f - 1.0f);
}

#endif /* BX_BXUTIL_H */
