#ifndef FE_FE3DSCENE_H
#define FE_FE3DSCENE_H

#include "math/vector.h"
#include "ui/uidef.h"
#include "fe/fe3danim.h"
#include "fe/fe3dcharacter.h"
#include "bx/appman.h"
#include "fe/fe3dsound.h"

// Out-of-line copies of the inline members are in fe/fe3dscene (#pragma implementation in the .cpp).
#pragma interface

// The front end's 3D module (RTTI cFE3D, derived from cGameModule) and its scene list (cFE3DScene, derived from
// cList). The application object keeps the module at 0x734. SSX 3 has no 3D front end, so the member and
// virtual names are placeholders; the class names, bases and slot counts come from the RTTI.

class cFE3DState;

// An unnamed polymorphic object the module keeps at 0xA4 (its vtable pointer is at 0; 55 slots in retail, only the
// ones the code calls are typed). Its slot 1 starts a sound or state by number (-1 stops it).
class tFE3DSceneUnknownA4 {
public:
    virtual ~tFE3DSceneUnknownA4();
    virtual void unknownSlot1(int value);
    virtual void unknownSlot2(char value);
    virtual void unknownSlot3(int value);
    virtual void unknownSlot4(int value);
    virtual void unknownSlot5();
    virtual void unknownSlot6();
    virtual void unknownSlot7();
    virtual void unknownSlot8();
    virtual void unknownSlot9(int value);
    virtual void unknownSlot10(int value);
    virtual void unknownSlot11();
    virtual void unknownSlot12(int value);
    virtual void unknownSlot13(int value);
    virtual void unknownSlot14(int value);
    virtual void unknownSlot15(int value);
    virtual void unknownSlot16();
    virtual void unknownSlot17();
    virtual void unknownSlot18();
    virtual void unknownSlot19();
    virtual void unknownSlot20();
    virtual void unknownSlot21();
    virtual void unknownSlot22();
    virtual void unknownSlot23();
    virtual void unknownSlot24();
    virtual void unknownSlot25();
    virtual void unknownSlot26();
    virtual void unknownSlot27();
    virtual void unknownSlot28(int id);
    virtual void unknownSlot29();
    virtual int unknownSlot30();
    virtual void unknownSlot31();
    virtual void unknownSlot32();
    virtual void unknownSlot33();
    virtual void unknownSlot34();
    virtual void unknownSlot35();
    virtual int unknownSlot36();
    virtual int unknownSlot37();
    virtual void unknownSlot38(int value);
    virtual int unknownSlot39();
    virtual void unknownSlot40(int value);
    virtual float unknownSlot41();
    virtual void unknownSlot42(float value);
    virtual float unknownSlot43();
    virtual void unknownSlot44(float value);
    virtual float unknownSlot45();
    virtual void unknownSlot46(float value);
    virtual void unknownSlot47();
    virtual void unknownSlot48();
    virtual float unknownSlot49();
    virtual void unknownSlot50(float value);
    virtual float unknownSlot51();
    virtual void unknownSlot52(float value);
    virtual int unknownSlot53();
    virtual void unknownSlot54(int value);
};

// The list of the module's 3D things (at 0x80 of cFE3D). Size 0x24; its two slots are cList's.
class cFE3DScene : public cList {
public:
    virtual ~cFE3DScene() {}
    void func_0026FEB0();
    void func_0026FEB8(); // draws the things
    void func_0026FF40(); // draws their text
    void func_0026FF88(); // updates them
};

// A record the module allocates two of (0x74): 0x50 bytes, its index at 0x40. Seen from the code: a flag byte at 0x44
// (-1 when unset) and an int at 0x3C that the screens fill in.
class tFE3DUnknown74 {
public:
    tFE3DUnknown74(int index)
        : Unknown00(0),
          Unknown34(0),
          Unknown38(1),
          Unknown3C(1),
          Index(index),
          Unknown48(0),
          Unknown4C(0)
    {
        func_00265BB8();
    }
    ~tFE3DUnknown74();
    void func_00265BB8();
    void func_0026D1C0(int value);
    void func_0026D1C8();
    void func_0026D348();

    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Unknown04[12]; // the buttons pressed while L1 and R1 are held, for the cheat codes
    /* 0x34 */ char Unknown34;
    /* 0x38 */ int Unknown38;
    /* 0x3C */ int Unknown3C;
    /* 0x40 */ int Index;
    /* 0x44 */ char Unknown44;
    /* 0x48 */ int Unknown48;
    /* 0x4C */ int Unknown4C;
};
int func_0026CEF8(tFE3DUnknown74* record);
int CheatMatchHelper(const int* buttons, const int* code);

// Two bytes of the module's table at 0x7C.
struct tFE3DSceneEntry {
    tFE3DSceneEntry()
    {
        Unknown0 = 0;
        Unknown1 = 0;
    }
    // Descriptive names: the two accessors are guesses, from how func_00261B38 reads and writes the byte.
    char getUnknown1() { return Unknown1; }
    void setUnknown1(char value) { Unknown1 = value; }

    /* 0x0 */ char Unknown0;
    /* 0x1 */ char Unknown1;

    void func_00263270();
};

