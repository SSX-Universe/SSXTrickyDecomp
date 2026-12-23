#include "common.h"
#ifdef SKIP_ASM
#include "ai/ai.h"
#include "bx/appman.h"
#include "stdio.h"
#include "string.h"
#endif

INCLUDE_ASM("_Unknown/tu_00186268", __12cAIUnknown64);

INCLUDE_ASM("_Unknown/tu_00186268", _$_12cAIUnknown64);

INCLUDE_ASM("_Unknown/tu_00186268", func_00186268__12cAIUnknown64);
#ifdef SKIP_ASM
// Fills the list with the models of the character table, all but the one at index 12.
int cAIUnknown64::func_00186268()
{
    Unknown000 = 0;
    for (int i = 0; i < 13; i++) {
        if (i != 12) {
            libc__strcpy_newlib_(Unknown004[Unknown000].Name, D_00332F28[i].Unknown10);
            sprintf(Unknown004[Unknown000].Path, "data/models/%s.big", D_00332F28[i].Unknown14);
            Unknown004[Unknown000].Unknown80 = D_00332F28[i].Unknown00;
            Unknown000++;
        }
    }
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00186268", func_00186348);

INCLUDE_ASM("_Unknown/tu_00186268", func_00186350__FP12cAIUnknown64i);

INCLUDE_ASM("_Unknown/tu_00186268", func_00186368__12cAIUnknown64i);

INCLUDE_ASM("_Unknown/tu_00186268", func_00186380);

INCLUDE_ASM("_Unknown/tu_00186268", func_001863F8__12cAIUnknown64i);

INCLUDE_ASM("_Unknown/tu_00186268", func_00186440__12cAIUnknown64i);

INCLUDE_ASM("_Unknown/tu_00186268", func_00186460);
