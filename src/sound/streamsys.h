#ifndef SOUND_STREAMSYS_H
#define SOUND_STREAMSYS_H

#include "common.h"
#include "sound/bankmanager.h"

// The streaming system, the base of cSpeechSys. Only the members used by decompiled code are declared (the
// base chain is not modelled yet).
class cStreamSys {
public:
    // Stop a stream's playback and ask whether it is playing (SSX 3's names: STREAM_Purge, STREAM_Playing).
    void STREAM_Purge(int stream);
    int STREAM_Playing(int stream);
};

#endif /* SOUND_STREAMSYS_H */
