// Descriptive file name.
#ifndef AI_AISTATEHANDLER_H
#define AI_AISTATEHANDLER_H

class cAI;

// The AI state handlers (RTTI names). Each is a vtable pointer, apart from the pre-race and end-of-race
// handlers; they live inside the cAI.
class cAIStateHandler {
public:
    // Retail has a body for OnLoseState only, among the copies of inline functions in ai/ai.
    virtual void OnGainState(cAI& ai) = 0;
    virtual void OnLoseState(cAI& ai) {}
    virtual void OnUpdate(cAI& ai) = 0;
};

// The step the time before a race is at (descriptive names; cPreRaceHandler::OnUpdate goes through them).
enum tPreRaceStep {
    kPreRace_CameraPreLoad = 0, // the camera's "PreLoad" script
    kPreRace_PreLoading = 1,
    kPreRace_LoadedScene = 2, // the scenes, see tRaceLoadModeId
    kPreRace_LoadedSceneLoading = 3,
    kPreRace_LoadedSceneStart = 4,
    kPreRace_LoadedScenePlaying = 5,
    kPreRace_CourseScene = 6,
    kPreRace_CourseSceneLoading = 7,
    kPreRace_CourseSceneStart = 8,
    kPreRace_CourseScenePlaying = 9,
    kPreRace_GateScene = 10,
    kPreRace_GateSceneLoading = 11,
    kPreRace_GateSceneStart = 12,
    kPreRace_GateScenePlaying = 13,
    kPreRace_PutAtGate = 14, // the riders go to the gate, and the first overlay is shown
    kPreRace_PutAtGateLoading = 15,
    kPreRace_Help = 16, // the help overlay for beginners is up
    kPreRace_NextRace = 17, // the overlay of the next race is up
    kPreRace_EndScenes = 18,
    kPreRace_EndScenesLoading = 19,
    kPreRace_StartRace = 20,
    kPreRace_Done = 21
};

class cPreRaceHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
    virtual void OnLoseState(cAI& ai);
    virtual void OnUpdate(cAI& ai);

    // Descriptive name: whether one of the players has one of the two lowest ranks.
    int isBeginner(cAI& ai);

    /* 0x4 */ int State; // tPreRaceStep
};

// The lesson handlers are defined in main/lessonman.
class cLoadLessonHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
    virtual void OnLoseState(cAI& ai) {}
    virtual void OnUpdate(cAI& ai);
};
class cPreLessonHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
    virtual void OnLoseState(cAI& ai) {}
    virtual void OnUpdate(cAI& ai);
};
class cRestartLessonHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
    virtual void OnLoseState(cAI& ai) {}
    virtual void OnUpdate(cAI& ai);
};
class cSelectLessonHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai) {}
    virtual void OnLoseState(cAI& ai) {}
    virtual void OnUpdate(cAI& ai) {}
};
class cEndLessonHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
    virtual void OnUpdate(cAI& ai);
};

class cCountdownHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
    virtual void OnLoseState(cAI& ai);
    virtual void OnUpdate(cAI& ai);
};

class cStartRaceHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
    virtual void OnLoseState(cAI& ai);
    virtual void OnUpdate(cAI& ai);
};

class cRaceHandler : public cAIStateHandler {
public:
    // Both names are SSX 3's, where the functions belong to cAI: puts the riders into their places, and works out how far apart
    // they are.
    void UpdateRankingPlacement(cAI& ai);
    void UpdateGroupAI(cAI& ai);
    virtual void OnGainState(cAI& ai);
    virtual void OnUpdate(cAI& ai);
};

// The step the end of a race is at (descriptive names; cEndRaceHandler::OnUpdate goes through them). An enum and not an
// int, because retail reads the riders' count past the stores to it.
enum tEndRaceStep {
    kEndRace_RivalScene = 0, // the scene with the rival who went for the player most, if one did
    kEndRace_RivalSceneLoading = 1,
    kEndRace_RivalSceneStart = 2,
    kEndRace_RivalScenePlaying = 3,
    kEndRace_ResultScene = 4, // the scene of the player who has won or lost
    kEndRace_ResultSceneLoading = 5,
    kEndRace_ResultSceneStart = 6,
    kEndRace_ResultScenePlaying = 7,
    kEndRace_ShowResults = 8, // the overlay for the records, what is unlocked or the results
    kEndRace_ResultsLoading = 9,
    kEndRace_AutoReplay = 10, // the replay behind the results
    kEndRace_Restart = 11,
    kEndRace_WatchReplay = 12, // the player has asked for the replay
    kEndRace_GoOn = 14 // to the next heat of the circuit
};

// A mode of tRaceLoadList, which says what camera animation and riders to load. Descriptive names, after the views that the
// tables of raceopening_data.inc give each (kRaceViewNames). The rivals are counted in the order of the roster.
enum tRaceLoadModeId {
    kRaceLoadMode_Loaded = 0, // RaceLoaded, FreeLoaded, ShowLoaded
    kRaceLoadMode_Course = 1, // STG_VEN_1, STG_COM_1, PIPE_VEN; our reading of VEN, not certain
    kRaceLoadMode_Gate = 2, // GAT_6COM_1, GAT_SO, CRD_1
    kRaceLoadMode_Win = 3, // FL_WIN_1 and on
    kRaceLoadMode_Lose = 4, // FL_LOS_1 and on
    kRaceLoadMode_PlayerVsRival0 = 5, // inferred from FL_USR_VS_EDD and on: the table for these has no view
    kRaceLoadMode_PlayerVsRival1 = 6,
    kRaceLoadMode_PlayerVsRival2 = 7,
    kRaceLoadMode_PlayerVsRival3 = 8,
    kRaceLoadMode_PlayerVsRival4 = 9,
    kRaceLoadMode_RivalVsPlayer0 = 10, // FL_EDD_VS_USR and on
    kRaceLoadMode_RivalVsPlayer1 = 11,
    kRaceLoadMode_RivalVsPlayer2 = 12,
    kRaceLoadMode_RivalVsPlayer3 = 13,
    kRaceLoadMode_RivalVsPlayer4 = 14,
    kRaceLoadMode_None = 0x10
};

class cEndRaceHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
    virtual void OnLoseState(cAI& ai);
    virtual void OnUpdate(cAI& ai);

    // Descriptive name: clears which rider each computer rider is paired with.
    void clearTargets(cAI& ai);
    // Descriptive name: stops the replay behind the results and has OnUpdate ride the same race again.
    void restartSameRace(cAI& ai);
    // Descriptive name: stops the replay behind the results and starts the event again from its first heat.
    void restart(cAI& ai);
    // Descriptive name: stops the replay behind the results and has OnUpdate show it with its menu.
    void watchReplay(cAI& ai);
    // Descriptive name: stops the replay behind the results and goes to the next heat, or ends the event.
    void goOn(cAI& ai);

    // Descriptive names.
    /* 0x4 */ tEndRaceStep Step;
    /* 0x8 */ tRaceLoadModeId FirstScene; // with a rival, kRaceLoadMode_None if no rival went far enough
    /* 0xC */ tRaceLoadModeId SecondScene; // of the player who has won or lost
};

class cReplayEndRaceHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai) {}
    virtual void OnUpdate(cAI& ai) {}
};

#endif /* AI_AISTATEHANDLER_H */
