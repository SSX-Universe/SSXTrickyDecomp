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

// Descriptive name: Starts a fade with a colour and the times to fade in, hold and fade out.
void startFade(cTransitionMan* transitions, const tRGB& colour, float inTime, float holdTime, float outTime, int blendMode);

// Descriptive names, after the text each command shows (kCommandIcons): the commands at the bottom of a screen, one bit each.
enum tMenuCommandId {
    kCommand_Next = 0x1,
    kCommand_Select = 0x2,
    kCommand_PlayVideo = 0x4,
    kCommand_Previous = 0x8,
    kCommand_Yes = 0x10,
    kCommand_No = 0x20,
    kCommand_Continue = 0x40,
    kCommand_Retry = 0x80,
    kCommand_Cancel = 0x100,
    kCommand_Save = 0x200,
    kCommand_Load = 0x400,
    kCommand_Delete = 0x800,
    kCommand_Format = 0x1000,
    kCommand_Options = 0x2000,
    kCommand_Accept = 0x4000,
    kCommand_Tutorial = 0x8000,
};


#include "fe/fe3dwgroup.h"

#include "fe/fe3dwidgets.h"

// Descriptive name: How many frames the front end's tweens take.
extern const int kFrontEndTweenFrames;
// Descriptive name: The scale of the menus' text.
extern const float kMenuTextScale;

#endif /* FE_FE3DSTATE_H */
