#ifndef FILEVARS_H
#define FILEVARS_H

// The file systems: numbers, and bits of availablefilesystems. A device's file handle has the number in its top byte.
// Descriptive names.
#define FILESYSTEM_DISC 1
#define FILESYSTEM_HOST 2

// The variables of EA's file library that several files share (realcore/file/cmn/filevars.cpp).
extern const char* REAL_filedevice; // the host prefix, and the device FILE_save puts before a name
extern int currentfilesystem;       // the one that a name without a device is on
extern int availablefilesystems;    // the ones that can be used, as bits

#endif /* FILEVARS_H */
