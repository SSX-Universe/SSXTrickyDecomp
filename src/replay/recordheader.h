#ifndef REPLAY_RECORDHEADER_H
#define REPLAY_RECORDHEADER_H

// What every state that a replay frame saves starts with: the base of the *State classes (RTTI name, type-info function
// 0x15AD18). It has no virtual functions. Size 0x8.
class cReplayRecordHeader {
public:
    /* 0x0 */ int StateSize;   // the size of the whole state when written
    /* 0x4 */ int StateMarker; // a number for the kind of state, from 0xDEADBEF1 up, when written
};

#endif /* REPLAY_RECORDHEADER_H */
