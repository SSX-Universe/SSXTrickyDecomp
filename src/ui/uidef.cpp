#ifdef SKIP_ASM
#pragma implementation "uidef.h"
#endif
#include "ui/uidef.h"
#include "ui/uilistops.h"
#include "bx/appman.h"
#include "fe3d_callees.h"
#include "render/ps2graphicsman.h"
#ifdef SKIP_ASM
#include "ui/overlaydefaults.h"
#include "ui/overlaycolours.h"
#include "_Unknown/tu_00270038.h"
#endif

INCLUDE_ASM("ui/uidef", func_002ABC18__FP8t4MatrixPC8t4Matrix);
#ifdef SKIP_ASM
void func_002ABC18(t4Matrix* out, const t4Matrix* in)
{
    long* to = reinterpret_cast<long*>(out);
    const long* from = reinterpret_cast<const long*>(in);
    to[0] = from[0];
    to[1] = from[1];
    to[2] = from[2];
    to[3] = from[3];
    to[4] = from[4];
    to[5] = from[5];
    to[6] = from[6];
    to[7] = from[7];
}
#endif

INCLUDE_ASM("ui/uidef", func_002ABC60__10cFE3DGroupP9cListNode);
#ifdef SKIP_ASM
void cFE3DGroup::func_002ABC60(cListNode* node)
{
    List.addToFront(node);
}
#endif

INCLUDE_ASM("ui/uidef", func_002ABC68__10cFE3DGroupP9cListNode);
#ifdef SKIP_ASM
void cFE3DGroup::func_002ABC68(cListNode* node)
{
    List.addToEnd(node);
}
#endif

INCLUDE_ASM("ui/uidef", destroyListNode__10cFE3DGroup);
#ifdef SKIP_ASM
void cFE3DGroup::destroyListNode()
{
    List.destroyList();
    cFE3DThing::destroyListNode();
}
#endif

INCLUDE_ASM("ui/uidef", unknownSlot10__10cFE3DGroupi);
#ifdef SKIP_ASM
void cFE3DGroup::unknownSlot10(int value)
{
    if (Unknown14) {
        cPS2GraphicsMan* graphics = static_cast<cApplication*>(D_00337C58)->Unknown724;
        int saved = graphics->func_001E9448();
        graphics->func_001E9458(saved + Unknown70);
        cUnknown270218 matrix;
        static_cast<t4Matrix&>(matrix) = t4Matrix::Identity;
        func_002ABC18(&matrix, reinterpret_cast<const t4Matrix*>(value));
        cListFE3DRenderOp op;
        op.Unknown4 = reinterpret_cast<int>(&matrix);
        List.traverseFlat(&op);
        graphics->func_001E9458(saved);
    }
}
#endif

INCLUDE_ASM("ui/uidef", unknownSlot11__10cFE3DGroup);
#ifdef SKIP_ASM
void cFE3DGroup::unknownSlot11()
{
    if (Unknown14) {
        cPS2GraphicsMan* graphics = static_cast<cApplication*>(D_00337C58)->Unknown724;
        int saved = graphics->func_001E9448();
        graphics->func_001E9458(saved + Unknown70);
        cListFE3DRenderTextOp op;
        List.traverseFlat(&op);
        graphics->func_001E9458(saved);
    }
}
#endif

INCLUDE_ASM("ui/uidef", unknownSlot12__10cFE3DGroup);
#ifdef SKIP_ASM
void cFE3DGroup::unknownSlot12()
{
    if (Unknown10) {
        cListFE3DUpdateOp op;
        List.traverseFlat(&op);
        unknownSlot8();
    }
}
#endif

INCLUDE_ASM("ui/uidef", func_002ABEC0__9cListNode);
#ifdef SKIP_ASM
int cListNode::func_002ABEC0()
{
    int index = -1;
    cListNode* node = this;
    while (!node->isSentinel()) {
        node = node->Prev;
        index++;
    }
    return index;
}
#endif

INCLUDE_ASM("ui/uidef", isSentinel__9cListNode);
#ifdef SKIP_ASM
int cListNode::isSentinel()
{
    return Next == this || Prev == this;
}
#endif

