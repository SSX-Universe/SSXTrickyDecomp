#include "common.h"
// The order is retail's: its type names (0x3A1FC8-0x3A25C0) come in the reverse order of the declarations.
#include "ai/motionstates.h"
#include "sound/bxaudio.h"
#include "ai/boarderhandler.h"
#include "bx/appman.h"
#include "_Unknown/tu_0022E6A8.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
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

// The first two parameters of a line's event.
struct tUnknown343710 {
    /* 0x0 */ int Unknown0;
    /* 0x4 */ int Unknown4;
};
// Descriptive name: The sentence and the choice of each line the announcer says in the menus.
extern tUnknown343710 kFrontEndLines[];

INCLUDE_ASM("_Unknown/tu_0022E550", SayFrontEndLine__8cBXAudioi);
#ifdef SKIP_ASM
// Descriptive name: sayLine. Retail copies the three values to the stack before the call, as parameters by value do
// (60.8% with the call written in place).
static inline void sayLine(int a, int b, int language)
{
    AddSpeechEvent0(a, b, language);
}

// Stops the announcer and says a line of kFrontEndLines, unless line is -1.
void cBXAudio::SayFrontEndLine(int line)
{
    ClearAndPurge(0);
    if (line != -1) {
        // Pointer arithmetic for retail's address order (93.0% with an index).
        sayLine((kFrontEndLines + line)->Unknown0, (kFrontEndLines + line)->Unknown4, GetSpeechLanguageMask());
        SPEECH_Update();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0022E550", _GLOBAL_$I$GetSpeechLanguageMask__Fv);
// The unit's initialised data. It follows the functions: GCC names the static initialiser after the first global
// that a file defines, and retail's is named after a function.
tUnknown343710 kFrontEndLines[81] = {
    { 0x1, 0x20000000 }, { 0x1, 0x1 }, { 0x1, 0x2 }, { 0x2, 0x20000000 },
    { 0x2, 0x1 }, { 0x2, 0x2 }, { 0x2, 0x4 }, { 0x4, 0x20000000 },
    { 0x4, 0x1 }, { 0x4, 0x2 }, { 0x4, 0x4 }, { 0x4, 0x8 },
    { 0x4, 0x10 }, { 0x8, 0x20000000 }, { 0x8, 0x1 }, { 0x8, 0x2 },
    { 0x10, 0x20000000 }, { 0x10, 0x1 }, { 0x10, 0x2 }, { 0x10, 0x4 },
    { 0x10, 0x8 }, { 0x10, 0x10 }, { 0x10, 0x20 }, { 0x10, 0x40 },
    { 0x10, 0x80 }, { 0x10, 0x100 }, { 0x10, 0x200 }, { 0x10, 0x400 },
    { 0x10, 0x800 }, { 0x20, 0x20000000 }, { 0x20, 0x1 }, { 0x20, 0x2 },
    { 0x20, 0x4 }, { 0x20, 0x8 }, { 0x20, 0x10 }, { 0x20, 0x20 },
    { 0x40, 0x20000000 }, { 0x40, 0x1 }, { 0x40, 0x2 }, { 0x40, 0x4 },
    { 0x40, 0x8 }, { 0x40, 0x10 }, { 0x40, 0x20 }, { 0x80, 0x20000000 },
    { 0x80, 0x1 }, { 0x80, 0x2 }, { 0x80, 0x4 }, { 0x100, 0x20000000 },
    { 0x100, 0x1 }, { 0x100, 0x2 }, { 0x100, 0x4 }, { 0x100, 0x8 },
    { 0x100, 0x10 }, { 0x100, 0x20 }, { 0x100, 0x40 }, { 0x100, 0x80 },
    { 0x100, 0x100 }, { 0x100, 0x200 }, { 0x400, 0x1 }, { 0x400, 0x2 },
    { 0x400, 0x4 }, { 0x400, 0x8 }, { 0x400, 0x10 }, { 0x400, 0x20 },
    { 0x400, 0x40 }, { 0x400, 0x80 }, { 0x400, 0x100 }, { 0x800, 0x1 },
    { 0x800, 0x2 }, { 0x800, 0x4 }, { 0x800, 0x8 }, { 0x800, 0x10 },
    { 0x800, 0x20 }, { 0x800, 0x40 }, { 0x800, 0x80 }, { 0x800, 0x100 },
    { 0x800, 0x200 }, { 0x800, 0x400 }, { 0x800, 0x800 }, { 0x1000, 0x1 },
    { 0x1000, 0x2 }
};
