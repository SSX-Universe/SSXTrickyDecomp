#ifndef UNKNOWN_TU_0026CDC8_H
#define UNKNOWN_TU_0026CDC8_H

class tFE3DUnknown74;

// Tests of a message's type (word 0).
// Descriptive name: Whether the key is Enter (0x0D).
int isEnterKey(const int* message);
// Descriptive name: Whether the key is Escape (0x1B).
int isEscapeKey(const int* message);
// Descriptive name: Whether the pad's key selects (0x64 or Enter).
int isSelectKey(const tFE3DUnknown74* message);
// Descriptive name: Whether the pad's key goes back (0x62 or Escape).
int isBackKey(const tFE3DUnknown74* message);
// Descriptive name: Whether the pad's key is 0x61, which opens the options.
int isKeyA(const tFE3DUnknown74* message);
// Descriptive name: Whether the key is 0x63.
int isKeyC(const int* message);
// Descriptive name: Whether the key is up (0x4800).
int isUpKey(const int* message);
// Descriptive name: Whether the key is down (0x5000).
int isDownKey(const int* message);
// Descriptive name: Whether the key is left (0x4B00).
int isLeftKey(const int* message);
// Descriptive name: Whether the key is right (0x4D00).
int isRightKey(const int* message);

#endif /* UNKNOWN_TU_0026CDC8_H */
