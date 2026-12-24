#include "common.h"
#include "eekernel.h"
#include "render/ps2intc.h"
#ifdef SKIP_ASM
#include "eeasm.h"

#define VIF1_STAT (*reinterpret_cast<int*>(0x10003C00))
#define VIF1_FBRST (*reinterpret_cast<volatile int*>(0x10003C10))

// One register of the save and the restore below, through $2.
#define SAVE_FPR(n, offset) "mfc1 $2, $f" #n "\nnop\nsd $2, " #offset "(%0)\n"
#define LOAD_FPR(n, offset) "ld $2, " #offset "(%0)\nmtc1 $2, $f" #n "\n"
#endif

INCLUDE_ASM("_Unknown/tu_001C08A8", func_001C08A8__8cPS2IntC);
#ifdef SKIP_ASM
// Installs the VIF1 interrupt handler.
void cPS2IntC::func_001C08A8()
{
    DisableIntc(5);
    IntcHandlerId = AddIntcHandler(5, vif1IntcHandler, 0);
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

INCLUDE_ASM("_Unknown/tu_001C08A8", saveRegisters__FPUl);
#ifdef SKIP_ASM
// Hand-written in retail, see doc/evidence/handwritten_asm.tsv.
void saveRegisters(unsigned long* registers)
{
    asm volatile(
        ".set push\n"
        ".set noreorder\n"
        "daddu $2, $0, $0\n"
        SAVE_FPR(0, 0x0)
        SAVE_FPR(1, 0x8)
        SAVE_FPR(2, 0x10)
        SAVE_FPR(3, 0x18)
        SAVE_FPR(4, 0x20)
        SAVE_FPR(5, 0x28)
        SAVE_FPR(6, 0x30)
        SAVE_FPR(7, 0x38)
        SAVE_FPR(8, 0x40)
        SAVE_FPR(9, 0x48)
        SAVE_FPR(10, 0x50)
        SAVE_FPR(11, 0x58)
        SAVE_FPR(12, 0x60)
        SAVE_FPR(13, 0x68)
        SAVE_FPR(14, 0x70)
        SAVE_FPR(15, 0x78)
        SAVE_FPR(16, 0x80)
        SAVE_FPR(17, 0x88)
        SAVE_FPR(18, 0x90)
        SAVE_FPR(19, 0x98)
        SAVE_FPR(20, 0xA0)
        SAVE_FPR(21, 0xA8)
        SAVE_FPR(22, 0xB0)
        SAVE_FPR(23, 0xB8)
        SAVE_FPR(24, 0xC0)
        SAVE_FPR(25, 0xC8)
        SAVE_FPR(26, 0xD0)
        SAVE_FPR(27, 0xD8)
        SAVE_FPR(28, 0xE0)
        SAVE_FPR(29, 0xE8)
        SAVE_FPR(30, 0xF0)
        SAVE_FPR(31, 0xF8)
        ".set pop"
        :
        : "r"(registers)
        : "$2", "memory");
}
#endif

INCLUDE_ASM("_Unknown/tu_001C08A8", restoreRegisters__FPCUl);
#ifdef SKIP_ASM
// Hand-written in retail, see doc/evidence/handwritten_asm.tsv.
void restoreRegisters(const unsigned long* registers)
{
    asm volatile(
        ".set push\n"
        ".set noreorder\n"
        "daddu $2, $0, $0\n"
        LOAD_FPR(0, 0x0)
        LOAD_FPR(1, 0x8)
        LOAD_FPR(2, 0x10)
        LOAD_FPR(3, 0x18)
        LOAD_FPR(4, 0x20)
        LOAD_FPR(5, 0x28)
        LOAD_FPR(6, 0x30)
        LOAD_FPR(7, 0x38)
        LOAD_FPR(8, 0x40)
        LOAD_FPR(9, 0x48)
        LOAD_FPR(10, 0x50)
        LOAD_FPR(11, 0x58)
        LOAD_FPR(12, 0x60)
        LOAD_FPR(13, 0x68)
        LOAD_FPR(14, 0x70)
        LOAD_FPR(15, 0x78)
        LOAD_FPR(16, 0x80)
        LOAD_FPR(17, 0x88)
        LOAD_FPR(18, 0x90)
        LOAD_FPR(19, 0x98)
        LOAD_FPR(20, 0xA0)
        LOAD_FPR(21, 0xA8)
        LOAD_FPR(22, 0xB0)
        LOAD_FPR(23, 0xB8)
        LOAD_FPR(24, 0xC0)
        LOAD_FPR(25, 0xC8)
        LOAD_FPR(26, 0xD0)
        LOAD_FPR(27, 0xD8)
        LOAD_FPR(28, 0xE0)
        LOAD_FPR(29, 0xE8)
        LOAD_FPR(30, 0xF0)
        LOAD_FPR(31, 0xF8)
        ".set pop"
        :
        : "r"(registers)
        : "$2", "memory");
}
#endif

INCLUDE_ASM("_Unknown/tu_001C08A8", vif1IntcHandler__Fi);
#ifdef SKIP_ASM
// Restarts a stalled VIF1 and counts the interrupt.
int vif1IntcHandler(int cause)
{
    unsigned long fpRegisters[32];
    saveRegisters(fpRegisters);
    cPS2IntC* intc = &gPS2IntC;
    if (VIF1_STAT & 0x400) {
        VIF1_FBRST = 8;
    }
    intc->Unknown0C[0].Unknown0++;
    restoreRegisters(fpRegisters);
    EE_SYNC();
    EE_EI();
    return 1;
}
#endif

cPS2IntC gPS2IntC;