// The two bytes the module keeps at 0x70 (Unknown00 starts at 3, Unknown01 at -1). Its functions are the screens'
// calls to the module: they fire the script events of the front end ("onTitleOpen", ...) and call into the
// object at 0xA4; none of them reads `this` but the one that sets the first byte, yet every caller passes this
// address, so they belong to this type.
struct tFE3DUnknown70 {
    tFE3DUnknown70()
    {
        Unknown00 = 3;
        Unknown01 = -1;
    }
    ~tFE3DUnknown70();
    void func_00261E98();
    void func_00262960(char value);
    void func_00262A68();
    void func_00262AD0();
    void func_00262B78();
    void func_00262BD0();
    void func_00262C20();
    void func_00262C60();
    void func_00262CD8();
    void func_00262D48();
    void func_00262D80(int flag);
    void func_00262F48();
    void func_00263000(char value, int flag);
    void func_00263150(char value);
    void func_002631B0();
    void func_002631F0();
    void func_00263230();

    /* 0x0 */ char Unknown00;
    /* 0x1 */ char Unknown01;
};

// The pairs of script events that tFE3DUnknown70 fires for its Unknown01.
struct tFE3DEventName {
    /* 0x0 */ const char* Name;
    /* 0x4 */ const char* Unknown4; // the event that ends it
};
extern tFE3DEventName D_00347180[];

// The front end's 3D module. Allocated by cApplication::CreateModule (func_00263280 is its constructor, with a
// flag). Size 0x128 or more.
class cAsyncBdrLoad;
class cAsyncBigFile;
class cUnknown23BB70;
class cVideoStreamMan;
class cFE3DStateVideo;

// The stack of open screens (unnamed; cFE3D keeps it at 0xA8). A closed screen waits in the second list until the next
// update destroys it. Size 0x48.
class cFE3DUnknown2759F0 {
public:
    ~cFE3DUnknown2759F0();
    void func_00275A70();
    void func_00275AC8();
    void func_00275B10(cFE3DState* state); // opens a screen on top
    cFE3DState* func_00275B90(); // takes the top screen off
    void func_00275C10(); // closes the top screen
    void func_00275C60();

    /* 0x00 */ cList Unknown00;
    /* 0x24 */ cList Unknown24;
};

class cFE3D : public cGameModule {
public:
    cFE3D();
    cFE3D(int flag);
    virtual ~cFE3D();
    virtual void Init();
    virtual int unknownSlot2();
    virtual int unknownSlot3();
    virtual void func_00182068();
    virtual void unknownSlot5();
    virtual int unknownSlot6();

    char func_00265758();
    void func_00263670(char value);
    void func_002657A8();
    int func_00265870();
    int func_00265AF8();
    int func_00265788(char index);
    int func_002658E8(char value);
    cFE3DState* func_00265970(cFE3DState* caller);
    cFE3DState* func_00265A58(cFE3DState* caller);
    void func_00265BE8();
    int func_00265BF0();
    void func_00265BF8(int value);
    char func_00265C00(int index);
    // Descriptive name: the character that this player has chosen. An inline, as retail keeps the division's zero check of the
    // "% 12" in two functions that don't use the character (0x00274DF0 and 0x002759A0 of the select and accept screens).
    cFE3DCharacter* getCharacter(int player) { return Unknown20[(Unknown7C + player)->Unknown1 % 12]; }
    // Inlined in cFE3DStateCharacterSelect::func_002759A0; the copy at 0x00265C10 comes from the .cpp.
    void func_00265C10(int index, char value)
    {
        tFE3DSceneEntry& entry = Unknown7C[index];
        entry.Unknown0 = value;
    }
    t4Vector* func_00265C50();
    void func_00265C58(const t4Vector& value);
    char func_00265C70();
    void func_00265C78();
    void func_00265C88(char value);
    char func_00265C90();
    char func_00265C98();
    bool func_00265C28();

    /* 0x04 */ char Unknown04;
    /* 0x05 */ char Unknown05;
    /* 0x06 */ char Unknown06;
    /* 0x08 */ int Unknown08; // the module's state, slot 3 returns it
    /* 0x0C */ cAsyncBigFile* Unknown0C; // the characters' files (a cMemoryBigFile)
    /* 0x10 */ cAsyncBigFile* Unknown10; // the bodies' (a cMemoryBigFile)
    /* 0x14 */ cAsyncBigFile* Unknown14; // the boards'
    /* 0x18 */ cAsyncBdrLoad* Unknown18;
    /* 0x1C */ cUnknown23BB70* Unknown1C;
    /* 0x20 */ cFE3DCharacter* Unknown20[12];
    /* 0x50 */ cFE3DCameraCombined* Unknown50;
    /* 0x54 */ char Unknown54[0xC];
    /* 0x60 */ t4Vector Unknown60;
    /* 0x70 */ tFE3DUnknown70 Unknown70;
    /* 0x74 */ tFE3DUnknown74* Unknown74[2];
    /* 0x7C */ tFE3DSceneEntry Unknown7C[2];
    /* 0x80 */ cFE3DScene Scene;
    /* 0xA4 */ cFE3DSoundBase* UnknownA4;
    /* 0xA8 */ cFE3DUnknown2759F0 UnknownA8; // the open screens
    /* 0xF0 */ int UnknownF0;
    /* 0xF4 */ int UnknownF4;
    /* 0xF8 */ cFE3DState* UnknownF8; // the movie, drawn instead of the scene
    /* 0xFC */ cFE3DMovieGeometry* UnknownFC[10];
    /* 0x124 */ cVideoStreamMan* Unknown124;
};

// The title screens inline this test; retail also has an out-of-line copy in fe/fe3dscene.
inline bool cFE3D::func_00265C28()
{
    return func_00265870() >= 2;
}

#endif /* FE_FE3DSCENE_H */
