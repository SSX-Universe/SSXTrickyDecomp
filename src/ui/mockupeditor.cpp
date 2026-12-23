// Descriptive file name (the real one isn't known).
#include "common.h"
#ifdef SKIP_ASM
#include "bx/appman.h"
#include "_Unknown/tu_00196128.h"
#include "input/padcache.h"
#include "render/bxps2tex.h"
#include "render/font.h"
#include "render/ps2graphicsman.h"
#include "string.h"
#include "ui/overlayman_callees.h"
#include "realmem.h"
#include "render/unknown337fe8.h"
#include "ui/overlayrecord.h"
#include "ui/overlaycolours.h"
#include "ui/overlaydefaults.h"

void func_0014EED0(void* record, float x, float y, int arg, float scaleX, float scaleY);
char* func_0017CCF8(char* dest, const unsigned short* src); // narrows a string
extern int D_0033F010; // counts the frames of the selected item's blinking, 0 to 40

// What an item shows (descriptive names; Type is an enum because its store doesn't alias the editor's int fields).
enum eMockupItemType {
    MOCKUPITEM_NONE = 0,
    MOCKUPITEM_STRINGID = 1,
    MOCKUPITEM_TEXT = 2,
    MOCKUPITEM_TEXTURE = 3,
};

// How an item's text is aligned (descriptive names, an enum for the same reason).
enum eMockupItemAlign {
    MOCKUPALIGN_LEFT = 0,
    MOCKUPALIGN_RIGHT = 1,
    MOCKUPALIGN_CENTRE = 2,
};

// One item of the mockup editor: a string id's text, a text or a texture at a position. Size 0xD4.
class cUnknown1D3BB0 {
public:
    cUnknown1D3BB0();
    ~cUnknown1D3BB0();
    void func_001D3BB0();                 // clears it
    void func_001D3C00(int selected);     // draws it; the selected item blinks
    void func_001D3E40();                 // steps the selected field up
    void func_001D3F30();                 // steps the selected field down
    void func_001D4020();                 // selects the next field
    void func_001D40F0();                 // selects the previous field
    void func_001D41C0(int field);        // selects a field
    void func_001D41C8(float x, float y); // empty
    void func_001D41D0(float x, float y); // empty

    /* 0x00 */ char Name[0x14];
    /* 0x14 */ eMockupItemType Type;
    /* 0x18 */ float X;
    /* 0x1C */ float Y;
    /* 0x20 */ float Scale;
    /* 0x24 */ cFont* Font;
    /* 0x28 */ eMockupItemAlign Align;
    /* 0x2C */ tARGB Colour;
    /* 0x3C */ int TextId;
    /* 0x40 */ char Text[0x80];
    /* 0xC0 */ int UnknownC0; // passed on to func_0014EED0
    /* 0xC4 */ int Record;    // the texture's record
    /* 0xC8 */ float ScaleX;
    /* 0xCC */ float ScaleY;
    /* 0xD0 */ int Field; // the selected field: X, Y, Scale, ScaleX, ScaleY or both scales
};

// The mockup editor ("PRESS START TO EXIT MOCKUP EDITOR"): a list of items moved and scaled with the pad. Size 0x10A4.
class cUnknown1D42F0 {
public:
    cUnknown1D42F0();
    ~cUnknown1D42F0();
    void func_001D42F0(); // clears it
    void func_001D4338(); // draws it
    void func_001D4410(const char* name, int record, float x, float y, float scaleX, float scaleY, tARGB colour, int arg);
    void func_001D4538(const char* name, int textId, cFont* font, float x, float y, float scale, tARGB colour,
                       int align);
    void func_001D4660(const char* name, const char* text, cFont* font, float x, float y, float scale, tARGB colour,
                       int align);
    void func_001D4790();                 // the next item
    void func_001D47C0();                 // the previous item
    void func_001D47F0();                 // reads the pad
    void func_001D4CE0(float x, float y); // sets Unknown109C and Unknown10A0
    // Descriptive names: inline getters. Retail's hash order in func_001D47F0 shows two more pseudos than plain reads.
    float getX() { return Unknown109C; }
    float getY() { return Unknown10A0; }
    void func_001D4CF0();                 // shows it
    void func_001D4D00();                 // hides it
    void func_001D4D08();                 // calls func_001D41C8 of every item
    void func_001D4D78();                 // calls func_001D41D0 of every item
    void func_001D4DE8(int page);         // makes the test items

    /* 0x0000 */ int Current;
    /* 0x0004 */ int Count;
    /* 0x0008 */ cUnknown1D3BB0 Items[20];
    /* 0x1098 */ int Visible;
    /* 0x109C */ float Unknown109C;
    /* 0x10A0 */ float Unknown10A0;
};
#endif

