#ifndef UI_UIDEF_H
#define UI_UIDEF_H

#include "common.h"
#include "math/vector.h"

// Inline functions have out-of-line copies in ui/uidef (#pragma implementation in the .cpp).
#pragma interface

class cListNode;
class cListOperator;

// A list node. A list's Start and End are sentinels; End links to itself. Size 0x10, the vtable pointer at 0xC.
class cListNode {
public:
    cListNode()
    {
        ID = -1;
        Prev = this;
        Next = this;
    }
    virtual ~cListNode();
    virtual void destroyListNode();
    virtual void* traverseFlat(cListOperator* pOperator);

    cListNode* next();
    cListNode* prev();
    void setNext(cListNode* pNext);
    void setPrev(cListNode* pPrev);
    // Descriptive name: Returns the node's ID.
    int getTrickID();
    // Descriptive name: Returns the node's place in its list.
    int getIndex();
    // Descriptive name: Stores the node's ID.
    void setID(int id);
    int isSentinel();
    void removeFromList();

    /* 0x0 */ int ID;
    /* 0x4 */ cListNode* Prev;
    /* 0x8 */ cListNode* Next;
    /* 0xC */ // vtable pointer
};

// A list of nodes between two sentinels. Size 0x24, the vtable pointer at 0x20.
class cList {
public:
    cList();
    virtual ~cList();
    virtual void* traverseFlat(cListOperator* pOperator);

    cListNode* first();
    cListNode* last();
    cListNode* getByIndex(int index);
    cListNode* getByID(int id);
    void addToFront(cListNode* pNode);
    void addToEnd(cListNode* pNode);
    void clear();
    void destroyList();
    int size();

    /* 0x00 */ cListNode Start;
    /* 0x10 */ cListNode End;
    /* 0x20 */ // vtable pointer
};

// Four floats without the 16-byte alignment of t4Vector (retail copies one with ldl/ldr/sdl/sdr).
struct tVec4F {
    tVec4F() {}
    tVec4F(float x, float y, float z, float w)
        : X(x),
          Y(y),
          Z(z),
          W(w)
    {
    }
    float X;
    float Y;
    float Z;
    float W;
};

// Base of the front end's 3D things. Size 0xA0. The slot numbers follow doc/evidence/vtables_ntsc.tsv (slots 1 and
// 2 are cListNode's).
class cFE3DThing : public cListNode {
public:
    cFE3DThing();
    virtual ~cFE3DThing();
    // Descriptive name: Stores the active flag that isActive returns; groups pass it on.
    virtual void setActive(int value);
    // Descriptive name: Stores the visible flag that isVisible returns.
    virtual void setVisible(bool value);
    virtual void setActiveDefaultStartData();
    virtual void skipActivity();
    virtual void resetActivity();
    virtual void updateActivity();
    virtual void unknownSlot9(const tVec4F& value);
    virtual void render(int value);
    virtual void renderText();
    virtual void update();
    virtual void unknownSlot13(const t4Vector& value);
    virtual int unknownSlot14();
    // Descriptive name: Whether this is a widget; 1 from cFE3DWidget down.
    virtual int isWidget();
    // Descriptive name: Whether this is a dialog; only cFE3DDialog returns 1.
    virtual int isDialog();
    // Descriptive name: Whether this is a list; only cFE3DWList returns 1.
    virtual int isList();
    // Descriptive name: Whether this is a menu; 1 from cFE3DMenu down.
    virtual int isMenu();
    // Descriptive name: Whether this is an icon; 1 from cFE3DIcon down.
    virtual int isIcon();
    // Descriptive name: Whether this is a tiled icon; only cFE3DTiledIcon returns 1.
    virtual int isTiledIcon();
    // Descriptive name: Whether this is a widget group; 1 from cFE3DWGroup down.
    virtual int isGroup();
    // Descriptive name: Whether this is an entry with a widget; 1 from cFE3DWEntry down.
    virtual int isEntry();
    // Descriptive name: Whether this is a progress bar; only cFE3DProgressBar returns 1.
    virtual int isProgressBar();
    // Descriptive name: Whether this is a text box; only cFE3DWText returns 1.
    virtual int isText();
    // Descriptive name: Whether this is a coloured text; only cFE3DWColouredText returns 1.
    virtual int isColouredText();
    // Descriptive name: Whether this is the name entry; only cFE3DWNameEntry returns 1.
    virtual int isNameEntry();
    virtual int unknownSlot27();

