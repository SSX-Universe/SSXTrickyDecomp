#include "common.h"

#ifdef SKIP_ASM
#include "memfill.h"
#include "memmove.h"
#include "realmemlib.h"
#include "string.h"
#endif

INCLUDE_ASM("realcore/system/cmn/memmove", MEM_move);
#ifdef SKIP_ASM
// Copies c bytes; when the destination overlaps the end of the source it copies backwards.
void MEM_move(void* d, const void* s, int c)
{
    char* dp = static_cast<char*>(d);
    const char* sp = static_cast<const char*>(s);

    if (sp >= dp || dp >= sp + c) {
        MEM_copy(d, s, c);
    } else {
        dp += c;
        sp += c;
        while (c-- != 0) {
            *--dp = *--sp;
        }
    }
}
#endif

INCLUDE_ASM("realcore/system/cmn/memmove", MEM_bcopy);
#ifdef SKIP_ASM
// MEM_move with the source first (bcopy order).
void MEM_bcopy(const void* source, void* dest, int count)
{
    MEM_move(dest, source, count);
}
#endif

INCLUDE_ASM("realcore/system/cmn/memmove", MEMSYS_validaddress);
#ifdef SKIP_ASM
int MEMSYS_validaddress(const void* address, int size, int flags)
{
    return address != 0;
}
#endif
