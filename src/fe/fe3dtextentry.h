#ifndef FE_FE3DTEXTENTRY_H
#define FE_FE3DTEXTENTRY_H

#include "fe/fe3dstate.h"
#include "fe/fe3dwidgets.h"
#include "realmem.h"

// Descriptive file name. The entries with an icon, and the inline constructors of all four kinds of entry; they need both
// headers above. The order of the constructors is that of their strings in retail's .rodata (of
// fe/fe3dstates_options). They are inside SKIP_ASM, because the strings of an inline function reach .rodata even when
// nothing calls it.

// An entry with text (42 slots). Like the group it is in a header without #pragma interface: ~cFE3DWTextEntry has copies in
// four object files.
class cFE3DWTextEntry : public cFE3DWEntry {
public:
    cFE3DWTextEntry(cFE3DState* state, cFE3DWidget* parent, cFont* font);
    virtual ~cFE3DWTextEntry() {}
    virtual int func_00275DC0() { return 1; }
    // Descriptive name: whether this is an entry with text.
    virtual int isTextEntry() { return 1; }
    void setText(const unsigned short* text);
    void setText(const char* text);
    void setText(int id);
};

class cFE3DIconEntry : public cFE3DWEntry {
public:
    cFE3DIconEntry(cFE3DState* state, cFE3DWidget* parent);
    virtual ~cFE3DIconEntry() {}
    // Descriptive name: Whether this is an icon; 1 from cFE3DIcon down.
    virtual int isIcon() { return 1; }
    virtual int unknownSlot40() { return 1; }
};

class cFE3DIconText : public cFE3DIconEntry {
public:
    cFE3DIconText(cFE3DState* state, cFE3DWidget* parent, cFont* font);
    virtual ~cFE3DIconText() {}
    // Descriptive name: Whether this is an icon; 1 from cFE3DIcon down.
    virtual int isIcon() { return 1; }
    virtual int unknownSlot41() { return 1; }
    // Descriptive name: Whether this is an entry with a widget; 1 from cFE3DWEntry down.
    virtual int isEntry() { return 1; }
};

// A text entry with an icon (43 slots).
class cFE3DTextIcon : public cFE3DWTextEntry {
public:
    cFE3DTextIcon(cFE3DState* state, cFE3DWidget* parent, cFont* font);
    virtual ~cFE3DTextIcon() {}
    // Descriptive name: sets the icon and its size.
    void setIcon(int icon, float x, float y) { static_cast<cFE3DIcon*>(Widget)->setIcon(x, y, icon); }
    // Descriptive name: Whether this is an icon; 1 from cFE3DIcon down.
    virtual int isIcon() { return 1; }
    virtual int func_00275DC0() { return 1; }
    // Descriptive name: whether this is text with an icon.
    virtual int isTextIcon() { return 1; }
    // Descriptive name: Whether this is an entry with a widget; 1 from cFE3DWEntry down.
    virtual int isEntry() { return 1; }
};

#ifdef SKIP_ASM
// An entry of the button help bar: a line of text, and for cFE3DTextIcon a button's icon beside it.
inline cFE3DWTextEntry::cFE3DWTextEntry(cFE3DState* state, cFE3DWidget* parent, cFont* font)
    : cFE3DWEntry(state, parent, kAlignLeft, kAlignTop | kAlignLeft)
{
    setEntry(new ("f3txtNTRY", 0) cFE3DWSingleLineText(state, parent, font));
}

// Descriptive name: no symbol is known for these two. Inlined in cFE3DStateRiderProfile::createRecordsPage: with the
// call written in place, the sum for the text's address has its operands the other way round.
inline void cFE3DWTextEntry::setText(const unsigned short* text)
{
    static_cast<cFE3DWSingleLineText*>(Entry)->setUnicodeString(text);
}

inline void cFE3DWTextEntry::setText(const char* text)
{
    static_cast<cFE3DWSingleLineText*>(Entry)->setAsciiString(text);
}

// Descriptive name, like the two above: the text of a string id. Retail reads an id out of an array before it sets up the call
// (the stat loops of onCreateScreen of cFE3DStateCustomBoard and cFE3DStateCharacterSelect), as an argument of an inline is.
inline void cFE3DWTextEntry::setText(int id)
{
    static_cast<cFE3DWSingleLineText*>(Entry)->setUnicodeStringByID(id);
}

inline cFE3DIconEntry::cFE3DIconEntry(cFE3DState* state, cFE3DWidget* parent)
    : cFE3DWEntry(state, parent, kAlignLeft, kAlignTop | kAlignLeft)
{
    setEntry(new ("f3icnNTRY", 0) cFE3DIcon(state, parent));
}

inline cFE3DIconText::cFE3DIconText(cFE3DState* state, cFE3DWidget* parent, cFont* font)
    : cFE3DIconEntry(state, parent)
{
    setWidget(new ("f3icnTXTntry", 0) cFE3DWSingleLineText(state, parent, font));
    Entry->setSize(15.0f, 15.0f, 0.0f, 0.0f);
    setSize(18.0f, 15.0f, 0.0f, 0.0f);
}

inline cFE3DTextIcon::cFE3DTextIcon(cFE3DState* state, cFE3DWidget* parent, cFont* font)
    : cFE3DWTextEntry(state, parent, font)
{
    cFE3DIcon* icon = new ("f3txtICNntr", 0) cFE3DIcon(state, parent);
    setWidget(icon);
    icon->setSize(15.0f, 15.0f, 0.0f, 0.0f);
}
#endif

#endif /* FE_FE3DTEXTENTRY_H */
