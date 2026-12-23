#include "common.h"
#ifdef SKIP_ASM
#include "ai/trickname.h"
#include "filesys_internal.h"
extern char D_0031E070[]; // data/tutorial/trickdef.dat
extern int D_0031E08C;    // whether it is loaded

extern tUnknown31E210 D_0031E210[12][30];
#endif

INCLUDE_ASM("_Unknown/tu_00154578", func_00154578);

INCLUDE_ASM("_Unknown/tu_00154578", func_00154580__Fv);
#ifdef SKIP_ASM
void func_00154580()
{
    FILE_loadat(D_0031E070, D_0031E210, sizeof(D_0031E210));
    D_0031E08C = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00154578", func_001545B8__Fv);
#ifdef SKIP_ASM
void func_001545B8()
{
    D_0031E08C = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00154578", func_001545C8__FiiRC14tUnknown31E210);
#ifdef SKIP_ASM
// Changes a trick and saves the file.
void func_001545C8(int page, int index, const tUnknown31E210& trick)
{
    D_0031E210[page][index] = trick;
    FILE_save(D_0031E070, reinterpret_cast<const char*>(D_0031E210), sizeof(D_0031E210));
}
#endif

INCLUDE_ASM("_Unknown/tu_00154578", func_00154638__Fii);
#ifdef SKIP_ASM
const tUnknown31E210* func_00154638(int page, int index)
{
    return &D_0031E210[page][index];
}
#endif

INCLUDE_ASM("_Unknown/tu_00154578", func_00154660__Fii);
#ifdef SKIP_ASM
tUnknown31E210* func_00154660(int page, int index)
{
    return &D_0031E210[page][index];
}
#endif

// The unit's initialised data. It follows the functions: GCC names the static initialiser after the first global
// that a file defines, and retail's is named after a function.
char D_0031E070[] = "data/tutorial/trickdef.dat";
int D_0031E08C = 0; // whether it is loaded
