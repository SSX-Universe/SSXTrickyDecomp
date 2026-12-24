#include "common.h"

#include "cdvd_internal.h"

#ifdef SKIP_ASM
#include "eekernel.h"
#include "string.h"

extern char D_003BA521[]; // the C library's character classes, from character 0; 2: lower case

// The two disc types that sceCdGetDiskType gives for PS2 games. Descriptive names.
#define PS2CD 18
#define PS2DVD 20

tCdOptions cdoptions = { "", 0x100, 0 };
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
            sceCdMmode(cdoptions.MediaMode);
        }
        sceCdDiskReady_old(0);
        ok = sceCdRead(gDiscState.Read.Sector, 1, cdsectorbuffer, &gDiscState.ReadMode);
        sceCdSync(0);
        if (ok) {
            ok = sceCdGetError() == 0;
        }
        if (!ok) {
            tries--;
        }
    } while (!ok);
    return cdsectorbuffer;
}
#endif

INCLUDE_ASM("realcore/file/ps2/cdvd", CDVD_hashname);
#ifdef SKIP_ASM
// A hash of a string, last character first.
unsigned int CDVD_hashname(const char* name)
{
    unsigned int hash = 0;
    const char* p = name + libc__strlen(name);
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
    tCdRead* read = &gDiscState.Read;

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
                record = reinterpret_cast<tCdRecord*>(CDVD_readsector());
                continue;
            }
            break;
        }
        if (record->Flags & 2) {
            memcpy(name, record->Name, record->NameLength);
            name[record->NameLength] = '/';
            name[record->NameLength + 1] = 0;
            libc__strcpy_newlib_(saved, cdcurrentpath);
            libc__strcat(cdcurrentpath, name);
            CDVD_scandir(record->Sector, (record->Size + CDSECTORSIZE - 1) / CDSECTORSIZE);
            CDVD_readsector();
            libc__strcpy_newlib_(cdcurrentpath, saved);
        } else {
            tCdEntry* entry;
            // Drop the ";1" version and a dot with no extension.
            MEM_copy(name, record->Name, record->NameLength - 2);
            name[record->NameLength - 2] = 0;
            if (name[record->NameLength - 3] == '.') {
                name[record->NameLength - 3] = 0;
            }
            entry = reinterpret_cast<tCdEntry*>(gDiscState.Table + CDENTRYSIZE(cdoptions.NameLength) * gDiscState.Count);
            libc__strcpy_newlib_(path, cdcurrentpath);
            libc__strcat(path, name);
            entry->Hash = CDVD_hashname(path);
            entry->Sector = record->Sector;
            entry->Size = record->Size;
            if (cdoptions.NameLength > 0) {
                libc__strcpy_newlib_(entry->Name, path);
            }
            gDiscState.Count++;
        }
        record = reinterpret_cast<tCdRecord*>(reinterpret_cast<char*>(record) + record->Length);
    }
    read->Sector = savedSector;
}
#endif

INCLUDE_ASM("realcore/file/ps2/cdvd", fi_cmpnames);
#ifdef SKIP_ASM
// Compares two table entries by name.
int fi_cmpnames(const void* a, const void* b)
{
    return libc__strcmp(static_cast<const tCdEntry*>(a)->Name, static_cast<const tCdEntry*>(b)->Name);
}
#endif

INCLUDE_ASM("realcore/file/ps2/cdvd", fi_cmpname);
#ifdef SKIP_ASM
// Compares a name with a table entry's.
int fi_cmpname(const void* name, const void* entry)
{
    return libc__strcmp(static_cast<const char*>(name), static_cast<const tCdEntry*>(entry)->Name);
}
#endif

INCLUDE_ASM("realcore/file/ps2/cdvd", fi_cmp);
#ifdef SKIP_ASM
// Compares two table entries by hash; if two are the same, files have to be looked up by name.
int fi_cmp(const void* a, const void* b)
{
    int difference = static_cast<const tCdEntry*>(a)->Hash - static_cast<const tCdEntry*>(b)->Hash;
    if (difference == 0) {
        gDiscState.Compare = fi_cmpname;
    }
    return difference;
}
#endif

INCLUDE_ASM("realcore/file/ps2/cdvd", fi_cmphash);
#ifdef SKIP_ASM
// Compares two table entries, or a hash and an entry, by hash.
int fi_cmphash(const void* a, const void* b)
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
        iSignalSema(gDiscState.Sema);
    }
}
#endif

