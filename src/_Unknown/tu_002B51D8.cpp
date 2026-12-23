#include "common.h"
#ifdef SKIP_ASM
#include "fe/fe3dmenu.h"

class cFE3DWList : public cFE3DMenu {
public:
    virtual ~cFE3DWList();
    virtual void destroyListNode();
    virtual void unknownSlot5();
    virtual void unknownSlot12();
    virtual int unknownSlot17();
    virtual void unknownSlot41();
    virtual void unknownSlot42();
    virtual void unknownSlot43(int index);
    void func_002B5668(cFE3DWidget* previous, cFE3DWidget* current, int direction);

    /* 0x190 */ int Unknown190;
    /* 0x194 */ cFE3DWidget* Unknown194;
    /* 0x198 */ cFE3DWidget* Unknown198;
    /* 0x19C */ int Unknown19C;
    /* 0x1A0 */ int Unknown1A0;
};
#endif

INCLUDE_ASM("_Unknown/tu_002B51D8", func_002B51D8);

INCLUDE_ASM("_Unknown/tu_002B51D8", func_002B5668__10cFE3DWListP11cFE3DWidgetT1i);

INCLUDE_ASM("_Unknown/tu_002B51D8", func_002B5958);

INCLUDE_ASM("_Unknown/tu_002B51D8", unknownSlot12__10cFE3DWList);
#ifdef SKIP_ASM
void cFE3DWList::unknownSlot12()
{
    cFE3DMenu::unknownSlot12();
    if (Unknown194) {
        Unknown194->unknownSlot12();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002B51D8", func_002B5A78);

INCLUDE_ASM("_Unknown/tu_002B51D8", func_002B5C80);

INCLUDE_ASM("_Unknown/tu_002B51D8", unknownSlot41__10cFE3DWList);
#ifdef SKIP_ASM
void cFE3DWList::unknownSlot41()
{
    cFE3DWidget* previous = Unknown140;
    cFE3DMenu::unknownSlot41();
    if (previous != Unknown140) {
        func_002B5668(previous, Unknown140, 1);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002B51D8", unknownSlot42__10cFE3DWList);
#ifdef SKIP_ASM
void cFE3DWList::unknownSlot42()
{
    cFE3DWidget* previous = Unknown140;
    cFE3DMenu::unknownSlot42();
    if (previous != Unknown140) {
        func_002B5668(previous, Unknown140, -1);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002B51D8", func_002B5EF0);

INCLUDE_ASM("_Unknown/tu_002B51D8", func_002B60F0);

INCLUDE_ASM("_Unknown/tu_002B51D8", func_002B6210);

INCLUDE_ASM("_Unknown/tu_002B51D8", func_002B64B8);

INCLUDE_ASM("_Unknown/tu_002B51D8", unknownSlot17__10cFE3DWList);
#ifdef SKIP_ASM
int cFE3DWList::unknownSlot17()
{
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B51D8", unknownSlot43__10cFE3DWListi);
#ifdef SKIP_ASM
void cFE3DWList::unknownSlot43(int index)
{
    cList& entries = List;
    cFE3DWidget* previous = Unknown140;
    cFE3DWidget* widget = static_cast<cFE3DWidget*>(entries.getByIndex(index));
    if (widget) {
        if (Unknown140) {
            Unknown140->unknownSlot29(0);
        }
        if (Unknown0A0) {
            widget->unknownSlot29(1);
        }
        Unknown140 = widget;
    }
    if (Unknown190 == 2) {
        func_002B5668(static_cast<cFE3DWidget*>(entries.first()), Unknown140, 1);
    } else if (Unknown190 != 1 && Unknown140 != previous) {
        func_002B5668(previous, Unknown140, 1);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002B51D8", destroyListNode__10cFE3DWList);
#ifdef SKIP_ASM
void cFE3DWList::destroyListNode()
{
    if (Unknown194) {
        delete Unknown194;
    }
    Unknown194 = 0;
    cFE3DMenu::destroyListNode();
    Unknown1A0 = 0;
    Unknown198 = 0;
    Unknown19C = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B51D8", unknownSlot5__10cFE3DWList);
#ifdef SKIP_ASM
void cFE3DWList::unknownSlot5()
{
    cFE3DMenu::unknownSlot5();
    if (Unknown194) {
        Unknown194->unknownSlot5();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002B51D8", func_002B6720);

INCLUDE_ASM("_Unknown/tu_002B51D8", func_002B67F8);

INCLUDE_ASM("_Unknown/tu_002B51D8", func_002B6800);

INCLUDE_ASM("_Unknown/tu_002B51D8", func_002B6808);

INCLUDE_ASM("_Unknown/tu_002B51D8", func_002B6810);

INCLUDE_ASM("_Unknown/tu_002B51D8", func_002B6818);

INCLUDE_ASM("_Unknown/tu_002B51D8", func_002B6830);

INCLUDE_ASM("_Unknown/tu_002B51D8", _$_10cFE3DWList);
#ifdef SKIP_ASM
cFE3DWList::~cFE3DWList()
{
    destroyListNode();
}
#endif
