#ifndef SPCH_H
#define SPCH_H

// EA's speech library (SPCH), exposed as plain C.
#ifdef __cplusplus
extern "C" {
#endif

// Frees a bank the library was given (unnamed; 0x002BB2B0).
void func_002BB2B0(int bank);

// Takes a speech channel index or sample handle (unnamed; 0x002BC548).
void func_002BC548(int value);

// Shuts the speech library down (unnamed; 0x002BB018).
void func_002BB018(void);

#ifdef __cplusplus
}
#endif

#endif /* SPCH_H */
