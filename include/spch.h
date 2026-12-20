#ifndef SPCH_H
#define SPCH_H

// EA's speech library (SPCH), exposed as plain C.
#ifdef __cplusplus
extern "C" {
#endif

// The speech library's start-up calls (unnamed; SSX 3 calls them SPCH_GetSampleDataRate, SPCH_Init,
// SPCH_GetBankPtrMemSize and SPCH_InitBankMem).
int SPCH_GetSampleDataRate(int sampleRate, int sampleBits, unsigned int type);
void func_002BAF38(int (*sampleRequest)(int), int gameSeed, int sampleDataRate);
int func_002BB090(int numBanks);
void func_002BB098(int numBanks, void* bankMem);

// Adds a loaded bank header to the library and returns its bank handle (unnamed; 0x002BB4F0).
int func_002BB4F0(void* header);

// Frees a bank the library was given (unnamed; 0x002BB2B0).
void SPCH_FreeBank(int bank);

// Takes a speech channel index or sample handle (unnamed; 0x002BC548).
int func_002BC548(int value);

// Shuts the speech library down (unnamed; 0x002BB018).
void func_002BB018(void);

#ifdef __cplusplus
}
#endif

#endif /* SPCH_H */
