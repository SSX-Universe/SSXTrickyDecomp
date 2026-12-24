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
    // Descriptive name: loads a patch's four matrices into the VU0's registers and starts its microprogram.
    void LoadBasis(const t4Matrix* basis);
    // Descriptive name: copies the 10 x 10 points out of the VU0's memory.
    void ReadResults(t4Vector* dest);
    // Descriptive name: waits for the VU0's microprogram to finish and returns its register vi1.
    int GetVi1();

    /* 0x0 */ void* Channel; // descriptive name: the registers of DMA channel 0 (VIF0)
};
// Descriptive name: Runs the tessellation of patches on VU0.
extern cPatchTessellator gPatchTessellator;

#endif /* RENDER_VU0PATCH_H */
