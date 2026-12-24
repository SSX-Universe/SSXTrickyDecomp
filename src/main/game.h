#ifndef MAIN_GAME_H
#define MAIN_GAME_H

// No #pragma interface here (SSX 3's main/game.h has one): with it GCC would write restoreViews and useOneView, which end in
// a call and so aren't taken in line, in front of main/game's code. Retail has them among cGame's other inline members.

#include "bx/appman.h"
#include "bx/bxobjnode.h"
#include "math/matrix.h"
#include "object/broadphasebox.h"
#include "render/graphicstypes.h"
#include "replay/recordheader.h"
#include "util/menu.h"

class cAI;
class cAIWorld;
class cBoarder;
class cBxCamera;
class cLessonMan;
class cOverlayMan;
class cParticleMan;
class cPostAI;
class cPreAI;
class cReplay;
class cFont;
class cVideoStreamMan;

// A near/far pair the sky and terrain nodes read (0x60 and 0x64 of what 0x2C of the 0x730 object points to).
// Descriptive name: The settings of one course.
class cCourseConf {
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
    // Descriptive name: The colour the screen is cleared to, 0 to 255.
    /* 0x48 */ int ScreenColour[3]; // the colour the screen is cleared to, 0 to 255
    // Descriptive name: How likely it is to snow on the course, 0 to 1.
    /* 0x54 */ float SnowChance; // how likely it is to snow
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
    /* 0x84 */ tRGB Unknown84;
    /* 0x90 */ float Unknown90; // scales the riders' light
};
// The record getters at 0x181D28 and 0x181D40 use a base of 0x90 and a stride of 0x80.
// The terrain and camera routines take the view starting 0x20 bytes into that record.
// Descriptive name: The camera's matrix, planes and brightness for one view.
class cRenderView {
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
    // Descriptive name: The camera of the view.
    /* 0x10 */ cBxCamera* Camera;
    // Descriptive name: The rider the view follows.
    /* 0x14 */ cBoarder* Boarder;
    /* 0x20 */ cRenderView View;

