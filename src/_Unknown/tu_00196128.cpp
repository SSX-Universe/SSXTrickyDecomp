#include "common.h"
#include "fe/fe3dwidgets.h"
#include "realmem.h"
#include "ui/overlayman_callees.h"

int func_002FD260(const char* text); // strlen

INCLUDE_ASM("_Unknown/tu_00196128", __14cUnknown195FF0);

INCLUDE_ASM("_Unknown/tu_00196128", func_001957D8__14cUnknown195FF0ii);

INCLUDE_ASM("_Unknown/tu_00196128", func_00195A48);

INCLUDE_ASM("_Unknown/tu_00196128", func_00195C88);

INCLUDE_ASM("_Unknown/tu_00196128", func_00195DE0);

INCLUDE_ASM("_Unknown/tu_00196128", func_00195EE8__14cUnknown195FF0);

INCLUDE_ASM("_Unknown/tu_00196128", func_00195FF0__14cUnknown195FF0);

INCLUDE_ASM("_Unknown/tu_00196128", func_00196028__14cUnknown195FF0P5cFont);

INCLUDE_ASM("_Unknown/tu_00196128", func_00196070__14cUnknown195FF0ffff);

INCLUDE_ASM("_Unknown/tu_00196128", func_00196088__14cUnknown195FF0PCUs);

INCLUDE_ASM("_Unknown/tu_00196128", func_00196128__14cUnknown195FF0PCc);
#ifdef SKIP_ASM
// Sets the text from a string of bytes; the copy has no room for the terminator.
int cUnknown195FF0::func_00196128(const char* text)
{
    int length = func_002FD260(text);
    if (length <= 0) {
        return func_00196218(0);
    }
    unsigned short* wide = new ("temp", 0x10) unsigned short[length];
    func_0017CCB8(wide, text);
    int result = func_00196088(wide);
    delete[] wide;
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_00196128", func_001961E8__14cUnknown195FF0f);

INCLUDE_ASM("_Unknown/tu_00196128", func_001961F0__14cUnknown195FF0ff);

INCLUDE_ASM("_Unknown/tu_00196128", func_00196218__14cUnknown195FF0i);

INCLUDE_ASM("_Unknown/tu_00196128", func_001964A0__14cUnknown195FF0);

INCLUDE_ASM("_Unknown/tu_00196128", func_001964D8__14cUnknown195FF0);

INCLUDE_ASM("_Unknown/tu_00196128", func_00196530__14cUnknown195FF0);

INCLUDE_ASM("_Unknown/tu_00196128", func_001965B8);

INCLUDE_ASM("_Unknown/tu_00196128", func_001965E8);

INCLUDE_ASM("_Unknown/tu_00196128", func_00196690);

INCLUDE_ASM("_Unknown/tu_00196128", func_001966A8);

INCLUDE_ASM("_Unknown/tu_00196128", func_001966E8);
