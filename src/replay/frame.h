#ifndef REPLAY_FRAME_H
#define REPLAY_FRAME_H

#include "common.h"
#include "bx/bxobjnode.h"

// One recorded replay frame, a node of the replay's doubly linked list (SSX 3's cReplayFrame, which is a
// cReplayFramePtr with its list links after the block; Tricky's cBxReplayFrame has no vtable, so they start
// at 0x10).
class cReplayFrame : public cBxReplayFrame {
public:
    /* 0x10 */ cReplayFrame* Next;
    /* 0x14 */ cReplayFrame* Prev;
    /* 0x18 */ int Unknown18;
    /* 0x1C */ int Unknown1C;
    /* 0x20 */ unsigned int Unknown20; // the tick the frame starts at
    /* 0x24 */ char Unknown24[0x1C];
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
    // Forgets a frame.
    void func_001938A0(cReplayFrame* frame);

    /* 0x00 */ int Unknown00;
    /* 0x04 */ cReplayFrame* Unknown04;
    /* 0x08 */ cReplayFrame* Unknown08[4];
    /* 0x18 */ cReplayFrame* Unknown18;
};

#endif /* REPLAY_FRAME_H */
