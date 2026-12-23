#include "common.h"
#include "ai/ai.h"

INCLUDE_RODATA("_Unknown/tu_00102800", D_0035F700);

INCLUDE_ASM("_Unknown/tu_00102800", func_00102800__12cSpinControl);
#ifdef SKIP_ASM
void cSpinControl::func_00102800()
{
    cAIUnknown46C0* animation = &Unknown46C0;
    animation->Unknown018 = Unknown464->Unknown0E[12] * 0.6741781f * (1.0f / 255.0f) + 0.5449139f;
    switch (animation->func_0015FDD0(0)) {
    case 0x227:
        Unknown46C0.func_0015FCF8(0x237, 0, 5);
        break;
    case 0x226:
        Unknown46C0.func_0015FCF8(0x236, 0, 5);
        break;
    case 0x228:
        Unknown46C0.func_0015FCF8(0x238, 0, 5);
        break;
    case 0x229:
        Unknown46C0.func_0015FCF8(0x239, 0, 5);
        break;
    case 0x22A:
        Unknown46C0.func_0015FCF8(0x23A, 0, 5);
        break;
    case 0x22B:
        Unknown46C0.func_0015FCF8(0x23B, 0, 5);
        break;
    case 0x22D:
        Unknown46C0.func_0015FCF8(0x23D, 0, 5);
        break;
    case 0x270:
        Unknown46C0.func_0015FCF8(0x23D, 0, 5);
        break;
    case 0x272:
        Unknown46C0.func_0015FCF8(0x237, 0, 5);
        break;
    case 0x273:
        Unknown46C0.func_0015FCF8(0x236, 0, 5);
        break;
    case 0x274:
        Unknown46C0.func_0015FCF8(0x23D, 0, 5);
        break;
    case 0x276:
        Unknown46C0.func_0015FCF8(0x237, 0, 5);
        break;
    case 0x277:
        Unknown46C0.func_0015FCF8(0x236, 0, 5);
        break;
    case 0x22F:
        Unknown46C0.func_0015FCF8(0x237, 0, 5);
        break;
    case 0x22E:
        Unknown46C0.func_0015FCF8(0x236, 0, 5);
        break;
    case 0x230:
        Unknown46C0.func_0015FCF8(0x238, 0, 5);
        break;
    case 0x231:
        Unknown46C0.func_0015FCF8(0x239, 0, 5);
        break;
    case 0x232:
        Unknown46C0.func_0015FCF8(0x23A, 0, 5);
        break;
    case 0x233:
        Unknown46C0.func_0015FCF8(0x23B, 0, 5);
        break;
    case 0x22C:
    case 0x234:
    case 0x271:
    case 0x275:
        Unknown46C0.func_0015FCF8(0x23C, 0, 5);
        break;
    case 0x235:
        Unknown46C0.func_0015FCF8(0x23D, 0, 5);
        break;
    }
    Unknown46C0.Unknown018 = 1.0f;
}
#endif

INCLUDE_RODATA("_Unknown/tu_00102800", D_0035F858);

