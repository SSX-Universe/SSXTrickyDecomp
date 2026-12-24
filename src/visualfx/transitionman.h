#ifndef VISUALFX_TRANSITIONMAN_H
#define VISUALFX_TRANSITIONMAN_H

#include "math/vector.h"
#include "render/graphicstypes.h"

// One number of the TV picture's format during a transition (descriptive name).
struct tTransitionValue {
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

// The screen's transitions, which the application keeps at 0x72C: its allocation is tagged "Transition Man" (SSX 3 has a
// cTransitionMan, built differently). The members' names are descriptive. Size 0x7C.
class cTransitionMan {
public:
    cTransitionMan();
    // Descriptive name: Advances the screen fade and the squeeze.
    void update(); // the step of a frame
    // Descriptive name: Draws the screen fade.
    void renderFade(); // draws the fade
    // Descriptive name: starts to bring the squeezed picture back to the player's display format.
    void startRestore(float value); // starts the way back to the player's picture, which takes this long
    // Descriptive name: shows the squeezed picture at its full height.
    void setFullHeight();
    // Descriptive name: Sets the squeezed display format while the squeeze is on.
    void applyDisplayFormat();
    // Descriptive name: Stops the screen fade.
    void stop(); // stops a fade

    /* 0x00 */ int Active;
    /* 0x04 */ int Type; // tTransitionType
    /* 0x08 */ int Phase; // tTransitionPhase
    /* 0x0C */ float InTime;
    /* 0x10 */ float HoldTime;
    /* 0x14 */ float OutTime;
    /* 0x18 */ float Time;
    /* 0x1C */ tTVDisplayFormat OldFormat; // the player's
    /* 0x30 */ tTVDisplayFormat Format;    // the one that is set
    /* 0x44 */ tTransitionValue YOffset;
    /* 0x4C */ tTransitionValue YScale;
    /* 0x54 */ tTransitionValue XAspect;
    /* 0x5C */ tTransitionValue YAspect;
    /* 0x64 */ int Squeezed; // the picture isn't the player's
    /* 0x68 */ tRGB Colour;
    /* 0x74 */ float Alpha;
    /* 0x78 */ int BlendMode; // descriptive name: the fade's, eGMBlendMode
};

// Squeezes the picture; it takes this long.
// Descriptive name: Starts to squeeze the picture on the screen.
void startSqueeze(cTransitionMan* obj, float value);

#endif /* VISUALFX_TRANSITIONMAN_H */
