#ifndef GAMEDELETE_H
#define GAMEDELETE_H

// Descriptive file name. Retail has a copy of operator delete (and of operator delete[], the same code) at the end of many
// game files, so both were inline in a header. The named copies are __builtin_delete (0x00114F80, in
// _Unknown/tu_00114C00) and __builtin_vec_delete (0x0014A040, in object/railmannode).
// Include it under SKIP_ASM, before the unit's other headers: the compiler then writes the copies where retail has them.

#include "realmem.h"

// Gives a block back to the game's pool when it came from there, otherwise to REAL.
inline void operator delete(void* block)
{
    int offset = reinterpret_cast<int>(block) - D_00345E48.Start;
    int inPool = 0;
    if (offset > 0) {
        inPool = offset < D_00345E48.Size;
    }
    if (inPool) {
        func_0023D420(&D_00345E48, block);
    } else {
        REAL__MEM_free(block);
    }
}

// The array form has the same code (__builtin_vec_delete, 0x0014A040, in object/railmannode).
inline void operator delete[](void* block)
{
    int offset = reinterpret_cast<int>(block) - D_00345E48.Start;
    int inPool = 0;
    if (offset > 0) {
        inPool = offset < D_00345E48.Size;
    }
    if (inPool) {
        func_0023D420(&D_00345E48, block);
    } else {
        REAL__MEM_free(block);
    }
}

#endif /* GAMEDELETE_H */
