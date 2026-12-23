#include "common.h"

#include "cdvd_internal.h"

#ifdef SKIP_ASM
#include "eekernel.h"
#include "string.h"

int func_002FD260(const char* text);                             // strlen
int func_002FD478(const char* a, const char* b, int length);     // strncmp
extern char D_003BA521[]; // the C library's character classes, from character 0; 2: lower case
#endif

INCLUDE_ASM("realcore/file/ps2/cdvd", CDVD_readsector);
#ifdef SKIP_ASM
// Reads the sector in the state's sector word into the sector buffer and returns the buffer. Retries until the read
// reports no error; after ten failures the disc library is started again.
char* CDVD_readsector(void)
{
    int tries = 10;
    int ok;
    do {
        if (tries == 0) {
            sceCdInit(5);
            sceCdInit(0);
            tries = 10;
            func_002E9660(D_00349D40.MediaMode);
        }
        sceCdDiskReady_old(0);
        ok = sceCdRead(D_00349D50.Read.Sector, 1, D_00349DC0, &D_00349D50.ReadMode);
        sceCdSync(0);
        if (ok) {
            ok = sceCdGetError() == 0;
        }
        if (!ok) {
            tries--;
        }
    } while (!ok);
    return D_00349DC0;
}
#endif

INCLUDE_ASM("realcore/file/ps2/cdvd", func_002C9190);
#ifdef SKIP_ASM
// A hash of a string, last character first (SSX 3's CDVD_hashname has a different one).
unsigned int func_002C9190(const char* name)
{
    unsigned int hash = 0;
    const char* p = name + func_002FD260(name);
    while (p != name) {
        unsigned int high;
        hash = (hash << 4) + *p--;
        high = hash & 0xF0000000;
        if (high) {
            hash = hash ^ (high >> 24) ^ high;
        }
    }
    return hash;
}
#endif

INCLUDE_ASM("realcore/file/ps2/cdvd", CDVD_scandir);
#ifdef SKIP_ASM
// Walks a directory (its first sector and number of sectors), subdirectories included, and adds every file to the table.
void CDVD_scandir(int sector, int sectors)
{
    char name[0x10];
    char saved[0x100];
    char path[0x100];
    int savedSector;
    tCdRecord* record;
    tCdRead* read = &D_00349D50.Read;

    savedSector = read->Sector;
    read->Sector = sector;
    record = reinterpret_cast<tCdRecord*>(CDVD_readsector());
    sectors--;
    // Skip the "." and ".." records.
    record = reinterpret_cast<tCdRecord*>(reinterpret_cast<char*>(record) + record->Length);
    record = reinterpret_cast<tCdRecord*>(reinterpret_cast<char*>(record) + record->Length);
    while (1) {
        if (record->Length == 0) {
            if (sectors != 0) {
                sectors--;
                read->Sector++;
                record = (tCdRecord*)CDVD_readsector();
                continue;
            }
            break;
        }
        if (record->Flags & 2) {
            memcpy(name, record->Name, record->NameLength);
            name[record->NameLength] = '/';
            name[record->NameLength + 1] = 0;
            libc__strcpy_newlib_(saved, D_0034EDC0);
            libc__strcat(D_0034EDC0, name);
            CDVD_scandir(record->Sector, (record->Size + 0x7FF) >> 11);
            CDVD_readsector();
            libc__strcpy_newlib_(D_0034EDC0, saved);
        } else {
            tCdEntry* entry;
            // Drop the ";1" version and a dot with no extension.
            MEM_copy(name, record->Name, record->NameLength - 2);
            name[record->NameLength - 2] = 0;
            if (name[record->NameLength - 3] == '.') {
                name[record->NameLength - 3] = 0;
            }
            entry = (tCdEntry*)(D_00349D50.Table + (D_00349D40.NameLength + 0xC) * D_00349D50.Count);
            libc__strcpy_newlib_(path, D_0034EDC0);
            libc__strcat(path, name);
            entry->Hash = func_002C9190(path);
            entry->Sector = record->Sector;
            entry->Size = record->Size;
            if (D_00349D40.NameLength > 0) {
                libc__strcpy_newlib_(entry->Name, path);
            }
            D_00349D50.Count++;
        }
        record = (tCdRecord*)((char*)record + record->Length);
    }
    read->Sector = savedSector;
}
#endif

