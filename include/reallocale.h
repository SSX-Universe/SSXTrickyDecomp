#ifndef REALLOCALE_H
#define REALLOCALE_H

// EA realcore's locale string files (plain C). The structs are EA's (PSP debug info),
// with the tables that follow them added; the fields are little-endian.
struct LOCALE_HEADER {
    /* 0x00 */ unsigned int chunkid;
    /* 0x04 */ unsigned int chunksize;
    /* 0x08 */ unsigned int flags; // bit 0: has an index
    /* 0x0C */ unsigned short languagecount;
    /* 0x0E */ unsigned short languageid;
    /* 0x10 */ unsigned int LanguageOffsets[1]; // languagecount of them, from the start of the file
};

// One language's chunk.
struct LOCALE_LANGUAGE {
    /* 0x00 */ unsigned int chunkid;
    /* 0x04 */ unsigned int chunksize;
    /* 0x08 */ unsigned int languageid;
    /* 0x0C */ unsigned int stringcount;
    /* 0x10 */ unsigned int StringOffsets[1]; // stringcount of them, from the start of the chunk
};

// The index: one entry a string id, sorted.
struct LOCALE_INDEX {
    /* 0x00 */ unsigned int chunkid;
    /* 0x04 */ unsigned int chunksize;
    /* 0x08 */ unsigned int stringcount;
    /* 0x0C */ unsigned int pad;
};

extern "C" {
// State 0 is the current language id, 1 the number of languages, 2 the current language's string count, 3 whether the
// file has an index.
int LOCALE_getstate(const void* data, unsigned int state);
// Sets the current language id, unless skip is set.
void LOCALE_setstate(unsigned short* dest, int skip, unsigned int value);
int func_002C5070(const unsigned short* key, const unsigned char* bytes);
int getstringidbyindex(unsigned short key, const LOCALE_INDEX* index);
}

#endif
