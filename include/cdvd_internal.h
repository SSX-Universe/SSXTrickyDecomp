#ifndef CDVD_INTERNAL_H
#define CDVD_INTERNAL_H

#include "synctask.h"

// EA realcore's PS2 disc file system: an ISO 9660 directory walk into a hashed, sorted file table, and the reads
// behind the disc file device. Names from SSX 3's realcore/file/ps2/cdvd.c; the layouts are Tricky's,
// and the tCd* type names are descriptive.

// An ISO 9660 directory record.
struct tCdRecord {
    /* 0x00 */ unsigned char Length;
    /* 0x01 */ char Unknown01;
    /* 0x02 */ int Sector __attribute__((packed));
    /* 0x06 */ char Unknown06[4];
    /* 0x0A */ unsigned int Size __attribute__((packed));
    /* 0x0E */ char Unknown0E[0xB];
    /* 0x19 */ unsigned char Flags; // 2: a directory
    /* 0x1A */ char Unknown1A[6];
    /* 0x20 */ unsigned char NameLength;
    /* 0x21 */ char Name[1];
};

// The primary volume descriptor; only the root directory's record is named.
struct tCdVolume {
    /* 0x00 */ char Unknown00[0x9C];
    /* 0x9C */ tCdRecord Root;
};

// One entry of the file table: the path's hash, then the path (tCdOptions::NameLength bytes).
struct tCdEntry {
    /* 0x0 */ unsigned int Hash;
    /* 0x4 */ int Sector;
    /* 0x8 */ int Size;
    /* 0xC */ char Name[4];
};

struct tCdOptions {
    /* 0x0 */ const char* Root; // the directory the table is built from, "" for the whole disc
    /* 0x4 */ int NameLength;   // the bytes of path kept in each table entry
    /* 0x8 */ int MediaMode;
};

struct tCdReadMode {
    /* 0x0 */ unsigned char TryCount;
    /* 0x1 */ unsigned char SpindleControl;
    /* 0x2 */ unsigned char DataPattern;
    /* 0x3 */ unsigned char Unknown3;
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
    /* 0x00 */ int Flags; // 1: through the sector buffer; 2: reading; 4: failed
    /* 0x04 */ int Count; // the number of files in the table
    /* 0x08 */ int Unknown08;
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

// Descriptive name: SSX 3 (descriptive): cdoptions at 0x00450C58.
extern tCdOptions cdoptions;
// Descriptive name: SSX 3 (descriptive): gDiscState at 0x00519C40.
extern tCdState gDiscState;
// Descriptive name: SSX 3 (descriptive): cdsectorbuffer at 0x00519C80.
extern char cdsectorbuffer[0x800];  // the sector buffer
// Descriptive name: The disc callback thread's stack.
extern char cdcallbackstack[0x800];  // the callback thread's stack
// Descriptive name: The disc reader thread's stack.
extern char cdreaderstack[0x4000]; // the reader thread's stack
// Descriptive name: SSX 3 (descriptive): cdcurrentpath at 0x0051EC80.
extern char cdcurrentpath[];       // the path the directory walk is at

extern "C" {
char* CDVD_readsector(void);
unsigned int func_002C9190(const char* name);
void CDVD_scandir(int sector, int sectors);
int func_002C9420(const void* a, const void* b);
int func_002C9440(const void* name, const void* entry);
int func_002C9460(const void* a, const void* b);
int func_002C9488(const void* a, const void* b);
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
int func_002E9660(int media);                              // sets the media mode
int func_002E9C48(void);                                   // the disc's type
int func_002E9B98(void);
int func_002E8538(int priority, void* stack, int size);    // starts the callback thread
void (*func_002E8380(void (*callback)(int reason)))(int);  // sets the callback; returns the old one

void* memcpy(void* dest, const void* src, unsigned int size);
void func_002FB5C8(void* base, unsigned int count, unsigned int size, tCdCompare compare); // qsort
void* func_002FA258(const void* key, const void* base, unsigned int count, unsigned int size,
                    tCdCompare compare); // bsearch
}

#endif /* CDVD_INTERNAL_H */
