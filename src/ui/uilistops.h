#ifndef UI_UILISTOPS_H
#define UI_UILISTOPS_H

#include "ui/uidef.h"

// Descriptive file name. Inline functions have out-of-line copies in ui/uidef and _Unknown/tu_00269388 (#pragma
// implementation in the .cpp files); retail has more copies, in other units.
#pragma interface

// The operators the front end runs over its things. Each calls one virtual slot of cFE3DThing on every node.
class cListFE3DUpdateOp : public cListOperator {
public:
    virtual void* onListNode(cListNode* pNode)
    {
        static_cast<cFE3DThing*>(pNode)->unknownSlot12();
        return 0;
    }
};

class cListFE3DRenderTextOp : public cListOperator {
public:
    virtual void* onListNode(cListNode* pNode)
    {
        static_cast<cFE3DThing*>(pNode)->unknownSlot11();
        return 0;
    }
};

class cListFE3DRenderOp : public cListOperator {
public:
    virtual void* onListNode(cListNode* pNode)
    {
        static_cast<cFE3DThing*>(pNode)->unknownSlot10(Unknown4);
        return 0;
    }

    /* 0x4 */ int Unknown4; // the address of the matrix to draw with; cFE3DThing's slot 10 takes it as an int
};

class cListFE3DResetActivityOp : public cListOperator {
public:
    virtual void* onListNode(cListNode* pNode)
    {
        static_cast<cFE3DThing*>(pNode)->unknownSlot7();
        return 0;
    }
};

class cListFE3DSkipActivityOp : public cListOperator {
public:
    virtual void* onListNode(cListNode* pNode)
    {
        static_cast<cFE3DThing*>(pNode)->unknownSlot6();
        return 0;
    }
};

class cListFE3DOffsetOp : public cListOperator {
public:
    virtual void* onListNode(cListNode* pNode)
    {
        static_cast<cFE3DThing*>(pNode)->unknownSlot13(Offset);
        return 0;
    }

    /* 0x10 */ t4Vector Offset;
};

#endif /* UI_UILISTOPS_H */
