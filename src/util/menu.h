#ifndef UTIL_MENU_H
#define UTIL_MENU_H

// No #pragma interface here: in retail the units that include this header end with cErrorMenu's type name.

#include "common.h"
#include "render/graphicstypes.h"

class cMenu;
class cMenuItem;
class cMenuSys;
class cFont;
struct tCFMEnumTag;

// Result of cMenuItem::input and cMenu::input.
enum tMIR {
    MIR_Null = 0,
    MIR_PopMenu = 1,
    MIR_ExitMenu = 2,
    MIR_NextItem = 3,
    MIR_PrevItem = 4,
};

// The key a menu acts on (type and enumerator names from SSX 3, matched by what each key does; the values are Tricky's, PC
// key codes). Other codes occur too.
enum tMenuKeys {
    kMenuKeyNull = 0,
    kMenuKeyBack = 8, // backspace: pops the menu
    kMenuKeySelect = 0xD, // return
    kMenuKeyCancel = 0x1B, // escape: leaves all menus
    kMenuKeyUp = 0x4800,
    kMenuKeyLeft = 0x4B00,
    kMenuKeyRight = 0x4D00,
    kMenuKeyDown = 0x5000,
};

// Where the focus came from when an item gains it.
enum tMIGainFocus {
    MIGF_FromAbove = 0,
    MIGF_FromBelow = 1,
    MIGF_FromOutside = 2,
};

// In pixels. SSX 3 made these floats; Tricky's code compares and copies them as ints.
struct tRect {
    tRect() {}
    tRect(int x, int y, int w, int h)
    {
        X = x;
        Y = y;
        W = w;
        H = h;
    }
    tRect(const tRect& r)
    {
        X = r.X;
        Y = r.Y;
        W = r.W;
        H = r.H;
    }

    int X;
    int Y;
    int W;
    int H;
};
// The classes are in retail's order: util/menu writes their inline members in the reverse of it.

// One line of a menu. The vtable pointer sits after the members (GCC 2.x layout). Only what decompiled code
// uses is declared; the virtual order follows the retail calls (canHaveFocus +0x18, gainFocus +0x30, loseFocus
// +0x38) and the SSX 3 decomp's cMenuItem.
class cMenuItem {
public:
    cMenuItem(int id);
    virtual ~cMenuItem();
    virtual tMIR input();
    virtual int canHaveFocus();
    virtual tRect preRender() = 0;
    virtual void render(tRect rect) = 0;
    virtual void gainFocus(tMIGainFocus whence);
    virtual void loseFocus();

    // The items draw their caption and values with these (names from the SSX 3 decomp's cMenuItem).
    tRect textPreRender(const char* left, const char* center, const char* right);
    void textRender(tRect rect, const char* left, const char* center, const char* right);
    void textRender(tRect rect, const char* left, const char* center, const char* right, tRGB boxColour,
                    tRGB textColour);

    // Flags bit 0: active, bit 3: locked (input is ignored).
    int isActive();
    void activate(int active);
    int isLocked();
    void lock(int locked);
    // Names from the SSX 3 decomp's cMenuItem.
    cFont* getFont(); // inline, behind cMenuSys
    void setID(int id) { ID = id; }
    int getID() { return ID; }
    int getKey();
    // Descriptive name: whether this is the present key of the pad the menu listens to.
    bool isKey(int key);
    // Descriptive name: which buttons of a mask are held on the pad the menu listens to.
    int getButtons(int mask);

    /* 0x00 */ int ID;
    /* 0x04 */ cMenu* Menu;
    /* 0x08 */ int Flags;
    /* 0x0C */ // vtable pointer
};

// A menu: a list of items with one focused. Only what decompiled code uses is declared.
class cMenu {
public:
    cMenu();
    // Virtual slots in the order of the retail vtable (doc/evidence/vtables_ntsc.tsv); the layout follows the
    // SSX 3 decomp's cMenu, whose first seven virtuals are the same.
    virtual ~cMenu();
    virtual tMIR input();
    virtual tMIR onCommand(cMenuItem* item, int command);
    virtual void onChange(cMenuItem* item);
    virtual void render();
    virtual void onGainFocus(cMenuSys* menuSys);
    virtual void onLoseFocus();

