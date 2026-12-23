#ifndef INCLUDE_ASM_H
#define INCLUDE_ASM_H

#if !defined(SPLAT) && !defined(M2CTX) && !defined(PERMUTER) && !defined(SKIP_ASM)
#ifndef INCLUDE_ASM
/* The label itself comes from the .s file's glabel: a function whose rodata splat migrated into its file starts
 * with a .rodata block, so a label here would land before it, in .text (SSX 3's form).
 * Both macros restore the section they found: GCC writes no section directive between two variables it emits, so
 * data defined after an asm block that left another section behind would land in it. */
#define INCLUDE_ASM(FOLDER, NAME)                                       \
    __asm__(                                                            \
        ".pushsection .text\n"                                          \
        "   .set noat\n"                                                \
        "   .set noreorder\n"                                           \
        "   .globl\t" #NAME "\n"                                        \
        "   .ent\t" #NAME "\n"                                          \
        "   .include \"asm/nonmatchings/" FOLDER "/" #NAME ".s\"\n"     \
        "   .set reorder\n"                                             \
        "   .set at\n"                                                  \
        "   .end\t" #NAME "\n"                                           \
        ".popsection"                                                    \
    );
#endif
#ifndef INCLUDE_RODATA
#define INCLUDE_RODATA(FOLDER, NAME)                                    \
    __asm__(                                                            \
        ".pushsection .rodata\n"                                        \
        "    .include \"asm/nonmatchings/" FOLDER "/" #NAME ".s\"\n"    \
        ".popsection"                                                   \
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