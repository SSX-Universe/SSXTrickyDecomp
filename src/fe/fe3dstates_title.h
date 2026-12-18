#ifndef FE_FE3DSTATES_TITLE_H
#define FE_FE3DSTATES_TITLE_H

#include "fe/fe3dstate.h"

// Inline functions have out-of-line copies in _Unknown/tu_002933D0 (#pragma implementation in the .cpp).
#pragma interface

// The front end's first menu screens. Their bases and 27-slot vtables come from the RTTI; every virtual that a
// screen overrides takes the base slot's name (cFE3DState's), since none of the screens' own functions is named.
// The Unknown members are laid out from the constructors and the code in tu_002933D0.

// What the application global leads to (all unnamed): the scene object at 0x734 and the manager embedded in it
// at 0x70 that most of the screens' calls work on.
struct tFE3DUnknown70 {
    /* 0x00 */ char Unknown00[0x80];
    /* 0x80 */ int Unknown80;
};
struct tFE3DUnknown734 {
    /* 0x00 */ char Unknown00[0x50];
    /* 0x50 */ cFE3DWidget* Unknown50;
    /* 0x54 */ char Unknown54[0x1C];
    /* 0x70 */ tFE3DUnknown70 Unknown70;

    bool Unknown00Test();
};
struct tFE3DUnknownApp {
    /* 0x000 */ char Unknown000[0x728];
    /* 0x728 */ void* Unknown728;
    /* 0x72C */ int Unknown72C;
    /* 0x730 */ int Unknown730;
    /* 0x734 */ tFE3DUnknown734* Unknown734;
};
extern tFE3DUnknownApp* D_00337C58;

// The menu widget a screen keeps at 0x3C (cFE3DState::Unknown3C); its class is unknown. It holds a pointer to the
// selection at 0x140.
class cFE3DStateUnknown3C : public cFE3DWGroup {
public:
    /* 0x140 */ int* Unknown140;
};

inline cFE3DStateUnknown3C* getUnknown3C(cFE3DState* state)
{
    return static_cast<cFE3DStateUnknown3C*>(state->Unknown3C);
}

// Functions of other units that the screens call.
void func_00262920(tFE3DUnknown70* manager);
void func_002628E0(tFE3DUnknown70* manager);
void func_00262A68(tFE3DUnknown70* manager);
void func_00262AD0(tFE3DUnknown70* manager);
void func_00262BD0(tFE3DUnknown70* manager);
void func_00262C60(tFE3DUnknown70* manager);
void func_00262CD8(tFE3DUnknown70* manager);
int func_00265870(tFE3DUnknown734* scene);
inline bool tFE3DUnknown734::Unknown00Test()
{
    return func_00265870(this) >= 2;
}
int func_00265AF8(tFE3DUnknown734* scene);
int func_001F9D28(void* application);
void func_002B0F68(int value, int id);

// The title screen. Its allocator (slot 10) builds the mode select or the DVD content screen.
class cFE3DStateTitle : public cFE3DState {
public:
    ~cFE3DStateTitle() {}
    void func_00274F18();
    void func_00276418();
    void func_002759A0(const int* message);
    int func_00276430() { return 0; }

    /* 0x54 */ cFE3DWidget* Unknown54;
    /* 0x58 */ cFE3DWidget* Unknown58;
};

class cFE3DStateModeSelect : public cFE3DState {
public:
    cFE3DStateModeSelect() {}
    ~cFE3DStateModeSelect() {}
    void func_0029A7A8(const int* message);
    void func_00276428();
    void func_00276420();
    void func_00276418();
    int func_00276430() { return 1; }
};

class cFE3DStateNumPlayers : public cFE3DState {
public:
    cFE3DStateNumPlayers() {}
    ~cFE3DStateNumPlayers() {}
    void func_00276418();
    void func_002758C0(cFE3DWidget* previous, cFE3DWidget* next);
    void func_002759A0(const int* message);
    void func_0029AD28(cListNode* widget);
    int func_00276430() { return 3; }
};

class cFE3DStateUserName : public cFE3DState {
public:
    cFE3DStateUserName()
    {
        Unknown68 = 1;
        Unknown6C = 0;
        Unknown70 = 0;
    }
    ~cFE3DStateUserName() {}
    int func_00276430() { return 0xA; }

    /* 0x54 */ char Unknown54[0x14];
    /* 0x68 */ int Unknown68;
    /* 0x6C */ int Unknown6C;
    /* 0x70 */ int Unknown70;
};

class cFE3DStateVenueSel : public cFE3DState {
public:
    cFE3DStateVenueSel() {}
    ~cFE3DStateVenueSel() {}
    void func_00274F18();
    void func_00276428();
    void func_0029C010(int* selection);
    int func_00276430() { return 8; }
};

class cFE3DStateEventSel : public cFE3DState {
public:
    cFE3DStateEventSel() {}
    ~cFE3DStateEventSel() {}
    void func_0029B5D0(const int* message);
    void func_00276428();
    void func_00276418();
    int func_00276430() { return 2; }
};

class cFE3DStateDifficultSel : public cFE3DState {
public:
    cFE3DStateDifficultSel() {}
    ~cFE3DStateDifficultSel() {}
    void func_0029B9F8(const int* message);
    int func_00276430() { return 9; }
};

class cFE3DStateDVDContent : public cFE3DState {
public:
    cFE3DStateDVDContent()
    {
        Unknown54 = 0;
        Unknown58 = 0;
        Unknown60 = 0;
        Unknown64 = 0;
        Unknown68 = 0;
        Unknown6C = 0;
        Unknown70 = 0;
        Unknown74 = 0;
        Unknown78 = 0;
        Unknown90 = 0;
        Unknown94 = 0;
        Unknown98 = 0;
        Unknown9C = 0;
    }
    ~cFE3DStateDVDContent() {}
    void func_00274EC0(cFE3DState* other);
    int func_00276430() { return 0xB; }
    void func_002763A0() {}
    void func_002763A8() {}

    /* 0x54 */ int Unknown54;
    /* 0x58 */ int Unknown58;
    /* 0x5C */ int Unknown5C;
    /* 0x60 */ int Unknown60;
    /* 0x64 */ int Unknown64;
    /* 0x68 */ int Unknown68;
    /* 0x6C */ int Unknown6C;
    /* 0x70 */ int Unknown70;
    /* 0x74 */ int Unknown74;
    /* 0x78 */ int Unknown78;
    /* 0x7C */ char Unknown7C[0x14];
    /* 0x90 */ int Unknown90;
    /* 0x94 */ int Unknown94;
    /* 0x98 */ int Unknown98;
    /* 0x9C */ int Unknown9C;
    /* 0xA0 */ char UnknownA0[0x18];
};

#endif /* FE_FE3DSTATES_TITLE_H */
