#include "common.h"
#include "filesys_internal.h"
#include "string.h"

#ifdef SKIP_ASM
int func_002FD260(const char* text); // strlen

// A big-endian number of the given width (SSX 3's name).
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
// The BIG header type of data: 1 for the 16-bit-count format, 2 for "BIGF", or 0.
int BIG_typeofheader(const void* data)
{
    int type;

    if (getm(data, 2) == 0xC0FB) {
        type = 1;
    } else {
        type = getm(data, 4) == 0x42494746 ? 2 : 0;
    }
    return type;
}
#endif

INCLUDE_ASM("realcore/file/cmn/locatbig", BIG_sizeofheader);
#ifdef SKIP_ASM
int BIG_sizeofheader(const void* data)
{
    const char* header = static_cast<const char*>(data);
    int size = 0;

    switch (BIG_typeofheader(data)) {
    case 1:
        size = getm(header + 2, 2) + 4;
        break;
    case 2:
        size = getm(header + 12, 4);
        break;
    }
    return size;
}
#endif

INCLUDE_ASM("realcore/file/cmn/locatbig", BIG_locateentryz);
#ifdef SKIP_ASM
// Partial (92.1%, SN compiler): only the registers of the entry pointer and the name differ.
// Finds the archive member with this name (or, with a null name, this index) in a BIG header. Stores its offset and
// size and returns its name, or null.
char* BIG_locateentryz(const void* data, const char* name, int index, int* offset, int* size)
{
    const char* header = static_cast<const char*>(data);
    int i = 0;
    const char* end = header + BIG_sizeofheader(data);
    const char* entry;

    switch (BIG_typeofheader(data)) {
    case 1:
        entry = header + 6;
        while (entry < end) {
            char* entryname = const_cast<char*>(entry) + 6;
            int found;
            if (name == 0) {
                found = i == index;
            } else {
                found = stricmp_(entryname, name) == 0;
            }
            if (found) {
                if (offset != 0) {
                    *offset = getm(entry, 3);
                }
                if (size != 0) {
                    *size = getm(entry + 3, 3);
                }
                return entryname;
            }
            i++;
            entry = entry + func_002FD260(entryname) + 7;
        }
        break;
    case 2:
        entry = header + 16;
        while (entry < end) {
            char* entryname = const_cast<char*>(entry) + 8;
            int found;
            if (name == 0) {
                found = i == index;
            } else {
                found = stricmp_(entryname, name) == 0;
            }
            if (found) {
                if (offset != 0) {
                    *offset = getm(entry, 4);
                }
                if (size != 0) {
                    *size = getm(entry + 4, 4);
                }
                return entryname;
            }
            i++;
            entry = entry + func_002FD260(entryname) + 9;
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
// BIG_locateentryz (SSX 3's BIG_locateentry).
int BIG_locateentry(void* header, const char* name, int index, int* offset, int* size)
{
    return reinterpret_cast<int>(BIG_locateentryz(header, name, index, offset, size));
}
#endif

INCLUDE_ASM("realcore/file/cmn/locatbig", BIG_locateoffset);
#ifdef SKIP_ASM
extern int D_003BB960; // takes the sizes the calls below have no use for

int BIG_locateoffset(const void* data, const char* name)
{
    int offset = 0;

    if (name != 0) {
        BIG_locateentry(const_cast<void*>(data), name, 0, &offset, &D_003BB960);
    }
    return offset;
}
#endif

INCLUDE_ASM("realcore/file/cmn/locatbig", BIG_pointer);
#ifdef SKIP_ASM
// The address of a BIG archive's member number index, or null.
void* BIG_pointer(const void* data, int index)
{
    int offset;

    if (BIG_locateentry(const_cast<void*>(data), 0, index, &offset, &D_003BB960) != 0) {
        return static_cast<char*>(const_cast<void*>(data)) + offset;
    }
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/cmn/locatbig", BIG_locate);
#ifdef SKIP_ASM
// The address of the named member in a BIG archive, or null.
void* BIG_locate(const void* data, const char* name)
{
    int offset = BIG_locateoffset(data, name);
    char* entry = static_cast<char*>(const_cast<void*>(data)) + offset;

    if (offset == 0) {
        entry = 0;
    }
    return entry;
}
#endif

INCLUDE_ASM("realcore/file/cmn/locatbig", BIG_locatez);
#ifdef SKIP_ASM
// BIG_locate through BIG_locateentryz.
void* BIG_locatez(const void* data, const char* name)
{
    int offset = 0;
    char* entry = 0;

    if (name != 0) {
        BIG_locateentryz(data, name, 0, &offset, &D_003BB960);
        entry = static_cast<char*>(const_cast<void*>(data)) + offset;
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
void BIG_locatemany(const void* data, char* names, void** addresses)
{
    char* comma;

    do {
        comma = func_002FCE78(names, ',');
        if (comma != 0) {
            *comma = 0;
        }
        *addresses++ = BIG_locate(data, names);
        if (comma != 0) {
            *comma++ = ',';
            names = comma;
        }
    } while (comma != 0);
}
#endif

INCLUDE_ASM("realcore/file/cmn/locatbig", BIG_count);
#ifdef SKIP_ASM
// The number of members in a BIG archive header (0 when data is not one).
int BIG_count(const void* data)
{
    const char* header = static_cast<const char*>(data);
    int count = 0;

    switch (BIG_typeofheader(data)) {
    case 1:
        count = getm(header + 4, 2);
        break;
    case 2:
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
char* BIG_name(const void* data, int index, char* buffer)
{
    char* name = reinterpret_cast<char*>(BIG_locateentry(const_cast<void*>(data), 0, index, 0, 0));

    if (name != 0) {
        libc__strcpy_newlib_(buffer, name);
        return buffer;
    }
    *buffer = 0;
    return 0;
}
#endif
