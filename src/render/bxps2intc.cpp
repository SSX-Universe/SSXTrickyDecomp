#include "common.h"
#include "eekernel.h"
#include "render/ps2intc.h"
#include "eeregs.h"
#ifdef SKIP_ASM
#include "eeasm.h"

// VIF1_STAT, read as a plain value, not as the volatile one of eeregs.h. The match needs it.
#define VIF1_STATUS (*reinterpret_cast<int*>(0x10003C00))

// One register of the save and the restore below, through $2.
#define SAVE_FPR(n, offset) "mfc1 $2, $f" #n "\nnop\nsd $2, " #offset "(%0)\n"
#define LOAD_FPR(n, offset) "ld $2, " #offset "(%0)\nmtc1 $2, $f" #n "\n"
#endif

INCLUDE_ASM("render/bxps2intc", addHandlers__8cPS2IntC);
#ifdef SKIP_ASM
// Installs the VIF1 interrupt handler.
void cPS2IntC::addHandlers()
{
    DisableIntc(INTC_VIF1);
    IntcHandlerId = AddIntcHandler(INTC_VIF1, vif1IntcHandler, 0);
    EnableIntc(INTC_VIF1);
}
#endif

INCLUDE_ASM("render/bxps2intc", removeHandlers__8cPS2IntC);
#ifdef SKIP_ASM
// Removes it.
void cPS2IntC::removeHandlers()
{
    DisableIntc(INTC_VIF1);
    RemoveIntcHandler(INTC_VIF1, IntcHandlerId);
}
#endif

INCLUDE_ASM("render/bxps2intc", init__8cPS2IntC);
#ifdef SKIP_ASM
void cPS2IntC::init()
{
    IntcHandlerId = -1;
    Unknown08 = -1;
    Unknown04 = -1;
    addHandlers();
    resetCounters();
}
#endif

INCLUDE_ASM("render/bxps2intc", purge__8cPS2IntC);
#ifdef SKIP_ASM
void cPS2IntC::purge()
{
    removeHandlers();
    Unknown04 = -1;
    IntcHandlerId = -1;
    Unknown08 = -1;
}
#endif

INCLUDE_ASM("render/bxps2intc", resetCounters__8cPS2IntC);
#ifdef SKIP_ASM
// Clears the counters.
void cPS2IntC::resetCounters()
{
    for (int i = 0; i < 3; i++) {
        Counters[i].NumInterrupts = 0;
        Counters[i].Unknown4 = 0;
    }
}
#endif

INCLUDE_ASM("render/bxps2intc", func_001C09C8__8cPS2IntC);
#ifdef SKIP_ASM
void cPS2IntC::func_001C09C8()
{
}
#endif

INCLUDE_ASM("render/bxps2intc", saveRegisters__FPUl);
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

INCLUDE_ASM("render/bxps2intc", restoreRegisters__FPCUl);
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

INCLUDE_ASM("render/bxps2intc", vif1IntcHandler__Fi);
#ifdef SKIP_ASM
// Restarts a stalled VIF1 and counts the interrupt.
int vif1IntcHandler(int cause)
{
    unsigned long fpRegisters[32];
    saveRegisters(fpRegisters);
    cPS2IntC* intc = &gPS2IntC;
    if (VIF1_STATUS & VIF1_STALLED) {
        *VIF1_FBRST = 8; // go on
    }
    intc->Counters[0].NumInterrupts++;
    restoreRegisters(fpRegisters);
    EE_SYNC();
    EE_EI();
    return 1;
}
#endif

cPS2IntC gPS2IntC;
