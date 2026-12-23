#include "common.h"
#ifdef SKIP_ASM
#include "gamesock_libc.h"
#include "stdio.h"

int func_002FD260(const char* text);

// descriptive name
class CString {
public:
    CString(const char* text);
    CString(CString& other);
    CString(const char* text, unsigned int size);
    CString(const unsigned short* text, unsigned int size);
    CString(int value);
    ~CString();
    CString& operator=(const char* text);
    CString& operator=(CString& other);
    CString& operator=(char value);
    unsigned short* func_002B83D0();
    void func_002B8418(char* out, unsigned int size);
    bool operator==(char value);
    bool operator==(const char* text);
    bool operator==(CString& other);
    bool operator!=(char value);
    bool operator!=(const char* text);
    bool operator!=(CString& other);
    unsigned int func_002B8948();
    void func_002B8950(unsigned int size);
    bool Valid();
    void func_002B89D0();
    unsigned int Length();

    /* 0x00 */ unsigned int Size;
    /* 0x04 */ unsigned int Capacity;
    /* 0x08 */ unsigned short* Data;
};

class C8bitBuffer {
public:
    C8bitBuffer();
    C8bitBuffer(CString& value);
    virtual ~C8bitBuffer();
    virtual void unknownSlot1(unsigned int size);
    virtual char* unknownSlot2();
    virtual char* unknownSlot3(CString& value);

    /* 0x00 */ char* Data;
};
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", __7CStringPCc);
#ifdef SKIP_ASM
// 82.0%, see doc/problematic_functions.md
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

INCLUDE_ASM("_Unknown/tu_002B7F58", __7CStringR7CString);
#ifdef SKIP_ASM
CString::CString(CString& other)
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
// 78.8%, see doc/problematic_functions.md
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
// 78.8%, see doc/problematic_functions.md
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

INCLUDE_ASM("_Unknown/tu_002B7F58", __as__7CStringR7CString);
#ifdef SKIP_ASM
CString& CString::operator=(CString& other)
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

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B83D0__7CString);
#ifdef SKIP_ASM
unsigned short* CString::func_002B83D0()
{
    if (!Valid()) {
        libc____assert_fail("D:/ssxdvd/ps2/source/gamesock/string_.cpp", 189, "false");
    }
    return Data;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B8418__7CStringPcUi);
#ifdef SKIP_ASM
// 88.5%, see doc/problematic_functions.md
void CString::func_002B8418(char* out, unsigned int size)
{
    unsigned int count = size < Length() ? size : Length();
    unsigned int i;
    for (i = 0; i < count; i++) {
        out[i] = Data[i];
    }
    out[i] = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B84B0);

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B8578);

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B85F8);

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B8658);

INCLUDE_ASM("_Unknown/tu_002B7F58", __eq__7CStringc);
#ifdef SKIP_ASM
bool CString::operator==(char value)
{
    if (Length() != 1 || !Valid()) {
        return false;
    }
    return Data[0] == static_cast<unsigned short>(value);
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", __eq__7CStringPCc);
#ifdef SKIP_ASM
// 86.7%, see doc/problematic_functions.md
bool CString::operator==(const char* text)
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
        if (text[i] != Data[i]) {
            return false;
        }
    }
    return true;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", __ne__7CStringc);
#ifdef SKIP_ASM
bool CString::operator!=(char value)
{
    return !(*this == value);
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", __ne__7CStringPCc);
#ifdef SKIP_ASM
bool CString::operator!=(const char* value)
{
    return !(*this == value);
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", __ne__7CStringR7CString);
#ifdef SKIP_ASM
bool CString::operator!=(CString& value)
{
    return !(*this == value);
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", __eq__7CStringR7CString);
#ifdef SKIP_ASM
bool CString::operator==(CString& other)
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

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B8948__7CString);
#ifdef SKIP_ASM
unsigned int CString::func_002B8948()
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

INCLUDE_ASM("_Unknown/tu_002B7F58", Valid__7CString);
#ifdef SKIP_ASM
bool CString::Valid()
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

INCLUDE_ASM("_Unknown/tu_002B7F58", Length__7CString);
#ifdef SKIP_ASM
unsigned int CString::Length()
{
    return Size;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B8A18);

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B8B20);

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B8C00);

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B8C48);

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B8C78);

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B8CB0);

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B8D50);

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B8E10);

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B8E68);

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B8F88);

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B9000);

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B9028);

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B90E0);

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B91A8);

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B9258);

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B93B0);

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B9400);

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B9458);

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B9520);

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B9598);

INCLUDE_ASM("_Unknown/tu_002B7F58", CString__Set);

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B9688);

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B96F8);

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B9770);

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B97C8);

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B97E0);

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B98D0);

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B9990);

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B99F8);

INCLUDE_ASM("_Unknown/tu_002B7F58", func_002B9B08);

INCLUDE_ASM("_Unknown/tu_002B7F58", __11C8bitBuffer);
#ifdef SKIP_ASM
C8bitBuffer::C8bitBuffer() : Data(0)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7F58", __11C8bitBufferR7CString);
#ifdef SKIP_ASM
C8bitBuffer::C8bitBuffer(CString& value) : Data(0)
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

INCLUDE_ASM("_Unknown/tu_002B7F58", unknownSlot3__11C8bitBufferR7CString);
#ifdef SKIP_ASM
char* C8bitBuffer::unknownSlot3(CString& value)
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
