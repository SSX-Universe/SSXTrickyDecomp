#include "common.h"
#ifdef SKIP_ASM
#include "ai/ai.h"
#include "input/input.h"
#include "main/gamedata.h"
#include "realmem.h"
#include "replay/frame.h"

class cPlayerState {
public:
    /* 0x00 */ int StateSize;
    /* 0x04 */ int StateMarker;
    /* 0x08 */ int Unknown08;
};

// The pad rumble of a player (unnamed; SSX 3 keeps its two levels in cPlayer itself).
class cUnknown150A70 {
public:
    cUnknown150A70(cPadDevice* pad);
    void func_00150A80(const t4Vector& a, const t4Vector& b);
    void func_00150BE8(float amount);
    void func_00150D18();

    /* 0x0 */ cPadDevice* Pad;
    /* 0x4 */ float Unknown4; // the rumble's level
};

class cPlayer : public cBoarderHandler, public cPlayerState {
public:
    cPlayer(int bucket);
    virtual ~cPlayer();
    // These override the rider's virtuals of the same address (cPlayer's vtable of the rider is at 0x36F168).
    virtual void update();
    virtual void func_00122E50(tComputerInput* input);
    virtual void func_0011A798(int arg, const t4Vector& a, const t4Vector& b);
    virtual void func_0011A7A0(float amount);
    virtual void func_00122D90(int value);
    virtual void func_00122D88(float value);
    virtual void func_00122D80(float value);
    virtual void func_00122D70();
    virtual void func_00122D68();
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    virtual void readFromReplayFrame(cBxReplayFrame* data);
    // Whether an event of the type lies on the AI path up to this far ahead of the rider.
    bool func_00153220(int type, float distance);
    void func_00152770(cInput* input);
    cUnknown193A78* func_00153538(int index);
    bool func_00153558(int index);
    cInput* func_00153660();

    /* 0x870 */ cInput* Unknown870; // cLessonRiderLink in ai/ai.h
    /* 0x874 */ cUnknown150A70* Unknown874;
    /* 0x878 */ cReplayCache* ReplayCache; // SSX 3 name
    /* 0x87C */ cUnknown193118* Unknown87C;
};
#include "ui/overlaycolours.h"
#include "ui/overlaydefaults.h"

// The inputs of the tricks: three tables for each value of a roster entry's Unknown5C, with rows of four values.
extern int D_00333098[][3][15][4];
#endif

