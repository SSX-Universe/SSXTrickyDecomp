#include "common.h"
#ifdef SKIP_ASM
#include "bx/appman.h"
#include "object/objunknown346488.h"
#include "ai/boardercache.h"
#include "ai/aimanager.h"
#include "object/railmannode.h"
#include "object/scriptnode.h"
#include "ai/trickname.h"
#include "filesys_internal.h"

// Descriptive name: The path "data/tutorial/trickdef.dat".
extern char kTrickDefFilename[]; // data/tutorial/trickdef.dat
// Descriptive name: Set while the trick definition file is loaded.
extern int gTrickDefLoaded;    // whether it is loaded

extern tTrickKey gTrickKeys[12][30];
#endif

INCLUDE_ASM("ai/trickdefs", loadTrickDefs__Fv);
#ifdef SKIP_ASM
void loadTrickDefs()
{
    FILE_loadat(kTrickDefFilename, gTrickKeys, sizeof(gTrickKeys));
    gTrickDefLoaded = 1;
}
#endif

INCLUDE_ASM("ai/trickdefs", unloadTrickDefs__Fv);
#ifdef SKIP_ASM
void unloadTrickDefs()
{
    gTrickDefLoaded = 0;
}
#endif

INCLUDE_ASM("ai/trickdefs", setTrickDef__FiiRC9tTrickKey);
#ifdef SKIP_ASM
// Changes a trick and saves the file.
// Descriptive name: changes a trick of the tutorial's trick file and saves the file.
void setTrickDef(int page, int index, const tTrickKey& trick)
{
    gTrickKeys[page][index] = trick;
    FILE_save(kTrickDefFilename, reinterpret_cast<const char*>(gTrickKeys), sizeof(gTrickKeys));
}
#endif

INCLUDE_ASM("ai/trickdefs", getTrickDef__Fii);
#ifdef SKIP_ASM
const tTrickKey* getTrickDef(int page, int index)
{
    return &gTrickKeys[page][index];
}
#endif

INCLUDE_ASM("ai/trickdefs", getTrickDefToEdit__Fii);
#ifdef SKIP_ASM
// Descriptive name: a trick of the tutorial's trick file, to change.
tTrickKey* getTrickDefToEdit(int page, int index)
{
    return &gTrickKeys[page][index];
}
#endif

// The unit's initialised data. It follows the functions: GCC names the static initialiser after the first global
// that a file defines, and retail's is named after a function.
char kTrickDefFilename[] = "data/tutorial/trickdef.dat";
int gTrickDefLoaded = 0; // whether it is loaded
