#ifndef REPLAY_REPLAY_H
#define REPLAY_REPLAY_H

#include "common.h"
#include "replay/frame.h"
#include "replay/replaycache.h"

// The thing the replay follows through the frames, set with func_00191B18 (unnamed; no name evidence).
class cUnknown195440 {
public:
    unsigned int func_00195440();
    unsigned int func_00195460();
    cReplayFrame* func_001955A0();
};
// One of the four 0xE24-byte records the replay keeps from 0x5C, one per player (unnamed).
class cUnknown194D18 {
public:
    void func_00194D18(int index);
    int func_00194D78();
    void func_001950B8();
    int func_001951D0();
    int func_001951F8();
    int func_00195340(int arg);
    void func_001953C8();

    /* 0x000 */ char Unknown000[0xE24];
};
// A running count and byte sum of the data written to a saved replay (SSX 3's tWriteCheckSum).
struct tWriteCheckSum {
    /* 0x0 */ int Size;
    /* 0x4 */ int CheckSum;
};
// The replay: SSX 3's cReplay, in an older layout. Its state is the same enumeration (9 StartAutoReplay,
// 10 PreRace, 11 StartRace, 13 ReplayEnd), and its code sits with the replay strings ("Frame Block",
// "ReplayCache", "WriteBlock"). It is the object at game+0x40.
// The header saveBucket writes before a bucket's nodes: how many there are, and a word of flags (SSX 3's tNumObj).
struct tNumObj {
    void clear()
    {
        Count = 0;
        Flags = 0;
    }
    /* 0x0 */ int Count;
    /* 0x4 */ int Flags;
};
class cReplay {
public:
    void func_0018EBD0();
    void func_00194870();
    void func_001948C0();
    cReplayFrame* func_00190D88(int index);
    int func_00190FC0(cReplayFrame* frame);
    int func_00190FF0();
    int func_00191038(cReplayFrame* frame);
    int func_00191078();
    int func_001910C0();
    cReplayFrame* func_00191820();
    void func_00192458();
    void func_00191BE0();
    void func_00190C28();
    int func_00190C40();
    void func_00190C70();
    int func_00190C88();
    int func_00190CB8(int arg);
    void func_00190D40();
    void func_0018EFA0(cReplayFrame* frame);
    void func_00191728(cReplayFrame* frame);
    cUnknown193A78* func_00191EB0(unsigned int tick, int player);
    void func_00192058(int player, cUnknown193A78* slot);
    void func_00191AC0(cUnknown193118* player);
    // Gives the first free input cache a new cache, or 0 when all four are taken (SSX 3's addCache).
    cReplayCache* addCache();
    // Deletes the cache (SSX 3's removeCache).
    void removeCache(cReplayCache* cache);
    void func_001924A0();
    cReplayFrame* func_0018F328(int ticks, int arg);
    void func_00191B60(cUnknown195440* arg);
    void func_00193D30();
    // Adds the block to the running count and checksum of what is saved, and makes it the next to write.
    // Restores the objects saved in a bucket from the frame (SSX 3's restoreBucket takes its arguments the other
    // way round).
    void restoreBucket(cBxReplayFrame* data, int bucket);
    // Saves how many object nodes the bucket holds, then each node's state.
    void saveBucket(cBxReplayFrame* data, int bucket);
    void restoreFrame(cReplayFrame* frame);
    void restoreFrame(cBxReplayFrame* data);
    // Saves which instances are dead (bucket 0xD): their count, then each one's index in the reference table, and
    // makes them again (SSX 3's saveDeadBucket and restoreDeadBucket).
    void saveDeadBucket(cBxReplayFrame* data);
    void restoreDeadBucket(cBxReplayFrame* data);
    // Gives the save buffers and clears what a save writes through (SSX 3's initSave, with allocSaveSpace inlined).
    void initSave();
    // Whether the AI should hold still for the current replay state (SSX 3's isPauseAI).
    bool isPauseAI() const;
    void restoreObject(cBxReplayFrame* data, int bucket);
    void writeSetup(char* data, int size);
    // Copies as much of the data queued with writeSetup into the write block as still fits.
    void writeBuffered();
    void func_00191B18(cUnknown195440* arg);
    void func_00191190();
    void func_001911E0();
    void func_0018F0D8();
    void func_0018F168();
    cReplayFrame* func_00190DB0(unsigned int ticks);
    void func_00190878(int arg);
    cReplayFrame* func_00190E78(unsigned int ticks);
    cReplayFrame* func_00190EE8(unsigned int ticks);
    void func_00191100();
    int func_00190F58(int player, cReplayFrame* frame);
    cUnknown193A78* func_00192178(int player, unsigned int ticks);
    // Starts playing the auto replay (the one after a race), unless one is running.
    void startAutoReplay();
    // Ends the auto replay, if one is running, and the replay.
    void stopAutoReplay();
    // Marks the replay as ended; the race ends the recording once this is set.
    void endReplay();
    // The race starts: leaves the pre-race state.
    void startRace();

