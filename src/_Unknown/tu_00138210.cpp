#include "common.h"
#ifdef SKIP_ASM
#include "ai/ai.h"
#include "string.h"
#include "replay/frame.h"
#include "ui/overlaycolours.h"

unsigned int func_0023D4D8(); // a random number

// Descriptive name: whether a roll of 0 to 99, less 16, comes out below a rider's skill.
static inline bool rollSkill(int skill)
{
    return static_cast<int>(func_0023D4D8() % 100 - 16) < skill;
}

// Descriptive name: a value kept inside a range, as clampTrack in object/railmannode.cpp does for integers.
static inline float clamp(float value, float low, float high)
{
    return value < low ? low : (value > high ? high : value);
}

// The input word a computer rider makes each frame, in place of the pad's. Each handler fills it in its own way.
union tComputerInput {
    struct {
        unsigned int Unknown0 : 1;
        unsigned int Unknown1 : 6;
        unsigned int Unknown7 : 6;
        unsigned int Unknown13 : 10;
        unsigned int Unknown23 : 2;
        unsigned int Unknown25 : 7;
    } Ground;
    struct {
        unsigned int Unknown0 : 1;
        unsigned int Unknown1 : 1;
        unsigned int Unknown2 : 1;
        unsigned int Unknown3 : 1;
        unsigned int Unknown4 : 1;
        int Unknown5 : 6;
        int Unknown11 : 6;
        int Unknown17 : 6;
        unsigned int Unknown23 : 9;
    } Air;
    struct {
        int Unknown0 : 6;
        unsigned int Unknown6 : 26;
    } Rail;
    struct {
        unsigned int Unknown0 : 8;
        int Unknown8 : 6;
        unsigned int Unknown14 : 18;
    } Sit;
};

// Saved immediately after the boarder handler, starting at 0x860.
class cComputerState {
public:
    /* 0x00 */ int StateSize;
    /* 0x04 */ int StateMarker;
    /* 0x08 */ float Unknown868;
    /* 0x0C */ float Unknown86C;
    /* 0x10 */ float Unknown870;
    /* 0x14 */ float Unknown874;
    /* 0x18 */ int Unknown878;
    /* 0x1C */ int Unknown87C;
    /* 0x20 */ int Unknown880;
    /* 0x24 */ int Unknown884;
    /* 0x28 */ float Unknown888;
    /* 0x2C */ float Unknown88C;
    /* 0x30 */ int Unknown890;
    /* 0x34 */ int Unknown894;
    /* 0x38 */ int Unknown898;
    /* 0x3C */ short HandlerIndex;
    /* 0x3E */ char Unknown89E[2];
};