INCLUDE_ASM("ui/mockupeditor", __14cUnknown1D3BB0);
#ifdef SKIP_ASM
cUnknown1D3BB0::cUnknown1D3BB0()
{
}
#endif

INCLUDE_ASM("ui/mockupeditor", _$_14cUnknown1D3BB0);
#ifdef SKIP_ASM
cUnknown1D3BB0::~cUnknown1D3BB0()
{
}
#endif

INCLUDE_ASM("ui/mockupeditor", func_001D3BB0__14cUnknown1D3BB0);
#ifdef SKIP_ASM
void cUnknown1D3BB0::func_001D3BB0()
{
    strcpy(Name, "");
    Type = MOCKUPITEM_NONE;
    X = 0.0f;
    Y = 0.0f;
    Scale = 1.0f;
    Font = 0;
    Align = MOCKUPALIGN_LEFT;
    TextId = -1;
    strcpy(Text, "");
    Record = -1;
    ScaleX = 0.0f;
    ScaleY = 0.0f;
    Field = 0;
}
#endif

INCLUDE_ASM("ui/mockupeditor", func_001D3C00__14cUnknown1D3BB0i);
#ifdef SKIP_ASM
void cUnknown1D3BB0::func_001D3C00(int selected)
{
    D_00337C58->Unknown724->func_001E9458(0x13);
    D_00337FE8.func_0014EEE8(Colour);
    float alpha = 1.0f;
    if (++D_0033F010 > 40) {
        D_0033F010 = 0;
    }
    if (selected && D_0033F010 > 30) {
        alpha = 0.4f;
    }
    D_00337FE8.Colour.A *= alpha;
    if (Type == MOCKUPITEM_TEXTURE) {
        if (ScaleX == -1.0f || ScaleY == -1.0f) {
            func_0014EED0(func_001F9E50(D_00337C58->Unknown728, Record), X, Y, UnknownC0, 1.0f, 1.0f);
        } else {
            func_0014EED0(func_001F9E50(D_00337C58->Unknown728, Record), X, Y, UnknownC0, ScaleX, ScaleY);
        }
    } else {
        char text[0x80];
        strcpy(text, "");
        if (Type == MOCKUPITEM_STRINGID) {
            func_0017CCF8(text, func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), TextId));
        } else if (Type == MOCKUPITEM_TEXT) {
            libc__strcpy_newlib_(text, Text);
        }
        float offset = 0.0f;
        float width = Font->textExtent(text, 0, Scale);
        switch (Align) {
        case MOCKUPALIGN_LEFT:
            break;
        case MOCKUPALIGN_RIGHT:
            offset = -width;
            break;
        case MOCKUPALIGN_CENTRE:
            offset = -(width * 0.5f);
            break;
        }
        Font->func_0019D3F0(Scale, X + offset, Y, text);
    }
}
#endif

INCLUDE_RODATA("ui/mockupeditor", D_003924E8);

INCLUDE_ASM("ui/mockupeditor", func_001D3E40__14cUnknown1D3BB0);
#ifdef SKIP_ASM
void cUnknown1D3BB0::func_001D3E40()
{
    switch (Field) {
    case 0:
        X += 1.0f;
        break;
    case 1:
        Y += 1.0f;
        break;
    case 2:
        Scale += 0.01f;
        break;
    case 3:
        ScaleX += 0.02f;
        break;
    case 4:
        ScaleY += 0.02f;
        break;
    case 5:
        ScaleX += 0.01f;
        ScaleY += 0.01f;
        break;
    case 6:
        break;
    }
}
#endif

INCLUDE_ASM("ui/mockupeditor", func_001D3F30__14cUnknown1D3BB0);
#ifdef SKIP_ASM
void cUnknown1D3BB0::func_001D3F30()
{
    switch (Field) {
    case 0:
        X -= 1.0f;
        break;
    case 1:
        Y -= 1.0f;
        break;
    case 2:
        Scale -= 0.01f;
        break;
    case 3:
        ScaleX -= 0.02f;
        break;
    case 4:
        ScaleY -= 0.02f;
        break;
    case 5:
        ScaleX -= 0.01f;
        ScaleY -= 0.01f;
        break;
    case 6:
        break;
    }
}
#endif

