// Descriptive file name (the real one isn't known).
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "bxobjnode.h"
#endif
#include "bx/bxobjnode.h"
#include "realmem.h"
#include "ai/ai.h"
#ifdef SKIP_ASM
#include "_Unknown/tu_00198810.h"
#endif

#ifdef SKIP_ASM
// Their definitions: the bucket manager and the sort index counters.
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
cBxObjNode::cBxObjNode(const int bucket, cBxReplayFrame* data)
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
cBxTypeObjNode::cBxTypeObjNode(const int bucket, cBxReplayFrame* data) : cBxObjNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cBxTypeObjNodeState*>(this)), sizeof(cBxTypeObjNodeState));
}
#endif

INCLUDE_ASM("bx/bxobjnode", __14cBxSortObjNodeii);
#ifdef SKIP_ASM
// Dead nodes (type 5) are numbered separately from the others.
cBxSortObjNode::cBxSortObjNode(const int bucket, const int type) : cBxTypeObjNode(bucket, type)
{
    if (type == 5) {
        SortIndex = nextNoSortIndex();
    } else {
        SortIndex = nextSortIndex();
    }
    if (D_00337C58->Unknown730 != 0) {
        SectionId = D_00337C58->Unknown730->Unknown1C->Tick;
    } else {
        SectionId = 0;
    }
}
#endif

INCLUDE_ASM("bx/bxobjnode", __14cBxSortObjNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cBxSortObjNode::cBxSortObjNode(const int bucket, cBxReplayFrame* data) : cBxTypeObjNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cBxSortObjNodeState*>(this)), sizeof(cBxSortObjNodeState));
}
#endif

INCLUDE_ASM("bx/bxobjnode", func_0017D1C8__FR15cControllerNode);
#ifdef SKIP_ASM
// The animated object a controller node is part of.
cAnimObjectNode& func_0017D1C8(cControllerNode& node)
{
    return static_cast<cAnimObjectNode&>(node);
}
#endif

INCLUDE_ASM("bx/bxobjnode", func_0017D1D0__FPv);
#ifdef SKIP_ASM
// Nothing calls it. Perhaps the same cast as func_0017D1C8, for a class that begins with its controller node.
void* func_0017D1D0(void* node)
{
    return node;
}
#endif

INCLUDE_ASM("bx/bxobjnode", writeToReplayFrame__14cBxTypeObjNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cBxTypeObjNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cBxTypeObjNodeState* state = this;
    state->StateSize = sizeof(cBxTypeObjNodeState);
    state->StateMarker = 0xDEADBEFC;
    data->write(reinterpret_cast<const char*>(state), sizeof(cBxTypeObjNodeState));
}
#endif

INCLUDE_ASM("bx/bxobjnode", writeToReplayFrame__14cBxSortObjNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cBxSortObjNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cBxTypeObjNode::writeToReplayFrame(data);
    cBxSortObjNodeState* state = this;
    state->StateSize = sizeof(cBxSortObjNodeState);
    state->StateMarker = 0xDEADBEFB;
    data->write(reinterpret_cast<const char*>(state), sizeof(cBxSortObjNodeState));
}
#endif

INCLUDE_ASM("bx/bxobjnode", func_0017D260__14cBxReplayFrame);
#ifdef SKIP_ASM
void cBxReplayFrame::func_0017D260()
{
    write(reinterpret_cast<const char*>(&cBxSortObjNode::ObjNodeSortIndex), 4);
    write(reinterpret_cast<const char*>(&cBxSortObjNode::ObjNodeNoSortIndex), 4);
}
#endif

