// Descriptive file name (the real one isn't known).
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "boarderhandler.h"
#endif
#include "ai/ai.h"
#include "sound/bxaudio.h"
#include "bx/bxutil.h"
#include "realmem.h"
#include "math/eamath.h"
#include "ai/aiworld.h"
#include "path/pathsys.h"
#include "main/lessonman.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
static tRGB BoarderMagenta = tRGB(1.0f, 0.0f, 1.0f); // descriptive names; nothing in the file uses these four
static tRGB BoarderPurple = tRGB(0.5f, 0.0f, 0.5f);
static tRGB BoarderBlue = tRGB(0.0f, 0.0f, 1.0f);
static tRGB BoarderNavy = tRGB(0.0f, 0.0f, 0.5f);
#include "ui/overlaydefaults.h"
#endif

union tComputerInput {
    unsigned int Word;
};

// An unnamed table: three groups of 15 records of four words for each of the entries' Unknown5C.
extern int D_00333098[][3][60];
bool func_00196858(cAIPath* arg, float value);
float func_00250D60(float angle); // the sine
void func_00250C10(float angle, float* sine, float* cosine);
t3Vector func_00102F80(const t3Vector& v, float scale);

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
void func_00104388(void* object, int next);
void func_001033C0(void* object, int next);
void func_00104178(void* object, int next);
void func_00104688(void* object, int next);
void func_00106140(void* object, int next);
void func_00104780(void* object);
void func_00104790(void* object, int next);
void func_00104E38(void* object, int next);
void func_001055A8(void* object, int next);
void func_001075F0(void* object, int next);
void func_001029D0(void* object, int next);
void func_00108190(void* object);
void func_00108280(void* object, int next);
void func_00106A48(void* object, int next);
void func_00108368(void* object, int next);
void func_0010AEC8(void* object, int next);
void func_0010B090(void* object, int next);
void func_0010D680(void* object, int next);
void func_00110290(void* object, int next);
void func_00108310(void* object, int previous);
void func_00109858(void* object, int previous);
void func_0010B068(void* object, int previous);
void func_0010C198(void* object, int previous);
void func_00110260(void* object, int previous);
void func_00104190(void* object, int previous);
void func_00102FB0(void* object, int previous);
void func_00103EB8(void* object, int previous);
void func_00106600(void* object, int previous);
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
void func_001041B0(void* object, int arg);
void func_00102FC8(void* object, int arg);
void func_00104030(void* object, int arg);
void func_001043F8(void* object, int arg);
void func_00106668(void* object, int arg);
void func_00105DC0(void* object, int arg);
void func_00105F58(void* object, int arg);
void func_001062B0(void* object, int arg);
void func_001046B0(void* object, int arg);
void func_00104800(void* object, int arg);
void func_00104E68(void* object, int arg);
void func_001000E0(void* object);
void func_001050E8(void* object, int arg);
void func_001073E0(void* object, int arg);
void func_00100908(void* object);
void func_00108140(void* object, int arg);
void func_00108198(void* object, int arg);
void func_00106540(void* object);
void func_00106A90(void* object, int arg);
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

INCLUDE_ASM("ai/boarder", __8cBoarder);
#ifdef SKIP_ASM
cBoarder::cBoarder()
{
    t4Vector position(0.0f, 0.0f, 0.0f, 1.0f);
    t4Vector velocity(0.0f, 0.0f, 0.0f, 0.0f);
    Unknown140 = position;
    Unknown150 = velocity;
    Unknown57B0.setRider(this);
    Unknown1C8 = 0;
    Unknown470.func_00236128(Unknown4AE0);
    Unknown448 = 1.0f;
    Unknown38 = -1;
    Unknown5AE8 = -1;
    Unknown3C = 0;
    Unknown44C = 0;
    Unknown5AE4 = 0;
    Unknown5AF0 = 0;
}
#endif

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
#ifdef SKIP_ASM
// 87.4%, see doc/problematic_functions.md
// Puts the rider at the start of his path and resets him.
void cBoarder::func_00116AB8()
{
    Unknown2F0 = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
    Unknown448 = 1.0f;
    Unknown104 = 0.0f;
    Unknown108 = 0.0f;
    Unknown2E4 = 0.0f;
    Unknown300 = 0.0f;
    Unknown1D8 = 0;
    Unknown284.set(1.0f);
    Unknown304 = 0;
    Unknown29C = 0;
    Unknown384 = 0;
    Unknown388 = 0;
    func_0011F3B8(0.0f, 0);
    func_0011F3F8(0);
    Unknown46C0.func_0015EE30();
    for (int i = 0; i < 50; i++) {
        Unknown4AE0[i] = t4Matrix::Identity;
    }
    Unknown470.func_00236128(Unknown79C.Unknown3CF8 ? Unknown79C.Unknown3CF8->Unknown4 : 0);
    Unknown470.func_00236050(Unknown464->Unknown60);
    Unknown430.clear();
    Unknown424 = MS_None;
    Unknown428 = 0;

    t4Vector direction = Unknown57A4->func_00197738(0.0f);
    float angle = EA::Math::fATan2(direction.Vector.Y, direction.Vector.X);
    t4Vector position = t4Vector(Unknown57A4->Start, 1.0f) + func_0011EA00() * direction;
    func_0011CAE8(position, t4Vector(0.0f, 0.0f, 0.0f, 0.0f), 0, angle, 0.0f);
    if (Unknown79C.isLoaded()) {
        func_00129628();
    }
    func_0011F610(4);
    func_0011F608(1);
    Unknown1E4 = 0x1A;
    Unknown1E8 = 0;
    Unknown1EC = 0;
    Unknown18 = D_00337C58->Unknown730->Unknown78;
    for (int i = 0; i < 6; i++) {
        Slots[i].Unknown08 = 0;
        Slots[i].Unknown00 = 1e10f;
        Slots[i].Unknown0C = 0;
        Slots[i].Unknown04 = 0.0f;
        Slots[i].Unknown14 = Slots[i].Unknown10 = Unknown464->Unknown20[i].Unknown0;
        Slots[i].Unknown11 = Unknown464->Unknown20[i].Unknown1;
        Slots[i].Unknown12 = Unknown464->Unknown20[i].Unknown2;
        Slots[i].Unknown13 = 0;
        Slots[i].Unknown15 = Unknown464->Unknown20[i].Unknown3;
        Slots[i].Unknown16 = 0;
        Slots[i].Unknown18 = 0;
        Slots[i].Unknown1A = 0;
        Slots[i].Unknown1C = 0;
    }

    const tAIUnknown24* part = &D_00337C58->Unknown730->Unknown24->Unknown000[1];
    Unknown2D0 = Unknown140;
    Unknown1CC = 0;
    Unknown298 = part->Unknown20;
    Unknown294 = part->Unknown1C;
    Unknown290 = 1;
    Unknown1B4 = Unknown464->Unknown40;
    Unknown118 = 0;
    Unknown16C = -1;
    Unknown42C = -1;
    Unknown10C = -1;
    Unknown110 = 0;
    Unknown12C = 1.0f;
    Unknown130 = 0.0f;
    Unknown100 = -1;
    Unknown450 = t3Vector(Unknown140.Vector.X, Unknown140.Vector.Y, Unknown140.Vector.Z);
    tAIUnknownRoster* roster = D_0032B390.getRoster();
    Unknown134 = 0.0f;
    Unknown138 = 0.0f;
    Unknown13C = 0;
    Unknown308 = 0.0f;
    Unknown30C = 0.0f;
    Unknown164 = 0.0f;
    Unknown168 = 0.0f;
    Unknown418 = -1;
    Unknown374 = Unknown378 = Unknown57A0->Unknown38;
    Unknown350 = t4Vector(0.0f, 0.0f, 0.0f, 1.0f);
    Unknown360 = t4Vector(0.0f, 0.0f, 0.0f, 1.0f);
    Unknown37C = 0.0f;
    if (roster->Unknown31C == 8) {
        for (int i = 0; i < D_00337FB8.NumTrackPaths; i++) {
            cEventPath* path = &D_00337FB8.TrackPaths[i];
            tPathEventNode* event = path->func_001977F0(13);
            if (event) {
                Unknown37C = path->Unknown38 - event->ParamStart;
                break;
            }
        }
        Unknown114 = 4;
    } else {
        Unknown114 = 0;
    }
    func_00118298();
    Unknown380 = Unknown374;
    if (roster->Unknown31C == 8) {
        Unknown380 += D_00337FB8.func_00197EF0()->Unknown38 * 3.0f;
    }
    Unknown20 = 0;
    Unknown1C = Unknown464->Unknown70;
    Unknown24 = 0.0f;
    Unknown28 = BXrand() & 3;
    Unknown57B0.func_00123AB8();
    Unknown5820.func_00155AA8();
    Unknown5820.func_00155A20();
    Unknown1DC = 0;
    Unknown5820.Unknown24C = this;
}
#endif

