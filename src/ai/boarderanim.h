// Descriptive file name. The sequences that move a rider, apart from ai/ai.h because ai/boarder.h needs them: retail has files
// that see the rider but not the AI manager (main/gamedatarecords, by the type names in its .rodata).
#ifndef AI_BOARDERANIM_H
#define AI_BOARDERANIM_H

#include "math/eamath.h"
#include "math/vector.h"
#include "ai/skelsequence.h"

class cBoarder;
class cBoarderSequence;
class cBxReplayFrame;

// What a rider holds at 0x46C0 (unnamed); setupAnimation walks its world at 0x24. The rider's constructor builds
// the next object at 0x4838, so it is at most 0x178 bytes.
class cAIUnknown46C0 {
public:
    cAIUnknown46C0();
    void setGraftingMask(unsigned int mask) { GraftingMask = mask; } // descriptive name
    void setFrameRateFactor(float factor) { FrameRateFactor = factor; } // SSX 3's name
    void setHeadingOffset(float angle) { HeadingOffset = minradian(angle); } // SSX 3's name
    // Descriptive name. In line in cRailSlideControl::gainFocus and function 0x107730, which take the address first.
    void setUnknown014(bool value) { Unknown014 = value; }
    void clearGraftingMask() { GraftingMask = 0xFFFFFFFF; } // SSX 3's name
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
    // Descriptive name: mixes the animations for turning, braking and riding switch.
    void updateTurn(cBoarderSequence* sequence, float delta);
    // Descriptive name: mixes the animations for riding forwards and switch.
    void updateSwitch(cBoarderSequence* sequence, float delta);
    void func_00161300(cBoarderSequence* sequence);
    // Descriptive name: mixes the animations for leaning to a side, forwards and switch.
    void updateLean(cBoarderSequence* sequence, float delta);
    // Descriptive name: moves the animation for a switch in the air to where the rider's switch is.
    void updateAirSwitch(cBoarderSequence* sequence);
    // Descriptive name: mixes the four air animations by the direction the rider pushes in.
    void updateAirTurn(cBoarderSequence* sequence);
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
    /* 0x018 */ float FrameRateFactor;
    /* 0x01C */ unsigned int GraftingMask; // SSX 3's GraftingMask
    /* 0x020 */ float HeadingOffset;
    /* 0x024 */ cBoarder* Rider; // the rider
    /* 0x028 */ tSkelSequenceList Layers[3];
};

// Which of the tables below has a sequence's animation. Descriptive names. An enum, as the order of the stores in
// initAnimMap needs a type of its own (99.2% with an int).
enum tRiderSequenceKind {
    KIND_BOARD = 0,  // gBoardSequenceAnims
    KIND_RIDER = 1,  // gRiderSequenceAnims
    KIND_SINGLE = 2, // gSequenceAnims
    KIND_RANDOM = 3, // gSequenceVariants
    KIND_NONE = 4,   // not filled in yet
};

// How a rider sequence is played; the numbers of the sequences are the index. Descriptive name.
struct tRiderSequenceInfo {
    /* 0x00 */ int Unknown00; // what kind of sequence it is (getCurrentAnimCategory)
    /* 0x04 */ tRiderSequenceKind Kind; // descriptive name
    /* 0x08 */ int UpdateType;
    /* 0x0C */ int EndType; // descriptive name: what follows when it has ended
    /* 0x10 */ int Layer;
    /* 0x14 */ int Unknown14; // frames to fade in over
    /* 0x18 */ int Unknown18;
};
// Descriptive name: The kind and data of each rider animation sequence.
extern tRiderSequenceInfo gRiderSequenceInfo[];

// The variants of a sequence of kind 3, one of which is picked at random. Descriptive name. mapAIDToGAD loads both halves with one
// lw, which takes an int's alignment; initAnimMap counts as with a short.
struct tRiderSequenceVariants {
    /* 0x0 */ int First : 16;
    /* 0x2 */ short Count;
};

// Descriptive name: The animation of each sequence, for each kind of board.
extern int gBoardSequenceAnims[767][3];                  // kind 0: the animation for each value of cBoarder's 0x420
// Descriptive name: The animation of each rider, by sequence.
extern int gRiderSequenceAnims[767][12];                 // kind 1: the animation for each rider
// Descriptive name: The animation of each sequence that has only one.
extern int gSequenceAnims[767];                     // kind 2: the animation
// Descriptive name: The variants of each sequence that has several.
extern tRiderSequenceVariants gSequenceVariants[767];  // kind 3: its variants in gVariantAnims
// Descriptive name: The animation of each variant, for each kind of board.
extern int gVariantAnims[49][3];                   // like gBoardSequenceAnims, for each variant

int mapAIDToGAD(int id, cBoarder* rider); // the animation of a sequence for a rider
// Descriptive name: fills the tables that say which animation plays for each animation id.
void initAnimMap();                       // fills the tables

#endif /* AI_BOARDERANIM_H */
