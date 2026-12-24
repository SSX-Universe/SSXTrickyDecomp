#ifndef CAMERA_CAMFILE_H
#define CAMERA_CAMFILE_H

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

// Descriptive name: loads a camera file (.cml) if there is one.
void loadCameraFile(void** file, const char* path);
// Descriptive name: gives a camera file's memory back. Retail's one copy (0x179068, camera/camcontrol) stands behind the
// copies of camera/camera.h's classes. GCC writes copies in the reverse of the definitions, so this came before the classes.
inline void freeCameraFile(void** file)
{
    operator delete(*file);
}
// Descriptive name: the hash of a name in a camera file.
int getHash(const char* name, int length); // the hash of a name; length 0: all of it
// Descriptive name: the address of an offset in a camera file.
void* getAddress(void** file, int offset);
// Descriptive name: finds a node of a camera file's tree by its second hash.
int findNodeByOtherHash(void** file, int offset, const char* name, int hash); // the node with this other hash
// Descriptive name: finds a node of a camera file's tree by its name.
int findNode(void** file, int offset, const char* name, int hash); // the node with this name
// Descriptive name: looks a name up in a camera file's tree by its second hash.
int findByOtherHash(void** file, const char* name);
// Descriptive name: looks a name up in a camera file's tree.
int findByName(void** file, const char* name);
// Descriptive name: finds a record of a camera file by its kind and name.
void* findRecord(void** file, const char* name, int kind); // the data of a record
// Descriptive name: finds a record of a camera file by its name among those of one node.
void* findRecordOfNode(void** file, const char* name, const char* suffix, int kind); // the same with a suffix
// Descriptive name: the first record of a kind in a camera file.
void* getFirstRecord(void** file, int kind); // the data of the kind's first record
// Descriptive name: the record after this one of the same kind in a camera file.
void* getNextRecord(void** file, void* data, int kind); // the data after it

// The camera data files cCamControl loads (each global holds a loaded file).
// Descriptive name: the camera data of the current track.
extern void* gpTrackCameraFile;
// Descriptive name: the camera data that all tracks share.
extern void* gpCommonCameraFile;
// Descriptive name: the camera scripts.
extern void* gpCameraScriptsFile;

#endif /* CAMERA_CAMFILE_H */