INCLUDE_ASM("realcore/file/ps2/cdvd", func_002C9420);
#ifdef SKIP_ASM
// Compares two table entries by name.
int func_002C9420(const void* a, const void* b)
{
    return libc__strcmp(static_cast<const tCdEntry*>(a)->Name, static_cast<const tCdEntry*>(b)->Name);
}
#endif

INCLUDE_ASM("realcore/file/ps2/cdvd", func_002C9440);
#ifdef SKIP_ASM
// Compares a name with a table entry's.
int func_002C9440(const void* name, const void* entry)
{
    return libc__strcmp(static_cast<const char*>(name), static_cast<const tCdEntry*>(entry)->Name);
}
#endif

INCLUDE_ASM("realcore/file/ps2/cdvd", func_002C9460);
#ifdef SKIP_ASM
// Compares two table entries by hash; if two are the same, files have to be looked up by name.
int func_002C9460(const void* a, const void* b)
{
    int difference = static_cast<const tCdEntry*>(a)->Hash - static_cast<const tCdEntry*>(b)->Hash;
    if (difference == 0) {
        D_00349D50.Compare = func_002C9440;
    }
    return difference;
}
#endif

INCLUDE_ASM("realcore/file/ps2/cdvd", func_002C9488);
#ifdef SKIP_ASM
int func_002C9488(const void* a, const void* b)
{
    return *static_cast<const int*>(a) - *static_cast<const int*>(b);
}
#endif

INCLUDE_ASM("realcore/file/ps2/cdvd", CDVD_readcallback);
#ifdef SKIP_ASM
// The disc library's callback: wakes the reader thread when a read is finished.
void CDVD_readcallback(int reason)
{
    if (reason == 1) {
        iSignalSema(D_00349D50.Sema);
    }
}
#endif

INCLUDE_ASM("realcore/file/ps2/cdvd", CDVD_issueread);
#ifdef SKIP_ASM
// Issues the disc read of the current step, into the sector buffer or straight into the destination. Up to three tries;
// if all fail the read is left for CDVD_checkread.
void CDVD_issueread(void)
{
    tCdRead* read = &D_00349D50.Read;
    tCdState* state = &D_00349D50;
    char* buffer;
    int ok;
    int i;

    if (state->Flags & 1) {
        buffer = state->Buffer;
    } else {
        buffer = read->Dest;
    }
    ok = 0;
    for (i = 0; i < 3; i++) {
        if (sceCdRead(read->Sector, read->Sectors, buffer, &D_00349D50.ReadMode) != 0) {
            D_00349D50.Flags |= 2;
            ok = 1;
            break;
        }
    }
    if (!ok) {
        D_00349D50.Flags |= 6;
    }
}

// Plans the next step of a read: whole sectors straight to the destination when it is aligned for DMA, else one
// sector through the buffer (SSX 3's NextStep, cdvd.c:646).
static inline void NextStep(tCdRead* read, int count)
{
    if (count < 0x800) {
        read->Sectors = 1;
        D_00349D50.Flags |= 1;
        read->Chunk = count;
    } else if ((int)read->Dest & 0x3F) {
        read->Sectors = 1;
        D_00349D50.Flags |= 1;
        read->Chunk = 0x800;
    } else {
        D_00349D50.Flags &= ~1;
        read->Chunk = count & ~0x7FF;
        read->Sectors = read->Chunk / 0x800;
    }
}
#endif

