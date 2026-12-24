#ifdef SKIP_ASM
#include "gamedelete.h"
#include "ui/uidef.h"
#include "ui/fe3dgroup.h"
#include "bx/appman.h"
#include "fe/fe3dscene.h"
#include "ai/boarder.h"
#include "ui/resultsoverlay.h"
#include "main/memcard.h"
#endif
#include "fe/fe3dstatebase.h"
#include "fe3d_callees.h"
#include "render/graphicsman.h"
#ifdef SKIP_ASM
#include "ui/overlaydefaults.h"
#include "ui/overlaycolours.h"
#endif

INCLUDE_RODATA("ui/uidef", D_003B5890);

INCLUDE_ASM("ui/uidef", copyMatrix__FP8t4MatrixPC8t4Matrix);
#ifdef SKIP_ASM
void copyMatrix(t4Matrix* out, const t4Matrix* in)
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

INCLUDE_ASM("ui/uidef", addToFront__10cFE3DGroupP9cListNode);
#ifdef SKIP_ASM
void cFE3DGroup::addToFront(cListNode* node)
{
    List.addToFront(node);
}
#endif

INCLUDE_ASM("ui/uidef", addToEnd__10cFE3DGroupP9cListNode);
#ifdef SKIP_ASM
void cFE3DGroup::addToEnd(cListNode* node)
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

INCLUDE_ASM("ui/uidef", render__10cFE3DGroupi);
#ifdef SKIP_ASM
void cFE3DGroup::render(int value)
{
    if (Visible) {
        cGraphicsMan* graphics = static_cast<cApplication*>(cAppMan::TheAppMan)->GraphicsMan;
        int saved = graphics->GetDrawLayer();
        graphics->SetDrawLayer(saved + DrawLayer);
        cUnknown270218 matrix;
        static_cast<t4Matrix&>(matrix) = t4Matrix::Identity;
        copyMatrix(&matrix, reinterpret_cast<const t4Matrix*>(value));
        cListFE3DRenderOp op;
        op.Unknown4 = reinterpret_cast<int>(&matrix);
        List.traverseFlat(&op);
        graphics->SetDrawLayer(saved);
    }
}
#endif

INCLUDE_ASM("ui/uidef", renderText__10cFE3DGroup);
#ifdef SKIP_ASM
void cFE3DGroup::renderText()
{
    if (Visible) {
        cGraphicsMan* graphics = static_cast<cApplication*>(cAppMan::TheAppMan)->GraphicsMan;
        int saved = graphics->GetDrawLayer();
        graphics->SetDrawLayer(saved + DrawLayer);
        cListFE3DRenderTextOp op;
        List.traverseFlat(&op);
        graphics->SetDrawLayer(saved);
    }
}
#endif

INCLUDE_ASM("ui/uidef", update__10cFE3DGroup);
#ifdef SKIP_ASM
void cFE3DGroup::update()
{
    if (Active) {
        cListFE3DUpdateOp op;
        List.traverseFlat(&op);
        updateActivity();
    }
}
#endif

INCLUDE_ASM("ui/uidef", getIndex__9cListNode);
#ifdef SKIP_ASM
int cListNode::getIndex()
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

INCLUDE_ASM("ui/uidef", setActiveDefaultStartData__10cFE3DThing);
#ifdef SKIP_ASM
void cFE3DThing::setActiveDefaultStartData()
{
    if (Unknown1C == 0) {
        switch (TweenKind) {
        case 1:
        case 2:
            setTweenStart(TweenKind, Position);
            break;
        case 3:
        case 6:
            setTweenStart(TweenKind, t4Vector(0.0f, 0.0f, 0.0f, 0.0f));
            break;
        case 4:
            setTweenStart(TweenKind, t4Vector(1.0f, 1.0f, 1.0f, 0.0f));
            break;
        case 5:
            setTweenStart(TweenKind, reinterpret_cast<const t4Vector&>(Colour));
            break;
        case 0:
            break;
        }
    }
}
#endif

INCLUDE_ASM("ui/uidef", setTweenStart__10cFE3DThingiRC8t4Vector);
#ifdef SKIP_ASM
void cFE3DThing::setTweenStart(int index, const t4Vector& value)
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

