#ifndef FE_FE3DSTATE_H
#define FE_FE3DSTATE_H

#include "ui/uidef.h"
#include "ui/uilistops.h"
#include "fe/fe3dwidget.h"

class cFont;
class cFE3DState;
class cFE3DMenu;
class cAIUnknown72C;
struct tRGB;
class tFE3DUnknown74;

// Starts a fade of the screen to a colour (0x001FF648; the three floats are its times).
// Descriptive name: Starts a fade with a colour and the times to fade in, hold and fade out.
void startFade(cAIUnknown72C* obj, const tRGB& colour, float a, float b, float c, int value);

// The message record the front end builds and hands to slot 28 of a widget (fe/fe3dscene.h: word 0 is the type, 0x3C a flag, 0x40 a value).
extern tFE3DUnknown74 D_00347E10;

// The front end's 3D classes: the state base class every menu screen derives from, and the widget classes the
// screens build. There is no counterpart in SSX 3 (its front end is the 2D cUIState/cFEState set), so the member
// and virtual names are placeholders; the class names, bases and slot counts come from the RTTI.

#include "fe/fe3dwgroup.h"

#include "fe/fe3dwentry.h"

#endif /* FE_FE3DSTATE_H */
