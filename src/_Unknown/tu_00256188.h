#ifndef UNKNOWN_TU_00256188_H
#define UNKNOWN_TU_00256188_H

#include "dmachan.h"
#include "math/matrix.h"
#include "math/vector.h"

// The object at D_00346480 that cAIFwdDiffCache runs the VU0 patch tesselation through (unnamed class; the SSX 3
// decomp's tVu0Patch). The last three methods are EA's hand-written VU0 code.
class cUnknown346480 {
public:
    cUnknown346480() : Channel(0) {}
    ~cUnknown346480();
    // Descriptive name: looks up the channel the patches are sent through. Inlined in retail: written in place in
    // cApplication::Init, the only caller, that function drops to 93%.
    void open() { Channel = sceDmaGetChan(0); }
    void func_002575B8(); // uploads the VU0 microprogram chain D_0031CAC0
    void func_00257630(); // uploads the VU0 microprogram chain D_0031D1D0
    // Loads a patch's four matrices into vf1-vf16 and starts the microprogram at VU0 address 0.
    void func_002576A8(const t4Matrix* basis);
    // Copies the 10 x 10 points out of VU0's data memory.
    void func_00257708(t4Vector* dest);
    // Reads vi1, which waits for the running microprogram to finish.
    int func_00257780();

    /* 0x0 */ void* Channel; // descriptive name: the registers of DMA channel 0 (VIF0)
};
extern cUnknown346480 D_00346480;

#endif /* UNKNOWN_TU_00256188_H */
