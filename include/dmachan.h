#ifndef DMACHAN_H
#define DMACHAN_H

// The DMA library's channel lookup, under the executable's symbol name (plain C). Returns the channel's registers.
#ifdef __cplusplus
extern "C" {
#endif

void* sceDmaGetChan(int id);

#ifdef __cplusplus
}
#endif

#endif /* DMACHAN_H */
