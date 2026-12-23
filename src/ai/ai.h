#ifndef AI_AI_H
#define AI_AI_H

// The inline constructors have out-of-line copies in ai/aistate and _Unknown/tu_00114C00.
#pragma interface

#include "math/vector.h"
#include "ai/animbank.h"
#include "path/pathsys.h"
#include "ai/skelsequence.h"
#include "math/eamath.h"
#include "math/matrix.h"
#include "object/broadphasebox.h"

class cDebugMenu;
class cPlayerShadow;
struct tARGB;
class cPS2GraphicsMan;
union tComputerInput;
struct tAIUnknownWipeOut;
struct tCharModel;

// The AI manager and its state handlers. Only what decompiled code uses is declared; the members and layouts
// are Tricky's (older than SSX 3's: states 1-11, the node header of a cBxObjNode in front).

#include "bx/bxobjnode.h"
#include "bx/appman.h"
#include "main/gamedata.h"
#include "ui/overlayman.h"
#include "_Unknown/tu_00201B50.h"
#include "_Unknown/tu_00203E98.h"
#include "_Unknown/tu_001FECC8.h"
#include "ai/boarderstate.h"
#include "ai/trickname.h"
#include "ai/aistatehandler.h"
#include "ai/riderscore.h"
#include "_Unknown/tu_00168720.h"
#include "intersect/worldboarder.h"

class cAI;
class cPostAI;
class cPreAI;
class cVideoStreamMan;
class cParticleMan;
class cLessonMan;
class cAIWorld;
class cComputer;
class cPlayer;
class cInput;
union tComputerInput; // defined in ai/boarderstate.h or ai/computer.cpp
class cUnknownTextTable;
class tSequenceAnim;

// The names of Tricky's AI states, taken from the strings forceAIState stores.
enum tAIState {
    AIS_Null = 0,
    AIS_PreRace = 1,
    AIS_StartRace = 2,
    AIS_Countdown = 3,
    AIS_Race = 4,
    AIS_EndRace = 5,
    AIS_LoadLesson = 6,
    AIS_PreLesson = 7,
    AIS_RestartLesson = 8,
    AIS_SelectLesson = 9,
    AIS_EndLesson = 10,
    AIS_ReplayEndRace = 11
};

// What the application global holds at 0x730 (unnamed): the running game. Only the pointers the AI follows.
class cBoarder;
class tAIUnknownEntry;
#include "replay/replay.h"

class cBxCamera; // camera/camera.h
class cBoarderHandler;

// One of the skeletons the rider's sequences move (unnamed): it takes up to ten animations at a time.
class cAIUnknown7C0 {
public:
    // Descriptive name. By value: cSpinControl::loseFocus makes a copy before it takes the height.
    t3Vector getUnknown108() const { return Unknown108[0]; }

    // Descriptive name: Clears the joints' angles.
    void clearJointAngles();
    cAIUnknown7C0() : Unknown380(1.0f), Unknown384(-1), Unknown390(0) {}
    // Descriptive name: Removes all animations from the blend.
    void reset();
    // Descriptive name: Adds an animation with its weight to the blend.
    void addAnim(tSequenceAnim* anim, float frame, float weight, float value, bool isMirrored, int count);
    void func_00202990();
    void func_002029D8();
    void func_00202B00();
    // Descriptive name.
    int getNumJoints() { return Unknown388 ? Unknown38C : 0; }
    t3Vector getMiddle() const { return Unknown108[0]; } // descriptive name

    /* 0x000 */ t3Vector Unknown000[22]; // the joints' angles
    /* 0x108 */ t3Vector Unknown108[22]; // the joints' positions; the first is the middle of the rider's turns
    /* 0x210 */ float Unknown210[30];    // the morph targets' weights
    /* 0x288 */ int Unknown288;          // set once the weights are filled
    /* 0x28C */ int Unknown28C; // the count of the animations
    /* 0x290 */ tSequenceAnim* Unknown290[10];
    /* 0x2B8 */ float Unknown2B8[10];
    /* 0x2E0 */ float Unknown2E0[10];
    /* 0x308 */ float Unknown308[10];
    /* 0x330 */ bool Unknown330[10];
    /* 0x358 */ int Unknown358[10];
    /* 0x380 */ float Unknown380;
    /* 0x384 */ int Unknown384; // which of an animation's children it takes (tSequenceFrames's Unknown08)
    /* 0x388 */ tAnimJoint* Unknown388; // the joints; 0 for a skeleton with weights only
    /* 0x38C */ int Unknown38C;         // how many joints or weights there are
    /* 0x390 */ int Unknown390; // the number of its first joint's bit in cAIUnknown46C0's Unknown01C
};

