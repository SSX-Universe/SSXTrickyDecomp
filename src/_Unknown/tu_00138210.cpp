#include "common.h"
#ifdef SKIP_ASM
#include "ai/ai.h"
#include "replay/frame.h"

struct tComputerInput { // descriptive name
    unsigned int Unknown0 : 1;
    unsigned int Unknown1 : 6;
    unsigned int Unknown7 : 6;
    unsigned int Unknown13 : 10;
    unsigned int Unknown23 : 2;
    unsigned int Unknown25 : 7;
};

// Saved immediately after the boarder handler, starting at 0x860.
class cComputerState {
public:
    /* 0x00 */ int StateSize;
    /* 0x04 */ int StateMarker;
    /* 0x08 */ int Unknown868;
    /* 0x0C */ float Unknown86C;
    /* 0x10 */ float Unknown870;
    /* 0x14 */ float Unknown874;
    /* 0x18 */ int Unknown878;
    /* 0x1C */ int Unknown87C;
    /* 0x20 */ int Unknown880;
    /* 0x24 */ int Unknown884;
    /* 0x28 */ int Unknown888;
    /* 0x2C */ int Unknown88C;
    /* 0x30 */ int Unknown890;
    /* 0x34 */ int Unknown894;
    /* 0x38 */ int Unknown898;
    /* 0x3C */ short HandlerIndex;
    /* 0x3E */ char Unknown89E[2];
};

class cComputer : public cBoarderHandler, public cComputerState {
public:
    typedef void (cComputer::*Handler)(tComputerInput*);
    float func_001372F8(const t4vect& vector);
    void func_001383B0();
    void func_00138438();
    float func_00138460();
    void func_001389C8(tComputerInput* input);
    void func_00138AC0(unsigned int* input);
    void func_00138B60(tComputerInput* input);
    int func_00139210();
    int func_001394E0(int* value);
    int func_00139AB8();
    void func_0013A220();
    void func_0013A2B0();
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    virtual void readFromReplayFrame(cBxReplayFrame* data);
    void func_0013A5A0(int index);

    /* 0x8A0 */ Handler CurrentHandler;
};

extern cComputer::Handler D_0031D318[];

// Inlined into readFromReplayFrame; the compiler also emits the out-of-line copy at 0x13A5A0.
inline void cComputer::func_0013A5A0(int index)
{
    CurrentHandler = D_0031D318[index];
    HandlerIndex = index;
}

extern int D_0032DEA4;
#endif

INCLUDE_ASM("_Unknown/tu_00138210", func_00138210);

