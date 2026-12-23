#ifndef INCLUDE_ASM_H
#define INCLUDE_ASM_H

#if !defined(SPLAT) && !defined(M2CTX) && !defined(PERMUTER) && !defined(SKIP_ASM)
#ifndef INCLUDE_ASM
/* The label itself comes from the .s file's glabel: a function whose rodata splat migrated into its file starts
 * with a .rodata block, so a label here would land before it, in .text (SSX 3's form). */
#define INCLUDE_ASM(FOLDER, NAME)                                       \
    __asm__(                                                            \
        ".section .text\n"                                              \
        "   .set noat\n"                                                \
        "   .set noreorder\n"                                           \
        "   .globl\t" #NAME "\n"                                        \
        "   .ent\t" #NAME "\n"                                          \
        "   .include \"asm/nonmatchings/" FOLDER "/" #NAME ".s\"\n"     \
        "   .set reorder\n"                                             \
        "   .set at\n"                                                  \
        "   .end\t" #NAME                                               \
    );
#endif
#ifndef INCLUDE_RODATA
#define INCLUDE_RODATA(FOLDER, NAME)                                    \
    __asm__(                                                            \
        ".section .rodata\n"                                            \
        "    .include \"asm/nonmatchings/" FOLDER "/" #NAME ".s\"\n"    \
        ".section .text"                                                \
    )
#endif
__asm__(".include \"include/macro.inc\"\n");
#else
#ifndef INCLUDE_ASM
#define INCLUDE_ASM(FOLDER, NAME)
#endif
#ifndef INCLUDE_RODATA
#define INCLUDE_RODATA(FOLDER, NAME)
#endif
#endif

#endif /* INCLUDE_ASM_H */