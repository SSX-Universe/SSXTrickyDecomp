#ifndef USTR_H
#define USTR_H

extern "C" {
int USTR_length(const unsigned short* str);
int USTR_findchar(const unsigned short* str, unsigned short ch);
int USTR_ncompare(const unsigned short* a, const unsigned short* b, int count);
void USTR_ncopy(unsigned short* dest, const unsigned short* src, int count);
void USTR_copycstr(unsigned short* dest, const unsigned char* src);
int USTR_find(const unsigned short* str, const unsigned short* sub);
int USTR_compare(const unsigned short* a, const unsigned short* b);
void USTR_copy(unsigned short* dest, const unsigned short* src);
void USTR_format1(unsigned short* output, const unsigned short* format, const unsigned short* first);
void USTR_format2(unsigned short* output, const unsigned short* format, const unsigned short* first,
                  const unsigned short* second);
unsigned short* format_uint(unsigned short* end, unsigned int value, unsigned int base,
                              const unsigned short* digits);
}

#endif
