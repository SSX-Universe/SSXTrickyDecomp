#include "common.h"

#ifdef SKIP_ASM
#include "bx/ps2main.h"
#include "realmem.h"
#endif

INCLUDE_ASM("_Unknown/tu_001820B0", main);
#ifdef SKIP_ASM
// 97.6%, see doc/problematic_functions.md
int main(int argc, char** argv)
{
    cExecutionMan* execution = bxInitExecution();
    cAppMan* app = new ("Application", 0x80000000) cApplication(execution);
    int result = app->Run(argc, argv);
    delete app;
    return result;
}
#endif
