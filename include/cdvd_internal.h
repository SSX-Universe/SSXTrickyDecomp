#ifndef CDVD_INTERNAL_H
#define CDVD_INTERNAL_H

#include "synctask.h"

// EA realcore's PS2 disc file system: an ISO 9660 directory walk into a hashed, sorted file table, and the reads
// behind the disc file device. Names from SSX 3's realcore/file/ps2/cdvd.c; the layouts are Tricky's,
// and the tCd* type names are descriptive.

#define CDSECTORSIZE 0x800 // descriptive name

// tCdState::Flags. Descriptive names.
#define CDREAD_BUFFERED 1 // this step goes through the sector buffer
#define CDREAD_BUSY 2
#define CDREAD_FAILED 4   // for CDVD_checkread to do again

#define CDRECORD_DIRECTORY 2 // tCdRecord::Flags; descriptive name

// An ISO 9660 directory record. The disc stores each number twice, the low byte first and then the high byte first; the
// second copies are called ...MSB here.
struct tCdRecord {
    /* 0x00 */ unsigned char Length;
    /* 0x01 */ unsigned char ExtendedLength; // of the extended attribute record
    /* 0x02 */ int Sector __attribute__((packed));
    /* 0x06 */ char SectorMSB[4];
    /* 0x0A */ unsigned int Size __attribute__((packed));
    /* 0x0E */ char SizeMSB[4];
    /* 0x12 */ char Date[7];
    /* 0x19 */ unsigned char Flags; // CDRECORD_DIRECTORY
    /* 0x1A */ char UnitSize; // UnitSize, GapSize: of interleaved files
    /* 0x1B */ char GapSize;
    /* 0x1C */ char VolumeNumber[4]; // both copies
    /* 0x20 */ unsigned char NameLength;
    /* 0x21 */ char Name[1];
};

// The primary volume descriptor; only the root directory's record is named.
struct tCdVolume {
    /* 0x00 */ char Unknown00[0x9C]; // see above
    /* 0x9C */ tCdRecord Root;
};

// One entry of the file table: the path's hash, then the path (tCdOptions::NameLength bytes).
struct tCdEntry {
    /* 0x0 */ unsigned int Hash;
    /* 0x4 */ int Sector;
    /* 0x8 */ int Size;
    /* 0xC */ char Name[4];
};

// Descriptive name: the bytes of an entry that keeps so many bytes of the path.
#define CDENTRYSIZE(namelength) ((namelength) + (sizeof(tCdEntry) - sizeof(static_cast<tCdEntry*>(0)->Name)))

struct tCdOptions {
    /* 0x0 */ const char* Root; // the directory the table is built from, "" for the whole disc
    /* 0x4 */ int NameLength;   // the bytes of path kept in each table entry
    /* 0x8 */ int MediaMode; // for sceCdMmode; 0 for no disc
};

struct tCdReadMode {
    /* 0x0 */ unsigned char TryCount;
    /* 0x1 */ unsigned char SpindleControl;
    /* 0x2 */ unsigned char DataPattern;
    /* 0x3 */ unsigned char Unknown3; // nothing uses it
};

// The read in progress.
struct tCdRead {
    /* 0x00 */ int Chunk;     // the bytes of this step
    /* 0x04 */ int Remaining; // the bytes after it
    /* 0x08 */ int Head;      // where the data starts in the sector
    /* 0x0C */ int Sector;
    /* 0x10 */ int Sectors;
    /* 0x14 */ char* Dest;
};

typedef int (*tCdCompare)(const void* a, const void* b);

struct tCdState {
    /* 0x00 */ int Flags; // CDREAD_...
    /* 0x04 */ int Count; // the number of files in the table
    /* 0x08 */ int Unknown08; // nothing uses it
    /* 0x0C */ int Sema;
    /* 0x10 */ int Retries;                 // read retries left
    /* 0x14 */ int Cached;                  // the sector in the sector buffer
    /* 0x18 */ void (*Callback)(int success); // called when a read is finished
    /* 0x1C */ tCdCompare Compare;          // looks a file up: by hash, or by name if two hashes are the same
    /* 0x20 */ tCdReadMode ReadMode;
    /* 0x24 */ tCdRead Read;
    /* 0x3C */ char* Table;
    /* 0x40 */ char* Buffer; // the sector buffer
};

// Descriptive names.
extern tCdOptions cdoptions;
extern tCdState gDiscState;
extern char cdsectorbuffer[CDSECTORSIZE];
extern char cdcallbackstack[0x800]; // the callback thread's stack
extern char cdreaderstack[0x4000];  // the reader thread's stack
extern char cdcurrentpath[];        // the path the directory walk is at

extern "C" {
char* CDVD_readsector(void);
unsigned int CDVD_hashname(const char* name);
void CDVD_scandir(int sector, int sectors);
// Only fi_cmp is SSX 3's name; the other three are descriptive.
int fi_cmpnames(const void* a, const void* b);
int fi_cmpname(const void* name, const void* entry);
int fi_cmp(const void* a, const void* b);
int fi_cmphash(const void* a, const void* b);
void CDVD_readcallback(int reason);
void CDVD_issueread(void);
void CDVD_readerthread(void* arg);
int CDVD_recoverread(void);
int CDVD_checkread(void);
int CDVD_init(int count, char* files, void (*callback)(int success));
int CDVD_findfile(const char* name, unsigned int mode, int* index);
int CDVD_readstep(int file, void* data, int offset, int size);
int CDVD_getentry(int index, char* name, int* size);
char* CDVD_findentry(const char* name);

// The disc library calls used here.
int sceCdInit(int mode);
int sceCdDiskReady_old(int mode);
int sceCdRead(unsigned int sector, unsigned int sectors, void* buffer, tCdReadMode* mode);
int sceCdSync(int mode);
int sceCdGetError(void);
int sceCdGetToc(unsigned char* toc);
#define CD_MEDIA_DVD 2 // descriptive name
int sceCdMmode(int media); // the kind of disc to expect
int sceCdGetDiskType(void);
int sceCdStop(void);
int sceCdInitEeCB(int priority, void* stack, int size);
void (*sceCdCallback(void (*callback)(int reason)))(int);

void* memcpy(void* dest, const void* src, unsigned int size);
void libc__qsort(void* base, unsigned int count, unsigned int size, tCdCompare compare);
void* libc__bsearch(const void* key, const void* base, unsigned int count, unsigned int size,
                    tCdCompare compare);
}

#endif /* CDVD_INTERNAL_H */
