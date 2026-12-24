#include "common.h"
#ifdef SKIP_ASM
// The order follows retail's .rodata, which has the type names of these headers' classes, the last declared first.
#include "gamedelete.h"
#include "ai/motionstates.h"
#include "bx/appman.h"
#include "fe/fe3dscene.h"
#include "sound/soundsys.h"
#include "ai/boarderhandler.h"
#include "fe/fe3dsound.h"
#include "fe/fe3dinput.h"
#include "input/padcache.h"
#include "string.h"
#include "main/gamedata.h"
#include "render/bxps2tex.h"
// These two add part of the static initialiser retail has.
#include "ui/overlaydefaults.h"
#include "ui/overlaycolours.h"
#include "main/riderstats.h"

// Descriptive name: The buttons of the cheat that unlocks everything.
extern int kUnlockAllCode[12];
// Descriptive name: The buttons of the cheat that gives full attributes.
extern int kMaxAttribCode[12];
// Descriptive name: The buttons of the Mallora cheat.
extern int kMalloraCode[12];
// Descriptive name: The buttons of each character's cheat.
extern int kCharacterCodes[1][12];

// The one cFE3DWidget::sendInput sends keys through.
tFE3DUnknown74 gKeyMessage(0);
#endif

INCLUDE_ASM("fe/fe3dinput", CheatMatchHelper__FPCiT0);
#ifdef SKIP_ASM
int CheatMatchHelper(const int* buttons, const int* code)
{
    return memcmp(buttons, code, 12 * sizeof(int)) == 0;
}
#endif

INCLUDE_ASM("fe/fe3dinput", isEnterKey__FPCi);
#ifdef SKIP_ASM
int isEnterKey(const int* key)
{
    return *key == '\r';
}
#endif

INCLUDE_ASM("fe/fe3dinput", isEscapeKey__FPCi);
#ifdef SKIP_ASM
int isEscapeKey(const int* key)
{
    return *key == kKey_Escape;
}
#endif

INCLUDE_ASM("fe/fe3dinput", isSelectKey__FPC14tFE3DUnknown74);
#ifdef SKIP_ASM
int isSelectKey(const tFE3DUnknown74* record)
{
    return record->Unknown00 == 'd' || record->Unknown00 == '\r';
}
#endif

INCLUDE_ASM("fe/fe3dinput", isBackKey__FPC14tFE3DUnknown74);
#ifdef SKIP_ASM
int isBackKey(const tFE3DUnknown74* record)
{
    return record->Unknown00 == 'b' || record->Unknown00 == kKey_Escape;
}
#endif

INCLUDE_ASM("fe/fe3dinput", isKeyA__FPC14tFE3DUnknown74);
#ifdef SKIP_ASM
int isKeyA(const tFE3DUnknown74* record)
{
    return record->Unknown00 == 'a';
}
#endif

INCLUDE_ASM("fe/fe3dinput", isKeyC__FPCi);
#ifdef SKIP_ASM
int isKeyC(const int* key)
{
    return *key == 'c';
}
#endif

INCLUDE_ASM("fe/fe3dinput", isUpKey__FPCi);
#ifdef SKIP_ASM
int isUpKey(const int* key)
{
    return *key == kKey_Up;
}
#endif

INCLUDE_ASM("fe/fe3dinput", isDownKey__FPCi);
#ifdef SKIP_ASM
int isDownKey(const int* key)
{
    return *key == kKey_Down;
}
#endif

INCLUDE_ASM("fe/fe3dinput", isLeftKey__FPCi);
#ifdef SKIP_ASM
int isLeftKey(const int* key)
{
    return *key == kKey_Left;
}
#endif

INCLUDE_ASM("fe/fe3dinput", isRightKey__FPCi);
#ifdef SKIP_ASM
int isRightKey(const int* key)
{
    return *key == kKey_Right;
}
#endif

INCLUDE_ASM("fe/fe3dinput", isLowerRKey__FPCi);
#ifdef SKIP_ASM
// Descriptive name: Whether the key is 'r'.
int isLowerRKey(const int* key)
{
    return *key == 'r';
}
#endif

INCLUDE_ASM("fe/fe3dinput", isUpperRKey__FPCi);
#ifdef SKIP_ASM
// Descriptive name: Whether the key is 'R'.
int isUpperRKey(const int* key)
{
    return *key == 'R';
}
#endif

INCLUDE_ASM("fe/fe3dinput", isLowerLKey__FPCi);
#ifdef SKIP_ASM
// Descriptive name: Whether the key is 'l'.
int isLowerLKey(const int* key)
{
    return *key == 'l';
}
#endif

INCLUDE_ASM("fe/fe3dinput", isUpperLKey__FPCi);
#ifdef SKIP_ASM
// Descriptive name: Whether the key is 'L'.
int isUpperLKey(const int* key)
{
    return *key == 'L';
}
#endif

INCLUDE_ASM("fe/fe3dinput", isPadConnected__FP14tFE3DUnknown74);
#ifdef SKIP_ASM
int isPadConnected(tFE3DUnknown74* record)
{
    return cAppMan::TheAppMan->Pads->GetPad(record->Index)->Unknown04;
}
#endif

INCLUDE_ASM("fe/fe3dinput", func_0026CF28__FP14tFE3DUnknown74i);
#ifdef SKIP_ASM
void func_0026CF28(tFE3DUnknown74* record, int value)
{
    cAppMan::TheAppMan->Pads->GetPad(record->Index)->Unknown08 = value;
}
#endif

