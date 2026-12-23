#include "common.h"
#include "filesys_internal.h"
#include "realmem.h"
#include "stdio.h"
#include "string.h"
#include "sound/fileparser.h"

INCLUDE_ASM("sound/fileparser", __10FileParserPCci);
#ifdef SKIP_ASM
FileParser::FileParser(const char* Filename, int MemType)
{
    mStart = 0;
    mCursor = 0;
    mSize = FILE_size(Filename);
    if (mSize) {
        mStart = new (Filename, MemType) char[mSize + 1];
        FILE_loadat(Filename, mStart, mSize + 1);
        mCursor = mStart;
        mStart[mSize] = 0;
    }
}
#endif

INCLUDE_ASM("sound/fileparser", _$_10FileParser);
#ifdef SKIP_ASM
FileParser::~FileParser()
{
    delete mStart;
}
#endif

INCLUDE_ASM("sound/fileparser", GetChar__10FileParser);
#ifdef SKIP_ASM
char FileParser::GetChar()
{
    return *mCursor++;
}
#endif

INCLUDE_ASM("sound/fileparser", SkipSpace__10FileParser);
#ifdef SKIP_ASM
// Skips spaces, line ends and comments; true at the end of the file or at a "[" (a section).
bool FileParser::SkipSpace()
{
    while (*mCursor) {
        if (SkipComment() == true) {
            return true;
        }
        char c = *mCursor;
        if (c != ' ' && c != '\t' && c != '\n' && c != '\r') {
            bool section = false;
            if (c == '[') {
                section = true;
            }
            return section;
        }
        GetChar();
    }
    return true;
}
#endif

INCLUDE_ASM("sound/fileparser", SkipComment__10FileParser);
#ifdef SKIP_ASM
// Skips a "#" or ";" comment to the end of its line; true at the end of the file.
bool FileParser::SkipComment()
{
    char c = *mCursor;
    if (c != 0) {
        if (c == '#' || c == ';') {
            if (FindEOL()) {
                return true;
            }
        }
        return false;
    }
    return true;
}
#endif

INCLUDE_ASM("sound/fileparser", SkipSectionNames__10FileParser);
#ifdef SKIP_ASM
bool FileParser::SkipSectionNames()
{
    SkipSpace();
    while (*mCursor == '[') {
        FindNextSection();
        SkipSpace();
    }
    return IsEOF();
}
#endif

INCLUDE_ASM("sound/fileparser", FindEOL__10FileParser);
#ifdef SKIP_ASM
// Moves to the end of the line; true if the file ended first.
int FileParser::FindEOL()
{
    while (*mCursor) {
        char c = *mCursor;
        if (c == '\r' || c == '\n') {
            return 0;
        }
        GetChar();
    }
    return 1;
}
#endif

