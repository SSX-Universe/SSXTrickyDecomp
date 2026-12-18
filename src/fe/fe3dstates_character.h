#ifndef FE_FE3DSTATES_CHARACTER_H
#define FE_FE3DSTATES_CHARACTER_H

#pragma interface

#include "fe/fe3dstate.h"
#include "_Unknown/tu_0023B520.h"

// The front-end menu screens of the unit `_Unknown/tu_00276C70` (RTTI names; each derives from cFE3DState and
// overrides some of its 27 slots, which keep the base's names). SSX 3 has no 3D front end, so the member names
// are placeholders.

// Two bytes of the scene's per-player table at 0x7C.
struct tFE3DSceneEntry {
    /* 0x0 */ char Unknown0;
    /* 0x1 */ char Unknown1;
};

// An unnamed polymorphic object the scene keeps at 0xA4 (its vtable pointer is at 0; only the slots the
// screens call are known).
class tFE3DSceneUnknownA4 {
public:
    virtual void unknownSlot0();
    virtual void unknownSlot1(int value);
    virtual void unknownSlot2();
    virtual void unknownSlot3();
    virtual void unknownSlot4();
    virtual void unknownSlot5();
    virtual void unknownSlot6();
    virtual void unknownSlot7();
    virtual void unknownSlot8();
    virtual void unknownSlot9(int value);
    virtual void unknownSlot10(int value);
};

// What the application global (D_00337C58) leads to at 0x734; all unnamed.
class tFE3DScene {
public:
    /* 0x00 */ char Unknown00[4];
    /* 0x04 */ char Unknown04;
    /* 0x05 */ char Unknown05[0x1B];
    /* 0x20 */ void* Unknown20[12];
    /* 0x50 */ void* Unknown50;
    /* 0x54 */ char Unknown54[0x1C];
    /* 0x70 */ char Unknown70[0xC];
    /* 0x7C */ tFE3DSceneEntry Unknown7C[0x14];
    /* 0xA4 */ tFE3DSceneUnknownA4* UnknownA4;
    /* 0xA8 */ char UnknownA8[0x48];
    /* 0xF0 */ int UnknownF0;
};

class tFE3DApp {
public:
    /* 0x000 */ char Unknown000[0x728];
    /* 0x728 */ void* Unknown728;
    /* 0x72C */ char Unknown72C[8];
    /* 0x734 */ tFE3DScene* Unknown734;
};
extern tFE3DApp* D_00337C58;

// The game data record (D_0032B390), unnamed.
struct tFE3DGame {
    /* 0x0000 */ char Unknown0000[0x2AFC];
    /* 0x2AFC */ int Unknown2AFC;
    /* 0x2B00 */ char Unknown2B00[0x760];
    /* 0x3260 */ int Unknown3260;
};
extern tFE3DGame D_0032B390;

// What the cursor widget at 0x140 of the menu widget holds.
struct tFE3DMenuCursor {
    /* 0x0 */ int Unknown0;
};

// The menu widget a screen keeps at 0x3C (the base declares it as a plain cFE3DWidget).
class cFE3DWidgetUnknown3C : public cFE3DWidget {
public:
    /* 0x110 */ char Unknown110[0x30];
    /* 0x140 */ tFE3DMenuCursor* Unknown140;
};

class cFE3DStateCharacterSelect : public cFE3DState {
public:
    virtual ~cFE3DStateCharacterSelect();
    virtual cFE3DState* func_002764A0();
    virtual void func_00276460();
    virtual int func_00276430();
    virtual void func_00274DF0(cFE3DState* other);
    virtual void func_00274F18();
    virtual void func_00275148();
    virtual void func_00276428();
    virtual void func_002758C0(cFE3DWidget* previous, cFE3DWidget* next);
    virtual void func_002759A0(const int* message);
};

class cFE3DStateCharacterModify : public cFE3DState {
public:
    cFE3DStateCharacterModify() {}
    virtual ~cFE3DStateCharacterModify();
    virtual cFE3DState* func_002764A0();
    virtual void func_00276460();
    virtual int func_00276430();
    virtual void func_00274DF0(cFE3DState* other);
    virtual void func_00276418();
    virtual void func_002758C0(cFE3DWidget* previous, cFE3DWidget* next);
    virtual void func_002759A0(const int* message);
};

class cFE3DStateCharacterAccept : public cFE3DState {
public:
    cFE3DStateCharacterAccept() {}
    virtual ~cFE3DStateCharacterAccept();
    virtual cFE3DState* func_002764A0();
    virtual void func_00276460();
    virtual int func_00276430();
    virtual void func_00274DF0(cFE3DState* other);
    virtual void func_00274EC0(cFE3DState* other);
    virtual void func_002758C0(cFE3DWidget* previous, cFE3DWidget* next);
    virtual void func_002759A0(const int* message);
};

