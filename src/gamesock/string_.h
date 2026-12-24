#ifndef GAMESOCK_STRING__H
#define GAMESOCK_STRING__H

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
    // Descriptive name: Returns the characters.
    unsigned short* GetData() const;
    // Descriptive name: Copies the text into an 8-bit buffer, up to a size.
    void CopyTo(char* out, unsigned int size) const;
    bool operator==(char value) const;
    bool operator==(const char* text) const;
    bool operator==(const CString& other) const;
    bool operator!=(char value) const;
    bool operator!=(const char* text) const;
    bool operator!=(const CString& other) const;
    // Descriptive name: Returns how many characters fit without a new allocation.
    unsigned int GetCapacity() const;
    // Descriptive name: Changes the length and allocates more room if needed.
    void Resize(unsigned int size);
    bool Valid() const;
    // Descriptive name: Frees the characters.
    void Free();
    unsigned int Length() const;
    // Descriptive name: Makes a new C8bitBuffer with the text.
    C8bitBuffer* To8bitBuffer() const;
    // Descriptive name: Appends another string.
    CString& Append(const CString& other);
    // Descriptive name: Appends one character.
    CString& Append(char value);
    // Descriptive name: Appends an 8-bit text.
    CString& Append(const char* text);
    // Descriptive name: Finds the first place of another string.
    bool Find(const CString& other, unsigned int* position) const;
    // Descriptive name: Finds the last place of another string.
    bool FindLast(const CString& other, unsigned int* position) const;
    // Descriptive name: Finds another string and remembers where it is.
    bool Match(const CString& other);
    // Descriptive name: Returns the text before the last match.
    CString BeforeMatch() const;
    // Descriptive name: Returns the text after the last match.
    CString AfterMatch() const;
    // Descriptive name: Returns the first characters.
    CString Left(unsigned int count) const;
    // Descriptive name: Returns the last characters.
    CString Right(unsigned int count) const;
    // Descriptive name: Returns the text from a position on.
    CString Mid(unsigned int start) const;
    // Descriptive name: Returns a number of characters from a position on.
    CString Mid(unsigned int start, unsigned int count) const;
    // Descriptive name: Gives back the room that the text doesn't use.
    void Shrink();
    // Descriptive name: Removes white space at both ends.
    void Trim();
    // Descriptive name: Removes white space at the start.
    void TrimLeft();
    // Descriptive name: Removes white space at the end.
    void TrimRight();
    // Descriptive name: Puts another string in front.
    void Prepend(const CString& other);
    // Descriptive name: Replaces every place of one string by another and returns how many there were.
    int Replace(const CString& str1, const CString& str2);
    // Descriptive name: Returns the text as an integer.
    int ToInt() const;
    // Descriptive name: Returns the text as a float.
    float ToFloat() const;
    // Descriptive name: Sets the text from a format string.
    void Format(const char* format, ...);
    // Descriptive name: Copies out the bytes that were stored with their count in front.
    void GetBytes(void* p) const;
    // Descriptive name: Returns the number of stored bytes.
    unsigned int GetNumBytes() const;
    void Set(void* p, unsigned int size);
    // Descriptive name: Returns the size of the packed string that Pack makes.
    int GetPackedSize(int type) const;
    // Descriptive name: Returns the size of a packed string.
    static int GetPackedSize(tPackedString* packed);
    // Descriptive name: Allocates a packed string that is big enough.
    tPackedString* AllocatePacked(int type) const;
    // Descriptive name: Frees a packed string.
    static void FreePacked(tPackedString* packed);
    // Descriptive name: Writes the text into a packed string, allocated if none is given.
    tPackedString* Pack(int type, tPackedString* packed) const;
    // Descriptive name: Sets the text from a packed string.
    void Unpack(tPackedString* packed);
    // Descriptive name: Whether the text starts with another string.
    bool StartsWith(const CString& other);
    // Descriptive name: Takes the first line off the text, on request skipping blank ones.
    bool GetLine(CString& line, bool skipBlank);
    void func_002B9B08();

    /* 0x00 */ unsigned int Size;
    /* 0x04 */ unsigned int Capacity;
    /* 0x08 */ unsigned short* Data;
    /* 0x0C */ unsigned int FoundPosition; // where Match found its text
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
    char* func_002B9F90() { return Data; }

    /* 0x00 */ char* Data;
};

#endif /* GAMESOCK_STRING__H */
