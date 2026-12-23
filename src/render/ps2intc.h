#ifndef RENDER_PS2INTC_H
#define RENDER_PS2INTC_H

// The EE interrupt and DMA handler table (SSX 3's cPS2IntC; the instance there is gPS2IntC, here the retail
// symbol D_0033D7B0). Only what decompiled code uses is declared.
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

int func_001C0C70(int cause); // the VIF1 interrupt handler (SSX 3's vif1IntcHandler)
// Save and restore the 32 FPU registers around it (SSX 3's saveRegisters and restoreRegisters).
void func_001C09D0(unsigned long* registers);
void func_001C0B60(const unsigned long* registers);

extern cPS2IntC D_0033D7B0;

#endif /* RENDER_PS2INTC_H */