// Size 0x110 or more.
class cFE3DStateTrickBook : public cFE3DState {
public:
    cFE3DStateTrickBook();
    virtual ~cFE3DStateTrickBook();
    virtual void func_00276460();
    virtual int func_00276430();
    virtual void func_00274DF0(cFE3DState* other);
    virtual void func_00274EC0(cFE3DState* other);
    virtual void func_00275148();
    virtual void func_00275888(const int* message);
    virtual void func_002758C0(cFE3DWidget* previous, cFE3DWidget* next);
    virtual void func_002763A8();
    virtual void func_002759A0(const int* message);

    int func_0028E358();

    /* 0x54 */ int Unknown54;
    /* 0x58 */ int Unknown58;
    /* 0x5C */ int Unknown5C;
    /* 0x60 */ int Unknown60;
    /* 0x64 */ int Unknown64;
    /* 0x68 */ cUnknown23BB70 Unknown68;
    /* 0xF4 */ int UnknownF4;
    /* 0xF8 */ int UnknownF8;
    /* 0xFC */ int UnknownFC;
    /* 0x100 */ int Unknown100;
    /* 0x104 */ int Unknown104;
    /* 0x108 */ int Unknown108;
    /* 0x10C */ int Unknown10C;
};

class cFE3DStateHintBook : public cFE3DState {
public:
    cFE3DStateHintBook() {}
    virtual ~cFE3DStateHintBook();
    virtual void func_00276460();
    virtual void func_002759A0(const int* message);
};

// Size 0x4F0 or more.
class cFE3DStateRiderProfile : public cFE3DState {
public:
    cFE3DStateRiderProfile();
    virtual ~cFE3DStateRiderProfile();
    virtual cFE3DState* func_002764A0();
    virtual void func_00276460();
    virtual void func_00274DF0(cFE3DState* other);
    virtual void func_00275148();
    virtual void func_00275888(const int* message);
    virtual void func_002758C0(cFE3DWidget* previous, cFE3DWidget* next);
    virtual void func_002759A0(const int* message);

    /* 0x54 */ int Unknown54;
    /* 0x58 */ char Unknown58[0x494];
    /* 0x4EC */ int Unknown4EC;
};

// Size 0x90 or more.
class cFE3DStateCustomBoard : public cFE3DState {
public:
    cFE3DStateCustomBoard();
    virtual ~cFE3DStateCustomBoard();
    virtual void func_00276460();
    virtual void func_00274DF0(cFE3DState* other);
    virtual void func_00276428();
    virtual void func_00275888(const int* message);
    virtual void func_002758C0(cFE3DWidget* previous, cFE3DWidget* next);
    virtual void func_002759A0(const int* message);

    /* 0x54 */ char Unknown54;
    /* 0x58 */ int Unknown58;
    /* 0x5C */ int Unknown5C;
    /* 0x60 */ int Unknown60;
    /* 0x64 */ int Unknown64;
    /* 0x68 */ int Unknown68[4];
    /* 0x78 */ int Unknown78[4];
    /* 0x88 */ int Unknown88;
    /* 0x8C */ int Unknown8C;
};

class cFE3DStateCustomBody : public cFE3DState {
public:
    cFE3DStateCustomBody() { Unknown54 = 0; }
    virtual ~cFE3DStateCustomBody();
    virtual void func_00276460();
    virtual void func_00274DF0(cFE3DState* other);
    virtual void func_00276428();
    virtual void func_00275888(const int* message);
    virtual void func_002758C0(cFE3DWidget* previous, cFE3DWidget* next);
    virtual void func_002759A0(const int* message);

    /* 0x54 */ char Unknown54;
};

// Unnamed functions of other units the screens call (the parameter types are guesses that fit the calls: the
// first is the scene's object or the game data record).
char* func_00164318(void* game, int index);
void func_0026BB38(void* object, int value);
void func_0026BCB8(void* object, int value);
void func_002622C8(void* object);
void func_00267C20(void* widget, int value);
void func_00267C48(void* widget, int value);
int func_001F9D28(void* application);
void func_00262C20(void* object);
void func_00262B78(void* object);
char* func_00164330(void* game, int value);
void func_001637D0(void* game, int value);
void func_001635B8(void* game, int a, int b, void* c);
void func_00266190(void* widget, int value);

#endif /* FE_FE3DSTATES_CHARACTER_H */
