#ifndef MAIN_GAME_H
#define MAIN_GAME_H

// No #pragma interface here (SSX 3's main/game.h has one): with it GCC would write restoreViews and useOneView, which
// end in a call and so aren't taken in line, in front of main/game's code. Retail has them among cGame's other inline
// members.

#include "bx/appman.h"
#include "bx/bxobjnode.h"
#include "math/matrix.h"
#include "object/broadphasebox.h"
#include "render/graphicstypes.h"
#include "replay/recordheader.h"
#include "util/menu.h"
#include "util/surfprop.h"
#include "intersect/worldconf.h"

class cAI;
class cAIWorld;
class cBoarder;
class cBxCamera;
class cLessonMan;
class cLensFXObjNode;
class cOverlayMan;
class cParticleMan;
class cPostAI;
class cPreAI;
class cReplay;
class cFont;
class cVideoStreamMan;

// Descriptive name: what a view draws with: where its camera is, how it is turned, what it sees and how much of the last picture stays.
class cRenderView {
public:
    /* 0x00 */ t4Vector Position;
    /* 0x10 */ t4Matrix Matrix; // from the world into the camera's space
    /* 0x50 */ float HalfFieldOfView; // in radians
    /* 0x54 */ float NearPlane;
    /* 0x58 */ float LastPicture; // how much of the last picture stays on the screen, 0 to 1
};

// Descriptive name: a part of the screen that shows one rider. Two players have one each.
struct tGameView {
    /* 0x00 */ tRect Window; // the part of the screen it draws to, in pixels
    /* 0x10 */ cBxCamera* Camera;
    /* 0x14 */ cBoarder* Boarder; // the rider the view follows
    /* 0x20 */ cRenderView View;

    tGameView() {}
    // Written out: retail copies a view field by field, down to the members of View (resetViews, showLeaderFirst).
    tGameView(const tGameView& v) : Window(v.Window)
    {
        Camera = v.Camera;
        Boarder = v.Boarder;
        View.Position = v.View.Position;
        View.Matrix = v.View.Matrix;
        View.HalfFieldOfView = v.View.HalfFieldOfView;
        View.NearPlane = v.View.NearPlane;
        View.LastPicture = v.View.LastPicture;
    }
    tGameView& operator=(const tGameView& v)
    {
        Window = v.Window;
        Camera = v.Camera;
        Boarder = v.Boarder;
        View.Position = v.View.Position;
        View.Matrix = v.View.Matrix;
        View.HalfFieldOfView = v.View.HalfFieldOfView;
        View.NearPlane = v.View.NearPlane;
        View.LastPicture = v.View.LastPicture;
        return *this;
    }
};

// The game's state, cGame's first base (RTTI; it has no vtable). Size 8.
class cGameState : public cReplayRecordHeader {
};

class cCamControl;
class cDebugMenu;

class cGame;

// Descriptive name: divides the screen between the views.
void divideScreen(cGame* game);

