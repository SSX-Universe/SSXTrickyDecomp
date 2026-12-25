#ifndef GAMESOCK_STRING__H
#define GAMESOCK_STRING__H

// The gamesock library's strings (its string_.cpp).
class C8bitBuffer;

// tPackedString::Type. Descriptive names.
#define PACKED_8BIT 0
#define PACKED_16BIT 1

// A string packed into bytes. Descriptive name.
struct tPackedString {
    /* 0x00 */ unsigned char Type; // PACKED_...
    /* 0x01 */ unsigned int Length __attribute__((packed));
    /* 0x05 */ unsigned char Text[1];
};

#define PACKEDHEADERSIZE 5 // of the members before the text; descriptive name

// Descriptive names, of the class and its functions; Set is EA's, and so are the parameters psz, pwsz, p, str1 and str2.
class CString {
public:
    CString();
    CString(char character);
    CString(const char* psz);
    CString(const CString& other);
    CString(const char* psz, unsigned int size);
    CString(const unsigned short* pwsz, unsigned int size);
    CString(int number);
    ~CString();
    CString& operator=(const char* psz);
    CString& operator=(const CString& other);
    CString& operator=(char character);
    // Returns the characters.
    unsigned short* GetData() const;
    // Copies the text into an 8-bit buffer, up to a size.
    void CopyTo(char* out, unsigned int size) const;
    bool operator==(char character) const;
    bool operator==(const char* psz) const;
    bool operator==(const CString& other) const;
    bool operator!=(char character) const;
    bool operator!=(const char* text) const;
    bool operator!=(const CString& other) const;
    // Returns how many characters fit without a new allocation.
    unsigned int GetCapacity() const;
    // Changes the length and allocates more room if needed.
    void Resize(unsigned int size);
    bool Valid() const;
    // Frees the characters.
    void Free();
    unsigned int Length() const;
    // Makes a new C8bitBuffer with the text.
    C8bitBuffer* To8bitBuffer() const;
    // Appends another string.
    CString& Append(const CString& other);
    // Appends one character.
    CString& Append(char character);
    // Appends an 8-bit text.
    CString& Append(const char* text);
    // Finds the first place of another string.
    bool Find(const CString& other, unsigned int* position) const;
    // Finds the last place of another string.
    bool FindLast(const CString& other, unsigned int* position) const;
    // Finds another string and remembers where it is.
    bool Match(const CString& other);
    // Returns the text before the last match.
    CString BeforeMatch() const;
    // Returns the text after the last match.
    CString AfterMatch() const;
    // Returns the first characters.
    CString Left(unsigned int count) const;
    // Returns the last characters.
    CString Right(unsigned int count) const;
    // Returns the text from a position on.
    CString Mid(unsigned int start) const;
    // Returns a number of characters from a position on.
    CString Mid(unsigned int start, unsigned int count) const;
    // Gives back the room that the text doesn't use.
    void Shrink();
    // Removes white space at both ends.
    void Trim();
    // Removes white space at the start.
    void TrimLeft();
    // Removes white space at the end.
    void TrimRight();
    // Puts another string in front.
    void Prepend(const CString& other);
    // Replaces every place of one string by another and returns how many there were.
    int Replace(const CString& str1, const CString& str2);
    // Returns the text as an integer.
    int ToInt() const;
    // Returns the text as a float.
    float ToFloat() const;
    // Sets the text from a format string.
    void Format(const char* psz, ...);
    // Copies out the bytes that were stored with their count in front.
    void GetBytes(void* p) const;
    // Returns the number of stored bytes.
    unsigned int GetNumBytes() const;
    // Keeps size bytes of any data, after their count.
    void Set(void* p, unsigned int size);
    // Returns the size of the packed string that Pack makes.
    int GetPackedSize(int type) const;
    // Returns the size of a packed string.
    static int GetPackedSize(tPackedString* packed);
    // Allocates a packed string that is big enough.
    tPackedString* AllocatePacked(int type) const;
    // Frees a packed string.
    static void FreePacked(tPackedString* packed);
    // Writes the text into a packed string, allocated if none is given.
    tPackedString* Pack(int type, tPackedString* packed) const;
    // Sets the text from a packed string.
    void Unpack(tPackedString* packed);
    // Whether the text starts with another string.
    bool StartsWith(const CString& other);
    // Takes the first line off the text, on request skipping blank ones.
    bool GetLine(CString& line, bool skipBlank);
    // Tidies a decimal number: no plus sign, no spare zeros, a digit before the point.
    void TidyNumber();

    /* 0x00 */ unsigned int Size;
    /* 0x04 */ unsigned int Capacity;
    /* 0x08 */ unsigned short* Data;
    /* 0x0C */ unsigned int FoundPosition; // where Match found its text
    /* 0x10 */ unsigned int FoundLength;
};

// A string's text as 8-bit characters. Descriptive names.
class C8bitBuffer {
public:
    C8bitBuffer();
    C8bitBuffer(const CString& string);
    virtual ~C8bitBuffer();
    virtual void Resize(unsigned int size);
    virtual char* GetText();
    virtual char* Set(const CString& string);
    char* GetData() { return Data; }

    /* 0x00 */ char* Data;
};

#endif /* GAMESOCK_STRING__H */
