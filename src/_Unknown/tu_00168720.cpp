#include "common.h"
#ifdef SKIP_ASM
#include "ai/ai.h"

// descriptive name
struct tRiderOption {
    /* 0x00 */ int Id;
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int Unknown08;
    /* 0x0C */ int Unknown0C;
};

extern const char* D_0032F380[];
extern tRiderOption D_003CD0E0[12][7];
extern int D_003CD620[12][12];
#endif

INCLUDE_ASM("_Unknown/tu_00168720", func_00168720__16cAIUnknown32ECF0iiii);

INCLUDE_ASM("_Unknown/tu_00168720", func_001687F0);

INCLUDE_ASM("_Unknown/tu_00168720", func_001688F0);

INCLUDE_ASM("_Unknown/tu_00168720", func_001689E0);

INCLUDE_ASM("_Unknown/tu_00168720", func_00168A18);

INCLUDE_ASM("_Unknown/tu_00168720", func_00168B80);

INCLUDE_ASM("_Unknown/tu_00168720", func_00168B88__16cAIUnknown32ECF0P16tAIUnknownRoster);

INCLUDE_ASM("_Unknown/tu_00168720", func_001691F0);

INCLUDE_ASM("_Unknown/tu_00168720", func_00169378);

void func_00169638()
{
}

INCLUDE_ASM("_Unknown/tu_00168720", __13tRaceLoadList);
#ifdef SKIP_ASM
tRaceLoadList::tRaceLoadList()
{
    func_00169688();
}
#endif

INCLUDE_ASM("_Unknown/tu_00168720", _$_13tRaceLoadList);
#ifdef SKIP_ASM
tRaceLoadList::~tRaceLoadList()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00168720", func_00169688__13tRaceLoadList);
#ifdef SKIP_ASM
void tRaceLoadList::func_00169688()
{
    Modes = 0;
    Mode = 16;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168720", func_00169698__13tRaceLoadListP16tAIUnknownRoster);

INCLUDE_ASM("_Unknown/tu_00168720", func_00169948__13tRaceLoadListPi);
#ifdef SKIP_ASM
// 54.8%, see doc/problematic_functions.md
int* tRaceLoadList::func_00169948(int* count)
{
    *count = 0;
    while (*count < 90 && Animations[*count] != 0x1BF) {
        (*count)++;
    }
    return Animations;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168720", func_001699A0__13tRaceLoadListi);

INCLUDE_ASM("_Unknown/tu_00168720", func_00169B60__13tRaceLoadListPi);
#ifdef SKIP_ASM
// 67.3%, see doc/problematic_functions.md
int* tRaceLoadList::func_00169B60(int* count)
{
    int* list = Sounds;
    *count = 0;
    while (*count < 6 && list[*count] != -1) {
        (*count)++;
    }
    return list;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168720", func_00169BB8__13tRaceLoadList);
#ifdef SKIP_ASM
const char* tRaceLoadList::func_00169BB8()
{
    return D_0032F380[Modes[Mode].View];
}
#endif

INCLUDE_ASM("_Unknown/tu_00168720", func_00169BE8__13tRaceLoadListP8cBoarderi);

INCLUDE_ASM("_Unknown/tu_00168720", func_00169D28);

INCLUDE_ASM("_Unknown/tu_00168720", func_00169D58);

INCLUDE_ASM("_Unknown/tu_00168720", func_00169DF8);

INCLUDE_ASM("_Unknown/tu_00168720", func_00169E38);

INCLUDE_ASM("_Unknown/tu_00168720", func_0016A978);

INCLUDE_ASM("_Unknown/tu_00168720", func_0016A998);

INCLUDE_ASM("_Unknown/tu_00168720", func_0016A9D8__15tAIUnknownTableP19tAIUnknownTableSlotP15tAIUnknownEntry);

INCLUDE_ASM("_Unknown/tu_00168720", func_0016AE68__15tAIUnknownTableP16tAIUnknown331EA8iP15tAIUnknownEntry);

INCLUDE_ASM("_Unknown/tu_00168720", func_0016B1D0__15tAIUnknownTableii);
#ifdef SKIP_ASM
int tAIUnknownTable::func_0016B1D0(int rider, int index)
{
    return D_003CD620[rider][index];
}
#endif

INCLUDE_ASM("_Unknown/tu_00168720", func_0016B1F8__15tAIUnknownTableii);
#ifdef SKIP_ASM
int tAIUnknownTable::func_0016B1F8(int rider, int index)
{
    return D_003CD0E0[rider][index].Id;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168720", func_0016B220__15tAIUnknownTableii);
#ifdef SKIP_ASM
int tAIUnknownTable::func_0016B220(int rider, int index)
{
    return D_003CD0E0[rider][index].Unknown08;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168720", func_0016B248__15tAIUnknownTableii);
#ifdef SKIP_ASM
int tAIUnknownTable::func_0016B248(int rider, int index)
{
    return D_003CD0E0[rider][index].Unknown04;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168720", func_0016B270__15tAIUnknownTableii);
#ifdef SKIP_ASM
int tAIUnknownTable::func_0016B270(int rider, int index)
{
    return D_003CD0E0[rider][index].Unknown0C;
}
#endif

INCLUDE_ASM("_Unknown/tu_00168720", func_0016B298__15tAIUnknownTablePUcPCUc);

INCLUDE_ASM("_Unknown/tu_00168720", func_0016B330);

INCLUDE_ASM("_Unknown/tu_00168720", func_0016B3F8);

INCLUDE_ASM("_Unknown/tu_00168720", func_0016B4C0);

INCLUDE_ASM("_Unknown/tu_00168720", func_0016B588);

INCLUDE_ASM("_Unknown/tu_00168720", func_0016B650__15tAIUnknownTablei);

INCLUDE_ASM("_Unknown/tu_00168720", func_0016B6D8);

INCLUDE_ASM("_Unknown/tu_00168720", func_0016B7B0);

INCLUDE_ASM("_Unknown/tu_00168720", func_0016B860);

INCLUDE_ASM("_Unknown/tu_00168720", func_0016B8E0);
