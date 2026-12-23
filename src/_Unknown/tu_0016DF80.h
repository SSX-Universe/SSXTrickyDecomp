#ifndef UNKNOWN_TU_0016DF80_H
#define UNKNOWN_TU_0016DF80_H

// The camera files (.cml): records of several kinds, found by their names. The places in a file are offsets from its start,
// -1 for none. Descriptive names, the types and their members.
struct tCamFileHeader {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ int First[6]; // the first record of each kind
    /* 0x1C */ int Root;     // of the tree of suffixes
};

// What stands in front of a record's data.
struct tCamFileRecord {
    /* 0x00 */ int Next;           // of the same kind
    /* 0x04 */ int NextWithSuffix; // with the same suffix
    /* 0x08 */ int Data;
    /* 0x0C */ int Hash;
    /* 0x10 */ char Name[16];
};

// A node of the tree of suffixes, each of which has two names.
struct tCamFileNode {
    /* 0x00 */ int Left;
    /* 0x04 */ int Right;
    /* 0x08 */ int First; // the first record with it
    /* 0x0C */ int Hash;  // of Name
    /* 0x10 */ int OtherHash;
    /* 0x14 */ char Unknown14[16];
    /* 0x24 */ char Name[16];
};

int func_0016DF80(const char* name, int length); // the hash of a name; length 0: all of it
void* func_0016DFD0(void** file, int offset);
int func_0016DFE0(void** file, int offset, const char* name, int hash); // the node with this other hash
int func_0016E098(void** file, int offset, const char* name, int hash); // the node with this name
int func_0016E168(void** file, const char* name);
int func_0016E1D8(void** file, const char* name);
void* func_0016E248(void** file, const char* name, int kind); // the data of a record
void* func_0016E318(void** file, const char* name, const char* suffix, int kind); // the same with a suffix
void* func_0016E408(void** file, int kind); // the data of the kind's first record
void* func_0016E468(void** file, void* data, int kind); // the data after it

#endif /* UNKNOWN_TU_0016DF80_H */
