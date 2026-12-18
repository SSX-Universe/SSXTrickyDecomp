#ifndef UI_OVERLAYMAN_CALLEES_H
#define UI_OVERLAYMAN_CALLEES_H

// Unnamed functions of the game's own code that the overlays call (the text helpers work on the 16-bit
// strings of the locale tables).
class cUnknownTextTable;

class cScreenOverlay;
class cAIUnknown730;
struct tARGB;
extern tARGB D_00337FE8; // the colour the overlays draw with (alpha, red, green, blue)

int func_0017F158(cAIUnknown730* game);
// Draws a text at (x, y) scaled; the font is the application's object at 0x5C (an int in cApplication).
void func_0019D770(int font, const unsigned short* text, float scale, float x, float y);
void func_001A82E8(cScreenOverlay* overlay, int a, int b, float x, float y, float z, float w);
class tFE3DFont;
class t4Vector;
int func_0019DC78(tFE3DFont* font, const unsigned short* text, t4Vector* extent, float scale); // the width of a text
void func_0019D568(int font, const unsigned short* text, float scale, float x, float y);
float func_00250D60(float angle); // a sine or cosine (range reduction by 1/pi)
void func_0014F5F0(float a, float b, float c, float d);

const unsigned short* func_002C5160(cUnknownTextTable* table, int id); // the text of a string id
unsigned short* func_0017CCB8(unsigned short* out, const char* text); // widens a string
int func_0017CE38(unsigned short* out, const unsigned short* format, ...); // vsprintf into a 16-bit buffer
int func_0017CE70(unsigned short* out, const char* format, ...); // the same with a plain-char format

#endif /* UI_OVERLAYMAN_CALLEES_H */