// A race while it runs: its riders, its course, its overlays and the views on the screen (RTTI cGame: cGameState at 0,
// cGameModule at 8). Size 0x2B0.
class cGame : private cGameState, public cGameModule {
public:
    cGame();
    virtual ~cGame();
    virtual void Init();
    virtual int unknownSlot2();
    virtual int unknownSlot3() { return HasFocus; }
    int getCourseIndex() { return CourseIndex; }
    // Descriptive name: stops the game, as the debug menu's AIPaused does.
    void setPaused(bool value) { AIPaused = value; }
    int isSnowing() { return IsSnowing; }
    float getSnowDensity() { return SnowDensity; }
    int getLeaderView() { return LeaderView; }
    // Descriptive name: from now on only the cameras are updated, so the game stands still.
    void startCamerasOnly() { OnlyUpdateCameras = true; }
    // Descriptive name: updates the whole game again.
    void stopCamerasOnly() { OnlyUpdateCameras = false; }
    cFont* getTitleFont() { return cAppMan::TheAppMan->TitleFont; }
    cFont* getMenuFont() { return cAppMan::TheAppMan->MenuFont; }
    int getNumGameView() { return NumViews; }
    // Descriptive name: the usual number of views.
    int getUsualNumViews() { return UsualNumViews; }
    // Descriptive name: gives the whole screen to one view.
    void useOneView()
    {
        NumViews = 1;
        divideScreen(this);
    }
    // Descriptive name: goes back to the usual number of views and divides the screen again.
    void restoreViews()
    {
        NumViews = UsualNumViews;
        divideScreen(this);
    }
    // A view by its index and the view being drawn. Most of retail's uses add the index to the object before the
    // array's offset, which this gives and Views[index] written in place doesn't; the game's own createViews and
    // resetViews only match with Views[index].
    // Descriptive name: returns a view by its index.
    tGameView* getView(int index) { return &Views[index]; }
    // Descriptive name: returns the view being drawn.
    tGameView* getCurrentView() { return &Views[CurrentView]; }
    // Descriptive name: the rider of the view being drawn.
    cBoarder* getViewRider() { return getCurrentView()->Boarder; }
    // Descriptive name: the rider of a view.
    cBoarder* getViewRider(int index) { return getView(index)->Boarder; }
    int getCurrentRenderViewNum() { return CurrentView; }
    void setSideBySide(bool value) { SideBySide = value; }
    // Descriptive name: what a view draws with.
    cRenderView* getRenderView(int index) { return &getView(index)->View; }
    // Descriptive name: what the view being drawn draws with.
    cRenderView* getCurrentRenderView() { return &getCurrentView()->View; }
    // Descriptive name: the near plane of the view being drawn.
    float getNearPlane() { return getCurrentView()->View.NearPlane; }
    // Descriptive name: how much of the last picture stays in the view being drawn.
    float getLastPicture() { return getCurrentView()->View.LastPicture; }
    // Descriptive name: sets how much of the last picture stays in the view being drawn.
    void setLastPicture(float value) { getCurrentView()->View.LastPicture = value; }
    // Descriptive name: half the angle a view sees, in radians.
    float getHalfFieldOfView(int index) { return getView(index)->View.HalfFieldOfView; }
    // Descriptive name: half the angle the view being drawn sees, in radians.
    float getHalfFieldOfView() { return getCurrentView()->View.HalfFieldOfView; }
    // Descriptive name: the camera of a view.
    cBxCamera* getViewCamera(int index) { return getView(index)->Camera; }
    // Descriptive name: the camera of the view being drawn.
    cBxCamera* getViewCamera() { return getCurrentView()->Camera; }
    // Descriptive name: the matrix of a view; the same as getViewMatrix.
    t4Matrix* getRenderViewMatrix(int index) { return &getView(index)->View.Matrix; }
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
    bool isFocusRider(int id);
    // Descriptive name: makes the views with their cameras, one for each player of up to two.
    void createViews();
    // Descriptive name: deletes the views' cameras.
    void deleteViews();
    // Descriptive name: gives each view its own rider again.
    void resetViews();
    // Descriptive name: which view's rider leads, by score or by place.
    int getLeader();
    // Descriptive name: puts the view of the leading rider first.
    void showLeaderFirst();
    // Descriptive name: the last step of Init: the debug menu, the riders' and the world's start, and the replay to
    // play.
    void finishInit();
    // Descriptive name: updates the race for one step, or the pause menu when it is open.
    void update();
    // Descriptive name: whether the game stands still: paused, in the debug menu, in a replay that stops the riders or
    // by an overlay.
    bool isPaused();
    // Descriptive name: whether the game is paused or a menu is open.
    bool isPausedOrInMenu();
    // Descriptive name: sets how much of the race display is shown.
    void setHUDDetail(int value);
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

    // Descriptive names, but for those that SSX 3 has as well.
    /* 0x0C */ bool HasFocus; // whether the race runs: set by gainFocus, cleared when the next module takes over
    /* 0x10 */ int CourseIndex; // of the course in the list of the models' names
    /* 0x14 */ cAIWorld* AIWorld;
    /* 0x18 */ cPreAI* PreAI;
    /* 0x1C */ cAI* AI; // the riders and the state of the race
    /* 0x20 */ cPostAI* PostAI;
    /* 0x24 */ cSurfPropCache* SnowCache;
    /* 0x28 */ cWorldConf* WorldConf;
    /* 0x2C */ cCourseConf* CourseConf; // the entry of WorldConf for this course
    /* 0x30 */ cOverlapMan* OverlapMan;
    /* 0x34 */ cLessonMan* LessonMan; // 0 outside the lessons
    /* 0x38 */ cOverlayMan* OverlayMan;
    /* 0x3C */ cLensFXObjNode* LensFX;
    /* 0x40 */ cReplay* Replay; // 0 in the lessons
    /* 0x44 */ cVideoStreamMan* VideoStreamMan; // plays the movies on the course's screens
    /* 0x48 */ bool AIPaused; // stops the game (the debug menu's name)
    /* 0x4C */ bool OnlyUpdateCameras; // set by a camera script that stops everything else
    /* 0x50 */ int UpdatesSinceAudio; // the game steps since the sound was updated, 60 a second
    /* 0x54 */ bool IsLeaving; // set to end the race and go on to the next module
    /* 0x58 */ bool HasStartedNextLoad; // whether the loading screen after the race has been made
    /* 0x5C */ tRGB ClearColour; // the colour the screen is cleared to
    /* 0x68 */ int LeaderView; // the view that showLeaderFirst swapped with the first, 0 for none
    /* 0x6C */ int LastDrawTick; // the timer when the last frame was drawn
    /* 0x70 */ float FrameRate; // the smoothed number of frames drawn a second
    /* 0x74 */ bool IsSnowing;
    /* 0x78 */ float SnowDensity; // chosen at random for each race
    /* 0x7C */ char Unknown7C[4];
    /* 0x80 */ cParticleMan* ParticleMan;
    /* 0x84 */ cCamControl* CamControl;
    /* 0x88 */ char Unknown88[8];
    /* 0x90 */ tGameView Views[4];
    /* 0x290 */ int CurrentView; // the view being drawn
    /* 0x294 */ int UsualNumViews; // one for each player
    /* 0x298 */ int NumViews; // the views drawn now; a replay or the end of the race may use one alone
    /* 0x29C */ bool SideBySide; // whether two views are left and right, not one above the other
    /* 0x2A0 */ cDebugMenu* DebugMenu;
};

#endif /* MAIN_GAME_H */