INCLUDE_ASM("_Unknown/tu_00138210", func_001383B0__9cComputer);
#ifdef SKIP_ASM
// 96.4%, see doc/problematic_functions.md
void cComputer::func_001383B0()
{
    Unknown87C = 0;
    Unknown880 = 0;
    Unknown884 = 0;
    Unknown888 = 0;
    Unknown88C = 0;
    Unknown868 = 0;
    Unknown894 = 0;
    Boarder->Unknown41C = 0;
    Unknown878 = 26;
    Unknown898 = 0;
    func_0013A2B0();
    Unknown890 = -1;
    Unknown86C = Unknown870;
    CurrentHandler = D_0031D318[1];
    HandlerIndex = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00138210", func_00138438__9cComputer);
#ifdef SKIP_ASM
void cComputer::func_00138438()
{
    func_001383B0();
    Boarder->cBoarder::func_00116AB8();
}
#endif

INCLUDE_ASM("_Unknown/tu_00138210", func_00138460__9cComputer);
#ifdef SKIP_ASM
// 79.1%, see doc/problematic_functions.md
float cComputer::func_00138460()
{
    if (!D_0032DEA4) {
        return 0.0f;
    }
    if (Unknown86C == 1.0f) {
        return 1.0f;
    }
    return Unknown86C / 1.104f;
}
#endif

INCLUDE_ASM("_Unknown/tu_00138210", func_001384B8);

INCLUDE_ASM("_Unknown/tu_00138210", func_00138628);

INCLUDE_ASM("_Unknown/tu_00138210", func_001387E8);

void func_001389C0()
{
}

INCLUDE_ASM("_Unknown/tu_00138210", func_001389C8__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
// 95.6%, see doc/problematic_functions.md
void cComputer::func_001389C8(tComputerInput* input)
{
    input->Unknown0 = func_00139AB8();
    int value;
    if (func_001394E0(&value)) {
        if (value) {
            input->Unknown23 = 3;
        } else {
            input->Unknown23 = 1;
        }
    }
    (this->*CurrentHandler)(input);
}
#endif

INCLUDE_ASM("_Unknown/tu_00138210", func_00138AC0__9cComputerPUi);
#ifdef SKIP_ASM
// 92.6%, see doc/problematic_functions.md
void cComputer::func_00138AC0(unsigned int* input)
{
    Unknown884 = 1;
    Unknown87C = 0;
    Unknown880 = 0;
    if (Boarder->Unknown57B0.Unknown08 < 0.5f) {
        int value = static_cast<int>(-func_001372F8(Boarder->Unknown360) * 31.0f);
        *input = (*input & ~0x3F00) | ((value & 0x3F) << 8);
        Unknown878 = 26;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00138210", func_00138B60__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
void cComputer::func_00138B60(tComputerInput* input)
{
    input->Unknown1 = 0;
    input->Unknown7 = 0;
    input->Unknown0 = func_00139AB8();
}
#endif

INCLUDE_ASM("_Unknown/tu_00138210", func_00138BB8);

INCLUDE_ASM("_Unknown/tu_00138210", func_00138D60);

INCLUDE_ASM("_Unknown/tu_00138210", func_00139210__9cComputer);
#ifdef SKIP_ASM
// 88.4%, see doc/problematic_functions.md
int cComputer::func_00139210()
{
    tPathEventNode** events;
    int mask = 0;
    int count = Boarder->Unknown57A4->getEventsInRange(Boarder->Unknown340, Boarder->Unknown344 + 0.0f,
                                                     &events, &mask, 0);
    for (int i = 0; i < count; i++) {
        if (events[i]->Type == 27) {
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00138210", func_001392A8);

INCLUDE_ASM("_Unknown/tu_00138210", func_001393E0);

INCLUDE_ASM("_Unknown/tu_00138210", func_001394E0__9cComputerPi);

INCLUDE_ASM("_Unknown/tu_00138210", func_001396C8);

INCLUDE_ASM("_Unknown/tu_00138210", func_00139928);

INCLUDE_ASM("_Unknown/tu_00138210", func_001399A8);

INCLUDE_ASM("_Unknown/tu_00138210", func_00139A30);

INCLUDE_ASM("_Unknown/tu_00138210", func_00139AB8__9cComputer);

INCLUDE_ASM("_Unknown/tu_00138210", func_00139D58);

INCLUDE_ASM("_Unknown/tu_00138210", func_00139F60);

INCLUDE_ASM("_Unknown/tu_00138210", func_0013A028);

INCLUDE_ASM("_Unknown/tu_00138210", func_0013A0F0);

INCLUDE_ASM("_Unknown/tu_00138210", func_0013A220__9cComputer);
#ifdef SKIP_ASM
void cComputer::func_0013A220()
{
    cAIUnknown730* game = D_00337C58->Unknown730;
    if (game->Unknown1C->Tick % 60 == 0) {
        int index = Boarder->Slots[5].Unknown10;
        if (index < 0) {
            Unknown86C = Unknown870;
        } else if (game->func_001814A8(index)->Unknown110 < Boarder->Unknown110) {
            Unknown86C = Unknown870;
        } else {
            Unknown86C = Unknown874;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00138210", func_0013A2B0__9cComputer);

INCLUDE_ASM("_Unknown/tu_00138210", writeToReplayFrame__9cComputerP14cBxReplayFrame);
#ifdef SKIP_ASM
void cComputer::writeToReplayFrame(cBxReplayFrame* data)
{
    cBoarderHandler::writeToReplayFrame(data);
    cComputerState* state = this;
    state->StateSize = sizeof(cComputerState);
    state->StateMarker = 0xDEADBEFD;
    data->write(reinterpret_cast<const char*>(state), sizeof(cComputerState));
}
#endif

INCLUDE_ASM("_Unknown/tu_00138210", readFromReplayFrame__9cComputerP14cBxReplayFrame);
#ifdef SKIP_ASM
void cComputer::readFromReplayFrame(cBxReplayFrame* data)
{
    cBoarderHandler::readFromReplayFrame(data);
    data->read(reinterpret_cast<char*>(static_cast<cComputerState*>(this)), sizeof(cComputerState));
    func_0013A5A0(HandlerIndex);
}
#endif

INCLUDE_ASM("_Unknown/tu_00138210", func_0013A520);

INCLUDE_ASM("_Unknown/tu_00138210", func_0013A5A0__9cComputeri);

INCLUDE_ASM("_Unknown/tu_00138210", __tf9cComputer);

INCLUDE_ASM("_Unknown/tu_00138210", func_0013A628);
