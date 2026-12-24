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
cFE3DInput gKeyMessage(0);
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
    return *key == KEY_ENTER;
}
#endif

INCLUDE_ASM("fe/fe3dinput", isEscapeKey__FPCi);
#ifdef SKIP_ASM
int isEscapeKey(const int* key)
{
    return *key == KEY_ESCAPE;
}
#endif

INCLUDE_ASM("fe/fe3dinput", isSelectKey__FPC10cFE3DInput);
#ifdef SKIP_ASM
int isSelectKey(const cFE3DInput* record)
{
    return record->Key == 'd' || record->Key == KEY_ENTER;
}
#endif

INCLUDE_ASM("fe/fe3dinput", isBackKey__FPC10cFE3DInput);
#ifdef SKIP_ASM
int isBackKey(const cFE3DInput* record)
{
    return record->Key == 'b' || record->Key == KEY_ESCAPE;
}
#endif

INCLUDE_ASM("fe/fe3dinput", isSquareKey__FPC10cFE3DInput);
#ifdef SKIP_ASM
int isSquareKey(const cFE3DInput* record)
{
    return record->Key == 'a';
}
#endif

INCLUDE_ASM("fe/fe3dinput", isCircleKey__FPCi);
#ifdef SKIP_ASM
int isCircleKey(const int* key)
{
    return *key == 'c';
}
#endif

INCLUDE_ASM("fe/fe3dinput", isUpKey__FPCi);
#ifdef SKIP_ASM
int isUpKey(const int* key)
{
    return *key == KEY_UP;
}
#endif

INCLUDE_ASM("fe/fe3dinput", isDownKey__FPCi);
#ifdef SKIP_ASM
int isDownKey(const int* key)
{
    return *key == KEY_DOWN;
}
#endif

INCLUDE_ASM("fe/fe3dinput", isLeftKey__FPCi);
#ifdef SKIP_ASM
int isLeftKey(const int* key)
{
    return *key == KEY_LEFT;
}
#endif

INCLUDE_ASM("fe/fe3dinput", isRightKey__FPCi);
#ifdef SKIP_ASM
int isRightKey(const int* key)
{
    return *key == KEY_RIGHT;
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

INCLUDE_ASM("fe/fe3dinput", isPadConnected__FP10cFE3DInput);
#ifdef SKIP_ASM
int isPadConnected(cFE3DInput* record)
{
    return cAppMan::TheAppMan->Pads->GetPad(record->Index)->Connected;
}
#endif

INCLUDE_ASM("fe/fe3dinput", setKeyRepeat__FP10cFE3DInputi);
#ifdef SKIP_ASM
void setKeyRepeat(cFE3DInput* record, int on)
{
    cAppMan::TheAppMan->Pads->GetPad(record->Index)->KeyRepeats = on;
}
#endif

INCLUDE_ASM("fe/fe3dinput", readPad__FP10cFE3DInput);
#ifdef SKIP_ASM
// Descriptive name: Reads the key that is pressed on a pad. While L1 and R1 are held the buttons are collected instead, and
// tried as a cheat once twelve have been pressed and L1 and R1 are let go.
void readPad(cFE3DInput* record)
{
    if (!isPadConnected(record)) {
        return;
    }
    record->Key = cAppMan::TheAppMan->Pads->GetPad(record->Index)->Key;
    if (record->Key) {
        record->vibrate();
    }
    if (!record->CheatsAllowed) {
        return;
    }
    if ((cAppMan::TheAppMan->Pads->GetPad(record->Index)->Buttons & (PAD_LSHIFT | PAD_RSHIFT))
        == (PAD_LSHIFT | PAD_RSHIFT)) {
        cPadDevice* pad = cAppMan::TheAppMan->Pads->GetPad(record->Index);
        unsigned int buttons = pad->Buttons & ~pad->LastButtons;
        buttons &= ~PAD_LSHIFT;
        buttons &= ~PAD_RSHIFT;
        if (buttons) {
            if (record->NumCheatButtons == 12) {
                record->NumCheatButtons = 0;
            }
            record->CheatButtons[record->NumCheatButtons++] = buttons;
        }
        record->Key = 0;
        return;
    }
    if (record->NumCheatButtons == 12) {
        int found = 0;
        if (CheatMatchHelper(record->CheatButtons, kUnlockAllCode)) {
            found = 1;
            debug_printf("Cheat:  Unlock everything\n");
            gCheatUnlockAll ^= 1;
        } else if (CheatMatchHelper(record->CheatButtons, kMaxAttribCode)) {
            found = 1;
            debug_printf("Cheat:  Max attrib\n");
            gCheatMaxAttrib ^= 1;
        } else if (CheatMatchHelper(record->CheatButtons, kMalloraCode)) {
            found = 1;
            debug_printf("Cheat:  Mallora\n");
            gCheatMallora ^= 1;
        } else {
            for (int i = 0; i < 1; i++) {
                if (CheatMatchHelper(record->CheatButtons, kCharacterCodes[i])) {
                    debug_printf("Cheat:  character %d\n", i);
                    found = 1;
                    gGameData.toggleCharacterCheat(i);
                    break;
                }
            }
        }
        if (found) {
            cAppMan::TheAppMan->FE3D->Sound->playSound(kFESound_StageRefused);
        }
    }
    record->NumCheatButtons = 0;
}
#endif

INCLUDE_ASM("fe/fe3dinput", setVibration__10cFE3DInputi);
#ifdef SKIP_ASM
void cFE3DInput::setVibration(int on)
{
    VibrationOn = on;
}
#endif

INCLUDE_ASM("fe/fe3dinput", vibrate__10cFE3DInput);
#ifdef SKIP_ASM
void cFE3DInput::vibrate()
{
    if (VibrationOn) {
        cAppMan::TheAppMan->Pads->GetPad(Index)->setMotorsOn(1);
        cAppMan::TheAppMan->Pads->GetPad(Index)->setSmallMotor(1, VibrationFrames);
    }
}
#endif

INCLUDE_ASM("fe/fe3dinput", _GLOBAL_$D$gKeyMessage);

INCLUDE_ASM("fe/fe3dinput", _GLOBAL_$I$gKeyMessage);

// The compiler writes the last three: clearPlayer, the destructor and operator delete.
INCLUDE_ASM("fe/fe3dinput", func_0026D348__10cFE3DInput);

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
