#ifndef UTIL_BXUSTR_H
#define UTIL_BXUSTR_H

// Four of the 16-bit string functions (SSX 3's util/bxustr).
// Descriptive name: how many characters a 16-bit text has.
int textLength(const unsigned short* text); // the length of a 16-bit string
// Descriptive name: copies an 8-bit text into 16-bit characters.
unsigned short* widenText(unsigned short* out, const char* text); // widens a string
// Descriptive names: copy count characters, the second into 8-bit ones; they return out.
unsigned short* copyTextPart(unsigned short* out, const unsigned short* text, int count);
char* narrowTextPart(char* out, const unsigned short* text, int count);

// Descriptive name: copies a 16-bit text into 8-bit characters.
char* narrowText(char* dest, const unsigned short* src);

// Appends a 16-bit string. void: our compiler makes the last call a jump only if there is no result.
// Descriptive name: adds a 16-bit text to the end of another.
void appendText(unsigned short* dest, const unsigned short* src);

#endif /* UTIL_BXUSTR_H */
