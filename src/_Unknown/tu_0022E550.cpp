#include "common.h"
#ifdef SKIP_ASM
#include "bx/appman.h"
#endif

INCLUDE_ASM("_Unknown/tu_0022E550", GetSpeechLanguageMask__Fv);
#ifdef SKIP_ASM
// The bit that stands for the game's language in the announcer's sentences.
// Descriptive name: Returns the speech bit of the game's language.
int GetSpeechLanguageMask()
{
    switch (cAppMan::TheAppMan->Unknown58) {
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
