#include "common.h"
#include "eekernel.h"
#include "render/ps2intc.h"

INCLUDE_ASM("_Unknown/tu_001C08A8", func_001C08A8__8cPS2IntC);
#ifdef SKIP_ASM
// Installs the VIF1 interrupt handler.
void cPS2IntC::func_001C08A8()
{
    DisableIntc(5);
    IntcHandlerId = AddIntcHandler(5, func_001C0C70, 0);
    EnableIntc(5);
}
#endif

INCLUDE_ASM("_Unknown/tu_001C08A8", func_001C08F0__8cPS2IntC);
#ifdef SKIP_ASM
// Removes it.
void cPS2IntC::func_001C08F0()
{
    DisableIntc(5);
    RemoveIntcHandler(5, IntcHandlerId);
}
#endif

INCLUDE_ASM("_Unknown/tu_001C08A8", func_001C0920__8cPS2IntC);
#ifdef SKIP_ASM
void cPS2IntC::func_001C0920()
{
    IntcHandlerId = -1;
    Unknown08 = -1;
    Unknown04 = -1;
    func_001C08A8();
    func_001C0990();
}
#endif

INCLUDE_ASM("_Unknown/tu_001C08A8", func_001C0958__8cPS2IntC);
#ifdef SKIP_ASM
void cPS2IntC::func_001C0958()
{
    func_001C08F0();
    Unknown04 = -1;
    IntcHandlerId = -1;
    Unknown08 = -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001C08A8", func_001C0990__8cPS2IntC);
#ifdef SKIP_ASM
// Clears the counters.
void cPS2IntC::func_001C0990()
{
    for (int i = 0; i < 3; i++) {
        Unknown0C[i].Unknown0 = 0;
        Unknown0C[i].Unknown4 = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001C08A8", func_001C09C8__8cPS2IntC);
#ifdef SKIP_ASM
void cPS2IntC::func_001C09C8()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_001C08A8", func_001C09D0);

INCLUDE_ASM("_Unknown/tu_001C08A8", func_001C0B60);

INCLUDE_ASM("_Unknown/tu_001C08A8", func_001C0C70__Fi);
