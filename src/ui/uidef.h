#ifndef UI_UIDEF_H
#define UI_UIDEF_H

#include "common.h"
#include "math/vector.h"

// Inline functions have out-of-line copies in ui/uidef (#pragma implementation in the .cpp).
#pragma interface

class cListNode;

// Visits list nodes (the cListFE3D...Op classes).
class cListOperator {
public:
    virtual ~cListOperator();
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
    virtual ~cListNode();
    virtual void destroyListNode();
    virtual void* traverseFlat(cListOperator* pOperator);

    cListNode* next();
    cListNode* prev();
    void setNext(cListNode* pNext);
    void setPrev(cListNode* pPrev);
    int func_002ACF48();
    int func_002ABEC0();
    void func_002ACF40(int id);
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
    {
        X = x;
        Y = y;
        Z = z;
        W = w;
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
    virtual void unknownSlot3(int value);
    virtual void unknownSlot4(int value);
    virtual void unknownSlot5();
    virtual void unknownSlot6();
    virtual void unknownSlot7();
    virtual void unknownSlot8();
    virtual void unknownSlot9(const tVec4F& value);
    virtual void unknownSlot10(int value);
    virtual void unknownSlot11();
    virtual void unknownSlot12();
    virtual void unknownSlot13(const t4Vector& value);
    virtual int unknownSlot14();
    virtual int unknownSlot15();
    virtual int unknownSlot16();
    virtual int unknownSlot17();
    virtual int unknownSlot18();
    virtual int unknownSlot19();
    virtual int unknownSlot20();
    virtual int unknownSlot21();
    virtual int unknownSlot22();
    virtual int unknownSlot23();
    virtual int unknownSlot24();
    virtual int unknownSlot25();
    virtual int unknownSlot26();
    virtual int unknownSlot27();

    void func_002ACBF8(int value) { Unknown74 = value; }
    int func_002ACBF0() { return Unknown74; }
    void func_002ACC00(int value) { Unknown70 = value; }
    int func_002ACC08() { return Unknown70; }
    void func_002ACC10(tVec4F* out) { *out = Unknown60; }
    tVec4F* func_002ACC38() { return &Unknown60; }
    void func_002ACCB0(int value) { Unknown28 = value; }
    int func_002ACCB8() { return Unknown28; }
    void func_002ACCC0(int value) { Unknown24 = value; }
    int func_002ACCC8() { return Unknown24; }
    void func_002ACCD0(int value) { Unknown20 = value; }
    int func_002ACCD8() { return Unknown20; }
    void func_002ACCE0(int value) { Unknown30 = value; }
    int func_002ACCE8() { return Unknown30; }
    int func_002ACD00() { return Unknown14; }
    int func_002ACD08() { return Unknown10; }
    t3Vector& func_002ACA88(const t3Vector& value);
    void func_002ACAA8(float x, float y, float z) { func_002ACA88(t3Vector(x, y, z)); }
    void func_002ACAD0(t3Vector* out) { *out = Unknown90; }
    t3Vector* func_002ACAF0() { return &Unknown90; }
    void func_002ACBA0(t4Vector* out) { *out = Unknown80; }
    t4Vector* func_002ACBB0() { return &Unknown80; }
    void func_002AC348(int index, const t4Vector& value);
    // Sets up a tween of the given kind to a target: Unknown20 = kind, Unknown28 = duration, Unknown2C = loop flag,
    // and resets Unknown18/24/30 (the update slot counts Unknown24 up to Unknown28). Callers pass a 0 or 1 loop flag.
    void func_002AC3B0(int kind, const t4Vector& target, int duration, int loop);
    void func_002ACC40(float x, float y, float z, float w) { unknownSlot9(tVec4F(x, y, z, w)); }
    void func_002ACB20(const t4Vector& value); // moves the thing so that its position becomes value
    void func_002ACB70(float x, float y, float z, float w) { func_002ACB20(t4Vector(x, y, z, w)); }

    /* 0x10 */ int Unknown10;
    /* 0x14 */ int Unknown14;
    /* 0x18 */ int Unknown18;
    /* 0x1C */ int Unknown1C;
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
      Unknown14(1),
      Unknown18(0),
      Unknown1C(0),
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

// The operators the front end runs over its things. Each calls one virtual slot of cFE3DThing on every node.
class cListFE3DUpdateOp : public cListOperator {
public:
    virtual void* onListNode(cListNode* pNode);
};

class cListFE3DRenderTextOp : public cListOperator {
public:
    virtual void* onListNode(cListNode* pNode);
};

struct t4Matrix;

// Copies a matrix, eight bytes at a time (0x002ABC18, outside this unit).
void func_002ABC18(t4Matrix* out, const t4Matrix* in);

class cListFE3DRenderOp : public cListOperator {
public:
    virtual void* onListNode(cListNode* pNode);

    /* 0x4 */ int Unknown4; // the address of the matrix to draw with; cFE3DThing's slot 10 takes it as an int
};

class cListFE3DResetActivityOp : public cListOperator {
public:
    virtual void* onListNode(cListNode* pNode);
};

class cListFE3DSkipActivityOp : public cListOperator {
public:
    virtual void* onListNode(cListNode* pNode);
};

class cListFE3DOffsetOp : public cListOperator {
public:
    virtual void* onListNode(cListNode* pNode);

    /* 0x10 */ t4Vector Offset;
};

// A thing that holds a list of things. Size 0xC4.
class cFE3DGroup : public cFE3DThing {
public:
    cFE3DGroup();
    virtual ~cFE3DGroup();
    virtual void destroyListNode();
    virtual void unknownSlot6();
    virtual void unknownSlot7();
    virtual void unknownSlot10(int value);
    virtual void unknownSlot11();
    virtual void unknownSlot12();
    virtual void unknownSlot13(const t4Vector& value);

    void func_002ABC60(cListNode* node);
    void func_002ABC68(cListNode* node);
    cListNode* func_002AC698();

    /* 0xA0 */ cList List;
};

inline cFE3DGroup::cFE3DGroup()
{
}

#endif /* UI_UIDEF_H */
