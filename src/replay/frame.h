#ifndef REPLAY_FRAME_H
#define REPLAY_FRAME_H

#include "common.h"
#include "bx/bxobjnode.h"

// Descriptive names: what a highlight shows.
enum tHighlightType {
    kHighlight_None = 0,
    kHighlight_Trick = 1,
    kHighlight_Wipeout = 2,
};

// Descriptive names: what the parts of a saved replay start with.
enum tReplaySaveMark {
    kSaveMark_FrameBlock = 0x11111111,
    kSaveMark_Cache = 0x11111112,
    kSaveMark_Frame = 0x11111113,
    kSaveMark_Recorder = 0x11111114,
    kSaveMark_Highlight = 0x11111115,
};

enum { kNoTick = 0xFFFFFFFF }; // descriptive name
enum { kMaxHeldHighlights = 4 }; // descriptive name: how many highlights a recorder has room for

// One recorded replay frame, a node of the replay's doubly linked list (SSX 3's cReplayFrame, which is a
// cReplayFramePtr with its list links after the block; Tricky's cBxReplayFrame has no vtable, so they start
// at 0x10).
class cReplayFrame : public cBxReplayFrame {
public:
    cReplayFrame()
    {
        HoldCount = 0;
        FrameType = 0;
    }
    ~cReplayFrame() {}
    // Reads a saved frame, its header, then its block, and moves the pointer past it (SSX 3's name).
    bool loadFrame(char** data);
    // Empties the frame's block and fields (SSX 3's name).
    void clearFrame();
    unsigned int getFrameStartTick() const { return FrameStartTick; } // SSX 3's name

    /* 0x10 */ cReplayFrame* Next;
    /* 0x14 */ cReplayFrame* Prev;
    /* 0x18 */ int HoldCount; // descriptive name: how many highlights use the frame; it is kept while there are any
    /* 0x1C */ int FrameType; // not 0 for a frame that is always kept
    /* 0x20 */ unsigned int FrameStartTick; // the tick the frame starts at
};

// A frame as the replay saves it: this header, then the block (SSX 3's name). Size 0x18.
struct tReplayFrameSave {
    /* 0x00 */ int Marker; // kSaveMark_Frame
    /* 0x04 */ int Size; // of the frame's block
    /* 0x08 */ unsigned int Tick; // the frame starts at
    /* 0x0C */ int HoldCount;
    /* 0x10 */ int FrameType;
    /* 0x14 */ tFramePtrSave Data;
};

// Descriptive name: what a highlight recorder is saved as, before its highlights. Size 0x18.
struct tHighlightRecorderSave {
    /* 0x00 */ int Marker; // kSaveMark_Recorder
    /* 0x04 */ int Count;
    /* 0x08 */ unsigned int Ticks[kMaxHeldHighlights]; // where each highlight starts
};

// Descriptive name: what a highlight is saved as. Size 0x20.
struct tHighlightSave {
    /* 0x00 */ int Marker; // kSaveMark_Highlight
    /* 0x04 */ int Type; // tHighlightType
    /* 0x08 */ unsigned int Tick; // where it starts, kNoTick for none
    /* 0x0C */ int Length;
    /* 0x10 */ float TrickScore;
    /* 0x14 */ float WipeoutScore;
    /* 0x18 */ int Index; // of its first frame among the saved ones, -1 for none
    /* 0x1C */ int Player;
};

// Descriptive name: a highlight of the replay: its first frame, its length and its scores.
class cHighlight {
public:
    cHighlight() {}
    ~cHighlight() {}
    // Descriptive name: empties the highlight when the replay is reset.
    void purge()
    {
        clearFrame();
        clear();
    }
    // Descriptive name: empties the highlight.
    void clear();
    // Descriptive name: gets the highlight ready for use.
    void init() { clear(); }
    // Descriptive name: the highlight's score of a type.
    float getScore(int type);
    // Descriptive name: forgets the frame the highlight starts at.
    void clearFrame();
    // Descriptive name: sets the highlight's length, from its start to a second after now.
    void setLength(int startTick);
    // Descriptive name: writes the highlight, and moves the pointer past it.
    void save(char** data);
    // Descriptive name: reads what save wrote.
    bool load(char** data);

    // Descriptive names.
    /* 0x00 */ cReplayFrame* Frame; // it starts at
    /* 0x04 */ int Length; // in ticks
    /* 0x08 */ int Type; // tHighlightType
    /* 0x0C */ float TrickScore;
    /* 0x10 */ float WipeoutScore; // the speed of the crash
    /* 0x14 */ cHighlight* NextFree; // the next one in the list of free highlights
    /* 0x18 */ int Player; // it belongs to, -1 while it is free
};

// Descriptive name: marks the highlights of one player during the race and holds the best ones.
class cHighlightRecorder {
public:
    cHighlightRecorder(int player);
    ~cHighlightRecorder();
    // Descriptive name: empties the recorder.
    void clear();
    // Descriptive name: gives the recorder's highlights back to the replay.
    void freeHighlights();
    // Descriptive name: gives the recorder's highlights back to the replay.
    void reset();
    // Descriptive name: gives up the highlight that has begun.
    void cancel();
    // Descriptive name: lets go of the highlight that has begun and of its frame.
    void dropCurrent();
    // Descriptive name: begins a highlight of a type at the frame before the last one.
    void begin(int type);
    // Descriptive name: ends the highlight that has begun, and keeps it if it is good enough.
    void end();
    // Descriptive name: which of the held highlights a new one should replace, or -1 for none.
    int findSlotFor(cHighlight* highlight);
    // Descriptive name: keeps the highlight that has begun if there is a place for it, else gives it up.
    void keepHighlight();
    // Descriptive name: the index of the held highlight with the lowest score of a type, or -1.
    int findWorst(int type);
    // Descriptive name: writes the recorder: a header, then each highlight.
    void save(char** data);
    // Descriptive name: reads what save wrote.
    bool load(char** data);
    // Descriptive name: how many highlights of a type a player may hold.
    int getLimit(int type);
    // Descriptive name: how many of the held highlights are of a type.
    int countType(int type);
    // Descriptive name: drops a highlight from the recorder.
    void forgetHighlight(cHighlight* highlight);

    // Descriptive names.
    /* 0x00 */ int Player; // whose highlights it marks
    /* 0x04 */ cHighlight* Current; // the highlight that has begun, 0 for none
    /* 0x08 */ cHighlight* Highlights[kMaxHeldHighlights]; // the ones that are held, 0 for none
    /* 0x18 */ cReplayFrame* HeldFrame; // the frame that Current starts at
};

#endif /* REPLAY_FRAME_H */
