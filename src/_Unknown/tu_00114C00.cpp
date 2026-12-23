#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "ai.h"
#pragma implementation "aimanager.h"
#endif
#include "ai/ai.h"
#include "realmem.h"

INCLUDE_ASM("_Unknown/tu_00114C00", __3cAIi);

INCLUDE_ASM("_Unknown/tu_00114C00", __tf3cAI);

INCLUDE_ASM("_Unknown/tu_00114C00", _$_3cAI);
#ifdef SKIP_ASM
cAI::~cAI()
{
}
#endif

INCLUDE_RODATA("_Unknown/tu_00114C00", D_00364930);

INCLUDE_RODATA("_Unknown/tu_00114C00", D_00364940);

INCLUDE_ASM("_Unknown/tu_00114C00", __tf15cEndRaceHandler);

INCLUDE_ASM("_Unknown/tu_00114C00", __tf12cRaceHandler);

INCLUDE_ASM("_Unknown/tu_00114C00", __tf17cStartRaceHandler);

INCLUDE_ASM("_Unknown/tu_00114C00", __tf17cCountdownHandler);

INCLUDE_RODATA("_Unknown/tu_00114C00", D_003649B0);

INCLUDE_ASM("_Unknown/tu_00114C00", __tf15cPreRaceHandler);

void cAIStateHandler::OnLoseState(cAI& ai)
{
}

INCLUDE_ASM("_Unknown/tu_00114C00", __tf15cAIStateHandler);

INCLUDE_ASM("_Unknown/tu_00114C00", keepRiderRelations__15tAIUnknownTable);
#ifdef SKIP_ASM
void tAIUnknownTable::keepRiderRelations()
{
    keepRelations(&Unknown320C, Roster.Count, Roster.Entries);
}
#endif

INCLUDE_ASM("_Unknown/tu_00114C00", __builtin_delete);
#ifdef SKIP_ASM
// Gives a block back to the game's pool when it came from there, otherwise to REAL.
void operator delete(void* block)
{
    int offset = (int)block - gBlockMan.Start;
    int inPool = 0;
    if (offset > 0) {
        inPool = offset < gBlockMan.Size;
    }
    if (inPool) {
        func_0023D420(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_RODATA("_Unknown/tu_00114C00", _vt$21cReplayEndRaceHandler);

INCLUDE_RODATA("_Unknown/tu_00114C00", _vt$20cSelectLessonHandler);

INCLUDE_ASM("_Unknown/tu_00114C00", __tf8cAIState);

void cReplayEndRaceHandler::OnUpdate(cAI& ai)
{
}

INCLUDE_ASM("_Unknown/tu_00114C00", OnGainState__21cReplayEndRaceHandlerR3cAI);
#ifdef SKIP_ASM
void cReplayEndRaceHandler::OnGainState(cAI& ai)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00114C00", func_00115048);

void cSelectLessonHandler::OnUpdate(cAI& ai)
{
}

void cSelectLessonHandler::OnLoseState(cAI& ai)
{
}

INCLUDE_ASM("_Unknown/tu_00114C00", OnGainState__20cSelectLessonHandlerR3cAI);
#ifdef SKIP_ASM
void cSelectLessonHandler::OnGainState(cAI& ai)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00114C00", __tf20cSelectLessonHandler);