INCLUDE_ASM("ai/boarder", func_001170D0__8cBoarder);
#ifdef SKIP_ASM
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
void cBoarder::func_00117170()
{
    cAIUnknown46C0* object = &Unknown46C0;
    object->Unknown24 = this;
    object->func_0015EE30();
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

INCLUDE_ASM("ai/boarder", update__8cBoarder);
#ifdef SKIP_ASM
// 99.41%, see doc/problematic_functions.md
void cBoarder::update()
{
    func_001166F0();
    if (!Unknown79C.Unknown3F14) {
        return;
    }
    if (!D_00337C58->Unknown730->func_0017F078()) {
        Unknown164 += Unknown150 * Unknown180 * (Unknown12C / 60.0f);
        Unknown1F0.update();
        Unknown1FC.update();
        Unknown208.update();
        Unknown214.update();
        Unknown268.update();
        Unknown220.update();
        Unknown22C.update();
        Unknown244.update();
        Unknown250.update();
        Unknown25C.update();
        Unknown284.update();
        Unknown280 = rateslide(Unknown280, Unknown278, 1.0f / 12.0f);
        Unknown27C = rateslide(Unknown27C, Unknown274, 1.0f / 12.0f);

        const tAIUnknown24* surface = &D_00337C58->Unknown730->Unknown24->Unknown000[Unknown290];
        float target = 0.0f;
        if (Unknown424 == 2) {
            target = surface->Unknown28;
        }
        Unknown308 = rateslide(Unknown308, target, 100.0f / 60.0f);
        float angle = 0.0f;
        if (Unknown420 != 2 && Unknown424 != 4) {
            const t4Matrix* matrix = &Unknown4A60;
            t4Vector up = getRow(*matrix, 2);
            float x = up * Unknown190;
            t4Vector other = getRow(*matrix, 2);
            float y = other * Unknown180;
            angle = EA::Math::fATan2(x, y);
        }
        Unknown168 = rateslide(Unknown168, angle, 0.05235988f);
        Unknown294 = rateslide(Unknown294, surface->Unknown1C, 100.0f / 60.0f);
        Unknown298 = rateslide(Unknown298, surface->Unknown20, 100.0f / 60.0f);
        target = 0.0f;
        if (Unknown424 == 2) {
            target = 1.0f;
        }
        Unknown30C = rateslide(Unknown30C, target, 0.1f / 60.0f);

        Unknown134 -= 1.0f / 60.0f;
        if (Unknown134 <= 0.0f) {
            Unknown134 = 0.0f;
        }
        Unknown138 -= 1.0f / 60.0f;
        if (Unknown138 <= 0.0f) {
            Unknown138 = 0.0f;
        }
        Unknown5AE0->func_0011C770();

        float speed = ~Unknown150;
        float allowed = speed;
        if (Unknown424 != 1) {
            float limit = 2788.8394f;
            if (Unknown134 > 0.0f) {
                limit = 3347.2222f;
            } else if (Unknown130 > 0.0f) {
                if (Unknown1C > 0.66599226f) {
                    limit = 3347.2222f;
                } else if (Unknown1C > 0.33362994f) {
                    limit = 3072.1418f;
                } else if (Unknown1C > 0.0f) {
                    limit = 2932.43f;
                }
            }
            float slower = Unknown1C4 - 3.472222f;
            if (limit < slower) {
                Unknown1C4 = slower;
            } else {
                Unknown1C4 = limit;
            }
            if (Unknown1C4 < speed) {
                Unknown150 *= Unknown1C4 / speed;
                allowed = Unknown1C4;
            }
        }
        Unknown5820.func_00155DC8(allowed);

        if (D_00337C58->Unknown730->Unknown1C->CurrentAIState == 4) {
            Unknown384 = Unknown388;
            Unknown388 = 0;
            func_00118298();
            func_00118090();
        }
        float time = D_00337C58->Unknown730->Unknown78;
        if (Unknown388 & 0x4000) {
            time = 0.0f;
        }
        Unknown18 = rateslide(Unknown18, time, 1.0f / 120.0f);

        tComputerInput input;
        func_00122E50(&input);
        Unknown5AE0->func_0011C9A0(reinterpret_cast<int>(&input));
        Unknown2F0 *= 0.98f;
        Unknown2E4 *= 0.95603746f;
        if (Unknown2E4 > 4.492007f) {
            Unknown304 = 1;
            func_00118F10(101.46069f);
            Unknown2E4 = 0.0f;
        }
        Unknown300 *= 0.9782825f;
        if (Unknown300 > 12.002146f) {
            Unknown304 = 1;
            func_00118F10(101.46069f);
            Unknown300 = 0.0f;
        }
        if (Unknown140.Vector.Z < D_00346488.Resolver.Table->Unknown0C - 10000.0f) {
            Unknown304 = 1;
            func_00118F10(101.46069f);
        }
        Unknown5820.func_00156E80();
        if (Unknown428 != 22) {
            func_0011D4E8();
        }
        int state = D_00337C58->Unknown730->Unknown1C->CurrentAIState;
        if (state >= 3 && state != 5) {
            func_00123FC8();
        }
        func_0011EFD8();
        func_00129500();
    }
    Unknown5AE0->cBoarderRender::update();
}
#endif

INCLUDE_ASM("ai/boarder", writeToReplayFrame__15cBoarderHandlerP14cBxReplayFrame);
#ifdef SKIP_ASM
void cBoarderHandler::writeToReplayFrame(cBxReplayFrame* data)
{
    cBoarderState& state = *this;
    state.StateSize = 0x450;
    state.StateMarker = 0xDEADBEF8;
    data->write(reinterpret_cast<const char*>(&state), 0x450);
    int version[2];
    version[0] = 1;
    data->write(reinterpret_cast<const char*>(version), 8);
    Unknown46C0.func_00160058(data);
    Unknown57B0.func_00123F08(data);
    Unknown5820.func_00157980(data);
    func_00109668(static_cast<cAirMotion*>(this), data);
    func_0010AED8(static_cast<cGroundMotion*>(this), data);
    func_0010C060(static_cast<cRailSlideMotion*>(this), data);
    func_001101C0(static_cast<cWipeOutMotion*>(this), data);
    func_00110770(static_cast<cWipeOutRecoverMotion*>(this), data);
    func_001043B8(static_cast<cBumpControl*>(this), data);
    func_00103E78(static_cast<cCruiseControl*>(this), data);
    func_00106A00(static_cast<cFinishLineControl*>(this), data);
    func_001061E8(static_cast<cGateAnticipateControl*>(this), data);
    func_00105030(static_cast<cLandNormalControl*>(this), data);
    func_00100558(static_cast<cNaturalAirControl*>(this), data);
    func_00105AD0(static_cast<cPrewindControl*>(this), data);
    func_00108050(static_cast<cRailSlideControl*>(this), data);
    func_00102DC0(static_cast<cSpinControl*>(this), data);
    func_00106CD8(static_cast<cResetWaitControl*>(this), data);
    short index[2];
    index[0] = D_00337FB8.func_00198688(Unknown57A0);
    index[1] = D_00337FB8.func_001986D8(Unknown57A4);
    data->write(reinterpret_cast<const char*>(index), 4);
}
#endif

INCLUDE_ASM("ai/boarder", readFromReplayFrame__15cBoarderHandlerP14cBxReplayFrame);
#ifdef SKIP_ASM
void cBoarderHandler::readFromReplayFrame(cBxReplayFrame* data)
{
    cBoarderState& state = *this;
    data->read(reinterpret_cast<char*>(&state), 0x450);
    int version[2];
    data->read(reinterpret_cast<char*>(version), 8);
    Unknown46C0.func_001600D0(data);
    Unknown57B0.func_00123F30(data);
    Unknown5820.func_001579A8(data);
    tAIUnknownCell& cell = Unknown430;
    cell.Unknown00 = func_00260CB8(&D_00346488.Resolver, cell.Unknown10, cell.Unknown12, cell.Unknown14);
    func_00109690(static_cast<cAirMotion*>(this), data);
    func_0010AF00(static_cast<cGroundMotion*>(this), data);
    func_0010C088(static_cast<cRailSlideMotion*>(this), data);
    func_00110218(static_cast<cWipeOutMotion*>(this), data);
    func_00110798(static_cast<cWipeOutRecoverMotion*>(this), data);
    func_001043E0(static_cast<cBumpControl*>(this), data);
    func_00103EA0(static_cast<cCruiseControl*>(this), data);
    func_00106A28(static_cast<cFinishLineControl*>(this), data);
    func_00106210(static_cast<cGateAnticipateControl*>(this), data);
    func_00105058(static_cast<cLandNormalControl*>(this), data);
    func_00100580(static_cast<cNaturalAirControl*>(this), data);
    func_00105AF8(static_cast<cPrewindControl*>(this), data);
    func_00108078(static_cast<cRailSlideControl*>(this), data);
    func_00102DE8(static_cast<cSpinControl*>(this), data);
    func_00106D00(static_cast<cResetWaitControl*>(this), data);
    short index[2];
    data->read(reinterpret_cast<char*>(index), 4);
    Unknown57A0 = &D_00337FB8.TrackPaths[index[0]];
    Unknown57A4 = &D_00337FB8.AIPaths[index[1]];
}
#endif

INCLUDE_ASM("ai/boarder", func_00118068__8cBoarderP10cEventPathP7cAIPath);
#ifdef SKIP_ASM
void cBoarder::func_00118068(cEventPath* first, cAIPath* second)
{
    Unknown57A0 = first;
    Unknown57A4 = second;
    Unknown344 = 0;
    Unknown340 = 0;
    Unknown348 = 0;
    Unknown390.Unknown14 = -1;
    Unknown3B0.Unknown14 = -1;
}
#endif

INCLUDE_ASM("ai/boarder", func_00118090__8cBoarder);
#ifdef SKIP_ASM
// 96.9%, see doc/problematic_functions.md
void cBoarder::func_00118090()
{
    Unknown340 = Unknown344;
    Unknown344 = Unknown57A4->func_00197478(Unknown140, &Unknown350, &Unknown348, &Unknown390);
    Unknown360 = Unknown57A4->getPathPos(Unknown344 + 800.0f, 0);
    if (Unknown418 < 0) {
        if (Unknown348 > 500.0f && D_00337C58->Unknown730->Unknown1C->Tick % 60 == 0) {
            func_00118830(0);
        } else if (Unknown57A4->getLength() - 200.0f < Unknown344) {
            func_00118830(1);
        } else if (Unknown57A4->isForkInPath(Unknown340, Unknown344)) {
            func_00118830(0);
        }
    }
    Unknown370 = EA::Math::fATan2(Unknown360.Vector.Y - Unknown350.Vector.Y, Unknown360.Vector.X - Unknown350.Vector.X);
}
#endif

INCLUDE_ASM("ai/boarder", func_00118298__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_00118298()
{
    t4Vector nearest(0.0f, 0.0f, 0.0f, 1.0f);
    float distance;
    float along = Unknown57A0->func_00197478(Unknown140, &nearest, &distance, &Unknown3B0);
    Unknown374 = Unknown57A0->Unknown38 - along;
    if (Unknown114 > 0) {
        cEventPath* path = D_00337FB8.func_00197EF0();
        if (Unknown374 - Unknown378 > path->Unknown38 * 0.5f) {
            Unknown378 = Unknown374;
        }
    }
    tPathEventNode** events;
    int count;
    if (Unknown374 < Unknown378) {
        count = Unknown57A0->getEventsInRange(Unknown378, Unknown374, &events, &Unknown388, 0);
        Unknown378 = Unknown374;
    } else {
        count = Unknown57A0->getEventsInRange(Unknown378, Unknown378, &events, &Unknown388, 0);
    }
    if (Unknown418 < 0) {
        cEventPath* previous = Unknown57A0;
        if (distance > 500.0f && D_00337C58->Unknown730->Unknown1C->Tick % 60 == 0) {
            func_00118610(0);
        } else if (Unknown57A0->getLength() - 200.0f < along) {
            func_00118610(1);
        } else if (Unknown57A0->isForkInPath(Unknown378, Unknown374)) {
            func_00118610(0);
        }
        if (Unknown57A0 != previous) {
            Unknown388 = 0;
            Unknown3B0.Unknown14 = -1;
            along = Unknown57A0->func_00197478(Unknown140, &nearest, &distance, &Unknown3B0);
            Unknown374 = Unknown57A0->Unknown38 - along;
            if (Unknown374 < Unknown378) {
                count += Unknown57A0->getEventsInRange(Unknown378, Unknown374, &events, &Unknown388, count);
                Unknown378 = Unknown374;
            }
        }
    }
    int found = 0;
    int i;
    for (i = 0; i < count; i++) {
        found |= 1 << events[i]->Type;
        func_0011A348(events[i]);
    }
    for (i = 0; i < 32; i++) {
        if (((~found & Unknown384) >> i) & 1) {
            tPathEventNode event;
            event.Type = i;
            event.Arg = 0;
            func_0011A348(&event);
        }
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_00118610__8cBoarderi);
#ifdef SKIP_ASM
// Picks the event path that fits where the rider is and where he is heading. With leave set, he must change paths.
void cBoarder::func_00118610(int leave)
{
    t4Vector position = getAhead(800.0f);
    cEventPath* paths[3];
    t4Vector nearest;
    float distance;
    float best = 1e37f;
    cEventPath* found = Unknown57A0;
    int count = D_00337FB8.func_00198110(position, paths, 3);
    for (int i = 0; i < count; i++) {
        if (leave && paths[i] == Unknown57A0) {
            continue;
        }
        float along = paths[i]->func_00197250(position, &nearest, &distance);
        if (paths[i] == Unknown57A0 && fabsf(paths[i]->Unknown38 - Unknown374 - along) > 1600.0f) {
            Unknown3B0.Unknown14 = -1;
        }
        t4Vector ahead = position - paths[i]->getPathPos(along + 800.0f, 0);
        t4Vector away = Unknown140 - nearest;
        float total = away * away + ahead * ahead;
        if (total < best) {
            found = paths[i];
            best = total;
        }
    }
    Unknown57A0 = found;
}
#endif

INCLUDE_ASM("ai/boarder", func_00118830__8cBoarderi);
#ifdef SKIP_ASM
// Picks the AI path that fits where the rider is and where he is heading. With leave set, he must change paths. A computer
// rider also looks at the paths' attributes: he wants 0, 50 or 100, by the race and how he is doing.
void cBoarder::func_00118830(int leave)
{
    t4Vector position = getAhead(800.0f);
    cAIPath* paths[6];
    t4Vector nearest;
    float distance;
    float best = 1e37f;
    cAIPath* found = 0;
    int wanted = 50;
    if (Unknown41C == 0) {
        if (Unknown420 == 2) {
            if (Unknown110 == 0) {
                wanted = 0;
            } else if (Unknown1C < 0.0f) {
                wanted = 100;
            }
        } else if (Unknown420 == 0) {
            if (Unknown1C < 0.10337617f) {
                wanted = 100;
            } else if (Unknown110 == 2 || Unknown110 == 3) {
                wanted = 0;
            }
        } else {
            if (Unknown1C < 0.31186903f) {
                wanted = 100;
            } else if (Unknown110 == 3 || Unknown110 == 4) {
                wanted = 0;
            }
        }
        float skill = func_00122E20();
        unsigned int chance = func_0023D4D8() % 100;
        if (chance > static_cast<unsigned int>(skill * 100.0f)) {
            wanted = 50;
        }
    }
    int count = D_00337FB8.func_00197F28(position, paths, 6, 0);
    for (int i = 0; i < count; i++) {
        if (paths[i] == Unknown57A4 && leave) {
            continue;
        }
        float along = paths[i]->func_00197250(position, &nearest, &distance);
        if (along > paths[i]->getLength() - 200.0f) {
            continue;
        }
        t4Vector ahead = position - paths[i]->getPathPos(along + 800.0f, 0);
        t4Vector away = Unknown140 - nearest;
        float total = away * away + ahead * ahead;
        if (Unknown41C == 0) {
            int difference = paths[i]->PathAttributes - wanted;
            if (difference < 0) {
                difference = -difference;
            }
            total -= (100 - difference) * 23187.357f;
        }
        if (total < best) {
            found = paths[i];
            best = total;
            if (found == Unknown57A4) {
                found = 0;
            }
        }
    }
    if (found) {
        Unknown57A4 = found;
        Unknown390.Unknown14 = -1;
        Unknown344 = found->func_00197478(Unknown140, &Unknown350, &Unknown348, &Unknown390);
        Unknown360 = Unknown57A4->getPathPos(Unknown344 + 800.0f, 0);
        Unknown340 = Unknown344;
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_00118C08__8cBoarderf);
#ifdef SKIP_ASM
// 99.9%, see doc/problematic_functions.md
// Follows the AI path to a distance ahead of the rider, changing to another one when that fits better.
void cBoarder::func_00118C08(float ahead)
{
    cAIPath* paths[6];
    t4Vector nearest;
    t4Vector position;
    float distance;
    cAIPath* found = 0;
    float best = 1e37f;
    float length = Unknown57A4->getLength();
    if (Unknown344 + ahead <= length) {
        position = Unknown57A4->getPathPos(Unknown344 + ahead, 0);
    } else {
        t4Vector direction = Unknown57A4->func_00197738(length);
        t4Vector end = Unknown57A4->getPathPos(length, 0);
        position = end + direction * (ahead - (length - Unknown344));
    }
    int count = D_00337FB8.func_00197F08(position, paths, 6);
    for (int i = 0; i < count; i++) {
        float along = paths[i]->func_00197250(position, &nearest, &distance);
        if (paths[i]->getLength() - 200.0f < along) {
            continue;
        }
        t4Vector onward = position - paths[i]->getPathPos(along + 800.0f, 0);
        t4Vector away = position - nearest;
        float total = away * away + onward * onward;
        if (total < best) {
            found = paths[i];
            best = total;
            if (found == Unknown57A4) {
                found = 0;
            }
        }
    }
    if (found) {
        Unknown57A4 = found;
        Unknown390.Unknown14 = -1;
    }
    Unknown344 = Unknown57A4->func_00197478(position, &Unknown350, &Unknown348, &Unknown390);
    Unknown360 = Unknown57A4->getPathPos(Unknown344 + 800.0f, 0);
    Unknown340 = Unknown344;
}
#endif

INCLUDE_ASM("ai/boarder", func_00118F10__8cBoarderf);
#ifdef SKIP_ASM
// 99.28%, see doc/problematic_functions.md
// Puts the rider back on his path, near the others when he is far behind.
void cBoarder::func_00118F10(float time)
{
    if (Unknown418 >= 0 || !func_00196858(Unknown57A4, Unknown344)) {
        return;
    }
    if (Unknown41C == 1) {
        D_00343050->func_00218EB0(this);
    }
    tAIUnknownRoster* roster = D_0032B390.getRoster();
    if (roster->Unknown320 == 0) {
        if (D_0032B390.Roster.Count >= 2) {
            float sum = -Unknown374;
            for (int i = 0; i < roster->Count; i++) {
                sum += D_00337C58->Unknown730->func_001814A8(i)->Unknown374;
            }
            func_00119BE0(sum / (roster->Count - 1), time);
            return;
        }
    } else if (D_0032B390.Roster.Count >= 2 && Unknown374 > 10000.0f && roster->Unknown31C != 8 &&
               (roster->Unknown320 == 2 || roster->Unknown320 == 7 || roster->Unknown320 == 4)) {
        int place = Unknown110 >= roster->Count - 1 ? Unknown110 - 1 : Unknown110 + 1;
        float speed = 0.0f;
        int i = 0;
        if (roster->Count > 0) {
            do {
                cBoarder* other = D_00337C58->Unknown730->func_001814A8(i);
                if (D_00337C58->Unknown730->func_001814A8(i)->Unknown110 == place) {
                    speed = ~other->Unknown150;
                    break;
                }
                i++;
            } while (i < roster->Count);
        }
        if (Unknown464->Unknown65 < 0) {
            speed = 0.0f;
        }
        Unknown5AE0->cResetWaitControlState::Unknown0C = time;
        Unknown5AE0->cResetWaitControlState::Unknown14 = -1;
        Unknown5AE0->cResetWaitControlState::Unknown10 = speed * 0.8003195f;
        func_0011F610(4);
        func_0011F608(22);
        return;
    }
    Unknown5AE0->cResetWaitControlState::Unknown0C = time;
    Unknown5AE0->cResetWaitControlState::Unknown14 = -1;
    Unknown5AE0->cResetWaitControlState::Unknown10 = 0.0f;
    func_0011F610(4);
    func_0011F608(22);
}
#endif

INCLUDE_ASM("ai/boarder", func_00119218__FPv);
#ifdef SKIP_ASM
// Nothing calls it.
void* func_00119218(void* object)
{
    return object;
}
#endif

INCLUDE_ASM("ai/boarder", func_00119220__8cBoarderfi);

INCLUDE_ASM("ai/boarder", func_00119BE0__8cBoarderff);
#ifdef SKIP_ASM
void cBoarder::func_00119BE0(float first, float second)
{
    if (Unknown418 < 0 && func_00196858(Unknown57A4, Unknown344)) {
        if (first < 0.0f) {
            first = 0.0f;
        }
        Unknown5AE0->cResetWaitControlState::Unknown0C = second;
        Unknown5AE0->cResetWaitControlState::Unknown10 = first;
        Unknown5AE0->cResetWaitControlState::Unknown14 = -1;
        func_0011F610(4);
        func_0011F608(0x16);
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_00119C90__8cBoarderffi);
#ifdef SKIP_ASM
void cBoarder::func_00119C90(float first, float second, int third)
{
    if (Unknown418 < 0 && func_00196858(Unknown57A4, Unknown344)) {
        Unknown5AE0->cResetWaitControlState::Unknown14 = third;
        Unknown5AE0->cResetWaitControlState::Unknown10 = first;
        Unknown5AE0->cResetWaitControlState::Unknown0C = second;
        func_0011F610(4);
        func_0011F608(0x16);
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_00119D30__8cBoarderffi);
#ifdef SKIP_ASM
// 98.4%, see doc/problematic_functions.md
void cBoarder::func_00119D30(float first, float second, int third)
{
    t4Vector position;
    Unknown57A0 = D_00337FB8.func_001982D0(&position, first);
    float best = 1e37f;
    cAIPath* paths[6];
    int count = D_00337FB8.func_00197F08(position, paths, 6);
    t4Vector nearest;
    float distance;
    for (int i = 0; i < count; i++) {
        float along = paths[i]->func_00197250(position, &nearest, &distance);
        if (distance < best) {
            best = distance;
            Unknown57A4 = paths[i];
            Unknown348 = distance;
            Unknown344 = along;
            Unknown340 = along;
            Unknown350 = nearest;
            Unknown390.Unknown14 = -1;
        }
    }
    Unknown360 = Unknown57A4->getPathPos(Unknown344 + 800.0f, 0);
    Unknown370 = EA::Math::fATan2(Unknown360.Vector.Y - Unknown350.Vector.Y, Unknown360.Vector.X - Unknown350.Vector.X);
    Unknown3B0.Unknown14 = -1;
    Unknown390.Unknown14 = -1;
    Unknown374 = Unknown57A0->Unknown38 - Unknown57A0->func_00197478(Unknown350, &nearest, &distance, &Unknown3B0);
    if (Unknown114 > 0) {
        float length = D_00337FB8.func_00197EF0()->Unknown38;
        float ahead = Unknown374 - Unknown378;
        if (ahead < 0.0f || ahead > length * 0.5f) {
            Unknown378 = Unknown374;
        }
    }
    func_00119220(second, third);
}
#endif

INCLUDE_ASM("ai/boarder", func_0011A020__8cBoarderffi);
#ifdef SKIP_ASM
void cBoarder::func_0011A020(float first, float second, int index)
{
    float value = D_00337C58->Unknown730->func_001814A8(index)->Unknown374 + first;
    if (value < 0.0f) {
        value = 0.0f;
    }
    func_00119D30(value, second, 1);
}
#endif

INCLUDE_ASM("ai/boarder", func_0011A098__8cBoarderRC8t4Matrix);
#ifdef SKIP_ASM
// 98.3%, see doc/problematic_functions.md
// Puts the rider at his place by a start position: 300 units to the side of it, ahead of it or both.
void cBoarder::func_0011A098(const t4Matrix& start)
{
    t4Vector position;
    position = t4Vector(start.Rows[3]);
    t4Vector offset(0.0f, 0.0f, 0.0f, 0.0f);
    if (Unknown460 == 0) {
        offset = t4Vector(-1.0f, 0.0f, 0.0f, 0.0f);
    } else if (Unknown460 == 1) {
        offset = t4Vector(-1.0f, 1.0f, 0.0f, 0.0f);
    } else if (Unknown460 == 2) {
        offset = t4Vector(0.0f, 1.0f, 0.0f, 0.0f);
    } else if (Unknown460 == 3) {
        offset = t4Vector(1.0f, 1.0f, 0.0f, 0.0f);
    } else if (Unknown460 == 4) {
        offset = t4Vector(1.0f, 0.0f, 0.0f, 0.0f);
    }
    offset = start * offset * 300.0f;
    position += offset;
    t4Vector direction = start * t4Vector(0.0f, 1.0f, 0.0f, 0.0f);
    float angle = EA::Math::fATan2(direction.Vector.Y, direction.Vector.X);
    func_0011CAE8(position, t4Vector(0.0f, 0.0f, 0.0f, 0.0f), 0, angle, 0.0f);
    if (Unknown38 >= 0) {
        (D_00337C58->Unknown730->Views + Unknown38)->Unknown10->func_00177DB0();
    }
}
#endif

// Descriptive name: whether an event of a type has begun since the previous mask.
static inline int isEventNew(int previous, int current, int type)
{
    return ((current & ~previous) >> type) & 1;
}

// Descriptive name: whether an event of a type has ended since the previous mask.
static inline int isEventOver(int previous, int current, int type)
{
    return ((~current & previous) >> type) & 1;
}

INCLUDE_ASM("ai/boarder", func_0011A348__8cBoarderP14tPathEventNode);
#ifdef SKIP_ASM
// 92.9%, see doc/problematic_functions.md
void cBoarder::func_0011A348(tPathEventNode* event)
{
    if (isEventNew(Unknown384, Unknown388, event->Type)) {
        if (D_00337C58->Unknown730->LessonMan) {
            if (event->Type == 0x10) {
                D_00337C58->Unknown730->LessonMan->func_0014D928(event->Arg);
            }
            if (event->Type == 0xA) {
                D_00337C58->Unknown730->LessonMan->func_0014D930();
            }
            return;
        }
        if (event->Type == 0xA && Unknown114 == 0) {
            func_0011DA40();
        }
        if (event->Type == 0xD && Unknown114 > 0) {
            Unknown5820.func_00155CA0(Unknown114);
            Unknown114--;
        }
        if (event->Type == 0xC && Unknown418 < 0) {
            D_00343050->func_00233EE0(this);
            func_0011E6F8(event->Arg);
        }
    }
    if (isEventNew(Unknown384, Unknown388, event->Type)) {
        if (event->Type == 0xC) {
            D_00343050->func_00233EE0(this);
            D_00343050->func_00233BA0(this, Unknown10C, Unknown110);
            Unknown10C = Unknown110;
        }
        if (D_00337C58->Unknown730->func_0017F1F0(Unknown460)) {
            switch (event->Type) {
            case 1:
                D_00343050->func_00225318(0);
                break;
            case 9:
                D_00343050->func_00225318(9);
                break;
            case 18:
                if (Unknown114 == 0) {
                    D_00343050->func_00225318(10);
                    D_00343050->func_0021E528(this);
                }
                break;
            case 19:
                D_00343050->func_00234558(this, 0);
                break;
            case 20:
                D_00343050->func_00234558(this, 1);
                break;
            case 21:
                D_00343050->func_00234610(this, 0);
                break;
            case 22:
                D_00343050->func_00233740(this);
                break;
            case 10:
                if (Unknown114 == 0) {
                    D_00343050->func_00225318(10);
                }
                break;
            }
        }
    }
    if (isEventNew(Unknown384, Unknown388, event->Type)) {
        D_00343050->func_0021C0A0(this, &event->Type, 1);
    }
    if (isEventOver(Unknown384, Unknown388, event->Type)) {
        D_00343050->func_0021C0A0(this, &event->Type, 0);
    }
    if (event->Type == 0xE) {
        if (isEventNew(Unknown384, Unknown388, event->Type)) {
            D_00343050->func_0021D0B0(0);
        } else if (isEventOver(Unknown384, Unknown388, event->Type)) {
            D_00343050->func_0021D5C8();
        }
    }
    if (event->Type == 0x17) {
        if (isEventNew(Unknown384, Unknown388, event->Type)) {
            D_00343050->func_0021D0B0(1);
        } else if (isEventOver(Unknown384, Unknown388, event->Type)) {
            D_00343050->func_0021D5C8();
        }
    }
    if (event->Type == 0x18) {
        if (isEventNew(Unknown384, Unknown388, event->Type)) {
            D_00343050->func_0021D0B0(2);
        } else if (isEventOver(Unknown384, Unknown388, event->Type)) {
            D_00343050->func_0021D5C8();
        }
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_0011A798__8cBoarderRC8t4VectorT1T1);
#ifdef SKIP_ASM
void cBoarder::func_0011A798(const t4Vector& position, const t4Vector& a, const t4Vector& b)
{
    Unknown5AE0->func_00136E70(position, a, b);
}
#endif

INCLUDE_ASM("ai/boarder", func_0011A7A0__8cBoarderf);
#ifdef SKIP_ASM
void cBoarder::func_0011A7A0(float)
{
}
#endif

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
#ifdef SKIP_ASM
// Descriptive name: turns the rider's sequences to an angle. Inlined in retail: written in place, func_0011A840 drops to
// 99.8%, because the two stores no longer go through the saved address of the sequences.
static inline void setDirection(cAIUnknown46C0* sequences, int fakie, float angle)
{
    sequences->Unknown020 = minradian(angle);
    sequences->Unknown014 = fakie;
}

// Descriptive name.
static inline t4Matrix* getMatrices(cAIUnknown3CF8* bones)
{
    return bones ? bones->Unknown4 : 0;
}

void cBoarder::func_0011A840(int countdown)
{
    func_00116AB8();
    Unknown46C0.func_0015FCF8(0x1FF, 0, 5);
    Unknown46C0.func_0015F390(1.0f);
    t4Matrix matrix;
    matrix = t4Matrix::Identity;
    Unknown79C.func_002083D8(&matrix);
    Unknown79C.func_002083E8(&matrix);
    t4Matrix* bones = getMatrices(Unknown79C.Unknown3CF8);
    t4Matrix* base = getMatrices(Unknown79C.Unknown3CFC);
    t3Matrix rotation = as3Matrix(base[0]);
    rotation.transpose();
    Unknown3D0 = rotation * as3Matrix(bones[15]);
    Unknown3F4 = rotation * as3Matrix(bones[18]);
    Unknown46C0.func_0015EE30();
    Unknown1B4 = Unknown464->Unknown40;
    setDirection(&Unknown46C0, Unknown1B4, Unknown1B4 ? 3.1415927f : 0.0f);
    if (countdown) {
        Unknown46C0.func_0015FCF8(0x1FC, 0, 5);
        Unknown238.clear();
        Unknown1C0 = func_0011E9D8();
    } else {
        Unknown46C0.func_0015FCF8(0, 0, 5);
        Unknown1C0 = 0.0f;
    }
    if (Unknown464->Unknown3C == 2 || Unknown464->Unknown3C == 0xB) {
        Unknown46C0.func_0015FCF8(0x2F4, 0, 5);
    } else {
        Unknown46C0.func_0015FCF8(0x2F0, 0, 5);
    }
}
#endif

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
// 89.8%, see doc/problematic_functions.md
#ifdef SKIP_ASM
void cBoarder::func_0011B018(float value)
{
    float amount = value * (Unknown464->Unknown0E[15] * 0.35966223f * (1.0f / 255.0f) + 0.9787758f);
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
        Unknown1C = 1.0f;
        Unknown24 = 1.0f;
    } else if (Unknown418 < 0 && Unknown1C != 0.0f) {
        Unknown1C -= (Unknown464->Unknown0E[13] * -15.210359f * (1.0f / 255.0f) + 15.483508f) * 9.166667e-06f;
        if (Unknown1C < 0.0f) {
            Unknown1C = 0.0f;
        }
    }
}
#endif

INCLUDE_ASM("ai/boarder", __15cBoarderHandleris);
#ifdef SKIP_ASM
// 99.3%, see doc/problematic_functions.md
cBoarderHandler::cBoarderHandler(short bucket) : cBxSortObjNode(bucket, 0x3EF)
{
    Unknown5AE0 = this;
    Unknown700.setOwner(this);
    Unknown700.func_00123098(Unknown6E0);
    D_00337C58->Unknown730->Unknown30->func_0014FA70(&Unknown700);
}
#endif

INCLUDE_ASM("ai/boarder", func_0011C648__15cBoarderHandleri);
#ifdef SKIP_ASM
void cBoarderHandler::func_0011C648(int state)
{
    if (state != Unknown424) {
        func_0011C6B0(state);
        int previous = Unknown424;
        Unknown424 = static_cast<eMotionState>(state);
        func_0011C710(previous);
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_0011C6B0__15cBoarderHandleri);
#ifdef SKIP_ASM
void cBoarderHandler::func_0011C6B0(int next)
{
    switch (Unknown424) {
    case 0:
        break;
    case 1:
        func_00108368(static_cast<cAirMotion*>(this), next);
        break;
    case 2:
        func_0010AEC8(static_cast<cGroundMotion*>(this), next);
        break;
    case 3:
        func_0010B090(static_cast<cRailSlideMotion*>(this), next);
        break;
    case 4:
        break;
    case 5:
        func_0010D680(static_cast<cWipeOutMotion*>(this), next);
        break;
    case 6:
        func_00110290(static_cast<cWipeOutRecoverMotion*>(this), next);
        break;
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_0011C710__15cBoarderHandleri);
#ifdef SKIP_ASM
void cBoarderHandler::func_0011C710(int previous)
{
    switch (Unknown424) {
    case 0:
        break;
    case 1:
        func_00108310(static_cast<cAirMotion*>(this), previous);
        break;
    case 2:
        func_00109858(static_cast<cGroundMotion*>(this), previous);
        break;
    case 3:
        func_0010B068(static_cast<cRailSlideMotion*>(this), previous);
        break;
    case 4:
        break;
    case 5:
        func_0010C198(static_cast<cWipeOutMotion*>(this), previous);
        break;
    case 6:
        func_00110260(static_cast<cWipeOutRecoverMotion*>(this), previous);
        break;
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_0011C770__15cBoarderHandler);
#ifdef SKIP_ASM
void cBoarderHandler::func_0011C770()
{
    switch (Unknown424) {
    case 0:
        break;
    case 1:
        func_00108378(static_cast<cAirMotion*>(this));
        break;
    case 2:
        func_0010A0D8(static_cast<cGroundMotion*>(this));
        break;
    case 3:
        func_0010B0D0(static_cast<cRailSlideMotion*>(this));
        break;
    case 4:
        func_0010AFE0(static_cast<cStaticMotion*>(this));
        break;
    case 5:
        func_0010C2F0(static_cast<cWipeOutMotion*>(this));
        break;
    case 6:
        func_001102C8(static_cast<cWipeOutRecoverMotion*>(this));
        break;
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_0011C7D8__15cBoarderHandleri);
#ifdef SKIP_ASM
void cBoarderHandler::func_0011C7D8(int state)
{
    if (state != Unknown428) {
        func_0011C840(state);
        int previous = Unknown428;
        Unknown428 = state;
        func_0011C8E8(previous);
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_0011C840__15cBoarderHandleri);
#ifdef SKIP_ASM
void cBoarderHandler::func_0011C840(int next)
{
    switch (Unknown428) {
    case 0:
        break;
    case 2:
        func_00104388(static_cast<cBumpControl*>(this), next);
        break;
    case 3:
        func_001033C0(static_cast<cCruiseControl*>(this), next);
        break;
    case 4:
        func_00104178(static_cast<cChangeFakieControl*>(this), next);
        break;
    case 5:
        func_00104688(static_cast<cFakieCruiseControl*>(this), next);
        break;
    case 8:
        func_00106140(static_cast<cGateAnticipateControl*>(this), next);
        break;
    case 10:
        func_00104780(static_cast<cJumpControl*>(this));
        break;
    case 11:
        func_00104790(static_cast<cLandHardControl*>(this), next);
        break;
    case 12:
        func_00104E38(static_cast<cLandNormalControl*>(this), next);
        break;
    case 14:
        func_001055A8(static_cast<cPrewindControl*>(this), next);
        break;
    case 15:
        func_001075F0(static_cast<cRailSlideControl*>(this), next);
        break;
    case 16:
        func_001029D0(static_cast<cSpinControl*>(this), next);
        break;
    case 19:
        func_00108190(static_cast<cWipeOutControl*>(this));
        break;
    case 20:
        func_00108280(static_cast<cWipeOutRecoverControl*>(this), next);
        break;
    case 22:
        func_00106A48(static_cast<cResetWaitControl*>(this), next);
        break;
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_0011C8E8__15cBoarderHandleri);
#ifdef SKIP_ASM
void cBoarderHandler::func_0011C8E8(int previous)
{
    switch (Unknown428) {
    case 0:
        break;
    case 2:
        func_00104190(static_cast<cBumpControl*>(this), previous);
        break;
    case 3:
        func_00102FB0(static_cast<cCruiseControl*>(this), previous);
        break;
    case 4:
        func_00103EB8(static_cast<cChangeFakieControl*>(this), previous);
        break;
    case 6:
        func_00106600(static_cast<cFinishLineControl*>(this), previous);
        break;
    case 7:
        cGate2BaseControl::func_00105D80(previous);
        break;
    case 8:
        func_00105F48(static_cast<cGateAnticipateControl*>(this), previous);
        break;
    case 9:
        func_00106228(static_cast<cGateLaunchControl*>(this), previous);
        break;
    case 11:
        func_00104788(static_cast<cLandHardControl*>(this), previous);
        break;
    case 12:
        func_001049F8(static_cast<cLandNormalControl*>(this), previous);
        break;
    case 13:
        func_001000B8(static_cast<cNaturalAirControl*>(this), previous);
        break;
    case 14:
        func_00105070(static_cast<cPrewindControl*>(this), previous);
        break;
    case 15:
        func_00106DC8(static_cast<cRailSlideControl*>(this), previous);
        break;
    case 16:
        func_00100598(static_cast<cSpinControl*>(this), previous);
        break;
    case 19:
        func_00108110(static_cast<cWipeOutControl*>(this), previous);
        break;
    case 21:
        func_00106500(static_cast<cLessonWaitControl*>(this), previous);
        break;
    case 22:
        func_00106A88(static_cast<cResetWaitControl*>(this), previous);
        break;
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_0011C9A0__15cBoarderHandleri);
#ifdef SKIP_ASM
void cBoarderHandler::func_0011C9A0(int arg)
{
    switch (Unknown428) {
    case 0:
        break;
    case 1:
        func_00106A40(static_cast<cVoidControl*>(this));
        break;
    case 2:
        func_001041B0(static_cast<cBumpControl*>(this), arg);
        break;
    case 3:
        func_00102FC8(static_cast<cCruiseControl*>(this), arg);
        break;
    case 4:
        func_00104030(static_cast<cChangeFakieControl*>(this), arg);
        break;
    case 5:
        func_001043F8(static_cast<cFakieCruiseControl*>(this), arg);
        break;
    case 6:
        func_00106668(static_cast<cFinishLineControl*>(this), arg);
        break;
    case 7:
        func_00105DC0(static_cast<cGate2BaseControl*>(this), arg);
        break;
    case 8:
        func_00105F58(static_cast<cGateAnticipateControl*>(this), arg);
        break;
    case 9:
        func_001062B0(static_cast<cGateLaunchControl*>(this), arg);
        break;
    case 10:
        func_001046B0(static_cast<cJumpControl*>(this), arg);
        break;
    case 11:
        func_00104800(static_cast<cLandHardControl*>(this), arg);
        break;
    case 12:
        func_00104E68(static_cast<cLandNormalControl*>(this), arg);
        break;
    case 13:
        func_001000E0(static_cast<cNaturalAirControl*>(this));
        break;
    case 14:
        func_001050E8(static_cast<cPrewindControl*>(this), arg);
        break;
    case 15:
        func_001073E0(static_cast<cRailSlideControl*>(this), arg);
        break;
    case 16:
        func_00100908(static_cast<cSpinControl*>(this));
        break;
    case 17:
        cSitAndWaitControl::func_00105BC0(arg);
        break;
    case 18:
        cGetupFromSitControl::func_00105C60(arg);
        break;
    case 19:
        func_00108140(static_cast<cWipeOutControl*>(this), arg);
        break;
    case 20:
        func_00108198(static_cast<cWipeOutRecoverControl*>(this), arg);
        break;
    case 21:
        func_00106540(static_cast<cLessonWaitControl*>(this));
        break;
    case 22:
        func_00106A90(static_cast<cResetWaitControl*>(this), arg);
        break;
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_0011CA88__8cBoarder);
#ifdef SKIP_ASM
cBxCamera* cBoarder::func_0011CA88()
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

INCLUDE_ASM("ai/boarder", func_0011CAE8__8cBoarderRC8t4VectorT1iff);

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
// 88.5%, see doc/problematic_functions.md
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

// Descriptive name.
static inline int clamp(int x, int low, int high)
{
    return x < low ? low : (x < high ? x : high);
}

// Descriptive name: the cell of the course at a place.
static inline int getCell(const cAIUnknownRefMan& man, float x, float y)
{
    cAIUnknownRefTable* table = man.Table;
    int column = EA::Math::floatToInt((x - table->Unknown04 + table->Unknown28) / table->Unknown28) - 1;
    int row = EA::Math::floatToInt((y - table->Unknown08 + table->Unknown28) / table->Unknown28) - 1;
    column = clamp(column, 0, table->Unknown2C - 1);
    row = clamp(row, 0, man.Table->Unknown30 - 1);
    return row * man.Table->Unknown2C + column;
}

INCLUDE_ASM("ai/boarder", func_0011D438__8cBoarder);
#ifdef SKIP_ASM
// 88.5%, see doc/problematic_functions.md
void cBoarder::func_0011D438()
{
    Unknown16C = getCell(D_00346488.Resolver, Unknown140.Vector.X, Unknown140.Vector.Y);
}
#endif

INCLUDE_ASM("ai/boarder", func_0011D4E8__8cBoarder);
#ifdef SKIP_ASM
// 97.2%, see doc/problematic_functions.md
// Every 18 ticks, picks how the rider leans (the third animation layer) from his speed and the direction he moves in.
void cBoarder::func_0011D4E8()
{
    if (Unknown428 == 1) {
        return;
    }
    int phase = D_00337C58->Unknown730->Unknown1C->Tick % 18;
    float speed = ~Unknown150;
    if (phase != 0) {
        return;
    }
    int id;
    if (speed < 138.88889f) {
        id = 0x2F0;
        if (Unknown464->Unknown3C == 2 || Unknown464->Unknown3C == 0xB) {
            int current = Unknown46C0.func_0015FDD0(0);
            if (current == 0 || current == 0x1FE || current == 0x1FD || current == 0x1FC) {
                id = 0x2F4;
            }
        }
    } else {
        float forward = Unknown150 * getRow(Unknown4AA0, 1);
        if (speed < 833.3333f) {
            id = forward < 0.0f ? 0x2F1 : 0x2F4;
        } else {
            float side = Unknown150 * getRow(Unknown4AA0, 0);
            float up = Unknown150 * getRow(Unknown4AA0, 2);
            float sideSize = fabsf(side);
            float upSize = fabsf(up);
            if (sideSize < upSize && upSize > 611.1111f) {
                id = up < 0.0f ? 0x2F8 : 0x2F3;
            } else if (sideSize > 416.66666f) {
                id = side < 0.0f ? 0x2F6 : 0x2F7;
            } else {
                id = forward < 0.0f ? 0x2F2 : 0x2F5;
            }
        }
    }
    if (id != Unknown46C0.func_0015FDD0(2)) {
        Unknown46C0.func_0015FCF8(id, 0, 5);
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_0011D7B0__8cBoarder);
#ifdef SKIP_ASM
float cBoarder::func_0011D7B0()
{
    float scale = Unknown464->Unknown1E * (Unknown464->Unknown0E[4] * 2.1457789f * (1.0f / 255.0f) + 0.79599f);
    return Unknown130 * 7.999995f * scale + scale;
}
#endif

INCLUDE_ASM("ai/boarder", func_0011D830__8cBoarderRC17tAIUnknownWipeOut);
#ifdef SKIP_ASM
// Starts a wipe-out: the unbanked trick points are lost.
void cBoarder::func_0011D830(const tAIUnknownWipeOut& wipeOut)
{
    cAIUnknown5820* tricks = &Unknown5820;
    float value = tricks->func_00155410();
    if (value > 0.0f && Unknown24 > 0.0f && !func_0011F430()) {
        Unknown1C = Unknown1C < 0.66599226f ? Unknown1C : 0.66599226f;
        Unknown24 = 0.0f;
    }
    D_00343050->Wipeout(this, value);
    Unknown5AE0->cWipeoutMotionState::WipeOut = wipeOut;
    func_0011F608(0x13);
    func_0011F610(5);
    func_00122D90(2);
    func_00122D80(~wipeOut.Velocity);
    tricks->Unknown44 = -1;
}
#endif

INCLUDE_ASM("ai/boarder", func_0011D998__8cBoarder);
#ifdef SKIP_ASM
int cBoarder::func_0011D998()
{
    int result = 0;
    if (Unknown418 >= 0 && Unknown428 == 6) {
        result = Unknown5AE0->func_001065C8() != 0;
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
        if (Unknown428 == 1 || (Unknown428 == 6 && Unknown5AE0->func_001065F0())) {
            result = 1;
        }
    }
    return result;
}
#endif

INCLUDE_ASM("ai/boarder", func_0011DA40__8cBoarder);
#ifdef SKIP_ASM
// 94.3%, see doc/problematic_functions.md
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

// A quaternion, real part first (PSP name). Its product, setter and rotateto are real functions in retail.
// Local until the class has a header of its own.
struct tquat {
    tquat() {}
    tquat(float w, float x, float y, float z)
    {
        W = w;
        V.Vector.X = x;
        V.Vector.Y = y;
        V.Vector.Z = z;
    }
    tquat& func_0010C120(float w, float x, float y, float z); // sets the four, out of line
    tquat& operator=(const tquat& q)
    {
        V = q.V;
        W = q.W;
        return *this;
    }
    void rotateto(const t4Vector& from, const t4Vector& to); // makes it the turn from one vector to the other (PSP name)
    inline void prerotate(const t4Vector& axis, float angle); // PSP name
    inline t4Vector xform(const t4Vector& v) const; // PSP name
    inline tquat invert() const; // PSP name
    inline void getAngleAxis(float& angle, t4Vector& axis) const; // PSP name

    /* 0x0 */ float W;
    /* 0x4 */ t3Vector V;
};
tquat func_00102E80(const tquat& a, const tquat& b); // the product a * b

// Descriptive name: the part of v along n. Written in place the function drops to 99.3% (an address kept in a register);
// func_00132648 has the same helper.
static inline t4Vector along(const t4Vector& v, const t4Vector& n) { return v * n * n; }

// The four below are tquat's, with SSX 3's names.
// Descriptive name: makes it no rotation. With the call written in place the function drops to 97%: retail makes the
// zeros and the address again after it, as after an inline function.
static inline tquat& identity(tquat& q)
{
    q.func_0010C120(1.0f, 0.0f, 0.0f, 0.0f);
    return q;
}
inline void tquat::prerotate(const t4Vector& axis, float angle)
{
    float sine;
    float cosine;
    func_00250C10(angle * 0.5f, &sine, &cosine);
    *this = func_00102E80(tquat(cosine, sine * axis.Vector.X, sine * axis.Vector.Y, sine * axis.Vector.Z), *this);
}
inline t4Vector tquat::xform(const t4Vector& v) const
{
    const t3Vector& p = reinterpret_cast<const t3Vector&>(v);
    t3Vector cross = V % p;
    t3Vector cross2 = V % cross;
    return t4Vector(p + func_00102F80(cross, W + W) + func_00102F80(cross2, 2.0f), 0.0f);
}
inline tquat tquat::invert() const
{
    tquat result = *this;
    result.V.Vector.X = -result.V.Vector.X;
    result.V.Vector.Y = -result.V.Vector.Y;
    result.V.Vector.Z = -result.V.Vector.Z;
    return result;
}
inline void tquat::getAngleAxis(float& angle, t4Vector& axis) const
{
    if (W > 0.0f) {
        angle = 2.0f * EA::Math::fACos(1.0f < W ? 1.0f : W);
        axis = t4Vector(V.Vector.X, V.Vector.Y, V.Vector.Z, 0.0f) / func_00250D60(angle * 0.5f);
    } else {
        angle = 2.0f * EA::Math::fACos(-(W < -1.0f ? -1.0f : W));
        axis = t4Vector(V.Vector.X, V.Vector.Y, V.Vector.Z, 0.0f) / func_00250D60(angle * -0.5f);
    }
}
// Descriptive name: the product in line, where func_00102E80 is the real function.
static inline tquat multiply(const tquat& a, const tquat& b)
{
    tquat result;
    result.W = a.W * b.W - a.V.Vector.X * b.V.Vector.X - a.V.Vector.Y * b.V.Vector.Y - a.V.Vector.Z * b.V.Vector.Z;
    result.V.Vector.X = a.W * b.V.Vector.X + a.V.Vector.X * b.W + a.V.Vector.Y * b.V.Vector.Z - a.V.Vector.Z * b.V.Vector.Y;
    result.V.Vector.Y = a.W * b.V.Vector.Y + a.V.Vector.Y * b.W + a.V.Vector.Z * b.V.Vector.X - a.V.Vector.X * b.V.Vector.Z;
    result.V.Vector.Z = a.W * b.V.Vector.Z + a.V.Vector.Z * b.W + a.V.Vector.X * b.V.Vector.Y - a.V.Vector.Y * b.V.Vector.X;
    return result;
}

INCLUDE_ASM("ai/boarder", func_0011DB00__8cBoarderR8t4VectorRf);
#ifdef SKIP_ASM
// The turn that takes the rider's rotation to the one that stands on Unknown57B0's normal and looks along the
// velocity, forwards or backwards, whichever is the smaller turn.
void cBoarder::func_0011DB00(t4Vector& axis, float& angle)
{
    bool isTurning = Unknown57B0.Unknown40 != 6 && Unknown57B0.Unknown40 != 10;
    if (!isTurning) {
        angle = 0.0f;
        return;
    }
    t4Vector up = !(Unknown57B0.Unknown30 + t4Vector(0.0f, 0.0f, Unknown57B0.Unknown30.Vector.Z * 0.5f, 0.0f));
    tquat rotation;
    tquat other;
    identity(rotation);
    rotation.rotateto(t4Vector(0.0f, 0.0f, 1.0f, 0.0f), up);
    t4Vector forward = rotation.xform(t4Vector(0.0f, 1.0f, 0.0f, 0.0f));
    other = rotation;
    t4Vector direction = !(Unknown180 - along(Unknown180, up));
    t4Vector turn = forward % direction;
    float sine = ~turn;
    float between;
    if (sine > 0.0001f) {
        turn /= sine;
        if (sine > 0.99999f) {
            sine = 0.99999f;
        }
        if (forward * direction < 0.0f) {
            between = 3.1415927f - EA::Math::fASin(sine);
        } else {
            between = EA::Math::fASin(sine);
        }
        rotation.prerotate(turn, between);
    } else if (forward * direction < 0.0f) {
        rotation.prerotate(up, 3.1415927f);
    }
    rotation = multiply(reinterpret_cast<const tquat&>(Unknown170).invert(), rotation);
    rotation.getAngleAxis(angle, axis);
    if (Unknown420 != 2) {
        float otherAngle;
        t4Vector otherAxis;
        if (sine > 0.0001f) {
            between -= 3.1415927f;
            other.prerotate(turn, between);
        } else if (forward * direction > 0.0f) {
            other.prerotate(up, 3.1415927f);
        }
        other = multiply(reinterpret_cast<const tquat&>(Unknown170).invert(), other);
        other.getAngleAxis(otherAngle, otherAxis);
        if (EA::Math::fAbs(minradian(otherAngle)) < EA::Math::fAbs(minradian(angle))) {
            angle = otherAngle;
            axis = otherAxis;
        }
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_0011E608__8cBoarderi);
#ifdef SKIP_ASM
void cBoarder::func_0011E608(int points)
{
    switch (D_0032DE8C) {
    case 3:
    case 5:
        func_0011B018(Unknown5820.func_00155B10(points));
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
// 95.2%, see doc/problematic_functions.md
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
    Slots[index].Unknown16++;
    if (entry->Unknown65 >= 0 && Unknown464->Unknown65 < 0) {
        Slots[index].Unknown13 += 9;
        if (Slots[index].Unknown13 >= Slots[index].Unknown12) {
            Slots[index].Unknown13 = Slots[index].Unknown12;
        }
        if (Slots[index].Unknown13 == Slots[index].Unknown12) {
            func_0011ECF8(other);
        }
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_0011EAF8__8cBoarderP8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_0011EAF8(cBoarder* other)
{
    int index = other->Unknown460;
    tAIUnknownEntry* entry = other->Unknown464;
    Slots[index].Unknown18++;
    if (entry->Unknown65 >= 0) {
        if (Unknown464->Unknown65 < 0) {
            Slots[index].Unknown13 += 0xF;
            if (Slots[index].Unknown13 >= Slots[index].Unknown12) {
                Slots[index].Unknown13 = Slots[index].Unknown12;
            }
            if (Slots[index].Unknown13 == Slots[index].Unknown12) {
                func_0011ECF8(other);
            }
        }
    } else if (Unknown464->Unknown65 >= 0) {
        if (other->Unknown118 != 0 && other->Unknown120 == Unknown460) {
            other->func_0011EF00(1);
        }
        other->Slots[Unknown460].Unknown1C += 1;
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_0011EBF8__8cBoarderP8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_0011EBF8(cBoarder* other)
{
    int index = other->Unknown460;
    tAIUnknownEntry* entry = other->Unknown464;
    Slots[index].Unknown1A++;
    if (entry->Unknown65 >= 0) {
        if (Unknown464->Unknown65 < 0) {
            Slots[index].Unknown13 += 0x1E;
            if (Slots[index].Unknown13 >= Slots[index].Unknown12) {
                Slots[index].Unknown13 = Slots[index].Unknown12;
            }
            if (Slots[index].Unknown13 == Slots[index].Unknown12) {
                func_0011ECF8(other);
            }
        }
    } else if (Unknown464->Unknown65 >= 0) {
        if (other->Unknown118 != 0 && other->Unknown120 == Unknown460) {
            other->func_0011EF00(2);
        }
        other->Slots[Unknown460].Unknown1C += 2;
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_0011ECF8__8cBoarderP8cBoarder);
#ifdef SKIP_ASM
// 92.8%, see doc/problematic_functions.md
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
    if (Slots[Unknown120].Unknown10 >= 80.98926f) {
        Unknown124 = 2;
        D_00343050->func_002336B8(this, other);
        Slots[Unknown120].Unknown1C += 3;
    } else if (Slots[Unknown120].Unknown10 >= 60.0f) {
        Unknown124 = 1;
        Slots[Unknown120].Unknown1C += 2;
    } else {
        Unknown124 = 0;
        Slots[Unknown120].Unknown1C += 1;
    }
    if (Slots[Unknown120].Unknown15 == 1) {
        Unknown124 = 0;
    }
    Slots[Unknown120].Unknown10 += 0xF;
    if (Slots[Unknown120].Unknown11 < Slots[Unknown120].Unknown10) {
        Slots[Unknown120].Unknown10 = Slots[Unknown120].Unknown11;
    }
    Slots[Unknown120].Unknown13 = 0;
}
#endif

INCLUDE_ASM("ai/boarder", func_0011EF00__8cBoarderi);
#ifdef SKIP_ASM
void cBoarder::func_0011EF00(int which)
{
    if (Unknown118 != 0) {
        switch (which) {
        case 0:
            Unknown128 = 1;
            Slots[Unknown120].Unknown13 -= 0xF;
            break;
        case 1:
            Slots[Unknown120].Unknown13 -= 0x2D;
            break;
        case 2: {
            int value = Slots[Unknown120].Unknown13;
            int half = value / 2;
            int lower = value - 0x2D;
            if (half > 0x2D) {
                lower = value - half;
            }
            Slots[Unknown120].Unknown13 = lower;
            break;
        }
        }
        if (Slots[Unknown120].Unknown13 < 0) {
            Slots[Unknown120].Unknown13 = 0;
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
void cBoarder::func_0011F050(cBoarder* other)
{
    int index = other->Unknown460;
    float first = Slots[index].Unknown16;
    float second = Slots[index].Unknown18;
    float third = Slots[index].Unknown1A;
    float low = Slots[index].Unknown14;
    float high = Slots[index].Unknown10;
    float total = first + second + third;
    if (total != 0.0f) {
        Slots[index].Unknown10 = low + (first + (second + second) + third * 3.0f) / (total * 3.0f) * (high - low);
    } else {
        Slots[index].Unknown10 = low;
    }
}
#endif

INCLUDE_ASM("ai/boarder", func_0011F118__8cBoarder);
#ifdef SKIP_ASM
// 97.3%, see doc/problematic_functions.md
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
            return static_cast<int>(rate * (otherRemaining - remaining)) + own - other->func_0011EA28();
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("ai/boarder", func_0011F2A0__8cBoarder);
#ifdef SKIP_ASM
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
    return Unknown5820.Unknown74.Unknown14 >= 6;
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

INCLUDE_ASM("ai/boarder", _GLOBAL_$I$__8cBoarder);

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
    // Retail calls the rider's own update directly, not through the vtable.
    cBoarder::update();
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
#ifdef SKIP_ASM
// 99.4%, see doc/problematic_functions.md
cBoarderHandler::~cBoarderHandler()
{
}
#endif

INCLUDE_ASM("ai/boarder", __tf22cWipeOutRecoverControl);

INCLUDE_ASM("ai/boarder", _$_22cWipeOutRecoverControl);

INCLUDE_ASM("ai/boarder", __tf15cWipeOutControl);

INCLUDE_ASM("ai/boarder", _$_15cWipeOutControl);

INCLUDE_ASM("ai/boarder", __tf20cGetupFromSitControl);

INCLUDE_ASM("ai/boarder", _$_20cGetupFromSitControl);

INCLUDE_ASM("ai/boarder", __tf18cSitAndWaitControl);

INCLUDE_ASM("ai/boarder", _$_18cSitAndWaitControl);

INCLUDE_ASM("ai/boarder", __tf12cSpinControl);

INCLUDE_ASM("ai/boarder", _$_12cSpinControl);

INCLUDE_ASM("ai/boarder", __tf17cRailSlideControl);

INCLUDE_ASM("ai/boarder", _$_17cRailSlideControl);

INCLUDE_ASM("ai/boarder", __tf15cPrewindControl);

INCLUDE_ASM("ai/boarder", _$_15cPrewindControl);

INCLUDE_ASM("ai/boarder", __tf18cNaturalAirControl);

INCLUDE_ASM("ai/boarder", _$_18cNaturalAirControl);

INCLUDE_ASM("ai/boarder", __tf18cLandNormalControl);

INCLUDE_ASM("ai/boarder", _$_18cLandNormalControl);

INCLUDE_ASM("ai/boarder", __tf16cLandHardControl);

INCLUDE_ASM("ai/boarder", _$_16cLandHardControl);

INCLUDE_ASM("ai/boarder", __tf12cJumpControl);

INCLUDE_ASM("ai/boarder", _$_12cJumpControl);

INCLUDE_ASM("ai/boarder", __tf18cGateLaunchControl);

INCLUDE_ASM("ai/boarder", _$_18cGateLaunchControl);

INCLUDE_ASM("ai/boarder", __tf22cGateAnticipateControl);

INCLUDE_ASM("ai/boarder", _$_22cGateAnticipateControl);

INCLUDE_ASM("ai/boarder", __tf18cLessonWaitControl);

INCLUDE_ASM("ai/boarder", _$_18cLessonWaitControl);

INCLUDE_ASM("ai/boarder", __tf17cGate2BaseControl);

INCLUDE_ASM("ai/boarder", _$_17cGate2BaseControl);

INCLUDE_ASM("ai/boarder", __tf17cResetWaitControl);

INCLUDE_ASM("ai/boarder", _$_17cResetWaitControl);

INCLUDE_ASM("ai/boarder", __tf18cFinishLineControl);

INCLUDE_ASM("ai/boarder", _$_18cFinishLineControl);

INCLUDE_ASM("ai/boarder", __tf19cFakieCruiseControl);

INCLUDE_ASM("ai/boarder", _$_19cFakieCruiseControl);

INCLUDE_ASM("ai/boarder", __tf19cChangeFakieControl);

INCLUDE_ASM("ai/boarder", _$_19cChangeFakieControl);

INCLUDE_ASM("ai/boarder", __tf14cCruiseControl);

INCLUDE_ASM("ai/boarder", _$_14cCruiseControl);

INCLUDE_ASM("ai/boarder", __tf12cBumpControl);

INCLUDE_ASM("ai/boarder", _$_12cBumpControl);

INCLUDE_ASM("ai/boarder", __tf12cVoidControl);

INCLUDE_ASM("ai/boarder", _$_12cVoidControl);

INCLUDE_ASM("ai/boarder", __tf21cWipeOutRecoverMotion);

INCLUDE_ASM("ai/boarder", _$_21cWipeOutRecoverMotion);

INCLUDE_ASM("ai/boarder", __tf14cWipeOutMotion);

INCLUDE_ASM("ai/boarder", _$_14cWipeOutMotion);

INCLUDE_ASM("ai/boarder", __tf13cStaticMotion);

INCLUDE_ASM("ai/boarder", _$_13cStaticMotion);

INCLUDE_ASM("ai/boarder", __tf16cRailSlideMotion);

INCLUDE_ASM("ai/boarder", _$_16cRailSlideMotion);

INCLUDE_ASM("ai/boarder", __tf13cGroundMotion);

INCLUDE_ASM("ai/boarder", _$_13cGroundMotion);

INCLUDE_ASM("ai/boarder", __tf10cAirMotion);

INCLUDE_ASM("ai/boarder", _$_10cAirMotion);

INCLUDE_ASM("ai/boarder", func_00122C38__FPvPC16tAIUnknownMotionP16tAIUnknownMotion);
#ifdef SKIP_ASM
// A position and a velocity, or how they change.
struct tAIUnknownMotion {
    /* 0x00 */ t4Vector Position;
    /* 0x10 */ t4Vector Velocity;
};

// 60.4%, see doc/problematic_functions.md
// How a falling rider's position and velocity change: gravity (weaker on the way up) and drag in the ground plane.
// Nothing calls it.
void func_00122C38(void*, const tAIUnknownMotion* state, tAIUnknownMotion* change)
{
    const t4Vector& velocity = state->Velocity;
    t4Vector fall;
    fall.Vector.Z = velocity.Vector.Z > 0.0f ? -850.2414f : -1900.8359f;
    fall.Vector.X = 0.0f;
    fall.Vector.Y = 0.0f;
    fall.Vector.W = 0.0f;
    t4Vector drag;
    drag.Vector.X = velocity.Vector.X * -0.20002478f;
    drag.Vector.Y = velocity.Vector.Y * -0.20002478f;
    drag.Vector.Z = 0.0f;
    drag.Vector.W = 0.0f;
    change->Position = velocity;
    t4Vector acceleration = fall + drag;
    change->Velocity = acceleration;
}
#endif

INCLUDE_ASM("ai/boarder", func_00122CE0__8cBoarderi);
#ifdef SKIP_ASM
bool cBoarder::func_00122CE0(int type)
{
    return type != 6 && type != 10;
}
#endif

INCLUDE_ASM("ai/boarder", func_00122D00__8cBoarderffUc);
#ifdef SKIP_ASM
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

INCLUDE_ASM("ai/boarder", func_00122D80__8cBoarderf);
#ifdef SKIP_ASM
void cBoarder::func_00122D80(float)
{
}
#endif

void func_00122D88()
{
}

INCLUDE_ASM("ai/boarder", func_00122D90__8cBoarderi);
#ifdef SKIP_ASM
void cBoarder::func_00122D90(int)
{
}
#endif

INCLUDE_ASM("ai/boarder", func_00122D98__8cBoarderRC8t4Vector);
#ifdef SKIP_ASM
// The direction of a vector with half as much again of its height. Nothing calls it.
t4Vector cBoarder::func_00122D98(const t4Vector& vector)
{
    return !(vector + t4Vector(0.0f, 0.0f, vector.Vector.Z * 0.5f, 0.0f));
}
#endif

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

INCLUDE_ASM("ai/boarder", func_00122E50__8cBoarderP14tComputerInput);
#ifdef SKIP_ASM
void cBoarder::func_00122E50(tComputerInput*)
{
}
#endif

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

INCLUDE_ASM("ai/boarder", func_00123098__14cBroadPhaseBoxP6t4vect);
#ifdef SKIP_ASM
void cBroadPhaseBox::func_00123098(t4vect* box)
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

INCLUDE_ASM("ai/boarder", func_001230F0__FRC18tBoarderQuaternionT0);
#ifdef SKIP_ASM
tBoarderQuaternion func_001230F0(const tBoarderQuaternion& a, const tBoarderQuaternion& b)
{
    tBoarderQuaternion result;
    result.W = a.W * b.W - a.X * b.X - a.Y * b.Y - a.Z * b.Z;
    result.X = a.W * b.X + a.X * b.W + a.Y * b.Z - a.Z * b.Y;
    result.Y = a.W * b.Y + a.Y * b.W + a.Z * b.X - a.X * b.Z;
    result.Z = a.W * b.Z + a.Z * b.W + a.X * b.Y - a.Y * b.X;
    return result;
}
#endif

INCLUDE_ASM("ai/boarder", __18tBoarderQuaternionffff);
#ifdef SKIP_ASM
tBoarderQuaternion::tBoarderQuaternion(float w, float x, float y, float z)
{
    W = w;
    X = x;
    Y = y;
    Z = z;
}
#endif

INCLUDE_ASM("ai/boarder", func_001231D8__FRC8t4Vectorf);
#ifdef SKIP_ASM
// Nothing calls it.
t4Vector func_001231D8(const t4Vector& vector, float scale)
{
    return vector * scale;
}
#endif

INCLUDE_ASM("ai/boarder", func_00123208__FRC6t3vectf);
#ifdef SKIP_ASM
t3Vector func_00123208(const t3vect& v, float scale)
{
    return t3Vector(v.Vector.X * scale, v.Vector.Y * scale, v.Vector.Z * scale);
}
#endif

INCLUDE_ASM("ai/boarder", func_00123238__FPv);
#ifdef SKIP_ASM
// Frees a block: back to the game's pool when it lies inside it, otherwise to REAL (a copy of operator delete).
void func_00123238(void* block)
{
    int offset = reinterpret_cast<int>(block) - D_00345E48.Start;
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
