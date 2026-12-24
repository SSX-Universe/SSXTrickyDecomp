#include "common.h"
#include "filesys_internal.h"
#include "string.h"

#ifdef SKIP_ASM
// The two formats of a big file's header, by its first bytes. An entry has the member's offset and size, 3 bytes each in
// the first and 4 in the second, and then its name. Descriptive names.
#define BIGTYPE_C0FB 1
#define BIGTYPE_BIGF 2

// A big-endian number of the given width.
static inline unsigned int getm(const void* src, int bytes)
{
    const unsigned char* s = static_cast<const unsigned char*>(src);
    unsigned int value = 0;

    while (bytes--) {
        value = (value << 8) + *s++;
    }
    return value;
}
#endif

INCLUDE_ASM("realcore/file/cmn/locatbig", BIG_typeofheader);
#ifdef SKIP_ASM
// The BIG header type of an archive, or 0 when it isn't one.
int BIG_typeofheader(const void* archive)
{
    int type;

    if (getm(archive, 2) == 0xC0FB) {
        type = BIGTYPE_C0FB;
    } else {
        type = getm(archive, 4) == 0x42494746 ? BIGTYPE_BIGF : 0; // "BIGF"
    }
    return type;
}
#endif

INCLUDE_ASM("realcore/file/cmn/locatbig", BIG_sizeofheader);
#ifdef SKIP_ASM
int BIG_sizeofheader(const void* archive)
{
    const char* header = static_cast<const char*>(archive);
    int size = 0;

    switch (BIG_typeofheader(archive)) {
    case BIGTYPE_C0FB:
        size = getm(header + 2, 2) + 4;
        break;
    case BIGTYPE_BIGF:
        size = getm(header + 12, 4);
        break;
    }
    return size;
}
#endif

INCLUDE_ASM("realcore/file/cmn/locatbig", BIG_locateentryz);
#ifdef SKIP_ASM
// Finds the archive member with this name (or, with a null name, this index) in a BIG header. Stores its offset and
// size and returns its name, or null.
char* BIG_locateentryz(const void* archive, const char* name, int index, int* offset, int* size)
{
    const char* header = static_cast<const char*>(archive);
    int i = 0;
    const char* end = header + BIG_sizeofheader(archive);
    const char* entry;

    switch (BIG_typeofheader(archive)) {
    case BIGTYPE_C0FB:
        entry = header + 6;
        while (entry < end) {
            if ((name == 0 && i == index) || (name != 0 && stricmp_(entry + 6, name) == 0)) {
                if (offset != 0) {
                    *offset = getm(entry, 3);
                }
                if (size != 0) {
                    *size = getm(entry + 3, 3);
                }
                return const_cast<char*>(entry + 6);
            }
            i++;
            entry = entry + libc__strlen(entry + 6) + 7;
        }
        break;
    case BIGTYPE_BIGF:
        entry = header + 16;
        while (entry < end) {
            if ((name == 0 && i == index) || (name != 0 && stricmp_(entry + 8, name) == 0)) {
                if (offset != 0) {
                    *offset = getm(entry, 4);
                }
                if (size != 0) {
                    *size = getm(entry + 4, 4);
                }
                return const_cast<char*>(entry + 8);
            }
            i++;
            entry = entry + libc__strlen(entry + 8) + 9;
        }
        break;
    }
    if (offset != 0) {
        *offset = 0;
    }
    if (size != 0) {
        *size = 0;
    }
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/cmn/locatbig", BIG_locateentry);
#ifdef SKIP_ASM
// The same as BIG_locateentryz.
int BIG_locateentry(void* header, const char* name, int index, int* offset, int* size)
{
    return reinterpret_cast<int>(BIG_locateentryz(header, name, index, offset, size));
}
#endif

INCLUDE_ASM("realcore/file/cmn/locatbig", BIG_locateoffset);
#ifdef SKIP_ASM
// Descriptive name: takes the sizes that the callers of BIG_locateentry have no use for.
int gUnusedEntrySize = 0;

int BIG_locateoffset(const void* archive, const char* name)
{
    int offset = 0;

    if (name != 0) {
        BIG_locateentry(const_cast<void*>(archive), name, 0, &offset, &gUnusedEntrySize);
    }
    return offset;
}
#endif

INCLUDE_ASM("realcore/file/cmn/locatbig", BIG_pointer);
#ifdef SKIP_ASM
// The address of a BIG archive's member number index, or null.
void* BIG_pointer(const void* archive, int index)
{
    int offset;

    if (BIG_locateentry(const_cast<void*>(archive), 0, index, &offset, &gUnusedEntrySize) != 0) {
        return static_cast<char*>(const_cast<void*>(archive)) + offset;
    }
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/cmn/locatbig", BIG_locate);
#ifdef SKIP_ASM
// The address of the named member in a BIG archive, or null.
void* BIG_locate(const void* archive, const char* name)
{
    int offset = BIG_locateoffset(archive, name);
    char* entry = static_cast<char*>(const_cast<void*>(archive)) + offset;

    if (offset == 0) {
        entry = 0;
    }
    return entry;
}
#endif

INCLUDE_ASM("realcore/file/cmn/locatbig", BIG_locatez);
#ifdef SKIP_ASM
// BIG_locate through BIG_locateentryz.
void* BIG_locatez(const void* archive, const char* name)
{
    int offset = 0;
    char* entry = 0;

    if (name != 0) {
        BIG_locateentryz(archive, name, 0, &offset, &gUnusedEntrySize);
        entry = static_cast<char*>(const_cast<void*>(archive)) + offset;
        if (offset == 0) {
            entry = 0;
        }
    }
    return entry;
}
#endif

INCLUDE_ASM("realcore/file/cmn/locatbig", BIG_locatemany);
#ifdef SKIP_ASM
// Locates each member named in a comma-separated list, storing their addresses in order. The list is
// split in place while it's read and restored afterwards.
void BIG_locatemany(const void* archive, char* names, void** addresses)
{
    char* comma;

    do {
        comma = libc__strchr(names, ',');
        if (comma != 0) {
            *comma = 0;
        }
        *addresses++ = BIG_locate(archive, names);
        if (comma != 0) {
            *comma++ = ',';
            names = comma;
        }
    } while (comma != 0);
}
#endif

INCLUDE_ASM("realcore/file/cmn/locatbig", BIG_count);
#ifdef SKIP_ASM
// The number of members in a BIG archive header (0 when it is not one).
int BIG_count(const void* archive)
{
    const char* header = static_cast<const char*>(archive);
    int count = 0;

    switch (BIG_typeofheader(archive)) {
    case BIGTYPE_C0FB:
        count = getm(header + 4, 2);
        break;
    case BIGTYPE_BIGF:
        count = getm(header + 8, 4);
        break;
    }
    return count;
}
#endif

INCLUDE_ASM("realcore/file/cmn/locatbig", BIG_name);
#ifdef SKIP_ASM
// Copies the name of a BIG archive's member number index (through BIG_locateentry) into buffer; an empty string and
// null when there is no such member.
char* BIG_name(const void* archive, int index, char* buffer)
{
    char* name = reinterpret_cast<char*>(BIG_locateentry(const_cast<void*>(archive), 0, index, 0, 0));

    if (name != 0) {
        libc__strcpy_newlib_(buffer, name);
        return buffer;
    }
    *buffer = 0;
    return 0;
}
#endif
