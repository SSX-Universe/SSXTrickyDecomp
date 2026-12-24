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

// Descriptive names, in all of this file. The tricks of the riders' trick books, which the tutorial teaches.
extern char kTrickDefFilename[];
extern int gTrickDefLoaded;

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

INCLUDE_ASM("ai/trickdefs", setTrickDef__FiiRC10tTrickKeys);
#ifdef SKIP_ASM
// Changes a trick and saves the file. Nothing calls it or getTrickDefToEdit: they are left from an editor.
void setTrickDef(int rider, int trick, const tTrickKeys& keys)
{
    gTrickKeys[rider][trick] = keys;
    FILE_save(kTrickDefFilename, reinterpret_cast<const char*>(gTrickKeys), sizeof(gTrickKeys));
}
#endif

INCLUDE_ASM("ai/trickdefs", getTrickDef__Fii);
#ifdef SKIP_ASM
const tTrickKeys* getTrickDef(int rider, int trick)
{
    return &gTrickKeys[rider][trick];
}
#endif

INCLUDE_ASM("ai/trickdefs", getTrickDefToEdit__Fii);
#ifdef SKIP_ASM
tTrickKeys* getTrickDefToEdit(int rider, int trick)
{
    return &gTrickKeys[rider][trick];
}
#endif

// They stand after the functions, so that the file's start function is named after a function.
char kTrickDefFilename[] = "data/tutorial/trickdef.dat";
int gTrickDefLoaded = 0;
