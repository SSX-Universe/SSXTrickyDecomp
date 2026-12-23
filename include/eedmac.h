#ifndef EEDMAC_H
#define EEDMAC_H

// The EE kernel's DMA channel interrupt calls (Sony's libkernel), under the executable's symbol names (plain C).
#ifdef __cplusplus
extern "C" {
#endif

int AddDmacHandler_00306500(int channel, int (*handler)(int channel, void* arg, void* addr), int next, void* arg); // AddDmacHandler2
int RemoveDmacHandler(int channel, int id);
int EnableDmac(int channel);
int DisableDmac(int channel);

#ifdef __cplusplus
}
#endif

#endif /* EEDMAC_H */