INCLUDE_ASM("ui/uidef", setTween__10cFE3DThingiRC8t4Vectorii);
#ifdef SKIP_ASM
void cFE3DThing::setTween(int kind, const t4Vector& target, int duration, int loop)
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
    TweenKind = kind;
    TweenDuration = duration;
    Unknown2C = loop;
    TweenTime = 0;
    TweenReversed = 0;
    Unknown18 = 0;
}
#endif

INCLUDE_ASM("ui/uidef", skipActivity__10cFE3DThing);
#ifdef SKIP_ASM
void cFE3DThing::skipActivity()
{
    if (Active != 0 && Unknown2C == 0) {
        TweenTime = TweenDuration;
        updateActivity();
    }
}
#endif

INCLUDE_ASM("ui/uidef", resetActivity__10cFE3DThing);
#ifdef SKIP_ASM
void cFE3DThing::resetActivity()
{
    Unknown18 = 1;
    TweenTime = 0;
    updateActivity();
}
#endif

INCLUDE_ASM("ui/uidef", getOverlay__FPvi);
#ifdef SKIP_ASM
// A member of an object the callers pass in a0 (not used here); the record index is the second argument.
// Descriptive name: Returns the overlay picture with the index.
void* getOverlay(void* object, int index)
{
    return getPicture(static_cast<cApplication*>(cAppMan::TheAppMan)->Pictures, index);
}
#endif

INCLUDE_ASM("ui/uidef", _GLOBAL_$I$copyMatrix__FP8t4MatrixPC8t4Matrix);

INCLUDE_ASM("ui/uidef", resetActivity__10cFE3DGroup);

INCLUDE_ASM("ui/uidef", skipActivity__10cFE3DGroup);

INCLUDE_ASM("ui/uidef", unknownSlot13__10cFE3DGroupRC8t4Vector);

INCLUDE_ASM("ui/uidef", first__10cFE3DGroup);

INCLUDE_ASM("ui/uidef", _$_10cFE3DGroup);

INCLUDE_ASM("ui/uidef", __10cFE3DGroup);

INCLUDE_RODATA("ui/uidef", _vt$10cFE3DGroup);

INCLUDE_RODATA("ui/uidef", _vt$10cFE3DThing);

INCLUDE_RODATA("ui/uidef", _vt$5cList);

INCLUDE_RODATA("ui/uidef", _vt$9cListNode);

INCLUDE_ASM("ui/uidef", __tf10cFE3DGroup);

INCLUDE_ASM("ui/uidef", func_002AC860);

INCLUDE_ASM("ui/uidef", func_002AC868);

INCLUDE_ASM("ui/uidef", func_002AC870);

INCLUDE_ASM("ui/uidef", onListNode__17cListFE3DUpdateOpP9cListNode);

INCLUDE_RODATA("ui/uidef", D_003B5C28);

INCLUDE_RODATA("ui/uidef", D_003B5C48);

INCLUDE_RODATA("ui/uidef", D_003B5C68);

INCLUDE_ASM("ui/uidef", func_002AC8A8);

INCLUDE_ASM("ui/uidef", func_002AC8F8);

INCLUDE_ASM("ui/uidef", onListNode__21cListFE3DRenderTextOpP9cListNode);

INCLUDE_ASM("ui/uidef", func_002AC930);

INCLUDE_ASM("ui/uidef", func_002AC980);

INCLUDE_ASM("ui/uidef", onListNode__17cListFE3DRenderOpP9cListNode);

INCLUDE_ASM("ui/uidef", func_002AC9C0);

INCLUDE_ASM("ui/uidef", func_002ACA10);

INCLUDE_ASM("ui/uidef", unknownSlot27__10cFE3DThing);

INCLUDE_ASM("ui/uidef", isNameEntry__10cFE3DThing);

INCLUDE_ASM("ui/uidef", isColouredText__10cFE3DThing);

INCLUDE_ASM("ui/uidef", isText__10cFE3DThing);

INCLUDE_ASM("ui/uidef", isProgressBar__10cFE3DThing);

INCLUDE_ASM("ui/uidef", isEntry__10cFE3DThing);

INCLUDE_ASM("ui/uidef", isGroup__10cFE3DThing);

INCLUDE_ASM("ui/uidef", isTiledIcon__10cFE3DThing);

INCLUDE_ASM("ui/uidef", isIcon__10cFE3DThing);

INCLUDE_ASM("ui/uidef", isMenu__10cFE3DThing);

INCLUDE_ASM("ui/uidef", isList__10cFE3DThing);

