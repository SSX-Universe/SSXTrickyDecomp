#ifndef REPLAY_REPLAY_H
#define REPLAY_REPLAY_H

#include "common.h"
#include "replay/frame.h"
#include "replay/replaycache.h"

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
// The replay: SSX 3's cReplay, in an older layout. Its state is the same enumeration (9 StartAutoReplay,
// 10 PreRace, 11 StartRace, 13 ReplayEnd), and its code sits with the replay strings ("Frame Block",
// "ReplayCache", "WriteBlock"). It is the object at game+0x40.
class cReplay {
public:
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
    void func_00192058(int player, cReplayFrame* frame);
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
    /* 0x391C */ void* Unknown391C;
    /* 0x3920 */ cUnknown193118* Unknown3920[4];
    /* 0x3930 */ cReplayCache* Caches[4];
};

#endif /* REPLAY_REPLAY_H */