INCLUDE_ASM("ui/uidef", removeFromList__9cListNode);
#ifdef SKIP_ASM
void cListNode::removeFromList()
{
    cListNode* prevNode = Prev;
    cListNode* nextNode = Next;
    if (prevNode && prevNode != this) {
        if (nextNode == this) {
            prevNode->Next = prevNode;
        } else {
            prevNode->Next = nextNode;
        }
    }
    if (nextNode && nextNode != this) {
        if (prevNode == this) {
            nextNode->Prev = nextNode;
        } else {
            nextNode->Prev = prevNode;
        }
    }
    Next = this;
    Prev = this;
}
#endif

INCLUDE_ASM("ui/uidef", traverseFlat__9cListNodeP13cListOperator);
#ifdef SKIP_ASM
void* cListNode::traverseFlat(cListOperator* pOperator)
{
    return pOperator->onListNode(this);
}
#endif

INCLUDE_ASM("ui/uidef", __5cList);
#ifdef SKIP_ASM
cList::cList()
{
    clear();
}
#endif

INCLUDE_ASM("ui/uidef", first__5cList);
#ifdef SKIP_ASM
cListNode* cList::first()
{
    cListNode* node = Start.Next;
    if (node->Next == node) {
        return 0;
    }
    return node;
}
#endif

INCLUDE_ASM("ui/uidef", last__5cList);
#ifdef SKIP_ASM
cListNode* cList::last()
{
    cListNode* node = End.Prev;
    if (node->Prev == node) {
        return 0;
    }
    return node;
}
#endif

INCLUDE_ASM("ui/uidef", getByIndex__5cListi);
#ifdef SKIP_ASM
cListNode* cList::getByIndex(int index)
{
    cListNode* node = first();
    while (index > 0) {
        if (node == 0) {
            return 0;
        }
        if (node->isSentinel()) {
            break;
        }
        node = node->Next;
        index--;
    }
    if (node != 0 && !node->isSentinel()) {
        return node;
    }
    return 0;
}
#endif

INCLUDE_ASM("ui/uidef", getByID__5cListi);
#ifdef SKIP_ASM
cListNode* cList::getByID(int id)
{
    cListNode* node = first();
    while (node != 0 && !node->isSentinel()) {
        if (node->ID == id) {
            return node;
        }
        node = node->Next;
    }
    return 0;
}
#endif

INCLUDE_ASM("ui/uidef", addToFront__5cListP9cListNode);
#ifdef SKIP_ASM
void cList::addToFront(cListNode* pNode)
{
    cListNode* pFirstNode = Start.Next;
    pNode->Next = pFirstNode;
    pNode->Prev = pFirstNode->Prev;
    pFirstNode->Prev = pNode;
    Start.Next = pNode;
}
#endif

INCLUDE_ASM("ui/uidef", addToEnd__5cListP9cListNode);
#ifdef SKIP_ASM
void cList::addToEnd(cListNode* pNode)
{
    cListNode* end = &End;
    cListNode* pLastNode = end->Prev;
    pNode->Prev = pLastNode;
    pNode->Next = pLastNode->Next;
    pLastNode->Next = pNode;
    end->Prev = pNode;
}
#endif

INCLUDE_ASM("ui/uidef", clear__5cList);
#ifdef SKIP_ASM
void cList::clear()
{
    cListNode* end = &End;
    Start.Prev = &Start;
    Start.Next = end;
    end->Prev = &Start;
    end->Next = end;
}
#endif

INCLUDE_ASM("ui/uidef", destroyList__5cList);
#ifdef SKIP_ASM
void cList::destroyList()
{
    cListNode* node = Start.Next;
    while (node->Next != node) {
        cListNode* next = node->Next;
        delete node;
        node = next;
    }
    clear();
}
#endif

INCLUDE_ASM("ui/uidef", size__5cList);
#ifdef SKIP_ASM
int cList::size()
{
    int count = 0;
    for (cListNode* node = Start.Next; node->Next != node; node = node->Next) {
        count++;
    }
    return count;
}
#endif

INCLUDE_ASM("ui/uidef", traverseFlat__5cListP13cListOperator);
#ifdef SKIP_ASM
void* cList::traverseFlat(cListOperator* pOperator)
{
    cListNode* node = Start.Next;
    while (node->Next != node) {
        cListNode* next = node->Next;
        void* result = node->traverseFlat(pOperator);
        if (result) {
            return result;
        }
        node = next;
    }
    return 0;
}
#endif

