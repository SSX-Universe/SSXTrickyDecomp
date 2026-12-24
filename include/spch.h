#ifndef SPCH_H
#define SPCH_H

// EA's speech library (SPCH), exposed as plain C.
#ifdef __cplusplus
extern "C" {
#endif

// The speech library's start-up calls (names from SSX 3).
int SPCH_GetSampleDataRate(int sampleRate, int sampleBits, unsigned int mode);
int SPCH_Init(int (*sampleRequest)(int), int gameSeed, int sampleDataRate);
int SPCH_GetBankPtrMemSize(int numBanks);
void SPCH_InitBankMem(int numBanks, void* bankMem);

// Adds a loaded bank header to the library and returns its bank handle.
int SPCH_AddBank(void* header);

// Frees a bank the library was given (unnamed; 0x002BB2B0).
void SPCH_FreeBank(int bank);

// Takes a speech channel index or sample handle.
int SPCH_Play(int channel);

// Shuts the speech library down.
void SPCH_Deinit(void);

#ifdef __cplusplus
}
#endif

#endif /* SPCH_H */