INCLUDE_ASM("realcore/file/ps2/cdvd", CDVD_readerthread);
#ifdef SKIP_ASM
// The reader thread: waits for each finished disc command and moves the current read on. Never returns.
void CDVD_readerthread(void*)
{
    tCdRead* read = &D_00349D50.Read;

    while (1) {
        WaitSema(D_00349D50.Sema);
        if (sceCdGetError() != 0) {
            if (D_00349D50.Flags & 2) {
                if (--D_00349D50.Retries > 0) {
                    CDVD_issueread();
                } else {
                    D_00349D50.Flags |= 4;
                }
            }
            continue;
        }
        if (D_00349D50.Flags & 1) {
            D_00349D50.Flags &= ~1;
            D_00349D50.Cached = read->Sector;
            MEM_copy(read->Dest, D_00349D50.Buffer + read->Head, read->Chunk);
        }
        if (read->Remaining > 0) {
            read->Dest += read->Chunk;
            read->Head = 0;
            read->Sector += read->Sectors;
            if (read->Remaining < 0x800) {
                read->Chunk = read->Remaining;
                D_00349D50.Flags |= 1;
                read->Sectors = 1;
            } else if ((int)read->Dest & 0x3F) {
                read->Chunk = 0x800;
                D_00349D50.Flags |= 1;
                read->Sectors = 1;
            } else {
                int bytes = read->Remaining & -0x800;
                D_00349D50.Flags &= ~1;
                read->Sectors = bytes >> 11;
                read->Chunk = bytes;
            }
            read->Remaining -= read->Chunk;
            CDVD_issueread();
        } else if (D_00349D50.Callback) {
            D_00349D50.Flags &= ~2;
            D_00349D50.Callback(1);
        }
    }
}
#endif