    void addItem(cMenuItem* p, int pos);
    void remItem(int index);
    void remAllItems();
    void setFocus(int item);
    void checkFocus();
    int getFocus();
    cMenuItem* getFocusItem();
    cFont* getFont(); // inline, behind cMenuSys
    cMenuSys* getMenuSys() { return MenuSys; }
    void nextFocus();
    void prevFocus();
    // Names from the SSX 3 decomp's cMenu.
    void preRender();
    void postRender();
    void renderUpArrow(const tRect& rect);
    void renderDownArrow(const tRect& rect);

    /* 0x000 */ int Unknown000; // the graphics manager's draw layer, kept while the menu draws
    /* 0x004 */ cMenuSys* MenuSys;
    /* 0x008 */ int NumItems;
    /* 0x00C */ int FocusItem;
    /* 0x010 */ int TopItem;
    /* 0x014 */ cMenuItem* Items[64];
    /* 0x114 */ // vtable pointer
};

// The menu system: a stack of menus, the top one getting input and drawn.
class cMenuSys {
public:
    cMenuSys();
    ~cMenuSys();

    void init();
    bool isActive();
    void activate(int active);
    int getKey();
    void setActivePad(int pad);
    void render();
    void input();
    // Descriptive name: whether this is the present key of the pad the menus listen to.
    bool isKey(int key);
    // Descriptive name: which buttons of a mask are held on the pad the menus listen to.
    int getButtons(int mask);
    // Descriptive name: the pad the menus listen to.
    int getActivePad();
    void pushMenu(cMenu* menu);
    void popMenu();

    /* 0x00 */ int MenuDepth;
    /* 0x04 */ cMenu* MenuStack[10];
    /* 0x2C */ int ActivePad;
    /* 0x30 */ tMenuKeys Key; // SSX 3's type
    /* 0x34 */ int Active;
    /* 0x38 */ cFont* Font; // descriptive name
};

inline cFont* cMenu::getFont() { return MenuSys->Font; }
inline cFont* cMenuItem::getFont() { return Menu->MenuSys->Font; }

// An on/off item showing OnText or OffText.
class cBoolMenuItem : public cMenuItem {
public:
    cBoolMenuItem(int id, bool* flag, const char* cap, const char* on, const char* off);
    tMIR input();
    tRect preRender();
    void render(tRect rect);
    // descriptive names
    void setValue(bool* flag) { Flag = flag; }
    void setCaption(const char* caption) { Caption = caption; }

    /* 0x10 */ const char* Caption;
    /* 0x14 */ const char* OnText;
    /* 0x18 */ const char* OffText;
    /* 0x1C */ bool* Flag;
    /* 0x20 */ char Unknown20[4]; // from the size; no method uses it
};

// One entry of a cEnumMenuItem's value list. Lists are terminated by a null Text.
struct tCFMEnumTag {
    /* 0x0 */ const char* Text;
    /* 0x4 */ int Value;
};

// An item that cycles an int through a list of named values.
class cEnumMenuItem : public cMenuItem {
public:
    cEnumMenuItem();
    cEnumMenuItem(int id);
    cEnumMenuItem(int id, int* value, const char* caption, int numTags, const tCFMEnumTag* tags);
    void setEnumTags(int numTags, const tCFMEnumTag* tags) { NumTags = numTags; Tags = tags; }
    void setEnumTagsNullTerm(const tCFMEnumTag* tags);
    tMIR input();
    tRect preRender();
    void render(tRect rect);
    void setEnum(int* value) { Enum = value; }
    void setCaption(const char* caption) { Caption = caption; }

    /* 0x10 */ const char* Caption;
    /* 0x14 */ int NumTags;
    /* 0x18 */ const tCFMEnumTag* Tags;
    /* 0x1C */ int* Enum;
};

// Opens another menu when selected.
class cSubMenuItem : public cMenuItem {
public:
    cSubMenuItem(cMenu* sub, const char* caption);
    tMIR input();
    tRect preRender();
    void render(tRect rect);
    // descriptive name
    void setMenu(cMenu* sub) { Sub = sub; }

    /* 0x10 */ const char* Caption;
    /* 0x14 */ cMenu* Sub;
};