class cComputer : public cBoarderHandler, public cComputerState {
public:
    typedef void (cComputer::*Handler)(tComputerInput*);
    cComputer(const int bucket);
    virtual ~cComputer();
    float func_001372F8(const t4vect& vector);
    void func_001383B0();
    virtual void func_00116AB8();
    virtual float func_00122E20();
    void func_001389C8(tComputerInput* input);
    void func_001384B8(tComputerInput* input);
    void func_00138628(tComputerInput* input);
    void func_001387E8(tComputerInput* input);
    void func_001389C0(tComputerInput* input);
    void func_00138AC0(tComputerInput* input);
    void func_00138B60(tComputerInput* input);
    void func_00138BB8(tComputerInput* input);
    void func_00138D60(tComputerInput* input);
    int func_00139210();
    bool func_001392A8(float* angle, int* passed, int* left, int* right);
    bool func_001393E0(float* angle, int* passed);
    int func_001394E0(int* value);
    bool func_00139928(int index);
    void func_00139D58(int left, int right);
    int func_00139AB8();
    float func_0013A0F0();
    void func_00139F60(tComputerInput* input);
    void func_0013A028(tComputerInput* input);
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
extern int D_0032DE8C; // the current mode number (0-9)
#endif

INCLUDE_ASM("_Unknown/tu_00138210", __9cComputerii);
#ifdef SKIP_ASM
// 93.7%, see doc/problematic_functions.md
cComputer::cComputer(const int bucket) : cBoarderHandler(bucket)
{
    func_001383B0();
}
#endif

INCLUDE_ASM("_Unknown/tu_00138210", func_001383B0__9cComputer);
#ifdef SKIP_ASM
// 96.3%, see doc/problematic_functions.md
void cComputer::func_001383B0()
{
    Unknown87C = 0;
    Unknown880 = 0;
    Unknown884 = 0;
    Unknown41C = 0;
    Unknown888 = 0.0f;
    Unknown88C = 0.0f;
    Unknown878 = 26;
    Unknown868 = 0.0f;
    Unknown894 = 0;
    Unknown898 = 0;
    func_0013A2B0();
    Unknown890 = -1;
    Unknown86C = Unknown870;
    CurrentHandler = D_0031D318[1];
    HandlerIndex = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00138210", func_00116AB8__9cComputer);
#ifdef SKIP_ASM
void cComputer::func_00116AB8()
{
    func_001383B0();
    cBoarder::func_00116AB8();
}
#endif

INCLUDE_ASM("_Unknown/tu_00138210", func_00122E20__9cComputer);
#ifdef SKIP_ASM
// 92.7%, see doc/problematic_functions.md
float cComputer::func_00122E20()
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

INCLUDE_ASM("_Unknown/tu_00138210", func_001384B8__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
void cComputer::func_001384B8(tComputerInput* input)
{
    MEM_fill(input, 0, sizeof(tComputerInput));
    func_0011CFF0(func_0013A0F0());
    switch (Unknown428) {
    case 5:
        input->Air.Unknown5 = 31;
        break;
    case 2:
    case 3:
    case 4:
    case 7:
    case 11:
    case 12:
    case 18:
        func_001389C8(input);
        break;
    case 14:
        func_001387E8(input);
        break;
    case 13:
        func_00138AC0(input);
        break;
    case 10:
        func_001389C0(input);
        break;
    case 16:
        func_00138D60(input);
        break;
    case 19:
        func_00138B60(input);
        break;
    case 20:
        input->Ground.Unknown0 = func_00139AB8();
        break;
    case 15:
        func_00138BB8(input);
        break;
    case 8:
        func_00138628(input);
        break;
    case 9:
    case 17:
        input->Rail.Unknown0 = 31;
        break;
    case 1:
    case 6:
    case 21:
    case 22:
        break;
    }
    func_0013A220();
}
#endif

INCLUDE_ASM("_Unknown/tu_00138210", func_00138628__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
// Leans one way before the start, the other for the second half of the countdown, then away from the last side.
void cComputer::func_00138628(tComputerInput* input)
{
    float left = -D_00337C58->Unknown730->Unknown1C->Unknown08;
    if (left < (Unknown86C == 1.0f ? 30.0f : Unknown86C / 3.2585914f * 30.0f)) {
        input->Rail.Unknown0 = 31;
        return;
    }
    if (left < (Unknown86C == 1.0f ? 60.0f : Unknown86C / 3.2585914f * 60.0f)) {
        input->Rail.Unknown0 = -31;
        return;
    }
    if (Unknown238.Vector.X == Unknown238.Vector.Z || Unknown868 == 0.0f) {
        if (Unknown238.Vector.X > 0.0f) {
            Unknown868 = -1.0f;
        } else {
            Unknown868 = 1.0f;
        }
    }
    input->Rail.Unknown0 = static_cast<int>(Unknown868 * 31.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_00138210", func_001387E8__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
void cComputer::func_001387E8(tComputerInput* input)
{
    tPathEventNode** events;
    int mask = 0;
    int count = Unknown57A4->getEventsInRange(Unknown340, Unknown344 + 50.0f, &events, &mask, 0);
    for (int i = 0; i < count; i++) {
        if (events[i]->Type == 25) {
            if (mask & 0x2000000) {
                if (~static_cast<t4Vector&>(Unknown150) < Unknown868 - 138.88889f) {
                    input->Air.Unknown3 = 1;
                }
                input->Air.Unknown1 = 1;
            }
            break;
        }
    }
    input->Air.Unknown17 = static_cast<int>(func_001372F8(Unknown360) * 31.0f);
    input->Air.Unknown5 = static_cast<int>(Unknown888 * 31.0f);
    input->Air.Unknown11 = static_cast<int>(Unknown88C * 31.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_00138210", func_001389C0__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
void cComputer::func_001389C0(tComputerInput* input)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00138210", func_001389C8__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
// 95.6%, see doc/problematic_functions.md
void cComputer::func_001389C8(tComputerInput* input)
{
    input->Ground.Unknown0 = func_00139AB8();
    int value;
    if (func_001394E0(&value)) {
        if (value) {
            input->Ground.Unknown23 = 3;
        } else {
            input->Ground.Unknown23 = 1;
        }
    }
    (this->*CurrentHandler)(input);
}
#endif

INCLUDE_ASM("_Unknown/tu_00138210", func_00138AC0__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
void cComputer::func_00138AC0(tComputerInput* input)
{
    Unknown884 = 1;
    Unknown87C = 0;
    Unknown880 = 0;
    if (Unknown57B0.Unknown08 < 0.5f) {
        input->Sit.Unknown8 = static_cast<int>(-func_001372F8(Unknown360) * 31.0f);
        Unknown878 = 26;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00138210", func_00138B60__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
void cComputer::func_00138B60(tComputerInput* input)
{
    input->Ground.Unknown1 = 0;
    input->Ground.Unknown7 = 0;
    input->Ground.Unknown0 = func_00139AB8();
}
#endif

INCLUDE_ASM("_Unknown/tu_00138210", func_00138BB8__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
// 92.3%, see doc/problematic_functions.md
void cComputer::func_00138BB8(tComputerInput* input)
{
    int passed;
    int left;
    int right;
    if (func_001392A8(&Unknown868, &passed, &left, &right) && passed) {
        input->Air.Unknown1 = 1;
        func_00139D58(left, right);
        return;
    }
    float turn = clamp(-Unknown198 * 2.0f, -1.0f, 1.0f);
    float size = __builtin_fabsf(turn);
    if (size > 0.1f) {
        input->Air.Unknown5 = static_cast<int>(turn * 31.0f);
    } else if (rollSkill(Unknown464->Unknown1D)) {
        input->Air.Unknown3 = 1;
        if (Unknown888 == 0.0f) {
            Unknown888 = turn;
        }
        float away = Unknown888 < 0.0f ? 1.0f : -1.0f;
        input->Air.Unknown5 = static_cast<int>(away * 31.0f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00138210", func_00138D60__9cComputerP14tComputerInput);

INCLUDE_ASM("_Unknown/tu_00138210", func_00139210__9cComputer);
#ifdef SKIP_ASM
int cComputer::func_00139210()
{
    tPathEventNode** events;
    int mask = 0;
    int count = Unknown57A4->getEventsInRange(Unknown340, Unknown344 + 0.0f,
                                                     &events, &mask, 0);
    for (int i = 0; i < count; i++) {
        if (events[i]->Type == 27) {
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00138210", func_001392A8__9cComputerPfPiT2T2);
#ifdef SKIP_ASM
bool cComputer::func_001392A8(float* angle, int* passed, int* left, int* right)
{
    tPathEventNode** events;
    int mask = 0;
    int count = Unknown57A4->getEventsInRange(Unknown340, Unknown344 + 300.0f, &events, &mask, 0);
    for (int i = 0; i < count; i++) {
        if (events[i]->Type == 25) {
            int arg = events[i]->Arg;
            *angle = (arg >> 2) * 27.777777f;
            *left = (arg >> 1) & 1;
            *right = arg & 1;
            *passed = events[i]->ParamStart <= Unknown344;
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("_Unknown/tu_00138210", func_001393E0__9cComputerPfPi);
#ifdef SKIP_ASM
bool cComputer::func_001393E0(float* angle, int* passed)
{
    tPathEventNode** events;
    int mask = 0;
    int count = Unknown57A4->getEventsInRange(Unknown340, Unknown344 + 600.0f, &events, &mask, 0);
    for (int i = 0; i < count; i++) {
        if (events[i]->Type == 26) {
            *angle = events[i]->Arg * 27.777777f;
            *passed = Unknown344 >= events[i]->ParamStart;
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("_Unknown/tu_00138210", func_001394E0__9cComputerPi);

INCLUDE_ASM("_Unknown/tu_00138210", func_001396C8);

INCLUDE_ASM("_Unknown/tu_00138210", func_00139928__9cComputeri);
#ifdef SKIP_ASM
bool cComputer::func_00139928(int index)
{
    if (D_0032DE8C == 0) {
        return true;
    }
    bool ret = false;
    if (Unknown118 != 0 && Unknown120 == index) {
        switch (Unknown124) {
        case 0:
            break;
        case 1:
            if (Unknown128 == 0) {
                ret = true;
            }
            break;
        case 2:
            ret = true;
            break;
        }
    }
    return ret;
}
#endif

INCLUDE_ASM("_Unknown/tu_00138210", func_001399A8);

INCLUDE_ASM("_Unknown/tu_00138210", func_00139A30);

INCLUDE_ASM("_Unknown/tu_00138210", func_00139AB8__9cComputer);

INCLUDE_ASM("_Unknown/tu_00138210", func_00139D58__9cComputerii);
#ifdef SKIP_ASM
// Picks what the rider does in the next jump: a trick for the better riders, and which ways it spins.
void cComputer::func_00139D58(int left, int right)
{
    int spin = 0;
    Unknown878 = 26;
    if (left || right) {
        spin = rollSkill(Unknown464->Unknown1D);
    }
    Unknown87C = spin;
    Unknown880 = (func_0023D4D8() % 100) * (Unknown86C == 1.0f ? 0.0f : 1.0f - Unknown86C / 14.454015f) > 20.0f;
    Unknown884 = 0;
    if (rollSkill(Unknown464->Unknown1D)) {
        Unknown878 = func_0011D368();
    } else {
        Unknown878 = 26;
    }
    if (Unknown87C) {
        Unknown888 = left ? 1.0f : 0.0f;
        Unknown88C = right ? 1.0f : 0.0f;
        if (func_0023D4D8() & 1) {
            Unknown888 = -Unknown888;
        }
        if (func_0023D4D8() & 1) {
            Unknown88C = -Unknown88C;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00138210", func_00139F60__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
// 94.0%, see doc/problematic_functions.md
void cComputer::func_00139F60(tComputerInput* input)
{
    float scale = Unknown86C == 1.0f ? 1.0f : Unknown86C / 2.211699f;
    if (~static_cast<t4Vector&>(Unknown150) < 833.3333f) {
        scale = 1.0f;
    }
    input->Air.Unknown11 = static_cast<int>(scale * 31.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_00138210", func_0013A028__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
// 96.0%, see doc/problematic_functions.md
void cComputer::func_0013A028(tComputerInput* input)
{
    float scale = Unknown86C == 1.0f ? 1.0f : Unknown86C / 2.211699f;
    if (~static_cast<t4Vector&>(Unknown150) < 833.3333f) {
        scale = 1.0f;
    }
    input->Air.Unknown11 = static_cast<int>(scale * 31.0f);
    input->Air.Unknown3 = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00138210", func_0013A0F0__9cComputer);

INCLUDE_ASM("_Unknown/tu_00138210", func_0013A220__9cComputer);
#ifdef SKIP_ASM
void cComputer::func_0013A220()
{
    cAIUnknown730* game = D_00337C58->Unknown730;
    if (game->Unknown1C->Tick % 60 == 0) {
        int index = Unknown100;
        if (index < 0) {
            Unknown86C = Unknown870;
        } else if (game->func_001814A8(index)->Unknown110 < Unknown110) {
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

INCLUDE_ASM("_Unknown/tu_00138210", _GLOBAL_$I$__9cComputerii);

INCLUDE_ASM("_Unknown/tu_00138210", func_0013A5A0__9cComputeri);

INCLUDE_ASM("_Unknown/tu_00138210", __tf9cComputer);

INCLUDE_ASM("_Unknown/tu_00138210", _$_9cComputer);
#ifdef SKIP_ASM
// 89.8%, see doc/problematic_functions.md
cComputer::~cComputer()
{
}
#endif
