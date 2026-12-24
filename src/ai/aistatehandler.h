// Descriptive file name. The handlers aren't in ai/ai.h because that's an interface header (#pragma interface): the unit
// that implements it emits the vtable of every class in it, and retail has none for cAIStateHandler itself.
#ifndef AI_AISTATEHANDLER_H
#define AI_AISTATEHANDLER_H

class cAI;

// The AI state handlers (RTTI names). Each is a vtable pointer, apart from the pre-race and end-of-race
// handlers; they live inside the cAI.
class cAIStateHandler {
public:
    // Retail has a body for OnLoseState only, among the copies of inline functions in ai/aistate.
    virtual void OnGainState(cAI& ai) = 0;
    virtual void OnLoseState(cAI& ai) {}
    virtual void OnUpdate(cAI& ai) = 0;
};

class cPreRaceHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
    virtual void OnLoseState(cAI& ai);
    virtual void OnUpdate(cAI& ai);

    // Descriptive name: whether one of the players has one of the two lowest ranks.
    int isBeginner(cAI& ai);

    /* 0x4 */ int State; // the step of the sequence
};

class cStartRaceHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
    virtual void OnLoseState(cAI& ai);
    virtual void OnUpdate(cAI& ai);
};

class cCountdownHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
    virtual void OnLoseState(cAI& ai);
    virtual void OnUpdate(cAI& ai);
};

class cRaceHandler : public cAIStateHandler {
public:
    void func_00115100(cAI& ai);
    void func_00115A80(cAI& ai);
    virtual void OnGainState(cAI& ai);
    virtual void OnUpdate(cAI& ai);
};

// The step the end of a race is at (descriptive names; cEndRaceHandler::OnUpdate goes through them). An enum and not an
// int, because retail reads the riders' count past the stores to it.
enum tEndRaceStep {
    kEndRaceStep0 = 0,
    kEndRaceStep1 = 1,
    kEndRaceStep2 = 2,
    kEndRaceStep3 = 3,
    kEndRaceStep4 = 4,
    kEndRaceStep5 = 5,
    kEndRaceStep6 = 6,
    kEndRaceStep7 = 7,
    kEndRaceStep8 = 8,
    kEndRaceStep9 = 9,
    kEndRaceStep10 = 10,
    kEndRaceStep11 = 11,
    kEndRaceStep12 = 12,
    kEndRaceStep13 = 13,
    kEndRaceStep14 = 14
};

// A mode of tRaceLoadList, which says what camera animation and riders to load (descriptive names).
enum tRaceLoadModeId {
    kRaceLoadMode0 = 0,
    kRaceLoadMode1 = 1,
    kRaceLoadMode2 = 2,
    kRaceLoadMode3 = 3,
    kRaceLoadMode4 = 4,
    kRaceLoadMode5 = 5,
    kRaceLoadMode6 = 6,
    kRaceLoadMode7 = 7,
    kRaceLoadMode8 = 8,
    kRaceLoadMode9 = 9,
    kRaceLoadMode10 = 10,
    kRaceLoadMode11 = 11,
    kRaceLoadMode12 = 12,
    kRaceLoadMode13 = 13,
    kRaceLoadMode14 = 14,
    kRaceLoadModeNone = 0x10
};

class cEndRaceHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
    virtual void OnLoseState(cAI& ai);
    virtual void OnUpdate(cAI& ai);

    // Descriptive name: clears which rider each computer rider is paired with.
    void clearTargets(cAI& ai);
    void func_00113BF0(cAI& ai);
    // Descriptive name: stops the replay behind the results and starts the event again from its first heat.
    void restart(cAI& ai);
    void func_00113CE8(cAI& ai);
    // Descriptive name: stops the replay behind the results and goes to the next heat, or ends the event.
    void goOn(cAI& ai);

    /* 0x4 */ tEndRaceStep Unknown04; // the step of the sequence
    /* 0x8 */ tRaceLoadModeId Unknown08; // the camera animations to play first and second
    /* 0xC */ tRaceLoadModeId Unknown0C;
};

// The lesson handlers and the replay one are defined in other files.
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
    virtual void OnGainState(cAI& ai);
    virtual void OnLoseState(cAI& ai);
    virtual void OnUpdate(cAI& ai);
};
class cEndLessonHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
    virtual void OnUpdate(cAI& ai);
};
class cReplayEndRaceHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
    virtual void OnUpdate(cAI& ai);
};

#endif /* AI_AISTATEHANDLER_H */
