#ifndef UI_OVERLAYMAN_CALLEES_H
#define UI_OVERLAYMAN_CALLEES_H

// Unnamed functions of the game's own code that the overlays call (the text helpers work on the 16-bit
// strings of the locale tables).
#include "main/raceprogress.h"
#include "util/bxustr.h"
#include "ai/trickname.h"
#include "bx/appman.h"
#include "main/gamedata.h"
#include "render/bxps2tex.h"
#include "reallocale.h"

class cScreenOverlay;
class cGameData;
class cLessonMan;
class cGame;
class cBXAudio;

// Speech of the results and selection screens (sound/ssxSpeech).

// Descriptive name: how much of the race display is shown, in the order of the pause menu.
enum tHUDDetail { HUD_DETAIL_HIGH, HUD_DETAIL_MEDIUM, HUD_DETAIL_LOW };
// Descriptive name: returns the tHUDDetail.
int getHUDDetail(cGame* game);
// Descriptive name: Draws a number with the digit pictures.
float drawNumber(cScreenOverlay* overlay, int value, int flags, float x, float y, float scale, float drop);
// Descriptive name: draws a text in lines of at most a width, broken at the spaces and centred on x.
void drawWrappedText(const char* text, float x, float y, float width, float scale, const tARGB& colour, int flags);
class cFont;
class t4Vector;

// Descriptive name: copies a 16-bit text and returns dest.
unsigned short* copyText(unsigned short* dest, const unsigned short* src);
// Descriptive name: appText. The text of a string id from the application's table.
inline const unsigned short* appText(int id)
{
    return LOCALE_getstr(cAppMan::TheAppMan->TextTable, id);
}
// Descriptive name: sprintf with a 16-bit text and a 16-bit format.
void formatText(unsigned short* out, const unsigned short* format, ...);
void usprintf(unsigned short* out, const char* format, ...); // the same with a plain-char format

#endif /* UI_OVERLAYMAN_CALLEES_H */
