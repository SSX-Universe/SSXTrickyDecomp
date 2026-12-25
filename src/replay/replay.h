#ifndef REPLAY_REPLAY_H
#define REPLAY_REPLAY_H

#include "common.h"
#include "string.h"
#include "replay/frame.h"
#include "replay/replaycache.h"

struct tInstanceRecord;

class cBoarder;

// What the replay is doing (SSX 3's names).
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

// Descriptive names: what the replay is asked to do next (cReplay::Cmd).
enum tReplayCommand {
    kReplayCmd_None = 0,
    kReplayCmd_FirstFrame = 1,
    kReplayCmd_LastFrame = 2,
    kReplayCmd_PrevFrame = 3,
    kReplayCmd_NextFrame = 4,
    kReplayCmd_Step = 5,
    kReplayCmd_PlayPause = 6,
    kReplayCmd_Pause = 7,
    kReplayCmd_RecordHighlight = 8,
    kReplayCmd_NextHighlight = 9,
    kReplayCmd_PrevHighlight = 10,
};

// Descriptive names.
enum {
    kReplayTicksPerSecond = 60,
    kReplayTicksPerMinute = 60 * kReplayTicksPerSecond,
    kMaxReplayFrames = 16,
    kMaxReplayPlayers = 4,
    kMaxPlayerHighlights = 10,
    kMaxCameraCuts = 128,
    kReplayMemory = 0xC9800, // bytes for the blocks of all the frames
    kReplaySaveVersion = 0x12300003,
    kReplaySaveSize = 0x7F6D8, // a save is filled up to this size
    kWriteBlockSize = 0x4000,
    kWriteTmpSize = 0xC800,
};

class cCameraTrack;

// Descriptive name: what the replay screen shows about a replay (cReplay::fillSaveInfo). Size 0x78.
class cReplaySaveInfo {
public:
    void clear() { MEM_fill(this, 0, sizeof(cReplaySaveInfo)); }

    /* 0x00 */ int FrameCount;
    /* 0x04 */ unsigned int Length; // in ticks
    /* 0x08 */ unsigned int FrameTicks[kMaxReplayFrames]; // the tick each frame starts at
    /* 0x48 */ int NumHighlights;
    /* 0x4C */ cHighlight* Highlights[kMaxPlayerHighlights];
    /* 0x74 */ cCameraTrack* CameraTrack;
};

// Descriptive name: a list of highlights for the replay to play one after the other.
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
        MEM_fill(Highlights, 0, sizeof(Highlights));
    }
    // Descriptive name: adds a highlight to the playlist.
    void add(cHighlight* highlight);
    // Descriptive name: Returns the current highlight of the playlist.
    cHighlight* getCurrent();
    // Descriptive name: goes to the next highlight; 0 if there is none.
    int next();
    // Descriptive name: goes to the first highlight after a tick; 0 if there is none.
    int seekNext(unsigned int tick);
    // Descriptive name: goes to the last highlight before a tick; 0 if there is none.
    int seekPrev(unsigned int tick);
    // Descriptive name: makes a highlight of the playlist the current one.
    void setCurrent(int index);
    // Descriptive name: how many highlights the playlist has.
    int count() const { return Count; }

    /* 0x00 */ int Count;
    /* 0x04 */ int Current;
    /* 0x08 */ cHighlight* Highlights[kMaxPlayerHighlights];
};

// Descriptive name: the settings of the replay camera from a tick on.
struct tCameraCut {
    // Descriptive names: what getReplayCamera gives and setReplayCamera takes.
    /* 0x00 */ float Yaw;
    /* 0x04 */ float Pitch;
    /* 0x08 */ float Distance;
    /* 0x0C */ float Zoom;
    /* 0x10 */ int Rider;
    /* 0x14 */ int Mode; // the camera (getReplayCameraMode)
    /* 0x18 */ unsigned int Tick;
};

