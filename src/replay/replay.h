#ifndef REPLAY_REPLAY_H
#define REPLAY_REPLAY_H

#include "common.h"
#include "string.h"
#include "replay/frame.h"
#include "replay/replaycache.h"

class cAIUnknownRefItem;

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

// Descriptive names: what the replay's controls ask for.
enum tReplayCommand {
    kReplayCmd_None = 0, // plays the next tick
    kReplayCmd_First = 1,
    kReplayCmd_Last = 2,
    kReplayCmd_PreviousFrame = 3,
    kReplayCmd_NextFrame = 4,
    kReplayCmd_StepTick = 5,
    kReplayCmd_TogglePause = 6,
    kReplayCmd_Pause = 7,
    kReplayCmd_MarkHighlight = 8, // plays on while a highlight is marked
    kReplayCmd_NextHighlight = 9,
    kReplayCmd_PreviousHighlight = 10
};

class cCameraTrack;

// What fillSaveInfo fills in about the replay. Size 0x78.
// Descriptive name: What is known about a replay when it is saved.
class cReplaySaveInfo {
public:
    void func_001956B0() { MEM_fill(this, 0, sizeof(cReplaySaveInfo)); } // zeroes it

    /* 0x00 */ int FrameCount;
    /* 0x04 */ unsigned int Unknown04; // the replay's Unknown30
    /* 0x08 */ unsigned int FrameTicks[16]; // the tick each frame starts at
    /* 0x48 */ int SlotCount;
    /* 0x4C */ cHighlight* Slots[10];
    /* 0x74 */ cCameraTrack* Unknown74;
};

// The thing the replay follows through the frames, set with setPlaylist (no name evidence).
// Descriptive name: The list of highlights the replay plays.
class cHighlightPlaylist {
public:
    cHighlightPlaylist() { clear(); }
    // Descriptive name: Returns the start tick of the current highlight.
    unsigned int getStartTick();
    // Descriptive name: Returns the end tick of the current highlight.
    unsigned int getEndTick();
    // Descriptive name: returns the frame at which the playlist's current highlight starts.
    cReplayFrame* getCurrentFrame();
    // Descriptive name: Empties the playlist.
    void clear()
    {
        Count = 0;
        Current = 0;
        MEM_fill(Slots, 0, sizeof(Slots));
    }
    // Descriptive name: adds a highlight to the playlist.
    void add(cHighlight* slot); // adds a slot
    // Descriptive name: Returns the current highlight of the playlist.
    cHighlight* getCurrent(); // the current slot
    // Descriptive name: Goes to the next highlight.
    int next(); // moves to the next slot, or returns 0 at the last one
    // Descriptive name: Goes to the next highlight after a tick.
    int seekNext(unsigned int tick); // moves to the first slot after the tick, or returns 0
    // Descriptive name: Goes to the last highlight before a tick.
    int seekPrev(unsigned int tick); // moves to the last slot before the tick, or returns 0
    // Descriptive name: makes a highlight of the playlist the current one.
    void setCurrent(int index); // makes a slot the current one
    // Descriptive name: the number of slots. Written in place, cReplayControlOverlay::updateOverlay is 99.7%.
    int count() const { return Count; }

    /* 0x00 */ int Count;
    /* 0x04 */ int Current;
    /* 0x08 */ cHighlight* Slots[10];
};
// The camera settings from a tick on, one entry of a cCameraTrack (no name evidence).
// Descriptive name: The camera settings of the replay from a tick on.
struct tCameraCut {
    // The values getReplayCamera gives and setReplayCamera takes.
    /* 0x00 */ float Unknown00;
    /* 0x04 */ float Unknown04;
    /* 0x08 */ float Unknown08;
    /* 0x0C */ float Unknown0C;
    /* 0x10 */ int Rider;
    /* 0x14 */ int Mode; // the camera (getReplayCameraMode)
    /* 0x18 */ unsigned int Tick;
};
// One of the four camera records the replay keeps from 0x5C, one per player: the camera settings chosen
// during the recording, in tick order. Size 0xE24.
// Descriptive name: The camera cuts of one player in a replay, in the order of their ticks.
class cCameraTrack {
public:
    cCameraTrack() { clear(); }
    // Descriptive name: the tick of the camera track's last entry, or 0.
    unsigned int getLastTick();
    // Descriptive name: Empties the camera track.
    void clear(); // empties the record
    void func_00194D10();
    // Descriptive name: Empties the track and adds the player's camera at tick 0.
    void init(int player);
    // Descriptive name: Adds the current camera to the track at a tick.
    int addCut(unsigned int tick);
    // Descriptive name: Stores the current camera in the entry that covers a tick.
    void updateCut(unsigned int tick);
    // Descriptive name: returns an entry's tick.
    unsigned int getTick(int index); // an entry's tick
    // Descriptive name: Tells whether the track has room for another entry.
    int hasRoom();
    // Descriptive name: removes the first entry at the tick or after it, except the one at the start.
    int removeCut(unsigned int tick);
    // Descriptive name: the number of entries. Written in place, cReplayControlOverlay::drawTimeline is 99.2%.
    int count() const { return Count; }
    // Descriptive name: Goes to the next entry when its tick has come, and tells if it did.
    int advance(unsigned int tick);
    // Descriptive name: gives the current entry's settings to the replay camera.
    void applyCamera();
    // Descriptive name: Moves the track's position to a tick.
    void seek(unsigned int tick);
    // Descriptive name: the record as the bytes a save writes. Written in place, cReplay::writeCameras is 76.7%.
    char* getSaveData() { return reinterpret_cast<char*>(this); }

