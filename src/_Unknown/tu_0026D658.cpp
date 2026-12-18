#include "fe/fe3dmenu.h"
#include "fe/fe3dstates_character.h"

INCLUDE_ASM("_Unknown/tu_0026D658", unknownSlot40__9cFE3DMenuP9cListNode);
#ifdef SKIP_ASM
void cFE3DMenu::unknownSlot40(cListNode* pNode)
{
    List.addToEnd(pNode);
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D658", unknownSlot39__9cFE3DMenu);

INCLUDE_ASM("_Unknown/tu_0026D658", func_0026D8C8__9cFE3DMenu);

INCLUDE_ASM("_Unknown/tu_0026D658", func_0026DD60);

INCLUDE_ASM("_Unknown/tu_0026D658", func_0026DF58);

INCLUDE_ASM("_Unknown/tu_0026D658", func_0026E150);

INCLUDE_ASM("_Unknown/tu_0026D658", func_0026E538__9cFE3DMenuP9cListNode);
#ifdef SKIP_ASM
cListNode* cFE3DMenu::func_0026E538(cListNode* pNode)
{
    cListNode* node = pNode->Next;
    while (node->isSentinel() || static_cast<cFE3DWidget*>(node)->Unknown14 == 0 ||
           static_cast<cFE3DWidget*>(node)->Unknown0A4 != 0) {
        if (node->isSentinel()) {
            if (Unknown158 == 0) {
                return pNode;
            }
            node = List.first();
        } else {
            node = node->Next;
        }
    }
    return node;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D658", func_0026E5C8__9cFE3DMenuP9cListNode);
#ifdef SKIP_ASM
cListNode* cFE3DMenu::func_0026E5C8(cListNode* pNode)
{
    cListNode* node = pNode->Prev;
    while (node->isSentinel() || static_cast<cFE3DWidget*>(node)->Unknown14 == 0 ||
           static_cast<cFE3DWidget*>(node)->Unknown0A4 != 0) {
        if (node->isSentinel()) {
            if (Unknown158 == 0) {
                return pNode;
            }
            node = List.last();
        } else {
            node = node->Prev;
        }
    }
    return node;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D658", unknownSlot41__9cFE3DMenu);
#ifdef SKIP_ASM
// 97.4%, see doc/problematic_functions.md
void cFE3DMenu::unknownSlot41()
{
    cListNode* node;
    if (Unknown13C) {
        node = func_0026E5C8(Unknown140);
    } else {
        node = func_0026E538(Unknown140);
    }
    if (node == Unknown140) {
        if (D_00337C58->Unknown734) {
            D_00337C58->Unknown734->UnknownA4->unknownSlot9(Unknown110[0]);
        }
        return;
    }
    if (D_00337C58->Unknown734) {
        D_00337C58->Unknown734->UnknownA4->unknownSlot9(Unknown110[1]);
    }
    Unknown140->unknownSlot29(0);
    if (Unknown0EC) {
        Unknown0EC->func_002758C0(Unknown140, static_cast<cFE3DWidget*>(node));
    }
    cFE3DThing* thing = Unknown14C;
    Unknown140 = static_cast<cFE3DWidget*>(node);
    if (thing) {
        thing->unknownSlot7();
        thing->unknownSlot3(1);
    }
    func_0026D8C8();
    Unknown140->unknownSlot29(1);
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D658", unknownSlot42__9cFE3DMenu);
#ifdef SKIP_ASM
// 97.4%, see doc/problematic_functions.md
void cFE3DMenu::unknownSlot42()
{
    cListNode* node;
    if (Unknown13C) {
        node = func_0026E538(Unknown140);
    } else {
        node = func_0026E5C8(Unknown140);
    }
    if (node == Unknown140) {
        if (D_00337C58->Unknown734) {
            D_00337C58->Unknown734->UnknownA4->unknownSlot9(Unknown110[0]);
        }
        return;
    }
    if (D_00337C58->Unknown734) {
        D_00337C58->Unknown734->UnknownA4->unknownSlot9(Unknown110[1]);
    }
    Unknown140->unknownSlot29(0);
    if (Unknown0EC) {
        Unknown0EC->func_002758C0(Unknown140, static_cast<cFE3DWidget*>(node));
    }
    cFE3DThing* thing = Unknown148;
    Unknown140 = static_cast<cFE3DWidget*>(node);
    if (thing) {
        thing->unknownSlot7();
        thing->unknownSlot3(1);
    }
    func_0026D8C8();
    Unknown140->unknownSlot29(1);
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D658", unknownSlot5__9cFE3DMenu);
#ifdef SKIP_ASM
void cFE3DMenu::unknownSlot5()
{
    cListFE3DSetActiveDefaultStartDataOp op;
    List.func_002AC220(&op);
    cFE3DWidget::unknownSlot5();
    if (Unknown148) {
        Unknown148->unknownSlot5();
    }
    if (Unknown14C) {
        Unknown14C->unknownSlot5();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D658", unknownSlot7__9cFE3DMenu);
#ifdef SKIP_ASM
void cFE3DMenu::unknownSlot7()
{
    cListFE3DResetActivityOp op;
    List.func_002AC220(&op);
    cFE3DWidget::unknownSlot7();
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D658", destroyListNode__9cFE3DMenu);
#ifdef SKIP_ASM
void cFE3DMenu::destroyListNode()
{
    List.destroyList();
    cListNode::destroyListNode();
    Unknown140 = 0;
    if (Unknown148) {
        delete Unknown148;
    }
    if (Unknown14C) {
        delete Unknown14C;
    }
    Unknown148 = 0;
    Unknown14C = 0;
    Unknown158 = 0;
    Unknown15C = 0.0f;
    Unknown170 = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D658", func_0026EA98);

INCLUDE_ASM("_Unknown/tu_0026D658", unknownSlot12__9cFE3DMenu);
#ifdef SKIP_ASM
void cFE3DMenu::unknownSlot12()
{
    cListFE3DUpdateOp op;
    List.func_002AC220(&op);
    if (Unknown10) {
        unknownSlot8();
    }
    if (Unknown148) {
        Unknown148->unknownSlot12();
    }
    if (Unknown14C) {
        Unknown14C->unknownSlot12();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D658", func_0026EC40);

INCLUDE_ASM("_Unknown/tu_0026D658", func_0026EFD8);

INCLUDE_ASM("_Unknown/tu_0026D658", func_0026F1F8);

INCLUDE_ASM("_Unknown/tu_0026D658", onListNode__22cListFE3DWMenuFormatOpP9cListNode);

INCLUDE_ASM("_Unknown/tu_0026D658", __tf22cListFE3DWMenuFormatOp);

INCLUDE_ASM("_Unknown/tu_0026D658", _$_22cListFE3DWMenuFormatOp);

INCLUDE_ASM("_Unknown/tu_0026D658", unknownSlot18__9cFE3DMenu);
#ifdef SKIP_ASM
int cFE3DMenu::unknownSlot18()
{
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D658", unknownSlot29__9cFE3DMenui);
#ifdef SKIP_ASM
void cFE3DMenu::unknownSlot29(int value)
{
    cFE3DWidget::unknownSlot29(value);
    if (Unknown140) {
        Unknown140->unknownSlot29(value);
        if (value) {
            Unknown0EC->func_002758C0(0, Unknown140);
        }
    }
    func_002AD988();
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D658", func_0026F5C0);

INCLUDE_ASM("_Unknown/tu_0026D658", func_0026F678__9cFE3DMenui);
#ifdef SKIP_ASM
void cFE3DMenu::func_0026F678(int value)
{
    Unknown180 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D658", func_0026F680__9cFE3DMenu);
#ifdef SKIP_ASM
int cFE3DMenu::func_0026F680()
{
    return Unknown180;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D658", func_0026F688__9cFE3DMenuRC8t4Vector);
#ifdef SKIP_ASM
void cFE3DMenu::func_0026F688(const t4Vector& value)
{
    Unknown170 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D658", func_0026F698__9cFE3DMenuff);
#ifdef SKIP_ASM
void cFE3DMenu::func_0026F698(float x, float y)
{
    func_0026F688(t4Vector(x, y, 0.0f, 0.0f));
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D658", func_0026F6C8__9cFE3DMenuP8t4Vector);
#ifdef SKIP_ASM
void cFE3DMenu::func_0026F6C8(t4Vector* out)
{
    *out = Unknown170;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D658", func_0026F6D8__9cFE3DMenu);
#ifdef SKIP_ASM
t4Vector* cFE3DMenu::func_0026F6D8()
{
    return &Unknown170;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D658", func_0026F6E0__9cFE3DMenui);
#ifdef SKIP_ASM
void cFE3DMenu::func_0026F6E0(int value)
{
    Unknown160 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D658", func_0026F6E8__9cFE3DMenu);
#ifdef SKIP_ASM
int cFE3DMenu::func_0026F6E8()
{
    return Unknown160;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D658", func_0026F6F0__9cFE3DMenuf);
#ifdef SKIP_ASM
void cFE3DMenu::func_0026F6F0(float value)
{
    Unknown15C = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D658", func_0026F6F8__9cFE3DMenu);
#ifdef SKIP_ASM
float cFE3DMenu::func_0026F6F8()
{
    return Unknown15C;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D658", func_0026F700__9cFE3DMenui);
#ifdef SKIP_ASM
void cFE3DMenu::func_0026F700(int value)
{
    Unknown158 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D658", func_0026F708__9cFE3DMenu);
#ifdef SKIP_ASM
int cFE3DMenu::func_0026F708()
{
    return Unknown158;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D658", func_0026F710__9cFE3DMenu);
#ifdef SKIP_ASM
int cFE3DMenu::func_0026F710()
{
    return (Unknown154 & 0xC) == 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D658", func_0026F720__9cFE3DMenu);
#ifdef SKIP_ASM
int cFE3DMenu::func_0026F720()
{
    return (Unknown154 >> 3) & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D658", func_0026F730__9cFE3DMenu);
#ifdef SKIP_ASM
int cFE3DMenu::func_0026F730()
{
    return (Unknown154 >> 2) & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D658", func_0026F740__9cFE3DMenu);
#ifdef SKIP_ASM
int cFE3DMenu::func_0026F740()
{
    return Unknown154 == 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D658", func_0026F750__9cFE3DMenu);
#ifdef SKIP_ASM
int cFE3DMenu::func_0026F750()
{
    return (Unknown154 & 3) == 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D658", func_0026F760__9cFE3DMenu);
#ifdef SKIP_ASM
int cFE3DMenu::func_0026F760()
{
    return (Unknown154 >> 1) & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D658", func_0026F770__9cFE3DMenu);
#ifdef SKIP_ASM
int cFE3DMenu::func_0026F770()
{
    return Unknown154 & 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D658", func_0026F780__9cFE3DMenui);
#ifdef SKIP_ASM
void cFE3DMenu::func_0026F780(int value)
{
    Unknown154 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D658", func_0026F788__9cFE3DMenu);
#ifdef SKIP_ASM
int cFE3DMenu::func_0026F788()
{
    return Unknown154;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D658", func_0026F790__9cFE3DMenu);
#ifdef SKIP_ASM
int cFE3DMenu::func_0026F790()
{
    return Unknown150 == 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D658", func_0026F7A0__9cFE3DMenu);
#ifdef SKIP_ASM
int cFE3DMenu::func_0026F7A0()
{
    return Unknown150 == 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D658", func_0026F7B0__9cFE3DMenui);
#ifdef SKIP_ASM
void cFE3DMenu::func_0026F7B0(int value)
{
    Unknown150 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D658", func_0026F7B8__9cFE3DMenu);
#ifdef SKIP_ASM
int cFE3DMenu::func_0026F7B8()
{
    return Unknown150;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D658", func_0026F7C0__9cFE3DMenu);
#ifdef SKIP_ASM
void cFE3DMenu::func_0026F7C0()
{
    if (Unknown0A0) {
        if (Unknown148) {
            Unknown148->unknownSlot11();
        }
        if (Unknown14C) {
            Unknown14C->unknownSlot11();
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D658", func_0026F830__9cFE3DMenui);
#ifdef SKIP_ASM
void cFE3DMenu::func_0026F830(int value)
{
    if (Unknown0A0) {
        if (Unknown148) {
            Unknown148->unknownSlot10(value);
        }
        if (Unknown14C) {
            Unknown14C->unknownSlot10(value);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D658", func_0026F8A8__9cFE3DMenuP10cFE3DThing);
#ifdef SKIP_ASM
void cFE3DMenu::func_0026F8A8(cFE3DThing* value)
{
    Unknown14C = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D658", func_0026F8B0__9cFE3DMenu);
#ifdef SKIP_ASM
cFE3DThing* cFE3DMenu::func_0026F8B0()
{
    return Unknown14C;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D658", func_0026F8B8__9cFE3DMenuP10cFE3DThing);
#ifdef SKIP_ASM
void cFE3DMenu::func_0026F8B8(cFE3DThing* value)
{
    Unknown148 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D658", func_0026F8C0__9cFE3DMenu);
#ifdef SKIP_ASM
cFE3DThing* cFE3DMenu::func_0026F8C0()
{
    return Unknown148;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D658", func_0026F8C8__9cFE3DMenui);
#ifdef SKIP_ASM
void cFE3DMenu::func_0026F8C8(int value)
{
    Unknown144 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D658", func_0026F8D0__9cFE3DMenu);
#ifdef SKIP_ASM
int cFE3DMenu::func_0026F8D0()
{
    return Unknown144;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D658", unknownSlot43__9cFE3DMenui);
#ifdef SKIP_ASM
void cFE3DMenu::unknownSlot43(int index)
{
    cFE3DWidget* widget = static_cast<cFE3DWidget*>(List.getByIndex(index));
    if (widget) {
        if (Unknown140) {
            Unknown140->unknownSlot29(0);
        }
        if (Unknown0A0) {
            widget->unknownSlot29(1);
        }
        Unknown140 = widget;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D658", func_0026F958__9cFE3DMenu);
#ifdef SKIP_ASM
cFE3DWidget* cFE3DMenu::func_0026F958()
{
    return Unknown140;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D658", func_0026F960__9cFE3DMenui);
#ifdef SKIP_ASM
void cFE3DMenu::func_0026F960(int value)
{
    Unknown13C = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D658", func_0026F968__9cFE3DMenu);
#ifdef SKIP_ASM
int cFE3DMenu::func_0026F968()
{
    return Unknown13C;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D658", func_0026F970__9cFE3DMenui);
#ifdef SKIP_ASM
cListNode* cFE3DMenu::func_0026F970(int index)
{
    return List.getByIndex(index);
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D658", func_0026F990__9cFE3DMenui);
#ifdef SKIP_ASM
cListNode* cFE3DMenu::func_0026F990(int id)
{
    return List.getByID(id);
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D658", func_0026F9B0__9cFE3DMenuic);
#ifdef SKIP_ASM
void cFE3DMenu::func_0026F9B0(int index, char value)
{
    Unknown110[index] = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D658", func_0026F9C0__9cFE3DMenui);
#ifdef SKIP_ASM
char cFE3DMenu::func_0026F9C0(int index)
{
    return Unknown110[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_0026D658", _$_9cFE3DMenu);
#ifdef SKIP_ASM
cFE3DMenu::~cFE3DMenu()
{
    destroyListNode();
}
#endif
