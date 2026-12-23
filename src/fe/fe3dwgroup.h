#ifndef FE_FE3DWGROUP_H
#define FE_FE3DWGROUP_H

#include "bx/appman.h"
#include "render/ps2graphicsman.h"

// Descriptive file name. Included by fe/fe3dstate.h, after cFE3DWidget; don't include it directly. Like ui/uilistops.h it has
// no #pragma interface, and its classes stand in the reverse of the copies' order.

// Operators the front end runs over its widgets. Each calls one virtual slot of the widget on every node.
class cListFE3DUpdateActivityOp : public cListOperator {
public:
    virtual void* onListNode(cListNode* pNode)
    {
        static_cast<cFE3DWidget*>(pNode)->updateActivity();
        return 0;
    }
};

#include "fe/fe3dstatebase.h"

// An operator the menu runs over its entries (fe/fe3dmenu).
class cListFE3DSetActiveDefaultStartDataOp : public cListOperator {
public:
    virtual void* onListNode(cListNode* pNode)
    {
        static_cast<cFE3DThing*>(pNode)->setActiveDefaultStartData();
        return 0;
    }
};

class cListFE3DFormatOp : public cListOperator {
public:
    virtual void* onListNode(cListNode* pNode)
    {
        static_cast<cFE3DWidget*>(pNode)->format();
        return 0;
    }
};

class cListFE3DOnInputOp : public cListOperator {
public:
    virtual void* onListNode(cListNode* pNode)
    {
        cFE3DWidget* widget = static_cast<cFE3DWidget*>(pNode);
        if (widget->onInput(Unknown4)) {
            return widget;
        }
        return 0;
    }

    /* 0x4 */ const tFE3DUnknown74* Unknown4; // the message handed to slot 28
};

// Descriptive name: lowers a limit to a smaller value. A min and max pair by reference, inferred: with these two
// written in cListFE3DGetExtentOp::onListNode it drops to 82.0%.
inline void lowerTo(float& limit, float value)
{
    if (value < limit) {
        limit = value;
    }
}

// Descriptive name: raises a limit to a larger value.
inline void raiseTo(float& limit, float value)
{
    if (value > limit) {
        limit = value;
    }
}

// Widens the extent so far by each widget's own.
class cListFE3DGetExtentOp : public cListOperator {
public:
    virtual void* onListNode(cListNode* pNode)
    {
        cFE3DWidget* widget = static_cast<cFE3DWidget*>(pNode);
        if (widget->Unknown14) {
            t4Vector low;
            t4Vector high;
            widget->getExtent(&low, &high);
            lowerTo(Unknown4->Vector.X, low.Vector.X);
            lowerTo(Unknown4->Vector.Y, low.Vector.Y);
            lowerTo(Unknown4->Vector.Z, low.Vector.Z);
            raiseTo(Unknown8->Vector.X, high.Vector.X);
            raiseTo(Unknown8->Vector.Y, high.Vector.Y);
            raiseTo(Unknown8->Vector.Z, high.Vector.Z);
        }
        return 0;
    }

    /* 0x4 */ t4Vector* Unknown4; // lower corner of the extent so far
    /* 0x8 */ t4Vector* Unknown8; // upper corner
};

// A widget that holds a list of widgets (the retail class has 40 slots; the overrides are the retail vtable's, at slots 0, 1,
// 6-8, 10-13, 21, 28, 36 and 39). The first copies are in _Unknown/tu_00268940. Members end at 0x134, rounded to 0x140 for
// alignment.
class cFE3DWGroup : public cFE3DWidget {
public:
    // Always inlined in retail, like the base's.
    cFE3DWGroup(cFE3DState* state = 0, cFE3DWidget* parent = 0) : cFE3DWidget(state, parent) {}
    virtual ~cFE3DWGroup() { destroyListNode(); }
    // Descriptive name: Adds the node to the end of the group's list.
    void addToEnd(cListNode* node) { List.addToEnd(node); }
    virtual void unknownSlot13(const t4Vector& value)
    {
        cListFE3DOffsetOp op;
        op.Offset = value;
        List.traverseFlat(&op);
        t4Vector offset = value;
        offset.Vector.W = 0.0f;
        Unknown80 += offset;
    }
    virtual void getExtent(t4Vector* min, t4Vector* max)
    {
        min->Vector.X = min->Vector.Y = min->Vector.Z = 9999.0f;
        max->Vector.X = max->Vector.Y = max->Vector.Z = -9999.0f;
        cListFE3DGetExtentOp op;
        op.Unknown4 = min;
        op.Unknown8 = max;
        List.traverseFlat(&op);
    }
    virtual void destroyListNode()
    {
        List.destroyList();
        cListNode::destroyListNode();
    }
    virtual void format()
    {
        cListFE3DFormatOp op;
        List.traverseFlat(&op);
    }
    virtual void render(int value)
    {
        if (Unknown14) {
            int saved = cAppMan::TheAppMan->Unknown724->GetDrawLayer();
            cAppMan::TheAppMan->Unknown724->SetDrawLayer(saved + Unknown70);
            cListFE3DRenderOp op;
            op.Unknown4 = value;
            List.traverseFlat(&op);
            cAppMan::TheAppMan->Unknown724->SetDrawLayer(saved);
        }
    }
    virtual void renderText()
    {
        if (Unknown14) {
            int saved = cAppMan::TheAppMan->Unknown724->GetDrawLayer();
            cAppMan::TheAppMan->Unknown724->SetDrawLayer(saved + Unknown70);
            cListFE3DRenderTextOp op;
            List.traverseFlat(&op);
            cAppMan::TheAppMan->Unknown724->SetDrawLayer(saved);
        }
    }
    virtual void update()
    {
        if (Unknown10) {
            cListFE3DUpdateOp op;
            List.traverseFlat(&op);
            updateActivity();
        }
    }
    virtual int onInput(const tFE3DUnknown74* message)
    {
        if (Unknown0A4) {
            return 0;
        }
        cListFE3DOnInputOp op;
        op.Unknown4 = message;
        if (List.traverseFlat(&op)) {
            return 1;
        }
        return 0;
    }
    virtual void skipActivity()
    {
        cListFE3DSkipActivityOp op;
        List.traverseFlat(&op);
        cFE3DThing::skipActivity();
    }
    virtual void resetActivity()
    {
        cListFE3DResetActivityOp op;
        List.traverseFlat(&op);
        cFE3DWidget::resetActivity();
    }
    virtual void updateActivity()
    {
        cListFE3DUpdateActivityOp op;
        List.traverseFlat(&op);
        cFE3DWidget::updateActivity();
    }
    // Descriptive name: Whether this is a widget group; 1 from cFE3DWGroup down.
    virtual int isGroup() { return 1; }

    /* 0x110 */ cList List;
};

#endif /* FE_FE3DWGROUP_H */
