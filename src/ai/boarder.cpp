// Descriptive file name (the real one isn't known).
#include "common.h"
#include "ai/ai.h"
#include "sound/bxaudio.h"
#include "realmem.h"
#include "ai/aiworld.h"

// An unnamed table: three groups of 15 records of four words for each of the entries' Unknown5C.
extern int D_00333098[][3][60];
unsigned int func_0023D4D8();
bool func_00196858(int arg, float value);
void* func_00260CB8(cAIUnknownRefMan* man, unsigned short first, unsigned short second, unsigned short third);
// Unnamed functions of the rider's controls and handlers: they write and read what they keep at the address
// they are given to a replay frame.
// The controls' own functions the handler dispatches to by state, with the control object they work on.
void func_00108378(void* object);
void func_0010A0D8(void* object);
void func_0010B0D0(void* object);
void func_0010AFE0(void* object);
void func_0010C2F0(void* object);
void func_001102C8(void* object);
void func_00104388(void* object);
void func_001033C0(void* object);
void func_00104178(void* object);
void func_00104688(void* object);
void func_00106140(void* object);
void func_00104780(void* object);
void func_00104790(void* object);
void func_00104E38(void* object);
void func_001055A8(void* object);
void func_001075F0(void* object);
void func_001029D0(void* object);
void func_00108190(void* object);
void func_00108280(void* object);
void func_00106A48(void* object);
void func_00108368(void* object);
void func_0010AEC8(void* object);
void func_0010B090(void* object);
void func_0010D680(void* object);
void func_00110290(void* object);
void func_00108310(void* object, int previous);
void func_00109858(void* object, int previous);
void func_0010B068(void* object, int previous);
void func_0010C198(void* object, int previous);
void func_00110260(void* object, int previous);
void func_00104190(void* object, int previous);
void func_00102FB0(void* object, int previous);
void func_00103EB8(void* object, int previous);
void func_00106600(void* object, int previous);
void func_00105D80(void* object, int previous);
void func_00105F48(void* object, int previous);
void func_00106228(void* object, int previous);
void func_00104788(void* object, int previous);
void func_001049F8(void* object, int previous);
void func_001000B8(void* object, int previous);
void func_00105070(void* object, int previous);
void func_00106DC8(void* object, int previous);
void func_00100598(void* object, int previous);
void func_00108110(void* object, int previous);
void func_00106500(void* object, int previous);
void func_00106A88(void* object, int previous);
void func_00106A40(void* object);
void func_001041B0(void* object);
void func_00102FC8(void* object);
void func_00104030(void* object);
void func_001043F8(void* object);
void func_00106668(void* object);
void func_00105DC0(void* object);
void func_00105F58(void* object);
void func_001062B0(void* object);
void func_001046B0(void* object);
void func_00104800(void* object);
void func_00104E68(void* object);
void func_001000E0(void* object);
void func_001050E8(void* object);
void func_001073E0(void* object);
void func_00100908(void* object);
void func_00105BC0(void* object);
void func_00105C60(void* object);
void func_00108140(void* object);
void func_00108198(void* object);
void func_00106540(void* object);
void func_00106A90(void* object);
void func_00109668(void* object, cBxReplayFrame* frame);
void func_0010AED8(void* object, cBxReplayFrame* frame);
void func_0010C060(void* object, cBxReplayFrame* frame);
void func_001101C0(void* object, cBxReplayFrame* frame);
void func_00110770(void* object, cBxReplayFrame* frame);
void func_001043B8(void* object, cBxReplayFrame* frame);
void func_00103E78(void* object, cBxReplayFrame* frame);
void func_00106A00(void* object, cBxReplayFrame* frame);
void func_001061E8(void* object, cBxReplayFrame* frame);
void func_00105030(void* object, cBxReplayFrame* frame);
void func_00100558(void* object, cBxReplayFrame* frame);
void func_00105AD0(void* object, cBxReplayFrame* frame);
void func_00108050(void* object, cBxReplayFrame* frame);
void func_00102DC0(void* object, cBxReplayFrame* frame);
void func_00106CD8(void* object, cBxReplayFrame* frame);
void func_00109690(void* object, cBxReplayFrame* frame);
void func_0010AF00(void* object, cBxReplayFrame* frame);
void func_0010C088(void* object, cBxReplayFrame* frame);
void func_00110218(void* object, cBxReplayFrame* frame);
void func_00110798(void* object, cBxReplayFrame* frame);
void func_001043E0(void* object, cBxReplayFrame* frame);
void func_00103EA0(void* object, cBxReplayFrame* frame);
void func_00106A28(void* object, cBxReplayFrame* frame);
void func_00106210(void* object, cBxReplayFrame* frame);
void func_00105058(void* object, cBxReplayFrame* frame);
void func_00100580(void* object, cBxReplayFrame* frame);
void func_00105AF8(void* object, cBxReplayFrame* frame);
void func_00108078(void* object, cBxReplayFrame* frame);
void func_00102DE8(void* object, cBxReplayFrame* frame);
void func_00106D00(void* object, cBxReplayFrame* frame);

// The record the unnamed global D_00337FB8 hands out (unnamed).
class tAIUnknown337FB8Record {
public:
    /* 0x00 */ char Unknown00[0x38];
    /* 0x38 */ float Unknown38;
};
class cAIUnknown337FB8 {
public:
    tAIUnknown337FB8Record* func_00197EF0();
    int func_00198688(int record);
    int func_001986D8(int record);

    /* 0x00 */ char Unknown00[4];
    /* 0x04 */ int Unknown04; // the address of the table of 0x40-byte records
    /* 0x08 */ char Unknown08[4];
    /* 0x0C */ int Unknown0C; // the address of the table of 0x3C-byte records
};
extern cAIUnknown337FB8 D_00337FB8;

INCLUDE_ASM("ai/boarder", __8cBoarder);

INCLUDE_ASM("ai/boarder", _$_8cBoarder);
#ifdef SKIP_ASM
cBoarder::~cBoarder()
{
    func_00116A18(1);
}
#endif