// Descriptive name: the camera settings chosen for one player's replay, in the order of their ticks. Size 0xE24.
class cCameraTrack {
public:
    cCameraTrack() { clear(); }
    // Descriptive name: the tick of the camera track's last entry, or 0.
    unsigned int getLastTick();
    // Descriptive name: Empties the camera track.
    void clear();
    // Descriptive name: the same as clear.
    void reset();
    // Descriptive name: Empties the track and adds the player's camera at tick 0.
    void init(int player);
    // Descriptive name: Adds the current camera to the track at a tick.
    int addCut(unsigned int tick);
    // Descriptive name: Stores the current camera in the entry that covers a tick.
    void updateCut(unsigned int tick);
    // Descriptive name: returns an entry's tick.
    unsigned int getTick(int index);
    // Descriptive name: Tells whether the track has room for another entry.
    int hasRoom();
    // Descriptive name: removes the first entry at the tick or after it, except the one at the start.
    int removeCut(unsigned int tick);
    // Descriptive name: the number of entries.
    int count() const { return Count; }
    // Descriptive name: Goes to the next entry when its tick has come, and tells if it did.
    int advance(unsigned int tick);
    // Descriptive name: gives the current entry's settings to the replay camera.
    void applyCamera();
    // Descriptive name: Moves the track's position to a tick.
    void seek(unsigned int tick);
    // Descriptive name: the record as the bytes a save writes.
    char* getSaveData() { return reinterpret_cast<char*>(this); }

    /* 0x000 */ int Count;
    /* 0x004 */ int Current;
    /* 0x008 */ tCameraCut Default; // used without the full replay controls
    /* 0x024 */ tCameraCut Entries[kMaxCameraCuts];
};

// A running count and byte sum of the data written to a saved replay (SSX 3's tWriteCheckSum).
struct tWriteCheckSum {
    /* 0x0 */ int Size;
    /* 0x4 */ int CheckSum;
};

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

