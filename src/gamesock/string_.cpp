#include "common.h"
#ifdef SKIP_ASM
#include "gamesock_libc.h"
#include "stdarg.h"
#include "stdio.h"
#include "string.h"


#include "gamesock/string_.h"
#endif

INCLUDE_ASM("gamesock/string_", __7CString);
#ifdef SKIP_ASM
CString::CString()
{
    Data = 0;
    Size = 0;
    Capacity = 0;
}
#endif

INCLUDE_ASM("gamesock/string_", __7CStringc);
#ifdef SKIP_ASM
CString::CString(char value)
{
    Data = 0;
    Size = 0;
    Capacity = 0;
    Resize(1);
    Data[0] = value;
}
#endif

INCLUDE_ASM("gamesock/string_", __7CStringPCc);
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
    Resize(size);
    for (unsigned int i = 0; i < size; i++) {
        Data[i] = text[i];
    }
}
#endif

INCLUDE_ASM("gamesock/string_", __7CStringRC7CString);
#ifdef SKIP_ASM
CString::CString(const CString& other)
{
    Data = 0;
    Size = 0;
    Capacity = 0;
    unsigned int size = other.Length();
    Resize(size);
    if (Valid()) {
        memcpy(Data, other.Data, size * sizeof(unsigned short));
    }
}
#endif

INCLUDE_ASM("gamesock/string_", __7CStringPCcUi);
#ifdef SKIP_ASM
CString::CString(const char* text, unsigned int size)
{
    if (!text) {
        libc____assert_fail("D:/ssxdvd/ps2/source/gamesock/string_.cpp", 98, "psz != NULL");
    }
    Data = 0;
    Size = 0;
    Capacity = 0;
    Resize(size);
    for (unsigned int i = 0; i < size; i++) {
        Data[i] = text[i];
    }
}
#endif

INCLUDE_RODATA("gamesock/string_", D_003B8B58);

INCLUDE_RODATA("gamesock/string_", D_003B8B88);

INCLUDE_RODATA("gamesock/string_", D_003B8B98);

INCLUDE_ASM("gamesock/string_", __7CStringPCUsUi);
#ifdef SKIP_ASM
CString::CString(const unsigned short* text, unsigned int size)
{
    if (!text) {
        libc____assert_fail("D:/ssxdvd/ps2/source/gamesock/string_.cpp", 112, "pwsz != NULL");
    }
    Data = 0;
    Size = 0;
    Capacity = 0;
    Resize(size);
    memcpy(Data, text, size * sizeof(unsigned short));
}
#endif

INCLUDE_ASM("gamesock/string_", __7CStringi);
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

INCLUDE_ASM("gamesock/string_", _$_7CString);
#ifdef SKIP_ASM
CString::~CString()
{
    Free();
}
#endif

INCLUDE_ASM("gamesock/string_", __as__7CStringc);
#ifdef SKIP_ASM
CString& CString::operator=(char value)
{
    Resize(1);
    Data[0] = value;
    return *this;
}
#endif

INCLUDE_ASM("gamesock/string_", __as__7CStringPCc);
#ifdef SKIP_ASM
CString& CString::operator=(const char* text)
{
    if (!text) {
        libc____assert_fail("D:/ssxdvd/ps2/source/gamesock/string_.cpp", 160, "psz != NULL");
    }
    unsigned int size = func_002FD260(text);
    Resize(size);
    for (unsigned int i = 0; i < size; i++) {
        Data[i] = text[i];
    }
    return *this;
}
#endif

INCLUDE_ASM("gamesock/string_", __as__7CStringRC7CString);
#ifdef SKIP_ASM
CString& CString::operator=(const CString& other)
{
    if (this != &other) {
        unsigned int size = other.Length();
        Resize(size);
        if (Valid() && other.Valid()) {
            memcpy(Data, other.Data, size * sizeof(unsigned short));
        }
    }
    return *this;
}
#endif

INCLUDE_ASM("gamesock/string_", GetData__C7CString);
#ifdef SKIP_ASM
unsigned short* CString::GetData() const
{
    if (!Valid()) {
        libc____assert_fail("D:/ssxdvd/ps2/source/gamesock/string_.cpp", 189, "false");
    }
    return Data;
}
#endif

