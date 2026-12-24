#ifndef VISUALFX_TRANSITIONMAN_H
#define VISUALFX_TRANSITIONMAN_H

#include "math/vector.h"
#include "render/graphicstypes.h"

// One number of the TV picture's format during a transition (descriptive name).
struct tTransitionValue {
    // Descriptive name: sets the value to reach, and how far it is from a start.
    void set(float target, float start)
    {
        Target = target;
        Delta = target - start;
    }

    /* 0x0 */ float Target;
    /* 0x4 */ float Delta; // from the start to it
};

// Descriptive names: what cTransitionMan does with the screen, and how far a fade is.
enum tTransitionType {
    kTransition_Squeeze = 0, // makes the picture lower, for the scenes before and after a race
    kTransition_Restore = 1, // back to the picture the player has chosen
    kTransition_Fade = 2,
    kTransition_None = 4
};
enum tTransitionPhase {
    kTransitionPhase_In = 0,
    kTransitionPhase_Hold = 1,
    kTransitionPhase_Out = 2,
    kTransitionPhase_Done = 3
};

// The screen's transitions, one at a time: the lower picture of the scenes before and after a race, and the fades. Named after
// its allocation, "Transition Man"; the members' names are descriptive. Size 0x7C.
class cTransitionMan {
public:
    cTransitionMan();
    // The functions' names are descriptive. This one does the step of a frame.
    void update();
    void renderFade();
    // Starts the way from the squeezed picture back to the player's, which takes this many seconds.
    void startRestore(float time);
    // Sets the player's picture at its full height, if it is squeezed.
    void setFullHeight();
    // Sets the squeezed picture again.
    void applyDisplayFormat();
    // Stops a fade; a squeeze goes on.
    void stop();

    /* 0x00 */ int Active;
    /* 0x04 */ int Type; // tTransitionType
    /* 0x08 */ int Phase; // tTransitionPhase
    /* 0x0C */ float InTime; // these times are in seconds
    /* 0x10 */ float HoldTime;
    /* 0x14 */ float OutTime;
    /* 0x18 */ float Time; // since the phase began
    /* 0x1C */ tTVDisplayFormat OldFormat; // the player's
    /* 0x30 */ tTVDisplayFormat Format;    // the one that is set
    /* 0x44 */ tTransitionValue YOffset;
    /* 0x4C */ tTransitionValue YScale;
    /* 0x54 */ tTransitionValue XAspect;
    /* 0x5C */ tTransitionValue YAspect;
    /* 0x64 */ int Squeezed; // the picture isn't the player's
    /* 0x68 */ tRGB Colour;
    /* 0x74 */ float Alpha;
    /* 0x78 */ int BlendMode; // the fade's, eGMBlendMode
};

// Descriptive name: starts to squeeze the picture, which takes this many seconds.
void startSqueeze(cTransitionMan* transitions, float time);
// Descriptive name: starts a fade to a colour, unless a transition runs.
void startFade(cTransitionMan* transitions, const tRGB& colour, float inTime, float holdTime, float outTime, int blendMode);

#endif /* VISUALFX_TRANSITIONMAN_H */
