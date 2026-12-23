// Descriptive file name. The handlers aren't in ai/ai.h because that's an interface header (#pragma interface): the unit
// that implements it emits the vtable of every class in it, and retail has none for cAIStateHandler itself.
#ifndef AI_AISTATEHANDLER_H
#define AI_AISTATEHANDLER_H

class cAI;

// The AI state handlers (RTTI names). Each is a vtable pointer, apart from the pre-race and end-of-race
// handlers; they live inside the cAI.
class cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
    virtual void OnLoseState(cAI& ai);
    virtual void OnUpdate(cAI& ai);
};

class cPreRaceHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
    virtual void OnLoseState(cAI& ai);
    virtual void OnUpdate(cAI& ai);

    int func_00112AF0(cAI& ai);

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
    virtual void OnLoseState(cAI& ai);
    virtual void OnUpdate(cAI& ai);
};

class cEndRaceHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
    virtual void OnLoseState(cAI& ai);
    virtual void OnUpdate(cAI& ai);

    void func_00115A30(cAI& ai);
    void func_00113BF0(cAI& ai);
    void func_00113C60(cAI& ai);
    void func_00113CE8(cAI& ai);
    void func_00113D58(cAI& ai);

    /* 0x4 */ int Unknown04; // the step of the sequence
    /* 0x8 */ int Unknown08; // the camera animations to play first and second (tRaceLoadList modes, 0x10 for none)
    /* 0xC */ int Unknown0C;
};

// The lesson handlers and the replay one are defined in other files.
class cLoadLessonHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
    virtual void OnLoseState(cAI& ai);
    virtual void OnUpdate(cAI& ai);
};
class cPreLessonHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
    virtual void OnLoseState(cAI& ai);
    virtual void OnUpdate(cAI& ai);
};
class cRestartLessonHandler : public cAIStateHandler {
public:
    virtual void OnGainState(cAI& ai);
    virtual void OnLoseState(cAI& ai);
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
