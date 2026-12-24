#include "common.h"
#ifdef SKIP_ASM
#include "main/gamedata.h"
#endif

INCLUDE_ASM("main/gamedatactor", func_00161720__FPC14cUnknown161720T0);
#ifdef SKIP_ASM
// What func_00161720 gets; its other members are not known.
struct cUnknown161720 {
    /* 0x0 */ char Unknown0[8];
    /* 0x8 */ int Value;
};

// Compares two records by their value, the lower first, as qsort asks for it. Nothing calls it.
int func_00161720(const cUnknown161720* first, const cUnknown161720* second)
{
    return first->Value - second->Value;
}
#endif

INCLUDE_ASM("main/gamedatactor", __9cGameData);
#ifdef SKIP_ASM
cGameData::cGameData()
{
}
#endif

INCLUDE_ASM("main/gamedatactor", _$_9cGameData);
#ifdef SKIP_ASM
cGameData::~cGameData()
{
}
#endif
