// Descriptive file name (the real one isn't known).
#include "common.h"
#ifdef SKIP_ASM
// The order of the headers matters for the match.
#include "gamedelete.h"
#include "gamevecdelete.h"
#include "bx/bxobjnode.h"
#include "bx/appman.h"
#include "animation/bdrload.h"
#include "ai/aistatehandler.h"
#include "object/objunknown346488.h"
#include "object/scriptnode.h"
#include "object/railmannode.h"
#include "main/game.h"
#include "ai/aimanager.h"
#include "realmem.h"
#include "object/animobject.h"

cBucketMan gBucketMan;
unsigned int cBxSortObjNode::ObjNodeSortIndex;
unsigned int cBxSortObjNode::ObjNodeNoSortIndex;
#endif

INCLUDE_ASM("bx/bxobjnode", __10cBxObjNodei);
#ifdef SKIP_ASM
cBxObjNode::cBxObjNode(const int bucket)
{
    gBucketMan.add(this, bucket);
}
#endif

INCLUDE_ASM("bx/bxobjnode", __10cBxObjNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cBxObjNode::cBxObjNode(const int bucket, cBxReplayFrame* frame)
{
    gBucketMan.add(this, bucket);
}
#endif

INCLUDE_ASM("bx/bxobjnode", _$_10cBxObjNode);
#ifdef SKIP_ASM
cBxObjNode::~cBxObjNode()
{
    gBucketMan.remove(this);
}
#endif

INCLUDE_ASM("bx/bxobjnode", __14cBxTypeObjNodeii);
#ifdef SKIP_ASM
cBxTypeObjNode::cBxTypeObjNode(const int bucket, const int type) : cBxObjNode(bucket)
{
    ObjNodeType = type;
}
#endif

INCLUDE_ASM("bx/bxobjnode", __14cBxTypeObjNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cBxTypeObjNode::cBxTypeObjNode(const int bucket, cBxReplayFrame* frame) : cBxObjNode(bucket, frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cBxTypeObjNodeState*>(this)), sizeof(cBxTypeObjNodeState));
}
#endif

INCLUDE_ASM("bx/bxobjnode", __14cBxSortObjNodeii);
#ifdef SKIP_ASM
cBxSortObjNode::cBxSortObjNode(const int bucket, const int type) : cBxTypeObjNode(bucket, type)
{
    if (type == ATYPE_DEAD) {
        SortIndex = nextNoSortIndex();
    } else {
        SortIndex = nextSortIndex();
    }
    if (cAppMan::TheAppMan->Game != 0) {
        CreatedTick = cAppMan::TheAppMan->Game->AI->Tick;
    } else {
        CreatedTick = 0;
    }
}
#endif

INCLUDE_ASM("bx/bxobjnode", __14cBxSortObjNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cBxSortObjNode::cBxSortObjNode(const int bucket, cBxReplayFrame* frame) : cBxTypeObjNode(bucket, frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cBxSortObjNodeState*>(this)), sizeof(cBxSortObjNodeState));
}
#endif

INCLUDE_ASM("bx/bxobjnode", getAnimObjectNode__FR15cControllerNode);
#ifdef SKIP_ASM
cAnimObjectNode& getAnimObjectNode(cControllerNode& node)
{
    return static_cast<cAnimObjectNode&>(node);
}
#endif

INCLUDE_ASM("bx/bxobjnode", func_0017D1D0__FPv);
#ifdef SKIP_ASM
// Nothing calls it. Perhaps the same cast, for a class that begins with its controller node.
void* func_0017D1D0(void* node)
{
    return node;
}
#endif

