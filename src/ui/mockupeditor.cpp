// Descriptive file name (the real one isn't known).
#include "common.h"
#ifdef SKIP_ASM
#include "bx/appman.h"
#include "input/padcache.h"
#include "render/bxps2tex.h"
#include "render/ps2graphicsman.h"
#include "string.h"
#include "ui/overlayman_callees.h"

class tFE3DFont;

int func_0019DA30(tFE3DFont* font, const char* text, t4Vector* extent, float scale); // the width of a text
void func_0019D3F0(int font, const char* text, float scale, float x, float y);       // draws a text
void func_0014EED0(void* record, float x, float y, int arg, float scaleX, float scaleY);
char* func_0017CCF8(char* dest, const unsigned short* src); // narrows a string

extern int D_0033F010; // counts the frames of the selected item's blinking, 0 to 40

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
    /* 0x14 */ int Type; // 1 is a string id, 2 a text, 3 a texture
    /* 0x18 */ float X;
    /* 0x1C */ float Y;
    /* 0x20 */ float Scale;
    /* 0x24 */ int Font;
    /* 0x28 */ int Align; // 1 is right, 2 centred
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
    void func_001D4538(const char* name, int textId, int font, float x, float y, float scale, tARGB colour, int align);
    void func_001D4660(const char* name, const char* text, int font, float x, float y, float scale, tARGB colour,
                       int align);
    void func_001D4790();                 // the next item
    void func_001D47C0();                 // the previous item
    void func_001D47F0();                 // reads the pad
    void func_001D4CE0(float x, float y); // sets Unknown109C and Unknown10A0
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

INCLUDE_ASM("ui/mockupeditor", func_001D3BB0__14cUnknown1D3BB0);
#ifdef SKIP_ASM
// 99.1%, see doc/problematic_functions.md
void cUnknown1D3BB0::func_001D3BB0()
{
    strcpy(Name, "");
    Type = 0;
    X = 0.0f;
    Y = 0.0f;
    Scale = 1.0f;
    Font = 0;
    Align = 0;
    TextId = -1;
    strcpy(Text, "");
    Record = -1;
    Field = 0;
    ScaleX = 0.0f;
    ScaleY = 0.0f;
}
#endif

INCLUDE_ASM("ui/mockupeditor", func_001D3C00__14cUnknown1D3BB0i);
#ifdef SKIP_ASM
// 84%, see doc/problematic_functions.md
void cUnknown1D3BB0::func_001D3C00(int selected)
{
    D_00337C58->Unknown724->func_001E9458(0x13);
    D_00337FE8 = Colour;
    float alpha = 1.0f;
    if (++D_0033F010 > 40) {
        D_0033F010 = 0;
    }
    if (selected && D_0033F010 > 30) {
        alpha = 0.4f;
    }
    D_00337FE8.A *= alpha;
    if (Type == 3) {
        if (ScaleX == -1.0f || ScaleY == -1.0f) {
            func_0014EED0(func_001F9E50(D_00337C58->Unknown728, Record), X, Y, UnknownC0, 1.0f, 1.0f);
        } else {
            func_0014EED0(func_001F9E50(D_00337C58->Unknown728, Record), X, Y, UnknownC0, ScaleX, ScaleY);
        }
    } else {
        char text[0x80];
        strcpy(text, "");
        if (Type == 1) {
            func_0017CCF8(text, func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), TextId));
        } else if (Type == 2) {
            libc__strcpy_newlib_(text, Text);
        }
        float offset = 0.0f;
        float width = func_0019DA30(reinterpret_cast<tFE3DFont*>(Font), text, 0, Scale);
        switch (Align) {
        case 0:
            break;
        case 1:
            offset = -width;
            break;
        case 2:
            offset = -(width * 0.5f);
            break;
        }
        func_0019D3F0(Font, text, Scale, X + offset, Y);
    }
}
#endif