INCLUDE_ASM("realcore/file/ps2/cdvd", CDVD_issueread);
#ifdef SKIP_ASM
// Issues the disc read of the current step, into the sector buffer or straight into the destination. Up to three tries;
// if all fail the read is left for CDVD_checkread.
void CDVD_issueread(void)
{
    tCdRead* read = &gDiscState.Read;
    tCdState* state = &gDiscState;
    char* buffer;
    int ok;
    int i;

    if (state->Flags & CDREAD_BUFFERED) {
        buffer = state->Buffer;
    } else {
        buffer = read->Dest;
    }
    ok = 0;
    for (i = 0; i < 3; i++) {
        if (sceCdRead(read->Sector, read->Sectors, buffer, &gDiscState.ReadMode) != 0) {
            gDiscState.Flags |= CDREAD_BUSY;
            ok = 1;
            break;
        }
    }
    if (!ok) {
        gDiscState.Flags |= CDREAD_BUSY | CDREAD_FAILED;
    }
}

// Plans the next step of a read: whole sectors straight to the destination when it is aligned for DMA, else one
// sector through the buffer.
static inline void NextStep(tCdRead* read, int count)
{
    if (count < CDSECTORSIZE) {
        read->Sectors = 1;
        gDiscState.Flags |= CDREAD_BUFFERED;
        read->Chunk = count;
    } else if (reinterpret_cast<int>(read->Dest) & 63) {
        read->Sectors = 1;
        gDiscState.Flags |= CDREAD_BUFFERED;
        read->Chunk = CDSECTORSIZE;
    } else {
        gDiscState.Flags &= ~CDREAD_BUFFERED;
        read->Chunk = count & ~(CDSECTORSIZE - 1);
        read->Sectors = read->Chunk / CDSECTORSIZE;
    }
}
#endif

