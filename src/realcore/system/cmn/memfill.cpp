#include "common.h"

#ifdef SKIP_ASM
#include "memfill.h"
#include "realmemlib.h"
#include "string.h"

extern int mb_default;         // the default memory flags
extern const char* D_003BB98C; // the default block name
#endif

INCLUDE_ASM("realcore/system/cmn/memfill", MEM_fill);
#ifdef SKIP_ASM
// Fills count bytes at dest with val: single bytes, halfwords and words until dest is aligned, then 64-byte blocks
// of doublewords, 16-byte blocks of words, words, and a halfword and a byte at the end. The caller passes val
// already repeated across its bytes.
void MEM_fill(void* dest, unsigned int val, int count)
{
    char* p = static_cast<char*>(dest);
    unsigned int w[2]; // val twice, read back as one doubleword
    unsigned long d;
    if (count > 0 && (reinterpret_cast<int>(p) & 1)) {
        *p = val;
        count--;
        p++;
    }
    if (count >= 2 && (reinterpret_cast<int>(p) & 2)) {
        *reinterpret_cast<unsigned short*>(p) = val;
        count -= 2;
        p += 2;
    }
    if (count >= 4 && (reinterpret_cast<int>(p) & 4)) {
        *reinterpret_cast<unsigned int*>(p) = val;
        count -= 4;
        p += 4;
    }
    if (count >= 64) {
        w[1] = val;
        w[0] = val;
        d = *reinterpret_cast<unsigned long*>(w);
        do {
            reinterpret_cast<unsigned long*>(p)[0] = d;
            reinterpret_cast<unsigned long*>(p)[1] = d;
            reinterpret_cast<unsigned long*>(p)[2] = d;
            reinterpret_cast<unsigned long*>(p)[3] = d;
            reinterpret_cast<unsigned long*>(p)[4] = d;
            reinterpret_cast<unsigned long*>(p)[5] = d;
            reinterpret_cast<unsigned long*>(p)[6] = d;
            reinterpret_cast<unsigned long*>(p)[7] = d;
            p += 64;
            count -= 64;
        } while (count >= 64);
    }
    while (count >= 16) {
        reinterpret_cast<unsigned int*>(p)[0] = val;
        reinterpret_cast<unsigned int*>(p)[1] = val;
        reinterpret_cast<unsigned int*>(p)[2] = val;
        reinterpret_cast<unsigned int*>(p)[3] = val;
        p += 16;
        count -= 16;
    }
    while (count >= 4) {
        *reinterpret_cast<unsigned int*>(p) = val;
        p += 4;
        count -= 4;
    }
    if (count >= 2) {
        *reinterpret_cast<unsigned short*>(p) = val;
        p += 2;
        count -= 2;
    }
    if (count > 0) {
        *p = val;
    }
}
#endif

INCLUDE_ASM("realcore/system/cmn/memfill", MEM_clear);
#ifdef SKIP_ASM
void MEM_clear(void* dest, int count)
{
    MEM_fill(dest, 0, count);
}
#endif

INCLUDE_ASM("realcore/system/cmn/memfill", func_002CC958);
#ifdef SKIP_ASM
void* func_002CC958(int size)
{
    return REAL__MEM_alloc(D_003BB98C, size, mb_default);
}
#endif

INCLUDE_ASM("realcore/system/cmn/memfill", func_002CC980);
#ifdef SKIP_ASM
void func_002CC980(void* block)
{
    REAL__MEM_free(block);
}
#endif