INCLUDE_ASM("bx/bxobjnode", func_0017D2A0__14cBxReplayFrame);
#ifdef SKIP_ASM
void cBxReplayFrame::func_0017D2A0()
{
    read(reinterpret_cast<char*>(&cBxSortObjNode::ObjNodeSortIndex), 4);
    read(reinterpret_cast<char*>(&cBxSortObjNode::ObjNodeNoSortIndex), 4);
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

INCLUDE_ASM("bx/bxobjnode", init__10cBucketMani);
#ifdef SKIP_ASM
void cBucketMan::init(int numBuckets)
{
    Buckets = new ("Buckets", 0) tBucketHeader[numBuckets];
    NumBuckets = numBuckets;
    for (int i = 0; i < NumBuckets; i++) {
        tBucketHeader* b = &Buckets[i];
        b->Head.Next = &b->Tail;
        b->Head.Prev = 0;
        b->Tail.Next = 0;
        b->Tail.Prev = &b->Head;
        b->AddHead.Next = &b->AddTail;
        b->AddHead.Prev = 0;
        b->AddTail.Next = 0;
        b->AddTail.Prev = &b->AddHead;
        b->Flags = 0;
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
// Links a node in at the front of the main list of a bucket, or of its waiting list while flag 1 is set.
void cBucketMan::add(cBxObjNode* node, const int bucket)
{
    if (Buckets[bucket].Flags & 1) {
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
        cBxObjNode* other;
        for (other = last(bucket); other != 0; other = prev(other, bucket)) {
            if (node->compare(other)) {
                if (node->equal(other)) {
                    node->Next = other->Next;
                    other->Next->Prev = node;
                    node->Prev = other->Prev;
                    other->Prev->Next = node;
                    other->Next = 0;
                    other->Prev = 0;
                    delete other;
                } else {
                    node->Next = other->Next;
                    other->Next->Prev = node;
                    node->Prev = other;
                    other->Next = node;
                }
                break;
            }
        }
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

INCLUDE_ASM("bx/bxobjnode", func_0017D740__10cBucketManP10cBxObjNodei);
#ifdef SKIP_ASM
void cBucketMan::func_0017D740(cBxObjNode* node, int bucket)
{
    remove(node);
    add(node, bucket);
}
#endif

INCLUDE_ASM("bx/bxobjnode", func_0017D788__10cBucketManii);
#ifdef SKIP_ASM
// Moves every node of fromBucket to bucket, then merges the bucket if it is collecting new nodes.
void cBucketMan::func_0017D788(int bucket, int fromBucket)
{
    cBxObjNode* node = first(fromBucket);
    while (node != 0) {
        cBxObjNode* nextNode = next(node, fromBucket);
        remove(node);
        add(node, bucket);
        node = nextNode;
    }
    if (Buckets[bucket].Flags & 1) {
        mergeBucket(bucket);
    }
}
#endif

INCLUDE_ASM("bx/bxobjnode", first__10cBucketMani);
#ifdef SKIP_ASM
// Returns the first node in a bucket's main list, or 0 when the list is empty.
cBxObjNode* cBucketMan::first(int bucket)
{
    cBxObjNode* n = Buckets[bucket].Head.Next;

    if (n == &Buckets[bucket].Tail) {
        return 0;
    }
    return n;
}
#endif

INCLUDE_ASM("bx/bxobjnode", last__10cBucketMani);
#ifdef SKIP_ASM
cBxObjNode* cBucketMan::last(int bucket)
{
    cBxObjNode* n = Buckets[bucket].Tail.Prev;
    return n == &Buckets[bucket].Head ? 0 : n;
}
#endif

INCLUDE_ASM("bx/bxobjnode", next__10cBucketManP10cBxObjNodei);
#ifdef SKIP_ASM
cBxObjNode* cBucketMan::next(cBxObjNode* node, const int bucket)
{
    cBxObjNode* n = node->Next;
    return n == &Buckets[bucket].Tail ? 0 : n;
}
#endif

INCLUDE_ASM("bx/bxobjnode", prev__10cBucketManP10cBxObjNodei);
#ifdef SKIP_ASM
cBxObjNode* cBucketMan::prev(cBxObjNode* node, const int bucket)
{
    cBxObjNode* n = node->Prev;
    return n == &Buckets[bucket].Head ? 0 : n;
}
#endif

INCLUDE_ASM("bx/bxobjnode", addfirst__10cBucketMani);
#ifdef SKIP_ASM
cBxObjNode* cBucketMan::addfirst(int bucket)
{
    cBxObjNode* n = Buckets[bucket].AddHead.Next;
    if (n == &Buckets[bucket].AddTail) {
        return 0;
    }
    return n;
}
#endif

INCLUDE_ASM("bx/bxobjnode", addnext__10cBucketManP10cBxObjNodei);
#ifdef SKIP_ASM
cBxObjNode* cBucketMan::addnext(cBxObjNode* node, const int bucket)
{
    cBxObjNode* n = node->Next;
    return n == &Buckets[bucket].AddTail ? 0 : n;
}
#endif

INCLUDE_ASM("bx/bxobjnode", updateBucket__10cBucketMani);
#ifdef SKIP_ASM
// Each node may remove itself while updating, so the next node is fetched first.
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

INCLUDE_ASM("bx/bxobjnode", func_0017D9D8__10cBucketMani);
#ifdef SKIP_ASM
void cBucketMan::func_0017D9D8(int bucket)
{
    for (cBxObjNode* node = first(bucket); node; node = next(node, bucket)) {
        node->func_0017DF00();
    }
}
#endif

INCLUDE_ASM("bx/bxobjnode", purgeBucket__10cBucketMani);
#ifdef SKIP_ASM
// Deletes every node in the bucket.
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
    Buckets[bucket].Flags |= 1;
}
#endif

INCLUDE_ASM("bx/bxobjnode", func_0017DB00__10cBucketManii);
#ifdef SKIP_ASM
// Deletes the nodes with the lowest section ids until fewer than count nodes are left in the bucket.
void cBucketMan::func_0017DB00(int bucket, int count)
{
    int numNodes;
    do {
        numNodes = 0;
        cBxObjNode* lowest = first(bucket);
        for (cBxObjNode* node = lowest; node != 0; node = next(node, bucket)) {
            numNodes++;
            unsigned int id = node->getSectionId();
            unsigned int lowestId = lowest->getSectionId();
            if (!(lowestId < id)) {
                lowest = node;
            }
        }
        if (numNodes < count) {
            return;
        }
        delete lowest;
        numNodes--;
    } while (numNodes >= count);
}
#endif

INCLUDE_ASM("bx/bxobjnode", _GLOBAL_$I$gBucketMan);

INCLUDE_ASM("bx/bxobjnode", nextNoSortIndex__14cBxSortObjNode);

INCLUDE_ASM("bx/bxobjnode", nextSortIndex__14cBxSortObjNode);

INCLUDE_ASM("bx/bxobjnode", init__14cBxSortObjNode);

INCLUDE_ASM("bx/bxobjnode", getSectionId__14cBxSortObjNode);

INCLUDE_ASM("bx/bxobjnode", getSortIndex__C14cBxSortObjNode);

INCLUDE_ASM("bx/bxobjnode", equal__C14cBxSortObjNodeP10cBxObjNode);

INCLUDE_ASM("bx/bxobjnode", compare__C14cBxSortObjNodeP10cBxObjNode);

INCLUDE_ASM("bx/bxobjnode", func_0017DF00__14cBxSortObjNode);

INCLUDE_ASM("bx/bxobjnode", update__14cBxSortObjNode);

INCLUDE_ASM("bx/bxobjnode", _$_14cBxSortObjNode);
#ifdef SKIP_ASM
cBxSortObjNode::~cBxSortObjNode()
{
}
#endif

INCLUDE_RODATA("bx/bxobjnode", _vt$14cBxSortObjNode);

INCLUDE_RODATA("bx/bxobjnode", D_003864C0);

INCLUDE_RODATA("bx/bxobjnode", D_00386520);

INCLUDE_ASM("bx/bxobjnode", __tf14cBxSortObjNode);

INCLUDE_ASM("bx/bxobjnode", func_0017DD78__14cBxTypeObjNode);

INCLUDE_ASM("bx/bxobjnode", func_0017DD88__14cBxTypeObjNodei);

INCLUDE_ASM("bx/bxobjnode", func_0017DD98__14cBxTypeObjNode);

INCLUDE_ASM("bx/bxobjnode", func_0017DDA0__14cBxTypeObjNode);

INCLUDE_ASM("bx/bxobjnode", func_0017DF00__14cBxTypeObjNode);

INCLUDE_ASM("bx/bxobjnode", update__14cBxTypeObjNode);

INCLUDE_ASM("bx/bxobjnode", _$_14cBxTypeObjNode);
#ifdef SKIP_ASM
cBxTypeObjNode::~cBxTypeObjNode()
{
}
#endif

INCLUDE_ASM("bx/bxobjnode", __14cBxTypeObjNode);

INCLUDE_RODATA("bx/bxobjnode", D_00386670);

INCLUDE_ASM("bx/bxobjnode", __tf14cBxTypeObjNode);

INCLUDE_ASM("bx/bxobjnode", _$_Q210cBucketMan13tBucketHeader);

INCLUDE_ASM("bx/bxobjnode", readFromReplayFrame__10cBxObjNodeP14cBxReplayFrame);

INCLUDE_ASM("bx/bxobjnode", writeToReplayFrame__10cBxObjNodeP14cBxReplayFrame);

INCLUDE_ASM("bx/bxobjnode", getSectionId__10cBxObjNode);

INCLUDE_ASM("bx/bxobjnode", getSortIndex__C10cBxObjNode);

INCLUDE_ASM("bx/bxobjnode", equal__C10cBxObjNodeP10cBxObjNode);

INCLUDE_ASM("bx/bxobjnode", compare__C10cBxObjNodeP10cBxObjNode);

INCLUDE_ASM("bx/bxobjnode", func_0017DF00__10cBxObjNode);

INCLUDE_ASM("bx/bxobjnode", update__10cBxObjNode);

// The default constructor: defined inline in bxobjnode.h, emitted here by #pragma implementation.
INCLUDE_ASM("bx/bxobjnode", __10cBxObjNode);

INCLUDE_RODATA("bx/bxobjnode", D_00386698);

INCLUDE_ASM("bx/bxobjnode", __tf10cBxObjNode);

INCLUDE_ASM("bx/bxobjnode", func_0017DF70__FPv);
#ifdef SKIP_ASM
// Frees a block: back to the game's pool if it came from there, otherwise to REAL (as func_001DB970 does).
void func_0017DF70(void* block)
{
    if (isInPool(&D_00345E48, block)) {
        func_0023D420(&D_00345E48, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_ASM("bx/bxobjnode", func_0017DFB0__FPv);
#ifdef SKIP_ASM
// The same code again.
void func_0017DFB0(void* block)
{
    if (isInPool(&D_00345E48, block)) {
        func_0023D420(&D_00345E48, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_ASM("bx/bxobjnode", __tf19cBxTypeObjNodeState);

INCLUDE_RODATA("bx/bxobjnode", D_003866D0);

INCLUDE_ASM("bx/bxobjnode", __tf19cBxSortObjNodeState);

INCLUDE_ASM("bx/bxobjnode", func_0017E0B8);
