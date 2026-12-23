#include "common.h"
#ifdef SKIP_ASM
#include "_Unknown/tu_00138210.h"
#include "ai/ai.h"
#include "string.h"
#include "main/gamedata.h"
#include "main/loadmodules.h"
#include "math/eamath.h"
#include "replay/frame.h"
#include "ui/overlaycolours.h"

unsigned int func_0023D4D8(); // a random number

// Descriptive name: whether a roll of 0 to 99, less 16, comes out below a rider's skill.
static inline bool rollSkill(int skill)
{
    return static_cast<int>(func_0023D4D8() % 100 - 16) < skill;
}

// Descriptive name: -1, 0 or 1, for a direction's sign with a dead zone of a half around zero.
static inline int direction(float value)
{
    return value < -0.5f ? -1 : (value > 0.5f ? 1 : 0);
}

// Descriptive name: which side to hit a rider on. Inlined in retail: written in place, func_001389C8 drops to 95.65%.
static inline void setAttack(tComputerInput* input, unsigned int side) { input->Ground.Unknown23 = side; }

// Descriptive name: a value kept inside a range, as clampTrack in object/railmannode.cpp does for integers.
static inline float clamp(float value, float low, float high)
{
    return value < low ? low : (value > high ? high : value);
}

extern int D_0032DEA4;
#endif

INCLUDE_ASM("_Unknown/tu_00138210", __9cComputerii);
#ifdef SKIP_ASM
cComputer::cComputer(const int bucket) : cBoarderHandler(bucket)
{
    func_001383B0();
}
#endif

