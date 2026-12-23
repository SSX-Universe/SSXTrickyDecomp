#include "common.h"
#ifdef SKIP_ASM
#include "main/gamedata.h"
#endif

INCLUDE_ASM("_Unknown/tu_00161720", func_00161720__FPC14cUnknown161720T0);
#ifdef SKIP_ASM
// What func_00161720 compares: only the member at 0x8 is known.
struct cUnknown161720 {
    /* 0x0 */ char Unknown0[8];
    /* 0x8 */ int Unknown8;
};

// The order of two of them, as a sort wants it. No caller is known.
int func_00161720(const cUnknown161720* first, const cUnknown161720* second)
{
    return first->Unknown8 - second->Unknown8;
}
#endif

INCLUDE_ASM("_Unknown/tu_00161720", __15tAIUnknownTable);
#ifdef SKIP_ASM
tAIUnknownTable::tAIUnknownTable()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00161720", _$_15tAIUnknownTable);
#ifdef SKIP_ASM
tAIUnknownTable::~tAIUnknownTable()
{
}
#endif