INCLUDE_ASM("ai/boarder", func_00116A18__8cBoarderi);
#ifdef SKIP_ASM
void cBoarder::func_00116A18(int flag)
{
    Unknown79C.func_002070A8();
    if (flag) {
        Unknown46C0.func_0015EE30();
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_00116A68__8cBoarderiP15tAIUnknownEntry);
#ifdef SKIP_ASM
// 59.5%, see doc/problematic_functions.md
void cBoarder::func_00116A68(int count, tAIUnknownEntry* entry)
{
    Unknown1B8 = entry->Unknown40;
    Unknown460 = count;
    Unknown420 = entry->Unknown44;
    Unknown464 = entry;
}
#endif

INCLUDE_ASM("ai/boarder", func_00116A88__8cBoarderi);
#ifdef SKIP_ASM
void cBoarder::func_00116A88(int flag)
{
    if (flag) {
        Unknown79C.func_00123060(0x50910, 0x1388);
    } else {
        Unknown79C.func_00123060(0x927C0, 0x4E20);
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_00116AB8__8cBoarder);

INCLUDE_ASM("ai/boarder", func_001170D0__8cBoarder);
#ifdef SKIP_ASM
// 92.5%, see doc/problematic_functions.md
float cBoarder::func_001170D0()
{
    if (Unknown114 == 0) {
        return Unknown374;
    }
    float step = D_00337FB8.func_00197EF0()->Unknown38;
    if (step <= 0.0f) {
        step = 1.0f;
    }
    if (Unknown374 < Unknown37C) {
        return Unknown114 * step + Unknown374;
    }
    return (Unknown114 - 1) * step + Unknown374;
}
#endif

INCLUDE_ASM("ai/boarder", func_00117170__8cBoarder);
#ifdef SKIP_ASM
// 0%, see doc/problematic_functions.md
void cBoarder::func_00117170()
{
    Unknown46C0.Unknown24 = this;
    Unknown46C0.func_0015EE30();
}
#endif

INCLUDE_ASM("ai/boarder", func_00117180__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_00117180()
{
    Unknown46C0.func_0015F390(1.0f);
}
#endif

INCLUDE_ASM("ai/boarder", func_00117190__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_00117190()
{
    Unknown46C0.func_0015F700();
}
#endif

INCLUDE_ASM("ai/boarder", func_00117198__8cBoarder);

INCLUDE_ASM("ai/boarder", writeToReplayFrame__15cBoarderHandlerP14cBxReplayFrame);
#ifdef SKIP_ASM
void cBoarderHandler::writeToReplayFrame(cBxReplayFrame* data)
{
    cBoarderState& state = *Boarder;
    state.Unknown010 = 0x450;
    state.Unknown014 = 0xDEADBEF8;
    data->write(reinterpret_cast<const char*>(&state), 0x450);
    int version[2];
    version[0] = 1;
    data->write(reinterpret_cast<const char*>(version), 8);
    Boarder->Unknown46C0.func_00160058(data);
    Boarder->Unknown57B0.func_00123F08(data);
    Boarder->Unknown5820.func_00157980(data);
    func_00109668(Unknown480, data);
    func_0010AED8(Unknown4B0, data);
    func_0010C060(Unknown4C0, data);
    func_001101C0(Unknown4F0, data);
    func_00110770(Unknown5F0, data);
    func_001043B8(Unknown610, data);
    func_00103E78(Unknown630, data);
    func_00106A00(&Unknown670, data);
    func_001061E8(Unknown6A0, data);
    func_00105030(Unknown6F0, data);
    func_00100558(Unknown700, data);
    func_00105AD0(Unknown710, data);
    func_00108050(Unknown720, data);
    func_00102DC0(Unknown740, data);
    func_00106CD8(Unknown810, data);
    short index[2];
    index[0] = D_00337FB8.func_00198688(Boarder->Unknown57A0);
    index[1] = D_00337FB8.func_001986D8(Boarder->Unknown57A4);
    data->write(reinterpret_cast<const char*>(index), 4);
}
#endif

INCLUDE_ASM("ai/boarder", readFromReplayFrame__15cBoarderHandlerP14cBxReplayFrame);
#ifdef SKIP_ASM
// 96.3%, see doc/problematic_functions.md
void cBoarderHandler::readFromReplayFrame(cBxReplayFrame* data)
{
    cBoarderState& state = *Boarder;
    data->read(reinterpret_cast<char*>(&state), 0x450);
    int version[2];
    data->read(reinterpret_cast<char*>(version), 8);
    Boarder->Unknown46C0.func_001600D0(data);
    Boarder->Unknown57B0.func_00123F30(data);
    Boarder->Unknown5820.func_001579A8(data);
    tAIUnknownCell& cell = Boarder->Unknown430;
    cell.Unknown00 = func_00260CB8(&D_00346488, cell.Unknown10, cell.Unknown12, cell.Unknown14);
    func_00109690(Unknown480, data);
    func_0010AF00(Unknown4B0, data);
    func_0010C088(Unknown4C0, data);
    func_00110218(Unknown4F0, data);
    func_00110798(Unknown5F0, data);
    func_001043E0(Unknown610, data);
    func_00103EA0(Unknown630, data);
    func_00106A28(&Unknown670, data);
    func_00106210(Unknown6A0, data);
    func_00105058(Unknown6F0, data);
    func_00100580(Unknown700, data);
    func_00105AF8(Unknown710, data);
    func_00108078(Unknown720, data);
    func_00102DE8(Unknown740, data);
    func_00106D00(Unknown810, data);
    short index[2];
    data->read(reinterpret_cast<char*>(index), 4);
    Boarder->Unknown57A0 = D_00337FB8.Unknown0C + index[0] * 0x3C;
    Boarder->Unknown57A4 = D_00337FB8.Unknown04 + (index[1] << 6);
}
#endif

INCLUDE_ASM("ai/boarder", func_00118068__8cBoarderii);
#ifdef SKIP_ASM
// 88.6%, see doc/problematic_functions.md
void cBoarder::func_00118068(int first, int second)
{
    Unknown3A4 = -1;
    Unknown57A0 = first;
    Unknown3C4 = -1;
    Unknown57A4 = second;
    Unknown344 = 0;
    Unknown340 = 0;
    Unknown348 = 0;
}
#endif

INCLUDE_ASM("ai/boarder", func_00118090);

INCLUDE_ASM("ai/boarder", func_00118298);

INCLUDE_ASM("ai/boarder", func_00118610);

INCLUDE_ASM("ai/boarder", func_00118830);

INCLUDE_ASM("ai/boarder", func_00118C08);

INCLUDE_ASM("ai/boarder", func_00118F10);

INCLUDE_ASM("ai/boarder", func_00119218);

INCLUDE_ASM("ai/boarder", func_00119220);

INCLUDE_ASM("ai/boarder", func_00119BE0__8cBoarderff);
#ifdef SKIP_ASM
// 95.5%, see doc/problematic_functions.md
void cBoarder::func_00119BE0(float first, float second)
{
    if (Unknown418 < 0 && func_00196858(Unknown57A4, Unknown344)) {
        if (first < 0.0f) {
            first = 0.0f;
        }
        Unknown5AE0->Unknown81C = second;
        Unknown5AE0->Unknown820 = first;
        Unknown5AE0->Unknown824 = -1;
        func_0011F610(4);
        func_0011F608(0x16);
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_00119C90__8cBoarderffi);
#ifdef SKIP_ASM
// 94.9%, see doc/problematic_functions.md
void cBoarder::func_00119C90(float first, float second, int third)
{
    if (Unknown418 < 0 && func_00196858(Unknown57A4, Unknown344)) {
        Unknown5AE0->Unknown81C = second;
        Unknown5AE0->Unknown820 = first;
        Unknown5AE0->Unknown824 = third;
        func_0011F610(4);
        func_0011F608(0x16);
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_00119D30__8cBoarderffi);

INCLUDE_ASM("ai/boarder", func_0011A020__8cBoarderffi);
#ifdef SKIP_ASM
// 93.3%, see doc/problematic_functions.md
void cBoarder::func_0011A020(float first, float second, int index)
{
    float value = D_00337C58->Unknown730->func_001814A8(index)->Unknown374 + first;
    if (value < 0.0f) {
        value = 0.0f;
    }
    func_00119D30(value, second, 1);
}
#endif

INCLUDE_ASM("ai/boarder", func_0011A098);

INCLUDE_ASM("ai/boarder", func_0011A348__8cBoarder);

INCLUDE_ASM("ai/boarder", func_0011A798__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_0011A798()
{
    func_00136E70(Unknown5AE0);
}
#endif

void func_0011A7A0()
{
}

INCLUDE_ASM("ai/boarder", func_0011A7A8__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_0011A7A8()
{
    func_00136EA0(Unknown5AE0);
}
#endif

INCLUDE_ASM("ai/boarder", func_0011A7B0__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_0011A7B0()
{
    if (Unknown428 == 8) {
        func_0011F608(9);
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_0011A7D0__8cBoarderi);
#ifdef SKIP_ASM
void cBoarder::func_0011A7D0(int flag)
{
    D_00337C58->Unknown730->Unknown38->func_001A7848(0, -1);
    if (flag) {
        func_0011F608(8);
    } else {
        func_0011F608(0x11);
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_0011A840__8cBoarderi);

INCLUDE_ASM("ai/boarder", func_0011AFA8__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_0011AFA8()
{
    Unknown46C0.func_0015EE30();
    func_0011F608(1);
    func_0011F610(4);
}
#endif

INCLUDE_ASM("ai/boarder", func_0011AFE8__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_0011AFE8()
{
    func_0011F608(0x15);
    func_0011A840(0);
}
#endif

INCLUDE_ASM("ai/boarder", func_0011B018__8cBoarderf);
// 88%, see doc/problematic_functions.md
#ifdef SKIP_ASM
void cBoarder::func_0011B018(float value)
{
    float amount = value * (Unknown464->Unknown1D * 0.35966223f * (1.0f / 255.0f) + 0.9787758f);
    func_00122D88(amount);
    if (Unknown1C < 0.85f && Unknown1C + amount >= 1.0f) {
        D_00343050->func_002191C0(this);
    }
    float level = Unknown1C + amount;
    Unknown1C = level;
    if (level < 0.0f) {
        level = 0.0f;
    } else if (level > 1.0f) {
        level = 1.0f;
    }
    Unknown1C = level;
    if (level == 1.0f && 0.0f < value) {
        float previous = Unknown24;
        Unknown24 = 20.0f;
        if (previous <= 0.0f) {
            Unknown28 = (Unknown28 + 1) % 4;
        }
        D_00343050->func_0021DCE0(this);
        if (previous <= 0.0f) {
            D_00343050->func_0021C610(this);
        }
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_0011B1F8__8cBoarder);
#ifdef SKIP_ASM
// 86.1%, see doc/problematic_functions.md
void cBoarder::func_0011B1F8()
{
    if (Unknown424 == 1 && Unknown24 > 0.0f && Unknown24 <= 1.0f / 60.0f) {
        Unknown24 = 1.0f / 60.0f;
    } else {
        Unknown24 -= 1.0f / 60.0f;
        if (Unknown24 < 0.0f) {
            Unknown24 = 0.0f;
        }
    }
    if (func_0011F430()) {
        Unknown24 = 1.0f;
        Unknown1C = 1.0f;
    } else if (Unknown418 < 0 && Unknown1C != 0.0f) {
        Unknown1C -= (Unknown464->Unknown1B * -15.210359f * (1.0f / 255.0f) + 15.483508f) * 9.166667e-06f;
        if (Unknown1C < 0.0f) {
            Unknown1C = 0.0f;
        }
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_0011B348);

INCLUDE_ASM("ai/boarder", func_0011C648__18cAIUnknown5AE0Basei);
#ifdef SKIP_ASM
void cAIUnknown5AE0Base::func_0011C648(int state)
{
    if (state != Boarder->Unknown424) {
        func_0011C6B0();
        int previous = Boarder->Unknown424;
        Boarder->Unknown424 = state;
        func_0011C710(previous);
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_0011C6B0__18cAIUnknown5AE0Base);
#ifdef SKIP_ASM
// 98.1%, see doc/problematic_functions.md
void cAIUnknown5AE0Base::func_0011C6B0()
{
    switch (Boarder->Unknown424) {
    case 0:
        break;
    case 1:
        func_00108368(Unknown480);
        break;
    case 2:
        func_0010AEC8(Unknown4B0);
        break;
    case 3:
        func_0010B090(Unknown4C0);
        break;
    case 4:
        break;
    case 5:
        func_0010D680(Unknown4F0);
        break;
    case 6:
        func_00110290(Unknown5F0);
        break;
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_0011C710__18cAIUnknown5AE0Basei);
#ifdef SKIP_ASM
void cAIUnknown5AE0Base::func_0011C710(int previous)
{
    switch (Boarder->Unknown424) {
    case 0:
        break;
    case 1:
        func_00108310(Unknown480, previous);
        break;
    case 2:
        func_00109858(Unknown4B0, previous);
        break;
    case 3:
        func_0010B068(Unknown4C0, previous);
        break;
    case 4:
        break;
    case 5:
        func_0010C198(Unknown4F0, previous);
        break;
    case 6:
        func_00110260(Unknown5F0, previous);
        break;
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_0011C770__18cAIUnknown5AE0Base);
#ifdef SKIP_ASM
void cAIUnknown5AE0Base::func_0011C770()
{
    switch (Boarder->Unknown424) {
    case 0:
        break;
    case 1:
        func_00108378(Unknown480);
        break;
    case 2:
        func_0010A0D8(Unknown4B0);
        break;
    case 3:
        func_0010B0D0(Unknown4C0);
        break;
    case 4:
        func_0010AFE0(Unknown4E0);
        break;
    case 5:
        func_0010C2F0(Unknown4F0);
        break;
    case 6:
        func_001102C8(Unknown5F0);
        break;
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_0011C7D8__18cAIUnknown5AE0Basei);
#ifdef SKIP_ASM
void cAIUnknown5AE0Base::func_0011C7D8(int state)
{
    if (state != Boarder->Unknown428) {
        func_0011C840();
        int previous = Boarder->Unknown428;
        Boarder->Unknown428 = state;
        func_0011C8E8(previous);
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_0011C840__18cAIUnknown5AE0Base);
#ifdef SKIP_ASM
// 97.9%, see doc/problematic_functions.md
void cAIUnknown5AE0Base::func_0011C840()
{
    switch (Boarder->Unknown428) {
    case 0:
        break;
    case 2:
        func_00104388(Unknown610);
        break;
    case 3:
        func_001033C0(Unknown630);
        break;
    case 4:
        func_00104178(Unknown650);
        break;
    case 5:
        func_00104688(Unknown660);
        break;
    case 8:
        func_00106140(Unknown6A0);
        break;
    case 10:
        func_00104780(Unknown6D0);
        break;
    case 11:
        func_00104790(Unknown6E0);
        break;
    case 12:
        func_00104E38(Unknown6F0);
        break;
    case 14:
        func_001055A8(Unknown710);
        break;
    case 15:
        func_001075F0(Unknown720);
        break;
    case 16:
        func_001029D0(Unknown740);
        break;
    case 19:
        func_00108190(Unknown7E0);
        break;
    case 20:
        func_00108280(Unknown7F0);
        break;
    case 22:
        func_00106A48(Unknown810);
        break;
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_0011C8E8__18cAIUnknown5AE0Basei);
#ifdef SKIP_ASM
void cAIUnknown5AE0Base::func_0011C8E8(int previous)
{
    switch (Boarder->Unknown428) {
    case 0:
        break;
    case 2:
        func_00104190(Unknown610, previous);
        break;
    case 3:
        func_00102FB0(Unknown630, previous);
        break;
    case 4:
        func_00103EB8(Unknown650, previous);
        break;
    case 6:
        func_00106600(&Unknown670, previous);
        break;
    case 7:
        func_00105D80(Unknown690, previous);
        break;
    case 8:
        func_00105F48(Unknown6A0, previous);
        break;
    case 9:
        func_00106228(Unknown6C0, previous);
        break;
    case 11:
        func_00104788(Unknown6E0, previous);
        break;
    case 12:
        func_001049F8(Unknown6F0, previous);
        break;
    case 13:
        func_001000B8(Unknown700, previous);
        break;
    case 14:
        func_00105070(Unknown710, previous);
        break;
    case 15:
        func_00106DC8(Unknown720, previous);
        break;
    case 16:
        func_00100598(Unknown740, previous);
        break;
    case 19:
        func_00108110(Unknown7E0, previous);
        break;
    case 21:
        func_00106500(Unknown800, previous);
        break;
    case 22:
        func_00106A88(Unknown810, previous);
        break;
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_0011C9A0__18cAIUnknown5AE0Base);
#ifdef SKIP_ASM
// 97.8%, see doc/problematic_functions.md
void cAIUnknown5AE0Base::func_0011C9A0()
{
    switch (Boarder->Unknown428) {
    case 0:
        break;
    case 1:
        func_00106A40(Unknown600);
        break;
    case 2:
        func_001041B0(Unknown610);
        break;
    case 3:
        func_00102FC8(Unknown630);
        break;
    case 4:
        func_00104030(Unknown650);
        break;
    case 5:
        func_001043F8(Unknown660);
        break;
    case 6:
        func_00106668(&Unknown670);
        break;
    case 7:
        func_00105DC0(Unknown690);
        break;
    case 8:
        func_00105F58(Unknown6A0);
        break;
    case 9:
        func_001062B0(Unknown6C0);
        break;
    case 10:
        func_001046B0(Unknown6D0);
        break;
    case 11:
        func_00104800(Unknown6E0);
        break;
    case 12:
        func_00104E68(Unknown6F0);
        break;
    case 13:
        func_001000E0(Unknown700);
        break;
    case 14:
        func_001050E8(Unknown710);
        break;
    case 15:
        func_001073E0(Unknown720);
        break;
    case 16:
        func_00100908(Unknown740);
        break;
    case 17:
        func_00105BC0(Unknown7C0);
        break;
    case 18:
        func_00105C60(Unknown7D0);
        break;
    case 19:
        func_00108140(Unknown7E0);
        break;
    case 20:
        func_00108198(Unknown7F0);
        break;
    case 21:
        func_00106540(Unknown800);
        break;
    case 22:
        func_00106A90(Unknown810);
        break;
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_0011CA88__8cBoarder);
#ifdef SKIP_ASM
cAIUnknownA0* cBoarder::func_0011CA88()
{
    if (Unknown38 != -1) {
        return func_00181470(Unknown38);
    }
    return 0;
}
#endif

INCLUDE_ASM("ai/boarder", func_0011CAC0__8cBoarder);
#ifdef SKIP_ASM
bool cBoarder::func_0011CAC0()
{
    if (Unknown464 != 0) {
        return Unknown464->Unknown66 == -1;
    }
    return true;
}
#endif

INCLUDE_ASM("ai/boarder", func_0011CAE8);

INCLUDE_ASM("ai/boarder", func_0011CFF0__8cBoarderf);
#ifdef SKIP_ASM
void cBoarder::func_0011CFF0(float value)
{
    const float kStep = 0.008446341f;
    if (value + kStep < Unknown12C) {
        value = Unknown12C - kStep;
    } else if (Unknown12C < value - kStep) {
        value = Unknown12C + kStep;
    }
    Unknown12C = value;
}
#endif

INCLUDE_ASM("ai/boarder", func_0011D038__8cBoarderii);
#ifdef SKIP_ASM
// 80.1%, see doc/problematic_functions.md
void cBoarder::func_0011D038(int first, int second)
{
    float limit;
    if (first && Unknown1C > 0.0f) {
        if (Unknown130 == 0.0f) {
            cReplay* replay = D_00337C58->Unknown730->Unknown40;
            if (replay == 0 || replay->State == 0 || replay->State >= 10) {
                D_00343050->func_002192A8(this, second);
            }
            if (second) {
                if (Unknown1C > 0.66599226f) {
                    limit = 0.7499248f;
                } else {
                    limit = 0.6500709f;
                    if (Unknown1C > 0.33362994f) {
                        limit = 0.55031186f;
                    }
                }
                Unknown250.Vector.Y = 2.1442268f;
                Unknown250.Vector.Z = limit;
                Unknown25C.Vector.Z = 1.0f;
                Unknown25C.Vector.X = 1.0f;
                Unknown25C.Vector.Y = 0.0f;
            }
        }
        if (Unknown1C > 0.66599226f) {
            Unknown130 = 1.0f;
            limit = 0.7499248f;
        } else if (Unknown1C > 0.33362994f) {
            Unknown130 = 0.6013535f;
            limit = 0.55031186f;
        } else {
            Unknown130 = 0.2500284f;
            limit = 0.6500709f;
        }
        if (!func_0011F430()) {
            Unknown1C -= 0.0007501507f;
        }
        if (limit <= Unknown250.Vector.X) {
            if (Unknown25C.Vector.X == 1.0f) {
                Unknown25C.Vector.Z = 0.0f;
                Unknown25C.Vector.Y = fabsf(0.0f - Unknown25C.Vector.X) / 0.06430332f;
            } else if (Unknown25C.Vector.X <= 0.0f) {
                Unknown250.Vector.Z = 0.0f;
                Unknown250.Vector.Y = 1.5258708f;
            }
        }
    } else {
        cReplay* replay = D_00337C58->Unknown730->Unknown40;
        if (replay == 0 || replay->State == 0 || replay->State >= 10) {
            if (first && second) {
                D_00343050->func_002197D8(this);
            }
            if (Unknown130 > 0.0f) {
                D_00343050->func_00219760(this);
            }
        }
        Unknown130 = 0.0f;
        Unknown250.Vector.Y = 1.5258708f;
        Unknown250.Vector.Z = 0.0f;
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_0011D368__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::func_0011D368()
{
    int* row = D_00333098[Unknown464->Unknown5C][Unknown464->Unknown44];
    return row[(func_0023D4D8() % 15) * 4];
}
#endif

INCLUDE_ASM("ai/boarder", func_0011D3D8__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::func_0011D3D8()
{
    int* row = D_00333098[Unknown464->Unknown5C][Unknown464->Unknown44];
    return row[(func_0023D4D8() & 3) * 4];
}
#endif

INCLUDE_ASM("ai/boarder", func_0011D438__8cBoarder);
#ifdef SKIP_ASM
// 36.9%, see doc/problematic_functions.md
void cBoarder::func_0011D438()
{
    cAIUnknownRefTable* table = D_00346488.Table;
    int x = (int)((Unknown140.Vector.X - table->Unknown04 + table->Unknown28) / table->Unknown28) - 1;
    int y = (int)((Unknown140.Vector.Y - table->Unknown08 + table->Unknown28) / table->Unknown28) - 1;
    x = x < 0 ? 0 : x <? table->Unknown2C - 1;
    y = y < 0 ? 0 : y <? D_00346488.Table->Unknown30 - 1;
    Unknown16C = y * D_00346488.Table->Unknown2C + x;
}
#endif

INCLUDE_ASM("ai/boarder", func_0011D4E8);

INCLUDE_ASM("ai/boarder", func_0011D7B0__8cBoarder);
#ifdef SKIP_ASM
// 87.5%, see doc/problematic_functions.md
float cBoarder::func_0011D7B0()
{
    float scale = Unknown464->Unknown1E * (Unknown464->Unknown12 * 2.1457789f * (1.0f / 255.0f) + 0.79599f);
    return Unknown130 * 7.999995f * scale + scale;
}
#endif

INCLUDE_ASM("ai/boarder", func_0011D830);

INCLUDE_ASM("ai/boarder", func_0011D998__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::func_0011D998()
{
    int result = 0;
    if (Unknown418 >= 0 && Unknown428 == 6) {
        result = Unknown5AE0->Unknown670.func_001065C8() != 0;
    }
    return result;
}
#endif

INCLUDE_ASM("ai/boarder", func_0011D9E0__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::func_0011D9E0()
{
    int result = 0;
    if (Unknown418 >= 0) {
        if (Unknown428 == 1 || (Unknown428 == 6 && Unknown5AE0->Unknown670.func_001065F0())) {
            result = 1;
        }
    }
    return result;
}
#endif

INCLUDE_ASM("ai/boarder", func_0011DA40__8cBoarder);
#ifdef SKIP_ASM
// 62.2%, see doc/problematic_functions.md
void cBoarder::func_0011DA40()
{
    if (Unknown418 < 0) {
        Unknown418 = D_00337C58->Unknown730->Unknown1C->Unknown08 * 100.0f;
        if ((D_0032DE8C == 3 || D_0032DE8C == 5) && Unknown418 == 0) {
            Unknown5820.Unknown0C = 1;
        }
        if (Unknown38 >= 0) {
            cAIUnknown730* game = D_00337C58->Unknown730;
            if (game->LessonMan == 0) {
                cReplay* replay = game->Unknown40;
                if (replay == 0 || replay->State == 0 || replay->State >= 10) {
                    D_00337C58->Unknown730->Unknown38->func_001A7848(7, Unknown38);
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_0011DB00);

INCLUDE_ASM("ai/boarder", func_0011E608__8cBoarder);
#ifdef SKIP_ASM
// 90.5%, see doc/problematic_functions.md
void cBoarder::func_0011E608()
{
    switch (D_0032DE8C) {
    case 3:
    case 5:
        func_0011B018(Unknown5820.func_00155B10());
        break;
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_0011E660__8cBoarderf);
#ifdef SKIP_ASM
void cBoarder::func_0011E660(float value)
{
    if (D_0032DE8C == 3 || D_0032DE8C == 5) {
        if (Unknown424 == 1 || Unknown424 == 3) {
            Unknown5820.func_00155CD0(value);
        }
    }
    if (Unknown41C == 1) {
        D_00343050->func_00219D70(value);
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_0011E6F8__8cBoarderi);
#ifdef SKIP_ASM
// 87.4%, see doc/problematic_functions.md
void cBoarder::func_0011E6F8(int amount)
{
    if (D_0032DE8C == 3 || D_0032DE8C == 5) {
        if (Unknown418 >= 0) {
            debug_printf("Check Point past finish\n");
            return;
        }
        Unknown20++;
        for (int i = 0; i < D_00337C58->Unknown730->Unknown1C->Unknown88; i++) {
            cBoarder* other = D_00337C58->Unknown730->func_001814A8(i);
            if (other != this && other->Unknown20 >= Unknown20) {
                return;
            }
        }
        float value = amount;
        Unknown5820.func_00155C60(1, value);
        D_00337C58->Unknown730->Unknown1C->Unknown08 += value;
    } else if (D_0032DE8C == 2 || D_0032DE8C == 4) {
        Unknown5820.func_00155C60(0, func_0011F118());
    }
    D_00343050->func_00233EE0(this);
}
#endif

INCLUDE_ASM("ai/boarder", func_0011E8A0__8cBoarderf);
#ifdef SKIP_ASM
void cBoarder::func_0011E8A0(float value)
{
    if (D_0032DE8C == 3 || D_0032DE8C == 5) {
        Unknown5820.func_00155BB8(value);
        D_00337C58->Unknown730->Unknown1C->Unknown08 += value;
    }
    D_00343050->func_00219FC0(value);
}
#endif

INCLUDE_ASM("ai/boarder", func_0011E910__8cBoarderf);
#ifdef SKIP_ASM
void cBoarder::func_0011E910(float value)
{
    Unknown134 = value < Unknown134 ? Unknown134 : value;
}
#endif

INCLUDE_ASM("ai/boarder", func_0011E930__8cBoarderf);
#ifdef SKIP_ASM
void cBoarder::func_0011E930(float value)
{
    Unknown138 = value < Unknown138 ? Unknown138 : value;
    Unknown13C = 1;
}
#endif

INCLUDE_ASM("ai/boarder", func_0011E958__8cBoarderf);
#ifdef SKIP_ASM
void cBoarder::func_0011E958(float value)
{
    if (D_0032DE8C == 3 || D_0032DE8C == 5) {
        func_0011B018(value);
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_0011E988__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_0011E988()
{
    Unknown5820.func_00156DE0(D_0032DE8C == 0);
}
#endif

INCLUDE_ASM("ai/boarder", func_0011E9A0__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_0011E9A0()
{
    Unknown5820.func_00155D98();
    func_0011B018(1.0f);
}
#endif

INCLUDE_ASM("ai/boarder", func_0011E9D8__8cBoarder);
#ifdef SKIP_ASM
// 90.0%, see doc/problematic_functions.md
float cBoarder::func_0011E9D8()
{
    return Unknown464->Unknown60 * -100.0f + 75.0f;
}
#endif

INCLUDE_ASM("ai/boarder", func_0011EA00__8cBoarder);
#ifdef SKIP_ASM
float cBoarder::func_0011EA00()
{
    return Unknown464->Unknown60 * 90.0f - 90.0f;
}
#endif

INCLUDE_ASM("ai/boarder", func_0011EA20__8cBoarder);
#ifdef SKIP_ASM
float cBoarder::func_0011EA20()
{
    return Unknown380;
}
#endif

INCLUDE_ASM("ai/boarder", func_0011EA28__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::func_0011EA28()
{
    int value = Unknown418;
    if (value < 0) {
        value = D_00337C58->Unknown730->Unknown1C->Unknown08 * 100.0f;
    }
    if (value < 0) {
        return 0;
    }
    return value;
}
#endif

INCLUDE_ASM("ai/boarder", func_0011EA70__8cBoarderP8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_0011EA70(cBoarder* other)
{
    int index = other->Unknown460;
    tAIUnknownEntry* entry = other->Unknown464;
    Slots[index].Unknown06++;
    if (entry->Unknown65 >= 0 && Unknown464->Unknown65 < 0) {
        Slots[index].Unknown03 += 9;
        if (Slots[index].Unknown03 >= Slots[index].Unknown02) {
            Slots[index].Unknown03 = Slots[index].Unknown02;
        }
        if (Slots[index].Unknown03 == Slots[index].Unknown02) {
            func_0011ECF8(other);
        }
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_0011EAF8__8cBoarderP8cBoarder);
#ifdef SKIP_ASM
// 92.0%, see doc/problematic_functions.md
void cBoarder::func_0011EAF8(cBoarder* other)
{
    int index = other->Unknown460;
    tAIUnknownEntry* entry = other->Unknown464;
    Slots[index].Unknown08++;
    if (entry->Unknown65 >= 0) {
        if (Unknown464->Unknown65 < 0) {
            Slots[index].Unknown03 += 0xF;
            if (Slots[index].Unknown03 >= Slots[index].Unknown02) {
                Slots[index].Unknown03 = Slots[index].Unknown02;
            }
            if (Slots[index].Unknown03 == Slots[index].Unknown02) {
                func_0011ECF8(other);
            }
        }
    } else if (Unknown464->Unknown65 >= 0) {
        if (other->Unknown118 != 0 && other->Unknown120 == Unknown460) {
            other->func_0011EF00(1);
        }
        other->Slots[Unknown460].Unknown0C += 1;
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_0011EBF8__8cBoarderP8cBoarder);
#ifdef SKIP_ASM
// 92.0%, see doc/problematic_functions.md
void cBoarder::func_0011EBF8(cBoarder* other)
{
    int index = other->Unknown460;
    tAIUnknownEntry* entry = other->Unknown464;
    Slots[index].Unknown0A++;
    if (entry->Unknown65 >= 0) {
        if (Unknown464->Unknown65 < 0) {
            Slots[index].Unknown03 += 0x1E;
            if (Slots[index].Unknown03 >= Slots[index].Unknown02) {
                Slots[index].Unknown03 = Slots[index].Unknown02;
            }
            if (Slots[index].Unknown03 == Slots[index].Unknown02) {
                func_0011ECF8(other);
            }
        }
    } else if (Unknown464->Unknown65 >= 0) {
        if (other->Unknown118 != 0 && other->Unknown120 == Unknown460) {
            other->func_0011EF00(2);
        }
        other->Slots[Unknown460].Unknown0C += 2;
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_0011ECF8__8cBoarderP8cBoarder);
#ifdef SKIP_ASM
// 70.5%, see doc/problematic_functions.md
void cBoarder::func_0011ECF8(cBoarder* other)
{
    if (Unknown118 == 0) {
        Unknown118 = 1;
        Unknown128 = 0;
        Unknown11C = D_00337C58->Unknown730->Unknown1C->Tick;
        Unknown120 = other->Unknown460;
    } else if (Unknown120 == other->Unknown460) {
        Unknown128 = 0;
        Unknown11C = D_00337C58->Unknown730->Unknown1C->Tick;
    } else {
        func_0011EF00(0);
        Unknown118 = 1;
        Unknown128 = 0;
        Unknown11C = D_00337C58->Unknown730->Unknown1C->Tick;
        Unknown120 = other->Unknown460;
    }
    if (Slots[Unknown120].Unknown00 >= 80.98926f) {
        Unknown124 = 2;
        D_00343050->func_002336B8(this, other);
        Slots[Unknown120].Unknown0C += 3;
    } else if (Slots[Unknown120].Unknown00 >= 60.0f) {
        Unknown124 = 1;
        Slots[Unknown120].Unknown0C += 2;
    } else {
        Unknown124 = 0;
        Slots[Unknown120].Unknown0C += 1;
    }
    if (Slots[Unknown120].Unknown05 == 1) {
        Unknown124 = 0;
    }
    Slots[Unknown120].Unknown00 += 0xF;
    if (Slots[Unknown120].Unknown01 < Slots[Unknown120].Unknown00) {
        Slots[Unknown120].Unknown00 = Slots[Unknown120].Unknown01;
    }
    Slots[Unknown120].Unknown03 = 0;
}
#endif

INCLUDE_ASM("ai/boarder", func_0011EF00__8cBoarderi);
#ifdef SKIP_ASM
// 64.7%, see doc/problematic_functions.md
void cBoarder::func_0011EF00(int which)
{
    if (Unknown118 != 0) {
        switch (which) {
        case 0:
            Unknown128 = 1;
            Slots[Unknown120].Unknown03 -= 0xF;
            break;
        case 1:
            Slots[Unknown120].Unknown03 -= 0x2D;
            break;
        case 2: {
            int value = Slots[Unknown120].Unknown03;
            int half = value / 2;
            Slots[Unknown120].Unknown03 = half < 0x2E ? value - 0x2D : value - half;
            break;
        }
        }
        if (Slots[Unknown120].Unknown03 < 0) {
            Slots[Unknown120].Unknown03 = 0;
        }
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_0011EFD8__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_0011EFD8()
{
    if (Unknown118 != 0 && Unknown124 == 1 && Unknown128 == 0
        && Unknown11C + 360.44952f < D_00337C58->Unknown730->Unknown1C->Tick) {
        func_0011EF00(0);
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_0011F050__8cBoarderP8cBoarder);
#ifdef SKIP_ASM
// 84.0%, see doc/problematic_functions.md
void cBoarder::func_0011F050(cBoarder* other)
{
    int index = other->Unknown460;
    float first = Slots[index].Unknown06;
    float second = Slots[index].Unknown08;
    float third = Slots[index].Unknown0A;
    float low = Slots[index].Unknown04;
    float high = Slots[index].Unknown00;
    float total = first + second + third;
    if (total != 0.0f) {
        Slots[index].Unknown00 = low + (first + (second + second) + third * 3.0f) / (total * 3.0f) * (high - low);
    } else {
        Slots[index].Unknown00 = low;
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_0011F118__8cBoarder);
#ifdef SKIP_ASM
// 83.3%, see doc/problematic_functions.md
int cBoarder::func_0011F118()
{
    int count = D_00337C58->Unknown730->Unknown1C->Unknown88;
    for (int i = 0; i < count; i++) {
        cBoarder* other = D_00337C58->Unknown730->func_001814A8(i);
        if ((Unknown110 == 0 && other->Unknown110 == 1) || (Unknown110 > 0 && other->Unknown110 == 0)) {
            float target = func_0011EA20();
            float otherRemaining = target - other->func_001170D0();
            float remaining = target - func_001170D0();
            float rate;
            if (remaining <= 0.0f) {
                if (otherRemaining <= 0.0f) {
                    return 0;
                }
                rate = other->func_0011EA28() / otherRemaining;
            } else {
                rate = func_0011EA28() / remaining;
            }
            int own = func_0011EA28();
            return (int)(rate * (otherRemaining - remaining)) + own - other->func_0011EA28();
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("ai/boarder", func_0011F2A0__8cBoarder);
#ifdef SKIP_ASM
// 88.6%, see doc/problematic_functions.md
int cBoarder::func_0011F2A0()
{
    if (Unknown418 >= 0) {
        return func_0011EA28();
    }
    float target = func_0011EA20();
    float remaining = target - func_001170D0();
    if (remaining <= 0.0f) {
        return func_0011EA28();
    }
    return func_0011EA28() * target / remaining;
}
#endif

INCLUDE_ASM("ai/boarder", func_0011F350__8cBoarder);
#ifdef SKIP_ASM
bool cBoarder::func_0011F350()
{
    tAIUnknownCoursePart* part = D_0032B390.func_00163468(0, D_0032B390.Roster.Unknown31C);
    return func_0011F2A0() < part->Entries[part->Count - 1].Unknown10;
}
#endif

INCLUDE_ASM("ai/boarder", func_0011F3B8__8cBoarderfi);
#ifdef SKIP_ASM
void cBoarder::func_0011F3B8(float value, int flag)
{
    if (flag) {
        Unknown2C = D_00337C58->Unknown730->Unknown1C->Tick;
        Unknown34 = value;
        Unknown30 = -1;
    } else {
        Unknown2C = -1;
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_0011F3F8__8cBoarderi);
#ifdef SKIP_ASM
void cBoarder::func_0011F3F8(int flag)
{
    if (flag) {
        Unknown2C = -1;
        Unknown30 = D_00337C58->Unknown730->Unknown1C->Tick;
    } else {
        Unknown30 = -1;
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_0011F430__8cBoarder);
#ifdef SKIP_ASM
bool cBoarder::func_0011F430()
{
    return Unknown5820.Unknown88 >= 6;
}
#endif

INCLUDE_ASM("ai/boarder", func_0011F440__8cBoarderi);
#ifdef SKIP_ASM
void cBoarder::func_0011F440(int value)
{
    if (Unknown5AE4 != value) {
        Unknown5AE4 = value;
        if (!value) {
            Unknown5AF0 = 5;
        }
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_0011F468__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::func_0011F468()
{
    if (Unknown5AF0 > 0) {
        return Unknown5AF0--;
    }
    return 0;
}
#endif

INCLUDE_ASM("ai/boarder", func_0011F488__8cBoarder);
#ifdef SKIP_ASM
// 91.7%, see doc/problematic_functions.md
bool cBoarder::func_0011F488()
{
    if (Unknown1EC > 0) {
        return true;
    }
    if (Unknown1E8 != 4) {
        return false;
    }
    return Unknown46C0.func_0015FE70(0) >= 0.5f;
}
#endif

INCLUDE_ASM("ai/boarder", func_0011F4E8);

INCLUDE_ASM("ai/boarder", func_0011F608__8cBoarderi);
#ifdef SKIP_ASM
void cBoarder::func_0011F608(int arg)
{
    Unknown5AE0->func_0011C7D8(arg);
}
#endif

INCLUDE_ASM("ai/boarder", func_0011F610__8cBoarderi);
#ifdef SKIP_ASM
void cBoarder::func_0011F610(int arg)
{
    Unknown5AE0->func_0011C648(arg);
}
#endif

INCLUDE_ASM("ai/boarder", update__15cBoarderHandler);
#ifdef SKIP_ASM
void cBoarderHandler::update()
{
    // Retail calls the rider's function directly, not through the vtable.
    Boarder->cBoarder::func_00117198();
}
#endif

INCLUDE_ASM("ai/boarder", func_0017DF00__15cBoarderHandler);
#ifdef SKIP_ASM
void cBoarderHandler::func_0017DF00()
{
    func_001364D0();
}
#endif

INCLUDE_ASM("ai/boarder", __tf15cBoarderHandler);

INCLUDE_ASM("ai/boarder", _$_15cBoarderHandler);

INCLUDE_ASM("ai/boarder", __tf22cWipeOutRecoverControl);

INCLUDE_ASM("ai/boarder", func_001209F0);

INCLUDE_ASM("ai/boarder", __tf15cWipeOutControl);

INCLUDE_ASM("ai/boarder", func_00120B28);

INCLUDE_ASM("ai/boarder", __tf20cGetupFromSitControl);

INCLUDE_ASM("ai/boarder", func_00120C60);

INCLUDE_ASM("ai/boarder", __tf18cSitAndWaitControl);

INCLUDE_ASM("ai/boarder", func_00120D98);

INCLUDE_ASM("ai/boarder", __tf12cSpinControl);

INCLUDE_ASM("ai/boarder", func_00120ED8);

INCLUDE_ASM("ai/boarder", __tf17cRailSlideControl);

INCLUDE_ASM("ai/boarder", func_00121018);

INCLUDE_ASM("ai/boarder", __tf15cPrewindControl);

INCLUDE_ASM("ai/boarder", func_00121158);

INCLUDE_ASM("ai/boarder", __tf18cNaturalAirControl);

INCLUDE_ASM("ai/boarder", func_00121298);

INCLUDE_ASM("ai/boarder", __tf18cLandNormalControl);

INCLUDE_ASM("ai/boarder", func_001213D8);

INCLUDE_ASM("ai/boarder", __tf16cLandHardControl);

INCLUDE_ASM("ai/boarder", func_00121510);

INCLUDE_ASM("ai/boarder", __tf12cJumpControl);

INCLUDE_ASM("ai/boarder", func_00121648);

INCLUDE_ASM("ai/boarder", __tf18cGateLaunchControl);

INCLUDE_ASM("ai/boarder", func_00121780);

INCLUDE_ASM("ai/boarder", __tf22cGateAnticipateControl);

INCLUDE_ASM("ai/boarder", func_001218C0);

INCLUDE_ASM("ai/boarder", __tf18cLessonWaitControl);

INCLUDE_ASM("ai/boarder", func_00121A00);

INCLUDE_ASM("ai/boarder", __tf17cGate2BaseControl);

INCLUDE_ASM("ai/boarder", func_00121B38);

INCLUDE_ASM("ai/boarder", __tf17cResetWaitControl);

INCLUDE_ASM("ai/boarder", func_00121C78);

INCLUDE_ASM("ai/boarder", __tf18cFinishLineControl);

INCLUDE_ASM("ai/boarder", func_00121DB8);

INCLUDE_ASM("ai/boarder", __tf19cFakieCruiseControl);

INCLUDE_ASM("ai/boarder", func_00121EF0);

INCLUDE_ASM("ai/boarder", __tf19cChangeFakieControl);

INCLUDE_ASM("ai/boarder", func_00122028);

INCLUDE_ASM("ai/boarder", __tf14cCruiseControl);

INCLUDE_ASM("ai/boarder", func_00122168);

INCLUDE_ASM("ai/boarder", __tf12cBumpControl);

INCLUDE_ASM("ai/boarder", func_001222A8);

INCLUDE_ASM("ai/boarder", __tf12cVoidControl);

INCLUDE_ASM("ai/boarder", func_001223E0);

INCLUDE_ASM("ai/boarder", __tf21cWipeOutRecoverMotion);

INCLUDE_ASM("ai/boarder", func_00122520);

INCLUDE_ASM("ai/boarder", __tf14cWipeOutMotion);

INCLUDE_ASM("ai/boarder", func_00122660);

INCLUDE_ASM("ai/boarder", __tf13cStaticMotion);

INCLUDE_ASM("ai/boarder", func_00122798);

INCLUDE_ASM("ai/boarder", __tf16cRailSlideMotion);

INCLUDE_ASM("ai/boarder", func_001228D8);

INCLUDE_ASM("ai/boarder", __tf13cGroundMotion);

INCLUDE_ASM("ai/boarder", func_00122A18);

INCLUDE_ASM("ai/boarder", __tf10cAirMotion);

INCLUDE_ASM("ai/boarder", func_00122B58);

INCLUDE_ASM("ai/boarder", func_00122C38);

INCLUDE_ASM("ai/boarder", func_00122CE0__8cBoarderi);
#ifdef SKIP_ASM
bool cBoarder::func_00122CE0(int type)
{
    return type != 6 && type != 10;
}
#endif

INCLUDE_ASM("ai/boarder", func_00122D00__8cBoarderffUc);
#ifdef SKIP_ASM
// 78.6%, mtc1 hazard nop, see doc/problematic_functions.md
float cBoarder::func_00122D00(float from, float to, unsigned char amount)
{
    return from + amount * (to - from) * (1.0f / 255.0f);
}
#endif

INCLUDE_ASM("ai/boarder", func_00122D38__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::func_00122D38()
{
    return Unknown5AEC;
}
#endif

INCLUDE_ASM("ai/boarder", func_00122D40__8cBoarderi);
#ifdef SKIP_ASM
void cBoarder::func_00122D40(int value)
{
    Unknown5AEC = value;
}
#endif

INCLUDE_ASM("ai/boarder", func_00122D48__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::func_00122D48()
{
    return Unknown5AE8;
}
#endif

INCLUDE_ASM("ai/boarder", func_00122D50__8cBoarderi);
#ifdef SKIP_ASM
void cBoarder::func_00122D50(int value)
{
    Unknown5AE8 = value;
}
#endif

INCLUDE_ASM("ai/boarder", func_00122D58__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::func_00122D58()
{
    return Unknown5AE4;
}
#endif

void func_00122D60()
{
}

void func_00122D68()
{
}

void func_00122D70()
{
}

void func_00122D78()
{
}

void func_00122D80()
{
}

void func_00122D88()
{
}

void func_00122D90()
{
}

INCLUDE_ASM("ai/boarder", func_00122D98);

INCLUDE_ASM("ai/boarder", func_00122E10__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::func_00122E10()
{
    return Unknown38;
}
#endif

INCLUDE_ASM("ai/boarder", func_00122E18__8cBoarderi);
#ifdef SKIP_ASM
void cBoarder::func_00122E18(int value)
{
    Unknown38 = value;
}
#endif

INCLUDE_ASM("ai/boarder", func_00122E20__8cBoarder);
#ifdef SKIP_ASM
float cBoarder::func_00122E20()
{
    return 1.0f;
}
#endif

INCLUDE_ASM("ai/boarder", func_00122E30__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::func_00122E30()
{
    return Unknown428;
}
#endif

INCLUDE_ASM("ai/boarder", func_00122E38__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::func_00122E38()
{
    return Unknown424;
}
#endif

INCLUDE_ASM("ai/boarder", func_00122E40__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::func_00122E40()
{
    return Unknown420;
}
#endif

INCLUDE_ASM("ai/boarder", func_00122E48__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::func_00122E48()
{
    return Unknown41C;
}
#endif

void func_00122E50()
{
}

INCLUDE_ASM("ai/boarder", func_00122E58__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_00122E58()
{
    Unknown42C = -1;
}
#endif

INCLUDE_ASM("ai/boarder", func_00122E68__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_00122E68()
{
    Unknown42C = Unknown16C;
}
#endif

INCLUDE_ASM("ai/boarder", func_00122E78__8cBoarder);
#ifdef SKIP_ASM
bool cBoarder::func_00122E78()
{
    return Unknown42C != Unknown16C;
}
#endif

INCLUDE_ASM("ai/boarder", func_00122E90__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::func_00122E90()
{
    return Unknown418;
}
#endif

INCLUDE_ASM("ai/boarder", func_00122E98__8cBoarder);
#ifdef SKIP_ASM
bool cBoarder::func_00122E98()
{
    return Unknown418 >= 0;
}
#endif

INCLUDE_ASM("ai/boarder", func_00122EA8__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_00122EA8()
{
    Unknown418 = 0;
}
#endif

INCLUDE_ASM("ai/boarder", __tf8cBoarder);

INCLUDE_ASM("ai/boarder", __13cBoarderState);
#ifdef SKIP_ASM
cBoarderState::cBoarderState()
{
}
#endif

INCLUDE_ASM("ai/boarder", func_00122FC8__Fv);
#ifdef SKIP_ASM
int func_00122FC8()
{
    return 0;
}
#endif

INCLUDE_ASM("ai/boarder", func_00122FD0__Fv);
#ifdef SKIP_ASM
int func_00122FD0()
{
    return 0;
}
#endif

void func_00122FD8()
{
}

void func_00122FE0()
{
}

void func_00122FE8()
{
}

void func_00122FF0()
{
}

INCLUDE_ASM("ai/boarder", _$_13cBoarderCache);
#ifdef SKIP_ASM
cBoarderCache::~cBoarderCache()
{
}
#endif

INCLUDE_ASM("ai/boarder", __tf13cBoarderCache);

INCLUDE_ASM("ai/boarder", func_00123060__13cAIUnknown79Cii);
#ifdef SKIP_ASM
void cAIUnknown79C::func_00123060(int first, int second)
{
    First.func_00203E98(first);
    Second.func_00203E98(second);
}
#endif

INCLUDE_ASM("ai/boarder", func_00123098__13cAIUnknown700P6t4vect);
#ifdef SKIP_ASM
void cAIUnknown700::func_00123098(t4vect* box)
{
    func_001507E8(this, box, box + 1);
}
#endif

INCLUDE_ASM("ai/boarder", _$_14cAIUnknown5820);

INCLUDE_ASM("ai/boarder", _$_14cAIUnknown57B0);

INCLUDE_ASM("ai/boarder", func_001230E0__13tBoarderValuef);
#ifdef SKIP_ASM
void tBoarderValue::func_001230E0(float value)
{
    Vector.Y = 0.0f;
    Vector.Z = value;
    Vector.X = value;
}
#endif

INCLUDE_ASM("ai/boarder", func_001230F0);

INCLUDE_ASM("ai/boarder", func_001231C0);

INCLUDE_ASM("ai/boarder", func_001231D8);

INCLUDE_ASM("ai/boarder", func_00123208);

INCLUDE_ASM("ai/boarder", func_00123238__FPv);
#ifdef SKIP_ASM
// Frees a block: back to the game's pool when it lies inside it, otherwise to REAL (a copy of operator delete).
void func_00123238(void* block)
{
    int offset = (int)block - D_00345E48.Start;
    int inPool = offset > 0 && offset < D_00345E48.Size;
    if (inPool) {
        func_0023D420(&D_00345E48, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_ASM("ai/boarder", __tf13cBoarderState);

INCLUDE_ASM("ai/boarder", __tf15cAirMotionState);

INCLUDE_ASM("ai/boarder", __tf18cGroundMotionState);

INCLUDE_ASM("ai/boarder", __tf21cRailSlideMotionState);

INCLUDE_ASM("ai/boarder", __tf19cWipeoutMotionState);

INCLUDE_ASM("ai/boarder", __tf26cWipeOutRecoverMotionState);

INCLUDE_ASM("ai/boarder", __tf17cBumpControlState);

INCLUDE_ASM("ai/boarder", __tf19cCruiseControlState);

INCLUDE_ASM("ai/boarder", __tf23cFinishLineControlState);

INCLUDE_ASM("ai/boarder", __tf22cResetWaitControlState);

INCLUDE_ASM("ai/boarder", __tf23cLessonWaitControlState);

INCLUDE_ASM("ai/boarder", __tf27cGateAnticipateControlState);

INCLUDE_ASM("ai/boarder", __tf23cLandNormalControlState);

INCLUDE_ASM("ai/boarder", __tf23cNaturalAirControlState);

INCLUDE_ASM("ai/boarder", __tf20cPrewindControlState);

INCLUDE_ASM("ai/boarder", __tf22cRailSlideControlState);

INCLUDE_ASM("ai/boarder", __tf17cSpinControlState);

INCLUDE_ASM("ai/boarder", func_00123A48);
