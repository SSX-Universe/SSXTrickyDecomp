#include "common.h"
#ifdef SKIP_ASM
#include "main/gamedata.h"
#endif

INCLUDE_ASM("main/gamedatactor", compareValues__FPC14cUnknown161720T0);
#ifdef SKIP_ASM
// What compareValues gets; its other members are not known.
struct cUnknown161720 {
    /* 0x0 */ char Unknown0[8]; // see above
    /* 0x8 */ int Value;
};

// Descriptive name: compares two records by their value, the lower first, as qsort asks for it. No caller found.
int compareValues(const cUnknown161720* first, const cUnknown161720* second)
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