INCLUDE_ASM("realcore/file/ps2/cdvd", CDVD_recoverread);
#ifdef SKIP_ASM
// Does a failed read again without the reader thread, waiting twice as long each time round, then wakes the thread.
int CDVD_recoverread(void)
{
    long delay = 0x8000;
    long i;

    do {
        delay <<= 1;
        for (i = 0; i < delay; i++) {
        }
        FlushCache(0);
        func_002E8380(0);
        sceCdInit(5);
        sceCdInit(0);
        sceCdDiskReady_old(0);
        if (sceCdRead(0x10, 1, D_00349D50.Buffer, &D_00349D50.ReadMode) != 0) {
            int error;
            sceCdSync(0);
            error = sceCdGetError();
            FlushCache(0);
            if (error == 0) {
                for (i = 0; i < delay; i++) {
                }
                while (D_00349D50.Read.Sectors != 0) {
                    int busy;
                    sceCdDiskReady_old(0);
                    sceCdRead(D_00349D50.Read.Sector, 1,
                              (D_00349D50.Flags & 1) ? D_00349D50.Buffer : D_00349D50.Read.Dest,
                              &D_00349D50.ReadMode);
                    do {
                        busy = sceCdSync(1);
                        for (i = 0; i < delay; i++) {
                        }
                    } while (busy != 0);
                    if (sceCdGetError() != 0) {
                        break;
                    }
                    D_00349D50.Read.Sector++;
                    D_00349D50.Read.Sectors--;
                    D_00349D50.Read.Dest += 0x800;
                    D_00349D50.Read.Chunk -= 0x800;
                }
            }
        }
    } while (sceCdGetError() != 0);
    func_002E8538(11, D_0034A5C0, 0x800);
    func_002E8380(CDVD_readcallback);
    SignalSema(D_00349D50.Sema);
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/ps2/cdvd", CDVD_checkread);
#ifdef SKIP_ASM
// The synchronous task: does a read that failed (flags 2 and 4) again.
int CDVD_checkread(void)
{
    if ((D_00349D50.Flags & 6) == 6) {
        D_00349D50.Flags &= ~6;
        CDVD_recoverread();
    }
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/ps2/cdvd", CDVD_init);
#ifdef SKIP_ASM
// Starts the disc file system and builds its table of up to count files; returns the number of files, or 0. callback is
// called when a read is finished.
int CDVD_init(int count, char* files, void (*callback)(int success))
{
    ThreadParam thread;
    SemaParam sema;
    unsigned char toc[0x1000];
    int ok = 0;
    int id;
    tCdVolume* volume;
    tCdRecord* record;

    MEM_fill(&D_00349D50, 0, sizeof(D_00349D50));
    MEM_fill(files, 0, (D_00349D40.NameLength + 0xC) * count);
    if (sceCdInit(0) == 0) {
        return 0;
    }
    func_002E9660(D_00349D40.MediaMode);
    sceCdDiskReady_old(0);
    if (func_002E9C48() == 18 || func_002E9C48() == 20) {
        ok = 1;
    }
    if (!ok) {
        return 0;
    }
    sceCdDiskReady_old(0);
    sceCdGetToc(toc);
    D_00349D50.ReadMode.SpindleControl = 1;
    D_00349D50.Read.Sector = 0x10;
    D_00349D50.ReadMode.TryCount = 0;
    D_00349D50.ReadMode.DataPattern = 0;
    FlushCache(0);
    volume = (tCdVolume*)CDVD_readsector();
    D_00349D50.Table = files;
    D_0034EDC0[0] = '/';
    D_0034EDC0[1] = 0;
    if (*D_00349D40.Root != 0) {
        D_00349D50.Read.Sector = volume->Root.Sector;
        for (record = (tCdRecord*)CDVD_readsector(); (char*)record <= D_00349DC0 + 0x800;
             record = (tCdRecord*)((char*)record + record->Length)) {
            if (func_002FD478(record->Name, D_00349D40.Root, record->NameLength) == 0) {
                libc__strcat(D_0034EDC0, D_00349D40.Root);
                libc__strcat(D_0034EDC0, "/");
                CDVD_scandir(record->Sector, (record->Size + 0x7FF) >> 11);
                break;
            }
        }
    } else {
        CDVD_scandir(volume->Root.Sector, (volume->Root.Size + 0x7FF) >> 11);
    }
    if (count < D_00349D50.Count) {
        return 0;
    }
    D_00349D50.Compare = func_002C9488;
    func_002FB5C8(D_00349D50.Table, D_00349D50.Count, D_00349D40.NameLength + 0xC, func_002C9460);
    if (D_00349D50.Compare == func_002C9440) {
        if (D_00349D40.NameLength == 0) {
            func_002E9B98();
            return 0;
        }
        func_002FB5C8(D_00349D50.Table, D_00349D50.Count, D_00349D40.NameLength + 0xC, func_002C9420);
    }
    sema.maxCount = 0x20;
    sema.initCount = 0;
    D_00349D50.Sema = CreateSema(&sema);
    thread.entry = CDVD_readerthread;
    thread.stack = D_0034ADC0;
    thread.stackSize = 0x4000;
    thread.initPriority = 0xC;
    thread.gpReg = &_gp;
    thread.option = 0;
    id = CreateThread(&thread);
    if (id > 0) {
        StartThread(id, 0);
        func_002E8538(11, D_0034A5C0, 0x800);
        func_002E8380(CDVD_readcallback);
        D_00349D50.Callback = callback;
        D_00349D50.Buffer = D_00349DC0;
        SYNCTASK_add(CDVD_checkread, 0, 0);
        return D_00349D50.Count;
    }
    func_002E9B98();
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/ps2/cdvd", CDVD_findfile);
#ifdef SKIP_ASM
// Looks a path up in the file table and gives its entry number, counted from 1. The path is taken in upper case, with
// '/' for a backslash and one leading '/'. Returns 1 when found, else 0 (and entry 0).
int CDVD_findfile(const char* name, unsigned int, int* index)
{
    char path[0x100];
    unsigned int hash;
    const char* from = name;
    char first = *from++;
    char* to = path;
    char* found;

    *to++ = '/';
    if (first != '/') {
        from = name;
    }
    while (*from != 0) {
        if (*from == '\\') {
            *to = '/';
        } else {
            int c = *from;
            int upper = c - 0x20;
            if (!(D_003BA521[c] & 2)) {
                upper = c;
            }
            *to = upper;
        }
        from++;
        to++;
    }
    *to = 0;
    if (D_00349D50.Compare == func_002C9488) {
        hash = func_002C9190(path);
        found = (char*)func_002FA258(&hash, D_00349D50.Table, D_00349D50.Count, D_00349D40.NameLength + 0xC,
                                     D_00349D50.Compare);
    } else {
        found = (char*)func_002FA258(path, D_00349D50.Table, D_00349D50.Count, D_00349D40.NameLength + 0xC,
                                     D_00349D50.Compare);
    }
    if (found == 0) {
        *index = 0;
        return 0;
    }
    *index = (unsigned int)(found - D_00349D50.Table) / (unsigned int)(D_00349D40.NameLength + 0xC) + 1;
    return 1;
}
#endif

INCLUDE_ASM("realcore/file/ps2/cdvd", CDVD_readstep);
#ifdef SKIP_ASM
// 98.0%, see doc/problematic_functions.md
// Starts reading from a file (a table index from 1), taking what it can from the sector already in the buffer.
// Returns the number of bytes the read will give.
int CDVD_readstep(int file, void* data, int offset, int size)
{
    tCdEntry* entry = (tCdEntry*)(D_00349D50.Table + (file - 1) * (D_00349D40.NameLength + 0xC));
    tCdRead* read = &D_00349D50.Read;
    int length;

    if (entry->Size - offset >= size) {
        length = size;
    } else {
        length = entry->Size - offset;
    }
    read->Dest = (char*)data;
    read->Head = offset % 0x800;
    if (read->Head != 0) {
        read->Sectors = 1;
        D_00349D50.Flags |= 1;
        read->Chunk = read->Head + length > 0x800 ? 0x800 - read->Head : length;
    } else {
        NextStep(read, length);
    }
    read->Remaining = length - read->Chunk;
    read->Sector = entry->Sector + offset / 0x800;
    if (read->Sector == D_00349D50.Cached && read->Chunk <= 0x800) {
        MEM_copy(read->Dest, D_00349D50.Buffer + read->Head, read->Chunk);
        if (read->Remaining > 0) {
            read->Head = 0;
            read->Dest += read->Chunk;
            read->Sector++;
            NextStep(read, read->Remaining);
            read->Remaining -= read->Chunk;
        } else {
            if (D_00349D50.Callback) {
                D_00349D50.Flags &= ~2;
                D_00349D50.Callback(1);
            }
            return length;
        }
    }
    D_00349D50.Retries = 3;
    CDVD_issueread();
    return length;
}
#endif

INCLUDE_ASM("realcore/file/ps2/cdvd", CDVD_getentry);
#ifdef SKIP_ASM
// Copies out an entry's name and size; index is from 1. Returns the size.
int CDVD_getentry(int index, char* name, int* size)
{
    int length = D_00349D40.NameLength;
    tCdEntry* entry = (tCdEntry*)(D_00349D50.Table + (index - 1) * (length + 0xC));
    if (name) {
        strncpy(name, entry->Name, length);
    }
    if (size) {
        *size = entry->Size;
    }
    return entry->Size;
}
#endif

INCLUDE_ASM("realcore/file/ps2/cdvd", CDVD_findentry);
#ifdef SKIP_ASM
// Looks a name up and gives its table entry, 0 if it isn't there.
char* CDVD_findentry(const char* name)
{
    int index;
    if (CDVD_findfile(name, 0, &index)) {
        return D_00349D50.Table + (index - 1) * (D_00349D40.NameLength + 0xC);
    }
    return 0;
}
#endif

// The unit's initialised data. It follows the functions: GCC names the static initialiser after the first global
// that a file defines, and retail's is named after a function.
tCdState D_00349D50 = { 0 };
int D_00349D98[10] = { 0 }; // nothing refers to these; the gap before the 64-byte aligned sector buffer
char D_00349DC0[0x800] = { 0 };  // the sector buffer
char D_0034A5C0[0x800] = { 0 };  // the callback thread's stack
char D_0034ADC0[0x4000] = { 0 }; // the reader thread's stack

// The unit's .data, at the end of the file (doc/data_sections.md).
char D_0034EDC0[256] = { 0 };
