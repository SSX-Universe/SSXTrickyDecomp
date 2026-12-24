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
char* narrowText(char* dest, const unsigned short* src); // narrows a string
// Descriptive name: Counts the frames of the selected mock-up item's blinking, 0 to 40.
extern int gMockupBlinkTimer; // counts the frames of the selected item's blinking, 0 to 40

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
    // Descriptive name: Empties the item.
    void clear();                 // clears it
    // Descriptive name: Draws the item and marks it when it's selected.
    void render(int selected);     // draws it; the selected item blinks
    // Descriptive name: Raises the selected field of the item.
    void increaseField();                 // steps the selected field up
    // Descriptive name: Lowers the selected field of the item.
    void decreaseField();                 // steps the selected field down
    // Descriptive name: Selects the next field of the item.
    void nextField();                 // selects the next field
    // Descriptive name: Selects the previous field of the item.
    void previousField();                 // selects the previous field
    // Descriptive name: Selects a field of the item.
    void setField(int field);        // selects a field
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
    // Descriptive name: Empties the page.
    void clear(); // clears it
    // Descriptive name: Draws the items of the page.
    void render(); // draws it
    // Descriptive name: Adds a texture item to the page.
    void addTexture(const char* name, int record, float x, float y, float scaleX, float scaleY, tARGB colour, int arg);
    // Descriptive name: Adds an item with a text from the text table to the page.
    void addStringId(const char* name, int textId, cFont* font, float x, float y, float scale, tARGB colour,
                       int align);
    // Descriptive name: Adds a text item to the page.
    void addText(const char* name, const char* text, cFont* font, float x, float y, float scale, tARGB colour,
                       int align);
    // Descriptive name: Selects the next item.
    void nextItem();                 // the next item
    // Descriptive name: Selects the previous item.
    void previousItem();                 // the previous item
    // Descriptive name: Handles the input of the editor.
    void update();                 // reads the pad
    void func_001D4CE0(float x, float y); // sets Unknown109C and Unknown10A0
    // Descriptive names: inline getters. Retail's hash order in update shows two more pseudos than plain reads.
    float getX() { return Unknown109C; }
    float getY() { return Unknown10A0; }
    // Descriptive name: Shows the editor.
    void show();                 // shows it
    // Descriptive name: Hides the editor.
    void hide();                 // hides it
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

INCLUDE_ASM("ui/mockupeditor", clear__14cUnknown1D3BB0);
#ifdef SKIP_ASM
void cUnknown1D3BB0::clear()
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

INCLUDE_ASM("ui/mockupeditor", render__14cUnknown1D3BB0i);
#ifdef SKIP_ASM
void cUnknown1D3BB0::render(int selected)
{
    cAppMan::TheAppMan->Unknown724->SetDrawLayer(0x13);
    D_00337FE8.setColour(Colour);
    float alpha = 1.0f;
    if (++gMockupBlinkTimer > 40) {
        gMockupBlinkTimer = 0;
    }
    if (selected && gMockupBlinkTimer > 30) {
        alpha = 0.4f;
    }
    D_00337FE8.Colour.A *= alpha;
    if (Type == MOCKUPITEM_TEXTURE) {
        if (ScaleX == -1.0f || ScaleY == -1.0f) {
            func_0014EED0(getPicture(cAppMan::TheAppMan->Unknown728, Record), X, Y, UnknownC0, 1.0f, 1.0f);
        } else {
            func_0014EED0(getPicture(cAppMan::TheAppMan->Unknown728, Record), X, Y, UnknownC0, ScaleX, ScaleY);
        }
    } else {
        char text[0x80];
        strcpy(text, "");
        if (Type == MOCKUPITEM_STRINGID) {
            narrowText(text, LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), TextId));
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
        Font->textShadowed(Scale, X + offset, Y, text);
    }
}
#endif

INCLUDE_RODATA("ui/mockupeditor", D_003924E8);

INCLUDE_ASM("ui/mockupeditor", increaseField__14cUnknown1D3BB0);
#ifdef SKIP_ASM
void cUnknown1D3BB0::increaseField()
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

