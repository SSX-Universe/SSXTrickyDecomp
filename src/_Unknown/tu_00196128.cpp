#include "common.h"
#ifdef SKIP_ASM
#include "fe/fe3dwidgets.h"
#include "realmem.h"
#include "_Unknown/tu_0019C910.h"
int func_002FD260(const char* text); // the length of a string
#endif

INCLUDE_ASM("_Unknown/tu_00196128", func_00196128__14cUnknown195FF0PCUs);
#ifdef SKIP_ASM
// 80.2%, see doc/problematic_functions.md
// Draws a one-byte string: widens it into a temporary copy first.
void cUnknown195FF0::func_00196128(const unsigned short* text)
{
    const char* string = reinterpret_cast<const char*>(text);
    int size = func_002FD260(string);
    if (size <= 0) {
        func_00196218(0);
        return;
    }
    unsigned short* copy = new ("temp", 0x10) unsigned short[size];
    func_0017CCB8(copy, string);
    func_00196088(copy);
    if (copy) {
        delete[] copy;
    }
}
#endif