    tGameView() {}
    // Retail copies a view field by field, down to the members of View (resetViews, showLeaderFirst).
    tGameView(const tGameView& v) : Window(v.Window)
    {
        Camera = v.Camera;
        Boarder = v.Boarder;
        View.Position = v.View.Position;
        View.Matrix = v.View.Matrix;
        View.Unknown50 = v.View.Unknown50;
        View.Unknown54 = v.View.Unknown54;
        View.Unknown58 = v.View.Unknown58;
    }
    tGameView& operator=(const tGameView& v)
    {
        Window = v.Window;
        Camera = v.Camera;
        Boarder = v.Boarder;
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

// One of the records of the object the game keeps at 0x24. Size 0x64.
struct tSurfData {
    /* 0x00 */ float Gravity; // the gravity (SSX 3's Gravity)
    /* 0x04 */ float Unknown04; // the three terms of the friction, by speed
    /* 0x08 */ float Unknown08;
    /* 0x0C */ float Unknown0C;
    /* 0x10 */ float Dig; // how well an edge digs in (SSX 3's Dig)
    /* 0x14 */ float MaxLeanAngle; // degrees
    /* 0x18 */ float AirHeight; // how high over the snow the rider is in the air (SSX 3's AirHeight)
    /* 0x1C */ float PowderDepth1G;
    /* 0x20 */ float PowderDepth3G;
    /* 0x24 */ float PowderDamping; // the snow's damping (SSX 3's PowderDamping)
    /* 0x28 */ float Unknown28;
    /* 0x2C */ float AutoBoostSpeed; // km/h (SSX 3's AutoBoostSpeed)
    /* 0x30 */ float AutoBoostFactor; // SSX 3's AutoBoostFactor
    /* 0x34 */ float Unknown34;
    /* 0x38 */ float Unknown38;
    // Descriptive name: The shortest life of a spray particle.
    /* 0x3C */ float SprayMinLife;
    // Descriptive name: The longest life of a spray particle.
    /* 0x40 */ float SprayMaxLife;
    // Descriptive name: The texture of the snow spray's particles.
    /* 0x44 */ int SprayTexture; // the index of a texture
    /* 0x48 */ float Unknown48;
    /* 0x4C */ float Unknown4C;
    // Descriptive name: The opacity of a spray particle.
    /* 0x50 */ float SprayOpacity;
    /* 0x54 */ int Unknown54;
    /* 0x58 */ float Unknown58;
    /* 0x5C */ float Unknown5C;
    /* 0x60 */ float Unknown60;
};

// The running game (RTTI cGame: cGameState at 0, cGameModule at 8). Size 0x2B0.
// Two of its objects (unnamed): "SnowCache" at 0x24 and "WorldConf" at 0x28.
class cAIUnknown24 {
public:
    // Descriptive name: fills in the values of each surface type.
    void initSurfaces();
    void func_002575B0(); // empty

    /* 0x000 */ tSurfData SurfData[20]; // one for each surface type (descriptive)
};

class cWorldConf {
public:
    // Descriptive name: fills in the values of each course.
    void initConfigs();
    void func_00259028(); // empty

    /* 0x000 */ cCourseConf Configs[13]; // descriptive name: one per course
};

class cCamControl;
class cDebugMenu;

class cGame;

// Descriptive name: divides the screen between the views.
void divideScreen(cGame* game);

class cGame : private cGameState, public cGameModule {
public:
    cGame();
    virtual ~cGame();
    virtual void Init(); // from the name cGame__Init
    virtual int unknownSlot2();
    virtual int unknownSlot3() { return Unknown0C; }
    int func_00181DD8() { return CourseIndex; }
    // Descriptive name: sets the flag that isPaused tests first.
    void setPaused(bool value) { Unknown48 = value; }
    int func_00181DC8() { return IsSnowing; }
    float func_00181DC0() { return SnowDensity; }
    int func_00181DB8() { return LeaderView; }
    void func_00181DA8() { Unknown4C = 1; }
    void func_00181DA0() { Unknown4C = 0; }
    cFont* func_00181D90() { return cAppMan::TheAppMan->TitleFont; }
    cFont* func_00181D80() { return cAppMan::TheAppMan->MenuFont; }
    int getNumGameView() { return NumViews; }
    // Descriptive name: the usual number of views.
    int getUsualNumViews() { return Unknown294; }
    // Descriptive name: gives the whole screen to one view.
    void useOneView()
    {
        NumViews = 1;
        divideScreen(this);
    }
    // Descriptive name: goes back to the usual number of views and divides the screen again.
    void restoreViews()
    {
        NumViews = Unknown294;
        divideScreen(this);
    }
    // A view by its index and the view being drawn. Most of retail's uses add the index to the object before the array's
    // offset, which this gives and Views[index] written in place doesn't; the game's own createViews and resetViews
    // only match with Views[index].
    // Descriptive name: returns a view by its index.
    tGameView* getView(int index) { return &Views[index]; }
    // Descriptive name: returns the view being drawn.
    tGameView* getCurrentView() { return &Views[CurrentView]; }
    // Descriptive name: the rider of the view being drawn.
    cBoarder* getViewRider() { return getCurrentView()->Boarder; }
    // Descriptive name: the rider of a view.
    cBoarder* getViewRider(int index) { return getView(index)->Boarder; }
    int getCurrentRenderViewNum() { return CurrentView; }
    void func_00181CF0(bool value) { Unknown29C = value; }
    cRenderView* func_00181CE0(int index) { return &getView(index)->View; }
    cRenderView* func_00181CC8() { return &getCurrentView()->View; }
    float func_00181CB0() { return getCurrentView()->View.Unknown54; }
    float func_00181C98() { return getCurrentView()->View.Unknown58; }
    void func_00181C80(float value) { getCurrentView()->View.Unknown58 = value; }
    float func_00181C70(int index) { return getView(index)->View.Unknown50; }
    float func_00181C58() { return getCurrentView()->View.Unknown50; }
    // Descriptive name: the camera of a view.
    cBxCamera* getViewCamera(int index) { return getView(index)->Camera; }
    // Descriptive name: the camera of the view being drawn.
    cBxCamera* getViewCamera() { return getCurrentView()->Camera; }
    t4Matrix* func_00181C20(int index) { return &getView(index)->View.Matrix; }
    // Descriptive name: the matrix of the view being drawn.
    t4Matrix* getViewMatrix() { return &getCurrentView()->View.Matrix; }
    // Descriptive name: a point through the matrix of a view.
    t3Vector toView(const t3Vector& point, int index)
    {
        t4Vector result = getView(index)->View.Matrix * t4Vector(point, 1.0f);
        return reinterpret_cast<t3Vector&>(result);
    }
    // Descriptive name: the matrix of a view.
    t4Matrix* getViewMatrix(int index) { return &getView(index)->View.Matrix; }
    // Descriptive name: the camera control of the game.
    cCamControl* getCamControl() { return CamControl; }
    virtual void gainFocus();
    virtual void unknownSlot5();
    virtual int unknownSlot6();
    // Descriptive name: starts the race again.
    void restart();
    // Descriptive name: whether the rider with this id is the one to follow.
    bool isFocusRider(int id); // whether the rider with this id is the one to follow
    // Descriptive name: makes the views with their cameras, one for each player of up to two.
    void createViews(); // makes the cameras
    // Descriptive name: deletes the views' cameras.
    void deleteViews(); // deletes them
    // Descriptive name: gives each view its own rider again.
    void resetViews(); // puts the view swapped by showLeaderFirst back
    // Descriptive name: which view's rider leads, by score or by place.
    int getLeader(); // the view of the leader
    // Descriptive name: puts the view of the leading rider first.
    void showLeaderFirst(); // swaps the leader's view with the first
    void func_00180C70();
    // Descriptive name: updates the game for a frame, or its pause menu.
    void update();
    // Descriptive name: whether the game stands still: paused, in the debug menu, in a replay that stops the riders or
    // by an overlay.
    bool isPaused();
    // Descriptive name: whether the game is paused or a menu is open.
    bool isPausedOrInMenu();
    void func_0017F168(int value);
    // Descriptive name: sets how the screen is divided for two players.
    void setSplitMode(bool value);
    // Descriptive name: returns how the screen is divided for two players.
    bool getSplitMode();
    // Descriptive name: makes the camera of every view start anew instead of moving smoothly.
    void restartCameras();
    // Descriptive name: fills in each view's place, matrix and field of view from its camera.
    void updateViews();
    // Descriptive name: updates the buckets of nodes, only some of them during a pause.
    void updateBuckets();
    // Descriptive name: whether the player may pause now.
    bool canPause();
    // Descriptive name: updates the cameras and the views they give.
    void updateCameras();
    // Descriptive name: the rider with a number.
    cBoarder* getRider(int index);

    /* 0x0C */ bool Unknown0C;
    // Descriptive name: The index of the course in the list of the models' names.
    /* 0x10 */ int CourseIndex; // the course's index
    /* 0x14 */ cAIWorld* AIWorld;
    /* 0x18 */ cPreAI* PreAI; // descriptive name
    /* 0x1C */ cAI* AI; // the AI manager
    /* 0x20 */ cPostAI* PostAI; // descriptive name
    /* 0x24 */ cAIUnknown24* SnowCache;
    /* 0x28 */ cWorldConf* WorldConf;
    // Descriptive name: The entry of WorldConf for the course being ridden.
    /* 0x2C */ cCourseConf* CourseConf;
    /* 0x30 */ cOverlapMan* OverlapMan;
    /* 0x34 */ cLessonMan* LessonMan;
    // Descriptive name: The manager of the screen overlays.
    /* 0x38 */ cOverlayMan* OverlayMan;
    /* 0x3C */ void* Unknown3C; // what createLensFX makes
    /* 0x40 */ cReplay* Replay; // the replay
    /* 0x44 */ cVideoStreamMan* VideoStreamMan; // descriptive name: plays the movies (RTTI of its vtable)
    /* 0x48 */ bool Unknown48; // set from the debug menu's AIPaused
    /* 0x4C */ bool Unknown4C;
    /* 0x50 */ int Unknown50;
    /* 0x54 */ bool Unknown54;
    /* 0x58 */ bool Unknown58; // set once the loading screen has been made
    // Descriptive name: The colour the screen is cleared to.
    /* 0x5C */ tRGB ClearColour; // the colour the screen is cleared to
    // Descriptive name: The number of the view that showLeaderFirst swapped with the first, 0 for none.
    /* 0x68 */ int LeaderView; // the view showLeaderFirst swapped with the first
    /* 0x6C */ int Unknown6C;
    // Descriptive name: The smoothed number of frames drawn a second.
    /* 0x70 */ float FrameRate;
    // Descriptive name: Whether snow falls on this course.
    /* 0x74 */ bool IsSnowing; // whether snow falls (the debug menu)
    // Descriptive name: The density of the falling snow, chosen at random for the race.
    /* 0x78 */ float SnowDensity;
    /* 0x7C */ char Unknown7C[4];
    /* 0x80 */ cParticleMan* ParticleMan;
    /* 0x84 */ cCamControl* CamControl; // descriptive name
    /* 0x88 */ char Unknown88[8];
    /* 0x90 */ tGameView Views[4];
    /* 0x290 */ int CurrentView;
    /* 0x294 */ int Unknown294;
    // Descriptive name: The number of views drawn, one or two.
    /* 0x298 */ int NumViews;
    /* 0x29C */ bool Unknown29C;
    /* 0x2A0 */ cDebugMenu* DebugMenu; // descriptive name
};

#endif /* MAIN_GAME_H */
