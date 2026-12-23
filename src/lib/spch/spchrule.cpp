#include "common.h"

#ifdef SKIP_ASM
#include "spch_internal.h"

struct RuleTable {
    char Unknown00[6];
    unsigned char b6;
};
#endif

INCLUDE_ASM("lib/spch/spchrule", iSPCH_SentenceUsesParm);
#ifdef SKIP_ASM
int iSPCH_SentenceUsesParm(VoxSentence* sentence, int id)
{
    int n = sentence->b3 >> 2;
    int i = 0;
    int found = 0;

    for (; i < n; i++) {
        VoxPhrase* phrase = reinterpret_cast<VoxPhrase*>(reinterpret_cast<char*>(sentence) + sentence->hdr[i] * 4);
        int j;

        if (phrase->key.b2 == id) {
            found = 1;
            break;
        }
        for (j = 0; j < 4; j++) {
            if (phrase->ids[j] == id) {
                found = 1;
                break;
            }
        }
    }
    return found;
}
#endif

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

INCLUDE_ASM("lib/spch/spchrule", iSPCH_RuleSet);
#ifdef SKIP_ASM
// 97.0%, see doc/problematic_functions.md
// Reports the values of the rules the chosen sentence uses.
void iSPCH_RuleSet(EventKey* key, UnkEventRec* rec, int which, int* args)
{
    int dat;
    int n;
    int i;
    VoxSentence* sentence;
    RuleEntry* rules;

    if (D_00348DE0.setRule == 0) {
        return;
    }
    func_002BB750(key, &dat);
    n = rec->extra;
    sentence = reinterpret_cast<VoxSentence*>(reinterpret_cast<char*>(rec) + rec->index[which] * 4);
    rules = eventRules(rec);
    for (i = 0; i < n; i++) {
        RuleValues rule;

        rule.a = rules[i].a;
        rule.b = rules[i].b;
        rule.c = rules[i].c;
        int id = rule.a;
        int parm = rule.b;
        switch (rule.c) {
        case 0:
        case 3:
            if (iSPCH_SentenceUsesParm(sentence, parm)) {
                D_00348DE0.setRule(key, id, args[parm], dat);
            }
            break;
        case 1:
        case 2:
        case 4:
        case 5:
            break;
        }
    }
}
#endif

INCLUDE_ASM("lib/spch/spchrule", iSPCH_GetRuleSettings);
#ifdef SKIP_ASM
// 95.9%, see doc/problematic_functions.md
// Asks the game for each rule of an event; returns the bits that are set and stores the unanswered ones in missed.
int iSPCH_GetRuleSettings(EventKey* key, UnkEventRec* rec, int* args, unsigned char* missed)
{
    int dat;
    unsigned char result = 0;
    unsigned char miss = 0;
    int parm;
    int n;
    RuleEntry* rules;

    func_002BB750(key, &dat);
    n = rec->extra;
    rules = eventRules(rec);
    for (parm = 1; parm < 21; parm++) {
        for (int i = 0; i < n; i++) {
            RuleValues rule;
            int value;
            int got = 0;

            rule.a = rules[i].a;
            rule.b = rules[i].b;
            rule.c = rules[i].c;
            int ruleParm = rule.b;
            if (parm == 20) {
                if (ruleParm != 0) {
                    continue;
                }
                value = 0;
            } else {
                if (ruleParm != parm) {
                    continue;
                }
                value = args[parm];
            }
            unsigned char bit = 1 << (7 - i);
            int id = rule.a;
            if (rule.c == 4) {
                got = args[ruleParm] != 0 ? bit : 0;
            } else {
                int answer;

                if (D_00348DE0.getRule != 0) {
                    answer = D_00348DE0.getRule(key, id, value, dat);
                } else {
                    answer = -1;
                }
                if (answer == 0) {
                    got = 0;
                } else if (answer > 0) {
                    got = bit;
                } else {
                    miss |= bit;
                }
            }
            result |= got;
        }
    }
    *missed = miss;
    return result;
}
#endif

INCLUDE_ASM("lib/spch/spchrule", iSPCH_TestRuleBits);
#ifdef SKIP_ASM
int iSPCH_TestRuleBits(unsigned char value, unsigned char ignore, EventSpec* key)
{
    int care = key->mask & ~ignore;
    return ((key->value ^ value) & care) == 0;
}
#endif
