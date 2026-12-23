#include "common.h"
#ifdef SKIP_ASM
#include "input/input.h"
#endif

INCLUDE_ASM("_Unknown/tu_00179238", setDefaults__6cInputP10cPadDevice);
#ifdef SKIP_ASM
// Sets up the default controls on a pad.
void cInput::setDefaults(cPadDevice* pad)
{
    Pad = pad;
    pad->Unknown2C = 0;
    pad->Unknown0C |= pad->Unknown10;
    setButtons(0, 0xFFFFFFFF, 0);
    setButtons(1, 0xFFFFFFFF, 0);
    setButtons(2, 0xFFFFFFFF, 0);
    setButtons(3, 0xFFFFFFFF, 0);
    setButtons(4, 0xFFFFFFFF, 0);
    setButtons(5, 0xFFFFFFFF, 0);
    setButtons(6, 0xFFFFFFFF, 0);
    setButtons(7, 0xFFFFFFFF, 0);
    setButtons(8, 0xFFFFFFFF, 0);
    setButtons(9, 0xFFFFFFFF, 0);
    setButtons(10, 0xFFFFFFFF, 0);
    setButtons(11, 0xFFFFFFFF, 0);
    setButtons(12, 0xFFFFFFFF, 0);
    setButtons(13, 0xFFFFFFFF, 0);
    setButtons(14, 0xFFFFFFFF, 0);
    setButtons(15, 0xFFFFFFFF, 0);
    setButtons(16, 0xFFFFFFFF, 0);
    setButtons(17, 0xFFFFFFFF, 0);
    setButtons(18, 0xFFFFFFFF, 0);
    setButtons(19, 0xFFFFFFFF, 0);
    setButtons(20, 0xFFFFFFFF, 0);
    setButtons(21, 0xFFFFFFFF, 0);
    setButtons(22, 0xFFFFFFFF, 0);
    setButtons(23, 0xFFFFFFFF, 0);
    setButtons(24, 0xFFFFFFFF, 0);
    setButtons(25, 0xFFFFFFFF, 0);
    setButtons(27, 0x800, 0);
    setButtons(28, 0xFFFFFFFF, 0);
    setButtons(29, 0x40, 0);
    setButtons(30, 0x20, 0);
    setButtons(31, 0x800, 0);
    setButtons(32, 0x10, 0);
    setButtons(33, 0xFFFFFFFF, 0);
    setButtons(34, 0xFFFFFFFF, 0);
    setButtons(35, 0xFFFFFFFF, 0);
    setButtons(36, 0xFFFFFFFF, 0);
    setButtons(37, 0x100, 0);
    setButtons(38, 0xFFFFFFFF, 0);
    setButtons(39, 0xFFFFFFFF, 0);
    setButtons(40, 0x40, 0);
    setAxis(0, 0x20020, 1);
    setAxis(1, 0x10010, 0);
    setAxis(2, 0x1001, 1);
    setAxis(3, 0x8008, 1);
    setAxis(4, 0x1001, 0);
    setAxis(5, 0x40, 0);
    setAxis(6, 0x200, 0);
    setAxis(7, 0, 0);
    setAxis(8, 0, 0);
    setAxis(9, 0, 0);
    setAxis(10, 0x1001, 0);
    setAxis(11, 0x8008, 0);
    setAxis(12, 0, 0);
    setAxis(13, 0x1001, 1);
    setAxis(14, 0x8008, 1);
    setAxis(15, 0x8008, 0);
}
#endif

INCLUDE_ASM("_Unknown/tu_00179238", isExact__6cInputi);
#ifdef SKIP_ASM
bool cInput::isExact(int index)
{
    return checkExact(index);
}
#endif

INCLUDE_ASM("_Unknown/tu_00179238", isAny__6cInputi);
#ifdef SKIP_ASM
int cInput::isAny(int index)
{
    return checkAny(index);
}
#endif

INCLUDE_ASM("_Unknown/tu_00179238", isExactPressed__6cInputi);
#ifdef SKIP_ASM
bool cInput::isExactPressed(int index)
{
    return checkExactPressed(index);
}
#endif

INCLUDE_ASM("_Unknown/tu_00179238", isAnyPressed__6cInputi);
#ifdef SKIP_ASM
int cInput::isAnyPressed(int index)
{
    return checkAnyPressed(index);
}
#endif

INCLUDE_ASM("_Unknown/tu_00179238", getAxis__6cInputi);
#ifdef SKIP_ASM
float cInput::getAxis(int index)
{
    return readAxis(index);
}
#endif

INCLUDE_ASM("_Unknown/tu_00179238", setButtons__6cInputiUii);
#ifdef SKIP_ASM
void cInput::setButtons(int index, unsigned int value, int others)
{
    Values[index] = value;
    Masks[index] = others | value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00179238", setAxis__6cInputiii);
#ifdef SKIP_ASM
void cInput::setAxis(int index, int flags, int inverted)
{
    Axes[index].Inverted = inverted;
    Axes[index].Flags = flags;
}
#endif

INCLUDE_ASM("_Unknown/tu_00179238", func_00179850__6cInputii);
#ifdef SKIP_ASM
void cInput::func_00179850(int index, int value)
{
    Unknown1CC[index] = value;
}
#endif
