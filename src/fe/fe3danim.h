#ifndef FE_FE3DANIM_H
#define FE_FE3DANIM_H

#pragma interface

#include "ui/uidef.h"
#include "math/vector.h"

class cAIUnknownView;

// The front end's animation, camera and geometry things (unit `_Unknown/tu_00269B08`). The class names, bases and
// the 28 or 29 vtable slots come from the RTTI; SSX 3 has no 3D front end, so the member names are placeholders.
// Every virtual an override replaces keeps the base slot's name (cFE3DThing's `unknownSlotN`). Inline functions have
// out-of-line copies in the unit (`#pragma implementation` in its .cpp), in declaration order.

// An animation that drives another thing. Size 0xB0. The time (0xA0) steps by the rate (0xA8) in slot 12; the
// rate is the reciprocal of the length (0xA4) in frames.
class cFE3DAnim : public cFE3DThing {
public:
    cFE3DAnim();
    virtual ~cFE3DAnim() {}
    virtual void unknownSlot12();

    void func_00269EA0();
    void func_0026C980(cFE3DThing* value) { Unknown0AC = value; }
    void func_0026C988(float value) { Unknown0A0 = value; }
    float func_0026C990() { return Unknown0A0; }
    void func_0026C998(float value) { Unknown0A4 = value; }

    /* 0xA0 */ float Unknown0A0;
    /* 0xA4 */ float Unknown0A4;
    /* 0xA8 */ float Unknown0A8;
    /* 0xAC */ cFE3DThing* Unknown0AC; // the thing the animation moves; the animation itself when 0
};

// Moves its target between two positions. Size 0xD0.
class cFE3DAnimTranslate : public cFE3DAnim {
public:
    cFE3DAnimTranslate();
    virtual ~cFE3DAnimTranslate();
    virtual void unknownSlot10(int value);

    void func_0026C668(const t4Vector& from, const t4Vector& to)
    {
        Unknown0B0 = from;
        Unknown0C0 = to;
    }

    /* 0xB0 */ t4Vector Unknown0B0;
    /* 0xC0 */ t4Vector Unknown0C0;
};

// Turns its target between two rotations. Size 0xD0.
class cFE3DAnimRotate : public cFE3DAnim {
public:
    cFE3DAnimRotate();
    virtual ~cFE3DAnimRotate();
    virtual void unknownSlot10(int value);
    virtual void unknownSlot12();

    void func_0026C7E0(const t3Vector& from, const t3Vector& to)
    {
        Unknown0B0 = from;
        Unknown0BC = to;
    }

    /* 0xB0 */ t3Vector Unknown0B0;
    /* 0xBC */ t3Vector Unknown0BC;
};

// What a scripted camera plays (unnamed; only the members the camera reads are declared).
struct tFE3DCameraScript {
    /* 0x00 */ char Unknown00[0x10];
    /* 0x10 */ float Unknown10;
    /* 0x14 */ int Unknown14;
    /* 0x18 */ int Unknown18;
};

// Base of the cameras: the field of view and the near and far planes. Size 0xB0 (29 slots; slot 28 is new).
class cFE3DCamera : public cFE3DThing {
public:
    cFE3DCamera();
    virtual ~cFE3DCamera() { destroyListNode(); }
    virtual void unknownSlot10(int value);
    virtual int unknownSlot28() { return 1; }

    void func_0026A5D0(const cAIUnknownView* view);
    void func_0026C5A0(float value) { Unknown0A8 = value; }
    float func_0026C5A8() { return Unknown0A8; }
    void func_0026C5B0(float value) { Unknown0A4 = value; }
    float func_0026C5B8() { return Unknown0A4; }
    void func_0026C5C0(float value) { Unknown0A0 = value; }
    float func_0026C5C8() { return Unknown0A0; }

    /* 0xA0 */ float Unknown0A0; // field of view (a quarter of pi at first)
    /* 0xA4 */ float Unknown0A4; // near plane (20.0)
    /* 0xA8 */ float Unknown0A8; // far plane (20000.0)
};

// A camera that plays a script. Size 0xC0.
class cFE3DCameraScripted : public cFE3DCamera {
public:
    cFE3DCameraScripted();
    virtual ~cFE3DCameraScripted() { destroyListNode(); }
    virtual void destroyListNode();
    virtual void unknownSlot10(int value);
    virtual void unknownSlot12();
    virtual int unknownSlot28() { return Unknown0B8; }

    void func_0026AC30();
    void func_0026B2F0(int index);
    int func_0026C4F8() { return Unknown0B4; }

    /* 0xB0 */ tFE3DCameraScript* Unknown0B0;
    /* 0xB4 */ int Unknown0B4;
    /* 0xB8 */ int Unknown0B8;
};

// A camera that holds a scripted camera (at 0xC0) and forwards to the one it is using. Size 0x190.
class cFE3DCameraCombined : public cFE3DCamera {
public:
    cFE3DCameraCombined();
    virtual ~cFE3DCameraCombined() { destroyListNode(); }
    virtual void unknownSlot10(int value);
    virtual void unknownSlot12();
    virtual int unknownSlot28();

    void func_0026B4E8(char index);
    void func_0026B760(char index);
    void func_0026B8A8(char index);
    void func_0026B9F0(char index);
    void func_0026BB38(int flag);
    void func_0026BCB8(int flag);
    int func_0026BE38(int value);
    void func_0026C090(char index);
    void func_0026C1A8(char index);
    void func_0026C2C0();
    void func_0026C370(int index);
    char func_0026C428() { return Unknown185; }
    void func_0026C430() { Scripted.func_0026AC30(); }
    int func_0026C438() { return Current == &Scripted; }

    /* 0xB0 */ cFE3DCamera* Current;
    /* 0xC0 */ cFE3DCameraScripted Scripted;
    /* 0x180 */ int Unknown180;
    /* 0x184 */ char Unknown184;
    /* 0x185 */ char Unknown185;
};

// Placeholder for what a geometry thing draws (unnamed): a matrix first, then two more members.
class tFE3DGeometryModel {
public:
    /* 0x00 */ char Unknown00[0xC0];
    /* 0xC0 */ int UnknownC0;
};

// A thing that draws a model. Size 0xB0.
class cFE3DGeometry : public cFE3DThing {
public:
    cFE3DGeometry();
    virtual ~cFE3DGeometry() {}
    virtual void unknownSlot10(int value);

    /* 0xA0 */ tFE3DGeometryModel* Unknown0A0;
};

// A geometry thing that plays a movie; 0xB0 is the stream handle (-1 when closed). Size 0xB0 or more.
class cFE3DMovieGeometry : public cFE3DGeometry {
public:
    cFE3DMovieGeometry();
    virtual ~cFE3DMovieGeometry();
    virtual void unknownSlot10(int value);

    void func_00269C70(int file);
    void func_00269CC8();

    /* 0xB0 */ int Unknown0B0;
};

#endif /* FE_FE3DANIM_H */
