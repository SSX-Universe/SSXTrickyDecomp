#ifndef UI_UILISTOPS_H
#define UI_UILISTOPS_H

#include "ui/uidef.h"

// Descriptive file name. No #pragma interface here: retail has the out-of-line copies of these functions in every object
// file that uses the classes, not in one alone. The classes stand in the reverse of the copies' order (0x002AB1E0 to
// 0x002AB820 in fe/fe3dstates_options is a complete set), because GCC writes the copies from the last class to the first.
// The operators for widgets follow in fe/fe3dwgroup.h.

// Visits list nodes (the cListFE3D...Op classes).
class cListOperator {
public:
    virtual ~cListOperator() {}
    virtual void* onListNode(cListNode* pNode) = 0;
};

// The operators the front end runs over its things. Each calls one virtual slot of cFE3DThing on every node.
class cListFE3DRenderOp : public cListOperator {
public:
    virtual void* onListNode(cListNode* pNode)
    {
        static_cast<cFE3DThing*>(pNode)->unknownSlot10(Unknown4);
        return 0;
    }

    /* 0x4 */ int Unknown4; // the address of the matrix to draw with; cFE3DThing's slot 10 takes it as an int
};

class cListFE3DRenderTextOp : public cListOperator {
public:
    virtual void* onListNode(cListNode* pNode)
    {
        static_cast<cFE3DThing*>(pNode)->unknownSlot11();
        return 0;
    }
};

class cListFE3DUpdateOp : public cListOperator {
public:
    virtual void* onListNode(cListNode* pNode)
    {
        static_cast<cFE3DThing*>(pNode)->unknownSlot12();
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

class cListFE3DSkipActivityOp : public cListOperator {
public:
    virtual void* onListNode(cListNode* pNode)
    {
        static_cast<cFE3DThing*>(pNode)->unknownSlot6();
        return 0;
    }
};

class cListFE3DResetActivityOp : public cListOperator {
public:
    virtual void* onListNode(cListNode* pNode)
    {
        static_cast<cFE3DThing*>(pNode)->unknownSlot7();
        return 0;
    }
};

#endif /* UI_UILISTOPS_H */
