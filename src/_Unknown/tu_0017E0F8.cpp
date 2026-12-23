#include "common.h"
#ifdef SKIP_ASM
#include "main/loadmodules.h"

class cVideoLoadModule : public cLoadModule {
public:
    virtual ~cVideoLoadModule();
    virtual int unknownSlot3();
};
#endif

INCLUDE_ASM("_Unknown/tu_0017E0F8", cGame__cGame);

INCLUDE_ASM("_Unknown/tu_0017E0F8", cGame__Init);

INCLUDE_ASM("_Unknown/tu_0017E0F8", cGame___cGame);

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_0017F078);

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_0017F0F8);

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_0017F158__FP13cAIUnknown730);

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_0017F168);

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_0017F190);

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_0017F1A0);

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_0017F1F0);

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_0017F328);

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_0017F390);

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_00180030);

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_001802B8);

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_00180350__FP13cAIUnknown730);

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_00180518);

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_00180760);

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_00180848);

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_00180A10);

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_00180B58__FP13cAIUnknown730);

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_00180C70);

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_00180D08);

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_00180DF0);

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_00180E00);

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_001811A0);

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_00181470__Fi);
#ifdef SKIP_ASM
#include "ai/ai.h"
#include "bx/appman.h"

// 83.6%, see doc/problematic_functions.md
cAIUnknownA0* func_00181470(int id)
{
    if (id < D_00337C58->Unknown730->Unknown294) {
        return D_00337C58->Unknown730->Views[id].Unknown10;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_001814A8__13cAIUnknown730i);

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_001814C0);

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_001815A0);

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_00181638);

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_00181878);

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_001818C0);

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_00181908);

void func_001819B0()
{
}

void func_001819B8()
{
}

void func_001819C0()
{
}

INCLUDE_ASM("_Unknown/tu_0017E0F8", unknownSlot3__16cVideoLoadModule);
#ifdef SKIP_ASM
int cVideoLoadModule::unknownSlot3()
{
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017E0F8", func_001819D0);

void func_001819D8()
{
}

INCLUDE_ASM("_Unknown/tu_0017E0F8", _$_16cVideoLoadModule);
#ifdef SKIP_ASM
cVideoLoadModule::~cVideoLoadModule()
{
}
#endif