INCLUDE_ASM("gamesock/string_", CopyTo__C7CStringPcUi);
#ifdef SKIP_ASM
void CString::CopyTo(char* out, unsigned int size) const
{
    unsigned int count = size < Length() ? size : Length();
    for (unsigned int i = 0; i < count; i++) {
        out[i] = Data[i];
    }
    out[count] = 0;
}
#endif

INCLUDE_ASM("gamesock/string_", To8bitBuffer__C7CString);
#ifdef SKIP_ASM
// Returns the text in a new 8-bit buffer.
C8bitBuffer* CString::To8bitBuffer() const
{
    C8bitBuffer* buffer = new C8bitBuffer;
    if (!buffer) {
        libc____assert_fail("D:/ssxdvd/ps2/source/gamesock/string_.cpp", 223, "0");
    }
    buffer->unknownSlot1(Length());
    char* out = buffer->unknownSlot2();
    CopyTo(out, Length());
    return buffer;
}
#endif

INCLUDE_ASM("gamesock/string_", Append__7CStringRC7CString);
#ifdef SKIP_ASM
// Appends another string.
CString& CString::Append(const CString& other)
{
    unsigned int length = Length();
    unsigned int added = other.Length();
    if (added) {
        Resize(length + added);
        memcpy(Data + length, other.Data, added * sizeof(unsigned short));
    }
    return *this;
}
#endif

INCLUDE_ASM("gamesock/string_", Append__7CStringc);
#ifdef SKIP_ASM
// Appends one character.
CString& CString::Append(char value)
{
    unsigned int length = Length();
    Resize(length + 1);
    Data[length] = value;
    return *this;
}
#endif

INCLUDE_ASM("gamesock/string_", Append__7CStringPCc);
#ifdef SKIP_ASM
// Appends 8-bit text.
CString& CString::Append(const char* text)
{
    unsigned int length = Length();
    unsigned int added = func_002FD260(text);
    if (added) {
        Resize(length + added);
        for (unsigned int i = 0; i < added; i++) {
            Data[length + i] = text[i];
        }
    }
    return *this;
}
#endif

INCLUDE_ASM("gamesock/string_", __eq__C7CStringc);
#ifdef SKIP_ASM
bool CString::operator==(char value) const
{
    if (Length() != 1 || !Valid()) {
        return false;
    }
    return Data[0] == static_cast<unsigned short>(value);
}
#endif

INCLUDE_ASM("gamesock/string_", __eq__C7CStringPCc);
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

INCLUDE_ASM("gamesock/string_", __ne__C7CStringc);
#ifdef SKIP_ASM
bool CString::operator!=(char value) const
{
    return !(*this == value);
}
#endif

INCLUDE_ASM("gamesock/string_", __ne__C7CStringPCc);
#ifdef SKIP_ASM
bool CString::operator!=(const char* value) const
{
    return !(*this == value);
}
#endif

INCLUDE_ASM("gamesock/string_", __ne__C7CStringRC7CString);
#ifdef SKIP_ASM
bool CString::operator!=(const CString& value) const
{
    return !(*this == value);
}
#endif

INCLUDE_ASM("gamesock/string_", __eq__C7CStringRC7CString);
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

INCLUDE_ASM("gamesock/string_", GetCapacity__C7CString);
#ifdef SKIP_ASM
unsigned int CString::GetCapacity() const
{
    return Capacity;
}
#endif

INCLUDE_ASM("gamesock/string_", Resize__7CStringUi);
#ifdef SKIP_ASM
void CString::Resize(unsigned int size)
{
    Size = size;
    if (size > GetCapacity()) {
        Data = static_cast<unsigned short*>(libc__realloc(Data, size * sizeof(unsigned short)));
        if (!Data) {
            libc____assert_fail("D:/ssxdvd/ps2/source/gamesock/string_.cpp", 360, "0");
        }
        Capacity = size;
    }
}
#endif

INCLUDE_ASM("gamesock/string_", Valid__C7CString);
#ifdef SKIP_ASM
bool CString::Valid() const
{
    return Data != 0;
}
#endif

INCLUDE_ASM("gamesock/string_", Free__7CString);
#ifdef SKIP_ASM
void CString::Free()
{
    if (Valid()) {
        libc__free(Data);
        Data = 0;
        Size = 0;
    }
}
#endif

INCLUDE_ASM("gamesock/string_", Length__C7CString);
#ifdef SKIP_ASM
unsigned int CString::Length() const
{
    return Size;
}
#endif

