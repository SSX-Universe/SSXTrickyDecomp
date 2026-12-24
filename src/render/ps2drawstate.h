#ifndef RENDER_PS2DRAWSTATE_H
#define RENDER_PS2DRAWSTATE_H

// Descriptive file name.

// The state of one GS draw call that the draw state manager (render/ps2drawstateman.h) compares and caches (0x1C bytes; the
// vtable pointer is at 0x18, its one virtual resets the state). Only the offsets are known. Which members are
// bit-fields shows in the order the compiler stores them against the bool flags (they do not alias, plain bytes do).
class tPS2DrawState {
public:
    // Descriptive name: sets every field to its default.
    // resets every field to its default, 0xFFFF the two at 8 and 0xA (inline: retail has it in render/bxps2tex and
    // render/ps2graphicsman)
    virtual void setDefaults();
    /* 0x00 */ unsigned long* Unknown00; // the packet that sets the shader up, 0 for none
    /* 0x04 */ unsigned short Unknown04;
    /* 0x06 */ int Unknown06 : 16;
    /* 0x08 */ short Unknown08;
    /* 0x0A */ short Unknown0A;
    /* 0x0C */ unsigned char Unknown0C;
    /* 0x0D */ unsigned char Unknown0D;
    /* 0x0E */ unsigned int Unknown0E : 8;
    /* 0x0F */ unsigned int Unknown0F : 8;
    /* 0x10 */ unsigned int Unknown10 : 8; // the shader: which microprogram draws (its stores alias the ints, unlike a byte's)
    /* 0x11 */ unsigned int Unknown11 : 8;
    /* 0x12 */ unsigned int Unknown12 : 8;
    /* 0x13 */ unsigned int Unknown13 : 8;
    /* 0x14 */ unsigned char Unknown14;
    /* 0x15 */ unsigned int Unknown15 : 8;
    /* 0x16 */ unsigned int Unknown16 : 8;
    /* 0x17 */ unsigned int Unknown17 : 8;
};

inline void tPS2DrawState::setDefaults()
{
    Unknown0F = 3;
    Unknown12 = 1;
    Unknown13 = 2;
    Unknown06 = 12;
    Unknown0E = 0;
    Unknown04 = 0;
    Unknown10 = 0;
    Unknown00 = 0;
    Unknown11 = 0;
    Unknown14 = 0;
    Unknown15 = 0;
    Unknown0C = 0;
    Unknown16 = 0;
    Unknown17 = 0;
    Unknown0D = 0;
    Unknown08 = -1;
    Unknown0A = -1;
}

#endif /* RENDER_PS2DRAWSTATE_H */
