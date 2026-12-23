#ifndef REPLAY_REPLAYCACHE_H
#define REPLAY_REPLAYCACHE_H

#include "common.h"

// Written before an input cache's data in a saved replay (SSX 3's tReplayCacheSave).
struct tReplayCacheSave {
    /* 0x0 */ int Type;
    /* 0x4 */ int RecordCursor;
};

// One recorded control command (SSX 3 name; its fields are not known here).
struct tControlCmd {
    bool operator!=(const tControlCmd& cmd) const
    {
        for (int i = 0; i < 1; i++) {
            if (Data[i] != cmd.Data[i]) {
                return true;
            }
        }
        return false;
    }

    /* 0x0 */ unsigned int Data[1];
};

// The recorded control commands of one player's replay (SSX 3's cReplayCache in an older layout: the commands
// are in the object, 0x800C bytes in all, and each has a one-byte run length in a second array).
class cReplayCache {
public:
    cReplayCache();
    ~cReplayCache();
    void reset();
    void func_00192750();
    // Puts the playback cursor on the command that covers the given frame.
    bool moveTo(unsigned int ticks);
    // Records or plays back one frame's command, by what the replay is doing.
    bool updateControlCmd(tControlCmd& cmd);
    // Records a new command lasting one frame; with the buffer full, the replay is marked as failed.
    void addCmdFrame(const tControlCmd& cmd);
    // Lengthens the last command when this one repeats it, and records a new one otherwise.
    bool addControlCmd(const tControlCmd& cmd);
    // Gives the command that covers the next played frame; false once all of them have been played.
    bool getControlCmd(tControlCmd& cmd);
    // Reads a saved command cache, moving *d past it.
    bool load(char** d);

    /* 0x0000 */ tControlCmd Commands[0x1999];
    /* 0x6664 */ unsigned char Counts[0x199C]; // how many frames each command lasts
    /* 0x8000 */ int RecordCursor;
    /* 0x8004 */ int PlaybackCursor;
    /* 0x8008 */ int PlaybackLeft;
};

#endif /* REPLAY_REPLAYCACHE_H */
