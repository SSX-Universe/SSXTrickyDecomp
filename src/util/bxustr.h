#ifndef UTIL_BXUSTR_H
#define UTIL_BXUSTR_H

// Texts of 16-bit characters (SSX 3 has the file). The names are descriptive; those that return a text return out.

// How many characters a text has.
int textLength(const unsigned short* text);
// Copies an 8-bit text into 16-bit characters.
unsigned short* widenText(unsigned short* out, const char* text);
// Copies a text into 8-bit characters.
char* narrowText(char* out, const unsigned short* text);
// Copy at most count characters, the second into 8-bit ones.
unsigned short* copyTextPart(unsigned short* out, const unsigned short* text, int count);
char* narrowTextPart(char* out, const unsigned short* text, int count);
// Adds a text to the end of another.
void appendText(unsigned short* dest, const unsigned short* src);

#endif /* UTIL_BXUSTR_H */
