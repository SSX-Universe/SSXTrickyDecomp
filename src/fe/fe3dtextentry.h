#ifndef FE_FE3DTEXTENTRY_H
#define FE_FE3DTEXTENTRY_H

#include "fe/fe3dstate.h"
#include "fe/fe3dwidgets.h"
#include "realmem.h"

// Descriptive file name. The inline constructors of cFE3DWTextEntry and cFE3DTextIcon; they need both headers above. All of
// it is inside SKIP_ASM, because the strings of an inline function reach .rodata even when nothing calls it.
#ifdef SKIP_ASM
// An entry of the button help bar: a line of text, and for cFE3DTextIcon a button's icon beside it.
inline cFE3DWTextEntry::cFE3DWTextEntry(cFE3DState* state, cFE3DWidget* parent, int font)
    : cFE3DWEntry(state, parent, 2, 6)
{
    func_002B3300(new ("f3txtNTRY", 0) cFE3DWSingleLineText(state, parent, font));
}

inline cFE3DTextIcon::cFE3DTextIcon(cFE3DState* state, cFE3DWidget* parent, int font)
    : cFE3DWTextEntry(state, parent, font)
{
    cFE3DIcon* icon = new ("f3txtICNntr", 0) cFE3DIcon(state, parent);
    func_002B32A8(icon);
    icon->func_002AD7E8(15.0f, 15.0f, 0.0f, 0.0f);
}
#endif

#endif /* FE_FE3DTEXTENTRY_H */
