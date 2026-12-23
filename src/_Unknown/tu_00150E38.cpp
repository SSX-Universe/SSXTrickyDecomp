#include "common.h"
#ifdef SKIP_ASM
#include "ai/ai.h"
#include "replay/frame.h"

class cPlayerState {
public:
    /* 0x00 */ int StateSize;
    /* 0x04 */ int StateMarker;
    /* 0x08 */ int Unknown08;
};

class cPlayer : public cBoarderHandler, public cPlayerState {
public:
    virtual ~cPlayer();
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    virtual void readFromReplayFrame(cBxReplayFrame* data);
    cUnknown193A78* func_00153538(int index);
    bool func_00153558(int index);
    void func_00153590();
    void func_001535B0();
    void func_001535D0(float value);
    void func_00153608(float value);
    void func_00153640(int value);
    cLessonRiderLink* func_00153660();

    /* 0x86C */ int Unknown86C;
    /* 0x870 */ cLessonRiderLink* Unknown870;
    /* 0x874 */ char Unknown874[8];
    /* 0x87C */ cUnknown193118* Unknown87C;
};
#endif

INCLUDE_ASM("_Unknown/tu_00150E38", func_00150E38);

INCLUDE_ASM("_Unknown/tu_00150E38", func_00151080);

INCLUDE_ASM("_Unknown/tu_00150E38", func_00151250);

INCLUDE_ASM("_Unknown/tu_00150E38", func_00152770);

INCLUDE_ASM("_Unknown/tu_00150E38", func_00153130);

INCLUDE_ASM("_Unknown/tu_00150E38", func_00153220);

INCLUDE_ASM("_Unknown/tu_00150E38", func_001532C0);

INCLUDE_ASM("_Unknown/tu_00150E38", func_00153350);

INCLUDE_ASM("_Unknown/tu_00150E38", func_00153390);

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

INCLUDE_ASM("_Unknown/tu_00150E38", func_00153490);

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

INCLUDE_ASM("_Unknown/tu_00150E38", func_00153590__7cPlayer);
#ifdef SKIP_ASM
void cPlayer::func_00153590()
{
    if (Unknown87C) {
        Unknown87C->func_001932E8();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00150E38", func_001535B0__7cPlayer);
#ifdef SKIP_ASM
void cPlayer::func_001535B0()
{
    if (Unknown87C) {
        Unknown87C->func_00193448();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00150E38", func_001535D0__7cPlayerf);
#ifdef SKIP_ASM
// 92.9%, see doc/problematic_functions.md
void cPlayer::func_001535D0(float value)
{
    if (Unknown87C) {
        cUnknown193A78* slot = Unknown87C->Unknown04;
        if (slot && value != 0.0f) {
            slot->Unknown10 = value;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00150E38", func_00153608__7cPlayerf);
#ifdef SKIP_ASM
// 92.9%, see doc/problematic_functions.md
void cPlayer::func_00153608(float value)
{
    if (Unknown87C) {
        cUnknown193A78* slot = Unknown87C->Unknown04;
        if (slot && value != 0.0f) {
            slot->Unknown0C = value;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00150E38", func_00153640__7cPlayeri);
#ifdef SKIP_ASM
void cPlayer::func_00153640(int value)
{
    if (Unknown87C) {
        Unknown87C->func_00193370(value);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00150E38", func_00153660__7cPlayer);
#ifdef SKIP_ASM
cLessonRiderLink* cPlayer::func_00153660()
{
    return Unknown870;
}
#endif

INCLUDE_ASM("_Unknown/tu_00150E38", __tf7cPlayer);