INCLUDE_ASM("ui/mockupeditor", func_001D3E40__14cUnknown1D3BB0);
#ifdef SKIP_ASM
// 91%, see doc/problematic_functions.md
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
// 91%, see doc/problematic_functions.md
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
// 95%, see doc/problematic_functions.md
void cUnknown1D3BB0::func_001D4020()
{
    if (Type == 3) {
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

INCLUDE_ASM("ui/mockupeditor", func_001D40E4);

INCLUDE_ASM("ui/mockupeditor", func_001D40F0__14cUnknown1D3BB0);
#ifdef SKIP_ASM
// 95%, see doc/problematic_functions.md
void cUnknown1D3BB0::func_001D40F0()
{
    if (Type == 3) {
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

INCLUDE_ASM("ui/mockupeditor", func_001D41B4);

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
// 99.7%, see doc/problematic_functions.md
void cUnknown1D42F0::func_001D4338()
{
    if (Count > 0 && Visible) {
        D_00337FE8.A = 1.0f;
        func_0019D3F0(D_00337C58->Unknown60, "PRESS START TO EXIT MOCKUP EDITOR", 0.82f, 18.0f, 445.0f);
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

INCLUDE_ASM("ui/mockupeditor", func_001D4410__14cUnknown1D42F0PCciffff5tARGBi);
#ifdef SKIP_ASM
// Adds a texture.
void cUnknown1D42F0::func_001D4410(const char* name, int record, float x, float y, float scaleX, float scaleY,
                                   tARGB colour, int arg)
{
    Items[Count].Type = 3;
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

INCLUDE_ASM("ui/mockupeditor", func_001D4538__14cUnknown1D42F0PCciifff5tARGBi);
#ifdef SKIP_ASM
// Adds a string id's text.
void cUnknown1D42F0::func_001D4538(const char* name, int textId, int font, float x, float y, float scale, tARGB colour,
                                   int align)
{
    Items[Count].Type = 1;
    libc__strcpy_newlib_(Items[Count].Name, name);
    Items[Count].TextId = textId;
    Items[Count].X = x;
    Items[Count].Y = y;
    Items[Count].Scale = scale;
    Items[Count].Colour = colour;
    Items[Count].Font = font;
    Items[Count].Align = align;
    Count++;
}
#endif

INCLUDE_ASM("ui/mockupeditor", func_001D4660__14cUnknown1D42F0PCcT1ifff5tARGBi);
#ifdef SKIP_ASM
// Adds a text.
void cUnknown1D42F0::func_001D4660(const char* name, const char* text, int font, float x, float y, float scale,
                                   tARGB colour, int align)
{
    Items[Count].Type = 2;
    libc__strcpy_newlib_(Items[Count].Name, name);
    libc__strcpy_newlib_(Items[Count].Text, text);
    Items[Count].X = x;
    Items[Count].Y = y;
    Items[Count].Scale = scale;
    Items[Count].Colour = colour;
    Items[Count].Font = font;
    Items[Count].Align = align;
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
// 98%, see doc/problematic_functions.md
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
        Items[Current].func_001D41C8(Unknown109C, Unknown10A0);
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
        Items[i].func_001D41C8(Unknown109C, Unknown10A0);
    }
}
#endif

INCLUDE_ASM("ui/mockupeditor", func_001D4D78__14cUnknown1D42F0);
#ifdef SKIP_ASM
void cUnknown1D42F0::func_001D4D78()
{
    for (int i = 0; i < Count; i++) {
        Items[i].func_001D41D0(Unknown109C, Unknown10A0);
    }
}
#endif

INCLUDE_ASM("ui/mockupeditor", func_001D4DE8__14cUnknown1D42F0i);
#ifdef SKIP_ASM
// 14%, see doc/problematic_functions.md
void cUnknown1D42F0::func_001D4DE8(int page)
{
    if (page == 0) {
        tARGB colour;
        colour.A = 1.0f;
        colour.R = 1.0f;
        colour.G = 1.0f;
        colour.B = 1.0f;
        func_001D4660("test text", "tuvwxyz", D_00337C58->Unknown60, 50.0f, 50.0f, 1.0f, colour, 0);
        colour.A = 1.0f;
        colour.R = 0.953f;
        colour.G = 0.729f;
        colour.B = 0.106f;
        func_001D4660("test2", "SHOWOFF STATS", D_00337C58->Unknown5C, 70.0f, 150.0f, 1.3f, colour, 0);
        colour.A = 1.0f;
        colour.R = 1.0f;
        colour.G = 1.0f;
        colour.B = 1.0f;
        func_001D4538("string ID", 0x1E4, D_00337C58->Unknown60, 70.0f, 200.0f, 1.0f, colour, 0);
        colour.A = 1.0f;
        colour.R = 1.0f;
        colour.G = 1.0f;
        colour.B = 1.0f;
        func_001D4410("texture", 0x2E, 30.0f, 300.0f, 1.2f, 1.2f, colour, 0);
    }
}
#endif