    /* 0x000 */ int Count;
    /* 0x004 */ int Current;
    /* 0x008 */ tCameraCut Default; // used while gGameData.Options.Unknown16B4 is clear
    /* 0x024 */ tCameraCut Entries[0x80];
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

// The stages of writing a replay, one after the other (WriteState), named after the functions that write them; HighlightsStart,
// SnapShotsStart, End and Done are descriptive.
enum tReplayWriteState {
    kWrite_HeaderStart,
    kWrite_Header,
    kWrite_CamerasStart,
    kWrite_Cameras,
    kWrite_FramesStart,
    kWrite_Frames,
    kWrite_HighlightsStart,
    kWrite_Highlights,
    kWrite_InputStart,
    kWrite_Input,
    kWrite_SnapShotsStart,
    kWrite_SnapShots,
    kWrite_PadStart,
    kWrite_Pad,
    kWrite_CheckSumStart,
    kWrite_CheckSum,
    kWrite_End,
    kWrite_Done,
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
    cHighlightRecorder* addSnapShot(int player);
    // Descriptive name: notes the ticks of the frames and the marks of the player for saving.
    void fillSaveInfo(cReplaySaveInfo* info);
    // Descriptive name: whether the current tick can go into a highlight: -1 at the end, 1 inside one, else whether
    // there is room.
    int canAddHighlight();
    // Descriptive name: starts recording a highlight at the current tick, or goes on with the one that covers it.
    int beginHighlight();
    // Descriptive name: gives up the highlight that covers the current tick.
    int removeHighlight();
    // Descriptive name: Tells whether a replay camera follows the boarder.
    bool isCameraTarget(cBoarder* rider);
    // Fills the write block with the next part of the saved replay; false once all of it has been given (SSX 3
    // name).
    bool getSaveData(char** data, int& size);
    // The stages of a save, one for each value of WriteState.
    void writeHeaderStart();
    void writeHeader();
    // Descriptive name: gets ready to save the players' camera tracks.
    void writeCamerasStart();
    // Descriptive name: saves the next player's camera track.
    void writeCameras();
    void writeFramesStart();
    void writeFrames();
    void func_00194400();
    // Descriptive name: saves the highlights of every player.
    void writeHighlights();
    void writeInputStart();
    void writeInput();
    void func_001946B8();
    // Descriptive name: saves the players' highlight recorders.
    void writeSnapShots();
    void writePadStart();
    void writePad();
    void writeCheckSumStart();
    void writeCheckSum();
    ~cReplay();
    void reset();
    // Descriptive name: frees the save buffers.
    void freeSaveBuffers();
    void func_001948C0();
    // Descriptive name: the frame with this number, counted from the first.
    cReplayFrame* getFrame(int index);
    // Descriptive name: the number of a frame, counted from the first.
    int getFrameIndex(cReplayFrame* frame);
    // Descriptive name: how many frames there are.
    int getNumFrames();
    int func_00191038(cReplayFrame* frame);
    // Descriptive name: counts the frames, without the one that keeps the game's own state.
    int countFrames();
    // Descriptive name: the number of the last frame.
    int getLastFrameIndex();
    // Descriptive name: the frame before the last one, or the last if it's alone.
    cReplayFrame* getFrameBeforeLast();
    // Descriptive name: gives up the highlight that each player's recorder has begun.
    void cancelSnapShots();
    void stopReplay();
    // Descriptive name: gives the current entry of the focused player's camera track to the replay camera.
    void applyCamera();
    // Descriptive name: adds the current camera to the focused player's track at a tick.
    int addCameraCut(unsigned int tick);
    // Descriptive name: stores the current camera in the entry of the focused player's track that covers a tick.
    void updateCameraCut(unsigned int tick);
    // Descriptive name: whether the focused player's camera track has room for another entry.
    int hasCameraRoom();
    // Descriptive name: removes a cut from the focused player's camera track, and applies the camera that now covers
    // the tick.
    int removeCameraCut(int arg);
    // Descriptive name: starts the four players' camera tracks anew.
    void initCameras();
    void freeReplayFrame(cReplayFrame* frame);
    cReplayFrame* func_0018EEC0(cReplayFrame* frame);
    void freeOneReplayFrame();
    bool load(char** data);
    // Descriptive name: frees a frame that nothing holds, but not the first or the last two.
    void freeIfIdle(cReplayFrame* frame);
    // Descriptive name: takes a free highlight for the player and puts it in tick order.
    cHighlight* allocHighlight(unsigned int tick, int player);
    // Descriptive name: gives a player's highlight back to the free ones.
    void freeHighlight(int player, cHighlight* slot);
    // Descriptive name: deletes the record of a player and frees its place.
    void removeSnapShot(cHighlightRecorder* player);
    // Gives the first free input cache a new cache, or 0 when all four are taken (SSX 3's addCache).
    cReplayCache* addCache();
    // Deletes the cache (SSX 3's removeCache).
    void removeCache(cReplayCache* cache);
    // Descriptive name: ends the highlight being recorded, and takes in the ones that start inside it.
    void endHighlight();
    cReplayFrame* saveReplayFrame(int ticks, int arg);
    void startReplay(cHighlightPlaylist* arg);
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
    // Descriptive name: sets the highlights that the replay plays, and rewinds.
    void setPlaylist(cHighlightPlaylist* arg);
    void nextFrame();
    void prevFrame();
    void rewind();
    void lastFrame();
    cReplayFrame* findFrame(unsigned int ticks);
    void stepFrame(int arg);
    cReplayFrame* findNextFrame(unsigned int ticks);
    cReplayFrame* findPrevFrame(unsigned int ticks);
    void rewindFrame();
    // Descriptive name: whether one of the player's highlights starts at the frame.
    int isHighlightFrame(int player, cReplayFrame* frame);
    // Descriptive name: Finds the player's highlight that starts at a tick.
    cHighlight* findHighlight(int player, unsigned int ticks);
    // Starts playing the auto replay (the one after a race), unless one is running.
    void startAutoReplay();
    // Ends the auto replay, if one is running, and the replay.
    void stopAutoReplay();
    // Marks the replay as ended; the race ends the recording once this is set.
    void endReplay();
    // The race starts: leaves the pre-race state.
    void startRace();