INCLUDE_ASM("ui/uidef", isDialog__10cFE3DThing);

INCLUDE_ASM("ui/uidef", isWidget__10cFE3DThing);

INCLUDE_ASM("ui/uidef", unknownSlot14__10cFE3DThing);

INCLUDE_ASM("ui/uidef", setRotation__10cFE3DThingRC8t3Vector);

INCLUDE_ASM("ui/uidef", setRotation__10cFE3DThingfff);

INCLUDE_ASM("ui/uidef", getRotation__10cFE3DThingP8t3Vector);

INCLUDE_ASM("ui/uidef", getRotationPtr__10cFE3DThing);

INCLUDE_ASM("ui/uidef", unknownSlot13__10cFE3DThingRC8t4Vector);

INCLUDE_ASM("ui/uidef", setPosition__10cFE3DThingRC8t4Vector);

INCLUDE_ASM("ui/uidef", setPosition__10cFE3DThingffff);

INCLUDE_ASM("ui/uidef", getPosition__10cFE3DThingP8t4Vector);

INCLUDE_ASM("ui/uidef", getPositionPtr__10cFE3DThing);

INCLUDE_ASM("ui/uidef", update__10cFE3DThing);

INCLUDE_ASM("ui/uidef", renderText__10cFE3DThing);

INCLUDE_ASM("ui/uidef", render__10cFE3DThingi);

INCLUDE_ASM("ui/uidef", func_002ACBF0__10cFE3DThing);

INCLUDE_ASM("ui/uidef", func_002ACBF8__10cFE3DThingi);

INCLUDE_ASM("ui/uidef", setDrawLayer__10cFE3DThingi);

INCLUDE_ASM("ui/uidef", getDrawLayer__10cFE3DThing);

INCLUDE_ASM("ui/uidef", getColour__10cFE3DThingP6tVec4F);

INCLUDE_ASM("ui/uidef", getColour__10cFE3DThing);

INCLUDE_ASM("ui/uidef", setColour__10cFE3DThingffff);

INCLUDE_ASM("ui/uidef", unknownSlot9__10cFE3DThingRC6tVec4F);

INCLUDE_ASM("ui/uidef", updateActivity__10cFE3DThing);

INCLUDE_ASM("ui/uidef", setTweenDuration__10cFE3DThingi);

INCLUDE_ASM("ui/uidef", getTweenDuration__10cFE3DThing);

INCLUDE_ASM("ui/uidef", setTweenTime__10cFE3DThingi);

INCLUDE_ASM("ui/uidef", getTweenTime__10cFE3DThing);

INCLUDE_ASM("ui/uidef", setTweenKind__10cFE3DThingi);

INCLUDE_ASM("ui/uidef", getTweenKind__10cFE3DThing);

INCLUDE_ASM("ui/uidef", setTweenReversed__10cFE3DThingi);

INCLUDE_ASM("ui/uidef", isTweenReversed__10cFE3DThing);

INCLUDE_ASM("ui/uidef", setVisible__10cFE3DThingb);

INCLUDE_ASM("ui/uidef", setActive__10cFE3DThingi);

INCLUDE_ASM("ui/uidef", isVisible__10cFE3DThing);

INCLUDE_ASM("ui/uidef", isActive__10cFE3DThing);

INCLUDE_ASM("ui/uidef", _$_10cFE3DThing);

INCLUDE_ASM("ui/uidef", __10cFE3DThing);

INCLUDE_ASM("ui/uidef", __tf10cFE3DThing);

INCLUDE_ASM("ui/uidef", func_002ACE58);

INCLUDE_ASM("ui/uidef", _$_5cList);

INCLUDE_ASM("ui/uidef", __tf5cList);

INCLUDE_ASM("ui/uidef", destroyListNode__9cListNode);

INCLUDE_ASM("ui/uidef", setNext__9cListNodeP9cListNode);

INCLUDE_ASM("ui/uidef", setPrev__9cListNodeP9cListNode);

INCLUDE_ASM("ui/uidef", setID__9cListNodei);

INCLUDE_ASM("ui/uidef", getTrickID__9cListNode);

INCLUDE_ASM("ui/uidef", next__9cListNode);

INCLUDE_ASM("ui/uidef", prev__9cListNode);

INCLUDE_ASM("ui/uidef", _$_9cListNode);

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
