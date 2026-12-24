// EA PathFinder's debug functions.
#include "common.h"

#ifdef SKIP_ASM
#include "pathi.h"
#endif

INCLUDE_ASM("lib/path/pathdebug", PATHI_error);
#ifdef SKIP_ASM
// Stops the game; the message isn't printed in this build.
void PATHI_error(const char*, ...)
{
    pflock = 'B';
    libc__exit(0);
}
#endif

INCLUDE_ASM("lib/path/pathdebug", PATHI_printf);
#ifdef SKIP_ASM
// Does nothing in this build.
void PATHI_printf(char*, ...)
{
}
#endif

INCLUDE_ASM("lib/path/pathdebug", PATHI_debugprintf);
#ifdef SKIP_ASM
// Does nothing in this build.
void PATHI_debugprintf(char*, ...)
{
}
#endif
