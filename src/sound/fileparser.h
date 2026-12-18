#ifndef SOUND_FILEPARSER_H
#define SOUND_FILEPARSER_H

#include "common.h"

// A reader for the sound .INF files (SSX 3's PSP name; cMusicSys reads data/config/music.inf with it). Only the
// size is modelled: Tricky's has a 0x800-byte key buffer where the PSP's has 0x804.
class FileParser {
public:
    FileParser(const char* Filename, int MemType); // not decompiled yet; declared for cMusicSys
    ~FileParser();

    /* 0x000 */ char Unknown000[0x80C];
};

#endif /* SOUND_FILEPARSER_H */
