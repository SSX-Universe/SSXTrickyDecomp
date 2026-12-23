#include "common.h"

#ifdef SKIP_ASM
#include "snd2.h"
#include "snd_internal.h"
#endif

INCLUDE_ASM("snd/cmn/sbhdrcpy", SNDbankheadercopy);
#ifdef SKIP_ASM
// Copies a bank's header to dest and makes the bank use the copy.
int SNDbankheadercopy(void* dest, int bank)
{
    int result = 0;
    int size = SNDbankheadersize(bank);

    if (size < 0) {
        result = size;
    } else {
        func_002DECAC(dest, D_00350FB8.banklist[bank].phdr, size);
        D_00350FB8.banklist[bank].phdr = static_cast<BANKVER5*>(dest);
    }
    return result;
}
#endif
