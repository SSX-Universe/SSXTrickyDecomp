#ifndef BX_BXUTIL_H
#define BX_BXUTIL_H

class cBxReplayFrame;

// A random number generator with a state of 192 bits (SSX 3's names). The game has one for everything (BXrandom) and one
// for the riders and what else a replay has to repeat (AIrandom), whose state the replay keeps.
class cRandom {
public:
    cRandom() { init(); }

    void init();
    void seed(unsigned int seed);
    unsigned int random();
    // Descriptive names: save the state to a replay frame and restore it.
    void writeToReplayFrame(cBxReplayFrame* data);
    void readFromReplayFrame(cBxReplayFrame* data);

    /* 0x00 */ unsigned int Seed[6];
};

extern cRandom BXrandom;
extern cRandom AIrandom;

void BXsrand(unsigned int seed);
unsigned int BXrand();
// Descriptive name: seeds the AI's random numbers.
void seedAIRandom(unsigned int seed);
unsigned int _AIrand();
float AIfrand(float lo, float hi);
float AIrangernd(float c, float r);
// Descriptive name: saves the state of the AI's random numbers to a replay frame.
void saveAIRandom(cBxReplayFrame* data);
// Descriptive name: takes the state of the AI's random numbers from a replay frame.
void restoreAIRandom(cBxReplayFrame* data);

// A random float in [0, range), from the mantissa of a BXrand value (SSX 3's name).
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

// The game's own printf; empty in retail.
void debug_printf(const char* format, ...);

#endif /* BX_BXUTIL_H */