INCLUDE_ASM("gamesock/string_", Find__C7CStringRC7CStringPUi);
#ifdef SKIP_ASM
// Finds the first place the other string appears.
bool CString::Find(const CString& other, unsigned int* position) const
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

INCLUDE_ASM("gamesock/string_", FindLast__C7CStringRC7CStringPUi);
#ifdef SKIP_ASM
// Looks for the other string from the end; the position runs on below zero when it isn't there.
bool CString::FindLast(const CString& other, unsigned int* position) const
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

INCLUDE_ASM("gamesock/string_", Match__7CStringRC7CString);
#ifdef SKIP_ASM
// Finds the other string and remembers where it is.
bool CString::Match(const CString& other)
{
    FoundLength = other.Length();
    return Find(other, &FoundPosition);
}
#endif

INCLUDE_ASM("gamesock/string_", BeforeMatch__C7CString);
#ifdef SKIP_ASM
// The text before the last match.
CString CString::BeforeMatch() const
{
    return Left(FoundPosition);
}
#endif

INCLUDE_ASM("gamesock/string_", AfterMatch__C7CString);
#ifdef SKIP_ASM
// The text after the last match.
CString CString::AfterMatch() const
{
    return Mid(FoundPosition + FoundLength);
}
#endif

INCLUDE_ASM("gamesock/string_", Left__C7CStringUi);
#ifdef SKIP_ASM
// The first count characters.
CString CString::Left(unsigned int count) const
{
    if (count >= Length()) {
        return *this;
    }
    CString result;
    result.Resize(count);
    memcpy(result.Data, Data, count * sizeof(unsigned short));
    return result;
}
#endif

INCLUDE_ASM("gamesock/string_", Right__C7CStringUi);
#ifdef SKIP_ASM
// The last count characters.
CString CString::Right(unsigned int count) const
{
    unsigned int length = Length();
    if (count >= length) {
        return *this;
    }
    CString result;
    result.Resize(count);
    memcpy(result.Data, Data + length - count, count * sizeof(unsigned short));
    return result;
}
#endif

INCLUDE_ASM("gamesock/string_", Mid__C7CStringUi);
#ifdef SKIP_ASM
// The text from start on.
CString CString::Mid(unsigned int start) const
{
    return Mid(start, Length() - start);
}
#endif

INCLUDE_ASM("gamesock/string_", Mid__C7CStringUiUi);
#ifdef SKIP_ASM
// Up to count characters from start on.
CString CString::Mid(unsigned int start, unsigned int count) const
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
    result.Resize(count);
    memcpy(result.Data, Data + start, count * sizeof(unsigned short));
    return result;
}
#endif

INCLUDE_ASM("gamesock/string_", Shrink__7CString);
#ifdef SKIP_ASM
// Gives back the memory past the end of the text.
void CString::Shrink()
{
    unsigned int length = Length();
    if (length < GetCapacity()) {
        Data = static_cast<unsigned short*>(libc__realloc(Data, length * sizeof(unsigned short)));
        if (!Data) {
            libc____assert_fail("D:/ssxdvd/ps2/source/gamesock/string_.cpp", 525, "0");
        }
        Capacity = length;
    }
}
#endif

INCLUDE_ASM("gamesock/string_", Trim__7CString);
#ifdef SKIP_ASM
void CString::Trim()
{
    TrimLeft();
    TrimRight();
}
#endif

INCLUDE_ASM("gamesock/string_", TrimLeft__7CString);
#ifdef SKIP_ASM
// Removes the spaces and control characters at the start.
void CString::TrimLeft()
{
    for (unsigned int i = 0; i < Length(); i++) {
        if (Data[i] > ' ') {
            if (i) {
                unsigned int length = Length() - i;
                memmove(Data, Data + i, length * sizeof(unsigned short));
                Resize(length);
            }
            return;
        }
    }
    Resize(0);
}
#endif

INCLUDE_ASM("gamesock/string_", TrimRight__7CString);
#ifdef SKIP_ASM
// Removes the spaces and control characters at the end.
void CString::TrimRight()
{
    for (long i = static_cast<long>(Length()) - 1; i >= 0; i--) {
        unsigned int index = i;
        if (Data[index] > ' ') {
            if (i < static_cast<long>(Length()) - 1) {
                Resize(index + 1);
            }
            return;
        }
    }
    Resize(0);
}
#endif

