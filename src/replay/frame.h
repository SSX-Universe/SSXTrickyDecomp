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

// What a player's record is saved as, before its slots (unnamed; 0x18 bytes).
struct tUnknown193118Save {
    /* 0x00 */ int Marker; // 0x11111114
    /* 0x04 */ int Count;
    /* 0x08 */ unsigned int Ticks[4]; // of each slot's frame
};

// A slot as the replay saves it (unnamed; 0x20 bytes).
struct tUnknown193A78Save {
    /* 0x00 */ int Marker; // 0x11111115
    /* 0x04 */ int Type;
    /* 0x08 */ unsigned int Tick; // of the slot's frame, -1 for none
    /* 0x0C */ int Unknown04;
    /* 0x10 */ float Unknown0C;
    /* 0x14 */ float Unknown10;
    /* 0x18 */ int Index; // of the frame in the replay's list
    /* 0x1C */ int Player;
};

// A slot of the replay's per-player tables at 0x3DC8 (unnamed): it keeps a frame, a position in a run of
// frames and two floats, and sits in a free list while unused (owner -1).
class cUnknown193A78 {
public:
    cUnknown193A78() {}
    ~cUnknown193A78() {}
    void func_001956C8()
    {
        clearFrame();
        func_00193A78();
    }
    void func_00193A78();
    void func_001956C0() { func_00193A78(); }
    float func_00193AA0(int which);
    // Descriptive name: Clears the highlight's frame pointer.
    void clearFrame();
    void func_00193AD8(int frames);
    void func_00193B00(char** data);
    bool func_00193BD0(char** data);

    /* 0x00 */ cReplayFrame* Unknown00;
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int Unknown08;
    /* 0x0C */ float Unknown0C;
    /* 0x10 */ float Unknown10;
    /* 0x14 */ cUnknown193A78* Unknown14; // the next free slot
    /* 0x18 */ int Unknown18; // the owning player, -1 when free
};

// What the replay keeps for each of up to four players (unnamed; the replay holds them at 0x3920): the frame
// being marked, four more frames, and a frame it holds a count on.
class cUnknown193118 {
public:
    cUnknown193118(int player);
    ~cUnknown193118();
    void func_00193198();
    void func_001931D0();
    void func_001932E8();
    void func_001932F0();
    void func_001932F8();
    void func_00193370(int value);
    void func_00193448();
    int func_001935D8(cUnknown193A78* slot);
    void func_001937D0();
    int func_001934F0(int which);
    void func_001938C8(char** data);
    bool func_001939A0(char** data);
    int func_00193250(int which);
    int func_001932A8(int type);
    // Forgets a frame.
    void func_001938A0(cUnknown193A78* slot);

    /* 0x00 */ int Unknown00;
    /* 0x04 */ cUnknown193A78* Unknown04;
    /* 0x08 */ cUnknown193A78* Unknown08[4];
    /* 0x18 */ cReplayFrame* Unknown18;
};

#endif /* REPLAY_FRAME_H */
