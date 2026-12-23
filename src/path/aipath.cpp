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
void cAIPath::populateData(char* p, int id, int size)
{
    if (id == 100) {
        pathREAD_tInt32(&PathAttributes, p);
        return;
    }
    if (id == 101) {
        pathREAD_tInt32(&IsResetPath, p);
    }
}
#endif

INCLUDE_ASM("path/aipath", func_00196758);

INCLUDE_ASM("path/aipath", func_00196858__FP7cAIPathf);

INCLUDE_ASM("path/aipath", func_001968C8);

INCLUDE_ASM("path/aipath", func_00196930);

INCLUDE_ASM("path/aipath", func_00196938);

INCLUDE_ASM("path/aipath", __tf7cAIPath);