INCLUDE_ASM("ui/uidef", unknownSlot5__10cFE3DThing);
#ifdef SKIP_ASM
void cFE3DThing::unknownSlot5()
{
    if (Unknown1C == 0) {
        switch (Unknown20) {
        case 1:
        case 2:
            func_002AC348(Unknown20, Unknown80);
            break;
        case 3:
        case 6:
            func_002AC348(Unknown20, t4Vector(0.0f, 0.0f, 0.0f, 0.0f));
            break;
        case 4:
            func_002AC348(Unknown20, t4Vector(1.0f, 1.0f, 1.0f, 0.0f));
            break;
        case 5:
            func_002AC348(Unknown20, reinterpret_cast<const t4Vector&>(Unknown60));
            break;
        case 0:
            break;
        }
    }
}
#endif

INCLUDE_ASM("ui/uidef", func_002AC348__10cFE3DThingiRC8t4Vector);
#ifdef SKIP_ASM
void cFE3DThing::func_002AC348(int index, const t4Vector& value)
{
    switch (index) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 6:
        Unknown40 = value;
        break;
    case 5:
        reinterpret_cast<tVec4F&>(Unknown40) = reinterpret_cast<const tVec4F&>(value);
        break;
    default:
        return;
    }
    Unknown1C = 1;
}
#endif

INCLUDE_ASM("ui/uidef", func_002AC3B0__10cFE3DThingiRC8t4Vectorii);
#ifdef SKIP_ASM
void cFE3DThing::func_002AC3B0(int kind, const t4Vector& target, int duration, int loop)
{
    switch (kind) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 6:
        Unknown50 = target;
        break;
    case 5:
        reinterpret_cast<tVec4F&>(Unknown50) = reinterpret_cast<const tVec4F&>(target);
        break;
    default:
        return;
    }
    Unknown20 = kind;
    Unknown28 = duration;
    Unknown2C = loop;
    Unknown24 = 0;
    Unknown30 = 0;
    Unknown18 = 0;
}
#endif

INCLUDE_ASM("ui/uidef", unknownSlot6__10cFE3DThing);
#ifdef SKIP_ASM
void cFE3DThing::unknownSlot6()
{
    if (Unknown10 != 0 && Unknown2C == 0) {
        Unknown24 = Unknown28;
        unknownSlot8();
    }
}
#endif

INCLUDE_ASM("ui/uidef", unknownSlot7__10cFE3DThing);
#ifdef SKIP_ASM
void cFE3DThing::unknownSlot7()
{
    Unknown18 = 1;
    Unknown24 = 0;
    unknownSlot8();
}
#endif

INCLUDE_ASM("ui/uidef", func_002AC4B0__FPvi);
#ifdef SKIP_ASM
// A member of an object the callers pass in a0 (not used here); the record index is the second argument.
void* func_002AC4B0(void* object, int index)
{
    return func_001F9E50(static_cast<cApplication*>(D_00337C58)->Unknown728, index);
}
#endif

INCLUDE_ASM("ui/uidef", _GLOBAL_$I$func_002ABC18__FP8t4MatrixPC8t4Matrix);

INCLUDE_ASM("ui/uidef", unknownSlot7__10cFE3DGroup);
#ifdef SKIP_ASM
void cFE3DGroup::unknownSlot7()
{
    cListFE3DResetActivityOp op;
    List.traverseFlat(&op);
    cFE3DThing::unknownSlot7();
}
#endif

INCLUDE_ASM("ui/uidef", unknownSlot6__10cFE3DGroup);
#ifdef SKIP_ASM
void cFE3DGroup::unknownSlot6()
{
    cListFE3DSkipActivityOp op;
    List.traverseFlat(&op);
    cFE3DThing::unknownSlot6();
}
#endif

INCLUDE_ASM("ui/uidef", unknownSlot13__10cFE3DGroupRC8t4Vector);
#ifdef SKIP_ASM
void cFE3DGroup::unknownSlot13(const t4Vector& value)
{
    cListFE3DOffsetOp op;
    op.Offset = value;
    List.traverseFlat(&op);
    t4Vector offset = value;
    offset.Vector.W = 0.0f;
    Unknown80 += offset;
}
#endif