// What the rider keeps at 0x79C: a pair of timers first (0x3F24 bytes, up to the next member).
class cAIUnknown79C {
public:
    cAIUnknown79C();
    ~cAIUnknown79C();
    void func_00123060(int first, int second);
    void func_002070A8();
    // Descriptive name: Draws the model's shadow with the player's shadow projection.
    void renderShadow(cPlayerShadow* shadow, const tARGB& colour, const tARGB& colour2);
    // Descriptive name: Poses the bones of the board part.
    void poseBoard(t4Matrix* matrix);
    // Descriptive name: Poses the bones of the body part.
    void poseBody(t4Matrix* matrix);
    // Descriptive name: Poses the bones of the body part with two limbs solved to reach two points.
    void poseBodyWithIK(t4Matrix* matrix, const t4Vector* first, const t4Vector* second);
    // Descriptive name: Works out the matrix of a hot spot on a part.
    t4Vector transformHotSpot(int part, int index, t4Matrix* matrices);
    // Descriptive name: Blends the bone matrices of a model and draws it.
    void render(int index);
    void func_00207E50(int index);
    void func_00208010(int index);
    // Descriptive name: Gives the other parts the bone matrices of the parts they hang on.
    void copyBones();
    // Descriptive name. cFE3DCharacter's func_002663F8 needs it for the order of the address (w11).
    // Descriptive name. Retail has it in line in cAIUnknown46C0::setupAnimation: with the member read in place that is 93.9%.
    int getNumSkeletons() const { return Unknown20; }
    cAIUnknown7C0* getSkeleton(int index) { return &Unknown24[index]; }
    // Descriptive name. In line six times in func_00127D08 and about 50 times in the controls at 0x1000B8-0x108378: the bit of one
    // of the skeleton's bones in cAIUnknown46C0's Unknown01C.
    int getMask(int index, int bit) const
    {
        if (index < 0) {
            return 0;
        }
        return 1 << ((Unknown24 + index)->Unknown390 + bit);
    }
    // Descriptive name. In line in functions 0x116AB8 and 0x2021F8, which read it through a pointer to this object.
    int isLoaded() const { return Unknown3F14; }
    void func_00207198(t4Matrix* matrices, float value);
    // Descriptive name: Allocates this many character models from the first pool.
    void allocModels(int count); // makes that many models
    // Descriptive name: Sets the scale of the skeleton and of every model.
    void setScale(float value);
    // Descriptive name: Adds the texture names of every model to the texture list.
    void addTextureNames(cAIUnknown4838* textures);
    // Descriptive name: Finds the texture ids of every model.
    void resolveTextures(cAIUnknown4838* textures);
    // Descriptive names: the rider loader has both inlined (without them its code differs).
    tCharModel* getModels() { return Unknown3F18; }
    void setLoaded(int loaded) { Unknown3F14 = loaded; }
    t4Matrix* getBoneMatrices() { return Unknown3D80; }
    cAIUnknown7C0* getSkeletons() { return Unknown24; }

    /* 0x00 */ cAIUnknown79CTimer First;
    /* 0x10 */ cAIUnknown79CTimer Second;
    /* 0x0020 */ int Unknown20; // the count of Unknown24
    /* 0x0024 */ cAIUnknown7C0 Unknown24[17];
    /* 0x3CF8 */ cUnknown205018* Unknown3CF8[17]; // the parts by their ID, 0 for the ones he doesn't have
    /* 0x3D3C */ int Unknown3D3C[17]; // which of Unknown24 each part is posed with, by its ID, -1 for none
    /* 0x3D80 */ t4Matrix* Unknown3D80; // the bones' matrices
    /* 0x3D84 */ char Unknown3D84[0x190];
    /* 0x3F14 */ int Unknown3F14;
    /* 0x3F18 */ tCharModel* Unknown3F18; // the models, most detailed first
    /* 0x3F1C */ int Unknown3F1C;         // how many there are
    /* 0x3F20 */ tCharModel* Unknown3F20; // the shadow's
};
// What a rider holds at 0x46C0 (unnamed); setupAnimation walks its world at 0x24. The rider's constructor builds
// the next object at 0x4838, so it is at most 0x178 bytes.
class cAIUnknown46C0 {
public:
    cAIUnknown46C0();
    void setGraftingMask(unsigned int mask) { Unknown01C = mask; } // descriptive name
    void setFrameRateFactor(float factor) { Unknown018 = factor; } // SSX 3's name
    void setHeadingOffset(float angle) { Unknown020 = minradian(angle); } // SSX 3's name
    // Descriptive name. In line in cRailSlideControl::gainFocus and function 0x107730, which take the address first.
    void setUnknown014(bool value) { Unknown014 = value; }
    void clearGraftingMask() { Unknown01C = 0xFFFFFFFF; } // SSX 3's name
    void setupAnimation();
    void reset();
    void expireAnimation();
    void checkForSoundEvents(cBoarderSequence* sequence);
    void updateAnimation(float value);
    void updateRule(cBoarderSequence* sequence, float delta);
    void writeToReplayFrame(cBxReplayFrame* frame);
    void readFromReplayFrame(cBxReplayFrame* frame);
    float getCurrentAnimFramePercent(int arg);

