#include "common.h"
#include "fe/fe3dwidgets.h"
#include "realmem.h"
#include "ui/overlayman_callees.h"

int func_002FD260(const char* text); // strlen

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