INCLUDE_ASM("realcore/file/ps2/cdvd", CDVD_readerthread);
#ifdef SKIP_ASM
// The reader thread: waits for each finished disc command and moves the current read on. Never returns.
void CDVD_readerthread(void*)
{
    tCdRead* read = &gDiscState.Read;

    while (1) {
        WaitSema(gDiscState.Sema);
        if (sceCdGetError() != 0) {
            if (gDiscState.Flags & CDREAD_BUSY) {
                if (--gDiscState.Retries > 0) {
                    CDVD_issueread();
                } else {
                    gDiscState.Flags |= CDREAD_FAILED;
                }
            }
            continue;
        }
        if (gDiscState.Flags & CDREAD_BUFFERED) {
            gDiscState.Flags &= ~CDREAD_BUFFERED;
            gDiscState.Cached = read->Sector;
            MEM_copy(read->Dest, gDiscState.Buffer + read->Head, read->Chunk);
        }
        if (read->Remaining > 0) {
            read->Dest += read->Chunk;
            read->Head = 0;
            read->Sector += read->Sectors;
            if (read->Remaining < CDSECTORSIZE) {
                read->Chunk = read->Remaining;
                gDiscState.Flags |= CDREAD_BUFFERED;
                read->Sectors = 1;
            } else if (reinterpret_cast<int>(read->Dest) & 63) {
                read->Chunk = CDSECTORSIZE;
                gDiscState.Flags |= CDREAD_BUFFERED;
                read->Sectors = 1;
            } else {
                int bytes = read->Remaining & -CDSECTORSIZE;
                gDiscState.Flags &= ~CDREAD_BUFFERED;
                read->Sectors = bytes >> 11;
                read->Chunk = bytes;
            }
            read->Remaining -= read->Chunk;
            CDVD_issueread();
        } else if (gDiscState.Callback) {
            gDiscState.Flags &= ~CDREAD_BUSY;
            gDiscState.Callback(1);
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
        sceCdCallback(0);
        sceCdInit(5);
        sceCdInit(0);
        sceCdDiskReady_old(0);
        if (sceCdRead(16, 1, gDiscState.Buffer, &gDiscState.ReadMode) != 0) {
            int error;
            sceCdSync(0);
            error = sceCdGetError();
            FlushCache(0);
            if (error == 0) {
                for (i = 0; i < delay; i++) {
                }
                while (gDiscState.Read.Sectors != 0) {
                    int busy;
                    sceCdDiskReady_old(0);
                    sceCdRead(gDiscState.Read.Sector, 1,
                              (gDiscState.Flags & CDREAD_BUFFERED) ? gDiscState.Buffer : gDiscState.Read.Dest,
                              &gDiscState.ReadMode);
                    do {
                        busy = sceCdSync(1);
                        for (i = 0; i < delay; i++) {
                        }
                    } while (busy != 0);
                    if (sceCdGetError() != 0) {
                        break;
                    }
                    gDiscState.Read.Sector++;
                    gDiscState.Read.Sectors--;
                    gDiscState.Read.Dest += CDSECTORSIZE;
                    gDiscState.Read.Chunk -= CDSECTORSIZE;
                }
            }
        }
    } while (sceCdGetError() != 0);
    sceCdInitEeCB(11, cdcallbackstack, sizeof(cdcallbackstack));
    sceCdCallback(CDVD_readcallback);
    SignalSema(gDiscState.Sema);
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/ps2/cdvd", CDVD_checkread);
#ifdef SKIP_ASM
// The synchronous task: does a read that failed (flags 2 and 4) again.
int CDVD_checkread(void)
{
    if ((gDiscState.Flags & (CDREAD_BUSY | CDREAD_FAILED)) == (CDREAD_BUSY | CDREAD_FAILED)) {
        gDiscState.Flags &= ~(CDREAD_BUSY | CDREAD_FAILED);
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

    MEM_fill(&gDiscState, 0, sizeof(gDiscState));
    MEM_fill(files, 0, CDENTRYSIZE(cdoptions.NameLength) * count);
    if (sceCdInit(0) == 0) {
        return 0;
    }
    sceCdMmode(cdoptions.MediaMode);
    sceCdDiskReady_old(0);
    if (sceCdGetDiskType() == PS2CD || sceCdGetDiskType() == PS2DVD) {
        ok = 1;
    }
    if (!ok) {
        return 0;
    }
    sceCdDiskReady_old(0);
    sceCdGetToc(toc);
    gDiscState.ReadMode.SpindleControl = 1;
    gDiscState.Read.Sector = 16; // the volume descriptor
    gDiscState.ReadMode.TryCount = 0;
    gDiscState.ReadMode.DataPattern = 0;
    FlushCache(0);
    volume = reinterpret_cast<tCdVolume*>(CDVD_readsector());
    gDiscState.Table = files;
    cdcurrentpath[0] = '/';
    cdcurrentpath[1] = 0;
    if (*cdoptions.Root != 0) {
        gDiscState.Read.Sector = volume->Root.Sector;
        for (record = reinterpret_cast<tCdRecord*>(CDVD_readsector());
             reinterpret_cast<char*>(record) <= cdsectorbuffer + CDSECTORSIZE;
             record = reinterpret_cast<tCdRecord*>(reinterpret_cast<char*>(record) + record->Length)) {
            if (libc__strncmp(record->Name, cdoptions.Root, record->NameLength) == 0) {
                libc__strcat(cdcurrentpath, cdoptions.Root);
                libc__strcat(cdcurrentpath, "/");
                CDVD_scandir(record->Sector, (record->Size + CDSECTORSIZE - 1) / CDSECTORSIZE);
                break;
            }
        }
    } else {
        CDVD_scandir(volume->Root.Sector, (volume->Root.Size + CDSECTORSIZE - 1) / CDSECTORSIZE);
    }
    if (count < gDiscState.Count) {
        return 0;
    }
    gDiscState.Compare = fi_cmphash;
    libc__qsort(gDiscState.Table, gDiscState.Count, CDENTRYSIZE(cdoptions.NameLength), fi_cmp);
    if (gDiscState.Compare == fi_cmpname) {
        if (cdoptions.NameLength == 0) {
            sceCdStop();
            return 0;
        }
        libc__qsort(gDiscState.Table, gDiscState.Count, CDENTRYSIZE(cdoptions.NameLength), fi_cmpnames);
    }
    sema.maxCount = 32;
    sema.initCount = 0;
    gDiscState.Sema = CreateSema(&sema);
    thread.entry = CDVD_readerthread;
    thread.stack = cdreaderstack;
    thread.stackSize = sizeof(cdreaderstack);
    thread.initPriority = 12;
    thread.gpReg = &_gp;
    thread.option = 0;
    id = CreateThread(&thread);
    if (id > 0) {
        StartThread(id, 0);
        sceCdInitEeCB(11, cdcallbackstack, sizeof(cdcallbackstack));
        sceCdCallback(CDVD_readcallback);
        gDiscState.Callback = callback;
        gDiscState.Buffer = cdsectorbuffer;
        SYNCTASK_add(CDVD_checkread, 0, 0);
        return gDiscState.Count;
    }
    sceCdStop();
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
            int upper = c - ('a' - 'A');
            if (!(D_003BA521[c] & 2)) {
                upper = c;
            }
            *to = upper;
        }
        from++;
        to++;
    }
    *to = 0;
    if (gDiscState.Compare == fi_cmphash) {
        hash = CDVD_hashname(path);
        found = static_cast<char*>(libc__bsearch(&hash, gDiscState.Table, gDiscState.Count,
                                                  CDENTRYSIZE(cdoptions.NameLength), gDiscState.Compare));
    } else {
        found = static_cast<char*>(libc__bsearch(path, gDiscState.Table, gDiscState.Count,
                                                  CDENTRYSIZE(cdoptions.NameLength), gDiscState.Compare));
    }
    if (found == 0) {
        *index = 0;
        return 0;
    }
    *index = (unsigned int)(found - gDiscState.Table) / (unsigned int)CDENTRYSIZE(cdoptions.NameLength) + 1;
    return 1;
}
#endif

INCLUDE_ASM("realcore/file/ps2/cdvd", CDVD_readstep);
#ifdef SKIP_ASM
// Starts reading from a file (a table index from 1), taking what it can from the sector already in the buffer.
// Returns the number of bytes the read will give.
int CDVD_readstep(int file, void* data, int offset, int size)
{
    tCdEntry* entry = reinterpret_cast<tCdEntry*>(gDiscState.Table + (file - 1) * CDENTRYSIZE(cdoptions.NameLength));
    tCdRead* read = &gDiscState.Read;
    int length;

    if (entry->Size - offset >= size) {
        length = size;
    } else {
        length = entry->Size - offset;
    }
    read->Dest = static_cast<char*>(data);
    read->Head = offset % CDSECTORSIZE;
    if (read->Head != 0) {
        read->Sectors = 1;
        gDiscState.Flags |= CDREAD_BUFFERED;
        read->Chunk = read->Head + length > CDSECTORSIZE ? CDSECTORSIZE - read->Head : length;
    } else {
        NextStep(read, length);
    }
    read->Remaining = length - read->Chunk;
    read->Sector = entry->Sector + offset / CDSECTORSIZE;
    if (read->Sector == gDiscState.Cached && read->Chunk <= CDSECTORSIZE) {
        MEM_copy(read->Dest, gDiscState.Buffer + read->Head, read->Chunk);
        if (read->Remaining > 0) {
            read->Head = 0;
            read->Dest += read->Chunk;
            read->Sector++;
            NextStep(read, read->Remaining);
            read->Remaining -= read->Chunk;
        } else {
            if (gDiscState.Callback) {
                gDiscState.Flags &= ~CDREAD_BUSY;
                gDiscState.Callback(1);
            }
            return length;
        }
    }
    gDiscState.Retries = 3;
    CDVD_issueread();
    return length;
}
#endif

INCLUDE_ASM("realcore/file/ps2/cdvd", CDVD_getentry);
#ifdef SKIP_ASM
// Copies out an entry's name and size; index is from 1. Returns the size.
int CDVD_getentry(int index, char* name, int* size)
{
    int length = cdoptions.NameLength;
    tCdEntry* entry = reinterpret_cast<tCdEntry*>(gDiscState.Table + (index - 1) * CDENTRYSIZE(length));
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
        return gDiscState.Table + (index - 1) * CDENTRYSIZE(cdoptions.NameLength);
    }
    return 0;
}
#endif

// The unit's initialised data. It follows the functions: GCC names the static initialiser after the first global
// that a file defines, and retail's is named after a function.
tCdState gDiscState = { 0 };
int D_00349D98[10] = { 0 }; // nothing refers to these; the gap before the 64-byte aligned sector buffer
char cdsectorbuffer[CDSECTORSIZE] = { 0 };
char cdcallbackstack[0x800] = { 0 };
char cdreaderstack[0x4000] = { 0 };

// The unit's .data, at the end of the file (doc/data_sections.md).
char cdcurrentpath[256] = { 0 };