// Closes the current menu when selected.
class cPopMenuItem : public cMenuItem {
public:
    cPopMenuItem(const char* cap);
    tMIR input();
    tRect preRender();
    void render(tRect rect);
    void setCaption(const char* caption) { Caption = caption; }

    /* 0x10 */ const char* Caption;
};

// Sends Arg to the menu's onCommand() when selected.
class cCommandMenuItem : public cMenuItem {
public:
    cCommandMenuItem();
    cCommandMenuItem(int id);
    cCommandMenuItem(int id, const char* cap, int arg);
    void init(const char* caption, int arg);
    tMIR input();
    tRect preRender();
    void render(tRect rect);
    void setStateText(const char* state) { State = state; }
    void setCaption(const char* caption) { Caption = caption; }

    /* 0x10 */ const char* Caption;
    /* 0x14 */ const char* State;  // optional text shown on the right
    /* 0x18 */ int Arg;
    /* 0x1C */ void* Data;
};

// A caption-only line.
class cNullMenuItem : public cMenuItem {
public:
    cNullMenuItem(const char* cap);
    int canHaveFocus();
    tRect preRender();
    void render(tRect rect);

    void setCaption(const char* caption) { Caption = caption; }
    void setStateText(const char* state) { State = state; }

    /* 0x10 */ const char* Caption;
    /* 0x14 */ const char* State;
};

// Empty vertical space between items.
class cSpaceMenuItem : public cMenuItem {
public:
    cSpaceMenuItem(int space);
    int canHaveFocus();
    tRect preRender();
    void render(tRect rect);

    /* 0x10 */ int Space;  // height in pixels
};

// Edits an int between Min and Max.
class cIntMenuItem : public cMenuItem {
public:
    cIntMenuItem(int id);
    cIntMenuItem(int id, int* value, int mini, int maxi, const char* cap);
    void setMinMax(int min, int max);
    tMIR input();
    tRect preRender();
    void render(tRect rect);
    // descriptive names
    void setValue(int* value) { Value = value; }
    void setCaption(const char* caption) { Caption = caption; }

    /* 0x10 */ const char* Caption;
    /* 0x14 */ int* Value;
    /* 0x18 */ int Min;
    /* 0x1C */ int Max;
    /* 0x20 */ int AccelCount;
    /* 0x24 */ int AccelDir;
    /* 0x28 */ float Fraction;
    /* 0x2C */ int* Mirror;  // a second int that follows the value
};

// Edits a float between Min and Max; the shown value is Value * ValueScale + ValueOffset. The members after
// ValueOffset are only known from the constructor and the input code, which is not decompiled.
class cFloatMenuItem : public cMenuItem {
public:
    cFloatMenuItem(int id, float* value, float minf, float maxf, const char* cap);
    tMIR input();
    tRect preRender();
    void render(tRect rect);
    // descriptive names
    void setValue(float* value) { Value = value; }
    void setMinMax(float min, float max) { Min = min; Max = max; }
    void setCaption(const char* caption) { Caption = caption; }
    void setValueScale(float scale, float offset) { ValueScale = scale; ValueOffset = offset; }

    /* 0x10 */ const char* Caption;
    /* 0x14 */ float* Value;
    /* 0x18 */ float Min;
    /* 0x1C */ float Max;
    /* 0x20 */ float ValueScale;
    /* 0x24 */ float ValueOffset;
    /* 0x28 */ float AccelCount;  // frames the stick has been held in one direction
    /* 0x2C */ float AccelDir;    // -1, 0 or 1
    /* 0x30 */ float* Mirror;     // a second float that follows the value
};

// Edits an angle; laid out like cFloatMenuItem.
class cAngleMenuItem : public cMenuItem {
public:
    cAngleMenuItem(int id, float* value, float min, float max, const char* caption);
    tMIR input();
    tRect preRender();
    void render(tRect rect);
    // descriptive names
    void setValue(float* value) { Value = value; }
    void setMinMax(float min, float max) { Min = min; Max = max; }
    void setCaption(const char* caption) { Caption = caption; }
    void setValueScale(float scale, float offset) { ValueScale = scale; ValueOffset = offset; }

