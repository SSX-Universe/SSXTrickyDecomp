#include "common.h"
#include "math/vector.h"
#include "sound/bxaudio.h"
#include "_Unknown/tu_0022E6A8.h"

int func_0022E550(); // unnamed: the language's bit

// The first two parameters of a line's event.
struct tUnknown343710 {
    /* 0x0 */ int Unknown0;
    /* 0x4 */ int Unknown4;
};

extern tUnknown343710 D_00343710[];

INCLUDE_ASM("_Unknown/tu_0022E5A8", func_0022E5A8__8cBXAudioi);
#ifdef SKIP_ASM
// Descriptive name: sayLine. Retail copies the three values to the stack before the call, as parameters by value do
// (60.8% with the call written in place).
static inline void sayLine(int a, int b, int language)
{
    func_0022E4E0(a, b, language);
}

// Stops the announcer and says a line of D_00343710, unless line is -1.
void cBXAudio::func_0022E5A8(int line)
{
    func_00228D10(0);
    if (line != -1) {
        // Pointer arithmetic for retail's address order (93.0% with an index).
        sayLine((D_00343710 + line)->Unknown0, (D_00343710 + line)->Unknown4, func_0022E550());
        func_00228998();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0022E5A8", func_0022E628__Fv);
#ifdef SKIP_ASM
// The static initialiser of three t3Vector globals, with the values of crowdsys's func_00221428.
extern t3Vector D_003D2BD8;
extern t3Vector D_003D2BE8;
extern t3Vector D_003D2BF8;

void func_0022E628()
{
    D_003D2BF8.Vector.X = 1.0f;
    D_003D2BF8.Vector.Y = 0.0758f;
    D_003D2BF8.Vector.Z = 0.002f;
    D_003D2BE8.Vector.X = 1.0f;
    D_003D2BE8.Vector.Y = 0.4746f;
    D_003D2BE8.Vector.Z = 0.0f;
    D_003D2BD8.Vector.X = 1.0f;
    D_003D2BD8.Vector.Y = 0.9645f;
    D_003D2BD8.Vector.Z = 0.0f;
}
#endif
