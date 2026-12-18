#ifndef SOUND_MUSICSYS_H
#define SOUND_MUSICSYS_H

#include "common.h"
#include "sound/streamsys.h"

// The music system. Only the size is modelled: the members at 0x36E0 to 0x3714 are used by the code in
// sound/musicsys.cpp, which is not decompiled yet.
class cMusicSys : public cStreamSys {
public:
    cMusicSys(int MaxBanks, int numStreams, eSOUNDDEF_MODE audioMode); // not decompiled yet; declared for the base
    ~cMusicSys();

    /* 0xA54 */ char Unknown0A54[0x2CC4]; // up to the next member at 0x3718
};

#endif /* SOUND_MUSICSYS_H */