INCLUDE_ASM("ui/mockupeditor", decreaseField__14cUnknown1D3BB0);
#ifdef SKIP_ASM
void cUnknown1D3BB0::decreaseField()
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

INCLUDE_ASM("ui/mockupeditor", nextField__14cUnknown1D3BB0);
#ifdef SKIP_ASM
void cUnknown1D3BB0::nextField()
{
    if (Type == MOCKUPITEM_TEXTURE) {
        switch (Field) {
        case 0:
            setField(1);
            break;
        case 1:
            setField(3);
            break;
        case 3:
            setField(4);
            break;
        case 4:
            setField(5);
            break;
        case 5:
            setField(0);
            break;
        }
    } else {
        switch (Field) {
        case 0:
            setField(1);
            break;
        case 1:
            setField(2);
            break;
        case 2:
            setField(0);
            break;
        }
    }
}
#endif

INCLUDE_ASM("ui/mockupeditor", previousField__14cUnknown1D3BB0);
#ifdef SKIP_ASM
void cUnknown1D3BB0::previousField()
{
    if (Type == MOCKUPITEM_TEXTURE) {
        switch (Field) {
        case 0:
            setField(4);
            break;
        case 1:
            setField(0);
            break;
        case 3:
            setField(1);
            break;
        case 4:
            setField(3);
            break;
        case 5:
            setField(5);
            break;
        }
    } else {
        switch (Field) {
        case 0:
            setField(2);
            break;
        case 1:
            setField(0);
            break;
        case 2:
            setField(1);
            break;
        }
    }
}
#endif

INCLUDE_ASM("ui/mockupeditor", setField__14cUnknown1D3BB0i);
#ifdef SKIP_ASM
void cUnknown1D3BB0::setField(int field)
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
    hide();
    clear();
}
#endif

INCLUDE_ASM("ui/mockupeditor", _$_14cUnknown1D42F0);
#ifdef SKIP_ASM
cUnknown1D42F0::~cUnknown1D42F0()
{
}
#endif

INCLUDE_ASM("ui/mockupeditor", clear__14cUnknown1D42F0);
#ifdef SKIP_ASM
void cUnknown1D42F0::clear()
{
    Current = 0;
    Count = 0;
    for (int i = 0; i < 20; i++) {
        Items[i].clear();
    }
}
#endif

INCLUDE_ASM("ui/mockupeditor", render__14cUnknown1D42F0);
#ifdef SKIP_ASM
void cUnknown1D42F0::render()
{
    if (Count > 0 && Visible) {
        D_00337FE8.Colour.A = 1.0f;
        cAppMan::TheAppMan->Unknown60
            ->textShadowed(0.82f, 18.0f, 445.0f, "PRESS START TO EXIT MOCKUP EDITOR");
        for (int i = 0; i < Count; i++) {
            if (Current == i) {
                Items[i].render(1);
            } else {
                Items[i].render(0);
            }
        }
    }
}
#endif

