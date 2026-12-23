#include "common.h"

#ifdef SKIP_ASM
#include "spch_internal.h"

extern int D_00349540;
extern unsigned short D_00349548[32][2];
extern unsigned int D_00349528[6];
#endif

INCLUDE_ASM("lib/spch/spchrand", iSPCH_EACrandom);
#ifdef SKIP_ASM
unsigned int iSPCH_EACrandom(void)
{
    unsigned int x = D_00349528[5] + D_00349528[4];
    unsigned int c = 0;

    if (x < D_00349528[5] || x < D_00349528[4]) {
        c = 1;
    }
    D_00349528[4] = x;
    x = x + D_00349528[3] + c;
    c = x < D_00349528[3];
    D_00349528[3] = x;
    x = x + D_00349528[2] + c;
    c = x < D_00349528[2];
    D_00349528[2] = x;
    x = x + D_00349528[1] + c;
    c = x < D_00349528[1];
    D_00349528[1] = x;
    x = x + D_00349528[0] + c;
    D_00349528[0] = x;
    if (++D_00349528[5] == 0 && ++D_00349528[4] == 0 && ++D_00349528[3] == 0 && ++D_00349528[2] == 0 &&
        ++D_00349528[1] == 0) {
        D_00349528[0] = x + 1;
        x = D_00349528[0];
    }
    return x;
}
#endif

INCLUDE_ASM("lib/spch/spchrand", func_002BE768);
#ifdef SKIP_ASM
void func_002BE768(unsigned int seed)
{
    D_00349528[0] = (seed += 0xF22D0E56);
    D_00349528[1] = (seed += 0x96041893);
    D_00349528[2] = (seed += 0x3DF3B646);
    D_00349528[3] = (seed += 0x40DDE76D);
    D_00349528[4] = (seed += 0x97327AE1);
    D_00349528[5] = (seed += 0xD1A9FBE7);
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
    pos = D_00349540;
    found = -1;
    i = 0;
    j = 0;
    done = 0;
    do {
        if (i < n) {
            if (D_00349548[pos][1] == t) {
                i++;
                if (D_00349548[pos][0] == v) {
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
    if (++D_00349540 >= 32) {
        D_00349540 = 0;
    }
    D_00349548[D_00349540][0] = value;
    D_00349548[D_00349540][1] = tag;
}
#endif

INCLUDE_ASM("lib/spch/spchrand", func_002BE8C8);
#ifdef SKIP_ASM
void func_002BE8C8(unsigned int seed)
{
    for (int i = 0; i < 32; i++) {
        D_00349548[i][0] = 0xFFFF;
        D_00349548[i][1] = 0xFFFF;
    }
    D_00349540 = 0;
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
unsigned int D_00349528[6] = { 0xF22D0E56, 0x883126E9, 0xC624DD2F, 0x702C49C, 0x9E353F7D, 0x6FDF3B64 };
int D_00349540 = 0;
unsigned short D_00349548[32][2] = { { 0 } };
