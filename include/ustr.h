#ifndef USTR_H
#define USTR_H

extern "C" {
int USTR_length(const unsigned short* str);
int func_002C5330(const unsigned short* str, unsigned short ch);
int func_002C5438(const unsigned short* a, const unsigned short* b, int count);
void func_002C54B8(unsigned short* dest, const unsigned short* src, int count);
void func_002C5510(unsigned short* dest, const char* src);
unsigned short* format_uint(unsigned short* end, unsigned int value, unsigned int base,
                              const unsigned short* digits);
}

#endif
