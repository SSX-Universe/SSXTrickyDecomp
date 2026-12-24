#ifndef UI_UIDEF_H
#define UI_UIDEF_H

#include "common.h"
#include "math/matrix.h"

class cListNode;

// Visits list nodes (the cListFE3D...Op classes).
class cListOperator {
public:
    virtual ~cListOperator() {}
    virtual void* onListNode(cListNode* pNode) = 0;
};

// A list node. A list's Start and End are sentinels; End links to itself. Size 0x10, the vtable pointer at 0xC.
class cListNode {
public:
    cListNode()
    {
        ID = -1;
        Prev = this;
        Next = this;
    }
    virtual ~cListNode() { destroyListNode(); }
    cListNode* prev() { return Prev; }
    cListNode* next() { return Next; }
    // Descriptive name: Returns the node's ID.
    int getTrickID() { return ID; }
    // Descriptive name: Stores the node's ID.
    void setID(int id) { ID = id; }
    void setPrev(cListNode* pPrev) { Prev = pPrev; }
    void setNext(cListNode* pNext) { Next = pNext; }
    // Descriptive name: Returns the node's place in its list.
    int getIndex();
    virtual void destroyListNode() { removeFromList(); }
    virtual void* traverseFlat(cListOperator* pOperator);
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
    virtual ~cList() {}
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

// An unnamed class that is or holds one matrix and has a destructor. cFE3DGroup's slot 10 and render fill a
// local one from t4Matrix::Identity and give its address to cListFE3DRenderOp. Size 0x40.
// Its place in the file comes from retail: the copy of its destructor stands between those of cFE3DThing and cList.
class cUnknown270218 : public t4Matrix {
public:
    ~cUnknown270218() {}
};

// Base of the front end's 3D things. Size 0xA0. The slot numbers follow doc/evidence/vtables_ntsc.tsv (slots 1 and
// 2 are cListNode's).
class cFE3DThing : public cListNode {
public:
    cFE3DThing()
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
    virtual ~cFE3DThing() {}
    // Descriptive name: Returns the flag that setActive (slot 3) stores.
    int isActive() { return Unknown10; }
    // Descriptive name: Returns the flag that setVisible (slot 4) stores; the render functions test it.
    int isVisible() { return Unknown14; }
    // Descriptive name: Stores the active flag that isActive returns; groups pass it on.
    virtual void setActive(int value) { Unknown10 = value; }
    // Descriptive name: Stores the visible flag that isVisible returns.
    virtual void setVisible(bool value) { Unknown14 = value; }
    virtual void setActiveDefaultStartData();
    virtual void skipActivity();
    virtual void resetActivity();
    // Descriptive name: Whether the tween runs from its target to its start.
    int isTweenReversed() { return Unknown30; }
    // Descriptive name: Stores whether the tween runs from its target to its start.
    void setTweenReversed(int value) { Unknown30 = value; }
    // Descriptive name: Returns the kind of tween: position, size or colour.
    int getTweenKind() { return Unknown20; }
    // Descriptive name: Stores the kind of tween: position, size or colour.
    void setTweenKind(int value) { Unknown20 = value; }
    // Descriptive name: Returns the tween's current frame.
    int getTweenTime() { return Unknown24; }
    // Descriptive name: Stores the tween's current frame.
    void setTweenTime(int value) { Unknown24 = value; }
    // Descriptive name: Returns the tween's duration in frames.
    int getTweenDuration() { return Unknown28; }
    // Descriptive name: Stores the tween's duration in frames.
    void setTweenDuration(int value) { Unknown28 = value; }
    virtual void updateActivity() {}
    virtual void unknownSlot9(const tVec4F& value) { Unknown60 = value; }
    // Descriptive name: Builds a colour from four floats and passes it to the virtual setColour (slot 9).
    void setColour(float x, float y, float z, float w) { unknownSlot9(tVec4F(x, y, z, w)); }
    // Descriptive name: Copies the colour out, or returns it (two overloads in both games).
    tVec4F* getColour() { return &Unknown60; }
    // Descriptive name: Copies the colour out, or returns it (two overloads in both games).
    void getColour(tVec4F* out) { *out = Unknown60; }
    // Descriptive name: Returns 0x70, the layer offset.
    int getDrawLayer() { return Unknown70; }
    // Descriptive name: Stores 0x70, which every render function adds to the current graphics layer.
    void setDrawLayer(int value) { Unknown70 = value; }

