#include "common.h"
#ifdef SKIP_ASM
#include "gamesock_libc.h"
#include "stdarg.h"
#include "stdio.h"

int func_002FD260(const char* text);

class C8bitBuffer;

// A string packed into bytes: its character type (0 = 8-bit, 1 = 16-bit), its length and the characters.
struct tPackedString { // descriptive name
    /* 0x00 */ unsigned char Type;
    /* 0x01 */ unsigned int Length __attribute__((packed));
    /* 0x05 */ unsigned char Text[1];
};

// descriptive name
class CString {
public:
    CString();
    CString(char value);
    CString(const char* text);
    CString(const CString& other);
    CString(const char* text, unsigned int size);
    CString(const unsigned short* text, unsigned int size);
    CString(int value);
    ~CString();
    CString& operator=(const char* text);
    CString& operator=(const CString& other);
    CString& operator=(char value);
    unsigned short* func_002B83D0() const;
    void func_002B8418(char* out, unsigned int size) const;
    bool operator==(char value) const;
    bool operator==(const char* text) const;
    bool operator==(const CString& other) const;
    bool operator!=(char value) const;
    bool operator!=(const char* text) const;
    bool operator!=(const CString& other) const;
    unsigned int func_002B8948() const;
    void func_002B8950(unsigned int size);
    bool Valid() const;
    void func_002B89D0();
    unsigned int Length() const;
    C8bitBuffer* func_002B84B0() const;
    CString& func_002B8578(const CString& other);
    CString& func_002B85F8(char value);
    CString& func_002B8658(const char* text);
    bool func_002B8A18(const CString& other, unsigned int* position) const;
    bool func_002B8B20(const CString& other, unsigned int* position) const;
    bool func_002B8C00(const CString& other);
    CString func_002B8C48() const;
    CString func_002B8C78() const;
    CString func_002B8CB0(unsigned int count) const;
    CString func_002B8D50(unsigned int count) const;
    CString func_002B8E10(unsigned int start) const;
    CString func_002B8E68(unsigned int start, unsigned int count) const;
    void func_002B8F88();
    void func_002B9000();
    void func_002B9028();
    void func_002B90E0();
    void func_002B91A8(const CString& other);
    int func_002B9258(const CString& str1, const CString& str2);
    int func_002B93B0() const;
    float func_002B9400() const;
    void func_002B9458(const char* format, ...);
    void func_002B9520(void* p) const;
    unsigned int func_002B9598() const;
    void Set(void* p, unsigned int size);
    int func_002B9688(int type) const;
    static int func_002B96F8(tPackedString* packed);
    tPackedString* func_002B9770(int type) const;
    static void func_002B97C8(tPackedString* packed);
    tPackedString* func_002B97E0(int type, tPackedString* packed) const;
    void func_002B98D0(tPackedString* packed);
    bool func_002B9990(const CString& other);
    bool func_002B99F8(CString& line, bool skipBlank);
    void func_002B9B08();

    /* 0x00 */ unsigned int Size;
    /* 0x04 */ unsigned int Capacity;
    /* 0x08 */ unsigned short* Data;
    /* 0x0C */ unsigned int FoundPosition; // where func_002B8C00 found its text
    /* 0x10 */ unsigned int FoundLength;
};

class C8bitBuffer {
public:
    C8bitBuffer();
    C8bitBuffer(const CString& value);
    virtual ~C8bitBuffer();
    virtual void unknownSlot1(unsigned int size);
    virtual char* unknownSlot2();
    virtual char* unknownSlot3(const CString& value);

