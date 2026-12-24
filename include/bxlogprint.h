#ifndef BXLOGPRINT_H
#define BXLOGPRINT_H

// Descriptive file name. Retail has a copy of bxLogPrint (0x00188990) at the end of each file that calls it, so it was inline in a
// header; the compiler never puts a function with variable arguments in line.

// A print that is compiled out.
inline void bxLogPrint(char* format, ...)
{
}

#endif /* BXLOGPRINT_H */
