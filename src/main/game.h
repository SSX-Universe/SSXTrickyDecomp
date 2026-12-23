#ifndef MAIN_GAME_H
#define MAIN_GAME_H

// The inline functions of the game's class have out-of-line copies in _Unknown/tu_00181AD0 (SSX 3's main/game.h is
// an interface header too).
#pragma interface

#include "bx/appman.h"
#include "bx/bxobjnode.h"
#include "math/matrix.h"
#include "render/ps2graphicsman.h"
#include "replay/recordheader.h"
#include "util/menu.h"

class cAI;
class cAIWorld;
class cBoarder;
class cBroadPhaseBox;
class cBxCamera;
class cLessonMan;
class cOverlayMan;
class cParticleMan;
class cPostAI;
class cPreAI;
class cReplay;
class cFont;
class cVideoStreamMan;

// What the game keeps at 0x30 (unnamed): a list the AI refreshes after the riders.
class cAIUnknown30 {
public:
    ~cAIUnknown30();
    int func_0014FA70(cBroadPhaseBox* box); // adds a node's box to the list (returns its index)
    void func_0014FB38(cBroadPhaseBox* box); // removes it
    void func_0014FE68(cBroadPhaseBox* box); // sorts a box again after it moved
    void func_0014FE18();
    void func_00150428();
};
// A near/far pair the sky and terrain nodes read (0x60 and 0x64 of what 0x2C of the 0x730 object points to).
class cAIUnknown2C {
public:
    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int Unknown08;
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ float Unknown10;
    /* 0x14 */ float Unknown14;
    /* 0x18 */ int Unknown18;
    /* 0x1C */ int Unknown1C;
    /* 0x20 */ int Unknown20;
    /* 0x24 */ float Unknown24;
    /* 0x28 */ float Unknown28;
    /* 0x2C */ float Unknown2C;
    /* 0x30 */ float Unknown30;
    /* 0x34 */ float Unknown34;
    /* 0x38 */ float Unknown38;
    /* 0x3C */ float Unknown3C;
    /* 0x40 */ float Unknown40;
    /* 0x44 */ float Unknown44;
    /* 0x48 */ int Unknown48[3]; // the colour the screen is cleared to, 0 to 255
    /* 0x54 */ float Unknown54; // how likely it is to snow
    /* 0x58 */ float Unknown58;
    /* 0x5C */ float Unknown5C;
    /* 0x60 */ float Unknown60;
    /* 0x64 */ float Unknown64;
    /* 0x68 */ int Unknown68; // whether the two texture filter settings below apply
    /* 0x6C */ float Unknown6C;
    /* 0x70 */ int Unknown70;
    /* 0x74 */ float Unknown74;
    /* 0x78 */ int Unknown78;
    /* 0x7C */ int Unknown7C;
    /* 0x80 */ float Unknown80; // how much of the colour below the riders' light takes
    /* 0x84 */ t3Vector Unknown84;
    /* 0x90 */ float Unknown90; // scales the riders' light
};
// The record getters at 0x181D28 and 0x181D40 use a base of 0x90 and a stride of 0x80.
// The terrain and camera routines take the view starting 0x20 bytes into that record.
class cAIUnknownView {
public:
    /* 0x00 */ t4Vector Position;
    /* 0x10 */ t4Matrix Matrix;
    /* 0x50 */ float Unknown50;
    /* 0x54 */ float Unknown54;
    /* 0x58 */ float Unknown58;
};

// descriptive name
struct tGameView {
    /* 0x00 */ tRect Window; // descriptive name: the part of the screen it draws to, in pixels
    /* 0x10 */ cBxCamera* Unknown10;
    /* 0x14 */ cBoarder* Unknown14;
    /* 0x20 */ cAIUnknownView View;

    tGameView() {}
    // Retail copies a view field by field, down to the members of View (func_00180518, func_00180848).
    tGameView(const tGameView& v) : Window(v.Window)
    {
        Unknown10 = v.Unknown10;
        Unknown14 = v.Unknown14;
        View.Position = v.View.Position;
        View.Matrix = v.View.Matrix;
        View.Unknown50 = v.View.Unknown50;
        View.Unknown54 = v.View.Unknown54;
        View.Unknown58 = v.View.Unknown58;
    }
    tGameView& operator=(const tGameView& v)
    {
        Window = v.Window;
        Unknown10 = v.Unknown10;
        Unknown14 = v.Unknown14;
        View.Position = v.View.Position;
        View.Matrix = v.View.Matrix;
        View.Unknown50 = v.View.Unknown50;
        View.Unknown54 = v.View.Unknown54;
        View.Unknown58 = v.View.Unknown58;
        return *this;
    }
};

// The game's state, cGame's first base (RTTI; it has no vtable). Size 8.
class cGameState : public cReplayRecordHeader {
};

// One of the records of the object the game keeps at 0x24 (unnamed). Size 0x64.
struct tAIUnknown24 {
    /* 0x00 */ float Unknown00;
    /* 0x04 */ float Unknown04;
    /* 0x08 */ float Unknown08;
    /* 0x0C */ float Unknown0C;
    /* 0x10 */ float Unknown10;
    /* 0x14 */ float Unknown14;
    /* 0x18 */ float Unknown18;
    /* 0x1C */ float Unknown1C;
    /* 0x20 */ float Unknown20;
    /* 0x24 */ float Unknown24;
    /* 0x28 */ float Unknown28;
    /* 0x2C */ float Unknown2C;
    /* 0x30 */ float Unknown30;
    /* 0x34 */ float Unknown34;
    /* 0x38 */ float Unknown38;
    /* 0x3C */ float Unknown3C;
    /* 0x40 */ float Unknown40;
    /* 0x44 */ int Unknown44;
    /* 0x48 */ float Unknown48;
    /* 0x4C */ float Unknown4C;
    /* 0x50 */ float Unknown50;
    /* 0x54 */ int Unknown54;
    /* 0x58 */ float Unknown58;
    /* 0x5C */ float Unknown5C;
    /* 0x60 */ float Unknown60;
};

