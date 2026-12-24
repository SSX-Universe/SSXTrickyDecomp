#include "common.h"

#ifdef SKIP_ASM
#include "cdvd_internal.h"
#include "reallocale.h"


// Descriptive name: a little-endian number of the given width.
static inline unsigned int getLittleEndian(const void* src, int bytes)
{
    const unsigned char* s = static_cast<const unsigned char*>(src);
    int shift = 0;
    unsigned int value = 0;

    while (bytes--) {
        value += *s++ << shift;
        shift += 8;
    }
    return value;
}
#endif

INCLUDE_ASM("realcore/std/cmn/locale", LOCALE_getstate);
#ifdef SKIP_ASM
int LOCALE_getstate(const void* file, unsigned int state)
{
    const LOCALE_HEADER* header = static_cast<const LOCALE_HEADER*>(file);

    switch (state) {
    case LOCALESTATE_LANGUAGE:
        return getLittleEndian(&header->languageid, 2);
    case LOCALESTATE_LANGUAGECOUNT:
        return getLittleEndian(&header->languagecount, 2);
    case LOCALESTATE_STRINGCOUNT: {
        const LOCALE_LANGUAGE* language = reinterpret_cast<const LOCALE_LANGUAGE*>(
            static_cast<const char*>(file) + getLittleEndian(&header->LanguageOffsets[header->languageid], 4));
        return getLittleEndian(&language->stringcount, 4);
    }
    case LOCALESTATE_HASINDEX:
        return getLittleEndian(&header->flags, 4) & LOCALEF_INDEX;
    }
    return 0;
}
#endif

INCLUDE_ASM("realcore/std/cmn/locale", LOCALE_setstate);
#ifdef SKIP_ASM
// Sets LOCALE_HEADER::languageid, unless skip is set. The loop writes the same two bytes once more, the low one first, as the
// file has them.
void LOCALE_setstate(LOCALE_HEADER* header, int skip, unsigned int languageid)
{
    if (!skip) {
        header->languageid = languageid;
        unsigned char* bytes = reinterpret_cast<unsigned char*>(&header->languageid);
        for (int i = 2; i != 0; i--) {
            *bytes++ = languageid;
            languageid >>= 8;
        }
    }
}
#endif

INCLUDE_ASM("realcore/std/cmn/locale", compare);
#ifdef SKIP_ASM
// bsearch's comparator for the index: the 16-bit key minus the entry's id.
int compare(const unsigned short* key, const unsigned char* bytes)
{
    return *key - static_cast<unsigned short>(getLittleEndian(bytes, 2));
}
#endif

INCLUDE_ASM("realcore/std/cmn/locale", getstringidbyindex);
#ifdef SKIP_ASM
// Looks a string id up in a file's index: 4-byte entries after its header, sorted by id. Returns the
// entry's second halfword (the string number), or -1 when the id isn't there.
int getstringidbyindex(unsigned short key, const LOCALE_INDEX* index)
{
    const void* found = libc__bsearch(&key, index + 1, getLittleEndian(&index->stringcount, 4), 4,
                                      reinterpret_cast<tCdCompare>(compare));
    if (found) {
        return getLittleEndian(static_cast<const unsigned char*>(found) + 2, 2);
    }
    return -1;
}
#endif

INCLUDE_ASM("realcore/std/cmn/locale", LOCALE_getstr);
#ifdef SKIP_ASM
// Descriptive name: a language's string by its number, 0 if it has no such string.
static inline const unsigned short* getstring(const LOCALE_LANGUAGE* language, int id)
{
    if (id >= 0 && static_cast<unsigned int>(id) < getLittleEndian(&language->stringcount, 4)) {
        return reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(language) +
                                                       getLittleEndian(&language->StringOffsets[id], 4));
    }
    return 0;
}

// The string of an id in the current language, or 0 when it is out of range. A file with an
// index maps the id through it first.
const unsigned short* LOCALE_getstr(const void* file, int id)
{
    const LOCALE_HEADER* header = static_cast<const LOCALE_HEADER*>(file);

    if (getLittleEndian(&header->flags, 4) & LOCALEF_INDEX) {
        id = getstringidbyindex(
            id, reinterpret_cast<const LOCALE_INDEX*>(static_cast<const char*>(file) + getLittleEndian(&header->chunksize, 4)));
    }
    const LOCALE_LANGUAGE* language = reinterpret_cast<const LOCALE_LANGUAGE*>(
        static_cast<const char*>(file) + getLittleEndian(&header->LanguageOffsets[getLittleEndian(&header->languageid, 2)], 4));
    return getstring(language, id);
}
#endif
