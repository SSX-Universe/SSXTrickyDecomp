#ifndef FE_FE3DMENU_H
#define FE_FE3DMENU_H

#include "fe/fe3dstate.h"
#include "math/vector.h"

// Operators the menu runs over its entries. SetActiveDefaultStartDataOp's code is in _Unknown/tu_0026FAA0.
class cListFE3DSetActiveDefaultStartDataOp : public cListOperator {
public:
    virtual void* onListNode(cListNode* pNode);
};

// Lays out the entries of a menu from the menu's own members. Size 0x40.
class cListFE3DWMenuFormatOp : public cListOperator {
public:
    virtual void* onListNode(cListNode* pNode);

    /* 0x10 */ t4Vector Unknown10;
    /* 0x20 */ int Unknown20;
    /* 0x24 */ int Unknown24;
    /* 0x28 */ float Unknown28;
    /* 0x30 */ t4Vector Unknown30;
};

// The menu widget: a cFE3DWidget that holds a list of entries (cFE3DWidget-derived) and the selection among them.
// The class has 44 slots (the widget's 40 and four new ones); its only retail derived class is cFE3DWList. There is no
// counterpart in SSX 3, so member and virtual names are placeholders; the class name, base and slot count come from
// the RTTI. Size 0x184 or more.
class cFE3DMenu : public cFE3DWidget {
public:
    cFE3DMenu(cFE3DState* state, cFE3DWidget* parent, int unknown150, int unknown154, int unknown158);
    virtual ~cFE3DMenu();
    virtual void destroyListNode();
    virtual void unknownSlot5();
    virtual void unknownSlot7();
    virtual void unknownSlot11();
    virtual void unknownSlot12();
    virtual void unknownSlot13(const t4Vector& value);
    virtual int unknownSlot18();
    virtual int unknownSlot28(const int* message);
    virtual void unknownSlot29(int value);
    virtual void unknownSlot36(t3Vector* min, t3Vector* max);
    virtual void unknownSlot37(t4Vector* out);
    virtual void unknownSlot39();
    virtual void unknownSlot40(cListNode* pNode);
    virtual void unknownSlot41();
    virtual void unknownSlot42();
    virtual void unknownSlot43(int index);

    void func_0026D8C8();
    void func_0026DD60(cListNode* from, cListNode* to);
    void func_0026DF58(cListNode* from, cListNode* to);
    cListNode* func_0026E538(cListNode* pNode);
    cListNode* func_0026E5C8(cListNode* pNode);
    void func_0026F678(int value);
    int func_0026F680();
    void func_0026F688(const t4Vector& value);
    void func_0026F698(float x, float y);
    void func_0026F6C8(t4Vector* out);
    t4Vector* func_0026F6D8();
    void func_0026F6E0(int value);
    int func_0026F6E8();
    void func_0026F6F0(float value);
    float func_0026F6F8();
    void func_0026F700(int value);
    int func_0026F708();
    int func_0026F710();
    int func_0026F720();
    int func_0026F730();
    int func_0026F740();
    int func_0026F750();
    int func_0026F760();
    int func_0026F770();
    void func_0026F780(int value);
    int func_0026F788();
    int func_0026F790();
    int func_0026F7A0();
    void func_0026F7B0(int value);
    int func_0026F7B8();
    void func_0026F7C0();
    void func_0026F830(int value);
    void func_0026F8A8(cFE3DThing* value);
    cFE3DThing* func_0026F8B0();
    void func_0026F8B8(cFE3DThing* value);
    cFE3DThing* func_0026F8C0();
    void func_0026F8C8(int value);
    int func_0026F8D0();
    cFE3DWidget* func_0026F958();
    void func_0026F960(int value);
    int func_0026F968();
    cListNode* func_0026F970(int index);
    cListNode* func_0026F990(int id);
    void func_0026F9B0(int index, char value);
    char func_0026F9C0(int index);

    /* 0x110 */ char Unknown110[8];
    /* 0x118 */ cList List;
    /* 0x13C */ int Unknown13C;
    /* 0x140 */ cFE3DWidget* Unknown140;
    /* 0x144 */ int Unknown144;
    /* 0x148 */ cFE3DThing* Unknown148;
    /* 0x14C */ cFE3DThing* Unknown14C;
    /* 0x150 */ int Unknown150;
    /* 0x154 */ int Unknown154;
    /* 0x158 */ int Unknown158;
    /* 0x15C */ float Unknown15C;
    /* 0x160 */ int Unknown160;
    /* 0x164 */ char Unknown164[0xC];
    /* 0x170 */ t4Vector Unknown170;
    /* 0x180 */ int Unknown180;
};

#endif /* FE_FE3DMENU_H */