// What a saved replay starts with (SSX 3's name). Size 0x44.
struct tReplayManSaveHeader {
    /* 0x00 */ int Version; // kReplaySaveVersion
    /* 0x04 */ int NumSaveFrames;
    /* 0x08 */ int SaveFrameTicks;
    /* 0x0C */ int ReplayError;
    /* 0x10 */ int RecordTick;
    /* 0x14 */ int EndRecordTick;
    /* 0x18 */ int Players;
    /* 0x1C */ int NumHighlights[kMaxReplayPlayers]; // of each player
    /* 0x2C */ int Player;
    /* 0x30 */ char Unknown30[0x14]; // nothing uses it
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

// Records a race and plays it back (SSX 3's name).
class cReplay {
public:
    cReplay(int riders, int players, int minutes);
    void init();
    void frameSync();
    void purge();
    cReplayFrame* allocReplayFrame();
    void saveFrame(cReplayFrame* frame, int tick, int purgeObjects);
    void update();
    void purgeIdleFrames(int all);
    void processInput();
    // Descriptive name: makes the highlight recorder of a player.
    cHighlightRecorder* addSnapShot(int player);
    // Descriptive name: gives the ticks of the frames, and the highlights and camera cuts of the followed player.
    void fillSaveInfo(cReplaySaveInfo* info);
    // Descriptive name: whether the current tick can go into a highlight: -1 at the end, 1 inside one, else whether
    // there is room.
    int canAddHighlight();
    // Descriptive name: starts recording a highlight at the current tick, or goes on with the one that covers it.
    int beginHighlight();
    // Descriptive name: deletes the first highlight that ends at the current tick or later.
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
    // Descriptive name: gets ready to save the highlights.
    void writeHighlightsStart();
    // Descriptive name: saves the highlights of every player.
    void writeHighlights();
    void writeInputStart();
    void writeInput();
    // Descriptive name: gets ready to save the highlight recorders.
    void writeSnapShotsStart();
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
    // Descriptive name: the same as freeSaveBuffers.
    void finishSave();
    // Descriptive name: the frame with this number, counted from the first.
    cReplayFrame* getFrame(int index);
    // Descriptive name: the number of a frame, counted from the first.
    int getFrameIndex(cReplayFrame* frame);
    // Descriptive name: how many frames there are.
    int getNumFrames();
    // Descriptive name: the number of a frame among the ones that are saved.
    int getSavedFrameIndex(cReplayFrame* frame);
    // Descriptive name: counts the frames, without the one that keeps the game's own state.
    int countFrames();
    // Descriptive name: the number of the last frame.
    int getLastFrameIndex();
    // Descriptive name: the frame before the last one, or the last if it's alone.
    cReplayFrame* getFrameBeforeLast();
    // Descriptive name: gives up the highlight that each player's recorder has begun.
    void cancelSnapShots();
    // Ends the replay and puts the game back to the state before it.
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
    int removeCameraCut(int tick);
    // Descriptive name: starts the four players' camera tracks anew.
    void initCameras();
    void freeReplayFrame(cReplayFrame* frame);
    // Descriptive name: finds the next frame that no highlight uses, 0 if it would be the last of them.
    cReplayFrame* findFreeableFrame(cReplayFrame* frame);
    void freeOneReplayFrame();
    bool load(char** data);
    // Descriptive name: frees a frame that nothing holds, but not the first or the last two.
    void freeIfIdle(cReplayFrame* frame);
    // Descriptive name: takes a free highlight for the player and puts it in tick order.
    cHighlight* allocHighlight(unsigned int tick, int player);
    // Descriptive name: gives a player's highlight back to the free ones.
    void freeHighlight(int player, cHighlight* highlight);
    // Descriptive name: deletes a highlight recorder and frees its place.
    void removeSnapShot(cHighlightRecorder* recorder);
    // Gives the first free input cache a new cache, or 0 when all four are taken (SSX 3's addCache).
    cReplayCache* addCache();
    // Deletes the cache (SSX 3's removeCache).
    void removeCache(cReplayCache* cache);
    // Descriptive name: ends the highlight being recorded, and takes in the ones that start inside it.
    void endHighlight();
    // Saves the state of the game in a new frame, put in the order of the ticks; 0 if it did not fit in its block.
    cReplayFrame* saveReplayFrame(int tick, int purgeObjects);
    // Starts playing the highlights of a list, or the whole recording with 0.
    void startReplay(cHighlightPlaylist* playlist);
    // Descriptive name: keeps the state of the game in SaveFrame, to go back to after the replay.
    void saveGameState();
    // Restores the objects saved in a bucket from the frame (SSX 3's restoreBucket takes its arguments the other
    // way round).
    void restoreBucket(cBxReplayFrame* frame, int bucket);
    // Saves how many object nodes the bucket holds, then each node's state.
    void saveBucket(cBxReplayFrame* frame, int bucket);
    void restoreFrame(cReplayFrame* frame);
    void restoreFrame(cBxReplayFrame* frame);
    // Saves which instances are dead (bucket 0xD): their count, then each one's index in the reference table, and
    // makes them again (SSX 3's saveDeadBucket and restoreDeadBucket).
    void saveDeadBucket(cBxReplayFrame* frame);
    void restoreDeadBucket(cBxReplayFrame* frame);
    // Gives the save buffers and clears what a save writes through (SSX 3's initSave, with allocSaveSpace inlined).
    void initSave();
    // Whether the AI should hold still for the current replay state (SSX 3's isPauseAI).
    bool isPauseAI() const;
    void restoreObject(cBxReplayFrame* frame, int bucket);
    // Makes the data the next to write, and adds it to the size and checksum of the save.
    void writeSetup(char* data, int size);
    // Copies as much of the data queued with writeSetup into the write block as still fits.
    void writeBuffered();
    // Descriptive name: sets the highlights that the replay plays, and rewinds.
    void setPlaylist(cHighlightPlaylist* playlist);
    // These two go to the start of the next or the previous frame, unless highlights are played.
    void nextFrame();
    void prevFrame();
    // Goes to the start of the recording, or of the current highlight.
    void rewind();
    // Goes to the last frame, or to the start of the current highlight.
    void lastFrame();
    // The frame that covers a tick, or the last one. Frames that highlights hold are passed over, unless one of the followed
    // player's highlights starts there.
    cReplayFrame* findFrame(unsigned int tick);
    // Plays the replay on by a tick, or puts the game back to the state at the current tick.
    void stepFrame(int restore);
    // The next frame after the one that covers a tick, or the previous one; the same frame if there is none.
    cReplayFrame* findNextFrame(unsigned int tick);
    cReplayFrame* findPrevFrame(unsigned int tick);
    // Goes back to the start of the frame that covers the current tick.
    void rewindFrame();
    // Descriptive name: whether one of the player's highlights starts at the frame.
    int isHighlightFrame(int player, cReplayFrame* frame);
    // Descriptive name: Finds the player's highlight that starts at a tick.
    cHighlight* findHighlight(int player, unsigned int tick);
    // Starts playing the auto replay (the one after a race), unless one is running.
    void startAutoReplay();
    // Ends the auto replay, if one is running, and the replay.
    void stopAutoReplay();
    // Marks the replay as ended; the race ends the recording once this is set.
    void endReplay();
    // The race starts: leaves the pre-race state.
    void startRace();