    /* 0x00 */ char* Data;
};
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", __7CStringPCc);
#ifdef SKIP_ASM
CString::CString(const char* text)
{
    if (!text) {
        libc____assert_fail("D:/ssxdvd/ps2/source/gamesock/string_.cpp", 67, "psz != NULL");
    }
    if (!text) {
        libc____assert_fail("D:/ssxdvd/ps2/source/gamesock/string_.cpp", 69, "0");
    }
    Data = 0;
    Size = 0;
    Capacity = 0;
    unsigned int size = func_002FD260(text);
    func_002B8950(size);
    for (unsigned int i = 0; i < size; i++) {
        Data[i] = text[i];
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", __7CStringRC7CString);
#ifdef SKIP_ASM
CString::CString(const CString& other)
{
    Data = 0;
    Size = 0;
    Capacity = 0;
    unsigned int size = other.Length();
    func_002B8950(size);
    if (Valid()) {
        memcpy(Data, other.Data, size * sizeof(unsigned short));
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", __7CStringPCcUi);
#ifdef SKIP_ASM
CString::CString(const char* text, unsigned int size)
{
    if (!text) {
        libc____assert_fail("D:/ssxdvd/ps2/source/gamesock/string_.cpp", 98, "psz != NULL");
    }
    Data = 0;
    Size = 0;
    Capacity = 0;
    func_002B8950(size);
    for (unsigned int i = 0; i < size; i++) {
        Data[i] = text[i];
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", __7CStringPCUsUi);
#ifdef SKIP_ASM
CString::CString(const unsigned short* text, unsigned int size)
{
    if (!text) {
        libc____assert_fail("D:/ssxdvd/ps2/source/gamesock/string_.cpp", 112, "pwsz != NULL");
    }
    Data = 0;
    Size = 0;
    Capacity = 0;
    func_002B8950(size);
    memcpy(Data, text, size * sizeof(unsigned short));
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", __7CStringi);
#ifdef SKIP_ASM
CString::CString(int value)
{
    char text[32];
    Data = 0;
    Size = 0;
    Capacity = 0;
    sprintf(text, "%d", value);
    *this = text;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", _$_7CString);
#ifdef SKIP_ASM
CString::~CString()
{
    func_002B89D0();
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", __as__7CStringc);
#ifdef SKIP_ASM
CString& CString::operator=(char value)
{
    func_002B8950(1);
    Data[0] = value;
    return *this;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", __as__7CStringPCc);
#ifdef SKIP_ASM
CString& CString::operator=(const char* text)
{
    if (!text) {
        libc____assert_fail("D:/ssxdvd/ps2/source/gamesock/string_.cpp", 160, "psz != NULL");
    }
    unsigned int size = func_002FD260(text);
    func_002B8950(size);
    for (unsigned int i = 0; i < size; i++) {
        Data[i] = text[i];
    }
    return *this;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", __as__7CStringRC7CString);
#ifdef SKIP_ASM
CString& CString::operator=(const CString& other)
{
    if (this != &other) {
        unsigned int size = other.Length();
        func_002B8950(size);
        if (Valid() && other.Valid()) {
            memcpy(Data, other.Data, size * sizeof(unsigned short));
        }
    }
    return *this;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B83D0__C7CString);
#ifdef SKIP_ASM
unsigned short* CString::func_002B83D0() const
{
    if (!Valid()) {
        libc____assert_fail("D:/ssxdvd/ps2/source/gamesock/string_.cpp", 189, "false");
    }
    return Data;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B8418__C7CStringPcUi);
#ifdef SKIP_ASM
void CString::func_002B8418(char* out, unsigned int size) const
{
    unsigned int count = size < Length() ? size : Length();
    for (unsigned int i = 0; i < count; i++) {
        out[i] = Data[i];
    }
    out[count] = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B84B0__C7CString);
#ifdef SKIP_ASM
// 99.5%, see doc/problematic_functions.md
// Returns the text in a new 8-bit buffer.
C8bitBuffer* CString::func_002B84B0() const
{
    C8bitBuffer* buffer = new C8bitBuffer;
    if (!buffer) {
        libc____assert_fail("D:/ssxdvd/ps2/source/gamesock/string_.cpp", 223, "0");
    }
    buffer->unknownSlot1(Length());
    char* out = buffer->unknownSlot2();
    func_002B8418(out, Length());
    return buffer;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B8578__7CStringRC7CString);
#ifdef SKIP_ASM
// Appends another string.
CString& CString::func_002B8578(const CString& other)
{
    unsigned int length = Length();
    unsigned int added = other.Length();
    if (added) {
        func_002B8950(length + added);
        memcpy(Data + length, other.Data, added * sizeof(unsigned short));
    }
    return *this;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B85F8__7CStringc);
#ifdef SKIP_ASM
// Appends one character.
CString& CString::func_002B85F8(char value)
{
    unsigned int length = Length();
    func_002B8950(length + 1);
    Data[length] = value;
    return *this;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B8658__7CStringPCc);
#ifdef SKIP_ASM
// Appends 8-bit text.
CString& CString::func_002B8658(const char* text)
{
    unsigned int length = Length();
    unsigned int added = func_002FD260(text);
    if (added) {
        func_002B8950(length + added);
        for (unsigned int i = 0; i < added; i++) {
            Data[length + i] = text[i];
        }
    }
    return *this;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", __eq__C7CStringc);
#ifdef SKIP_ASM
bool CString::operator==(char value) const
{
    if (Length() != 1 || !Valid()) {
        return false;
    }
    return Data[0] == static_cast<unsigned short>(value);
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", __eq__C7CStringPCc);
#ifdef SKIP_ASM
bool CString::operator==(const char* text) const
{
    if (!text) {
        libc____assert_fail("D:/ssxdvd/ps2/source/gamesock/string_.cpp", 287, "psz != NULL");
    }
    unsigned int length = func_002FD260(text);
    if (length != Length()) {
        return false;
    }
    if (!Valid()) {
        return !*text;
    }
    for (unsigned int i = 0; i < length; i++) {
        if (Data[i] != text[i]) {
            return false;
        }
    }
    return true;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", __ne__C7CStringc);
#ifdef SKIP_ASM
bool CString::operator!=(char value) const
{
    return !(*this == value);
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", __ne__C7CStringPCc);
#ifdef SKIP_ASM
bool CString::operator!=(const char* value) const
{
    return !(*this == value);
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", __ne__C7CStringRC7CString);
#ifdef SKIP_ASM
bool CString::operator!=(const CString& value) const
{
    return !(*this == value);
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", __eq__C7CStringRC7CString);
#ifdef SKIP_ASM
bool CString::operator==(const CString& other) const
{
    if (!other.Valid()) {
        return !Valid() || !Length();
    }
    unsigned int length = other.Length();
    if (length != Length() || !Valid()) {
        return false;
    }
    return memcmp(Data, other.Data, length * sizeof(unsigned short)) == 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B8948__C7CString);
#ifdef SKIP_ASM
unsigned int CString::func_002B8948() const
{
    return Capacity;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B8950__7CStringUi);
#ifdef SKIP_ASM
void CString::func_002B8950(unsigned int size)
{
    Size = size;
    if (size > func_002B8948()) {
        Data = static_cast<unsigned short*>(libc__realloc(Data, size * sizeof(unsigned short)));
        if (!Data) {
            libc____assert_fail("D:/ssxdvd/ps2/source/gamesock/string_.cpp", 360, "0");
        }
        Capacity = size;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", Valid__C7CString);
#ifdef SKIP_ASM
bool CString::Valid() const
{
    return Data != 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B89D0__7CString);
#ifdef SKIP_ASM
void CString::func_002B89D0()
{
    if (Valid()) {
        libc__free(Data);
        Data = 0;
        Size = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", Length__C7CString);
#ifdef SKIP_ASM
unsigned int CString::Length() const
{
    return Size;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B8A18__C7CStringRC7CStringPUi);
#ifdef SKIP_ASM
// Finds the first place the other string appears.
bool CString::func_002B8A18(const CString& other, unsigned int* position) const
{
    if (!Valid()) {
        return false;
    }
    unsigned int size = other.Length();
    unsigned int length = Length();
    if (length < size) {
        return false;
    }
    for (unsigned int i = 0; i < length - size + 1; i++) {
        unsigned int j;
        for (j = 0; j < size; j++) {
            if (other.Data[j] != Data[i + j]) {
                break;
            }
        }
        if (j == size) {
            *position = i;
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B8B20__C7CStringRC7CStringPUi);
#ifdef SKIP_ASM
// Looks for the other string from the end; the position runs on below zero when it isn't there.
bool CString::func_002B8B20(const CString& other, unsigned int* position) const
{
    if (!Valid()) {
        return false;
    }
    unsigned int size = other.Length();
    unsigned int length = Length();
    if (length < size) {
        return false;
    }
    for (unsigned int i = length - size;; i--) {
        unsigned int j;
        for (j = 0; j < size; j++) {
            if (other.Data[j] != Data[i + j]) {
                break;
            }
        }
        if (j == size) {
            *position = i;
            return true;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B8C00__7CStringRC7CString);
#ifdef SKIP_ASM
// Finds the other string and remembers where it is.
bool CString::func_002B8C00(const CString& other)
{
    FoundLength = other.Length();
    return func_002B8A18(other, &FoundPosition);
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B8C48__C7CString);
#ifdef SKIP_ASM
// The text before the last match.
CString CString::func_002B8C48() const
{
    return func_002B8CB0(FoundPosition);
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B8C78__C7CString);
#ifdef SKIP_ASM
// The text after the last match.
CString CString::func_002B8C78() const
{
    return func_002B8E10(FoundPosition + FoundLength);
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B8CB0__C7CStringUi);
#ifdef SKIP_ASM
// The first count characters.
CString CString::func_002B8CB0(unsigned int count) const
{
    if (count >= Length()) {
        return *this;
    }
    CString result;
    result.func_002B8950(count);
    memcpy(result.Data, Data, count * sizeof(unsigned short));
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B8D50__C7CStringUi);
#ifdef SKIP_ASM
// The last count characters.
CString CString::func_002B8D50(unsigned int count) const
{
    unsigned int length = Length();
    if (count >= length) {
        return *this;
    }
    CString result;
    result.func_002B8950(count);
    memcpy(result.Data, Data + length - count, count * sizeof(unsigned short));
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B8E10__C7CStringUi);
#ifdef SKIP_ASM
// The text from start on.
CString CString::func_002B8E10(unsigned int start) const
{
    return func_002B8E68(start, Length() - start);
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B8E68__C7CStringUiUi);
#ifdef SKIP_ASM
// Up to count characters from start on.
CString CString::func_002B8E68(unsigned int start, unsigned int count) const
{
    CString result;
    if (start >= Length()) {
        return result;
    }
    if (start + count > Length()) {
        count = Length() - start;
    }
    if (!count) {
        return result;
    }
    if (!start && count == Length()) {
        return *this;
    }
    result.func_002B8950(count);
    memcpy(result.Data, Data + start, count * sizeof(unsigned short));
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B8F88__7CString);
#ifdef SKIP_ASM
// Gives back the memory past the end of the text.
void CString::func_002B8F88()
{
    unsigned int length = Length();
    if (length < func_002B8948()) {
        Data = static_cast<unsigned short*>(libc__realloc(Data, length * sizeof(unsigned short)));
        if (!Data) {
            libc____assert_fail("D:/ssxdvd/ps2/source/gamesock/string_.cpp", 525, "0");
        }
        Capacity = length;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B9000__7CString);
#ifdef SKIP_ASM
void CString::func_002B9000()
{
    func_002B9028();
    func_002B90E0();
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B9028__7CString);
#ifdef SKIP_ASM
// Removes the spaces and control characters at the start.
void CString::func_002B9028()
{
    for (unsigned int i = 0; i < Length(); i++) {
        if (Data[i] > ' ') {
            if (i) {
                unsigned int length = Length() - i;
                memmove(Data, Data + i, length * sizeof(unsigned short));
                func_002B8950(length);
            }
            return;
        }
    }
    func_002B8950(0);
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B90E0__7CString);
#ifdef SKIP_ASM
// Removes the spaces and control characters at the end.
void CString::func_002B90E0()
{
    for (long i = static_cast<long>(Length()) - 1; i >= 0; i--) {
        unsigned int index = i;
        if (Data[index] > ' ') {
            if (i < static_cast<long>(Length()) - 1) {
                func_002B8950(index + 1);
            }
            return;
        }
    }
    func_002B8950(0);
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B91A8__7CStringRC7CString);
#ifdef SKIP_ASM
// Puts another string in front.
void CString::func_002B91A8(const CString& other)
{
    unsigned int added = other.Length();
    if (added) {
        unsigned int length = Length();
        func_002B8950(added + length);
        memmove(Data + added, Data, length * sizeof(unsigned short));
        memcpy(Data, other.Data, added * sizeof(unsigned short));
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B9258__7CStringRC7CStringT1);
#ifdef SKIP_ASM
// Replaces every str1 with str2 and returns how many there were.
int CString::func_002B9258(const CString& str1, const CString& str2)
{
    if (&str1 == this) {
        libc____assert_fail("D:/ssxdvd/ps2/source/gamesock/string_.cpp", 601, "&str1 != this");
    }
    if (&str2 == this) {
        libc____assert_fail("D:/ssxdvd/ps2/source/gamesock/string_.cpp", 602, "&str2 != this");
    }
    if (!(str1 != str2)) {
        libc____assert_fail("D:/ssxdvd/ps2/source/gamesock/string_.cpp", 603, "str1 != str2");
    }
    int count = 0;
    unsigned int length = str1.Length();
    unsigned int position;
    while (func_002B8A18(str1, &position)) {
        count++;
        CString text = func_002B8CB0(position);
        text.func_002B8578(str2);
        text.func_002B8578(func_002B8E10(position + length));
        *this = text;
    }
    return count;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B93B0__C7CString);
#ifdef SKIP_ASM
int CString::func_002B93B0() const
{
    C8bitBuffer buffer(*this);
    return atoi(buffer.unknownSlot2());
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B9400__C7CString);
#ifdef SKIP_ASM
float CString::func_002B9400() const
{
    C8bitBuffer buffer(*this);
    return func_002FA210(buffer.unknownSlot2());
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B9458__7CStringPCce);
#ifdef SKIP_ASM
// 99.1%, see doc/problematic_functions.md
// Sets the string from a printf format.
void CString::func_002B9458(const char* format, ...)
{
    va_list args;
    if (!format) {
        libc____assert_fail("D:/ssxdvd/ps2/source/gamesock/string_.cpp", 644, "psz != NULL");
    }
    char* text = new char[1024];
    if (!text) {
        libc____assert_fail("D:/ssxdvd/ps2/source/gamesock/string_.cpp", 647, "0");
    }
    va_start(args, format);
    vsprintf(text, format, args);
    *this = text;
    func_002B8F88();
    delete[] text;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B9520__C7CStringPv);
#ifdef SKIP_ASM
// Copies out the bytes Set stored.
void CString::func_002B9520(void* p) const
{
    if (!p) {
        libc____assert_fail("D:/ssxdvd/ps2/source/gamesock/string_.cpp", 664, "p != NULL");
    }
    if (Valid()) {
        unsigned int* data = reinterpret_cast<unsigned int*>(Data);
        memcpy(p, data + 1, data[0]);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B9598__C7CString);
#ifdef SKIP_ASM
// The number of bytes Set stored.
unsigned int CString::func_002B9598() const
{
    if (!Valid()) {
        return 0;
    }
    return *reinterpret_cast<unsigned int*>(Data);
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", Set__7CStringPvUi);
#ifdef SKIP_ASM
// Keeps size bytes of any data, after their count.
void CString::Set(void* p, unsigned int size)
{
    if (!p) {
        libc____assert_fail("D:/ssxdvd/ps2/source/gamesock/string_.cpp", 692, "p != NULL");
    }
    unsigned int length = (size + 1) / 2 + 2;
    {
        CString message;
        message.func_002B9458("Cstring::Set(%d), resizing buffer to %d chars", size, length);
    }
    func_002B8950(length);
    unsigned int* data = reinterpret_cast<unsigned int*>(Data);
    data[0] = size;
    memcpy(data + 1, p, size);
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B9688__C7CStringi);
#ifdef SKIP_ASM
// The size of the string packed with 8-bit (0) or 16-bit (1) characters.
int CString::func_002B9688(int type) const
{
    int size = 5;
    switch (type) {
    case 0:
        size += Length();
        break;
    case 1:
        size += Length() * sizeof(unsigned short);
        break;
    default:
        libc____assert_fail("D:/ssxdvd/ps2/source/gamesock/string_.cpp", 738, "false");
        break;
    }
    return size;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B96F8__7CStringP13tPackedString);
#ifdef SKIP_ASM
// The size of a packed string.
int CString::func_002B96F8(tPackedString* packed)
{
    int size = 5;
    switch (packed->Type) {
    case 0:
        size += packed->Length;
        break;
    case 1:
        size += packed->Length * sizeof(unsigned short);
        break;
    default:
        libc____assert_fail("D:/ssxdvd/ps2/source/gamesock/string_.cpp", 754, "false");
        break;
    }
    return size;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B9770__C7CStringi);
#ifdef SKIP_ASM
tPackedString* CString::func_002B9770(int type) const
{
    tPackedString* packed = static_cast<tPackedString*>(libc__malloc(func_002B9688(type)));
    if (!packed) {
        libc____assert_fail("D:/ssxdvd/ps2/source/gamesock/string_.cpp", 767, "0");
    }
    return packed;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B97C8__7CStringP13tPackedString);
#ifdef SKIP_ASM
void CString::func_002B97C8(tPackedString* packed)
{
    if (packed) {
        libc__free(packed);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B97E0__C7CStringiP13tPackedString);
#ifdef SKIP_ASM
// Packs the string, into new memory when none is given.
tPackedString* CString::func_002B97E0(int type, tPackedString* packed) const
{
    if (!packed) {
        packed = func_002B9770(type);
    }
    packed->Type = type;
    packed->Length = Length();
    if (packed->Length) {
        unsigned char* text = packed->Text;
        switch (type) {
        case 0: {
            C8bitBuffer buffer(*this);
            memcpy(text, buffer.Data, Length());
            break;
        }
        case 1:
            memcpy(text, Data, Length() * sizeof(unsigned short));
            break;
        }
    }
    return packed;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B98D0__7CStringP13tPackedString);
#ifdef SKIP_ASM
// Sets the string from a packed one.
void CString::func_002B98D0(tPackedString* packed)
{
    unsigned int length = packed->Length;
    func_002B8950(length);
    if (length) {
        unsigned char* text = packed->Text;
        switch (packed->Type) {
        case 0:
            for (unsigned int i = 0; i < length; i++) {
                Data[i] = text[i];
            }
            break;
        case 1:
            memcpy(Data, text, length * sizeof(unsigned short));
            break;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B9990__7CStringRC7CString);
#ifdef SKIP_ASM
// Whether the string starts with the other one.
bool CString::func_002B9990(const CString& other)
{
    bool result = false;
    FoundLength = other.Length();
    if (func_002B8A18(other, &FoundPosition)) {
        result = FoundPosition == 0;
    }
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B99F8__7CStringR7CStringb);
#ifdef SKIP_ASM
// 89.2%, see doc/problematic_functions.md
// Moves the first line into line; with skipBlank it trims lines and passes over empty ones.
bool CString::func_002B99F8(CString& line, bool skipBlank)
{
    while (true) {
        if (!Length()) {
            return false;
        }
        if (!func_002B8C00(CString('\n'))) {
            line = *this;
            func_002B8950(0);
        } else {
            line = func_002B8C48();
            *this = func_002B8C78();
        }
        if (!skipBlank) {
            break;
        }
        line.func_002B9000();
        if (line.Length()) {
            break;
        }
    }
    return true;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B9B08__7CString);
#ifdef SKIP_ASM
// Tidies a decimal number: no plus sign, no spare zeros, a digit before the point.
void CString::func_002B9B08()
{
    func_002B9000();
    if (!Length()) {
        *this = '0';
        return;
    }
    bool hasPoint = func_002B8C00(CString('.'));
    if (hasPoint) {
        while (func_002B8D50(1) == '0') {
            func_002B8950(Length() - 1);
        }
    }
    if (func_002B8D50(1) == '.') {
        hasPoint = false;
        func_002B8950(Length() - 1);
    }
    bool positive = func_002B8CB0(1) != '-';
    if (!positive || func_002B8CB0(1) == '+') {
        *this = func_002B8E10(1);
    }
    unsigned int minimum = hasPoint ? 2 : 1;
    while (Length() > minimum && func_002B8CB0(1) == '0') {
        *this = func_002B8E10(1);
    }
    if (!(Length() >= 1)) {
        libc____assert_fail("D:/ssxdvd/ps2/source/gamesock/string_.cpp", 918, "this->Length() >= 1");
    }
    if (Data[0] == '.') {
        func_002B91A8(CString('0'));
    }
    if (!positive) {
        func_002B91A8(CString('-'));
    }
    if (!(Length() >= 1)) {
        libc____assert_fail("D:/ssxdvd/ps2/source/gamesock/string_.cpp", 929, "this->Length() >= 1");
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", __11C8bitBuffer);
#ifdef SKIP_ASM
C8bitBuffer::C8bitBuffer() : Data(0)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", __11C8bitBufferRC7CString);
#ifdef SKIP_ASM
C8bitBuffer::C8bitBuffer(const CString& value) : Data(0)
{
    unknownSlot3(value);
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", unknownSlot1__11C8bitBufferUi);
#ifdef SKIP_ASM
void C8bitBuffer::unknownSlot1(unsigned int size)
{
    Data = static_cast<char*>(libc__realloc(Data, size + 1));
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", unknownSlot2__11C8bitBuffer);
#ifdef SKIP_ASM
char* C8bitBuffer::unknownSlot2()
{
    return Data;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", _$_11C8bitBuffer);
#ifdef SKIP_ASM
C8bitBuffer::~C8bitBuffer()
{
    if (Data) {
        libc__free(Data);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", unknownSlot3__11C8bitBufferRC7CString);
#ifdef SKIP_ASM
char* C8bitBuffer::unknownSlot3(const CString& value)
{
    unsigned int size = value.Length();
    unknownSlot1(size);
    if (size == 0) {
        Data[0] = 0;
    } else {
        char* out = unknownSlot2();
        value.func_002B8418(out, value.Length());
    }
    return unknownSlot2();
}
#endif