INCLUDE_ASM("ui/mockupeditor", func_001D4020__14cUnknown1D3BB0);
#ifdef SKIP_ASM
void cUnknown1D3BB0::func_001D4020()
{
    if (Type == MOCKUPITEM_TEXTURE) {
        switch (Field) {
        case 0:
            func_001D41C0(1);
            break;
        case 1:
            func_001D41C0(3);
            break;
        case 3:
            func_001D41C0(4);
            break;
        case 4:
            func_001D41C0(5);
            break;
        case 5:
            func_001D41C0(0);
            break;
        }
    } else {
        switch (Field) {
        case 0:
            func_001D41C0(1);
            break;
        case 1:
            func_001D41C0(2);
            break;
        case 2:
            func_001D41C0(0);
            break;
        }
    }
}
#endif

INCLUDE_ASM("ui/mockupeditor", func_001D40F0__14cUnknown1D3BB0);
#ifdef SKIP_ASM
void cUnknown1D3BB0::func_001D40F0()
{
    if (Type == MOCKUPITEM_TEXTURE) {
        switch (Field) {
        case 0:
            func_001D41C0(4);
            break;
        case 1:
            func_001D41C0(0);
            break;
        case 3:
            func_001D41C0(1);
            break;
        case 4:
            func_001D41C0(3);
            break;
        case 5:
            func_001D41C0(5);
            break;
        }
    } else {
        switch (Field) {
        case 0:
            func_001D41C0(2);
            break;
        case 1:
            func_001D41C0(0);
            break;
        case 2:
            func_001D41C0(1);
            break;
        }
    }
}
#endif

INCLUDE_ASM("ui/mockupeditor", func_001D41C0__14cUnknown1D3BB0i);
#ifdef SKIP_ASM
void cUnknown1D3BB0::func_001D41C0(int field)
{
    Field = field;
}
#endif

INCLUDE_ASM("ui/mockupeditor", func_001D41C8__14cUnknown1D3BB0ff);
#ifdef SKIP_ASM
void cUnknown1D3BB0::func_001D41C8(float x, float y)
{
}
#endif

INCLUDE_ASM("ui/mockupeditor", func_001D41D0__14cUnknown1D3BB0ff);
#ifdef SKIP_ASM
void cUnknown1D3BB0::func_001D41D0(float x, float y)
{
}
#endif

INCLUDE_ASM("ui/mockupeditor", __14cUnknown1D42F0);
#ifdef SKIP_ASM
cUnknown1D42F0::cUnknown1D42F0()
{
    func_001D4CE0(0.0f, 0.0f);
    func_001D4D00();
    func_001D42F0();
}
#endif

INCLUDE_ASM("ui/mockupeditor", _$_14cUnknown1D42F0);
#ifdef SKIP_ASM
cUnknown1D42F0::~cUnknown1D42F0()
{
}
#endif

INCLUDE_ASM("ui/mockupeditor", func_001D42F0__14cUnknown1D42F0);
#ifdef SKIP_ASM
void cUnknown1D42F0::func_001D42F0()
{
    Current = 0;
    Count = 0;
    for (int i = 0; i < 20; i++) {
        Items[i].func_001D3BB0();
    }
}
#endif

INCLUDE_ASM("ui/mockupeditor", func_001D4338__14cUnknown1D42F0);
#ifdef SKIP_ASM
void cUnknown1D42F0::func_001D4338()
{
    if (Count > 0 && Visible) {
        D_00337FE8.Colour.A = 1.0f;
        D_00337C58->Unknown60
            ->func_0019D3F0(0.82f, 18.0f, 445.0f, "PRESS START TO EXIT MOCKUP EDITOR");
        for (int i = 0; i < Count; i++) {
            if (Current == i) {
                Items[i].func_001D3C00(1);
            } else {
                Items[i].func_001D3C00(0);
            }
        }
    }
}
#endif

INCLUDE_ASM("ui/mockupeditor", func_001D4410__14cUnknown1D42F0PCciffffG5tARGBi);
#ifdef SKIP_ASM
// Adds a texture.
void cUnknown1D42F0::func_001D4410(const char* name, int record, float x, float y, float scaleX, float scaleY,
                                   tARGB colour, int arg)
{
    Items[Count].Type = MOCKUPITEM_TEXTURE;
    libc__strcpy_newlib_(Items[Count].Name, name);
    Items[Count].Record = record;
    Items[Count].X = x;
    Items[Count].Y = y;
    Items[Count].ScaleX = scaleX;
    Items[Count].ScaleY = scaleY;
    Items[Count].Colour = colour;
    Items[Count].UnknownC0 = arg;
    Count++;
}
#endif