    /* 0x00 */ cReplayFrame* Unknown00;
    /* 0x04 */ char Unknown04[8];
    /* 0x0C */ int Unknown0C; // the size of a frame's block
    /* 0x10 */ cReplayFrame* Unknown10;
    /* 0x14 */ cReplayFrame* Unknown14;
    /* 0x18 */ int Unknown18;
    /* 0x1C */ cReplayFrame* Unknown1C;
    /* 0x20 */ int State; // 9 StartAutoReplay, 10 PreRace, 11 StartRace, 13 ReplayEnd (SSX 3 tReplayState)
    // Whether a recording is being played back (SSX 3: not recording and before the pre-race state).
    bool isPlayback() const { return State != 0 && State < 10; }
    /* 0x24 */ int Unknown24;
    /* 0x28 */ int Unknown28;
    /* 0x2C */ int Unknown2C;
    /* 0x30 */ unsigned int Unknown30;
    /* 0x34 */ unsigned int Unknown34;
    /* 0x38 */ char Unknown38[4];
    /* 0x3C */ int ShowError; // frames left to show the error
    /* 0x40 */ int ReplayError;
    /* 0x44 */ char Unknown44[4];
    /* 0x48 */ int Unknown48;
    /* 0x4C */ int Loaded;
    /* 0x50 */ int EndReplay;
    /* 0x54 */ int AutoReplay;
    /* 0x58 */ int Unknown58;
    /* 0x5C */ cUnknown194D18 Unknown5C[4];
    /* 0x38EC */ char Unknown38EC[0x30];
    /* 0x391C */ cUnknown195440* Unknown391C;
    /* 0x3920 */ cUnknown193118* Unknown3920[4];
    /* 0x3930 */ cReplayCache* Caches[4];
    /* 0x3940 */ int Unknown3940[3]; // how many slots of each type (1, 2) a player may hold
    /* 0x394C */ int Unknown394C[4]; // how many slots each player holds in Unknown3DC8
    /* 0x395C */ char Unknown395C[8];
    /* 0x3964 */ cUnknown193A78* Unknown3964; // the free slots
    /* 0x3968 */ char Unknown3968[0x460];
    /* 0x3DC8 */ cUnknown193A78* Unknown3DC8[4][10]; // per player, in tick order
    /* 0x3E68 */ char Unknown3E68[0x240];
    /* 0x40A8 */ char* WriteBlock; // the 16KB block handed to the memory card (SSX 3 name)
    /* 0x40AC */ char* WriteData; // where the next saved bytes go in the 16KB block (SSX 3 name)
    /* 0x40B0 */ char* WriteTmp; // the temporary write buffer (SSX 3 name)
    /* 0x40B4 */ char* WriteSrc; // the data being saved (SSX 3 name)
    /* 0x40B8 */ tWriteCheckSum WriteCheckSum;
    /* 0x40C0 */ int WriteSrcSize;
    /* 0x40C4 */ int Unknown40C4;
    /* 0x40C8 */ int WriteSize; // bytes in the write block so far (SSX 3 name)
    /* 0x40CC */ int Unknown40CC;
    /* 0x40D0 */ int Unknown40D0;
    /* 0x40D4 */ int WriteSaveSize;
    /* 0x40D8 */ int Unknown40D8;
    /* 0x40DC */ int Unknown40DC;
    /* 0x40E0 */ int Unknown40E0;
    /* 0x40E4 */ int Unknown40E4;
    /* 0x40E8 */ int Unknown40E8;
    /* 0x40EC */ char Unknown40EC[4];
    /* 0x40F0 */ int Unknown40F0;
    /* 0x40F4 */ char Unknown40F4[4];
    /* 0x40F8 */ int Unknown40F8;
};

#endif /* REPLAY_REPLAY_H */
