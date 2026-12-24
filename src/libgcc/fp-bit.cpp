#include "common.h"

// The compiler's runtime, not EA's code: single precision numbers in software, dp-bit's twin. It stays assembly.
INCLUDE_ASM("libgcc/fp-bit", __pack_f);

INCLUDE_ASM("libgcc/fp-bit", __unpack_f);

INCLUDE_ASM("libgcc/fp-bit", func_002F70A8);

INCLUDE_ASM("libgcc/fp-bit", func_002F72E0);

INCLUDE_ASM("libgcc/fp-bit", func_002F7338);

INCLUDE_ASM("libgcc/fp-bit", func_002F73A0);

INCLUDE_ASM("libgcc/fp-bit", func_002F7598);

INCLUDE_ASM("libgcc/fp-bit", func_002F76F8);

INCLUDE_ASM("libgcc/fp-bit", func_002F7810);

INCLUDE_ASM("libgcc/fp-bit", func_002F7860);

INCLUDE_ASM("libgcc/fp-bit", func_002F7918);

INCLUDE_ASM("libgcc/fp-bit", fptoui);

INCLUDE_ASM("libgcc/fp-bit", __negsf2);

INCLUDE_ASM("libgcc/fp-bit", __make_fp);

INCLUDE_ASM("libgcc/fp-bit", fptodp);
