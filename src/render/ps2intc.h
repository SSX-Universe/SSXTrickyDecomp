#ifndef RENDER_PS2INTC_H
#define RENDER_PS2INTC_H

// The EE interrupt and DMA handler table (SSX 3's cPS2IntC; the instance there is gPS2IntC, here the retail
// symbol gPS2IntC). Only what decompiled code uses is declared.
class cPS2IntC {
public:
    void func_001C08A8(); // SSX 3's addHandlers
    void func_001C08F0(); // SSX 3's removeHandlers
    void func_001C0920(); // SSX 3's init (cPS2GraphicsMan::Init calls it)
    void func_001C0958(); // SSX 3's purge (cPS2GraphicsMan::Purge calls it)
    void func_001C09C8(); // empty on the PS2 (SSX 3's func_00361F90; cPS2GraphicsMan's frame hand-over calls it)
    void func_001C0990(); // SSX 3's resetCounters

    /* 0x00 */ int IntcHandlerId; // descriptive name: the VIF1 handler's, -1 when there is none
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int Unknown08;
    // Three pairs of counters; the VIF1 handler counts in the first (SSX 3's comment).
    /* 0x0C */ struct {
        int Unknown0;
        int Unknown4;
    } Unknown0C[3];
};

// Descriptive name: Handles the VIF1 interrupt: clears a stall and counts the interrupt.
int vif1IntcHandler(int cause); // the VIF1 interrupt handler (SSX 3's vif1IntcHandler)
// Save and restore the 32 FPU registers around it (SSX 3's saveRegisters and restoreRegisters).
// Descriptive name: Saves the floating-point registers for an interrupt handler.
void saveRegisters(unsigned long* registers);
// Descriptive name: Restores the floating-point registers after an interrupt handler.
void restoreRegisters(const unsigned long* registers);

// Descriptive name: SSX 3 (descriptive): gPS2IntC at 0x005059D8.
extern cPS2IntC gPS2IntC;

#endif /* RENDER_PS2INTC_H */
