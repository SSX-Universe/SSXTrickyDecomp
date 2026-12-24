#ifndef FE_FE3DSTATE_H
#define FE_FE3DSTATE_H

#include "ui/uidef.h"
#include "ui/uilistops.h"
#include "fe/fe3dwidget.h"

class cFont;
class cFE3DState;
class cFE3DMenu;
class cTransitionMan;
struct tRGB;

// Starts a fade of the screen to a colour (0x001FF648; the three floats are its times).
// Descriptive name: Starts a fade with a colour and the times to fade in, hold and fade out.
void startFade(cTransitionMan* obj, const tRGB& colour, float a, float b, float c, int value);

// The front end's 3D classes: the state base class every menu screen derives from, and the widget classes the
// screens build. There is no counterpart in SSX 3 (its front end is the 2D cUIState/cFEState set), so the member
// and virtual names are placeholders; the class names, bases and slot counts come from the RTTI.

#include "fe/fe3dwgroup.h"

#include "fe/fe3dwidgets.h"

// Descriptive name: How many frames the front end's tweens take.
extern const int kFrontEndTweenFrames;
// Descriptive name: The scale of the menus' text.
extern const float kMenuTextScale;

#endif /* FE_FE3DSTATE_H */
