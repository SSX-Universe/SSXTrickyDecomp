#include "common.h"
#include "ai/ai.h"
#include "realmem.h"

INCLUDE_ASM("_Unknown/tu_00114C00", __3cAIi);
#ifdef SKIP_ASM
cAI::cAI(int bucket) : cBxObjNode(bucket)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00114C00", __tf3cAI);

INCLUDE_ASM("_Unknown/tu_00114C00", _$_3cAI);
#ifdef SKIP_ASM
cAI::~cAI()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00114C00", __tf15cEndRaceHandler);

INCLUDE_ASM("_Unknown/tu_00114C00", __tf12cRaceHandler);

INCLUDE_ASM("_Unknown/tu_00114C00", __tf17cStartRaceHandler);

INCLUDE_ASM("_Unknown/tu_00114C00", __tf17cCountdownHandler);

INCLUDE_ASM("_Unknown/tu_00114C00", __tf15cPreRaceHandler);

void func_00114F28()
{
}

INCLUDE_ASM("_Unknown/tu_00114C00", __tf15cAIStateHandler);

INCLUDE_ASM("_Unknown/tu_00114C00", func_00114F70__15tAIUnknownTable);
#ifdef SKIP_ASM
void tAIUnknownTable::func_00114F70()
{
    func_0016C228(&Unknown320C, Roster.Count, Roster.Entries);
}
#endif

INCLUDE_ASM("_Unknown/tu_00114C00", __builtin_delete);
#ifdef SKIP_ASM
// Gives a block back to the game's pool when it came from there, otherwise to REAL.
void operator delete(void* block)
{
    int offset = (int)block - D_00345E48.Start;
    int inPool = 0;
    if (offset > 0) {
        inPool = offset < D_00345E48.Size;
    }
    if (inPool) {
        func_0023D420(&D_00345E48, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00114C00", __tf8cAIState);

void func_00115038()
{
}

void func_00115040()
{
}

INCLUDE_ASM("_Unknown/tu_00114C00", func_00115048);

void func_00115098()
{
}

void func_001150A0()
{
}

void func_001150A8()
{
}
