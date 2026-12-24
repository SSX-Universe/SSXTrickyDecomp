#ifndef RENDER_PS2DRAWSTATE_INLINE_H
#define RENDER_PS2DRAWSTATE_INLINE_H

// Descriptive file name. tPS2DrawState's virtual function is inline: retail has it in render/bxps2tex and once more in
// render/ps2graphicsman (0x1EA138), each time with the type info behind it. The body is kept apart from the class because far more units
// include render/ps2graphicsman.h than have the class's name string in retail (23), and with the body all of them would get the string.
// In render/ps2graphicsman.cpp it comes before render/ps2graphicsman.h: retail has the copy behind cPS2GraphicsMan's functions.

#include "render/ps2drawstate.h"

inline void tPS2DrawState::func_001C71B0()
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

#endif /* RENDER_PS2DRAWSTATE_INLINE_H */
