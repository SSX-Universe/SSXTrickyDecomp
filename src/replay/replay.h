#ifndef REPLAY_REPLAY_H
#define REPLAY_REPLAY_H

#include "common.h"
#include "string.h"
#include "replay/frame.h"
#include "replay/replaycache.h"

class cBoarder;

// What the replay is doing (SSX 3's tReplayState). It is an enum here too: with an int member retail's order of the
// last stores in cReplay::load doesn't come out.
enum tReplayState {
    kGameRecording = 0,
    kGamePlayback = 1,
    kInstantPlayback = 2,
    kPlaybackInput = 3,
    kPlaybackStep = 4,
    kPlaybackUpdate = 5,
    kPlaybackStepUpdate = 6,
    kPlaybackStart = 7,
    kPlaybackLoad = 8,
    kStartAutoReplay = 9,
    kPreRace = 10,
    kStartRace = 11,
    kStartRace1 = 12,
    kReplayEnd = 13,
};

class cUnknown194D18;

// What fillSaveInfo fills in about the replay (unnamed). Size 0x78.
class cUnknown1956B0 {
public:
    void func_001956B0() { MEM_fill(this, 0, sizeof(cUnknown1956B0)); } // zeroes it

    /* 0x00 */ int FrameCount;
    /* 0x04 */ unsigned int Unknown04; // the replay's Unknown30
    /* 0x08 */ unsigned int FrameTicks[16]; // the tick each frame starts at
    /* 0x48 */ int SlotCount;
    /* 0x4C */ cUnknown193A78* Slots[10];
    /* 0x74 */ cUnknown194D18* Unknown74;
};

// The thing the replay follows through the frames, set with func_00191B18 (unnamed; no name evidence).
class cUnknown195440 {
public:
    cUnknown195440() { clear(); }
    // Descriptive name: Returns the start tick of the current highlight.
    unsigned int getStartTick();
    // Descriptive name: Returns the end tick of the current highlight.
    unsigned int getEndTick();
    cReplayFrame* func_001955A0();
    // Descriptive name: Empties the playlist.
    void clear()
    {
        Count = 0;
        Current = 0;
        MEM_fill(Slots, 0, sizeof(Slots));
    }
    void func_001955B8(cUnknown193A78* slot); // adds a slot
    // Descriptive name: Returns the current highlight of the playlist.
    cUnknown193A78* getCurrent(); // the current slot
    // Descriptive name: Goes to the next highlight.
    int next(); // moves to the next slot, or returns 0 at the last one
    // Descriptive name: Goes to the next highlight after a tick.
    int seekNext(unsigned int tick); // moves to the first slot after the tick, or returns 0
    // Descriptive name: Goes to the last highlight before a tick.
    int seekPrev(unsigned int tick); // moves to the last slot before the tick, or returns 0
    void func_001955E0(int index); // makes a slot the current one
    // Descriptive name: the number of slots. Written in place, cReplayControlOverlay::updateOverlay is 99.7%.
    int count() const { return Count; }

