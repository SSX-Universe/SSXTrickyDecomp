#include "common.h"
#include "ai/ai.h"

INCLUDE_ASM("_Unknown/tu_00127298", func_00127298__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_00127298()
{
    switch (Unknown1DC) {
    case 4:
        Unknown46C0.func_0015FCF8(0x26F, 0, 5);
        break;
    case 3:
        Unknown46C0.func_0015FCF8(0x26E, 0, 5);
        break;
    default:
        Unknown46C0.func_0015FCF8(0x223, 0, 5);
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00127298", func_001272E8);

INCLUDE_ASM("_Unknown/tu_00127298", func_00127918);

INCLUDE_ASM("_Unknown/tu_00127298", func_00127D08__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_00127D08()
{
    int index = Unknown79C.Unknown3D3C;
    cAIUnknown79C& skeletons = Unknown79C;
    int first = skeletons.getMask(index, 10);
    int second = skeletons.getMask(index, 8);
    int third = skeletons.getMask(index, 6);
    int fourth = skeletons.getMask(index, 12);
    int fifth = skeletons.getMask(index, 11);
    int sixth = skeletons.getMask(index, 7);
    int mask = (first | third) | ((second | fourth) | (sixth | fifth));
    if (Unknown46C0.func_0015EEC0(1) == 8) {
        Unknown46C0.setGraftingMask(mask);
        Unknown46C0.func_0015FCF8(0x216, 0, 5);
        Unknown46C0.clearGraftingMask();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00127298", func_00127E80);

INCLUDE_ASM("_Unknown/tu_00127298", func_00128150);

INCLUDE_ASM("_Unknown/tu_00127298", func_001283F0);
