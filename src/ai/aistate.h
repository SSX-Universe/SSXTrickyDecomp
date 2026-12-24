// Descriptive file name. The AI's states and the block of them that the replay saves, apart from ai/ai.h: retail has files with
// the AI manager and without the rider's classes (bx/bxobjnode).
#ifndef AI_AISTATE_H
#define AI_AISTATE_H

#include "replay/recordheader.h"

// The names of Tricky's AI states, taken from the strings forceAIState stores.
enum tAIState {
    AIS_Null = 0,
    AIS_PreRace = 1,
    AIS_StartRace = 2,
    AIS_Countdown = 3,
    AIS_Race = 4,
    AIS_EndRace = 5,
    AIS_LoadLesson = 6,
    AIS_PreLesson = 7,
    AIS_RestartLesson = 8,
    AIS_SelectLesson = 9,
    AIS_EndLesson = 10,
    AIS_ReplayEndRace = 11
};

// The part of cAI that the replay saves (RTTI name).
class cAIState : public cReplayRecordHeader {
public:
    // Descriptive name: the seconds since the start, or in showoff those left; below 0 in the countdown.
    /* 0x08 */ float EventTimer;
    /* 0x0C */ int Tick;
    /* 0x10 */ tAIState CurrentAIState;
    /* 0x14 */ tAIState PreviousAIState; // the state whose handler was last entered
};

#endif /* AI_AISTATE_H */