INCLUDE_ASM("bx/bxobjnode", writeToReplayFrame__14cBxTypeObjNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cBxTypeObjNode::writeToReplayFrame(cBxReplayFrame* frame)
{
    cBxTypeObjNodeState* state = this;
    state->StateSize = sizeof(cBxTypeObjNodeState);
    state->StateMarker = kStateMarker_BxTypeObjNode;
    frame->write(reinterpret_cast<const char*>(state), sizeof(cBxTypeObjNodeState));
}
#endif

INCLUDE_ASM("bx/bxobjnode", writeToReplayFrame__14cBxSortObjNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cBxSortObjNode::writeToReplayFrame(cBxReplayFrame* frame)
{
    cBxTypeObjNode::writeToReplayFrame(frame);
    cBxSortObjNodeState* state = this;
    state->StateSize = sizeof(cBxSortObjNodeState);
    state->StateMarker = kStateMarker_BxSortObjNode;
    frame->write(reinterpret_cast<const char*>(state), sizeof(cBxSortObjNodeState));
}
#endif

INCLUDE_ASM("bx/bxobjnode", writeSortIndices__14cBxReplayFrame);
#ifdef SKIP_ASM
void cBxReplayFrame::writeSortIndices()
{
    write(reinterpret_cast<const char*>(&cBxSortObjNode::ObjNodeSortIndex), sizeof(cBxSortObjNode::ObjNodeSortIndex));
    write(reinterpret_cast<const char*>(&cBxSortObjNode::ObjNodeNoSortIndex), sizeof(cBxSortObjNode::ObjNodeNoSortIndex));
}
#endif

INCLUDE_ASM("bx/bxobjnode", readSortIndices__14cBxReplayFrame);
#ifdef SKIP_ASM
void cBxReplayFrame::readSortIndices()
{
    read(reinterpret_cast<char*>(&cBxSortObjNode::ObjNodeSortIndex), sizeof(cBxSortObjNode::ObjNodeSortIndex));
    read(reinterpret_cast<char*>(&cBxSortObjNode::ObjNodeNoSortIndex), sizeof(cBxSortObjNode::ObjNodeNoSortIndex));
}
#endif

INCLUDE_ASM("bx/bxobjnode", __10cBucketMan);
#ifdef SKIP_ASM
cBucketMan::cBucketMan()
{
    Buckets = 0;
    NumBuckets = 0;
}
#endif

INCLUDE_RODATA("bx/bxobjnode", D_00386450);

INCLUDE_ASM("bx/bxobjnode", init__10cBucketMani);
#ifdef SKIP_ASM
void cBucketMan::init(int numBuckets)
{
    Buckets = new ("Buckets", 0) tBucketHeader[numBuckets];
    NumBuckets = numBuckets;
    for (int i = 0; i < NumBuckets; i++) {
        tBucketHeader* bucket = &Buckets[i];
        bucket->Head.Next = &bucket->Tail;
        bucket->Head.Prev = 0;
        bucket->Tail.Next = 0;
        bucket->Tail.Prev = &bucket->Head;
        bucket->AddHead.Next = &bucket->AddTail;
        bucket->AddHead.Prev = 0;
        bucket->AddTail.Next = 0;
        bucket->AddTail.Prev = &bucket->AddHead;
        bucket->Flags = 0;
    }
}
#endif

INCLUDE_ASM("bx/bxobjnode", purge__10cBucketMan);
#ifdef SKIP_ASM
void cBucketMan::purge()
{
    for (int i = 0; i < NumBuckets; i++) {
        purgeBucket(i);
    }
    delete[] Buckets;
    Buckets = 0;
    NumBuckets = 0;
}
#endif

INCLUDE_ASM("bx/bxobjnode", add__10cBucketManP10cBxObjNodei);
#ifdef SKIP_ASM
// Links a node in at the front of the main list of a bucket, or of its waiting list if the bucket is sorted.
void cBucketMan::add(cBxObjNode* node, const int bucket)
{
    if (Buckets[bucket].Flags & tBucketHeader::kSorted) {
        node->Next = Buckets[bucket].AddHead.Next;
        Buckets[bucket].AddHead.Next->Prev = node;
        node->Prev = &Buckets[bucket].AddHead;
        Buckets[bucket].AddHead.Next = node;
    } else {
        node->Next = Buckets[bucket].Head.Next;
        Buckets[bucket].Head.Next->Prev = node;
        node->Prev = &Buckets[bucket].Head;
        Buckets[bucket].Head.Next = node;
    }
}
#endif

INCLUDE_ASM("bx/bxobjnode", mergeBucket__10cBucketMani);
#ifdef SKIP_ASM
// Moves the waiting nodes into the main list in sorted order; a node equal to one already there replaces it.
void cBucketMan::mergeBucket(int bucket)
{
    cBxObjNode* node = addfirst(bucket);
    while (node != 0) {
        cBxObjNode* waiting = addnext(node, bucket);
        node->Prev->Next = node->Next;
        node->Next->Prev = node->Prev;
        // From the end back to the first node that it belongs behind.
        cBxObjNode* other;
        for (other = last(bucket); other != 0; other = prev(other, bucket)) {
            if (node->compare(other)) {
                if (node->equal(other)) {
                    // Takes the other's place.
                    node->Next = other->Next;
                    other->Next->Prev = node;
                    node->Prev = other->Prev;
                    other->Prev->Next = node;
                    other->Next = 0;
                    other->Prev = 0;
                    delete other;
                } else {
                    // Goes behind it.
                    node->Next = other->Next;
                    other->Next->Prev = node;
                    node->Prev = other;
                    other->Next = node;
                }
                break;
            }
        }
        // It belongs before all of them.
        if (other == 0) {
            node->Next = Buckets[bucket].Head.Next;
            Buckets[bucket].Head.Next->Prev = node;
            node->Prev = &Buckets[bucket].Head;
            Buckets[bucket].Head.Next = node;
        }
        node = waiting;
    }
}
#endif

INCLUDE_ASM("bx/bxobjnode", remove__10cBucketManP10cBxObjNode);
#ifdef SKIP_ASM
// Unlinks a node from its bucket list; nodes that aren't linked are left alone.
void cBucketMan::remove(cBxObjNode* node)
{
    if (node->Next != 0 && node->Prev != 0) {
        node->Prev->Next = node->Next;
        node->Next->Prev = node->Prev;
    }
}
#endif

INCLUDE_ASM("bx/bxobjnode", unlink__10cBucketManP10cBxObjNode);
#ifdef SKIP_ASM
void cBucketMan::unlink(cBxObjNode* node)
{
    remove(node);
    node->Next = 0;
    node->Prev = 0;
}
#endif

INCLUDE_ASM("bx/bxobjnode", moveToBucket__10cBucketManP10cBxObjNodei);
#ifdef SKIP_ASM
void cBucketMan::moveToBucket(cBxObjNode* node, int bucket)
{
    remove(node);
    add(node, bucket);
}
#endif

INCLUDE_ASM("bx/bxobjnode", moveBucket__10cBucketManii);
#ifdef SKIP_ASM
// Moves every node of fromBucket to bucket, and sorts them in if the bucket is sorted.
void cBucketMan::moveBucket(int bucket, int fromBucket)
{
    cBxObjNode* node = first(fromBucket);
    while (node != 0) {
        cBxObjNode* nextNode = next(node, fromBucket);
        remove(node);
        add(node, bucket);
        node = nextNode;
    }
    if (Buckets[bucket].Flags & tBucketHeader::kSorted) {
        mergeBucket(bucket);
    }
}
#endif

INCLUDE_ASM("bx/bxobjnode", first__10cBucketMani);
#ifdef SKIP_ASM
// The first node of a bucket, or 0 if it's empty.
cBxObjNode* cBucketMan::first(int bucket)
{
    cBxObjNode* node = Buckets[bucket].Head.Next;

    if (node == &Buckets[bucket].Tail) {
        return 0;
    }
    return node;
}
#endif

INCLUDE_ASM("bx/bxobjnode", last__10cBucketMani);
#ifdef SKIP_ASM
cBxObjNode* cBucketMan::last(int bucket)
{
    cBxObjNode* node = Buckets[bucket].Tail.Prev;
    return node == &Buckets[bucket].Head ? 0 : node;
}
#endif

INCLUDE_ASM("bx/bxobjnode", next__10cBucketManP10cBxObjNodei);
#ifdef SKIP_ASM
cBxObjNode* cBucketMan::next(cBxObjNode* node, const int bucket)
{
    cBxObjNode* following = node->Next;
    return following == &Buckets[bucket].Tail ? 0 : following;
}
#endif

INCLUDE_ASM("bx/bxobjnode", prev__10cBucketManP10cBxObjNodei);
#ifdef SKIP_ASM
cBxObjNode* cBucketMan::prev(cBxObjNode* node, const int bucket)
{
    cBxObjNode* preceding = node->Prev;
    return preceding == &Buckets[bucket].Head ? 0 : preceding;
}
#endif

INCLUDE_ASM("bx/bxobjnode", addfirst__10cBucketMani);
#ifdef SKIP_ASM
cBxObjNode* cBucketMan::addfirst(int bucket)
{
    cBxObjNode* node = Buckets[bucket].AddHead.Next;
    if (node == &Buckets[bucket].AddTail) {
        return 0;
    }
    return node;
}
#endif

INCLUDE_ASM("bx/bxobjnode", addnext__10cBucketManP10cBxObjNodei);
#ifdef SKIP_ASM
cBxObjNode* cBucketMan::addnext(cBxObjNode* node, const int bucket)
{
    cBxObjNode* following = node->Next;
    return following == &Buckets[bucket].AddTail ? 0 : following;
}
#endif

INCLUDE_ASM("bx/bxobjnode", updateBucket__10cBucketMani);
#ifdef SKIP_ASM
// A node may delete itself in update, so the next one is taken first.
void cBucketMan::updateBucket(int bucket)
{
    cBxObjNode* node = first(bucket);
    while (node) {
        cBxObjNode* nextNode = next(node, bucket);
        node->update();
        node = nextNode;
    }
}
#endif

INCLUDE_ASM("bx/bxobjnode", renderBucket__10cBucketMani);
#ifdef SKIP_ASM
void cBucketMan::renderBucket(int bucket)
{
    for (cBxObjNode* node = first(bucket); node; node = next(node, bucket)) {
        node->render();
    }
}
#endif

INCLUDE_ASM("bx/bxobjnode", purgeBucket__10cBucketMani);
#ifdef SKIP_ASM
void cBucketMan::purgeBucket(int bucket)
{
    cBxObjNode* node = first(bucket);
    while (node) {
        cBxObjNode* nextNode = next(node, bucket);
        delete node;
        node = nextNode;
    }
}
#endif

INCLUDE_ASM("bx/bxobjnode", setsortflag__10cBucketMani);
#ifdef SKIP_ASM
void cBucketMan::setsortflag(int bucket)
{
    Buckets[bucket].Flags |= tBucketHeader::kSorted;
}
#endif

INCLUDE_ASM("bx/bxobjnode", limitBucket__10cBucketManii);
#ifdef SKIP_ASM
void cBucketMan::limitBucket(int bucket, int limit)
{
    int numNodes;
    do {
        numNodes = 0;
        cBxObjNode* oldest = first(bucket);
        for (cBxObjNode* node = oldest; node != 0; node = next(node, bucket)) {
            numNodes++;
            unsigned int createdTick = node->getCreatedTick();
            unsigned int oldestTick = oldest->getCreatedTick();
            if (createdTick <= oldestTick) {
                oldest = node;
            }
        }
        if (numNodes < limit) {
            return;
        }
        delete oldest;
        numNodes--;
    } while (numNodes >= limit);
}
#endif

INCLUDE_ASM("bx/bxobjnode", _GLOBAL_$I$gBucketMan);

INCLUDE_ASM("bx/bxobjnode", nextNoSortIndex__14cBxSortObjNode);

INCLUDE_ASM("bx/bxobjnode", nextSortIndex__14cBxSortObjNode);

INCLUDE_ASM("bx/bxobjnode", init__14cBxSortObjNode);

INCLUDE_ASM("bx/bxobjnode", getCreatedTick__14cBxSortObjNode);

INCLUDE_ASM("bx/bxobjnode", getSortIndex__C14cBxSortObjNode);

INCLUDE_ASM("bx/bxobjnode", equal__C14cBxSortObjNodeP10cBxObjNode);

INCLUDE_ASM("bx/bxobjnode", compare__C14cBxSortObjNodeP10cBxObjNode);

INCLUDE_ASM("bx/bxobjnode", render__14cBxSortObjNode);

INCLUDE_ASM("bx/bxobjnode", update__14cBxSortObjNode);

INCLUDE_ASM("bx/bxobjnode", _$_14cBxSortObjNode);

INCLUDE_RODATA("bx/bxobjnode", _vt$14cBxSortObjNode);

INCLUDE_RODATA("bx/bxobjnode", D_003864C0);

INCLUDE_RODATA("bx/bxobjnode", D_00386520);

INCLUDE_ASM("bx/bxobjnode", __tf14cBxSortObjNode);

INCLUDE_ASM("bx/bxobjnode", isAnimObject__14cBxTypeObjNode);

INCLUDE_ASM("bx/bxobjnode", isType__14cBxTypeObjNodei);

INCLUDE_ASM("bx/bxobjnode", getInstance__14cBxTypeObjNode);

INCLUDE_ASM("bx/bxobjnode", shouldRebound__14cBxTypeObjNode);

INCLUDE_ASM("bx/bxobjnode", render__14cBxTypeObjNode);

INCLUDE_ASM("bx/bxobjnode", update__14cBxTypeObjNode);

INCLUDE_ASM("bx/bxobjnode", _$_14cBxTypeObjNode);

INCLUDE_ASM("bx/bxobjnode", __14cBxTypeObjNode);

INCLUDE_RODATA("bx/bxobjnode", D_00386670);

INCLUDE_ASM("bx/bxobjnode", __tf14cBxTypeObjNode);

INCLUDE_ASM("bx/bxobjnode", _$_Q210cBucketMan13tBucketHeader);

INCLUDE_ASM("bx/bxobjnode", readFromReplayFrame__10cBxObjNodeP14cBxReplayFrame);

INCLUDE_ASM("bx/bxobjnode", writeToReplayFrame__10cBxObjNodeP14cBxReplayFrame);

INCLUDE_ASM("bx/bxobjnode", getCreatedTick__10cBxObjNode);

INCLUDE_ASM("bx/bxobjnode", getSortIndex__C10cBxObjNode);

INCLUDE_ASM("bx/bxobjnode", equal__C10cBxObjNodeP10cBxObjNode);

INCLUDE_ASM("bx/bxobjnode", compare__C10cBxObjNodeP10cBxObjNode);

INCLUDE_ASM("bx/bxobjnode", render__10cBxObjNode);

INCLUDE_ASM("bx/bxobjnode", update__10cBxObjNode);

// The default constructor: defined inline in bxobjnode.h, written here because the class has its vtable here.
INCLUDE_ASM("bx/bxobjnode", __10cBxObjNode);

INCLUDE_RODATA("bx/bxobjnode", D_00386698);

INCLUDE_ASM("bx/bxobjnode", __tf10cBxObjNode);

// The compiler writes these two from gamevecdelete.h and gamedelete.h.
INCLUDE_ASM("bx/bxobjnode", func_0017DF70__FPv);

INCLUDE_ASM("bx/bxobjnode", func_0017DFB0__FPv);

INCLUDE_ASM("bx/bxobjnode", __tf19cBxTypeObjNodeState);

INCLUDE_RODATA("bx/bxobjnode", D_003866D0);

INCLUDE_ASM("bx/bxobjnode", __tf19cBxSortObjNodeState);

INCLUDE_ASM("bx/bxobjnode", func_0017E0B8);
