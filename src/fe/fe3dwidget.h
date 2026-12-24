#ifndef FE_FE3DWIDGET_H
#define FE_FE3DWIDGET_H

#include "ui/uidef.h"
#include "fe/fe3dinput.h"

// cFE3DWidget. Descriptive file name.

// How a widget lies in its box: one bit for each side, and centred where neither side is set (descriptive names).
enum tFE3DAlign {
    kAlignCentre = 0,
    kAlignRight = 1,
    kAlignLeft = 2,
    kAlignTop = 4,
    kAlignBottom = 8,
};

class cFE3DState;

// Base of the widgets. The slot numbers follow doc/evidence/vtables_ntsc.tsv: slots 0-27 are cFE3DThing's,
// 28-39 are the widget's. Only the signatures the decompiled code shows are known; the rest are guesses.
// Size is 0x110 or less (cFE3DWGroup's list sits at 0x110).
class cFE3DWidget : public cFE3DThing {
public:
    // Always inlined in retail. The widgets with a default constructor of their own pass no state.
    cFE3DWidget(cFE3DState* state = 0, cFE3DWidget* parent = 0)
        : Focused(0),
          Static(0),
          Enabled(1),
          FocusedColour(1.0f, 0.953f, 0.729f, 0.106f),
          UnfocusedColour(1.0f, 1.0f, 1.0f, 1.0f),
          DisabledColour(1.0f, 0.5f, 0.5f, 0.5f),
          DisabledFocusedColour(1.0f, 0.5f, 0.5f, 0.5f),
          State(state),
          Parent(parent),
          Size(0.0f, 0.0f, 0.0f, 1.0f)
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
        gKeyMessage.Unknown00 = type;
        gKeyMessage.Index = value;
        gKeyMessage.Unknown3C = 1;
        onInput(&gKeyMessage);
    }
    // Descriptive name: Returns the widget at 0xF0 that owns this one.
    cFE3DWidget* getParent() { return Parent; }
    // Descriptive name: Returns the flag 0xA0 that setFocus (slot 29) stores.
    int isFocused() { return Focused; }
    // Descriptive name: Returns the flag 0xA4 that setStatic (slot 30) stores; menus skip static entries.
    int isStatic() { return Static; }
    // Descriptive name: Returns the flag 0xA8 that setEnabled (slot 31) stores.
    int isEnabled() { return Enabled; }
    // Descriptive name: Stores the focus flag and updates the colour.
    virtual void setFocus(int value)
    {
        Focused = value;
        updateColour();
    }
    // Descriptive name: Stores the static flag; menus skip static entries.
    virtual void setStatic(int value)
    {
        Static = value;
        updateColour();
    }
    // Descriptive name: Stores the enabled flag and updates the colour.
    virtual void setEnabled(int value)
    {
        Enabled = value;
        updateColour();
    }
    // Sets the widget's colour from its active and selected flags (unless it is running its 5th transition).
    // Descriptive name: Sets the colour that fits the focus and enabled flags, unless a colour tween runs.
    void updateColour()
    {
        if (Active && TweenKind == 5) {
            return;
        }
        if (Focused) {
            if (Enabled) {
                unknownSlot9(FocusedColour);
            } else {
                unknownSlot9(DisabledFocusedColour);
            }
        } else if (Enabled) {
            unknownSlot9(UnfocusedColour);
        } else {
            unknownSlot9(DisabledColour);
        }
    }
    // Descriptive name: Sets the colour used while the widget is focused and enabled.
    virtual void setFocusedColour(const tVec4F& value) { FocusedColour = value; }
    // Descriptive name: Sets the colour used while the widget is enabled without the focus.
    virtual void setUnfocusedColour(const tVec4F& value) { UnfocusedColour = value; }
    // Descriptive name: Sets the colour used while the widget is disabled without the focus.
    virtual void setDisabledColour(const tVec4F& value) { DisabledColour = value; }
    // Descriptive name: Sets the colour used while the widget is disabled and focused.
    virtual void setDisabledFocusedColour(const tVec4F& value) { DisabledFocusedColour = value; }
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
    virtual void unknownSlot37(t4Vector* out) { *out = Size; }
    virtual void unknownSlot38(const t4Vector& value) { Size = value; }
    // Descriptive name: Builds a vector from four floats and passes it to the virtual setSize (slot 38).
    void setSize(float x, float y, float z, float w) { unknownSlot38(t4Vector(x, y, z, w)); }
    // Descriptive name: Returns the screen that the widget belongs to.
    cFE3DState* getState() { return State; }
    // Descriptive name: Whether this is a widget; 1 from cFE3DWidget down.
    virtual int isWidget() { return 1; }
    virtual void format() {}

    // Descriptive name: Whether the widget has the focus.
    /* 0xA0 */ int Focused;
    // Descriptive name: Whether the widget can't be chosen.
    /* 0xA4 */ int Static;
    // Descriptive name: Whether the widget can be used.
    /* 0xA8 */ int Enabled;
    // Descriptive name: The colour of the widget while it has the focus.
    /* 0xAC */ tVec4F FocusedColour;
    // Descriptive name: The colour of the widget without the focus.
    /* 0xBC */ tVec4F UnfocusedColour;
    // Descriptive name: The colour of the widget while it is disabled.
    /* 0xCC */ tVec4F DisabledColour;
    // Descriptive name: The colour of the widget while it is disabled and has the focus.
    /* 0xDC */ tVec4F DisabledFocusedColour;
    // Descriptive name: The screen the widget belongs to.
    /* 0xEC */ cFE3DState* State;
    // Descriptive name: The widget it belongs to.
    /* 0xF0 */ cFE3DWidget* Parent; // the widget it belongs to
    /* 0xF4 */ char Unknown0F4[0xC];
    // Descriptive name: The width and height of the widget.
    /* 0x100 */ t4Vector Size; // size of the widget (slot 37 returns it, slot 38 sets it)
};

// Descriptive name: the widget's size by reference. No member of the class: retail has a copy of every inline member in
// fe/fe3dwidget and none of this one. c2PTrackLoad's slot 7 reads the bar's height through the address of the size, which
// retail keeps on the stack from the constructor on: with this getter the function matches, with the member or getHeight it is
// at 95.9%.
inline const t4Vector& getWidgetSize(const cFE3DWidget& widget) { return widget.Size; }

#endif /* FE_FE3DWIDGET_H */
