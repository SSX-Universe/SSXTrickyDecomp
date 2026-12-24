#ifndef UI_UILISTOPS_H
#define UI_UILISTOPS_H

#include "ui/uidef.h"

// Descriptive file name. No #pragma interface here: retail has the out-of-line copies of these functions in every object
// file that uses the classes, not in one alone. The classes stand in the reverse of the copies' order (0x002AB1E0 to
// 0x002AB820 in fe/fe3dstates_options is a complete set), because GCC writes the copies from the last class to the first.
// More operators follow in fe/fe3dwgroup.h. In retail every file with cListOperator's type
// name has those of all the operators here, in this order.

// Finds the thing with a hashed name. Size 0x8.
class cListFE3DFindHashNameOp : public cListOperator {
public:
    virtual void* onListNode(cListNode* pNode)
    {
        return static_cast<cFE3DThing*>(pNode)->Unknown74 == Hash ? pNode : 0;
    }

    /* 0x04 */ int Hash;
};

// Only its type name is in retail: nothing makes one, so its function and members are unknown.
class cListFE3DDestroyOp : public cListOperator {
};

// The operators the front end runs over its things. Each calls one virtual slot of cFE3DThing on every node.
class cListFE3DRenderOp : public cListOperator {
public:
    virtual void* onListNode(cListNode* pNode)
    {
        static_cast<cFE3DThing*>(pNode)->render(Unknown4);
        return 0;
    }

    /* 0x4 */ int Unknown4; // the address of the matrix to draw with; cFE3DThing's slot 10 takes it as an int
};

class cListFE3DRenderTextOp : public cListOperator {
public:
    virtual void* onListNode(cListNode* pNode)
    {
        static_cast<cFE3DThing*>(pNode)->renderText();
        return 0;
    }
};

class cListFE3DUpdateOp : public cListOperator {
public:
    virtual void* onListNode(cListNode* pNode)
    {
        static_cast<cFE3DThing*>(pNode)->update();
        return 0;
    }
};

// Only its type name is in retail, like cListFE3DDestroyOp's.
class cListFE3DVisibleOp : public cListOperator {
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
        static_cast<cFE3DThing*>(pNode)->skipActivity();
        return 0;
    }
};

class cListFE3DResetActivityOp : public cListOperator {
public:
    virtual void* onListNode(cListNode* pNode)
    {
        static_cast<cFE3DThing*>(pNode)->resetActivity();
        return 0;
    }
};

class cListFE3DUpdateActivityOp : public cListOperator {
public:
    virtual void* onListNode(cListNode* pNode)
    {
        static_cast<cFE3DThing*>(pNode)->updateActivity();
        return 0;
    }
};

// An operator the menu runs over its entries (fe/fe3dmenu).
class cListFE3DSetActiveDefaultStartDataOp : public cListOperator {
public:
    virtual void* onListNode(cListNode* pNode)
    {
        static_cast<cFE3DThing*>(pNode)->setActiveDefaultStartData();
        return 0;
    }
};

#endif /* UI_UILISTOPS_H */