INCLUDE_ASM("_Unknown/tu_00138210", func_001383B0__9cComputer);
#ifdef SKIP_ASM
void cComputer::func_001383B0()
{
    Unknown87C = 0;
    Unknown880 = 0;
    Unknown884 = 0;
    Unknown41C = tUnknown41C_0;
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
float cComputer::func_00122E20()
{
    if (!D_0032DEA4) {
        return 0.0f;
    }
    if (Unknown86C != 1.0f) {
        return Unknown86C / 1.104f;
    }
    return 1.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_00138210", func_00122E50__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
void cComputer::func_00122E50(tComputerInput* input)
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
    if (Unknown238.X == Unknown238.Z || Unknown868 == 0.0f) {
        if (Unknown238.X > 0.0f) {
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
    input->Air.Unknown17 = static_cast<int>(calcTurn(Unknown360) * 31.0f);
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
void cComputer::func_001389C8(tComputerInput* input)
{
    input->Ground.Unknown0 = func_00139AB8();
    int value;
    if (func_001394E0(&value)) {
        if (value) {
            setAttack(input, 3);
        } else {
            setAttack(input, 1);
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
        input->Sit.Unknown8 = static_cast<int>(-calcTurn(Unknown360) * 31.0f);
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
    float turn = clamp(-Unknown190.Vector.Z * 2.0f, -1.0f, 1.0f);
    float size = EA::Math::fAbs(turn);
    if (size > 0.1f) {
        input->Air.Unknown5 = static_cast<int>(turn * 31.0f);
    } else if (rollSkill(Unknown464->Unknown0E[15])) {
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
#ifdef SKIP_ASM
// Holds the spin and flip until there is only time left to land them, picks the trick, and steers when neither is on.
void cComputer::func_00138D60(tComputerInput* input)
{
    float time = Unknown57B0.Unknown08;
    if (Unknown87C) {
        if (Unknown88C != 0.0f) {
            int angle = static_cast<int>(Unknown1D4 * 57.295776f);
            if (angle < 0) {
                angle = -angle;
            }
            angle %= 360;
            if (angle < 5 || angle > 340) {
                if (time < 6.2831855f / __builtin_fabsf(Unknown5AE0->Unknown770)) {
                    Unknown88C = 0.0f;
                }
            }
        }
        if (Unknown888 != 0.0f) {
            int half = Unknown420 == 2 ? 360 : 180;
            int angle = static_cast<int>(Unknown1D0 * 57.295776f);
            if (angle < 0) {
                angle = -angle;
            }
            angle %= half;
            if (angle > half - 20 || angle < 5) {
                if (time < half * 0.017453292f / EA::Math::fAbs(Unknown5AE0->Unknown76C)) {
                    Unknown888 = 0.0f;
                }
            }
        }
    }
    if (Unknown878 == 26) {
        if (Unknown884) {
            float limit = 0.8f / (Unknown464->Unknown0E[6] * 0.8057834f * 0.003921569f + 0.78212035f);
            if (Unknown57B0.Unknown4C > limit && time > limit) {
                Unknown878 = func_0011D368();
                Unknown884 = 0;
            }
        }
    } else if (Unknown880) {
        if (time < 0.3f) {
            Unknown878 = 26;
        }
    } else {
        if (time < 0.8f / (Unknown464->Unknown0E[6] * 0.8057834f * 0.003921569f + 0.78212035f)) {
            Unknown878 = 26;
        }
    }
    input->Spin.Unknown12 = direction(Unknown888);
    input->Spin.Unknown14 = direction(Unknown88C);
    input->Spin.Unknown0 = Unknown878;
    if (Unknown878 == 26 && Unknown888 == 0.0f && Unknown88C == 0.0f) {
        input->Spin.Unknown20 = direction(-calcTurn(Unknown360));
        t4Vector vector = Unknown57B0.Unknown30;
        input->Spin.Unknown22 = direction(-calcTilt(vector));
    }
}
#endif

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
#ifdef SKIP_ASM
// Whether another rider is close enough beside this one, and on which side.
bool cComputer::func_001394E0(int* value)
{
    if (Unknown46C0.func_0015EEC0(1) == 21) {
        return false;
    }
    cGame* game = D_00337C58->Unknown730;
    if (game->Unknown1C->Tick % 6) {
        return false;
    }
    for (int i = 0; i < game->Unknown1C->Unknown88; i++) {
        if (i != Unknown460 && Slots[i].Unknown00 < 200.0f) {
            float angle = minradian(Unknown1B0 - Slots[i].Unknown04);
            float size = __builtin_fabsf(angle);
            if (size > 0.5235988f && size < 2.6179938f) {
                bool busy = false;
                if (Unknown118 != 0 && Unknown120 == i) {
                    // Retail has the empty case 0: without it the test for values below 1 is gone.
                    switch (Unknown124) {
                    case 0:
                        break;
                    case 1:
                        busy = true;
                        break;
                    case 2:
                        busy = true;
                        break;
                    }
                }
                if (busy) {
                    *value = angle > 0.0f;
                    return true;
                }
            }
        }
    }
    return false;
}
#endif

INCLUDE_ASM("_Unknown/tu_00138210", func_001396C8__9cComputerPi);
#ifdef SKIP_ASM
// Keeps or picks the rider to go for: the nearest one, with those behind counted as further away.
bool cComputer::func_001396C8(int* value)
{
    if (Unknown890 >= 0) {
        if (Slots[Unknown890].Unknown00 > 1050.0f || Unknown348 > 600.0f) {
            Unknown890 = -1;
        }
    }
    if (Unknown890 < 0 && Unknown348 < 540.0f && D_00337C58->Unknown730->Unknown1C->Tick % 12 == 0) {
        float best = 1e10f;
        for (int i = 0; i < D_00337C58->Unknown730->Unknown1C->Unknown88; i++) {
            if (i != Unknown460) {
                float distance = Slots[i].Unknown00;
                if (!(distance > 700.0f)) {
                    int hit = func_00139928(i);
                    float ahead = func_00250E98(minradian(Slots[i].Unknown04 - Unknown1B0));
                    if (hit) {
                        distance *= __builtin_fabsf(ahead) + 1.0f;
                    } else {
                        distance *= 1.0f - ahead;
                    }
                    if (distance <= best) {
                        *value = hit;
                        best = distance;
                        Unknown890 = i;
                    }
                }
            }
        }
    }
    return Unknown890 >= 0;
}
#endif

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

INCLUDE_ASM("_Unknown/tu_00138210", func_001399A8__9cComputer);
#ifdef SKIP_ASM
int cComputer::func_001399A8()
{
    int index = Unknown100;
    if (index >= 0) {
        tAIUnknownSlot* slot = &Slots[index];
        if (slot->Unknown00 * func_00250E98(slot->Unknown04 - Unknown370 + 3.1415927f) < Unknown104) {
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00138210", func_00139A30__9cComputer);
#ifdef SKIP_ASM
int cComputer::func_00139A30()
{
    int index = Unknown100;
    if (index >= 0) {
        tAIUnknownSlot* slot = &Slots[index];
        if (slot->Unknown00 * func_00250E98(slot->Unknown04 - Unknown370 + 3.1415927f) > Unknown108) {
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00138210", func_00139AB8__9cComputer);
#ifdef SKIP_ASM
// Whether the rider has been stuck, or going the wrong way, for long enough to be put back on the course.
bool cComputer::func_00139AB8()
{
    float angle = minradian(Unknown370 - Unknown1B0);
    if (Unknown890 < 0 && EA::Math::fAbs(angle) > 1.0471976f) {
        Unknown898++;
    } else {
        Unknown898 = 0;
    }
    bool wrong = Unknown898 > 60;
    if (Unknown424 == MS_Wipeout) {
        wrong = false;
        Unknown894++;
    } else if (Unknown424 == MS_Railslide && Unknown898 > 0) {
        return true;
    } else if (D_0032DE8C == 0) {
        if (Unknown348 < 1500.0f) {
            Unknown894 = 0;
        } else {
            Unknown894++;
        }
    } else if (Unknown424 == MS_Air || Unknown424 == MS_WipeoutRecover || Unknown348 < 1000.0f) {
        wrong = false;
        Unknown894 = 0;
        if (Unknown424 == MS_Air && Unknown57B0.Unknown4C > 30.0f) {
            return true;
        }
    } else {
        Unknown894++;
    }
    bool stuck = false;
    if (wrong) {
        stuck = true;
    } else {
        float time = Unknown894;
        if ((Unknown86C == 1.0f ? time : time * (Unknown86C / 31.410845f)) > 222.0f) {
            stuck = true;
        }
    }
    switch (Unknown428) {
    case 19:
    case 20:
        stuck = (stuck || func_001399A8()) && !func_00139A30();
        break;
    default:
        stuck = stuck && Unknown890 < 0;
        break;
    }
    return stuck;
}
#endif

INCLUDE_ASM("_Unknown/tu_00138210", func_00139D58__9cComputerii);
#ifdef SKIP_ASM
// Picks what the rider does in the next jump: a trick for the better riders, and which ways it spins.
void cComputer::func_00139D58(int left, int right)
{
    int spin = 0;
    Unknown878 = 26;
    if (left || right) {
        spin = rollSkill(Unknown464->Unknown0E[15]);
    }
    Unknown87C = spin;
    Unknown880 = (func_0023D4D8() % 100) * (Unknown86C == 1.0f ? 0.0f : 1.0f - Unknown86C / 14.454015f) > 20.0f;
    Unknown884 = 0;
    if (rollSkill(Unknown464->Unknown0E[15])) {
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
void cComputer::func_00139F60(tComputerInput* input)
{
    float scale;
    if (Unknown86C == 1.0f) {
        scale = 1.0f;
    } else {
        scale = Unknown86C / 2.211699f;
    }
    if (~static_cast<t4Vector&>(Unknown150) < 833.3333f) {
        scale = 1.0f;
    }
    input->Air.Unknown11 = static_cast<int>(scale * 31.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_00138210", func_0013A028__9cComputerP14tComputerInput);
#ifdef SKIP_ASM
void cComputer::func_0013A028(tComputerInput* input)
{
    float scale;
    if (Unknown86C == 1.0f) {
        scale = 1.0f;
    } else {
        scale = Unknown86C / 2.211699f;
    }
    if (~static_cast<t4Vector&>(Unknown150) < 833.3333f) {
        scale = 1.0f;
    }
    input->Air.Unknown11 = static_cast<int>(scale * 31.0f);
    input->Air.Unknown3 = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00138210", func_0013A0F0__9cComputer);
#ifdef SKIP_ASM
// How fast the rider should go for how far ahead the rider he follows is.
float cComputer::func_0013A0F0()
{
    int index = Unknown100;
    if (index < 0) {
        return 1.0f;
    }
    tAIUnknownSlot* slot = &Slots[index];
    float ahead = -slot->Unknown00 * func_00250E98(slot->Unknown04 - Unknown370);
    float speed;
    if (ahead < Unknown104) {
        speed = ((ahead - Unknown104) / Unknown104 + 1.0f) * 1.1359849f;
    } else if (ahead > Unknown108) {
        speed = 1.0f / (ahead - Unknown108);
        speed *= 2.0487268f;
    } else {
        speed = 1.0f;
    }
    return clamp(speed, 0.70005476f, 1.5022597f);
}
#endif

INCLUDE_ASM("_Unknown/tu_00138210", func_0013A220__9cComputer);
#ifdef SKIP_ASM
void cComputer::func_0013A220()
{
    cGame* game = D_00337C58->Unknown730;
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
#ifdef SKIP_ASM
// The rider's two skill factors for the mode, the round and the difficulty.
void cComputer::func_0013A2B0()
{
    tAIUnknownRoster* roster = D_0032B390.getRoster();
    if (roster->Unknown320 == 4) {
        int round = roster->Unknown330 & 0xFFFF;
        unsigned int heat = static_cast<unsigned int>(roster->Unknown330) >> 16;
        if (round == 0) {
            Unknown874 = 0.40481392f;
            Unknown870 = 0.75485283f;
        } else if (round == 1) {
            Unknown874 = 0.7084023f;
            Unknown870 = 0.9092155f;
        } else {
            Unknown874 = 0.95130837f;
            Unknown870 = 1.0f;
        }
        float scale = 1.0f;
        // Retail has all eight cases, with the same value: its jump table has eight equal entries, and with the labels
        // stacked on one body the compiler makes no table.
        switch (heat) {
        case 0:
            scale = 1.0f;
            break;
        case 1:
            scale = 1.0f;
            break;
        case 2:
            scale = 1.0f;
            break;
        case 3:
            scale = 1.0f;
            break;
        case 4:
            scale = 1.0f;
            break;
        case 5:
            scale = 1.0f;
            break;
        case 6:
            scale = 1.0f;
            break;
        case 7:
            scale = 1.0f;
            break;
        }
        Unknown874 *= scale;
        Unknown870 *= scale;
    } else if (roster->Unknown320 == 2) {
        if (roster->Unknown338 == 0) {
            Unknown874 = 0.27413622f;
            Unknown870 = 0.6069216f;
        } else if (roster->Unknown338 == 1) {
            Unknown874 = 0.65664715f;
            Unknown870 = 0.87232536f;
        } else {
            Unknown874 = 0.94908917f;
            Unknown870 = 1.0f;
        }
    } else {
        Unknown874 = 0.50875026f;
        Unknown870 = 1.0f;
    }
    if (Unknown874 > 1.0f) {
        Unknown874 = 1.0f;
    }
    if (Unknown870 > 1.0f) {
        Unknown870 = 1.0f;
    }
}
#endif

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

INCLUDE_RODATA("_Unknown/tu_00138210", D_0036A910);

INCLUDE_RODATA("_Unknown/tu_00138210", D_0036A9C0);

INCLUDE_ASM("_Unknown/tu_00138210", __tf9cComputer);

INCLUDE_ASM("_Unknown/tu_00138210", _$_9cComputer);
#ifdef SKIP_ASM
cComputer::~cComputer()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00138210", func_0013A758);

INCLUDE_ASM("_Unknown/tu_00138210", func_0013A760);

INCLUDE_ASM("_Unknown/tu_00138210", func_0013A768__Fv);
#ifdef SKIP_ASM
void func_0013A768()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00138210", func_0013A770__Fv);
#ifdef SKIP_ASM
void func_0013A770()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00138210", func_0013A778__Fv);
#ifdef SKIP_ASM
void func_0013A778()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00138210", func_0013A780__Fv);
#ifdef SKIP_ASM
void func_0013A780()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00138210", func_0013A788);

INCLUDE_RODATA("_Unknown/tu_00138210", D_0036AA88);

INCLUDE_ASM("_Unknown/tu_00138210", __tf14cComputerState);