INCLUDE_ASM("ui/mockupeditor", addTexture__14cUnknown1D42F0PCciffffG5tARGBi);
#ifdef SKIP_ASM
// Adds a texture.
void cUnknown1D42F0::addTexture(const char* name, int record, float x, float y, float scaleX, float scaleY,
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

INCLUDE_ASM("ui/mockupeditor", addStringId__14cUnknown1D42F0PCciP5cFontfffG5tARGBi);
#ifdef SKIP_ASM
// Adds a string id's text.
void cUnknown1D42F0::addStringId(const char* name, int textId, cFont* font, float x, float y, float scale,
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

INCLUDE_ASM("ui/mockupeditor", addText__14cUnknown1D42F0PCcT1P5cFontfffG5tARGBi);
#ifdef SKIP_ASM
// Adds a text.
void cUnknown1D42F0::addText(const char* name, const char* text, cFont* font, float x, float y, float scale,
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

INCLUDE_ASM("ui/mockupeditor", nextItem__14cUnknown1D42F0);
#ifdef SKIP_ASM
void cUnknown1D42F0::nextItem()
{
    if (Count != 0) {
        Current++;
        if (Current >= Count) {
            Current = 0;
        }
    }
}
#endif

INCLUDE_ASM("ui/mockupeditor", previousItem__14cUnknown1D42F0);
#ifdef SKIP_ASM
void cUnknown1D42F0::previousItem()
{
    if (Count != 0) {
        Current--;
        if (Current < 0) {
            Current = Count - 1;
        }
    }
}
#endif

INCLUDE_ASM("ui/mockupeditor", update__14cUnknown1D42F0);
#ifdef SKIP_ASM
void cUnknown1D42F0::update()
{
    cPadDevice* pad = cAppMan::TheAppMan->Pads->GetPad(0);
    int held = pad->Unknown10;
    int pressed = held & ~pad->Unknown0C;
    if (!Visible) {
        if (!(held & 0x400) || !(pressed & 0x100)) {
            return;
        }
        show();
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
            Items[Current].setField(1);
            for (int i = 0; i < steps; i++) {
                Items[Current].increaseField();
            }
        }
        if (pressed & 1) {
            Items[Current].setField(1);
            for (int i = 0; i < steps; i++) {
                Items[Current].decreaseField();
            }
        }
        if (pressed & 4) {
            Items[Current].setField(0);
            for (int i = 0; i < steps; i++) {
                Items[Current].increaseField();
            }
        }
        if (pressed & 8) {
            Items[Current].setField(0);
            for (int i = 0; i < steps; i++) {
                Items[Current].decreaseField();
            }
        }
    }
    if (held & 0x400) {
        if (pressed & 2) {
            Items[Current].setField(4);
            for (int i = 0; i < steps; i++) {
                Items[Current].increaseField();
            }
        }
        if (pressed & 1) {
            Items[Current].setField(4);
            for (int i = 0; i < steps; i++) {
                Items[Current].decreaseField();
            }
        }
        if (pressed & 4) {
            Items[Current].setField(3);
            for (int i = 0; i < steps; i++) {
                Items[Current].increaseField();
            }
        }
        if (pressed & 8) {
            Items[Current].setField(3);
            for (int i = 0; i < steps; i++) {
                Items[Current].decreaseField();
            }
        }
    }
    if (held & 0x2000) {
        if (pressed & 4) {
            nextItem();
        }
        if (pressed & 8) {
            previousItem();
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
        hide();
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

INCLUDE_ASM("ui/mockupeditor", show__14cUnknown1D42F0);
#ifdef SKIP_ASM
void cUnknown1D42F0::show()
{
    Visible = 1;
}
#endif

INCLUDE_ASM("ui/mockupeditor", hide__14cUnknown1D42F0);
#ifdef SKIP_ASM
void cUnknown1D42F0::hide()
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
        addText("test text", "tuvwxyz", cAppMan::TheAppMan->Unknown60, 50.0f, 50.0f, 1.0f, tARGB(1.0f, 1.0f, 1.0f, 1.0f), 0);
        addText("test2", "SHOWOFF STATS", cAppMan::TheAppMan->Unknown5C, 70.0f, 150.0f, 1.3f,
                      tARGB(1.0f, 0.953f, 0.729f, 0.106f), 0);
        addStringId("string ID", 0x1E4, cAppMan::TheAppMan->Unknown60, 70.0f, 200.0f, 1.0f, tARGB(1.0f, 1.0f, 1.0f, 1.0f), 0);
        addTexture("texture", 0x2E, 30.0f, 300.0f, 1.2f, 1.2f, tARGB(1.0f, 1.0f, 1.0f, 1.0f), 0);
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
    drawPictureSized(record, a, b, entry->ScaleX * c, entry->ScaleY * d, arg);
}
#endif

INCLUDE_ASM("ui/mockupeditor", func_001D5058__FPv);
#ifdef SKIP_ASM
// The same code as operator delete, once more.
void func_001D5058(void* block)
{
    int offset = reinterpret_cast<int>(block) - gBlockMan.Start;
    int inPool = 0;
    if (offset > 0) {
        inPool = offset < gBlockMan.Size;
    }
    if (inPool) {
        func_0023D420(&gBlockMan, block);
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
int gMockupBlinkTimer = 0; // counts the frames of the selected item's blinking, 0 to 40