    /* 0x00 */ int Count;
    /* 0x04 */ int Current;
    /* 0x08 */ cUnknown193A78* Slots[10];
};
// The camera settings from a tick on, one entry of a cUnknown194D18 (unnamed; no name evidence).
struct tUnknown194D18Entry {
    // The values getReplayCamera gives and setReplayCamera takes.
    /* 0x00 */ float Unknown00;
    /* 0x04 */ float Unknown04;
    /* 0x08 */ float Unknown08;
    /* 0x0C */ float Unknown0C;
    /* 0x10 */ int Rider;
    /* 0x14 */ int Mode; // the camera (getReplayCameraMode)
    /* 0x18 */ unsigned int Tick;
};
// One of the four camera records the replay keeps from 0x5C, one per player (unnamed): the camera settings chosen
// during the recording, in tick order. Size 0xE24.
class cUnknown194D18 {
public:
    cUnknown194D18() { clear(); }
    unsigned int func_00194C88();
    // Descriptive name: Empties the camera track.
    void clear(); // empties the record
    void func_00194D10();
    // Descriptive name: Empties the track and adds the player's camera at tick 0.
    void init(int player);
    // Descriptive name: Adds the current camera to the track at a tick.
    int addCut(unsigned int tick);
    // Descriptive name: Stores the current camera in the entry that covers a tick.
    void updateCut(unsigned int tick);
    unsigned int func_001953A0(int index); // an entry's tick
    // Descriptive name: Tells whether the track has room for another entry.
    int hasRoom();
    int func_001951F8(unsigned int tick);
    // Descriptive name: the number of entries. Written in place, cReplayControlOverlay::drawTimeline is 99.2%.
    int count() const { return Count; }
    // Descriptive name: Goes to the next entry when its tick has come, and tells if it did.
    int advance(unsigned int tick);
    void func_001953C8();
    // Descriptive name: Moves the track's position to a tick.
    void seek(unsigned int tick);
    // Descriptive name: the record as the bytes a save writes. Written in place, cReplay::func_00194268 is 76.7%.
    char* getSaveData() { return reinterpret_cast<char*>(this); }

    /* 0x000 */ int Count;
    /* 0x004 */ int Current;
    /* 0x008 */ tUnknown194D18Entry Default; // used while D_0032B390.Options.Unknown16B4 is clear
    /* 0x024 */ tUnknown194D18Entry Entries[0x80];
};
// A running count and byte sum of the data written to a saved replay (SSX 3's tWriteCheckSum).
struct tWriteCheckSum {
    /* 0x0 */ int Size;
    /* 0x4 */ int CheckSum;
};
// The replay: SSX 3's cReplay, in an older layout. Its state is the same enumeration, and its code sits
// with the replay strings ("Frame Block", "ReplayCache", "WriteBlock"). It is the object at game+0x40.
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
// What a saved replay starts with (SSX 3's tReplayManSaveHeader, older layout). Size 0x44.
struct tReplayManSaveHeader {
    /* 0x00 */ int Version;
    /* 0x04 */ int NumSaveFrames;
    /* 0x08 */ int SaveFrameTicks;
    /* 0x0C */ int ReplayError;
    /* 0x10 */ int RecordTick;
    /* 0x14 */ int EndRecordTick;
    /* 0x18 */ int Players;
    /* 0x1C */ int SlotCounts[4]; // how many slots each player holds
    /* 0x2C */ int Player;
    /* 0x30 */ char Unknown30[0x14];
};
class cReplay {
public:
    cReplay(int players, int count, int minutes);
    void init();
    void frameSync();
    void purge();
    cReplayFrame* allocReplayFrame();
    void saveFrame(cReplayFrame* frame, int ticks, int purge);
    void update();
    void purgeIdleFrames(int all);
    void processInput();
    // Descriptive name: makes the record of a player in the first free place.
    cUnknown193118* addSnapShot(int player);
    // Descriptive name: notes the ticks of the frames and the marks of the player for saving.
    void fillSaveInfo(cUnknown1956B0* info);
    int func_001921E0();
    int func_001922A8();
    int func_001925F8();
    // Descriptive name: Tells whether a replay camera follows the boarder.
    bool isCameraTarget(cBoarder* rider);
    // Fills the write block with the next part of the saved replay; false once all of it has been given (SSX 3
    // name).
    bool getSaveData(char** data, int& size);
    // The stages of a save, one for each value of WriteState.
    void writeHeaderStart();
    void writeHeader();
    void func_00194230();
    void func_00194268();
    void writeFramesStart();
    void writeFrames();
    void func_00194400();
    void func_00194418();
    void writeInputStart();
    void writeInput();
    void func_001946B8();
    void func_001946D0();
    void writePadStart();
    void writePad();
    void writeCheckSumStart();
    void writeCheckSum();
    ~cReplay();
    void reset();
    void func_00194870();
    void func_001948C0();
    // Descriptive name: the frame with this number, counted from the first.
    cReplayFrame* getFrame(int index);
    // Descriptive name: the number of a frame, counted from the first.
    int getFrameIndex(cReplayFrame* frame);
    // Descriptive name: how many frames there are.
    int getNumFrames();
    int func_00191038(cReplayFrame* frame);
    int func_00191078();
    // Descriptive name: the number of the last frame.
    int getLastFrameIndex();
    // Descriptive name: the frame before the last one, or the last if it's alone.
    cReplayFrame* getFrameBeforeLast();
    void func_00192458();
    void func_00191BE0();
    void func_00190C28();
    int func_00190C40(unsigned int tick);
    void func_00190C70(unsigned int tick);
    int func_00190C88();
    int func_00190CB8(int arg);
    void func_00190D40();
    void freeReplayFrame(cReplayFrame* frame);
    cReplayFrame* func_0018EEC0(cReplayFrame* frame);
    void freeOneReplayFrame();
    bool load(char** data);
    // Descriptive name: frees a frame that nothing holds, but not the first or the last two.
    void freeIfIdle(cReplayFrame* frame);
    cUnknown193A78* func_00191EB0(unsigned int tick, int player);
    void func_00192058(int player, cUnknown193A78* slot);
    // Descriptive name: deletes the record of a player and frees its place.
    void removeSnapShot(cUnknown193118* player);
    // Gives the first free input cache a new cache, or 0 when all four are taken (SSX 3's addCache).
    cReplayCache* addCache();
    // Deletes the cache (SSX 3's removeCache).
    void removeCache(cReplayCache* cache);
    void func_001924A0();
    cReplayFrame* saveReplayFrame(int ticks, int arg);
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
    void nextFrame();
    void prevFrame();
    void rewind();
    void lastFrame();
    cReplayFrame* findFrame(unsigned int ticks);
    void stepFrame(int arg);
    cReplayFrame* findNextFrame(unsigned int ticks);
    cReplayFrame* findPrevFrame(unsigned int ticks);
    void rewindFrame();
    int func_00190F58(int player, cReplayFrame* frame);
    // Descriptive name: Finds the player's highlight that starts at a tick.
    cUnknown193A78* findHighlight(int player, unsigned int ticks);
    // Starts playing the auto replay (the one after a race), unless one is running.
    void startAutoReplay();
    // Ends the auto replay, if one is running, and the replay.
    void stopAutoReplay();
    // Marks the replay as ended; the race ends the recording once this is set.
    void endReplay();
    // The race starts: leaves the pre-race state.
    void startRace();

