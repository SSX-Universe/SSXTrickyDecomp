// Descriptive file name. The sequences that move a rider, apart from ai/ai.h because ai/boarder.h needs them: retail has files
// that see the rider but not the AI manager (main/gamedatarecords, by the type names in its .rodata).
#ifndef AI_BOARDERANIM_H
#define AI_BOARDERANIM_H

#include "math/eamath.h"
#include "math/vector.h"
#include "ai/skelsequencelist.h"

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

// The rider's animation sequences: the number play is called with. The type's name and the prefix are SSX 3's; the names are
// those of the animations the game plays for each (kAnimationNames by the tables initAnimMap fills), without the letters
// that say which board they are for. TS and HS are toe and heel side, FS and BS front and back side, T a grab, TW its tweak
// and UT an uber trick. 1 to 507 are scenes that are only reached by calculation: one for each rider and track, then the
// gate, fight, losing, winning, credits and continue scenes.
enum tAIAnimID {
    kAID_SG_FREERIDEAMBIENT = 0,
    kAID_G_GATESTART = 508, kAID_G_GATE2BASE, kAID_SG_FREERIDEGU, kAID_RL_BASECYCLEFAST, kAID_R_SWITCH,
    kAID_R_UNSWITCH, kAID_R_FAKIECRUISE, kAID_R_SWITCH180HS, kAID_R_SWITCH180TS, kAID_R_PUSHTS, kAID_R_ELBOWHS,
    kAID_R_COMBATFWD, kAID_R_COMBATBWD, kAID_R_BOBBLESM, kAID_R_BOBBLEM, kAID_R_BOBBLEL, kAID_L_ARMS, kAID_L_TS,
    kAID_L_HS, kAID_R_HEADCHECKTS, kAID_R_HEADCHECKHS, kAID_RT_AITAUNT, kAID_RT_TAUNTTS, kAID_RT_TAUNTHS,
    kAID_RR_POS, kAID_RR_NEG, kAID_A_LANDBOBBLE, kAID_J_PWDFWD, kAID_J_TAKEOFF, kAID_J_TAKEOFFFLIPBWD,
    kAID_J_TAKEOFFFLIPFWD, kAID_J_TAKEOFFMISTYBS, kAID_J_TAKEOFFMISTYFS, kAID_J_TAKEOFFRODEOBS,
    kAID_J_TAKEOFFRODEOFS, kAID_J_TAKEOFFSPINBS, kAID_J_TAKEOFFSPINFS, kAID_J_2GO, kAID_AA_BWD, kAID_J_AIRT2S,
    kAID_A_FALLRECOVER, kAID_A_FAKIETOAIR, kAID_A_INTOFLIPBWD, kAID_A_INTOFLIPFWD, kAID_A_INTOMISTYBS,
    kAID_A_INTOMISTYFS, kAID_A_INTORODEOBS, kAID_A_INTORODEOFS, kAID_A_INTOSPINBS, kAID_A_INTOSPINFS,
    kAID_A_FLIPCYCLEBWD, kAID_A_FLIPCYCLEFWD, kAID_A_MISTYCYCLEBS, kAID_A_MISTYCYCLEFS, kAID_A_RODEOCYCLEBS,
    kAID_A_RODEOCYCLEFS, kAID_A_SPINCYCLEBS, kAID_A_SPINCYCLEFS, kAID_A_OUTOFFLIPBWD, kAID_A_OUTOFFLIPFWD,
    kAID_A_OUTOFMISTYBS, kAID_A_OUTOFMISTYFS, kAID_A_OUTOFRODEOBS, kAID_A_OUTOFRODEOFS, kAID_A_OUTOFSPINBS,
    kAID_A_OUTOFSPINFS, kAID_L_ATOMIC, kAID_L_ATOMICBWD, kAID_L_FAKIE, kAID_L_NORMAL, kAID_L_TAIL, kAID_L_TAILBWD,
    kAID_B_BWD, kAID_B_FWD, kAID_B_HS, kAID_B_TS, kAID_B_HS2, kAID_B_TS2, kAID_CT_ROLLBWD2BASE, kAID_GU_FROMBUTTFWD,
    kAID_GU_FROMBUTTRIGHT, kAID_GU_FROMFACEBWD, kAID_GU_FROMFACEFWD, kAID_GU_FROMFACERIGHT, kAID_CT_CRUNCH2BASE,
    kAID_CT_STRETCH2BASE, kAID_GU_FROMBUTTRIGHT2FAKIE, kAID_GU_FROMFACERIGHT2FAKIE, kAID_RS_CYCLEBASE, kAID_RS_FAKIE,
    kAID_RS_FSANTIC, kAID_RS_BSANTIC, kAID_RSR_REG2FS, kAID_RSR_FAKIE2FS, kAID_RSR_REG2BS, kAID_RSR_FAKIE2BS,
    kAID_RSR_FS2REG, kAID_RSR_FS2FAKIE, kAID_RSR_BS2REG, kAID_RSR_BS2FAKIE, kAID_RSJ_BSTAKEOFF, kAID_RSJ_FSTAKEOFF,
    kAID_RSJ_TOFSROT, kAID_RSJ_TOBSROT, kAID_RSJ_TOFLIPFWD, kAID_RSJ_TOFLIPBWD, kAID_RSJ_FS_TOFLIPFWD,
    kAID_RSJ_FS_TOFLIPBWD, kAID_RSJ_FS_TOFSROT, kAID_RSJ_FS_TOBSROT, kAID_RSJ_BS_TOFLIPFWD, kAID_RSJ_BS_TOFLIPBWD,
    kAID_RSJ_BS_TOFSROT, kAID_RSJ_BS_TOBSROT, kAID_RSA_INTOFSAIR, kAID_RSA_INTOBSAIR, kAID_RSA_FS_INTOFSROT,
    kAID_RSA_FS_INTOBSROT, kAID_RSA_FS_INTOFLIPFWD, kAID_RSA_FS_INTOFLIPBWD, kAID_RSA_BS_INTOFSROT,
    kAID_RSA_BS_INTOBSROT, kAID_RSA_BS_INTOFLIPFWD, kAID_RSA_BS_INTOFLIPBWD, kAID_T_CANADIAN, kAID_T_CHICKENSALAD,
    kAID_T_CRAIL, kAID_T_CROSS, kAID_T_FLYINGSQUIRREL, kAID_T_IGUANA, kAID_T_INDY, kAID_T_JAPAN, kAID_T_LEIN,
    kAID_T_MELANCHOLY, kAID_T_METHOD, kAID_T_MUTE, kAID_T_NOSEGRAB, kAID_T_NUCLEAR, kAID_T_ROASTBEEF, kAID_T_ROCKET,
    kAID_T_SEATBELTAIR, kAID_T_SKUNK, kAID_T_SLOBAIR, kAID_T_SPAGHETTI, kAID_T_STALEFISH, kAID_T_STALEMASKY,
    kAID_T_STIFFY, kAID_T_SWISSCHEESE, kAID_T_TAILGRAB, kAID_T_EXPERIMENT, kAID_TW_CANADIAN, kAID_TW_CHICKENSALAD,
    kAID_TW_CRAIL, kAID_TW_CROSS, kAID_TW_FLYINGSQUIRREL, kAID_TW_IGUANA, kAID_TW_INDY, kAID_TW_JAPAN, kAID_TW_LEIN,
    kAID_TW_MELANCHOLY, kAID_TW_METHOD, kAID_TW_MUTE, kAID_TW_NOSEGRAB, kAID_TW_NUCLEAR, kAID_TW_ROASTBEEF,
    kAID_TW_ROCKET, kAID_TW_SEATBELTAIR, kAID_TW_SKUNK, kAID_TW_SLOBAIR, kAID_TW_SPAGHETTI, kAID_TW_STALEFISH,
    kAID_TW_STALEMASKY, kAID_TW_STIFFY, kAID_TW_SWISSCHEESE, kAID_TW_TAILGRAB, kAID_TW_EXPERIMENT, kAID_frUT_MTINDY,
    kAID_frUT_MTMETHOD, kAID_frUT_MTMUTE, kAID_frUT_MTSTALEFISH, kAID_frUT_SKINDY, kAID_frUT_SKMETHOD,
    kAID_frUT_SKMUTE, kAID_frUT_SKSTALEFISH, kAID_frUT_OTINDY, kAID_frUT_OTMETHOD, kAID_frUT_OTMUTE,
    kAID_frUT_OTSTALEFISH, kAID_bxUT_MTINDY, kAID_bxUT_MTMETHOD, kAID_bxUT_MTMUTE, kAID_bxUT_MTSTALEFISH,
    kAID_bxUT_SKINDY, kAID_bxUT_SKMETHOD, kAID_bxUT_SKMUTE, kAID_bxUT_SKSTALEFISH, kAID_bxUT_OTINDY,
    kAID_bxUT_OTMETHOD, kAID_bxUT_OTMUTE, kAID_bxUT_OTSTALEFISH, kAID_exUT_MTINDY, kAID_exUT_MTMETHOD,
    kAID_exUT_MTMUTE, kAID_exUT_MTSTALEFISH, kAID_exUT_SKINDY, kAID_exUT_SKMETHOD, kAID_exUT_SKMUTE,
    kAID_exUT_SKSTALEFISH, kAID_exUT_OTINDY, kAID_exUT_OTMETHOD, kAID_exUT_OTMUTE, kAID_exUT_OTSTALEFISH,
    kAID_frUT_SIGEDD, kAID_frUT_SIGKAO, kAID_bxUT_SIGLUT, kAID_frUT_SIGMAC, kAID_bxUT_SIGMOB, kAID_bxUT_SIGZOE,
    kAID_frUT_SIGJP, kAID_bxUT_SIGELI, kAID_bxUT_SIGPSY, kAID_frUT_SIGSEE, kAID_exUT_SIGBRO, kAID_exUT_SIGMAR,
    kAID_CC_BUTTSLIDE, kAID_CC_FACESLIDE, kAID_F_FALLINGCYCLE, kAID_CC_CRUNCHCYCLE, kAID_CT_CRUNCH2STRETCH,
    kAID_CI_BUTT, kAID_CI_FACE, kAID_CI_FEET, kAID_CI_HEAD, kAID_CI_LEFT, kAID_CI_RIGHT, kAID_B_CRUISE2CRASH,
    kAID_I_BUTT, kAID_I_FACE, kAID_I_FEET, kAID_I_HEAD, kAID_I_LEFT, kAID_I_RIGHT, kAID_R_CRUISE2FINISH,
    kAID_FL_FINISHCYCLE,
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


int mapAIDToGAD(int id, cBoarder* rider); // the animation of a sequence for a rider
// Descriptive name: fills the tables that say which animation plays for each animation id.
void initAnimMap();                       // fills the tables

#endif /* AI_BOARDERANIM_H */