INCLUDE_ASM("fe/fe3dinput", readPad__FP14tFE3DUnknown74);
#ifdef SKIP_ASM
// Descriptive name: Reads the key that is pressed on a pad. While L1 and R1 are held the buttons are collected instead, and
// tried as a cheat once twelve have been pressed and L1 and R1 are let go.
void readPad(tFE3DUnknown74* record)
{
    if (!isPadConnected(record)) {
        return;
    }
    record->Unknown00 = cAppMan::TheAppMan->Pads->GetPad(record->Index)->Unknown2C;
    if (record->Unknown00) {
        record->func_0026D1C8();
    }
    if (!record->Unknown38) {
        return;
    }
    if ((cAppMan::TheAppMan->Pads->GetPad(record->Index)->Unknown10 & (PAD_LSHIFT | PAD_RSHIFT))
        == (PAD_LSHIFT | PAD_RSHIFT)) {
        cPadDevice* pad = cAppMan::TheAppMan->Pads->GetPad(record->Index);
        unsigned int buttons = pad->Unknown10 & ~pad->Unknown0C;
        buttons &= ~PAD_LSHIFT;
        buttons &= ~PAD_RSHIFT;
        if (buttons) {
            if (record->Unknown34 == 12) {
                record->Unknown34 = 0;
            }
            record->Unknown04[record->Unknown34++] = buttons;
        }
        record->Unknown00 = 0;
        return;
    }
    if (record->Unknown34 == 12) {
        int found = 0;
        if (CheatMatchHelper(record->Unknown04, kUnlockAllCode)) {
            found = 1;
            debug_printf("Cheat:  Unlock everything\n");
            gCheatUnlockAll ^= 1;
        } else if (CheatMatchHelper(record->Unknown04, kMaxAttribCode)) {
            found = 1;
            debug_printf("Cheat:  Max attrib\n");
            gCheatMaxAttrib ^= 1;
        } else if (CheatMatchHelper(record->Unknown04, kMalloraCode)) {
            found = 1;
            debug_printf("Cheat:  Mallora\n");
            gCheatMallora ^= 1;
        } else {
            for (int i = 0; i < 1; i++) {
                if (CheatMatchHelper(record->Unknown04, kCharacterCodes[i])) {
                    debug_printf("Cheat:  character %d\n", i);
                    found = 1;
                    gGameData.toggleCharacterCheat(i);
                    break;
                }
            }
        }
        if (found) {
            cAppMan::TheAppMan->FE3D->Sound->playSound(3);
        }
    }
    record->Unknown34 = 0;
}
#endif

INCLUDE_ASM("fe/fe3dinput", func_0026D1C0__14tFE3DUnknown74i);
#ifdef SKIP_ASM
void tFE3DUnknown74::func_0026D1C0(int value)
{
    Unknown48 = value;
}
#endif

INCLUDE_ASM("fe/fe3dinput", func_0026D1C8__14tFE3DUnknown74);
#ifdef SKIP_ASM
void tFE3DUnknown74::func_0026D1C8()
{
    if (Unknown48) {
        cAppMan::TheAppMan->Pads->GetPad(Index)->setMotorsOn(1);
        cAppMan::TheAppMan->Pads->GetPad(Index)->setSmallMotor(1, Unknown4C);
    }
}
#endif

INCLUDE_ASM("fe/fe3dinput", _GLOBAL_$D$gKeyMessage);

INCLUDE_ASM("fe/fe3dinput", _GLOBAL_$I$gKeyMessage);

// The compiler writes the last three: func_00265BB8, the destructor and operator delete.
INCLUDE_ASM("fe/fe3dinput", func_0026D348__14tFE3DUnknown74);

INCLUDE_ASM("fe/fe3dinput", func_0026D358);

INCLUDE_ASM("fe/fe3dinput", func_0026D378);

// The unit's .data, at the end of the file (doc/data_sections.md).
#include "input/padcache.h" // again, for the build that leaves out the includes above
int kUnlockAllCode[12] = {
    PAD_X, PAD_TRIANGLE, PAD_DPAD_RIGHT,
    PAD_CIRCLE, PAD_SQUARE, PAD_DPAD_DOWN,
    PAD_TRIANGLE, PAD_SQUARE, PAD_DPAD_LEFT,
    PAD_CIRCLE, PAD_X, PAD_DPAD_UP,
};
int kMaxAttribCode[12] = {
    PAD_TRIANGLE, PAD_TRIANGLE, PAD_DPAD_RIGHT,
    PAD_TRIANGLE, PAD_TRIANGLE, PAD_DPAD_DOWN,
    PAD_X, PAD_X, PAD_DPAD_LEFT,
    PAD_X, PAD_X, PAD_DPAD_UP,
};
int kMalloraCode[12] = {
    PAD_X, PAD_X, PAD_DPAD_RIGHT,
    PAD_CIRCLE, PAD_CIRCLE, PAD_DPAD_DOWN,
    PAD_TRIANGLE, PAD_TRIANGLE, PAD_DPAD_LEFT,
    PAD_SQUARE, PAD_SQUARE, PAD_DPAD_UP,
};
int kCharacterCodes[1][12] = {
    {
        PAD_X, PAD_X, PAD_DPAD_RIGHT,
        PAD_X, PAD_X, PAD_DPAD_DOWN,
        PAD_X, PAD_X, PAD_DPAD_LEFT,
        PAD_X, PAD_X, PAD_DPAD_UP,
    },
};
