#ifndef UI_OVERLAYMAN_CALLEES_H
#define UI_OVERLAYMAN_CALLEES_H

#include "render/unknown337fe8.h"

// Unnamed functions of the game's own code that the overlays call (the text helpers work on the 16-bit
// strings of the locale tables).
#include "bx/appman.h"
#include "render/unknown337fe8.h"

class cUnknownTextTable;

class cScreenOverlay;
class tAIUnknownTable;
class cLessonMan;
class cAIUnknown730;
int func_0016BB58(int value); // at most 3
int func_0016BAA8(int score, int course); // 0 to 2: gold, silver or bronze for a score; 3: none
int func_0016B9A0(int index); // entries of three tables, -1 when out of range
int func_0016B9C8(int index);
int func_0016B9F0(int index);

int func_0017F158(cAIUnknown730* game);
void func_001FC728(void* record, float x, float y, int flags, float width, float height, float u, float v);
struct tUnknown31E210; // an entry of the table at D_0031E210
const tUnknown31E210* func_00154638(int rider, int index);
void func_001551C0(char* text, const tUnknown31E210* entry);
// Draws a text at (x, y) scaled; the font is the application's object at 0x5C (an int in cApplication).
void func_0019D770(int font, const unsigned short* text, float scale, float x, float y);
float func_001A82E8(cScreenOverlay* overlay, int value, int flags, float x, float y, float scale, float drop);
void func_001A6D38(const char* text, float x, float y, float width, float scale, const tARGB& colour, int flags);
class tFE3DFont;
class t4Vector;
int func_0019DC78(tFE3DFont* font, const unsigned short* text, t4Vector* extent, float scale); // the width of a text
int func_0019DA30(tFE3DFont* font, const char* text, t4Vector* extent, float scale); // the same for a plain string
void func_0019D568(int font, const unsigned short* text, float scale, float x, float y);
// Text drawing at (x, y) in one of three alignments; the wide versions take 16-bit strings.
void func_0019D868(tFE3DFont* font, const unsigned short* text, float scale, float x, float y);
void func_0019D800(tFE3DFont* font, const char* text, float scale, float x, float y);
void func_0019D6E0(tFE3DFont* font, const char* text, float scale, float x, float y);
void func_0019D3F0(tFE3DFont* font, const char* format, float scale, float x, float y, ...);
void func_0019D0C0(tFE3DFont* font, const unsigned short* text, float x, float y, float scale);
void func_0019CF70(tFE3DFont* font, const char* text, float x, float y, float scale);
float func_00250D60(float angle); // a sine or cosine (range reduction by 1/pi)

const unsigned short* func_002C5160(cUnknownTextTable* table, int id); // the text of a string id
unsigned short* func_0017CC80(unsigned short* dest, const unsigned short* src); // copies a 16-bit string, returns dest
// The same from the application's table.
inline const unsigned short* func_002C5160(int id)
{
    return func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), id);
}
unsigned short* func_0017CCB8(unsigned short* out, const char* text); // widens a string
int func_0017CE38(unsigned short* out, const unsigned short* format, ...); // vsprintf into a 16-bit buffer
int func_0017CE70(unsigned short* out, const char* format, ...); // the same with a plain-char format

#endif /* UI_OVERLAYMAN_CALLEES_H */
