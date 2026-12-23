#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#endif
#include "bx/appman.h"
#include "realmem.h"
#include "file_stubs.h"
#include "filesys_internal.h"
#include "dmachan.h"
#include "filesys.h"
#include "render/font.h"
#include "stdio.h"
#include "synctask.h"
#include "ai/ai.h"
#include "ai/animbank.h"
#include "main/gamedata.h"
#include "main/loadmodules.h"
#include "main/startscreensingle.h"
#include "render/lightman.h"
#include "video/videomodule.h"
#include "sound/bxaudio.h"
#include "sound/icepick/worldtriggermanager.h"
#include "fe/fe3dscene.h"
#include "render/ps2graphicsman.h"
#include "render/bxps2tex.h"
#include "string.h"

void func_0017C1D0(void* text);
void clearAsyncBigFileRequests();

INCLUDE_ASM("bx/appman", __7cAppManP13cExecutionMan);
#ifdef SKIP_ASM
cAppMan::cAppMan(cExecutionMan* executionMan)
{
    cAppMan::TheAppMan = static_cast<cApplication*>(this);
    ExecutionMan = executionMan;
    Unknown14 = 10;
    Unknown18 = 1.0f;
    Pads = 0;
    Unknown10 = 0;
    Unknown1C = 0;
}
#endif

INCLUDE_ASM("bx/appman", Run__7cAppManiPPc);
#ifdef SKIP_ASM
int cAppMan::Run(int argc, char** argv)
{
    Module = 0;
    LoadState = 0;
    Unknown20 = false;
    ExecutionMan->init();
    Init(argc, argv);
    cPadCache* newPads = new ("PadCache", 0) cPadCache;
    newPads->init();
    Pads = newPads;
    ActiveModule = CreateModule();
    RunModule();
    Purge();
    cPadCache* pads = Pads;
    Pads = 0;
    pads->purge();
    delete pads;
    ExecutionMan->purge();
    delete ExecutionMan;
    cAppMan::TheAppMan = 0;
    return 0;
}
#endif

INCLUDE_ASM("bx/appman", startLoadModule__7cAppManP11cLoadModule);
#ifdef SKIP_ASM
void cAppMan::startLoadModule(cLoadModule* module)
{
    Module = module;
    module->unknownSlot1();
}
#endif

INCLUDE_ASM("bx/appman", RunModule__7cAppMan);
#ifdef SKIP_ASM
extern int D_00337C5C;

// Descriptive name: runs one module: starts it, steps it while it runs, then deletes it and makes the next one.
// Inlined in retail: written in place in RunModule, the function drops to 26%, because retail leaves the inner loop
// from its middle as a return does (as SSX 3's cAppMan::mainLoop does), not as a break does.
inline void cAppMan::runOneModule()
{
    int steps = 0;
    int done = 0;
    ActiveModule->Init();
    endLoadModule();
    ActiveModule->func_00182068();
    Pads->func_0017A658();
    for (;;) {
        SYNCTASK_run(0);
        if (Unknown20 || (!done && Module && Module->unknownSlot2())) {
            done = 1;
        }
        if (done && ActiveModule->unknownSlot2()) {
            delete ActiveModule;
            ActiveModule = 0;
            if (!Unknown20) {
                ActiveModule = CreateModule();
                showLoadModule();
            }
            return;
        }
        while (Pads->GetInputs()) {
            steps++;
            ActiveModule->unknownSlot5();
            if (!D_00337C5C) {
                ActiveModule->unknownSlot6();
            }
            if (steps >= Unknown14) {
                Pads->func_0017A658();
                break;
            }
        }
        if (D_00337C5C) {
            if (!steps || !ActiveModule->unknownSlot6()) {
                ExecutionMan->wait();
            } else {
                steps = 0;
            }
        }
    }
}

// Runs the modules one after another until Unknown20 is set.
void cAppMan::RunModule()
{
    while (!Unknown20) {
        runOneModule();
    }
}
#endif

INCLUDE_ASM("bx/appman", endLoadModule__7cAppMan);
#ifdef SKIP_ASM
void cAppMan::endLoadModule()
{
    if (Module) {
        LoadState = 3;
        while (LoadState == 3) {
            ExecutionMan->wait();
        }
        delete Module;
        Module = 0;
    }
}
#endif

INCLUDE_ASM("bx/appman", showLoadModule__7cAppMan);
#ifdef SKIP_ASM
void cAppMan::showLoadModule()
{
    Module->func_00182060();
    LoadState = 2;
}
#endif

INCLUDE_ASM("bx/appman", OnVBlankEnd__7cAppMan);
#ifdef SKIP_ASM
// Advances the game time, reads the pads for each frame that passed and steps the loading screen.
void cAppMan::OnVBlankEnd()
{
    Unknown10++;
    int before = static_cast<int>(Unknown1C);
    Unknown1C += Unknown18;
    int frames = static_cast<int>(Unknown1C) - before;
    Unknown1C = Unknown1C - static_cast<float>(frames);
    if (Pads) {
        while (frames--) {
            Pads->ReadPads();
        }
    }
    switch (LoadState) {
    case 0:
        break;
    case 1:
        Module->func_00182060();
        LoadState = 2;
        updateLoadModule();
        break;
    case 2:
        updateLoadModule();
        break;
    case 3:
        if (Module->unknownSlot3()) {
            LoadState = 0;
        } else {
            updateLoadModule();
        }
        break;
    }
    ExecutionMan->wakeup();
}
#endif

INCLUDE_ASM("bx/appman", updateLoadModule__7cAppMan);
#ifdef SKIP_ASM
void cAppMan::updateLoadModule()
{
    while (Pads->GetInputs()) {
        Module->unknownSlot5();
    }
    Module->unknownSlot6();
}
#endif

INCLUDE_ASM("bx/appman", func_0017CBA0);

INCLUDE_ASM("bx/appman", func_0017CBC8);

INCLUDE_ASM("bx/appman", func_0017CC08);

// The unit's initialised data. It follows the functions: GCC names the static initialiser after the first global
// that a file defines, and retail's is named after a function.
class cApplication;
cApplication* cAppMan::TheAppMan = 0;
int D_00337C5C = 1;
