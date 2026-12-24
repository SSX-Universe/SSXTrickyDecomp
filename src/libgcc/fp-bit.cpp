#include "common.h"

// The compiler's runtime, not EA's code: single precision numbers in software, dp-bit's twin. It stays assembly.
INCLUDE_ASM("libgcc/fp-bit", __pack_f);

INCLUDE_ASM("libgcc/fp-bit", __unpack_f);

INCLUDE_ASM("libgcc/fp-bit", func_002F70A8);

INCLUDE_ASM("libgcc/fp-bit", fpadd);

INCLUDE_ASM("libgcc/fp-bit", fpsub);

INCLUDE_ASM("libgcc/fp-bit", fpmul);

INCLUDE_ASM("libgcc/fp-bit", fpdiv);

INCLUDE_ASM("libgcc/fp-bit", __fpcmp_parts_f);

INCLUDE_ASM("libgcc/fp-bit", fpcmp);

INCLUDE_ASM("libgcc/fp-bit", sitofp);

INCLUDE_ASM("libgcc/fp-bit", fptosi);

INCLUDE_ASM("libgcc/fp-bit", fptoui);

INCLUDE_ASM("libgcc/fp-bit", __negsf2);

INCLUDE_ASM("libgcc/fp-bit", __make_fp);

INCLUDE_ASM("libgcc/fp-bit", fptodp);
