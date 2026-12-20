#include "common.h"

#ifdef SKIP_ASM
#include "filesys.h"
#endif

INCLUDE_ASM("realcore/file/ps2/cdvd", func_002C90C8);

INCLUDE_ASM("realcore/file/ps2/cdvd", func_002C9190);

INCLUDE_ASM("realcore/file/ps2/cdvd", func_002C9200);

INCLUDE_ASM("realcore/file/ps2/cdvd", func_002C9420);

INCLUDE_ASM("realcore/file/ps2/cdvd", func_002C9440);

INCLUDE_ASM("realcore/file/ps2/cdvd", func_002C9460);

INCLUDE_ASM("realcore/file/ps2/cdvd", func_002C9488);
#ifdef SKIP_ASM
int func_002C9488(const void* a, const void* b)
{
    return *static_cast<const int*>(a) - *static_cast<const int*>(b);
}
#endif

INCLUDE_ASM("realcore/file/ps2/cdvd", func_002C9498);

INCLUDE_ASM("realcore/file/ps2/cdvd", CDVD_issueread);

INCLUDE_ASM("realcore/file/ps2/cdvd", CDVD_readerthread);

INCLUDE_ASM("realcore/file/ps2/cdvd", func_002C9710);

INCLUDE_ASM("realcore/file/ps2/cdvd", CDVD_checkread);

INCLUDE_ASM("realcore/file/ps2/cdvd", func_002C9970);

INCLUDE_ASM("realcore/file/ps2/cdvd", func_002C9CC0);

INCLUDE_ASM("realcore/file/ps2/cdvd", CDVD_readstep);

INCLUDE_ASM("realcore/file/ps2/cdvd", CDVD_getentry);

INCLUDE_ASM("realcore/file/ps2/cdvd", CDVD_findentry);
