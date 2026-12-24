#ifndef REPLAY_FRAME_H
#define REPLAY_FRAME_H

#include "common.h"
#include "bx/bxobjnode.h"

// One recorded replay frame, a node of the replay's doubly linked list (SSX 3's cReplayFrame, which is a
// cReplayFramePtr with its list links after the block; Tricky's cBxReplayFrame has no vtable, so they start
// at 0x10).
class cReplayFrame : public cBxReplayFrame {
public:
    cReplayFrame()
    {
        FrameEndTick = 0;
        FrameType = 0;
    }
    ~cReplayFrame() {}
    // Reads a saved frame: its header, then its block (SSX 3's loadFrame).
    bool loadFrame(char** d);

    /* 0x10 */ cReplayFrame* Next;
    /* 0x14 */ cReplayFrame* Prev;
    /* 0x18 */ int FrameEndTick;
    /* 0x1C */ int FrameType;
    /* 0x20 */ unsigned int FrameStartTick; // the tick the frame starts at

    unsigned int getFrameStartTick() const { return FrameStartTick; } // SSX 3 has the same accessor

    // Empties the frame's block and fields (SSX 3's cReplayFrame::clearFrame, older layout).
    void clearFrame();
};

// A frame as the replay saves it: this header, then the block (unnamed; 0x18 bytes, SSX 3's tReplayFrameSave).
struct tReplayFrameSave {
    /* 0x00 */ int Marker;
    /* 0x04 */ int Size; // of the frame's block
    /* 0x08 */ unsigned int Tick; // the frame starts at
    /* 0x0C */ int Unknown0C; // the frame's Unknown18
    /* 0x10 */ int Unknown10; // the frame's Unknown1C
    /* 0x14 */ tFramePtrSave Data;
};

// What a player's record is saved as, before its slots (0x18 bytes).
// Descriptive name: What a highlight recorder is saved as.
struct tHighlightRecorderSave {
    /* 0x00 */ int Marker; // 0x11111114
    /* 0x04 */ int Count;
    /* 0x08 */ unsigned int Ticks[4]; // of each slot's frame
};

// A slot as the replay saves it (0x20 bytes).
// Descriptive name: What a highlight is saved as.
struct tHighlightSave {
    /* 0x00 */ int Marker; // 0x11111115
    /* 0x04 */ int Type;
    /* 0x08 */ unsigned int Tick; // of the slot's frame, -1 for none
    /* 0x0C */ int Unknown04;
    /* 0x10 */ float Unknown0C;
    /* 0x14 */ float Unknown10;
    /* 0x18 */ int Index; // of the frame in the replay's list
    /* 0x1C */ int Player;
};

// A slot of the replay's per-player tables at 0x3DC8: it keeps a frame, a position in a run of
// frames and two floats, and sits in a free list while unused (owner -1).
// Descriptive name: A highlight of the replay: its first frame, its length and its scores.
class cHighlight {
public:
    cHighlight() {}
    ~cHighlight() {}
    void func_001956C8()
    {
        clearFrame();
        func_00193A78();
    }
    void func_00193A78();
    void func_001956C0() { func_00193A78(); }
    // Descriptive name: the highlight's score of a type.
    float getScore(int which);
    // Descriptive name: Clears the highlight's frame pointer.
    void clearFrame();
    // Descriptive name: sets the highlight's length, from its start to a second after now.
    void setLength(int frames);
    void func_00193B00(char** data);
    bool func_00193BD0(char** data);

    // Descriptive name: The replay frame the highlight starts at.
    /* 0x00 */ cReplayFrame* Frame;
    /* 0x04 */ int Unknown04;
    // Descriptive name: The kind of the highlight.
    /* 0x08 */ int Type;
    /* 0x0C */ float Unknown0C;
    /* 0x10 */ float Unknown10;
    // Descriptive name: The next free highlight.
    /* 0x14 */ cHighlight* NextFree; // the next free slot
    // Descriptive name: The player the highlight belongs to, -1 while it is free.
    /* 0x18 */ int Player; // the owning player, -1 when free
};

// What the replay keeps for each of up to four players (the replay holds them at 0x3920): the frame
// being marked, four more frames, and a frame it holds a count on.
// Descriptive name: Marks the highlights of one player and holds the best ones.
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
    void func_001932F8();
    // Descriptive name: begins a highlight of a type at the last frame.
    void begin(int value);
    // Descriptive name: ends the highlight that has begun, and keeps it if it is good enough.
    void end();
    // Descriptive name: which of the held highlights a new one should replace, or -1 for none.
    int findSlotFor(cHighlight* slot);
    // Descriptive name: keeps the highlight that has begun if there is a place for it, else gives it up.
    void keepHighlight();
    // Descriptive name: the index of the held highlight with the lowest score of a type, or -1.
    int findWorst(int which);
    // Descriptive name: writes the recorder: a header, then each highlight.
    void save(char** data);
    // Descriptive name: reads what save wrote.
    bool load(char** data);
    // Descriptive name: how many highlights of a type a player may hold.
    int getLimit(int which);
    // Descriptive name: how many of the held highlights are of a type.
    int countType(int type);
    // Forgets a frame.
    // Descriptive name: drops a highlight from the recorder.
    void forgetHighlight(cHighlight* slot);

    // Descriptive name: The player whose highlights are marked.
    /* 0x00 */ int Player;
    // Descriptive name: The highlight that is being marked, 0 for none.
    /* 0x04 */ cHighlight* Current;
    // Descriptive name: The highlights that are held.
    /* 0x08 */ cHighlight* Highlights[4];
    /* 0x18 */ cReplayFrame* Unknown18;
};

#endif /* REPLAY_FRAME_H */
