#ifndef REPLAY_REPLAYCACHE_H
#define REPLAY_REPLAYCACHE_H

#include "common.h"
#include "ai/boardercmd.h"

enum { kMaxControlCmds = 6553 }; // descriptive name: how many commands a cache has room for

// Written before an input cache's data in a saved replay (SSX 3's tReplayCacheSave).
struct tReplayCacheSave {
    /* 0x0 */ int Type; // kSaveMark_Cache
    /* 0x4 */ int RecordCursor;
};

// The recorded control commands of one player's replay (SSX 3's name). Each command comes with the
// number of frames that it lasts. Size 0x800C.
class cReplayCache {
public:
    cReplayCache();
    ~cReplayCache();
    void reset();
    // Descriptive name: empties the cache.
    void clear();
    // Puts the playback cursor on the command that covers the given frame.
    bool moveTo(unsigned int tick);
    // Records or plays back one frame's command, by what the replay is doing.
    bool updateControlCmd(tControlCmd& cmd);
    // Records a new command lasting one frame; with the buffer full, the replay is marked as failed.
    void addCmdFrame(const tControlCmd& cmd);
    // Lengthens the last command when this one repeats it, and records a new one otherwise.
    bool addControlCmd(const tControlCmd& cmd);
    // Gives the command that covers the next played frame; false once all of them have been played.
    bool getControlCmd(tControlCmd& cmd);
    // Reads a saved cache, and moves the pointer past it.
    bool load(char** data);

    /* 0x0000 */ tControlCmd Commands[kMaxControlCmds];
    /* 0x6664 */ unsigned char Counts[kMaxControlCmds]; // how many frames each command lasts
    /* 0x8000 */ int RecordCursor;
    /* 0x8004 */ int PlaybackCursor;
    /* 0x8008 */ int PlaybackLeft; // for how many more frames the current command lasts
};

#endif /* REPLAY_REPLAYCACHE_H */
