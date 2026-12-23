#ifndef SOUND_FILEPARSER_H
#define SOUND_FILEPARSER_H

#include "common.h"

// A reader for the sound .INF files (SSX 3's PSP name; cMusicSys reads data/config/music.inf with it). Tricky's has a
// 0x800-byte key buffer where the PSP's has 0x804. Its methods are at 0x2217D8-0x221FD8, between sound/crowdsys and
// sound/monitor; those after 0x221A00 are defined in sound/midisys.cpp, the rest are still asm.
class FileParser {
public:
    FileParser(const char* Filename, int MemType); // not decompiled yet; declared for cMusicSys
    ~FileParser();
    bool FindSection(const char* Section);
    char* GetName();
    char* FindNextSection();
    bool FindPartialSection(const char* name);
    bool SkipSectionNames();
    bool IsEOF();
    bool AssignString(const char* ID, char* Dest);
    bool AssignFloat(const char* key, float* out);
    bool AssignInt(const char* ID, int* Dest);
    int ExpectToken(const char* Token);
    char* GetString();
    int GetInt();
    float GetFloat();
    char GetChar();
    bool SkipSpace();
    bool SkipComment();
    int FindEOL();
    void rewind() { mCursor = mStart; } // back to the start of the file (SSX 3's name)

    /* 0x000 */ int mSize; // the file's length
    /* 0x004 */ char* mStart;
    /* 0x008 */ char* mCursor;
    /* 0x00C */ char mKey[0x800]; // the current key
};

#endif /* SOUND_FILEPARSER_H */
