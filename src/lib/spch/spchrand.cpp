#include "common.h"

#ifdef SKIP_ASM
#include "spch_internal.h"

extern int gRandArrayIndex;
extern unsigned short gRandArray[32][2];
extern unsigned int seedX[6];
#endif

INCLUDE_ASM("lib/spch/spchrand", iSPCH_EACrandom);
#ifdef SKIP_ASM
unsigned int iSPCH_EACrandom(void)
{
    unsigned int x = seedX[5] + seedX[4];
    unsigned int c = 0;

    if (x < seedX[5] || x < seedX[4]) {
        c = 1;
    }
    seedX[4] = x;
    x = x + seedX[3] + c;
    c = x < seedX[3];
    seedX[3] = x;
    x = x + seedX[2] + c;
    c = x < seedX[2];
    seedX[2] = x;
    x = x + seedX[1] + c;
    c = x < seedX[1];
    seedX[1] = x;
    x = x + seedX[0] + c;
    seedX[0] = x;
    if (++seedX[5] == 0 && ++seedX[4] == 0 && ++seedX[3] == 0 && ++seedX[2] == 0 &&
        ++seedX[1] == 0) {
        seedX[0] = x + 1;
        x = seedX[0];
    }
    return x;
}
#endif

INCLUDE_ASM("lib/spch/spchrand", func_002BE768);
#ifdef SKIP_ASM
void func_002BE768(unsigned int seed)
{
    seedX[0] = (seed += 0xF22D0E56);
    seedX[1] = (seed += 0x96041893);
    seedX[2] = (seed += 0x3DF3B646);
    seedX[3] = (seed += 0x40DDE76D);
    seedX[4] = (seed += 0x97327AE1);
    seedX[5] = (seed += 0xD1A9FBE7);
}
#endif

INCLUDE_ASM("lib/spch/spchrand", func_002BE7D8);
#ifdef SKIP_ASM
int func_002BE7D8(unsigned short v, int n, unsigned short t)
{
    int pos;
    int found;
    int i;
    int j;
    int done;

    if (n > 32) {
        n = 32;
    }
    pos = gRandArrayIndex;
    found = -1;
    i = 0;
    j = 0;
    done = 0;
    do {
        if (i < n) {
            if (gRandArray[pos][1] == t) {
                i++;
                if (gRandArray[pos][0] == v) {
                    done = 1;
                    found = i - 1;
                }
            }
        } else {
            done = 1;
        }
        pos--;
        j++;
        if (pos < 0) {
            pos += 32;
        }
        if (j > 32) {
            done = 1;
        }
    } while (!done);
    return found;
}
#endif

INCLUDE_ASM("lib/spch/spchrand", func_002BE880);
#ifdef SKIP_ASM
void func_002BE880(unsigned short value, unsigned short tag)
{
    if (++gRandArrayIndex >= 32) {
        gRandArrayIndex = 0;
    }
    gRandArray[gRandArrayIndex][0] = value;
    gRandArray[gRandArrayIndex][1] = tag;
}
#endif

INCLUDE_ASM("lib/spch/spchrand", func_002BE8C8);
#ifdef SKIP_ASM
void func_002BE8C8(unsigned int seed)
{
    for (int i = 0; i < 32; i++) {
        gRandArray[i][0] = 0xFFFF;
        gRandArray[i][1] = 0xFFFF;
    }
    gRandArrayIndex = 0;
    func_002BE768(seed + (seed << 16));
}
#endif

INCLUDE_ASM("lib/spch/spchrand", func_002BE908);
#ifdef SKIP_ASM
int func_002BE908(int range, int tag)
{
    int lim = range / 2;
    int tries = 0;
    int stop = 0;
    int best;
    int bestDist = -1;
    int v;

    if (lim > 10) {
        lim = 10;
    }
    best = (iSPCH_EACrandom() >> 16) * range >> 16;
    do {
        int found;
        v = (iSPCH_EACrandom() >> 16) * range >> 16;
        found = func_002BE7D8(v, lim, tag);
        if (found == -1) {
            best = v;
            stop = 1;
        } else if (bestDist < found) {
            bestDist = found;
            best = v;
        }
        if (++tries >= 32) {
            stop = 1;
        }
    } while (!stop);
    func_002BE880(best, tag);
    return v;
}
#endif

// The unit's .data, at the end of the file (doc/data_sections.md).
unsigned int seedX[6] = { 0xF22D0E56, 0x883126E9, 0xC624DD2F, 0x702C49C, 0x9E353F7D, 0x6FDF3B64 };
int gRandArrayIndex = 0;
unsigned short gRandArray[32][2] = { { 0 } };
