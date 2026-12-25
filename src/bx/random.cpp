#include "common.h"
#include "bx/bxobjnode.h"
#include "bx/bxutil.h"
#include "render/dmautil.h"
#include "string.h"
#include "eeregs.h"
#ifdef SKIP_ASM
#include "util/menu.h" // for the type name of cErrorMenu, which is in this file's .rodata
#endif

// What the state starts with (SSX 3's name).
extern const unsigned int InitSeed[6] = { 0xF22D0E56, 0x883126E9, 0xC624DD2F, 0x0702C49C, 0x9E353F7D, 0x6FDF3B64 };

INCLUDE_ASM("bx/random", init__7cRandom);
#ifdef SKIP_ASM
void cRandom::init()
{
    MEM_copy(Seed, InitSeed, sizeof(Seed));
}
#endif

INCLUDE_ASM("bx/random", writeToReplayFrame__7cRandomP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRandom::writeToReplayFrame(cBxReplayFrame* frame)
{
    frame->write(reinterpret_cast<const char*>(Seed), sizeof(Seed));
}
#endif

INCLUDE_ASM("bx/random", readFromReplayFrame__7cRandomP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRandom::readFromReplayFrame(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(Seed), sizeof(Seed));
}
#endif

INCLUDE_ASM("bx/random", random__7cRandom);
#ifdef SKIP_ASM
// The state is a 192-bit number whose highest word is Seed[0]. This adds it to itself shifted by one word, then counts it up
// by one, and returns the highest word.
unsigned int cRandom::random()
{
    unsigned int sum = Seed[5] + Seed[4];
    unsigned int carry = sum < Seed[5] || sum < Seed[4];
    Seed[4] = sum;
    sum = sum + Seed[3] + carry;
    carry = sum < Seed[3];
    Seed[3] = sum;
    sum = sum + Seed[2] + carry;
    carry = sum < Seed[2];
    Seed[2] = sum;
    sum = sum + Seed[1] + carry;
    carry = sum < Seed[1];
    Seed[1] = sum;
    sum = sum + Seed[0] + carry;
    Seed[0] = sum;

    if (++Seed[5] == 0 && ++Seed[4] == 0 && ++Seed[3] == 0 && ++Seed[2] == 0 && ++Seed[1] == 0) {
        ++Seed[0];
        ++sum;
    }
    return sum;
}
#endif

INCLUDE_ASM("bx/random", seed__7cRandomUi);
#ifdef SKIP_ASM
// Adds the seed to every word of InitSeed: the numbers here are the steps from one of its words to the next.
void cRandom::seed(unsigned int seed)
{
    unsigned long word = seed;

    word += 0xF22D0E56;
    Seed[0] = word;
    word += 0x96041893;
    Seed[1] = word;
    word += 0x3DF3B646;
    Seed[2] = word;
    word += 0x40DDE76D;
    Seed[3] = word;
    word += 0x97327AE1;
    Seed[4] = word;
    word += 0xD1A9FBE7;
    Seed[5] = word;
}
#endif

INCLUDE_ASM("bx/random", waitGifDma__Fv);
#ifdef SKIP_ASM
void waitGifDma()
{
    while (*D2_CHCR & DMA_BUSY) {
    }
    *GIF_MODE = 0;
}
#endif