INCLUDE_ASM("gamesock/string_", Prepend__7CStringRC7CString);
#ifdef SKIP_ASM
// Puts another string in front.
void CString::Prepend(const CString& other)
{
    unsigned int added = other.Length();
    if (added) {
        unsigned int length = Length();
        Resize(added + length);
        memmove(Data + added, Data, length * sizeof(unsigned short));
        memcpy(Data, other.Data, added * sizeof(unsigned short));
    }
}
#endif

INCLUDE_RODATA("gamesock/string_", D_003B8BB8);

INCLUDE_ASM("gamesock/string_", Replace__7CStringRC7CStringT1);
#ifdef SKIP_ASM
// Replaces every str1 with str2 and returns how many there were.
int CString::Replace(const CString& str1, const CString& str2)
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
    while (Find(str1, &position)) {
        count++;
        CString text = Left(position);
        text.Append(str2);
        text.Append(Mid(position + length));
        *this = text;
    }
    return count;
}
#endif

INCLUDE_ASM("gamesock/string_", ToInt__C7CString);
#ifdef SKIP_ASM
int CString::ToInt() const
{
    C8bitBuffer buffer(*this);
    return atoi(buffer.unknownSlot2());
}
#endif

INCLUDE_ASM("gamesock/string_", ToFloat__C7CString);
#ifdef SKIP_ASM
float CString::ToFloat() const
{
    C8bitBuffer buffer(*this);
    return func_002FA210(buffer.unknownSlot2());
}
#endif

INCLUDE_ASM("gamesock/string_", Format__7CStringPCce);
#ifdef SKIP_ASM
// Sets the string from a printf format.
void CString::Format(const char* format, ...)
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
    Shrink();
    delete[] text;
}
#endif

INCLUDE_ASM("gamesock/string_", GetBytes__C7CStringPv);
#ifdef SKIP_ASM
// Copies out the bytes Set stored.
void CString::GetBytes(void* p) const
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

INCLUDE_ASM("gamesock/string_", GetNumBytes__C7CString);
#ifdef SKIP_ASM
// The number of bytes Set stored.
unsigned int CString::GetNumBytes() const
{
    if (!Valid()) {
        return 0;
    }
    return *reinterpret_cast<unsigned int*>(Data);
}
#endif

INCLUDE_RODATA("gamesock/string_", D_003B8BF0);

INCLUDE_ASM("gamesock/string_", Set__7CStringPvUi);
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
        message.Format("Cstring::Set(%d), resizing buffer to %d chars", size, length);
    }
    Resize(length);
    unsigned int* data = reinterpret_cast<unsigned int*>(Data);
    data[0] = size;
    memcpy(data + 1, p, size);
}
#endif

INCLUDE_ASM("gamesock/string_", GetPackedSize__C7CStringi);
#ifdef SKIP_ASM
// The size of the string packed with 8-bit (0) or 16-bit (1) characters.
int CString::GetPackedSize(int type) const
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

INCLUDE_ASM("gamesock/string_", GetPackedSize__7CStringP13tPackedString);
#ifdef SKIP_ASM
// The size of a packed string.
int CString::GetPackedSize(tPackedString* packed)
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

INCLUDE_ASM("gamesock/string_", AllocatePacked__C7CStringi);
#ifdef SKIP_ASM
tPackedString* CString::AllocatePacked(int type) const
{
    tPackedString* packed = static_cast<tPackedString*>(libc__malloc(GetPackedSize(type)));
    if (!packed) {
        libc____assert_fail("D:/ssxdvd/ps2/source/gamesock/string_.cpp", 767, "0");
    }
    return packed;
}
#endif

INCLUDE_ASM("gamesock/string_", FreePacked__7CStringP13tPackedString);
#ifdef SKIP_ASM
void CString::FreePacked(tPackedString* packed)
{
    if (packed) {
        libc__free(packed);
    }
}
#endif

