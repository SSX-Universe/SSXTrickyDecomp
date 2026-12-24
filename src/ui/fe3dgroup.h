#ifndef UI_FE3DGROUP_H
#define UI_FE3DGROUP_H

// Descriptive file name. Apart from ui/uidef.h, as the inline members use the operators of ui/uilistops.h. ui/uidef.cpp has the rest.
#include "ui/uilistops.h"

// A thing that holds a list of things. Size 0xC4.
class cFE3DGroup : public cFE3DThing {
public:
    cFE3DGroup()
    {
    }
    virtual ~cFE3DGroup() { destroyListNode(); }
    virtual void destroyListNode();
    // Descriptive name: Returns the first node of the group's list.
    cListNode* first() { return List.first(); }
    virtual void unknownSlot13(const t4Vector& value)
    {
        cListFE3DOffsetOp op;
        op.Offset = value;
        List.traverseFlat(&op);
        t4Vector offset = value;
        offset.Vector.W = 0.0f;
        Unknown80 += offset;
    }
    virtual void render(int value);
    virtual void renderText();
    virtual void update();
    virtual void skipActivity()
    {
        cListFE3DSkipActivityOp op;
        List.traverseFlat(&op);
        cFE3DThing::skipActivity();
    }

    // Descriptive name: Adds the node to the front of the group's list.
    void addToFront(cListNode* node);
    // Descriptive name: Adds the node to the end of the group's list.
    void addToEnd(cListNode* node);
    virtual void resetActivity()
    {
        cListFE3DResetActivityOp op;
        List.traverseFlat(&op);
        cFE3DThing::resetActivity();
    }

    /* 0xA0 */ cList List;
};

#endif /* UI_FE3DGROUP_H */
