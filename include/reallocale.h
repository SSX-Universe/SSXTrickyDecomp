#ifndef REALLOCALE_H
#define REALLOCALE_H

// EA realcore's locale string files (plain C). The structs are EA's (PSP debug info), with the tables that follow them
// added; the fields are little-endian.
#define LOCALEF_INDEX 1 // LOCALE_HEADER::flags: the ids go through an index; descriptive name

struct LOCALE_HEADER {
    /* 0x00 */ unsigned int chunkid;
    /* 0x04 */ unsigned int chunksize;
    /* 0x08 */ unsigned int flags; // LOCALEF_INDEX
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
// What LOCALE_getstate returns. Descriptive names.
#define LOCALESTATE_LANGUAGE 0      // the current language's id
#define LOCALESTATE_LANGUAGECOUNT 1
#define LOCALESTATE_STRINGCOUNT 2   // the current language's
#define LOCALESTATE_HASINDEX 3

int LOCALE_getstate(const void* data, unsigned int state);
// Sets the current language id, unless skip is set.
void LOCALE_setstate(LOCALE_HEADER* header, int skip, unsigned int languageid);
// The string of an id in the current language, 0 when it is out of range.
const unsigned short* LOCALE_getstr(const void* data, int id);
int compare(const unsigned short* key, const unsigned char* bytes);
int getstringidbyindex(unsigned short key, const LOCALE_INDEX* index);
}

#endif