    // Descriptive name: The first of the recorded frames.
    /* 0x00 */ cReplayFrame* FirstFrame;
    // Descriptive name: The list of the frames that are free.
    /* 0x04 */ cReplayFrame* FreeFrames; // the free frames
    /* 0x08 */ int MaxFrames; // how many of Unknown3E68 are in use
    /* 0x0C */ int FrameBlockSize; // the size of a frame's block
    /* 0x10 */ cReplayFrame* Unknown10;
    /* 0x14 */ cReplayFrame* PlaybackFrame;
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
    // Descriptive name: The player the replay follows.
    /* 0x24 */ int Player;
    /* 0x28 */ int Cmd; // a tReplayCommand
    /* 0x2C */ unsigned int RecordTick;
    /* 0x30 */ unsigned int EndRecordTick;
    /* 0x34 */ unsigned int PlaybackTick;
    /* 0x38 */ unsigned int SaveFrameTicks;
    /* 0x3C */ int ShowError; // frames left to show the error
    /* 0x40 */ bool ReplayError;
    /* 0x44 */ int Unknown44;
    /* 0x48 */ int NextFrame;
    /* 0x4C */ int Loaded;
    /* 0x50 */ int EndReplay;
    /* 0x54 */ int AutoReplay;
    /* 0x58 */ int Unknown58;
    // Descriptive name: The camera changes chosen for each player during the recording.
    /* 0x5C */ cCameraTrack CameraTracks[4];
    /* 0x38EC */ cHighlightPlaylist Unknown38EC;
    // Descriptive name: The highlights being played one after the other, 0 for none.
    /* 0x391C */ cHighlightPlaylist* Playlist;
    // Descriptive name: What marks the highlights of each player.
    /* 0x3920 */ cHighlightRecorder* HighlightRecorders[4];
    /* 0x3930 */ cReplayCache* Caches[4];
    /* 0x3940 */ int Unknown3940[3]; // how many slots of each type (1, 2) a player may hold
    // Descriptive name: How many slots each player holds.
    /* 0x394C */ int NumSlots[4]; // how many slots each player holds in Unknown3DC8
    // Descriptive name: The slot being recorded.
    /* 0x395C */ cHighlight* RecordingSlot; // the slot being recorded
    // Descriptive name: The tick at which the slot's recording started.
    /* 0x3960 */ unsigned int RecordingStartTick; // the tick it was started at
    // Descriptive name: The list of free slots.
    /* 0x3964 */ cHighlight* FreeSlots; // the free slots
    /* 0x3968 */ cHighlight Unknown3968[40];
    // Descriptive name: The slots each player holds, in tick order.
    /* 0x3DC8 */ cHighlight* PlayerSlots[4][10]; // per player, in tick order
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

// Reads a reference as the readReplayInstance without a node does, and when the saved reference was valid, points the entry at the node with its saved flags.
cAIUnknownRefItem* readReplayInstance(cBxReplayFrame* unused, cBxObjNode* node, cBxReplayFrame* data);

#endif /* REPLAY_REPLAY_H */
