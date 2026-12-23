// EA PathFinder: pathdebug. The file's name and these functions are SSX 3's (src/lib/path/pathdebug.cpp).
#include "common.h"

#ifdef SKIP_ASM
#include "pathi.h"
#endif

INCLUDE_ASM("lib/path/pathdebug", PATHI_error__FPCce);
#ifdef SKIP_ASM
// Stops the game; the message isn't printed in this build.
void PATHI_error(const char*, ...)
{
    D_003495D3 = 'B';
    func_002F5450(0);
}
#endif

INCLUDE_ASM("lib/path/pathdebug", PATHI_printf__FPce);
#ifdef SKIP_ASM
// Does nothing in this build.
void PATHI_printf(char*, ...)
{
}
#endif

INCLUDE_ASM("lib/path/pathdebug", PATHI_debugprintf__FPce);
#ifdef SKIP_ASM
// Does nothing in this build.
void PATHI_debugprintf(char*, ...)
{
}
#endif
