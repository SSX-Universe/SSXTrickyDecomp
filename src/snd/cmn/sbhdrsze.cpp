#include "common.h"

INCLUDE_ASM("snd/cmn/sbhdrsze", SNDbankheadersize);
#ifdef SKIP_ASM
#include "snd_internal.h"

int SNDbankheadersize(int bankHandle)
{
    return sndgs.banklist[bankHandle].phdr->hdrsize;
}
#endif
