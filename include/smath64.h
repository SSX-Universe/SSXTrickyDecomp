#ifndef SMATH64_H
#define SMATH64_H

// The sound library's 64-bit arithmetic (snd/cmn/smath64.c). Plain C, because that file only matches as C.
typedef struct tSndU64 {
    /* 0x00 */ unsigned int lo;
    /* 0x04 */ unsigned int hi;
} tSndU64;

#ifdef __cplusplus
extern "C" {
#endif

tSndU64 iSNDmulu64(unsigned int a, unsigned int b);
unsigned int iSNDdivu64(tSndU64 x, unsigned int divisor);

#ifdef __cplusplus
}
#endif

#endif
