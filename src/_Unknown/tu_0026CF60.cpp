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
#include "_Unknown/tu_0026D1C0.h"
#include "input/padcache.h"
#include "main/gamedata.h"
#include "render/bxps2tex.h"
// These two add part of the static initialiser retail has.
#include "ui/overlaydefaults.h"
#include "ui/overlaycolours.h"

extern int D_003352B0;
extern int D_00347E60[12];
extern int D_00347E90[12];
extern int D_00347EC0[12];
extern int D_00347EF0[1][12]; // one code for each character that has one

// The one cFE3DWidget::sendInput sends keys through.
tFE3DUnknown74 D_00347E10(0);
#endif

INCLUDE_ASM("_Unknown/tu_0026CF60", readPad__FP14tFE3DUnknown74);
#ifdef SKIP_ASM
// Reads a pad for the front end, and collects the cheat codes typed with two buttons held.
// Descriptive name: Reads the key that is pressed on the pad, if it is connected.
void readPad(tFE3DUnknown74* record)
{
    if (isPadConnected(record) == 0) {
        return;
    }
    record->Unknown00 = cAppMan::TheAppMan->Pads->GetPad(record->Index)->Unknown2C;
    if (record->Unknown00) {
        record->func_0026D1C8();
    }
    if (record->Unknown38 == 0) {
        return;
    }
    if ((cAppMan::TheAppMan->Pads->GetPad(record->Index)->Unknown10 & 0x600) == 0x600) {
        cPadDevice* pad = cAppMan::TheAppMan->Pads->GetPad(record->Index);
        unsigned int buttons = pad->Unknown10 & ~pad->Unknown0C;
        buttons &= ~0x200;
        buttons &= ~0x400;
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
        if (CheatMatchHelper(record->Unknown04, D_00347E60)) {
            found = 1;
            debug_printf("Cheat:  Unlock everything\n");
            D_003352A0 ^= 1;
        } else if (CheatMatchHelper(record->Unknown04, D_00347E90)) {
            found = 1;
            debug_printf("Cheat:  Max attrib\n");
            D_003352AC ^= 1;
        } else if (CheatMatchHelper(record->Unknown04, D_00347EC0)) {
            found = 1;
            debug_printf("Cheat:  Mallora\n");
            D_003352B0 ^= 1;
        } else {
            for (int i = 0; i < 1; i++) {
                if (CheatMatchHelper(record->Unknown04, D_00347EF0[i])) {
                    debug_printf("Cheat:  character %d\n", i);
                    found = 1;
                    D_0032B390.func_0016A998(i);
                    break;
                }
            }
        }
        if (found) {
            cAppMan::TheAppMan->Unknown734->UnknownA4->func_00271478(3);
        }
    }
    record->Unknown34 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026CF60", func_0026D1C0__14tFE3DUnknown74i);
#ifdef SKIP_ASM
void tFE3DUnknown74::func_0026D1C0(int value)
{
    Unknown48 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026CF60", func_0026D1C8__14tFE3DUnknown74);
#ifdef SKIP_ASM
void tFE3DUnknown74::func_0026D1C8()
{
    if (Unknown48) {
        cAppMan::TheAppMan->Pads->GetPad(Index)->setMotorsOn(1);
        cAppMan::TheAppMan->Pads->GetPad(Index)->setSmallMotor(1, Unknown4C);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0026CF60", _GLOBAL_$D$D_00347E10);

INCLUDE_ASM("_Unknown/tu_0026CF60", _GLOBAL_$I$D_00347E10);

INCLUDE_ASM("_Unknown/tu_0026CF60", func_0026D348__14tFE3DUnknown74);
#ifdef SKIP_ASM
// Retail's copy of the inline func_00265BB8. The compiler writes one too; this stays until the file's start is proved
// (_Unknown/tu_0026CDC8 may belong to it), because only then the copy counts (tools/inline_copies.py).
void tFE3DUnknown74::func_0026D348()
{
    Unknown44 = -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026CF60", func_0026D358);

INCLUDE_ASM("_Unknown/tu_0026CF60", func_0026D378);

// The unit's .data, at the end of the file (doc/data_sections.md).
int D_00347E60[12] = { 2048, 32, 4, 64, 16, 2, 32, 16, 8, 64, 2048, 1 };
int D_00347E90[12] = { 32, 32, 4, 32, 32, 2, 2048, 2048, 8, 2048, 2048, 1 };
int D_00347EC0[12] = { 2048, 2048, 4, 64, 64, 2, 32, 32, 8, 16, 16, 1 };
int D_00347EF0[1][12] = { { 2048, 2048, 4, 2048, 2048, 2, 2048, 2048, 8, 2048, 2048, 1 } };
