#ifndef GAMEDELETE_H
#define GAMEDELETE_H

// Descriptive file name. Retail has a copy of operator delete at the end of many game files, so it was inline in a header.
// The named copy is __builtin_delete (0x00114F80, in _Unknown/tu_00114C00). The array form is in gamevecdelete.h.
// Include it under SKIP_ASM, before the unit's other headers: the compiler then writes the copy where retail has it.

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

#endif /* GAMEDELETE_H */
