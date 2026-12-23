#include "common.h"
#ifdef SKIP_ASM
#include "bx/appman.h"
#endif

INCLUDE_ASM("_Unknown/tu_0022E550", func_0022E550__Fv);
#ifdef SKIP_ASM
// The bit that stands for the game's language in the announcer's sentences.
int func_0022E550()
{
    switch (D_00337C58->Unknown58) {
    case kLanguageGerman:
        return 2;
    case kLanguageAmerican:
    case kLanguageBritish:
        return 1;
    case kLanguageFrench:
        return 8;
    case kLanguageJapanese:
        return 4;
    default:
        return 1;
    }
}
#endif
