// Descriptive file name (the real one isn't known).
#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#include "bx/appman.h"
#include "ai/boarder.h"
#include "ui/resultsoverlay.h"
#include "ai/motionstates.h"
#include "animation/bdrload.h"
#include "ai/aistatehandler.h"
#include "ai/boarderhandler.h"
#include "camera/camera.h"
#include "sound/bankmanager.h"
#include "main/lessonman.h"
#include "main/memcard.h"
#include "sound/soundsys.h"
#include "ui/textblock.h"
#include "input/padcache.h"
#include "render/bxps2tex.h"
#include "render/font.h"
#include "render/graphicsman.h"
#include "string.h"
#include "ui/overlayman_callees.h"
#include "realmem.h"
#include "ui/overlayrecord.h"
#include "render/2drender.h"
#include "ui/overlaycolours.h"
#include "ui/overlaydefaults.h"
#include "ui/overlaypictures.h"
#include "main/textids.h"

// Descriptive name: Counts the frames of the selected mock-up item's blinking, 0 to 40.
extern int gMockupBlinkTimer;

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

// The field of an item that the pad changes (descriptive names).
enum eMockupItemField {
    MOCKUPFIELD_X,
    MOCKUPFIELD_Y,
    MOCKUPFIELD_SCALE,
    MOCKUPFIELD_SCALE_X,
    MOCKUPFIELD_SCALE_Y,
    MOCKUPFIELD_BOTH_SCALES,
};

// Descriptive name: One item of the mockup editor: a text or a texture at a position.
class cMockupItem {
public:
    cMockupItem();
    ~cMockupItem();
    // Descriptive name: Empties the item.
    void clear();
    // Descriptive name: Draws the item and marks it when it's selected.
    void render(int selected);
    // Descriptive name: Raises the selected field of the item.
    void increaseField();
    // Descriptive name: Lowers the selected field of the item.
    void decreaseField();
    // Descriptive name: Selects the next field of the item.
    void nextField();
    // Descriptive name: Selects the previous field of the item.
    void previousField();
    // Descriptive name: Selects a field of the item.
    void setField(int field);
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
    /* 0xC0 */ int DrawFlags; // drawPictureScaled's, for a texture
    /* 0xC4 */ int Record;    // the texture's record
    /* 0xC8 */ float ScaleX;
    /* 0xCC */ float ScaleY;
    /* 0xD0 */ int Field; // eMockupItemField
};

// The mockup editor ("PRESS START TO EXIT MOCKUP EDITOR"): a list of items moved and scaled with the pad. Size 0x10A4.
class cMockupEditor {
public:
    cMockupEditor();
    ~cMockupEditor();
    // Descriptive name: Empties the page.
    void clear();
    // Descriptive name: Draws the items of the page.
    void render();
    // Descriptive name: Adds a texture item to the page.
    void addTexture(const char* name, int record, float x, float y, float scaleX, float scaleY, tARGB colour,
                    int drawFlags);
    // Descriptive name: Adds an item with a text from the text table to the page.
    void addStringId(const char* name, int textId, cFont* font, float x, float y, float scale, tARGB colour,
                       int align);
    // Descriptive name: Adds a text item to the page.
    void addText(const char* name, const char* text, cFont* font, float x, float y, float scale, tARGB colour,
                       int align);
    // Descriptive name: Selects the next item.
    void nextItem();
    // Descriptive name: Selects the previous item.
    void previousItem();
    // Descriptive name: Handles the input of the editor.
    void update();
    // Descriptive name: sets the editor's position.
    void setPosition(float x, float y);
    // Descriptive names.
    float getX() { return X; }
    float getY() { return Y; }
    // Descriptive name: Shows the editor.
    void show();
    // Descriptive name: Hides the editor.
    void hide();
    void func_001D4D08(); // calls func_001D41C8 of every item
    void func_001D4D78(); // calls func_001D41D0 of every item
    // Descriptive name: adds the test items; only page 0 has any.
    void makeTestPage(int page);