INCLUDE_ASM("ui/mockupeditor", func_001D4538__14cUnknown1D42F0PCciP5cFontfffG5tARGBi);
#ifdef SKIP_ASM
// Adds a string id's text.
void cUnknown1D42F0::func_001D4538(const char* name, int textId, cFont* font, float x, float y, float scale,
                                   tARGB colour,
                                   int align)
{
    Items[Count].Type = MOCKUPITEM_STRINGID;
    libc__strcpy_newlib_(Items[Count].Name, name);
    Items[Count].TextId = textId;
    Items[Count].X = x;
    Items[Count].Y = y;
    Items[Count].Scale = scale;
    Items[Count].Colour = colour;
    Items[Count].Align = static_cast<eMockupItemAlign>(align);
    Items[Count].Font = font;
    Count++;
}
#endif

INCLUDE_ASM("ui/mockupeditor", func_001D4660__14cUnknown1D42F0PCcT1P5cFontfffG5tARGBi);
#ifdef SKIP_ASM
// Adds a text.
void cUnknown1D42F0::func_001D4660(const char* name, const char* text, cFont* font, float x, float y, float scale,
                                   tARGB colour, int align)
{
    Items[Count].Type = MOCKUPITEM_TEXT;
    libc__strcpy_newlib_(Items[Count].Name, name);
    libc__strcpy_newlib_(Items[Count].Text, text);
    Items[Count].X = x;
    Items[Count].Y = y;
    Items[Count].Scale = scale;
    Items[Count].Colour = colour;
    Items[Count].Align = static_cast<eMockupItemAlign>(align);
    Items[Count].Font = font;
    Count++;
}
#endif

INCLUDE_ASM("ui/mockupeditor", func_001D4790__14cUnknown1D42F0);
#ifdef SKIP_ASM
void cUnknown1D42F0::func_001D4790()
{
    if (Count != 0) {
        Current++;
        if (Current >= Count) {
            Current = 0;
        }
    }
}
#endif

INCLUDE_ASM("ui/mockupeditor", func_001D47C0__14cUnknown1D42F0);
#ifdef SKIP_ASM
void cUnknown1D42F0::func_001D47C0()
{
    if (Count != 0) {
        Current--;
        if (Current < 0) {
            Current = Count - 1;
        }
    }
}
#endif

INCLUDE_ASM("ui/mockupeditor", func_001D47F0__14cUnknown1D42F0);
#ifdef SKIP_ASM
void cUnknown1D42F0::func_001D47F0()
{
    cPadDevice* pad = D_00337C58->Pads->GetPad(0);
    int held = pad->Unknown10;
    int pressed = held & ~pad->Unknown0C;
    if (!Visible) {
        if (!(held & 0x400) || !(pressed & 0x100)) {
            return;
        }
        func_001D4CF0();
    }
    int steps = 1;
    if (held & 0x200) {
        steps = 3;
    }
    if (held & 0x1000) {
        steps += 8;
    }
    if (!(held & 0x2400)) {
        if (pressed & 2) {
            Items[Current].func_001D41C0(1);
            for (int i = 0; i < steps; i++) {
                Items[Current].func_001D3E40();
            }
        }
        if (pressed & 1) {
            Items[Current].func_001D41C0(1);
            for (int i = 0; i < steps; i++) {
                Items[Current].func_001D3F30();
            }
        }
        if (pressed & 4) {
            Items[Current].func_001D41C0(0);
            for (int i = 0; i < steps; i++) {
                Items[Current].func_001D3E40();
            }
        }
        if (pressed & 8) {
            Items[Current].func_001D41C0(0);
            for (int i = 0; i < steps; i++) {
                Items[Current].func_001D3F30();
            }
        }
    }
    if (held & 0x400) {
        if (pressed & 2) {
            Items[Current].func_001D41C0(4);
            for (int i = 0; i < steps; i++) {
                Items[Current].func_001D3E40();
            }
        }
        if (pressed & 1) {
            Items[Current].func_001D41C0(4);
            for (int i = 0; i < steps; i++) {
                Items[Current].func_001D3F30();
            }
        }
        if (pressed & 4) {
            Items[Current].func_001D41C0(3);
            for (int i = 0; i < steps; i++) {
                Items[Current].func_001D3E40();
            }
        }
        if (pressed & 8) {
            Items[Current].func_001D41C0(3);
            for (int i = 0; i < steps; i++) {
                Items[Current].func_001D3F30();
            }
        }
    }
    if (held & 0x2000) {
        if (pressed & 4) {
            func_001D4790();
        }
        if (pressed & 8) {
            func_001D47C0();
        }
    }
    if (pressed & 0x10) {
        func_001D4D08();
    }
    if (pressed & 0x40) {
        Items[Current].func_001D41C8(getX(), getY());
    }
    if (pressed & 0x20) {
        func_001D4D78();
    }
    if (pressed & 0x80) {
        func_001D4D00();
    }
}
#endif

