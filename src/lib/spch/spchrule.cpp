#include "common.h"

#ifdef SKIP_ASM
#include "spch_internal.h"

struct RuleTable {
    char Unknown00[6];
    unsigned char b6;
};

struct RuleEntry {
    unsigned char a, b, c;
};

struct RuleValues {
    int a, b, c;
};

struct EventSpec {
    unsigned char Unknown00;
    unsigned char mask;
    unsigned char value;
};
#endif

INCLUDE_ASM("lib/spch/spchrule", func_002BE218);

INCLUDE_ASM("lib/spch/spchrule", iSPCH_GetRuleID);
#ifdef SKIP_ASM
int iSPCH_GetRuleID(RuleTable* table, unsigned int index)
{
    int result = -1;
    RuleValues entry;
    unsigned char* base = (unsigned char*)table + (((table->b6 * 2 + 3) & 0x3FC) + 0xC);

    if (index < 8) {
        entry.a = ((RuleEntry*)base)[index].a;
        entry.b = ((RuleEntry*)base)[index].b;
        entry.c = ((RuleEntry*)base)[index].c;
        result = entry.a;
    }
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchrule", func_002BE310);

INCLUDE_ASM("lib/spch/spchrule", func_002BE468);

INCLUDE_ASM("lib/spch/spchrule", iSPCH_TestRuleBits);
#ifdef SKIP_ASM
int iSPCH_TestRuleBits(unsigned char value, unsigned char ignore, EventSpec* key)
{
    int care = key->mask & ~ignore;
    return ((key->value ^ value) & care) == 0;
}
#endif
