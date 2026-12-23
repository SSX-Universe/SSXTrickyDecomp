#include "common.h"
#ifdef SKIP_ASM
#include "ai/trickname.h"
#include "filesys_internal.h"
// Descriptive name: The path "data/tutorial/trickdef.dat".
extern char kTrickDefFilename[]; // data/tutorial/trickdef.dat
// Descriptive name: Set while the trick definition file is loaded.
extern int gTrickDefLoaded;    // whether it is loaded

extern tUnknown31E210 gTrickKeys[12][30];
#endif

INCLUDE_ASM("_Unknown/tu_00154578", func_00154578);

INCLUDE_ASM("_Unknown/tu_00154578", loadTrickDefs__Fv);
#ifdef SKIP_ASM
void loadTrickDefs()
{
    FILE_loadat(kTrickDefFilename, gTrickKeys, sizeof(gTrickKeys));
    gTrickDefLoaded = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00154578", unloadTrickDefs__Fv);
#ifdef SKIP_ASM
void unloadTrickDefs()
{
    gTrickDefLoaded = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00154578", setTrickDef__FiiRC14tUnknown31E210);
#ifdef SKIP_ASM
// Changes a trick and saves the file.
// Descriptive name: changes a trick of the tutorial's trick file and saves the file.
void setTrickDef(int page, int index, const tUnknown31E210& trick)
{
    gTrickKeys[page][index] = trick;
    FILE_save(kTrickDefFilename, reinterpret_cast<const char*>(gTrickKeys), sizeof(gTrickKeys));
}
#endif

INCLUDE_ASM("_Unknown/tu_00154578", getTrickDef__Fii);
#ifdef SKIP_ASM
const tUnknown31E210* getTrickDef(int page, int index)
{
    return &gTrickKeys[page][index];
}
#endif

INCLUDE_ASM("_Unknown/tu_00154578", getTrickDefToEdit__Fii);
#ifdef SKIP_ASM
// Descriptive name: a trick of the tutorial's trick file, to change.
tUnknown31E210* getTrickDefToEdit(int page, int index)
{
    return &gTrickKeys[page][index];
}
#endif

// The unit's initialised data. It follows the functions: GCC names the static initialiser after the first global
// that a file defines, and retail's is named after a function.
char kTrickDefFilename[] = "data/tutorial/trickdef.dat";
int gTrickDefLoaded = 0; // whether it is loaded
