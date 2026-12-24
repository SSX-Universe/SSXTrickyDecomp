#ifndef RENDER_DMAUTIL_H
#define RENDER_DMAUTIL_H

// What the functions below do besides sending, as bits (our names).
enum eDmaFlags {
    DMA_SEND_TAGS = 1, // chains only: the second half of each tag is sent too
    DMA_WAIT_END = 2, // for the transfer to end
    DMA_WAIT_IDLE = 4, // for the channel to be idle first
};

// Descriptive names. The addresses may be in the scratchpad.
void waitGifDma(); // and resets GIF_MODE
void sendGifDma(void* data, int qwc, int flags);
void sendVif0Dma(unsigned int madr, int qwc, int flags);
void dmaSendVif1Normal(unsigned int madr, int qwc, int flags);
void dmaRecvVif1Normal(unsigned int madr, int qwc, int flags); // from VIF1 to memory
void dmaToScratchpad(void* madr, void* sadr, int qwc, int flags);
void dmaFromScratchpad(void* sadr, void* madr, int qwc, int flags);
void sendVif1Chain(void* data, int flags);
void sendGifChain(void* data, int flags);
void setDmaEnable(int enable); // of all channels
// These three rewrite a chain that was built with addresses counted from its start.
unsigned long* RebaseChainRefs(unsigned long* chain);
// Descriptive name: Turns a DMA chain into one flat block.
void FlattenChain(int chain, int firstProgramRef, int secondProgramRef, int uvOffsetRef);
// Descriptive name: Packs a DMA chain's blocks into CNT blocks.
void PackChainCntBlocks(int chain, int firstProgramRef, int secondProgramRef, int uvOffsetRef);

#endif /* RENDER_DMAUTIL_H */
