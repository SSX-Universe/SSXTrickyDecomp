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
#include "stdio.h"
#include "synctask.h"
#include "string.h"
#include "main/application.h"


INCLUDE_ASM("bx/appman", __7cAppManP13cExecutionMan);
#ifdef SKIP_ASM
cAppMan::cAppMan(cExecutionMan* executionMan)
{
    cAppMan::TheAppMan = static_cast<cApplication*>(this);
    ExecutionMan = executionMan;
    MaxUpdateSteps = 10;
    GameRate = 1.0f;
    Pads = 0;
    TimerTick = 0;
    FracTick = 0;
}
#endif

INCLUDE_ASM("bx/appman", Run__7cAppManiPPc);
#ifdef SKIP_ASM
int cAppMan::Run(int argc, char** argv)
{
    Module = 0;
    LoadState = kLoadIdle;
    Quit = false;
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
// Descriptive name: whether a frame is drawn once after its updates, and not after each of them.
extern int gRenderAfterUpdates;

// Descriptive name: runs one module: starts it, steps it while it runs, then deletes it and makes the next one.
// Inlined in retail: written in place in RunModule, the function drops to 26%, because retail leaves the inner loop
// from its middle as a return does (as SSX 3's cAppMan::mainLoop does), not as a break does.
inline void cAppMan::runOneModule()
{
    int steps = 0;
    int done = 0;
    ActiveModule->Init();
    endLoadModule();
    ActiveModule->gainFocus();
    Pads->flush();
    for (;;) {
        SYNCTASK_run(0);
        if (Quit || (!done && Module && Module->unknownSlot2())) {
            done = 1;
        }
        if (done && ActiveModule->unknownSlot2()) {
            delete ActiveModule;
            ActiveModule = 0;
            if (!Quit) {
                ActiveModule = CreateModule();
                showLoadModule();
            }
            return;
        }
        while (Pads->GetInputs()) {
            steps++;
            ActiveModule->unknownSlot5();
            if (!gRenderAfterUpdates) {
                ActiveModule->unknownSlot6();
            }
            if (steps >= MaxUpdateSteps) {
                Pads->flush();
                break;
            }
        }
        if (gRenderAfterUpdates) {
            if (!steps || !ActiveModule->unknownSlot6()) {
                ExecutionMan->wait();
            } else {
                steps = 0;
            }
        }
    }
}

// Runs the modules one after another until Quit is set.
void cAppMan::RunModule()
{
    while (!Quit) {
        runOneModule();
    }
}
#endif

INCLUDE_ASM("bx/appman", endLoadModule__7cAppMan);
#ifdef SKIP_ASM
void cAppMan::endLoadModule()
{
    if (Module) {
        LoadState = kLoadEnd;
        while (LoadState == kLoadEnd) {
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
    Module->onShow();
    LoadState = kLoadFinished;
}
#endif

INCLUDE_ASM("bx/appman", OnVBlankEnd__7cAppMan);
#ifdef SKIP_ASM
// Advances the game time, reads the pads for each frame that passed and steps the loading screen.
void cAppMan::OnVBlankEnd()
{
    TimerTick++;
    int before = static_cast<int>(FracTick);
    FracTick += GameRate;
    int frames = static_cast<int>(FracTick) - before;
    FracTick = FracTick - static_cast<float>(frames);
    if (Pads) {
        while (frames--) {
            Pads->ReadPads();
        }
    }
    switch (LoadState) {
    case kLoadIdle:
        break;
    case kLoadActive:
        Module->onShow();
        LoadState = kLoadFinished;
        updateLoadModule();
        break;
    case kLoadFinished:
        updateLoadModule();
        break;
    case kLoadEnd:
        if (Module->unknownSlot3()) {
            LoadState = kLoadIdle;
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
int gRenderAfterUpdates = 1;
