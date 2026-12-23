#include "common.h"

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv). It returns from inside its asm, and GCC would add a
// return of its own after an inline block, so it is defined here as top-level assembly.
INCLUDE_ASM("shape/cmn/shpsubs", SHAPE_pointer__FPvi);
#ifdef SKIP_ASM
// Returns the shape a directory entry of a shape file points to, or 0 when index is not below the entry count. Its
// declaration is in shape.h. SSX 3's version (src/shape/cmn/shpsubs.cpp) is the same code.
__asm__(".text\n"
        ".align 2\n"
        ".globl SHAPE_pointer__FPvi\n"
        ".ent SHAPE_pointer__FPvi\n"
        "SHAPE_pointer__FPvi:\n"
        ".set push\n"
        ".set noreorder\n"
        ".set noat\n"
        "lw $9, 0x8($4)\n"
        "sll $11, $5, 3\n"
        "sltu $1, $5, $9\n"
        "beqz $1, 1f\n"
        "addu $11, $4, $11\n"
        "lw $2, 0x14($11)\n"
        "jr $31\n"
        "addu $2, $4, $2\n"
        "1:\n"
        "jr $31\n"
        "addiu $2, $0, 0\n"
        ".set pop\n"
        ".end SHAPE_pointer__FPvi\n");
#endif

// Hand-written asm in retail (see doc/evidence/handwritten_asm.tsv). It returns from inside its asm, and GCC would add a
// return of its own after an inline block, so it is defined here as top-level assembly.
INCLUDE_ASM("shape/cmn/shpsubs", SHAPE_name);
#ifdef SKIP_ASM
// Copies the 4-character name of an image into name (4 zero bytes when index is not below the entry count) and returns
// name. SSX 3's version is the same code.
__asm__(".text\n"
        ".align 2\n"
        ".globl SHAPE_name\n"
        ".ent SHAPE_name\n"
        "SHAPE_name:\n"
        ".set push\n"
        ".set noreorder\n"
        ".set noat\n"
        "lw $9, 0x8($4)\n"
        "sll $11, $5, 3\n"
        "sltu $1, $5, $9\n"
        "beqz $1, 1f\n"
        "addu $11, $4, $11\n"
        "lw $2, 0x10($11)\n"
        "nop\n"
        "swr $2, 0x0($6)\n"
        "swl $2, 0x3($6)\n"
        "jr $31\n"
        "daddu $2, $6, $0\n"
        "1:\n"
        "addiu $2, $0, 0\n"
        "swr $2, 0x0($6)\n"
        "swl $2, 0x3($6)\n"
        "jr $31\n"
        "daddu $2, $6, $0\n"
        ".set pop\n"
        ".end SHAPE_name\n");
#endif
