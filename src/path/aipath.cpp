#include "common.h"
#include "path/pathsys.h"

INCLUDE_ASM("path/aipath", populateDataWithDefaults__7cAIPath);
#ifdef SKIP_ASM
void cAIPath::populateDataWithDefaults()
{
    PathAttributes = 0x32;
    IsResetPath = 1;
}
#endif

INCLUDE_ASM("path/aipath", populateData__7cAIPathPcii);
#ifdef SKIP_ASM
// 55%, see doc/problematic_functions.md
void cAIPath::populateData(char* p, int id, int size)
{
    if (id == 100) {
        pathREAD_tInt32(&PathAttributes, p);
    } else if (id == 101) {
        pathREAD_tInt32(&IsResetPath, p);
    }
}
#endif
