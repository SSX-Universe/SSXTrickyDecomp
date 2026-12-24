#ifndef RENDER_VU0PATCH_H
#define RENDER_VU0PATCH_H

#include "dmachan.h"
#include "math/matrix.h"
#include "math/vector.h"

// Descriptive name: what runs the patch tessellation on VU0.
class cPatchTessellator {
public:
    cPatchTessellator() : Channel(0) {}
    ~cPatchTessellator() {}
    // Descriptive name: looks up the channel the patches are sent through.
    void open() { Channel = sceDmaGetChan(0); }
    // Descriptive name: sends the first VU0 program by DMA.
    void UploadProgramChainA();
    // Descriptive name: sends the second VU0 program by DMA.
    void UploadProgramChainB();
    // Loads a patch's four matrices into vf1-vf16 and starts the microprogram at VU0 address 0.
    // Descriptive name: loads the patch's basis matrices into the VU0
    // registers.
    void LoadBasis(const t4Matrix* basis);
    // Copies the 10 x 10 points out of VU0's data memory.
    // Descriptive name: copies the results out of the VU0's memory.
    void ReadResults(t4Vector* dest);
    // Reads vi1, which waits for the running microprogram to finish.
    // Descriptive name: waits for the VU0 program and returns its register vi1.
    int GetVi1();

    /* 0x0 */ void* Channel; // descriptive name: the registers of DMA channel 0 (VIF0)
};
// Descriptive name: Runs the tessellation of patches on VU0.
extern cPatchTessellator gPatchTessellator;

#endif /* RENDER_VU0PATCH_H */
