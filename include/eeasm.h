#ifndef EEASM_H
#define EEASM_H

// EE instructions that GCC never generates itself. Game code that needs one of them (retail has it in the
// middle of compiled code) uses these macros instead of loose inline asm.

// Waits for all outstanding memory accesses, as before starting a DMA transfer.
#define EE_SYNC() asm volatile("sync")

// One cache operation on the line at address + offset (op and offset are constants).
#define EE_CACHE(op, offset, address) asm volatile("cache %0, %1(%2)" : : "i"(op), "i"(offset), "r"(address))

// Turns interrupts back on, at the end of an interrupt handler.
#define EE_EI() asm volatile("ei")

// Stops the program with a break instruction (code and code2 are its two 10-bit codes).
#define EE_BREAK(code, code2) asm volatile("break %0, %1" : : "i"(code), "i"(code2))

// Turns interrupts off. It only takes effect once the status register says so: repeat EE_DI, EE_SYNC_P and
// EE_READ_STATUS until EE_STATUS_EIE is clear.
#define EE_DI() asm volatile("di")

// Waits for the pipeline, so that the effect of the instructions before it can be read back.
#define EE_SYNC_P() asm volatile("sync.p")

// Reads the coprocessor 0 status register.
#define EE_READ_STATUS(status) asm volatile("mfc0 %0, $12" : "=r"(status))
#define EE_STATUS_EIE 0x10000 // interrupts are enabled

// Descriptive name: starts the function that follows at a multiple of 16, as EA's assembler files do. No instruction, and only
// for the hand-written functions of snd/ps2/dtsencoder, as allowed by the project owner.
#define ALIGN_TO_16 __asm__(".align 4")

#endif /* EEASM_H */