    // Whether a recording is being played back (SSX 3's name).
    bool isPlayback() const { return State != kGameRecording && State < kPreRace; }
    // SSX 3's name.
    bool isEndOfPlayback() const { return isPlayback() && PlaybackTick == EndRecordTick; }
    // SSX 3's name.
    bool isPlaybackInput() const
    {
        bool input = State == kPlaybackInput;
        return input;
    }
    // Descriptive names, after the states.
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

    // Descriptive names, unless a member has one of SSX 3's.
    /* 0x00 */ cReplayFrame* FirstFrame; // of the recorded ones
    /* 0x04 */ cReplayFrame* FreeFrames; // the list of the free ones
    /* 0x08 */ int MaxFrames; // how many of Frames are in use
    /* 0x0C */ int FrameBlockSize; // the size of a frame's block
    /* 0x10 */ cReplayFrame* LastFrame;
    /* 0x14 */ cReplayFrame* PlaybackFrame;
    /* 0x18 */ cReplayFrame* NextToFree; // where the search for a frame to free goes on
    /* 0x1C */ cReplayFrame* SaveFrame; // the state of the game when the replay started
    /* 0x20 */ tReplayState State;
    /* 0x24 */ int Player; // whom the replay follows
    /* 0x28 */ int Cmd; // tReplayCommand
    /* 0x2C */ unsigned int RecordTick;
    /* 0x30 */ unsigned int EndRecordTick;
    /* 0x34 */ unsigned int PlaybackTick;
    /* 0x38 */ unsigned int SaveFrameTicks; // a frame whose tick is a multiple of this is always kept
    /* 0x3C */ int ShowError; // for how many more ticks the error is shown
    /* 0x40 */ bool ReplayError;
    /* 0x44 */ int Unknown44; // only set to 0
    /* 0x48 */ int NextFrame;
    /* 0x4C */ int Loaded;
    /* 0x50 */ int EndReplay;
    /* 0x54 */ int AutoReplay;
    /* 0x58 */ int FrameOverflow; // the last frame did not fit in its block
    /* 0x5C */ cCameraTrack CameraTracks[kMaxReplayPlayers];
    /* 0x38EC */ cHighlightPlaylist AutoPlaylist; // of the auto replay
    /* 0x391C */ cHighlightPlaylist* Playlist; // the one being played, 0 for none
    /* 0x3920 */ cHighlightRecorder* HighlightRecorders[kMaxReplayPlayers];
    /* 0x3930 */ cReplayCache* Caches[kMaxReplayPlayers];
    /* 0x3940 */ int MaxHighlights[3]; // that a recorder may hold: in all, then by type (tHighlightType)
    /* 0x394C */ int NumHighlights[kMaxReplayPlayers]; // how many of Highlights each player has
    /* 0x395C */ cHighlight* RecordingHighlight; // the one being recorded, 0 for none
    /* 0x3960 */ unsigned int RecordingStartTick; // the tick it was started at, kNoTick at first
    /* 0x3964 */ cHighlight* FreeHighlights; // the list of the free ones
    /* 0x3968 */ cHighlight HighlightPool[kMaxReplayPlayers * kMaxPlayerHighlights];
    /* 0x3DC8 */ cHighlight* Highlights[kMaxReplayPlayers][kMaxPlayerHighlights]; // of each player, in tick order
    /* 0x3E68 */ cReplayFrame Frames[kMaxReplayFrames];
    /* 0x40A8 */ char* WriteBlock; // the block handed to the memory card (SSX 3 name)
    /* 0x40AC */ char* WriteData; // where the next saved bytes go in it (SSX 3 name)
    /* 0x40B0 */ char* WriteTmp; // the temporary write buffer (SSX 3 name)
    /* 0x40B4 */ char* WriteSrc; // the data being saved (SSX 3 name)
    /* 0x40B8 */ tWriteCheckSum WriteCheckSum;
    /* 0x40C0 */ int WriteSrcSize;
    /* 0x40C4 */ int WriteState; // tReplayWriteState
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
    /* 0x40F0 */ unsigned char* WriteCmdCounts; // how long the commands last, to save next
    /* 0x40F4 */ int WriteCmdCountsSize;
    /* 0x40F8 */ tReplayCacheSave* WriteCacheSave; // the cache header to save next (SSX 3 name)
};

// Reads a reference as the readReplayInstance without a node does, and when the saved reference was valid, makes the
// node the active one of the instance, with its saved flags.
tInstanceRecord* readReplayInstance(cBxReplayFrame* unused, cBxObjNode* node, cBxReplayFrame* frame);

#endif /* REPLAY_REPLAY_H */