    /* 0x10 */ const char* Caption;
    /* 0x14 */ float* Value;
    /* 0x18 */ float Min;
    /* 0x1C */ float Max;
    /* 0x20 */ float ValueScale;
    /* 0x24 */ float ValueOffset;
    /* 0x28 */ float AccelCount;  // frames the stick has been held in one direction
    /* 0x2C */ float AccelDir;    // -1, 0 or 1
    /* 0x30 */ float* Mirror;     // a second float that follows the value
};

// A line that edits a text buffer. Only the constructors and init are decompiled; input, preRender and render are
// still asm.
class cStringMenuItem : public cMenuItem {
public:
    cStringMenuItem(int id);
    cStringMenuItem(int id, const char* caption, char* text, int size);
    void init(const char* caption, char* text, int size);
    tMIR input();
    tRect preRender();
    void render(tRect rect);

    /* 0x10 */ const char* Caption;
    /* 0x14 */ char* Text;
    /* 0x18 */ int Size;
    /* 0x1C */ int Unknown1C;
};

// Edits one channel of a tRGB colour.
class cColorMenuItem : public cMenuItem {
public:
    cColorMenuItem(tRGB* color, int adjust);
    tMIR input();
    tRect preRender();
    void render(tRect rect);

    /* 0x10 */ tRGB* Color;
    /* 0x14 */ int Adjust;  // 0, 1 or 2: the channel
    /* 0x18 */ int AccelCount;
    /* 0x1C */ int AccelDir;
};

class cExpandMenuItem;

// The sub-menu embedded in a cExpandMenuItem; passes its events on to the item.
class cExpandMenuItemMenu : public cMenu {
public:
    tMIR onCommand(cMenuItem* item, int command);
    void onChange(cMenuItem* item);

    /* 0x118 */ cExpandMenuItem* Item;
};

// An item that opens in place into a list of child items. Adds two virtuals after cMenuItem's: onCommand
// (vtable +0x40) and onChange (+0x48).
class cExpandMenuItem : public cMenuItem {
public:
    cExpandMenuItem();
    cExpandMenuItem(int id, cMenuItem* title);
    void setTitle(cMenuItem* title);
    void addItem(cMenuItem* p, int pos);
    void remItem(int index);
    void remAllItems();
    tMIR input();
    tRect preRender();
    void render(tRect rect);
    void gainFocus(tMIGainFocus whence);
    void loseFocus();
    virtual tMIR onCommand(cMenuItem* item, int command);
    virtual void onChange(cMenuItem* item);

    /* 0x010 */ cMenuItem* Title;
    /* 0x014 */ cExpandMenuItemMenu ExpandMenu;
    /* 0x130 */ tRect ItemRect[64];
};

// A non-selectable line showing a colour swatch and caption.
class cRGBTitleMenuItem : public cMenuItem {
public:
    cRGBTitleMenuItem(const char* cap, tRGB* c);
    int canHaveFocus();
    tRect preRender();
    void render(tRect rect);
    void setCaption(const char* caption) { Caption = caption; }

    /* 0x10 */ tRGB* Color;
    /* 0x14 */ const char* Caption;
};

// An expandable item editing a whole tRGB colour through three cColorMenuItems.
class cRGBMenuItem : public cExpandMenuItem {
public:
    cRGBMenuItem(int id, const char* caption, tRGB* color);
    tMIR input();
    void setCaption(const char* caption) { Title.setCaption(caption); }

    /* 0x530 */ tRGB* Color;
    /* 0x534 */ cColorMenuItem Red;
    /* 0x554 */ cColorMenuItem Green;
    /* 0x574 */ cColorMenuItem Blue;
    /* 0x594 */ cRGBTitleMenuItem Title;
    /* 0x5AC */ tRGB* Unknown5AC;  // a second colour that input() keeps equal to Color
};

// The error message box: the message, a gap and an "ok" item.
class cErrorMenu : public cMenu {
public:
    cErrorMenu();
    cErrorMenu(const char* error, const char* ok);

    /* 0x118 */ cNullMenuItem Error;
    /* 0x130 */ cSpaceMenuItem Space;
    /* 0x144 */ cPopMenuItem Ok;
};

// Descriptive name: The menu system that the debug menu runs in.
extern cMenuSys gMenuSystem; // the menu system


#endif /* UTIL_MENU_H */