INCLUDE_ASM("ui/uidef", func_002AC698__10cFE3DGroup);
#ifdef SKIP_ASM
cListNode* cFE3DGroup::func_002AC698()
{
    return List.first();
}
#endif

INCLUDE_ASM("ui/uidef", _$_10cFE3DGroup);
#ifdef SKIP_ASM
cFE3DGroup::~cFE3DGroup()
{
    destroyListNode();
}
#endif

INCLUDE_ASM("ui/uidef", __10cFE3DGroup);

INCLUDE_RODATA("ui/uidef", _vt$10cFE3DGroup);

INCLUDE_RODATA("ui/uidef", _vt$10cFE3DThing);

INCLUDE_RODATA("ui/uidef", _vt$5cList);

INCLUDE_RODATA("ui/uidef", _vt$9cListNode);

INCLUDE_ASM("ui/uidef", __tf10cFE3DGroup);

INCLUDE_ASM("ui/uidef", func_002AC860);
#ifdef SKIP_ASM
#endif

INCLUDE_ASM("ui/uidef", func_002AC868);
#ifdef SKIP_ASM
#endif

INCLUDE_ASM("ui/uidef", func_002AC870);
#ifdef SKIP_ASM
#endif

INCLUDE_ASM("ui/uidef", onListNode__17cListFE3DUpdateOpP9cListNode);

INCLUDE_RODATA("ui/uidef", D_003B5C28);

INCLUDE_RODATA("ui/uidef", D_003B5C48);

INCLUDE_RODATA("ui/uidef", D_003B5C68);

INCLUDE_ASM("ui/uidef", func_002AC8A8);

INCLUDE_ASM("ui/uidef", func_002AC8F8);
#ifdef SKIP_ASM
#endif

INCLUDE_ASM("ui/uidef", onListNode__21cListFE3DRenderTextOpP9cListNode);

INCLUDE_ASM("ui/uidef", func_002AC930);

INCLUDE_ASM("ui/uidef", func_002AC980);
#ifdef SKIP_ASM
#endif

INCLUDE_ASM("ui/uidef", onListNode__17cListFE3DRenderOpP9cListNode);

INCLUDE_ASM("ui/uidef", func_002AC9C0);

INCLUDE_ASM("ui/uidef", func_002ACA10);
#ifdef SKIP_ASM
#endif

INCLUDE_ASM("ui/uidef", unknownSlot27__10cFE3DThing);
#ifdef SKIP_ASM
int cFE3DThing::unknownSlot27()
{
    return 0;
}
#endif

INCLUDE_ASM("ui/uidef", unknownSlot26__10cFE3DThing);
#ifdef SKIP_ASM
int cFE3DThing::unknownSlot26()
{
    return 0;
}
#endif

INCLUDE_ASM("ui/uidef", unknownSlot25__10cFE3DThing);
#ifdef SKIP_ASM
int cFE3DThing::unknownSlot25()
{
    return 0;
}
#endif

INCLUDE_ASM("ui/uidef", unknownSlot24__10cFE3DThing);
#ifdef SKIP_ASM
int cFE3DThing::unknownSlot24()
{
    return 0;
}
#endif

INCLUDE_ASM("ui/uidef", unknownSlot23__10cFE3DThing);
#ifdef SKIP_ASM
int cFE3DThing::unknownSlot23()
{
    return 0;
}
#endif

INCLUDE_ASM("ui/uidef", unknownSlot22__10cFE3DThing);
#ifdef SKIP_ASM
int cFE3DThing::unknownSlot22()
{
    return 0;
}
#endif

INCLUDE_ASM("ui/uidef", unknownSlot21__10cFE3DThing);
#ifdef SKIP_ASM
int cFE3DThing::unknownSlot21()
{
    return 0;
}
#endif

INCLUDE_ASM("ui/uidef", unknownSlot20__10cFE3DThing);
#ifdef SKIP_ASM
int cFE3DThing::unknownSlot20()
{
    return 0;
}
#endif

INCLUDE_ASM("ui/uidef", unknownSlot19__10cFE3DThing);
#ifdef SKIP_ASM
int cFE3DThing::unknownSlot19()
{
    return 0;
}
#endif

