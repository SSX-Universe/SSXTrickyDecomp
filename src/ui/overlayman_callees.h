#ifndef UI_OVERLAYMAN_CALLEES_H
#define UI_OVERLAYMAN_CALLEES_H

// Unnamed functions of the game's own code that the overlays call (the text helpers work on the 16-bit
// strings of the locale tables).
#include "_Unknown/tu_0016B9A0.h"
#include "util/bxustr.h"
#include "ai/trickname.h"
#include "bx/appman.h"
#include "main/gamedata.h"
#include "render/bxps2tex.h"

class cUnknownTextTable;

class cScreenOverlay;
class cGameData;
class cLessonMan;
class cGame;
class cBXAudio;

// Speech of the results and selection screens (_Unknown/tu_002307F0).

int func_0017F158(cGame* game);
// Descriptive name: Draws a number with the digit pictures.
float drawNumber(cScreenOverlay* overlay, int value, int flags, float x, float y, float scale, float drop);
// Descriptive name: draws a text in lines of at most a width, broken at the spaces and centred on x.
void drawWrappedText(const char* text, float x, float y, float width, float scale, const tARGB& colour, int flags);
class cFont;
class t4Vector;
float fSin(float angle); // a sine or cosine (range reduction by 1/pi)
float fCos(float angle);

const unsigned short* LOCALE_getstr(cUnknownTextTable* table, int id); // the text of a string id
// Descriptive name: copies a 16-bit text.
unsigned short* copyText(unsigned short* dest, const unsigned short* src); // copies a 16-bit string, returns dest
// Descriptive name: appText. The text of a string id from the application's table.
inline const unsigned short* appText(int id)
{
    return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), id);
}
// These two return nothing: only then does cHUDOverlay::drawText match, and nobody uses a result.
// Descriptive name: fills a 16-bit text in from a 16-bit format.
void formatText(unsigned short* out, const unsigned short* format, ...); // vsprintf into a 16-bit buffer
void usprintf(unsigned short* out, const char* format, ...); // the same with a plain-char format

#endif /* UI_OVERLAYMAN_CALLEES_H */
