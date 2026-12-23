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
// The list of the module's 3D things (at 0x80 of cFE3D). Size 0x24; its two slots are cList's.
class cFE3DScene : public cList {
public:
    virtual ~cFE3DScene() {}
    // Descriptive name: Destroys everything in the scene.
    void destroyThings();
    // Descriptive name: Draws the scene's things, starting from the identity matrix.
    void render(); // draws the things
    // Descriptive name: Draws the text of the scene's things.
    void renderText(); // draws their text
    // Descriptive name: Updates the scene's things.
    void update(); // updates them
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
// Descriptive name: Whether the pad is connected.
int isPadConnected(tFE3DUnknown74* record);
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
    // Descriptive name: Fires the closing event of the entry that openEntry opened.
    void closeEntry();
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
    // Descriptive name: Fires the opening event of an entry and remembers it.
    void openEntry(char value);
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
    // Descriptive name: Lays out the widgets of every open screen.
    void formatStates();
    // Descriptive name: Updates the top state, then destroys the closed ones.
    void update();
    // Descriptive name: Tells the old top it loses focus, adds the state to the end and gives it focus.
    void push(cFE3DState* state); // opens a screen on top
    // Descriptive name: Takes the top state off the stack and gives the focus to the one below.
    cFE3DState* removeTop(); // takes the top screen off
    // Descriptive name: Takes off the top state, destroys its screen and queues it for deletion.
    void pop(); // closes the top screen
    // Descriptive name: Destroys the open and the closed states.
    void destroyStates();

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
    // Descriptive name: Sets the number of players in the front end.
    void setNumPlayers(char value);
    void func_002657A8();
    // Descriptive name: Returns how many of the two pads are connected.
    int getNumPads();
    int func_00265AF8();
    // Descriptive name: Returns the character at a place in the selection screen.
    int getCharacterAt(char index);
    // Descriptive name: Returns the place of a character in the selection screen.
    int findCharacterPlace(char value);
    cFE3DState* func_00265970(cFE3DState* caller);
    cFE3DState* func_00265A58(cFE3DState* caller);
    void func_00265BE8();
    int func_00265BF0();
    void func_00265BF8(int value);
    char func_00265C00(int index);
    // Descriptive name: the character that this player has chosen. An inline, as retail keeps the division's zero check of the
    // "% 12" in two functions that don't use the character (0x00274DF0 and 0x002759A0 of the select and accept screens).
    cFE3DCharacter* getCharacter(int player) { return Unknown20[(Unknown7C + player)->Unknown1 % 12]; }
    // Inlined in cFE3DStateCharacterSelect::onSelect; the copy at 0x00265C10 comes from the .cpp.
    void func_00265C10(int index, char value)
    {
        tFE3DSceneEntry& entry = Unknown7C[index];
        entry.Unknown0 = value;
    }
    t4Vector* func_00265C50();
    void func_00265C58(const t4Vector& value);
    char func_00265C70();
    void func_00265C78();
    // Descriptive name: Stores the pad that gave the last input, counted from 1.
    void setActivePad(char value);
    // Descriptive name: Returns the pad that gave the last input, counted from 1.
    char getActivePad();
    // Descriptive name: Returns the number of players in the front end.
    char getNumPlayers();
    // Descriptive name: Whether two pads are connected.
    bool hasTwoPads();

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
inline bool cFE3D::hasTwoPads()
{
    return getNumPads() >= 2;
}

#endif /* FE_FE3DSCENE_H */
