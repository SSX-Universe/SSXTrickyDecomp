#ifndef FILEVARS_H
#define FILEVARS_H

// The variables of EA's file library that several files share (realcore/file/cmn/filevars.cpp).
extern const char* REAL_filedevice; // the host prefix, and the device FILE_save puts before a name
extern int currentfilesystem;       // the file system in use: 1 the disc, 2 the host
extern int availablefilesystems;    // the ones that can be used: bit 0 the disc, bit 1 the host

#endif /* FILEVARS_H */
