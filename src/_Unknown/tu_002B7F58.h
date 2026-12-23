#ifndef UNKNOWN_TU_002B7F58_H
#define UNKNOWN_TU_002B7F58_H

// The gamesock library's strings (its string_.cpp).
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

#endif /* UNKNOWN_TU_002B7F58_H */
