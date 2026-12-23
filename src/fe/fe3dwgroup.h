#ifndef FE_FE3DWGROUP_H
#define FE_FE3DWGROUP_H

// Descriptive file name. Included by fe/fe3dstate.h, after cFE3DWidget; don't include it directly. Like ui/uilistops.h it has
// no #pragma interface, and its classes stand in the reverse of the copies' order.

// Operators the front end runs over its widgets. Each calls one virtual slot of the widget on every node.
class cListFE3DUpdateActivityOp : public cListOperator {
public:
    virtual void* onListNode(cListNode* pNode)
    {
        static_cast<cFE3DWidget*>(pNode)->unknownSlot8();
        return 0;
    }
};

class cListFE3DFormatOp : public cListOperator {
public:
    virtual void* onListNode(cListNode* pNode)
    {
        static_cast<cFE3DWidget*>(pNode)->unknownSlot39();
        return 0;
    }
};

class cListFE3DOnInputOp : public cListOperator {
public:
    virtual void* onListNode(cListNode* pNode)
    {
        cFE3DWidget* widget = static_cast<cFE3DWidget*>(pNode);
        if (widget->unknownSlot28(Unknown4)) {
            return widget;
        }
        return 0;
    }

    /* 0x4 */ const int* Unknown4; // the message handed to slot 28
};

// Descriptive name: lowers a limit to a smaller value. Inlined in retail: with this and raiseTo written in place,
// cListFE3DGetExtentOp's function drops to 82.0%.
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
            t3Vector low;
            t3Vector high;
            widget->unknownSlot36(&low, &high);
            lowerTo(Unknown4->Vector.X, low.Vector.X);
            lowerTo(Unknown4->Vector.Y, low.Vector.Y);
            lowerTo(Unknown4->Vector.Z, low.Vector.Z);
            raiseTo(Unknown8->Vector.X, high.Vector.X);
            raiseTo(Unknown8->Vector.Y, high.Vector.Y);
            raiseTo(Unknown8->Vector.Z, high.Vector.Z);
        }
        return 0;
    }

    /* 0x4 */ t3Vector* Unknown4; // lower corner of the extent so far
    /* 0x8 */ t3Vector* Unknown8; // upper corner
};

#endif /* FE_FE3DWGROUP_H */