INCLUDE_ASM("ui/mockupeditor", func_001D4CE0__14cUnknown1D42F0ff);
#ifdef SKIP_ASM
void cUnknown1D42F0::func_001D4CE0(float x, float y)
{
    Unknown109C = x;
    Unknown10A0 = y;
}
#endif

INCLUDE_ASM("ui/mockupeditor", func_001D4CF0__14cUnknown1D42F0);
#ifdef SKIP_ASM
void cUnknown1D42F0::func_001D4CF0()
{
    Visible = 1;
}
#endif

INCLUDE_ASM("ui/mockupeditor", func_001D4D00__14cUnknown1D42F0);
#ifdef SKIP_ASM
void cUnknown1D42F0::func_001D4D00()
{
    Visible = 0;
}
#endif

INCLUDE_ASM("ui/mockupeditor", func_001D4D08__14cUnknown1D42F0);
#ifdef SKIP_ASM
void cUnknown1D42F0::func_001D4D08()
{
    for (int i = 0; i < Count; i++) {
        Items[i].func_001D41C8(getX(), getY());
    }
}
#endif

INCLUDE_ASM("ui/mockupeditor", func_001D4D78__14cUnknown1D42F0);
#ifdef SKIP_ASM
void cUnknown1D42F0::func_001D4D78()
{
    for (int i = 0; i < Count; i++) {
        Items[i].func_001D41D0(getX(), getY());
    }
}
#endif

INCLUDE_ASM("ui/mockupeditor", func_001D4DE8__14cUnknown1D42F0i);
#ifdef SKIP_ASM
// 97.1%, see doc/problematic_functions.md
void cUnknown1D42F0::func_001D4DE8(int page)
{
    if (page == 0) {
        func_001D4660("test text", "tuvwxyz", D_00337C58->Unknown60, 50.0f, 50.0f, 1.0f, tARGB(1.0f, 1.0f, 1.0f, 1.0f), 0);
        func_001D4660("test2", "SHOWOFF STATS", D_00337C58->Unknown5C, 70.0f, 150.0f, 1.3f,
                      tARGB(1.0f, 0.953f, 0.729f, 0.106f), 0);
        func_001D4538("string ID", 0x1E4, D_00337C58->Unknown60, 70.0f, 200.0f, 1.0f, tARGB(1.0f, 1.0f, 1.0f, 1.0f), 0);
        func_001D4410("texture", 0x2E, 30.0f, 300.0f, 1.2f, 1.2f, tARGB(1.0f, 1.0f, 1.0f, 1.0f), 0);
    }
}
#endif

INCLUDE_ASM("ui/mockupeditor", _GLOBAL_$I$__14cUnknown1D3BB0);

INCLUDE_ASM("ui/mockupeditor", func_001D5028__14cUnknown337FE8RC5tARGB);
#ifdef SKIP_ASM
void cUnknown337FE8::func_001D5028(const tARGB& colour)
{
    func_0014F5F0(colour.A, colour.R, colour.G, colour.B);
}
#endif

INCLUDE_ASM("ui/mockupeditor", func_001D5040__FPvffiff);
#ifdef SKIP_ASM
// The same code as func_00155040.
void func_001D5040(void* record, float a, float b, int arg, float c, float d)
{
    tOverlayRecord* entry = static_cast<tOverlayRecord*>(record);
    func_001FC178(record, a, b, entry->ScaleX * c, entry->ScaleY * d, arg);
}
#endif

INCLUDE_ASM("ui/mockupeditor", func_001D5058__FPv);
#ifdef SKIP_ASM
// The same code as operator delete, once more.
void func_001D5058(void* block)
{
    int offset = reinterpret_cast<int>(block) - D_00345E48.Start;
    int inPool = 0;
    if (offset > 0) {
        inPool = offset < D_00345E48.Size;
    }
    if (inPool) {
        func_0023D420(&D_00345E48, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_ASM("ui/mockupeditor", func_001D5098__14cUnknown337FE8ffff);
#ifdef SKIP_ASM
void cUnknown337FE8::func_001D5098(float a, float r, float g, float b)
{
    Colour.A = a;
    Colour.R = r;
    Colour.G = g;
    Colour.B = b;
}
#endif

// The unit's initialised data. It follows the functions: GCC names the static initialiser after the first global
// that a file defines, and retail's is named after a function.
int D_0033F010 = 0; // counts the frames of the selected item's blinking, 0 to 40
