#ifndef UNKNOWN_TU_001A6BA0_CALLEES_H
#define UNKNOWN_TU_001A6BA0_CALLEES_H

// Unnamed functions of the game's own code that the overlays call (the text helpers work on the 16-bit
// strings of the locale tables).
class cUnknownTextTable;

const unsigned short* func_002C5160(cUnknownTextTable* table, int id); // the text of a string id
unsigned short* func_0017CCB8(unsigned short* out, const char* text); // widens a string
int func_0017CE38(unsigned short* out, const unsigned short* format, ...); // vsprintf into a 16-bit buffer
int func_0017CE70(unsigned short* out, const char* format, ...); // the same with a plain-char format

#endif /* UNKNOWN_TU_001A6BA0_CALLEES_H */