INCLUDE_ASM("sound/fileparser", FindNextSection__10FileParser);
#ifdef SKIP_ASM
// Moves past the next "[name]" and returns the name (in mKey), or 0.
char* FileParser::FindNextSection()
{
    while (*mCursor) {
        SkipComment();
        if (GetChar() == '[') {
            int i = 0;
            while (*mCursor != ']') {
                mKey[i++] = GetChar();
            }
            if (!ExpectToken("]")) {
                mKey[i] = 0;
                return mKey;
            }
            break;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/fileparser", FindSection__10FileParserPCc);
#ifdef SKIP_ASM
bool FileParser::FindSection(const char* Section)
{
    char* section;
    while (*mCursor && (section = FindNextSection()) != 0) {
        if (stricmp_(section, Section) == 0) {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("sound/fileparser", FindPartialSection__10FileParserPCc);
#ifdef SKIP_ASM
bool FileParser::FindPartialSection(const char* name)
{
    char* section;
    while (*mCursor && (section = FindNextSection()) != 0) {
        if (func_002FD7F0(name, section) == name || func_002FD7F0(section, name) == section) {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("sound/fileparser", GetString__10FileParser);
#ifdef SKIP_ASM
char* FileParser::GetString()
{
    int i = 0;
    SkipSpace();
    ExpectToken("\"");
    while (*mCursor != '"') {
        mKey[i++] = GetChar();
    }
    ExpectToken("\"");
    mKey[i] = 0;
    return mKey;
}
#endif

INCLUDE_ASM("sound/fileparser", GetName__10FileParser);
#ifdef SKIP_ASM
// Reads the next word (up to a space, tab or line end) into mKey.
char* FileParser::GetName()
{
    int i = 0;
    SkipSpace();
    char c = *mCursor;
    if (c != 0 && c != ' ' && c != '\t' && c != '\n' && c != '\r') {
        do {
            mKey[i++] = GetChar();
            c = *mCursor;
        } while (c != 0 && c != ' ' && c != '\t' && c != '\n' && c != '\r');
    }
    mKey[i] = 0;
    return mKey;
}
#endif

INCLUDE_ASM("sound/fileparser", GetFloat__10FileParser);
#ifdef SKIP_ASM
float FileParser::GetFloat()
{
    float value;
    SkipSpace();
    GetName();
    sscanf(mKey, "%f", &value);
    return value;
}
#endif

INCLUDE_ASM("sound/fileparser", GetInt__10FileParser);
#ifdef SKIP_ASM
int FileParser::GetInt()
{
    int value;
    SkipSpace();
    GetName();
    sscanf(mKey, "%d", &value);
    return value;
}
#endif

INCLUDE_ASM("sound/fileparser", ExpectToken__10FileParserPCc);
#ifdef SKIP_ASM
int FileParser::ExpectToken(const char* Token)
{
    int i;
    SkipSpace();
    for (i = 0; *mCursor && Token[i]; i++) {
        if (GetChar() != Token[i]) {
            return 1;
        }
    }
    return Token[i];
}
#endif

INCLUDE_ASM("sound/fileparser", IsEOF__10FileParser);
#ifdef SKIP_ASM
// At the end of the file, or (after any space) of the section.
bool FileParser::IsEOF()
{
    if (mCursor - mStart >= mSize) {
        return true;
    }
    SkipSpace();
    char c = *mCursor;
    return c == 0 || c == '[';
}
#endif

INCLUDE_RODATA("sound/fileparser", D_0039FD58);

INCLUDE_ASM("sound/fileparser", AssignString__10FileParserPCcPc);
#ifdef SKIP_ASM
bool FileParser::AssignString(const char* ID, char* Dest)
{
    if (stricmp_(mKey, ID) != 0) {
        return false;
    }
    if (ExpectToken("=")) {
        return false;
    }
    char* value = GetString();
    if (value) {
        libc__strcpy_newlib_(Dest, value);
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("sound/fileparser", AssignFloat__10FileParserPCcPf);
#ifdef SKIP_ASM
bool FileParser::AssignFloat(const char* key, float* out)
{
    if (stricmp_(mKey, key) != 0) {
        return false;
    }
    if (ExpectToken("=")) {
        return false;
    }
    *out = GetFloat();
    return true;
}
#endif

INCLUDE_ASM("sound/fileparser", AssignInt__10FileParserPCcPi);
#ifdef SKIP_ASM
bool FileParser::AssignInt(const char* ID, int* Dest)
{
    if (stricmp_(mKey, ID) != 0) {
        return false;
    }
    if (ExpectToken("=") == 0) {
        *Dest = GetInt();
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("sound/fileparser", func_00222040__FPv);
#ifdef SKIP_ASM
// Frees a block: back to the game's pool when it lies inside it, otherwise to REAL.
void func_00222040(void* block)
{
    int offset = (int)block - D_00345E48.Start;
    int inPool = offset > 0 && offset < D_00345E48.Size;
    if (inPool) {
        func_0023D420(&D_00345E48, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