    /* 0x00 */ cReplayFrame* Unknown00;
    /* 0x04 */ cReplayFrame* Unknown04; // the free frames
    /* 0x08 */ int Unknown08; // how many of Unknown3E68 are in use
    /* 0x0C */ int FrameBlockSize; // the size of a frame's block
    /* 0x10 */ cReplayFrame* Unknown10;
    /* 0x14 */ cReplayFrame* Unknown14;
    /* 0x18 */ cReplayFrame* Unknown18; // where the search for a frame to free goes on
    /* 0x1C */ cReplayFrame* SaveFrame;
    /* 0x20 */ tReplayState State;
    // Whether a recording is being played back (SSX 3: not recording and before the pre-race state).
    bool isPlayback() const { return State != kGameRecording && State < kPreRace; }
    bool isEndOfPlayback() const { return isPlayback() && PlaybackTick == EndRecordTick; } // SSX 3's
    // SSX 3's; the local bool is there too.
    bool isPlaybackInput() const
    {
        bool input = State == kPlaybackInput;
        return input;
    }
    // Descriptive names, from SSX 3's states kInstantPlayback (2) and kPlaybackStart (7).
    bool isInstantPlayback() const
    {
        bool instant = State == kInstantPlayback;
        return instant;
    }
    bool isPlaybackStart() const
    {
        bool start = State == kPlaybackStart;
        return start;
    }
    /* 0x24 */ int Unknown24;
    /* 0x28 */ int Unknown28;
    /* 0x2C */ unsigned int RecordTick;
    /* 0x30 */ unsigned int EndRecordTick;
    /* 0x34 */ unsigned int PlaybackTick;
    /* 0x38 */ unsigned int SaveFrameTicks;
    /* 0x3C */ int ShowError; // frames left to show the error
    /* 0x40 */ bool ReplayError;
    /* 0x44 */ int Unknown44;
    /* 0x48 */ int Unknown48;
    /* 0x4C */ int Loaded;
    /* 0x50 */ int EndReplay;
    /* 0x54 */ int AutoReplay;
    /* 0x58 */ int Unknown58;
    /* 0x5C */ cUnknown194D18 Unknown5C[4];
    /* 0x38EC */ cUnknown195440 Unknown38EC;
    /* 0x391C */ cUnknown195440* Unknown391C;
    /* 0x3920 */ cUnknown193118* Unknown3920[4];
    /* 0x3930 */ cReplayCache* Caches[4];
    /* 0x3940 */ int Unknown3940[3]; // how many slots of each type (1, 2) a player may hold
    // Descriptive name: How many slots each player holds.
    /* 0x394C */ int NumSlots[4]; // how many slots each player holds in Unknown3DC8
    // Descriptive name: The slot being recorded.
    /* 0x395C */ cUnknown193A78* RecordingSlot; // the slot being recorded
    // Descriptive name: The tick at which the slot's recording started.
    /* 0x3960 */ unsigned int RecordingStartTick; // the tick it was started at
    // Descriptive name: The list of free slots.
    /* 0x3964 */ cUnknown193A78* FreeSlots; // the free slots
    /* 0x3968 */ cUnknown193A78 Unknown3968[40];
    // Descriptive name: The slots each player holds, in tick order.
    /* 0x3DC8 */ cUnknown193A78* PlayerSlots[4][10]; // per player, in tick order
    /* 0x3E68 */ cReplayFrame Unknown3E68[16];
    /* 0x40A8 */ char* WriteBlock; // the 16KB block handed to the memory card (SSX 3 name)
    /* 0x40AC */ char* WriteData; // where the next saved bytes go in the 16KB block (SSX 3 name)
    /* 0x40B0 */ char* WriteTmp; // the temporary write buffer (SSX 3 name)
    /* 0x40B4 */ char* WriteSrc; // the data being saved (SSX 3 name)
    /* 0x40B8 */ tWriteCheckSum WriteCheckSum;
    /* 0x40C0 */ int WriteSrcSize;
    /* 0x40C4 */ int WriteState;
    /* 0x40C8 */ int WriteSize; // bytes in the write block so far (SSX 3 name)
    /* 0x40CC */ int WriteIndex;
    /* 0x40D0 */ int WriteIndexMax;
    /* 0x40D4 */ int WriteSaveSize;
    /* 0x40D8 */ int WriteRemaining;
    /* 0x40DC */ cReplayFrame* WriteFrame; // the next frame to save (SSX 3 name)
    /* 0x40E0 */ char* WriteBlockData; // the frame block to save next (SSX 3 name)
    /* 0x40E4 */ int WriteBlockDataSize;
    /* 0x40E8 */ tControlCmd* WriteCmdFrame; // the commands to save next (SSX 3 name)
    /* 0x40EC */ int WriteCmdFrameSize; // SSX 3 name
    /* 0x40F0 */ unsigned char* Unknown40F0; // the commands' run lengths to save next
    /* 0x40F4 */ int Unknown40F4; // their size
    /* 0x40F8 */ tReplayCacheSave* WriteCacheSave; // the cache header to save next (SSX 3 name)
};

#endif /* REPLAY_REPLAY_H */
