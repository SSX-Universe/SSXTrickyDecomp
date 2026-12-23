#ifndef GAMEVECDELETE_H
#define GAMEVECDELETE_H

// Descriptive file name. Some files have a second copy of the code of gamedelete.h's operator delete right after it: the
// array form, inline in a header too. Only the units that need that copy include this one, under SKIP_ASM, after
// gamedelete.h.

#include "gamedelete.h"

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

#endif /* GAMEVECDELETE_H */