INCLUDE_ASM("ui/uidef", unknownSlot18__10cFE3DThing);
#ifdef SKIP_ASM
int cFE3DThing::unknownSlot18()
{
    return 0;
}
#endif

INCLUDE_ASM("ui/uidef", unknownSlot17__10cFE3DThing);
#ifdef SKIP_ASM
int cFE3DThing::unknownSlot17()
{
    return 0;
}
#endif

INCLUDE_ASM("ui/uidef", unknownSlot16__10cFE3DThing);
#ifdef SKIP_ASM
int cFE3DThing::unknownSlot16()
{
    return 0;
}
#endif

INCLUDE_ASM("ui/uidef", unknownSlot15__10cFE3DThing);
#ifdef SKIP_ASM
int cFE3DThing::unknownSlot15()
{
    return 0;
}
#endif

INCLUDE_ASM("ui/uidef", unknownSlot14__10cFE3DThing);
#ifdef SKIP_ASM
int cFE3DThing::unknownSlot14()
{
    return 1;
}
#endif

INCLUDE_ASM("ui/uidef", func_002ACA88__10cFE3DThingRC8t3Vector);
#ifdef SKIP_ASM
// 98.5%, see doc/problematic_functions.md
t3Vector& cFE3DThing::func_002ACA88(const t3Vector& value)
{
    Unknown90.Vector.X = value.Vector.X;
    Unknown90.Vector.Y = value.Vector.Y;
    Unknown90.Vector.Z = value.Vector.Z;
    return Unknown90;
}
#endif

INCLUDE_ASM("ui/uidef", func_002ACAA8__10cFE3DThingfff);

INCLUDE_ASM("ui/uidef", func_002ACAD0__10cFE3DThingP8t3Vector);

INCLUDE_ASM("ui/uidef", func_002ACAF0__10cFE3DThing);

INCLUDE_ASM("ui/uidef", unknownSlot13__10cFE3DThingRC8t4Vector);
#ifdef SKIP_ASM
void cFE3DThing::unknownSlot13(const t4Vector& value)
{
    t4Vector offset = value;
    offset.Vector.W = 0.0f;
    Unknown80 += offset;
}
#endif

INCLUDE_ASM("ui/uidef", func_002ACB20__10cFE3DThingRC8t4Vector);
#ifdef SKIP_ASM
void cFE3DThing::func_002ACB20(const t4Vector& value)
{
    t4Vector offset(value - Unknown80);
    offset.Vector.W = 1.0f;
    unknownSlot13(offset);
}
#endif

INCLUDE_ASM("ui/uidef", func_002ACB70__10cFE3DThingffff);

INCLUDE_ASM("ui/uidef", func_002ACBA0__10cFE3DThingP8t4Vector);

INCLUDE_ASM("ui/uidef", func_002ACBB0__10cFE3DThing);

INCLUDE_ASM("ui/uidef", unknownSlot12__10cFE3DThing);
#ifdef SKIP_ASM
void cFE3DThing::unknownSlot12()
{
    unknownSlot8();
}
#endif

void cFE3DThing::unknownSlot11()
{
}

void cFE3DThing::unknownSlot10(int value)
{
}

INCLUDE_ASM("ui/uidef", func_002ACBF0__10cFE3DThing);

INCLUDE_ASM("ui/uidef", func_002ACBF8__10cFE3DThingi);

INCLUDE_ASM("ui/uidef", func_002ACC00__10cFE3DThingi);

INCLUDE_ASM("ui/uidef", func_002ACC08__10cFE3DThing);

INCLUDE_ASM("ui/uidef", func_002ACC10__10cFE3DThingP6tVec4F);

INCLUDE_ASM("ui/uidef", func_002ACC38__10cFE3DThing);

INCLUDE_ASM("ui/uidef", func_002ACC40__10cFE3DThingffff);

INCLUDE_ASM("ui/uidef", unknownSlot9__10cFE3DThingRC6tVec4F);
#ifdef SKIP_ASM
void cFE3DThing::unknownSlot9(const tVec4F& value)
{
    Unknown60 = value;
}
#endif

void cFE3DThing::unknownSlot8()
{
}

INCLUDE_ASM("ui/uidef", func_002ACCB0__10cFE3DThingi);

INCLUDE_ASM("ui/uidef", func_002ACCB8__10cFE3DThing);