INCLUDE_ASM("_Unknown/tu_00150E38", __7cPlayerii);
#ifdef SKIP_ASM
// 86.3%, see doc/problematic_functions.md
cPlayer::cPlayer(int bucket) : cBoarderHandler(bucket)
{
    ReplayCache = 0;
    Unknown87C = 0;
    if (D_00337C58->Unknown730->Unknown40) {
        ReplayCache = D_00337C58->Unknown730->Unknown40->addCache();
        Unknown87C = D_00337C58->Unknown730->Unknown40->func_00191A18(D_00337C58->Unknown730->Unknown1C->Unknown7C);
    }
    Unknown41C = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00150E38", _$_7cPlayer);
#ifdef SKIP_ASM
// 82.8%, see doc/problematic_functions.md
cPlayer::~cPlayer()
{
    if (ReplayCache) {
        D_00337C58->Unknown730->Unknown40->removeCache(ReplayCache);
    }
    if (Unknown87C) {
        D_00337C58->Unknown730->Unknown40->func_00191AC0(Unknown87C);
    }
    delete Unknown874;
}
#endif

INCLUDE_ASM("_Unknown/tu_00150E38", func_00122E50__7cPlayerP14tComputerInput);

INCLUDE_ASM("_Unknown/tu_00150E38", func_00152770__7cPlayerP6cInput);
#ifdef SKIP_ASM
// Sets up the player's pad from a button map file, and the rumble with it.
void cPlayer::func_00152770(cInput* input)
{
    int buttons[] = { 0x1000, 0x400, 0x2000, 0x200, 0x2400, 0x1200, 0x2200, 0x3000,
                      0x600, 0x1400, 0x2600, 0x3400, 0x1600, 0x3200, 0x3600, 0 };
    cInputParserUnknown parser;

    Unknown870 = input;
    if (parser.func_00179A88(Unknown464->Unknown6C)) {
        int (*row)[4] = D_00333098[Unknown464->Unknown5C][Unknown464->Unknown44];
        for (int i = 0; buttons[i] != 0; i++) {
            Unknown870->func_00179818(row[i][0], parser.func_0017A128(i), parser.func_0017A138(i));
        }
        Unknown870->func_00179818(27, parser.func_0017A018(0), parser.func_0017A028(0));
        Unknown870->func_00179818(28, parser.func_0017A018(1), parser.func_0017A028(1));
        Unknown870->func_00179818(29, parser.func_0017A018(2), parser.func_0017A028(2));
        Unknown870->func_00179818(30, parser.func_0017A018(3), parser.func_0017A028(3));
        Unknown870->func_00179818(31, parser.func_0017A018(4), parser.func_0017A028(4));
        Unknown870->func_00179818(32, parser.func_0017A018(5), parser.func_0017A028(5));
        Unknown870->func_00179818(33, parser.func_0017A018(6), parser.func_0017A028(6));
        Unknown870->func_00179818(34, parser.func_0017A018(7), parser.func_0017A028(7));
        Unknown870->func_00179818(35, parser.func_0017A018(8), parser.func_0017A028(8));
        Unknown870->func_00179818(36, parser.func_0017A018(9), parser.func_0017A028(9));
        Unknown870->func_00179818(37, parser.func_0017A018(10), parser.func_0017A028(10));
        Unknown870->func_00179818(38, parser.func_0017A018(11), parser.func_0017A028(11));
        Unknown870->func_00179818(39, parser.func_0017A018(12), parser.func_0017A028(12));
        Unknown870->func_00179818(40, parser.func_0017A018(13), parser.func_0017A028(13));
        Unknown870->func_00179838(0, parser.func_0017A108(0), parser.func_0017A118(0));
        Unknown870->func_00179838(1, parser.func_0017A108(1), parser.func_0017A118(1));
        Unknown870->func_00179838(2, parser.func_0017A108(2), parser.func_0017A118(2));
        Unknown870->func_00179838(3, parser.func_0017A108(3), parser.func_0017A118(3));
        Unknown870->func_00179838(4, parser.func_0017A108(4), parser.func_0017A118(4));
        Unknown870->func_00179838(5, parser.func_0017A108(5), parser.func_0017A118(5));
        Unknown870->func_00179838(6, parser.func_0017A108(6), parser.func_0017A118(6));
        Unknown870->func_00179838(7, parser.func_0017A108(7), parser.func_0017A118(7));
        Unknown870->func_00179838(8, parser.func_0017A108(8), parser.func_0017A118(8));
        Unknown870->func_00179838(9, parser.func_0017A108(9), parser.func_0017A118(9));
        Unknown870->func_00179838(10, parser.func_0017A108(10), parser.func_0017A118(10));
        Unknown870->func_00179838(11, parser.func_0017A108(11), parser.func_0017A118(11));
        Unknown870->func_00179838(12, parser.func_0017A108(12), parser.func_0017A118(12));
        Unknown870->func_00179838(13, parser.func_0017A108(13), parser.func_0017A118(13));
        Unknown870->func_00179838(14, parser.func_0017A108(14), parser.func_0017A118(14));
        Unknown870->func_00179838(15, parser.func_0017A108(15), parser.func_0017A118(15));
        row = D_00333098[Unknown464->Unknown5C][riderBoard(Unknown464->Unknown38, 0).Unknown08];
        for (int j = 0; buttons[j] != 0; j++) {
            Unknown870->func_00179850(row[j][0], parser.func_0017A128(j));
        }
        Unknown870->func_00179850(27, parser.func_0017A018(0));
        Unknown870->func_00179850(28, parser.func_0017A018(1));
        Unknown870->func_00179850(29, parser.func_0017A018(2));
        Unknown870->func_00179850(30, parser.func_0017A018(3));
        Unknown870->func_00179850(31, parser.func_0017A018(4));
        Unknown870->func_00179850(32, parser.func_0017A018(5));
        Unknown870->func_00179850(33, parser.func_0017A018(6));
        Unknown870->func_00179850(34, parser.func_0017A018(7));
        Unknown870->func_00179850(35, parser.func_0017A018(8));
        Unknown870->func_00179850(36, parser.func_0017A018(9));
        Unknown870->func_00179850(37, parser.func_0017A018(10));
        Unknown870->func_00179850(38, parser.func_0017A018(11));
        Unknown870->func_00179850(39, parser.func_0017A018(12));
        Unknown870->func_00179850(40, parser.func_0017A018(13));
    }
    Unknown874 = new ("Vibration", 0) cUnknown150A70(Unknown870->Pad);
}
#endif

INCLUDE_ASM("_Unknown/tu_00150E38", func_00153130);

INCLUDE_ASM("_Unknown/tu_00150E38", func_00153220__7cPlayerif);
#ifdef SKIP_ASM
bool cPlayer::func_00153220(int type, float distance)
{
    tPathEventNode** events;
    int typeMask = 0;
    int count = Unknown57A4->getEventsInRange(Unknown340, Unknown344 + distance, &events,
                                                       &typeMask, 0);
    for (int i = 0; i < count; i++) {
        if (events[i]->Type == type) {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("_Unknown/tu_00150E38", func_0011A798__7cPlayeriRC8t4VectorT2);
#ifdef SKIP_ASM
// 99.4%, see doc/problematic_functions.md
void cPlayer::func_0011A798(int arg, const t4Vector& a, const t4Vector& b)
{
    cBoarder::func_0011A798(arg, a, b);
    if (D_00337C58->Unknown730->Unknown40 && D_00337C58->Unknown730->Unknown40->isPlayback()) {
        return;
    }
    Unknown874->func_00150A80(a, b);
}
#endif

INCLUDE_ASM("_Unknown/tu_00150E38", func_0011A7A0__7cPlayerf);
#ifdef SKIP_ASM
void cPlayer::func_0011A7A0(float amount)
{
    cReplay* replay = D_00337C58->Unknown730->Unknown40;
    if (!replay || !replay->isPlayback()) {
        Unknown874->func_00150BE8(amount);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00150E38", update__7cPlayer);
#ifdef SKIP_ASM
void cPlayer::update()
{
    cBoarder::update();
    cReplay* replay = D_00337C58->Unknown730->Unknown40;
    if (!replay || !replay->isPlayback()) {
        Unknown874->func_00150D18();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00150E38", writeToReplayFrame__7cPlayerP14cBxReplayFrame);
#ifdef SKIP_ASM
void cPlayer::writeToReplayFrame(cBxReplayFrame* data)
{
    cBoarderHandler::writeToReplayFrame(data);
    cPlayerState* state = this;
    state->StateSize = sizeof(cPlayerState);
    state->StateMarker = 0xDEADBF11;
    data->write(reinterpret_cast<const char*>(state), sizeof(cPlayerState));
}
#endif

INCLUDE_ASM("_Unknown/tu_00150E38", readFromReplayFrame__7cPlayerP14cBxReplayFrame);
#ifdef SKIP_ASM
void cPlayer::readFromReplayFrame(cBxReplayFrame* data)
{
    cBoarderHandler::readFromReplayFrame(data);
    data->read(reinterpret_cast<char*>(static_cast<cPlayerState*>(this)), sizeof(cPlayerState));
}
#endif

INCLUDE_ASM("_Unknown/tu_00150E38", _GLOBAL_$I$__7cPlayerii);

INCLUDE_ASM("_Unknown/tu_00150E38", func_00153538__7cPlayeri);
#ifdef SKIP_ASM
cUnknown193A78* cPlayer::func_00153538(int index)
{
    if (Unknown87C) {
        return Unknown87C->Unknown08[index];
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00150E38", func_00153558__7cPlayeri);
#ifdef SKIP_ASM
bool cPlayer::func_00153558(int index)
{
    if (Unknown87C) {
        cUnknown193A78* slot = Unknown87C->Unknown08[index];
        return slot && slot->Unknown00;
    }
    return false;
}
#endif

INCLUDE_ASM("_Unknown/tu_00150E38", func_00122D68__7cPlayer);
#ifdef SKIP_ASM
void cPlayer::func_00122D68()
{
    if (Unknown87C) {
        Unknown87C->func_001932E8();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00150E38", func_00122D70__7cPlayer);
#ifdef SKIP_ASM
void cPlayer::func_00122D70()
{
    if (Unknown87C) {
        Unknown87C->func_00193448();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00150E38", func_00122D80__7cPlayerf);
#ifdef SKIP_ASM
void cPlayer::func_00122D80(float value)
{
    if (Unknown87C) {
        cUnknown193A78* slot = Unknown87C->Unknown04;
        if (slot && value != 0.0f) {
            slot->Unknown10 = value;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00150E38", func_00122D88__7cPlayerf);
#ifdef SKIP_ASM
void cPlayer::func_00122D88(float value)
{
    if (Unknown87C) {
        cUnknown193A78* slot = Unknown87C->Unknown04;
        if (slot && value != 0.0f) {
            slot->Unknown0C = value;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00150E38", func_00122D90__7cPlayeri);
#ifdef SKIP_ASM
void cPlayer::func_00122D90(int value)
{
    if (Unknown87C) {
        Unknown87C->func_00193370(value);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00150E38", func_00153660__7cPlayer);
#ifdef SKIP_ASM
cInput* cPlayer::func_00153660()
{
    return Unknown870;
}
#endif

INCLUDE_ASM("_Unknown/tu_00150E38", __tf7cPlayer);