    /* 0x0000 */ int Current;
    /* 0x0004 */ int Count;
    /* 0x0008 */ cMockupItem Items[20];
    /* 0x1098 */ int Visible;
    /* 0x109C */ float X; // stays 0; only empty functions get it
    /* 0x10A0 */ float Y;
};
#endif

INCLUDE_ASM("ui/mockupeditor", __11cMockupItem);
#ifdef SKIP_ASM
cMockupItem::cMockupItem()
{
}
#endif

INCLUDE_ASM("ui/mockupeditor", _$_11cMockupItem);
#ifdef SKIP_ASM
cMockupItem::~cMockupItem()
{
}
#endif

INCLUDE_ASM("ui/mockupeditor", clear__11cMockupItem);
#ifdef SKIP_ASM
void cMockupItem::clear()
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
    Field = MOCKUPFIELD_X;
}
#endif

INCLUDE_ASM("ui/mockupeditor", render__11cMockupItemi);
#ifdef SKIP_ASM
void cMockupItem::render(int selected)
{
    cAppMan::TheAppMan->GraphicsMan->SetDrawLayer(0x13);
    gShapeRenderer.setColour(Colour);
    float alpha = 1.0f;
    if (++gMockupBlinkTimer > 40) {
        gMockupBlinkTimer = 0;
    }
    if (selected && gMockupBlinkTimer > 30) {
        alpha = 0.4f;
    }
    gShapeRenderer.Colour.A *= alpha;
    if (Type == MOCKUPITEM_TEXTURE) {
        if (ScaleX == -1.0f || ScaleY == -1.0f) {
            drawPictureScaled(getPicture(cAppMan::TheAppMan->Pictures, Record), X, Y, DrawFlags, 1.0f, 1.0f);
        } else {
            drawPictureScaled(getPicture(cAppMan::TheAppMan->Pictures, Record), X, Y, DrawFlags, ScaleX, ScaleY);
        }
    } else {
        char text[0x80];
        strcpy(text, "");
        if (Type == MOCKUPITEM_STRINGID) {
            narrowText(text, LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->TextTable), TextId));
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

INCLUDE_RODATA("ui/mockupeditor", D_003924C0);

INCLUDE_RODATA("ui/mockupeditor", D_003924E8);

INCLUDE_ASM("ui/mockupeditor", increaseField__11cMockupItem);
#ifdef SKIP_ASM
void cMockupItem::increaseField()
{
    switch (Field) {
    case MOCKUPFIELD_X:
        X += 1.0f;
        break;
    case MOCKUPFIELD_Y:
        Y += 1.0f;
        break;
    case MOCKUPFIELD_SCALE:
        Scale += 0.01f;
        break;
    case MOCKUPFIELD_SCALE_X:
        ScaleX += 0.02f;
        break;
    case MOCKUPFIELD_SCALE_Y:
        ScaleY += 0.02f;
        break;
    case MOCKUPFIELD_BOTH_SCALES:
        ScaleX += 0.01f;
        ScaleY += 0.01f;
        break;
    case 6:
        break;
    }
}
#endif

INCLUDE_ASM("ui/mockupeditor", decreaseField__11cMockupItem);
#ifdef SKIP_ASM
void cMockupItem::decreaseField()
{
    switch (Field) {
    case MOCKUPFIELD_X:
        X -= 1.0f;
        break;
    case MOCKUPFIELD_Y:
        Y -= 1.0f;
        break;
    case MOCKUPFIELD_SCALE:
        Scale -= 0.01f;
        break;
    case MOCKUPFIELD_SCALE_X:
        ScaleX -= 0.02f;
        break;
    case MOCKUPFIELD_SCALE_Y:
        ScaleY -= 0.02f;
        break;
    case MOCKUPFIELD_BOTH_SCALES:
        ScaleX -= 0.01f;
        ScaleY -= 0.01f;
        break;
    case 6:
        break;
    }
}
#endif

INCLUDE_ASM("ui/mockupeditor", nextField__11cMockupItem);
#ifdef SKIP_ASM
void cMockupItem::nextField()
{
    if (Type == MOCKUPITEM_TEXTURE) {
        switch (Field) {
        case MOCKUPFIELD_X:
            setField(MOCKUPFIELD_Y);
            break;
        case MOCKUPFIELD_Y:
            setField(MOCKUPFIELD_SCALE_X);
            break;
        case MOCKUPFIELD_SCALE_X:
            setField(MOCKUPFIELD_SCALE_Y);
            break;
        case MOCKUPFIELD_SCALE_Y:
            setField(MOCKUPFIELD_BOTH_SCALES);
            break;
        case MOCKUPFIELD_BOTH_SCALES:
            setField(MOCKUPFIELD_X);
            break;
        }
    } else {
        switch (Field) {
        case MOCKUPFIELD_X:
            setField(MOCKUPFIELD_Y);
            break;
        case MOCKUPFIELD_Y:
            setField(MOCKUPFIELD_SCALE);
            break;
        case MOCKUPFIELD_SCALE:
            setField(MOCKUPFIELD_X);
            break;
        }
    }
}
#endif

INCLUDE_ASM("ui/mockupeditor", previousField__11cMockupItem);
#ifdef SKIP_ASM
void cMockupItem::previousField()
{
    if (Type == MOCKUPITEM_TEXTURE) {
        switch (Field) {
        case MOCKUPFIELD_X:
            setField(MOCKUPFIELD_SCALE_Y);
            break;
        case MOCKUPFIELD_Y:
            setField(MOCKUPFIELD_X);
            break;
        case MOCKUPFIELD_SCALE_X:
            setField(MOCKUPFIELD_Y);
            break;
        case MOCKUPFIELD_SCALE_Y:
            setField(MOCKUPFIELD_SCALE_X);
            break;
        case MOCKUPFIELD_BOTH_SCALES:
            setField(MOCKUPFIELD_BOTH_SCALES);
            break;
        }
    } else {
        switch (Field) {
        case MOCKUPFIELD_X:
            setField(MOCKUPFIELD_SCALE);
            break;
        case MOCKUPFIELD_Y:
            setField(MOCKUPFIELD_X);
            break;
        case MOCKUPFIELD_SCALE:
            setField(MOCKUPFIELD_Y);
            break;
        }
    }
}
#endif

INCLUDE_ASM("ui/mockupeditor", setField__11cMockupItemi);
#ifdef SKIP_ASM
void cMockupItem::setField(int field)
{
    Field = field;
}
#endif

INCLUDE_ASM("ui/mockupeditor", func_001D41C8__11cMockupItemff);
#ifdef SKIP_ASM
void cMockupItem::func_001D41C8(float x, float y)
{
}
#endif

INCLUDE_ASM("ui/mockupeditor", func_001D41D0__11cMockupItemff);
#ifdef SKIP_ASM
void cMockupItem::func_001D41D0(float x, float y)
{
}
#endif

INCLUDE_ASM("ui/mockupeditor", __13cMockupEditor);
#ifdef SKIP_ASM
cMockupEditor::cMockupEditor()
{
    setPosition(0.0f, 0.0f);
    hide();
    clear();
}
#endif

INCLUDE_ASM("ui/mockupeditor", _$_13cMockupEditor);
#ifdef SKIP_ASM
cMockupEditor::~cMockupEditor()
{
}
#endif

INCLUDE_ASM("ui/mockupeditor", clear__13cMockupEditor);
#ifdef SKIP_ASM
void cMockupEditor::clear()
{
    Current = 0;
    Count = 0;
    for (int i = 0; i < 20; i++) {
        Items[i].clear();
    }
}
#endif

INCLUDE_ASM("ui/mockupeditor", render__13cMockupEditor);
#ifdef SKIP_ASM
void cMockupEditor::render()
{
    if (Count > 0 && Visible) {
        gShapeRenderer.Colour.A = 1.0f;
        cAppMan::TheAppMan->func_0017C2E8()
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

INCLUDE_ASM("ui/mockupeditor", addTexture__13cMockupEditorPCciffffG5tARGBi);
#ifdef SKIP_ASM
void cMockupEditor::addTexture(const char* name, int record, float x, float y, float scaleX, float scaleY,
                                   tARGB colour, int drawFlags)
{
    Items[Count].Type = MOCKUPITEM_TEXTURE;
    libc__strcpy_newlib_(Items[Count].Name, name);
    Items[Count].Record = record;
    Items[Count].X = x;
    Items[Count].Y = y;
    Items[Count].ScaleX = scaleX;
    Items[Count].ScaleY = scaleY;
    Items[Count].Colour = colour;
    Items[Count].DrawFlags = drawFlags;
    Count++;
}
#endif

INCLUDE_ASM("ui/mockupeditor", addStringId__13cMockupEditorPCciP5cFontfffG5tARGBi);
#ifdef SKIP_ASM
void cMockupEditor::addStringId(const char* name, int textId, cFont* font, float x, float y, float scale,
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

INCLUDE_ASM("ui/mockupeditor", addText__13cMockupEditorPCcT1P5cFontfffG5tARGBi);
#ifdef SKIP_ASM
void cMockupEditor::addText(const char* name, const char* text, cFont* font, float x, float y, float scale,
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

INCLUDE_ASM("ui/mockupeditor", nextItem__13cMockupEditor);
#ifdef SKIP_ASM
void cMockupEditor::nextItem()
{
    if (Count != 0) {
        Current++;
        if (Current >= Count) {
            Current = 0;
        }
    }
}
#endif

INCLUDE_ASM("ui/mockupeditor", previousItem__13cMockupEditor);
#ifdef SKIP_ASM
void cMockupEditor::previousItem()
{
    if (Count != 0) {
        Current--;
        if (Current < 0) {
            Current = Count - 1;
        }
    }
}
#endif

INCLUDE_ASM("ui/mockupeditor", update__13cMockupEditor);
#ifdef SKIP_ASM
void cMockupEditor::update()
{
    cPadDevice* pad = cAppMan::TheAppMan->Pads->GetPad(0);
    int held = pad->Buttons;
    int pressed = held & ~pad->LastButtons;
    if (!Visible) {
        if (!(held & PAD_RSHIFT) || !(pressed & PAD_SELECT)) {
            return;
        }
        show();
    }
    int steps = 1;
    if (held & PAD_LSHIFT) {
        steps = 3;
    }
    if (held & PAD_LSHIFT2) {
        steps += 8;
    }
    if (!(held & (PAD_RSHIFT | PAD_RSHIFT2))) {
        if (pressed & PAD_DPAD_DOWN) {
            Items[Current].setField(MOCKUPFIELD_Y);
            for (int i = 0; i < steps; i++) {
                Items[Current].increaseField();
            }
        }
        if (pressed & PAD_DPAD_UP) {
            Items[Current].setField(MOCKUPFIELD_Y);
            for (int i = 0; i < steps; i++) {
                Items[Current].decreaseField();
            }
        }
        if (pressed & PAD_DPAD_RIGHT) {
            Items[Current].setField(MOCKUPFIELD_X);
            for (int i = 0; i < steps; i++) {
                Items[Current].increaseField();
            }
        }
        if (pressed & PAD_DPAD_LEFT) {
            Items[Current].setField(MOCKUPFIELD_X);
            for (int i = 0; i < steps; i++) {
                Items[Current].decreaseField();
            }
        }
    }
    if (held & PAD_RSHIFT) {
        if (pressed & PAD_DPAD_DOWN) {
            Items[Current].setField(MOCKUPFIELD_SCALE_Y);
            for (int i = 0; i < steps; i++) {
                Items[Current].increaseField();
            }
        }
        if (pressed & PAD_DPAD_UP) {
            Items[Current].setField(MOCKUPFIELD_SCALE_Y);
            for (int i = 0; i < steps; i++) {
                Items[Current].decreaseField();
            }
        }
        if (pressed & PAD_DPAD_RIGHT) {
            Items[Current].setField(MOCKUPFIELD_SCALE_X);
            for (int i = 0; i < steps; i++) {
                Items[Current].increaseField();
            }
        }
        if (pressed & PAD_DPAD_LEFT) {
            Items[Current].setField(MOCKUPFIELD_SCALE_X);
            for (int i = 0; i < steps; i++) {
                Items[Current].decreaseField();
            }
        }
    }
    if (held & PAD_RSHIFT2) {
        if (pressed & PAD_DPAD_RIGHT) {
            nextItem();
        }
        if (pressed & PAD_DPAD_LEFT) {
            previousItem();
        }
    }
    if (pressed & PAD_SQUARE) {
        func_001D4D08();
    }
    if (pressed & PAD_CIRCLE) {
        Items[Current].func_001D41C8(getX(), getY());
    }
    if (pressed & PAD_TRIANGLE) {
        func_001D4D78();
    }
    if (pressed & PAD_START) {
        hide();
    }
}
#endif

INCLUDE_ASM("ui/mockupeditor", setPosition__13cMockupEditorff);
#ifdef SKIP_ASM
void cMockupEditor::setPosition(float x, float y)
{
    X = x;
    Y = y;
}
#endif

INCLUDE_ASM("ui/mockupeditor", show__13cMockupEditor);
#ifdef SKIP_ASM
void cMockupEditor::show()
{
    Visible = 1;
}
#endif

INCLUDE_ASM("ui/mockupeditor", hide__13cMockupEditor);
#ifdef SKIP_ASM
void cMockupEditor::hide()
{
    Visible = 0;
}
#endif

INCLUDE_ASM("ui/mockupeditor", func_001D4D08__13cMockupEditor);
#ifdef SKIP_ASM
void cMockupEditor::func_001D4D08()
{
    for (int i = 0; i < Count; i++) {
        Items[i].func_001D41C8(getX(), getY());
    }
}
#endif

INCLUDE_ASM("ui/mockupeditor", func_001D4D78__13cMockupEditor);
#ifdef SKIP_ASM
void cMockupEditor::func_001D4D78()
{
    for (int i = 0; i < Count; i++) {
        Items[i].func_001D41D0(getX(), getY());
    }
}
#endif

INCLUDE_ASM("ui/mockupeditor", makeTestPage__13cMockupEditori);
#ifdef SKIP_ASM
void cMockupEditor::makeTestPage(int page)
{
    if (page == 0) {
        addText("test text", "tuvwxyz", cAppMan::TheAppMan->func_0017C2E8(), 50.0f, 50.0f, 1.0f,
                tARGB(1.0f, 1.0f, 1.0f, 1.0f), MOCKUPALIGN_LEFT);
        addText("test2", "SHOWOFF STATS", cAppMan::TheAppMan->func_0017C2F0(), 70.0f, 150.0f, 1.3f,
                      tARGB(1.0f, 0.953f, 0.729f, 0.106f), MOCKUPALIGN_LEFT);
        addStringId("string ID", kPauseOptHUDDetail, cAppMan::TheAppMan->func_0017C2E8(), 70.0f, 200.0f, 1.0f,
            tARGB(1.0f, 1.0f, 1.0f, 1.0f), MOCKUPALIGN_LEFT);
        addTexture("texture", PICTURE_MULTIPLIER, 30.0f, 300.0f, 1.2f, 1.2f, tARGB(1.0f, 1.0f, 1.0f, 1.0f), 0);
    }
}
#endif

INCLUDE_ASM("ui/mockupeditor", _GLOBAL_$I$__11cMockupItem);

INCLUDE_ASM("ui/mockupeditor", func_001D5028__9c2DRenderRC5tARGB);

INCLUDE_ASM("ui/mockupeditor", func_001D5040__FPvffiff);

INCLUDE_ASM("ui/mockupeditor", func_001D5058__FPv);

INCLUDE_ASM("ui/mockupeditor", func_001D5098__9c2DRenderffff);

// The file's variables with values. They have to follow the functions (doc/decomp_workflow.md).
int gMockupBlinkTimer = 0;