    void func_002ACBF8(int value) { Unknown74 = value; }
    int func_002ACBF0() { return Unknown74; }
    virtual void render(int value) {}
    virtual void renderText() {}
    virtual void update() { updateActivity(); }
    // Descriptive name: Returns a pointer to the position.
    t4Vector* getPositionPtr() { return &Unknown80; }
    // Descriptive name: Copies the position at 0x80 out.
    void getPosition(t4Vector* out) { *out = Unknown80; }
    // Descriptive name: Moves the thing by the difference to the wanted position, through offset (slot 13).
    // It stands before the function that it calls: in retail this one is always in line and still calls the other one.
    void setPosition(float x, float y, float z, float w) { setPosition(t4Vector(x, y, z, w)); }
    // Descriptive name: Moves the thing by the difference to the wanted position, through offset (slot 13).
    void setPosition(const t4Vector& value)
    {
        t4Vector offset = value - Unknown80;
        offset[3] = 1.0f;
        unknownSlot13(offset);
    }
    virtual void unknownSlot13(const t4Vector& value)
    {
        t4Vector offset = value;
        offset.Vector.W = 0.0f;
        Unknown80 += offset;
    }
    // Descriptive name: Returns a pointer to the rotation.
    t3Vector* getRotationPtr() { return &Unknown90; }
    // Descriptive name: Copies the rotation out.
    void getRotation(t3Vector* out) { *out = Unknown90; }
    // Descriptive name: Stores the rotation from three floats.
    void setRotation(float x, float y, float z) { setRotation(t3Vector(x, y, z)); }
    // Descriptive name: Stores the rotation.
    void setRotation(const t3Vector& value) { Unknown90 = value; }
    virtual int unknownSlot14() { return 1; }
    // Descriptive name: Whether this is a widget; 1 from cFE3DWidget down.
    virtual int isWidget() { return 0; }
    // Descriptive name: Whether this is a dialog; only cFE3DDialog returns 1.
    virtual int isDialog() { return 0; }
    // Descriptive name: Whether this is a list; only cFE3DWList returns 1.
    virtual int isList() { return 0; }
    // Descriptive name: Whether this is a menu; 1 from cFE3DMenu down.
    virtual int isMenu() { return 0; }
    // Descriptive name: Whether this is an icon; 1 from cFE3DIcon down.
    virtual int isIcon() { return 0; }
    // Descriptive name: Whether this is a tiled icon; only cFE3DTiledIcon returns 1.
    virtual int isTiledIcon() { return 0; }
    // Descriptive name: Whether this is a widget group; 1 from cFE3DWGroup down.
    virtual int isGroup() { return 0; }
    // Descriptive name: Whether this is an entry with a widget; 1 from cFE3DWEntry down.
    virtual int isEntry() { return 0; }
    // Descriptive name: Whether this is a progress bar; only cFE3DProgressBar returns 1.
    virtual int isProgressBar() { return 0; }
    // Descriptive name: Whether this is a text box; only cFE3DWText returns 1.
    virtual int isText() { return 0; }
    // Descriptive name: Stores the value that a kind of tween starts from.
    void setTweenStart(int index, const t4Vector& value);
    // Sets up a tween of the given kind to a target: Unknown20 = kind, Unknown28 = duration, Unknown2C = loop flag,
    // and resets Unknown18/24/30 (the update slot counts Unknown24 up to Unknown28). Callers pass a 0 or 1 loop flag.
    // Descriptive name: Sets up a tween: its kind, target, duration and repeat.
    void setTween(int kind, const t4Vector& target, int duration, int loop);
    // Descriptive name: Whether this is a coloured text; only cFE3DWColouredText returns 1.
    virtual int isColouredText() { return 0; }
    // Descriptive name: Whether this is the name entry; only cFE3DWNameEntry returns 1.
    virtual int isNameEntry() { return 0; }
    virtual int unknownSlot27() { return 0; }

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

struct t4Matrix;

// Copies a matrix, eight bytes at a time (0x002ABC18).
// Descriptive name: Copies a matrix.
void copyMatrix(t4Matrix* out, const t4Matrix* in);

#endif /* UI_UIDEF_H */