INCLUDE_ASM("ui/uidef", func_002ACCC0__10cFE3DThingi);

INCLUDE_ASM("ui/uidef", func_002ACCC8__10cFE3DThing);

INCLUDE_ASM("ui/uidef", func_002ACCD0__10cFE3DThingi);

INCLUDE_ASM("ui/uidef", func_002ACCD8__10cFE3DThing);

INCLUDE_ASM("ui/uidef", func_002ACCE0__10cFE3DThingi);

INCLUDE_ASM("ui/uidef", func_002ACCE8__10cFE3DThing);

INCLUDE_ASM("ui/uidef", unknownSlot4__10cFE3DThingi);
#ifdef SKIP_ASM
void cFE3DThing::unknownSlot4(int value)
{
    Unknown14 = value;
}
#endif

INCLUDE_ASM("ui/uidef", unknownSlot3__10cFE3DThingi);
#ifdef SKIP_ASM
void cFE3DThing::unknownSlot3(int value)
{
    Unknown10 = value;
}
#endif

INCLUDE_ASM("ui/uidef", func_002ACD00__10cFE3DThing);

INCLUDE_ASM("ui/uidef", func_002ACD08__10cFE3DThing);

INCLUDE_ASM("ui/uidef", _$_10cFE3DThing);
#ifdef SKIP_ASM
cFE3DThing::~cFE3DThing()
{
}
#endif

INCLUDE_ASM("ui/uidef", __10cFE3DThing);

INCLUDE_ASM("ui/uidef", __tf10cFE3DThing);

INCLUDE_ASM("ui/uidef", func_002ACE58);

INCLUDE_ASM("ui/uidef", _$_5cList);
#ifdef SKIP_ASM
cList::~cList()
{
}
#endif

INCLUDE_ASM("ui/uidef", __tf5cList);

INCLUDE_ASM("ui/uidef", destroyListNode__9cListNode);
#ifdef SKIP_ASM
void cListNode::destroyListNode()
{
    removeFromList();
}
#endif

INCLUDE_ASM("ui/uidef", setNext__9cListNodeP9cListNode);
#ifdef SKIP_ASM
void cListNode::setNext(cListNode* pNext)
{
    Next = pNext;
}
#endif

INCLUDE_ASM("ui/uidef", setPrev__9cListNodeP9cListNode);
#ifdef SKIP_ASM
void cListNode::setPrev(cListNode* pPrev)
{
    Prev = pPrev;
}
#endif

INCLUDE_ASM("ui/uidef", func_002ACF40__9cListNodei);
#ifdef SKIP_ASM
void cListNode::func_002ACF40(int id)
{
    ID = id;
}
#endif

INCLUDE_ASM("ui/uidef", func_002ACF48__9cListNode);
#ifdef SKIP_ASM
int cListNode::func_002ACF48()
{
    return ID;
}
#endif

INCLUDE_ASM("ui/uidef", next__9cListNode);
#ifdef SKIP_ASM
cListNode* cListNode::next()
{
    return Next;
}
#endif

INCLUDE_ASM("ui/uidef", prev__9cListNode);
#ifdef SKIP_ASM
cListNode* cListNode::prev()
{
    return Prev;
}
#endif

INCLUDE_ASM("ui/uidef", _$_9cListNode);
#ifdef SKIP_ASM
cListNode::~cListNode()
{
    destroyListNode();
}
#endif

INCLUDE_ASM("ui/uidef", __9cListNode);

INCLUDE_ASM("ui/uidef", __tf9cListNode);

INCLUDE_ASM("ui/uidef", func_002AD020);

INCLUDE_ASM("ui/uidef", func_002AD048);

INCLUDE_ASM("ui/uidef", func_002AD088);

INCLUDE_ASM("ui/uidef", onListNode__24cListFE3DResetActivityOpP9cListNode);

INCLUDE_ASM("ui/uidef", func_002AD0F8);

INCLUDE_ASM("ui/uidef", onListNode__23cListFE3DSkipActivityOpP9cListNode);

INCLUDE_ASM("ui/uidef", func_002AD178);

INCLUDE_ASM("ui/uidef", onListNode__17cListFE3DOffsetOpP9cListNode);

INCLUDE_ASM("ui/uidef", func_002AD200);