    void func_0015F020();
    int getCurrentAnimCategory(int layer);
    void changeHeadingOffset(float delta);
    void changeIsFlipped(bool value);
    // Descriptive name: ends every sequence whose animation is of this kind.
    void stopKind(int kind);
    void func_0015F050();
    // Descriptive name: sets a sequence up for an animation id and adds it to its layer.
    int startSequence(cBoarderSequence* sequence, tSkelSequenceList* list, int id, int offset, int start);
    void expireRule(cBoarderSequence* sequence);
    // Descriptive name: where the current animation of a layer starts, scaled to the rider.
    t4Vector getCurrentAnimPosition(int layer);
    // Descriptive name: the first mark of an animation, -1 if it has none.
    int getAnimMark(int id);
    // Descriptive name: sets the first mark of an animation.
    void setAnimMark(int id, int mark);
    int play(int id, int arg, int frames);
    int getCurrentAnimID(int layer);
    // Descriptive name: when a mark of the layer's current animation comes, as a share of its length.
    float getCurrentAnimMarkTime(int mark, int layer);
    // Descriptive name: how many seconds the layer's current animation lasts.
    float getCurrentAnimDuration(int layer);
    int isCurrentAnimEndFlag(int layer);
    // Descriptive name: whether the layer's current animation has passed a mark.
    int isCurrentAnimEventSet(int bit, int layer);
    // Descriptive name: whether the layer's current animation passed a mark in this frame.
    int isCurrentAnimEventJustSet(int bit, int layer);
    void onUpdateFWD(cBoarderSequence* sequence, float delta);
    // Descriptive name: moves the animation on by the time.
    void updatePlain(cBoarderSequence* sequence, float delta);
    void onUpdateHOLD_LAST(cBoarderSequence* sequence, float delta);
    void onUpdateCYCLE(cBoarderSequence* sequence, float delta);
    void func_00160680(cBoarderSequence* sequence, float delta);
    void func_001605A0(cBoarderSequence* sequence, float delta);
    void func_00161300(cBoarderSequence* sequence);
    void func_00161118(cBoarderSequence* sequence, float delta);
    void func_00160140(cBoarderSequence* sequence);
    void func_001601D0(cBoarderSequence* sequence);
    void func_00160B20(cBoarderSequence* sequence);
    void onUpdateASYNC_GATEROCK(cBoarderSequence* sequence);
    int func_00161360(cBoarderSequence* sequence);
    int func_001613A0(cBoarderSequence* sequence);
    int func_00161400(cBoarderSequence* sequence);
    int func_00161528(cBoarderSequence* sequence);
    int func_00161568(cBoarderSequence* sequence);
    int func_001615A8(cBoarderSequence* sequence);
    int func_001615E8(cBoarderSequence* sequence);
    int onExpireNOP(cBoarderSequence* sequence, int id);

    /* 0x000 */ int StateSize;
    /* 0x004 */ int StateMarker;
    /* 0x008 */ int SequenceIds[3];
    /* 0x014 */ bool Unknown014;
    /* 0x018 */ float Unknown018;
    /* 0x01C */ unsigned int Unknown01C; // SSX 3's GraftingMask
    /* 0x020 */ float Unknown020;
    /* 0x024 */ cBoarder* Unknown24; // the rider
    /* 0x028 */ tSkelSequenceList Layers[3];
};
#include "ai/boarder.h"
#include "ai/boarderhandler.h"

#include "main/game.h"

// Unnamed functions of the game's own code the AI calls.
// Descriptive name: divides the screen between the views.
void divideScreen(cGame* game);
// Descriptive name: goes back to the usual number of views and divides the screen again.
void restoreViews(cGame* game);
// Descriptive name: forgets the rider's sprays, trails and streamers.
void resetHandlerEffects(cBoarderHandler* object);
// Descriptive name: the camera of a view, 0 if there is no such view.
cBxCamera* getCamera(int id);
void func_00180B58(cGame* game);

// Unnamed globals the AI code reads.
void debug_printf(const char* format, ...); // the game's own printf
extern tRaceLoadList D_0032EDC0;
extern int D_0032E5EC;
// A record of the table at 0x332F28 (0x1C bytes).
class tAIUnknownRecord {
public:
    /* 0x00 */ int Unknown00; // the id cAIUnknown64 finds the model by
    /* 0x04 */ const char* Unknown04; // the name the venue screen shows
    /* 0x08 */ const char* Unknown08;
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ const char* Unknown10; // a string read by setTitleString
    /* 0x14 */ const char* Unknown14; // the model's file name
    /* 0x18 */ int Unknown18;
};
// Descriptive name: One record per venue, indexed by tVenue.
extern tAIUnknownRecord gVenueRecords[];
// Descriptive name: keeps how each rider feels about the player at the end of a race.
void keepRelations(tAIUnknown320C* out, int count, tAIUnknownEntry* entries);

// The state block the replay saves (RTTI base of cAI): 0x18 bytes, 0x0C into the cAI (size 0x18 and
// marker 0xDEADBEF1 when written).
class cAIState : public cReplayRecordHeader {
public:
    /* 0x08 */ float Unknown08;
    /* 0x0C */ int Tick;
    /* 0x10 */ tAIState CurrentAIState;
    /* 0x14 */ tAIState PreviousAIState; // the state whose handler was last entered
};


#include "ai/aimanager.h"

#endif /* AI_AI_H */
