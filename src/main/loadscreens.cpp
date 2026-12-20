#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "loadscreens.h"
#include "main/loadscreens.h"
#include "ui/overlayrecord.h"

extern tOverlayRecord D_003CDD28;
#endif

INCLUDE_ASM("main/loadscreens", unknownSlot1__12cStartScreen);

INCLUDE_ASM("main/loadscreens", func_00182068__12cStartScreen);

INCLUDE_ASM("main/loadscreens", unknownSlot2__12cStartScreen);

INCLUDE_ASM("main/loadscreens", unknownSlot6__12cStartScreen);

INCLUDE_ASM("main/loadscreens", func_001834A8);

INCLUDE_ASM("main/loadscreens", func_00183538);

INCLUDE_ASM("main/loadscreens", func_00183660);

INCLUDE_ASM("main/loadscreens", func_00183788);

INCLUDE_ASM("main/loadscreens", func_00183AE8);

INCLUDE_ASM("main/loadscreens", func_00183C20);

INCLUDE_ASM("main/loadscreens", func_001842A8);

INCLUDE_ASM("main/loadscreens", func_00184318);

void func_001843A0()
{
}

INCLUDE_ASM("main/loadscreens", func_001843A8__Fv);
#ifdef SKIP_ASM
void func_001843A8()
{
    D_003CDD28.Unknown00 = -1;
    D_003CDD28.ScaleX = 1.0f;
    D_003CDD28.ScaleY = 1.0f;
    D_003CDD28.Unknown0C = 0.0f;
    D_003CDD28.Unknown10 = 0.0f;
    D_003CDD28.Unknown14 = 1.0f;
    D_003CDD28.Unknown18 = 1.0f;
}
#endif

INCLUDE_ASM("main/loadscreens", func_001843E0__FPvffiff);
#ifdef SKIP_ASM
void func_001843E0(void* record, float a, float b, int arg, float c, float d)
{
    tOverlayRecord* entry = static_cast<tOverlayRecord*>(record);
    func_001FC178(record, a, b, arg, entry->ScaleX * c, entry->ScaleY * d);
}
#endif

INCLUDE_ASM("main/loadscreens", unknownSlot3__12cStartScreen);
#ifdef SKIP_ASM
int cStartScreen::unknownSlot3()
{
    return Unknown3CA4;
}
#endif

INCLUDE_ASM("main/loadscreens", __tf12cStartScreen);

INCLUDE_ASM("main/loadscreens", _$_12cStartScreen);

INCLUDE_ASM("main/loadscreens", func_001844A0);

INCLUDE_ASM("main/loadscreens", func_001844C8);
