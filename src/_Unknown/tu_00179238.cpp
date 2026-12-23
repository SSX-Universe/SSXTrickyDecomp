#include "common.h"
#ifdef SKIP_ASM
#include "input/input.h"
#endif

INCLUDE_ASM("_Unknown/tu_00179238", func_00179238__6cInputP10cPadDevice);
#ifdef SKIP_ASM
// Sets up the default controls on a pad.
void cInput::func_00179238(cPadDevice* pad)
{
    Pad = pad;
    pad->Unknown2C = 0;
    pad->Unknown0C |= pad->Unknown10;
    func_00179818(0, 0xFFFFFFFF, 0);
    func_00179818(1, 0xFFFFFFFF, 0);
    func_00179818(2, 0xFFFFFFFF, 0);
    func_00179818(3, 0xFFFFFFFF, 0);
    func_00179818(4, 0xFFFFFFFF, 0);
    func_00179818(5, 0xFFFFFFFF, 0);
    func_00179818(6, 0xFFFFFFFF, 0);
    func_00179818(7, 0xFFFFFFFF, 0);
    func_00179818(8, 0xFFFFFFFF, 0);
    func_00179818(9, 0xFFFFFFFF, 0);
    func_00179818(10, 0xFFFFFFFF, 0);
    func_00179818(11, 0xFFFFFFFF, 0);
    func_00179818(12, 0xFFFFFFFF, 0);
    func_00179818(13, 0xFFFFFFFF, 0);
    func_00179818(14, 0xFFFFFFFF, 0);
    func_00179818(15, 0xFFFFFFFF, 0);
    func_00179818(16, 0xFFFFFFFF, 0);
    func_00179818(17, 0xFFFFFFFF, 0);
    func_00179818(18, 0xFFFFFFFF, 0);
    func_00179818(19, 0xFFFFFFFF, 0);
    func_00179818(20, 0xFFFFFFFF, 0);
    func_00179818(21, 0xFFFFFFFF, 0);
    func_00179818(22, 0xFFFFFFFF, 0);
    func_00179818(23, 0xFFFFFFFF, 0);
    func_00179818(24, 0xFFFFFFFF, 0);
    func_00179818(25, 0xFFFFFFFF, 0);
    func_00179818(27, 0x800, 0);
    func_00179818(28, 0xFFFFFFFF, 0);
    func_00179818(29, 0x40, 0);
    func_00179818(30, 0x20, 0);
    func_00179818(31, 0x800, 0);
    func_00179818(32, 0x10, 0);
    func_00179818(33, 0xFFFFFFFF, 0);
    func_00179818(34, 0xFFFFFFFF, 0);
    func_00179818(35, 0xFFFFFFFF, 0);
    func_00179818(36, 0xFFFFFFFF, 0);
    func_00179818(37, 0x100, 0);
    func_00179818(38, 0xFFFFFFFF, 0);
    func_00179818(39, 0xFFFFFFFF, 0);
    func_00179818(40, 0x40, 0);
    func_00179838(0, 0x20020, 1);
    func_00179838(1, 0x10010, 0);
    func_00179838(2, 0x1001, 1);
    func_00179838(3, 0x8008, 1);
    func_00179838(4, 0x1001, 0);
    func_00179838(5, 0x40, 0);
    func_00179838(6, 0x200, 0);
    func_00179838(7, 0, 0);
    func_00179838(8, 0, 0);
    func_00179838(9, 0, 0);
    func_00179838(10, 0x1001, 0);
    func_00179838(11, 0x8008, 0);
    func_00179838(12, 0, 0);
    func_00179838(13, 0x1001, 1);
    func_00179838(14, 0x8008, 1);
    func_00179838(15, 0x8008, 0);
}
#endif

INCLUDE_ASM("_Unknown/tu_00179238", func_00179758__6cInputi);
#ifdef SKIP_ASM
bool cInput::func_00179758(int index)
{
    return func_00179860(index);
}
#endif

INCLUDE_ASM("_Unknown/tu_00179238", func_00179780__6cInputi);
#ifdef SKIP_ASM
int cInput::func_00179780(int index)
{
    return func_00179890(index);
}
#endif

INCLUDE_ASM("_Unknown/tu_00179238", func_001797A8__6cInputi);
#ifdef SKIP_ASM
bool cInput::func_001797A8(int index)
{
    return func_001798C8(index);
}
#endif

INCLUDE_ASM("_Unknown/tu_00179238", func_001797D0__6cInputi);
#ifdef SKIP_ASM
int cInput::func_001797D0(int index)
{
    return func_00179900(index);
}
#endif

INCLUDE_ASM("_Unknown/tu_00179238", func_001797F8__6cInputi);
#ifdef SKIP_ASM
float cInput::func_001797F8(int index)
{
    return func_00179940(index);
}
#endif

INCLUDE_ASM("_Unknown/tu_00179238", func_00179818__6cInputiUii);
#ifdef SKIP_ASM
void cInput::func_00179818(int index, unsigned int value, int others)
{
    Values[index] = value;
    Masks[index] = others | value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00179238", func_00179838__6cInputiii);
#ifdef SKIP_ASM
void cInput::func_00179838(int index, int flags, int inverted)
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
