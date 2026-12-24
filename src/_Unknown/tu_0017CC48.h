#ifndef UNKNOWN_TU_0017CC48_H
#define UNKNOWN_TU_0017CC48_H

// Two of the 16-bit string functions (SSX 3's util/bxustr).
// Descriptive name: how many characters a 16-bit text has.
int textLength(const unsigned short* text); // the length of a 16-bit string
// Descriptive name: copies an 8-bit text into 16-bit characters.
unsigned short* widenText(unsigned short* out, const char* text); // widens a string

#endif /* UNKNOWN_TU_0017CC48_H */
