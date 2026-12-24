#ifndef BX_CORE_HASHNAME_H
#define BX_CORE_HASHNAME_H

#include "common.h"

// The hash of a name (P. J. Weinberger's), by which models and front-end objects are found.
u32 bxPjwHash(u32* out, char* str);
u32 bxStringHash(char* name);

#endif /* BX_CORE_HASHNAME_H */
