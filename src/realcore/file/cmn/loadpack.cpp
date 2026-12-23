#include "common.h"
#include "filesys_internal.h"

INCLUDE_ASM("realcore/file/cmn/loadpack", FILE_loadpackz);

INCLUDE_ASM("realcore/file/cmn/loadpack", FILE_loadpack);
#ifdef SKIP_ASM
void* FILE_loadpack(const char* name, int memFlags)
{
    return FILE_loadpackz(name, memFlags);
}
#endif

INCLUDE_ASM("realcore/file/cmn/loadpack", FILE_loadpackatz);

INCLUDE_ASM("realcore/file/cmn/loadpack", func_002C8BC8);
#ifdef SKIP_ASM
// SSX 3's FILE_loadpackat.
int func_002C8BC8(const char* path, void* dest, int size)
{
    return FILE_loadpackatz(path, dest, size);
}
#endif
