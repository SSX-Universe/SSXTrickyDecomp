#include "common.h"
#include "filesys.h"
#include "stdio.h"

INCLUDE_ASM("_Unknown/tu_0016E4C0", func_0016E4C0__FPPvPCc);
#ifdef SKIP_ASM
// Loads a camera file (.cml) if there is one.
void func_0016E4C0(void** file, const char* name)
{
    char path[0x100];
    sprintf(path, "%s.cml", name);
    *file = 0;
    if (FILE_exists(path)) {
        *file = REAL__loadfileadr_(path, 0);
    }
}
#endif
