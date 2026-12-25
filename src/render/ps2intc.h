#ifndef RENDER_PS2INTC_H
#define RENDER_PS2INTC_H

// The handler of VIF1's interrupt.
class cPS2IntC {
public:
    void addHandlers();
    void removeHandlers();
    void init();
    void purge();
    // Descriptive name: empty; DrawFrame calls it once the frame is handed over.
    void onFrameDrawn();
    void resetCounters();

    /* 0x00 */ int IntcHandlerId; // descriptive name: the VIF1 handler's, -1 when there is none
    /* 0x04 */ int Unknown04; // this and the next are only set to -1
    /* 0x08 */ int Unknown08; // see above
    /* 0x0C */ struct {
        int NumInterrupts;
        int Unknown4; // only set to 0
    } Counters[3]; // the VIF1 handler counts in the first
};

// Descriptive name: Handles the VIF1 interrupt: clears a stall and counts the interrupt.
int vif1IntcHandler(int cause);
// Descriptive name: Saves the floating-point registers for an interrupt handler.
void saveRegisters(unsigned long* registers);
// Descriptive name: Restores the floating-point registers after an interrupt handler.
void restoreRegisters(const unsigned long* registers);

// Descriptive name.
extern cPS2IntC gPS2IntC;

#endif /* RENDER_PS2INTC_H */
