#ifndef FE_FE3DWIDGET_H
#define FE_FE3DWIDGET_H

#include "ui/uidef.h"
#include "_Unknown/tu_0026D1C0.h"

// cFE3DWidget. Descriptive file name. The files that use a widget outside the front end (ui/overlayman has a progress bar)
// include it without the list operators of ui/uilistops.h and fe/fe3dwgroup.h: retail has no names of those in their .rodata.

class cFE3DState;

// Base of the widgets. The slot numbers follow doc/evidence/vtables_ntsc.tsv: slots 0-27 are cFE3DThing's,
// 28-39 are the widget's. Only the signatures the decompiled code shows are known; the rest are guesses.
// Size is 0x110 or less (cFE3DWGroup's list sits at 0x110).
class cFE3DWidget : public cFE3DThing {
public:
    // Always inlined in retail. The widgets with a default constructor of their own pass no state.
    cFE3DWidget(cFE3DState* state = 0, cFE3DWidget* parent = 0)
        : Unknown0A0(0),
          Unknown0A4(0),
          Unknown0A8(1),
          Unknown0AC(1.0f, 0.953f, 0.729f, 0.106f),
          Unknown0BC(1.0f, 1.0f, 1.0f, 1.0f),
          Unknown0CC(1.0f, 0.5f, 0.5f, 0.5f),
          Unknown0DC(1.0f, 0.5f, 0.5f, 0.5f),
          Unknown0EC(state),
          Unknown0F0(parent),
          Unknown100(0.0f, 0.0f, 0.0f, 1.0f)
    {
        updateColour();
    }
    virtual ~cFE3DWidget() {}
    virtual void setActiveDefaultStartData();
    virtual void resetActivity();
    virtual void updateActivity();
    virtual int onInput(const tFE3DUnknown74* message) { return 0; }
    // Descriptive name: Passes a made-up input message to the widget's own onInput slot.
    void sendInput(int type, int value)
    {
        D_00347E10.Unknown00 = type;
        D_00347E10.Index = value;
        D_00347E10.Unknown3C = 1;
        onInput(&D_00347E10);
    }
    // Descriptive name: Returns the widget at 0xF0 that owns this one.
    cFE3DWidget* getParent() { return Unknown0F0; }
    // Descriptive name: Returns the flag 0xA0 that setFocus (slot 29) stores.
    int isFocused() { return Unknown0A0; }
    // Descriptive name: Returns the flag 0xA4 that setStatic (slot 30) stores; menus skip static entries.
    int isStatic() { return Unknown0A4; }
    // Descriptive name: Returns the flag 0xA8 that setEnabled (slot 31) stores.
    int isEnabled() { return Unknown0A8; }
    // Descriptive name: Stores the focus flag and updates the colour.
    virtual void setFocus(int value)
    {
        Unknown0A0 = value;
        updateColour();
    }
    // Descriptive name: Stores the static flag; menus skip static entries.
    virtual void setStatic(int value)
    {
        Unknown0A4 = value;
        updateColour();
    }
    // Descriptive name: Stores the enabled flag and updates the colour.
    virtual void setEnabled(int value)
    {
        Unknown0A8 = value;
        updateColour();
    }
    // Sets the widget's colour from its active and selected flags (unless it is running its 5th transition).
    // Descriptive name: Sets the colour that fits the focus and enabled flags, unless a colour tween runs.
    void updateColour()
    {
        if (Unknown10 && Unknown20 == 5) {
            return;
        }
        if (Unknown0A0) {
            if (Unknown0A8) {
                unknownSlot9(Unknown0AC);
            } else {
                unknownSlot9(Unknown0DC);
            }
        } else if (Unknown0A8) {
            unknownSlot9(Unknown0BC);
        } else {
            unknownSlot9(Unknown0CC);
        }
    }
    // Descriptive name: Sets the colour used while the widget is focused and enabled.
    virtual void setFocusedColour(const tVec4F& value) { Unknown0AC = value; }
    // Descriptive name: Sets the colour used while the widget is enabled without the focus.
    virtual void setUnfocusedColour(const tVec4F& value) { Unknown0BC = value; }
    // Descriptive name: Sets the colour used while the widget is disabled without the focus.
    virtual void setDisabledColour(const tVec4F& value) { Unknown0CC = value; }
    // Descriptive name: Sets the colour used while the widget is disabled and focused.
    virtual void setDisabledFocusedColour(const tVec4F& value) { Unknown0DC = value; }
    virtual void getExtent(t4Vector* min, t4Vector* max)
    {
        t4Vector size;
        min->x() = getPositionPtr()->Vector.X;
        min->y() = getPositionPtr()->Vector.Y;
        min->z() = getPositionPtr()->Vector.Z;
        unknownSlot37(&size);
        max->x() = getPositionPtr()->Vector.X + size.Vector.X;
        max->y() = getPositionPtr()->Vector.Y + size.Vector.Y;
        max->z() = getPositionPtr()->Vector.Z + size.Vector.Z;
    }
    virtual void unknownSlot37(t4Vector* out) { *out = Unknown100; }
    virtual void unknownSlot38(const t4Vector& value) { Unknown100 = value; }
    // Descriptive name: Builds a vector from four floats and passes it to the virtual setSize (slot 38).
    void setSize(float x, float y, float z, float w) { unknownSlot38(t4Vector(x, y, z, w)); }
    // Descriptive name: Returns the screen that the widget belongs to.
    cFE3DState* getState() { return Unknown0EC; }
    // Descriptive name: Whether this is a widget; 1 from cFE3DWidget down.
    virtual int isWidget() { return 1; }
    virtual void format() {}

    /* 0xA0 */ int Unknown0A0;
    /* 0xA4 */ int Unknown0A4;
    /* 0xA8 */ int Unknown0A8;
    /* 0xAC */ tVec4F Unknown0AC;
    /* 0xBC */ tVec4F Unknown0BC;
    /* 0xCC */ tVec4F Unknown0CC;
    /* 0xDC */ tVec4F Unknown0DC;
    /* 0xEC */ cFE3DState* Unknown0EC;
    /* 0xF0 */ cFE3DWidget* Unknown0F0; // the widget it belongs to
    /* 0xF4 */ char Unknown0F4[0xC];
    /* 0x100 */ t4Vector Unknown100; // size of the widget (slot 37 returns it, slot 38 sets it)
};

// Descriptive name: the widget's size by reference. No member of the class: retail has a copy of every inline member in
// _Unknown/tu_002AD250 and none of this one. c2PTrackLoad's slot 7 reads the bar's height through the address of the size, which
// retail keeps on the stack from the constructor on: with this getter the function matches, with the member or getHeight it is
// at 95.9%.
inline const t4Vector& getWidgetSize(const cFE3DWidget& widget) { return widget.Unknown100; }

#endif /* FE_FE3DWIDGET_H */
