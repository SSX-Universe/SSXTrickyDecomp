#include "common.h"

// The compiler's runtime, not EA's code: the lookup of exception-frame tables. It stays assembly.
INCLUDE_ASM("libgcc/frame", decode_uleb128);

INCLUDE_ASM("libgcc/frame", decode_sleb128);

INCLUDE_ASM("libgcc/frame", fde_merge);

INCLUDE_ASM("libgcc/frame", end_fde_sort);

INCLUDE_ASM("libgcc/frame", count_fdes);

INCLUDE_ASM("libgcc/frame", add_fdes);

INCLUDE_ASM("libgcc/frame", frame_init);

INCLUDE_ASM("libgcc/frame", find_fde);

INCLUDE_RODATA("libgcc/frame", D_003BA100);

INCLUDE_ASM("libgcc/frame", extract_cie_info);

INCLUDE_ASM("libgcc/frame", execute_cfa_insn);

INCLUDE_ASM("libgcc/frame", __register_frame_info);

INCLUDE_ASM("libgcc/frame", __register_frame);

INCLUDE_ASM("libgcc/frame", __register_frame_info_table);

INCLUDE_ASM("libgcc/frame", __register_frame_table);

INCLUDE_ASM("libgcc/frame", __deregister_frame_info);

INCLUDE_ASM("libgcc/frame", __deregister_frame);

INCLUDE_ASM("libgcc/frame", __frame_state_for);

INCLUDE_ASM("libgcc/frame", fde_split);