INCLUDE_ASM("gamesock/string_", Pack__C7CStringiP13tPackedString);
#ifdef SKIP_ASM
// Packs the string, into new memory when none is given.
tPackedString* CString::Pack(int type, tPackedString* packed) const
{
    if (!packed) {
        packed = AllocatePacked(type);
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

INCLUDE_ASM("gamesock/string_", Unpack__7CStringP13tPackedString);
#ifdef SKIP_ASM
// Sets the string from a packed one.
void CString::Unpack(tPackedString* packed)
{
    unsigned int length = packed->Length;
    Resize(length);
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

INCLUDE_ASM("gamesock/string_", StartsWith__7CStringRC7CString);
#ifdef SKIP_ASM
// Whether the string starts with the other one.
bool CString::StartsWith(const CString& other)
{
    bool result = false;
    FoundLength = other.Length();
    if (Find(other, &FoundPosition)) {
        result = FoundPosition == 0;
    }
    return result;
}
#endif

INCLUDE_ASM("gamesock/string_", GetLine__7CStringR7CStringb);
#ifdef SKIP_ASM
// 89.2%, see doc/problematic_functions.md
// Moves the first line into line; with skipBlank it trims lines and passes over empty ones.
bool CString::GetLine(CString& line, bool skipBlank)
{
    while (true) {
        if (!Length()) {
            return false;
        }
        if (!Match(CString('\n'))) {
            line = *this;
            Resize(0);
        } else {
            line = BeforeMatch();
            *this = AfterMatch();
        }
        if (!skipBlank) {
            break;
        }
        line.Trim();
        if (line.Length()) {
            break;
        }
    }
    return true;
}
#endif

INCLUDE_ASM("gamesock/string_", func_002B9B08__7CString);
#ifdef SKIP_ASM
// Tidies a decimal number: no plus sign, no spare zeros, a digit before the point.
void CString::func_002B9B08()
{
    Trim();
    if (!Length()) {
        *this = '0';
        return;
    }
    bool hasPoint = Match(CString('.'));
    if (hasPoint) {
        while (Right(1) == '0') {
            Resize(Length() - 1);
        }
    }
    if (Right(1) == '.') {
        hasPoint = false;
        Resize(Length() - 1);
    }
    bool positive = Left(1) != '-';
    if (!positive || Left(1) == '+') {
        *this = Mid(1);
    }
    unsigned int minimum = hasPoint ? 2 : 1;
    while (Length() > minimum && Left(1) == '0') {
        *this = Mid(1);
    }
    if (!(Length() >= 1)) {
        libc____assert_fail("D:/ssxdvd/ps2/source/gamesock/string_.cpp", 918, "this->Length() >= 1");
    }
    if (Data[0] == '.') {
        Prepend(CString('0'));
    }
    if (!positive) {
        Prepend(CString('-'));
    }
    if (!(Length() >= 1)) {
        libc____assert_fail("D:/ssxdvd/ps2/source/gamesock/string_.cpp", 929, "this->Length() >= 1");
    }
}
#endif

INCLUDE_ASM("gamesock/string_", __11C8bitBuffer);
#ifdef SKIP_ASM
C8bitBuffer::C8bitBuffer() : Data(0)
{
}
#endif

INCLUDE_ASM("gamesock/string_", __11C8bitBufferRC7CString);
#ifdef SKIP_ASM
C8bitBuffer::C8bitBuffer(const CString& value) : Data(0)
{
    unknownSlot3(value);
}
#endif

INCLUDE_ASM("gamesock/string_", unknownSlot1__11C8bitBufferUi);
#ifdef SKIP_ASM
void C8bitBuffer::unknownSlot1(unsigned int size)
{
    Data = static_cast<char*>(libc__realloc(Data, size + 1));
}
#endif

INCLUDE_ASM("gamesock/string_", unknownSlot2__11C8bitBuffer);
#ifdef SKIP_ASM
char* C8bitBuffer::unknownSlot2()
{
    return Data;
}
#endif

INCLUDE_ASM("gamesock/string_", _$_11C8bitBuffer);
#ifdef SKIP_ASM
C8bitBuffer::~C8bitBuffer()
{
    if (Data) {
        libc__free(Data);
    }
}
#endif

INCLUDE_ASM("gamesock/string_", unknownSlot3__11C8bitBufferRC7CString);
#ifdef SKIP_ASM
char* C8bitBuffer::unknownSlot3(const CString& value)
{
    unsigned int size = value.Length();
    unknownSlot1(size);
    if (size == 0) {
        Data[0] = 0;
    } else {
        char* out = unknownSlot2();
        value.CopyTo(out, value.Length());
    }
    return unknownSlot2();
}
#endif

INCLUDE_ASM("gamesock/string_", func_002B9F90__11C8bitBuffer);

INCLUDE_RODATA("gamesock/string_", _vt$11C8bitBuffer);

INCLUDE_ASM("gamesock/string_", __tf11C8bitBuffer);
