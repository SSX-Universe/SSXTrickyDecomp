#include "common.h"
// The order is retail's: its type names (0x3A1FC8-0x3A25C0) come in the reverse order of the declarations.
#include "ai/motionstates.h"
#include "sound/bxaudio.h"
#include "ai/boarderhandler.h"
#include "bx/appman.h"
#include "sound/speechevents.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("sound/fespeech", GetSpeechLanguageMask__Fv);
#ifdef SKIP_ASM
// The bit that stands for the game's language in the announcer's sentences.
// Descriptive name: Returns the speech bit of the game's language.
int GetSpeechLanguageMask()
{
    switch (cAppMan::TheAppMan->Language) {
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

// Descriptive name: the first two parameters of a line's event, both masks.
struct tFrontEndLine {
    /* 0x0 */ int Sentence;
    /* 0x4 */ int Choice;
};
// Descriptive name: The sentence and the choice of each line the announcer says in the menus.
extern tFrontEndLine kFrontEndLines[];

INCLUDE_ASM("sound/fespeech", SayFrontEndLine__8cBXAudioi);
#ifdef SKIP_ASM
// Descriptive name: sayLine. Retail copies the three values to the stack before the call, as parameters by value do
// (60.8% with the call written in place).
static inline void sayLine(int sentence, int choice, int language)
{
    AddSpeechEvent0(sentence, choice, language);
}

// Stops the announcer and says a line of kFrontEndLines, unless line is -1.
void cBXAudio::SayFrontEndLine(int line)
{
    ClearAndPurge(0);
    if (line != -1) {
        // Pointer arithmetic for retail's address order (93.0% with an index).
        sayLine((kFrontEndLines + line)->Sentence, (kFrontEndLines + line)->Choice, GetSpeechLanguageMask());
        SPEECH_Update();
    }
}
#endif

INCLUDE_ASM("sound/fespeech", _GLOBAL_$I$GetSpeechLanguageMask__Fv);
// The unit's initialised data. It follows the functions: GCC names the static initialiser after the first global
// that a file defines, and retail's is named after a function.
tFrontEndLine kFrontEndLines[81] = {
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