// The running game (RTTI cGame: cGameState at 0, cGameModule at 8). Size 0x2B0.
// Two of its objects (unnamed): "SnowCache" at 0x24 and "WorldConf" at 0x28.
class cAIUnknown24 {
public:
    void func_00256188();
    void func_002575B0(); // empty

    /* 0x000 */ tAIUnknown24 Unknown000[20]; // one for each surface type (descriptive)
};

class cAIUnknown28 {
public:
    void func_00257DC0();
    void func_00259028(); // empty

    /* 0x000 */ cAIUnknown2C Configs[13]; // descriptive name: one per course
};

class cCamControl;
class cDebugMenu;

class cGame : private cGameState, public cGameModule {
public:
    cGame();
    virtual ~cGame();
    virtual void Init(); // from the name cGame__Init
    virtual int unknownSlot2();
    virtual int unknownSlot3();
    virtual void func_00182068();
    virtual void unknownSlot5();
    virtual int unknownSlot6();
    void func_00180A10();
    bool func_0017F1F0(int id); // whether the rider with this id is the one to follow
    void func_00180030(); // makes the cameras
    void func_001802B8(); // deletes them
    void func_00180518(); // puts the view swapped by func_00180848 back
    int func_00180760(); // the view of the leader
    void func_00180848(); // swaps the leader's view with the first
    void func_00180C70();
    void func_00181638();
    bool func_0017F078();
    bool func_0017F0F8();
    void func_0017F168(int value);
    void func_0017F1A0(int value);
    bool func_0017F190();
    void func_0017F328();
    void func_0017F390();
    void func_001814C0();
    bool func_001815A0();
    void func_00181878();
    cBoarder* func_001814A8(int index);
    cCamControl* func_00181B68();
    t4Matrix* func_00181B70(int index);
    t3Vector func_00181B80(const t3Vector& point, int index);
    t4Matrix* func_00181C08();
    t4Matrix* func_00181C20(int index);
    cBxCamera* func_00181C30();
    cBxCamera* func_00181C48(int index);
    float func_00181C58();
    float func_00181C70(int index);
    void func_00181C80(float value);
    float func_00181C98();
    float func_00181CB0();
    cAIUnknownView* func_00181CC8();
    cAIUnknownView* func_00181CE0(int index);
    void func_00181CF0(int value);
    int func_00181CF8();
    cBoarder* func_00181D00(int index);
    cBoarder* func_00181D10();
    // The view being drawn and a view by its index. Inline is an inference: most of retail's uses add the index to the
    // object before the array's offset, which this gives and Views[index] written in place doesn't; the game's own
    // func_00180030 and func_00180518 only match with Views[index].
    tGameView* func_00181D28() { return &Views[CurrentView]; }
    tGameView* func_00181D40(int index) { return &Views[index]; }
    void func_00181D60();
    int func_00181D70();
    int func_00181D78();
    cFont* func_00181D80();
    cFont* func_00181D90();
    void func_00181DA0();
    void func_00181DA8();
    int func_00181DB8();
    float func_00181DC0();
    int func_00181DC8();
    void func_00181DD0(int value);
    int func_00181DD8();

    /* 0x0C */ bool Unknown0C;
    /* 0x10 */ int Unknown10; // the course's index
    /* 0x14 */ cAIWorld* Unknown14;
    /* 0x18 */ cPreAI* PreAI; // descriptive name
    /* 0x1C */ cAI* Unknown1C; // the AI manager
    /* 0x20 */ cPostAI* PostAI; // descriptive name
    /* 0x24 */ cAIUnknown24* Unknown24;
    /* 0x28 */ cAIUnknown28* Unknown28;
    /* 0x2C */ cAIUnknown2C* Unknown2C;
    /* 0x30 */ cAIUnknown30* Unknown30;
    /* 0x34 */ cLessonMan* LessonMan;
    /* 0x38 */ cOverlayMan* Unknown38;
    /* 0x3C */ void* Unknown3C; // what func_001EA408 makes
    /* 0x40 */ cReplay* Unknown40; // the replay
    /* 0x44 */ cVideoStreamMan* VideoStreamMan; // descriptive name: plays the movies (RTTI of its vtable)
    /* 0x48 */ int Unknown48;
    /* 0x4C */ int Unknown4C;
    /* 0x50 */ int Unknown50;
    /* 0x54 */ bool Unknown54;
    /* 0x58 */ int Unknown58; // set once the loading screen has been made
    /* 0x5C */ tRGB Unknown5C; // the colour the screen is cleared to
    /* 0x68 */ int Unknown68; // the view func_00180848 swapped with the first
    /* 0x6C */ int Unknown6C;
    /* 0x70 */ float Unknown70;
    /* 0x74 */ bool Unknown74; // whether snow falls (the debug menu)
    /* 0x78 */ float Unknown78;
    /* 0x7C */ char Unknown7C[4];
    /* 0x80 */ cParticleMan* ParticleMan;
    /* 0x84 */ cCamControl* CamControl; // descriptive name
    /* 0x88 */ char Unknown88[8];
    /* 0x90 */ tGameView Views[4];
    /* 0x290 */ int CurrentView;
    /* 0x294 */ int Unknown294;
    /* 0x298 */ int Unknown298;
    /* 0x29C */ int Unknown29C;
    /* 0x2A0 */ cDebugMenu* DebugMenu; // descriptive name
};

#endif /* MAIN_GAME_H */