    void func_002ACBF8(int value) { Unknown74 = value; }
    int func_002ACBF0() { return Unknown74; }
    // Descriptive name: Stores 0x70, which every render function adds to the current graphics layer.
    void setDrawLayer(int value) { Unknown70 = value; }
    // Descriptive name: Returns 0x70, the layer offset.
    int getDrawLayer() { return Unknown70; }
    // Descriptive name: Copies the colour out, or returns it (two overloads in both games).
    void getColour(tVec4F* out) { *out = Unknown60; }
    // Descriptive name: Copies the colour out, or returns it (two overloads in both games).
    tVec4F* getColour() { return &Unknown60; }
    // Descriptive name: Stores the tween's duration in frames.
    void setTweenDuration(int value) { Unknown28 = value; }
    // Descriptive name: Returns the tween's duration in frames.
    int getTweenDuration() { return Unknown28; }
    // Descriptive name: Stores the tween's current frame.
    void setTweenTime(int value) { Unknown24 = value; }
    // Descriptive name: Returns the tween's current frame.
    int getTweenTime() { return Unknown24; }
    // Descriptive name: Stores the kind of tween: position, size or colour.
    void setTweenKind(int value) { Unknown20 = value; }
    // Descriptive name: Returns the kind of tween: position, size or colour.
    int getTweenKind() { return Unknown20; }
    // Descriptive name: Stores whether the tween runs from its target to its start.
    void setTweenReversed(int value) { Unknown30 = value; }
    // Descriptive name: Whether the tween runs from its target to its start.
    int isTweenReversed() { return Unknown30; }
    // Descriptive name: Returns the flag that setVisible (slot 4) stores; the render functions test it.
    int isVisible() { return Unknown14; }
    // Descriptive name: Returns the flag that setActive (slot 3) stores.
    int isActive() { return Unknown10; }
    // Descriptive name: Stores the rotation.
    void setRotation(const t3Vector& value);
    // Descriptive name: Stores the rotation from three floats.
    void setRotation(float x, float y, float z) { setRotation(t3Vector(x, y, z)); }
    // Descriptive name: Copies the rotation out.
    void getRotation(t3Vector* out) { *out = Unknown90; }
    // Descriptive name: Returns a pointer to the rotation.
    t3Vector* getRotationPtr() { return &Unknown90; }
    // Descriptive name: Copies the position at 0x80 out.
    void getPosition(t4Vector* out) { *out = Unknown80; }
    // Descriptive name: Returns a pointer to the position.
    t4Vector* getPositionPtr() { return &Unknown80; }
    // Descriptive name: Stores the value that a kind of tween starts from.
    void setTweenStart(int index, const t4Vector& value);
    // Sets up a tween of the given kind to a target: Unknown20 = kind, Unknown28 = duration, Unknown2C = loop flag,
    // and resets Unknown18/24/30 (the update slot counts Unknown24 up to Unknown28). Callers pass a 0 or 1 loop flag.
    // Descriptive name: Sets up a tween: its kind, target, duration and repeat.
    void setTween(int kind, const t4Vector& target, int duration, int loop);
    // Descriptive name: Builds a colour from four floats and passes it to the virtual setColour (slot 9).
    void setColour(float x, float y, float z, float w) { unknownSlot9(tVec4F(x, y, z, w)); }
    // Descriptive name: Moves the thing by the difference to the wanted position, through offset (slot 13).
    void setPosition(const t4Vector& value); // moves the thing so that its position becomes value
    // Descriptive name: Moves the thing by the difference to the wanted position, through offset (slot 13).
    void setPosition(float x, float y, float z, float w) { setPosition(t4Vector(x, y, z, w)); }

    /* 0x10 */ int Unknown10;
    /* 0x14 */ bool Unknown14;
    /* 0x18 */ bool Unknown18;
    /* 0x1C */ bool Unknown1C;
    /* 0x20 */ int Unknown20;
    /* 0x24 */ int Unknown24;
    /* 0x28 */ int Unknown28;
    /* 0x2C */ int Unknown2C;
    /* 0x30 */ int Unknown30;
    /* 0x34 */ int Unknown34[3];
    /* 0x40 */ t4Vector Unknown40;
    /* 0x50 */ t4Vector Unknown50;
    /* 0x60 */ tVec4F Unknown60;
    /* 0x70 */ int Unknown70;
    /* 0x74 */ int Unknown74;
    /* 0x78 */ int Unknown78[2];
    /* 0x80 */ t4Vector Unknown80;
    /* 0x90 */ t3Vector Unknown90;
    /* 0x9C */ int Unknown9C;
};

inline cFE3DThing::cFE3DThing()
    : Unknown10(0),
      Unknown14(true),
      Unknown18(false),
      Unknown1C(false),
      Unknown20(0),
      Unknown24(0),
      Unknown28(1),
      Unknown2C(0),
      Unknown30(0),
      Unknown40(0.0f, 0.0f, 0.0f, 0.0f),
      Unknown50(0.0f, 0.0f, 0.0f, 0.0f),
      Unknown60(1.0f, 1.0f, 1.0f, 1.0f),
      Unknown70(0),
      Unknown74(0)
{
    Unknown80 = t4Vector(0.0f, 0.0f, 0.0f, 1.0f);
    Unknown90 = t3Vector(0.0f, 0.0f, 0.0f);
}

struct t4Matrix;

// Copies a matrix, eight bytes at a time (0x002ABC18).
// Descriptive name: Copies a matrix.
void copyMatrix(t4Matrix* out, const t4Matrix* in);

// A thing that holds a list of things. Size 0xC4.
class cFE3DGroup : public cFE3DThing {
public:
    cFE3DGroup();
    virtual ~cFE3DGroup();
    virtual void destroyListNode();
    virtual void skipActivity();
    virtual void resetActivity();
    virtual void render(int value);
    virtual void renderText();
    virtual void update();
    virtual void unknownSlot13(const t4Vector& value);

    // Descriptive name: Adds the node to the front of the group's list.
    void addToFront(cListNode* node);
    // Descriptive name: Adds the node to the end of the group's list.
    void addToEnd(cListNode* node);
    // Descriptive name: Returns the first node of the group's list.
    cListNode* first();

    /* 0xA0 */ cList List;
};

inline cFE3DGroup::cFE3DGroup()
{
}

#endif /* UI_UIDEF_H */
