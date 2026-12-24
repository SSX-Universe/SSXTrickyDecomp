#ifndef RENDER_VU0PATCH_H
#define RENDER_VU0PATCH_H

#include "dmachan.h"
#include "math/matrix.h"
#include "math/vector.h"

// The object at gPatchTessellator that cAIFwdDiffCache runs the VU0 patch tesselation through (the SSX 3
// decomp's tVu0Patch). The last three methods are EA's hand-written VU0 code.
// Descriptive name: What runs the patch tessellation on VU0.
class cPatchTessellator {
public:
    cPatchTessellator() : Channel(0) {}
    ~cPatchTessellator() {}
    // Descriptive name: looks up the channel the patches are sent through. Inlined in retail: written in place in
    // cApplication::Init, the only caller, that function drops to 93%.
    void open() { Channel = sceDmaGetChan(0); }
    // Descriptive name: SSX 3 (descriptive), render/vu0patch.h: sends the first VU0 program by DMA.
    void UploadProgramChainA(); // uploads the VU0 microprogram chain gVu0ProgramChainA
    // Descriptive name: SSX 3 (descriptive), render/vu0patch.h: sends the second VU0 program by DMA.
    void UploadProgramChainB(); // uploads the VU0 microprogram chain gVu0ProgramChainB
    // Loads a patch's four matrices into vf1-vf16 and starts the microprogram at VU0 address 0.
    // Descriptive name: SSX 3 (descriptive), render/vu0patch.h: loads the patch's basis matrices into the VU0
    // registers.
    void LoadBasis(const t4Matrix* basis);
    // Copies the 10 x 10 points out of VU0's data memory.
    // Descriptive name: SSX 3 (descriptive), render/vu0patch.h: copies the results out of the VU0's memory.
    void ReadResults(t4Vector* dest);
    // Reads vi1, which waits for the running microprogram to finish.
    // Descriptive name: SSX 3 (descriptive), render/vu0patch.h: waits for the VU0 program and returns its register vi1.
    int GetVi1();

    /* 0x0 */ void* Channel; // descriptive name: the registers of DMA channel 0 (VIF0)
};
// Descriptive name: Runs the tessellation of patches on VU0.
extern cPatchTessellator gPatchTessellator;

#endif /* RENDER_VU0PATCH_H */
