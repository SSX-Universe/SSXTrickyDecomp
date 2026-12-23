#ifndef RENDER_DMAUTIL_H
#define RENDER_DMAUTIL_H

// DMA transfer helpers (SSX 3's render/dmautil; the names are that decomp's descriptive ones). The flags: 1 enables
// tag transfer (chains only), 2 waits for the transfer to end, 4 waits for the channel to be idle first. An address
// above 0x6FFFFFFF (the scratchpad) is converted to its DMA form.
void func_00240370();                                              // waits for the GIF channel and resets GIF_MODE
void sendGifDma(void* data, int qwc, int flags);                   // GIF (channel 2)
void sendVif0Dma(unsigned int madr, int qwc, int flags);           // VIF0 (channel 0)
void dmaSendVif1Normal(unsigned int madr, int qwc, int flags);     // VIF1 (channel 1)
void dmaRecvVif1Normal(unsigned int madr, int qwc, int flags);     // VIF1 to memory
void dmaToScratchpad(void* madr, void* sadr, int qwc, int flags);  // channel 9
void dmaFromScratchpad(void* sadr, void* madr, int qwc, int flags); // channel 8
void sendVif1Chain(void* data, int flags);                         // VIF1 chain
// Descriptive name: Sends a DMA chain to the GIF.
void sendGifChain(void* data, int flags);                         // GIF chain (SSX 3's sendGifChain)
void setDmaEnable(int enable);                                     // the DMA controller's enable bit
unsigned long* RebaseChainRefs(unsigned long* chain);
// Descriptive name: Turns a DMA chain into one flat block.
void FlattenChain(int data, int addrA, int addrB, int addrC);     // SSX 3's FlattenChain
// Descriptive name: Packs a DMA chain's blocks into CNT blocks.
void PackChainCntBlocks(int data, int addrA, int addrB, int addrC);     // SSX 3's PackChainCntBlocks

#endif /* RENDER_DMAUTIL_H */
