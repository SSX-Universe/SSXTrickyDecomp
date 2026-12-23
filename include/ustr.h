#ifndef USTR_H
#define USTR_H

#include "stdarg.h"

extern "C" {
int USTR_length(const unsigned short* str);
int USTR_findchar(const unsigned short* str, unsigned short ch);
int USTR_ncompare(const unsigned short* a, const unsigned short* b, int count);
void USTR_ncopy(unsigned short* dest, const unsigned short* src, int count);
void USTR_copycstr(unsigned short* dest, const char* src);
int USTR_find(const unsigned short* str, const unsigned short* sub);
int USTR_compare(const unsigned short* a, const unsigned short* b);
void USTR_copy(unsigned short* dest, const unsigned short* src);
void USTR_format1(unsigned short* output, const unsigned short* format, const unsigned short* first);
void USTR_format2(unsigned short* output, const unsigned short* format, const unsigned short* first,
                  const unsigned short* second);
unsigned short* format_uint(unsigned short* end, unsigned int value, unsigned int base,
                              const unsigned short* digits);
unsigned short* format_int(unsigned short* end, int value, unsigned int base, const unsigned short* digits);
unsigned short* format_double(unsigned short* end, double value, int decimals);
void USTR_vsprintf(unsigned short* dest, const unsigned short* format, va_list args);
void USTR_sprintf(unsigned short* dest, const unsigned short* format, ...);
// The C library's number to digits call: returns value's digits and stores where the decimal point goes and the sign.
char* func_002FA330(double value, int decimals, int* point, int* sign);
}

#endif
