#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "bxobjnode.h"
#endif
#include "bx/bxobjnode.h"
#include "realmem.h"

#ifdef SKIP_ASM
// Their definitions: the bucket manager and the sort index counters.
cBucketMan gBucketMan;
unsigned int cBxSortObjNode::ObjNodeSortIndex;
unsigned int cBxSortObjNode::ObjNodeNoSortIndex;
#endif

// What the application global leads to for the section id: the application's game (0x730), its section
// manager (0x1C), and the id in it. None of these classes are known yet.
struct tUnknownSectionMan {
    /* 0x00 */ char Unknown00[0x18];
    /* 0x18 */ unsigned int Unknown18;
};
struct tUnknownGame {
    /* 0x00 */ char Unknown00[0x1C];
    /* 0x1C */ tUnknownSectionMan* Unknown1C;
};
struct tUnknownApp {
    /* 0x000 */ char Unknown000[0x730];
    /* 0x730 */ tUnknownGame* Unknown730;
};
extern tUnknownApp* D_00337C58;

INCLUDE_ASM("_Unknown/tu_0017CFE0", _$_10cBxObjNode);
#ifdef SKIP_ASM
cBxObjNode::~cBxObjNode()
{
    gBucketMan.remove(this);
}
#endif

INCLUDE_ASM("_Unknown/tu_0017CFE0", __14cBxTypeObjNodeii);
#ifdef SKIP_ASM
cBxTypeObjNode::cBxTypeObjNode(const int bucket, const int type) : cBxObjNode(bucket)
{
    ObjNodeType = type;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017CFE0", __14cBxTypeObjNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cBxTypeObjNode::cBxTypeObjNode(const int bucket, cBxReplayFrame* data) : cBxObjNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cBxTypeObjNodeState*>(this)), sizeof(cBxTypeObjNodeState));
}
#endif

INCLUDE_ASM("_Unknown/tu_0017CFE0", __14cBxSortObjNodeii);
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
        SectionId = D_00337C58->Unknown730->Unknown1C->Unknown18;
    } else {
        SectionId = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0017CFE0", __14cBxSortObjNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cBxSortObjNode::cBxSortObjNode(const int bucket, cBxReplayFrame* data) : cBxTypeObjNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cBxSortObjNodeState*>(this)), sizeof(cBxSortObjNodeState));
}
#endif

INCLUDE_ASM("_Unknown/tu_0017CFE0", func_0017D1C8);

INCLUDE_ASM("_Unknown/tu_0017CFE0", func_0017D1D0);

INCLUDE_ASM("_Unknown/tu_0017CFE0", writeToReplayFrame__14cBxTypeObjNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cBxTypeObjNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cBxTypeObjNodeState* state = this;
    state->StateSize = sizeof(cBxTypeObjNodeState);
    state->StateMarker = 0xDEADBEFC;
    data->write(reinterpret_cast<const char*>(state), sizeof(cBxTypeObjNodeState));
}
#endif

INCLUDE_ASM("_Unknown/tu_0017CFE0", writeToReplayFrame__14cBxSortObjNodeP14cBxReplayFrame);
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

INCLUDE_ASM("_Unknown/tu_0017CFE0", func_0017D260__14cBxReplayFrame);
#ifdef SKIP_ASM
void cBxReplayFrame::func_0017D260()
{
    write(reinterpret_cast<const char*>(&cBxSortObjNode::ObjNodeSortIndex), 4);
    write(reinterpret_cast<const char*>(&cBxSortObjNode::ObjNodeNoSortIndex), 4);
}
#endif

INCLUDE_ASM("_Unknown/tu_0017CFE0", func_0017D2A0__14cBxReplayFrame);
#ifdef SKIP_ASM
void cBxReplayFrame::func_0017D2A0()
{
    read(reinterpret_cast<char*>(&cBxSortObjNode::ObjNodeSortIndex), 4);
    read(reinterpret_cast<char*>(&cBxSortObjNode::ObjNodeNoSortIndex), 4);
}
#endif

INCLUDE_ASM("_Unknown/tu_0017CFE0", __10cBucketMan);
#ifdef SKIP_ASM
cBucketMan::cBucketMan()
{
    Buckets = 0;
    NumBuckets = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017CFE0", init__10cBucketMani);
#ifdef SKIP_ASM
// 69.6%, see doc/problematic_functions.md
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

INCLUDE_ASM("_Unknown/tu_0017CFE0", purge__10cBucketMan);
#ifdef SKIP_ASM
// 87.9%, see doc/problematic_functions.md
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

INCLUDE_ASM("_Unknown/tu_0017CFE0", add__10cBucketManP10cBxObjNodei);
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

INCLUDE_ASM("_Unknown/tu_0017CFE0", mergeBucket__10cBucketMani);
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

INCLUDE_ASM("_Unknown/tu_0017CFE0", remove__10cBucketManP10cBxObjNode);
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

INCLUDE_ASM("_Unknown/tu_0017CFE0", unlink__10cBucketManP10cBxObjNode);
#ifdef SKIP_ASM
void cBucketMan::unlink(cBxObjNode* node)
{
    remove(node);
    node->Next = 0;
    node->Prev = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017CFE0", func_0017D740__10cBucketManP10cBxObjNodei);
#ifdef SKIP_ASM
void cBucketMan::func_0017D740(cBxObjNode* node, int bucket)
{
    remove(node);
    add(node, bucket);
}
#endif

INCLUDE_ASM("_Unknown/tu_0017CFE0", func_0017D788__10cBucketManii);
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

INCLUDE_ASM("_Unknown/tu_0017CFE0", first__10cBucketMani);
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

INCLUDE_ASM("_Unknown/tu_0017CFE0", last__10cBucketMani);
#ifdef SKIP_ASM
cBxObjNode* cBucketMan::last(int bucket)
{
    cBxObjNode* n = Buckets[bucket].Tail.Prev;
    return n == &Buckets[bucket].Head ? 0 : n;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017CFE0", next__10cBucketManP10cBxObjNodei);
#ifdef SKIP_ASM
cBxObjNode* cBucketMan::next(cBxObjNode* node, const int bucket)
{
    cBxObjNode* n = node->Next;
    return n == &Buckets[bucket].Tail ? 0 : n;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017CFE0", prev__10cBucketManP10cBxObjNodei);
#ifdef SKIP_ASM
cBxObjNode* cBucketMan::prev(cBxObjNode* node, const int bucket)
{
    cBxObjNode* n = node->Prev;
    return n == &Buckets[bucket].Head ? 0 : n;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017CFE0", addfirst__10cBucketMani);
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

INCLUDE_ASM("_Unknown/tu_0017CFE0", addnext__10cBucketManP10cBxObjNodei);
#ifdef SKIP_ASM
cBxObjNode* cBucketMan::addnext(cBxObjNode* node, const int bucket)
{
    cBxObjNode* n = node->Next;
    return n == &Buckets[bucket].AddTail ? 0 : n;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017CFE0", updateBucket__10cBucketMani);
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

INCLUDE_ASM("_Unknown/tu_0017CFE0", func_0017D9D8__10cBucketMani);
#ifdef SKIP_ASM
void cBucketMan::func_0017D9D8(int bucket)
{
    for (cBxObjNode* node = first(bucket); node; node = next(node, bucket)) {
        node->func_0017DF00();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0017CFE0", purgeBucket__10cBucketMani);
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

INCLUDE_ASM("_Unknown/tu_0017CFE0", setsortflag__10cBucketMani);
#ifdef SKIP_ASM
void cBucketMan::setsortflag(int bucket)
{
    Buckets[bucket].Flags |= 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0017CFE0", func_0017DB00__10cBucketManii);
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

INCLUDE_ASM("_Unknown/tu_0017CFE0", _GLOBAL_$I$gBucketMan);

INCLUDE_ASM("_Unknown/tu_0017CFE0", nextNoSortIndex__14cBxSortObjNode);

INCLUDE_ASM("_Unknown/tu_0017CFE0", nextSortIndex__14cBxSortObjNode);

INCLUDE_ASM("_Unknown/tu_0017CFE0", init__14cBxSortObjNode);

INCLUDE_ASM("_Unknown/tu_0017CFE0", getSectionId__14cBxSortObjNode);

INCLUDE_ASM("_Unknown/tu_0017CFE0", getSortIndex__C14cBxSortObjNode);

INCLUDE_ASM("_Unknown/tu_0017CFE0", equal__C14cBxSortObjNodeP10cBxObjNode);

INCLUDE_ASM("_Unknown/tu_0017CFE0", compare__C14cBxSortObjNodeP10cBxObjNode);

void func_0017DCF0()
{
}

void func_0017DCF8()
{
}

INCLUDE_ASM("_Unknown/tu_0017CFE0", _$_14cBxSortObjNode);
#ifdef SKIP_ASM
cBxSortObjNode::~cBxSortObjNode()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0017CFE0", __tf14cBxSortObjNode);

INCLUDE_ASM("_Unknown/tu_0017CFE0", func_0017DD78__14cBxTypeObjNode);

INCLUDE_ASM("_Unknown/tu_0017CFE0", func_0017DD88__14cBxTypeObjNodei);

INCLUDE_ASM("_Unknown/tu_0017CFE0", func_0017DD98__14cBxTypeObjNode);

INCLUDE_ASM("_Unknown/tu_0017CFE0", func_0017DDA0__14cBxTypeObjNode);

void func_0017DDB0()
{
}

void func_0017DDB8()
{
}

INCLUDE_ASM("_Unknown/tu_0017CFE0", _$_14cBxTypeObjNode);
#ifdef SKIP_ASM
cBxTypeObjNode::~cBxTypeObjNode()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0017CFE0", __14cBxTypeObjNode);

INCLUDE_ASM("_Unknown/tu_0017CFE0", func_0017DDF8);

INCLUDE_ASM("_Unknown/tu_0017CFE0", _$_Q210cBucketMan13tBucketHeader);

void func_0017DED0()
{
}

void func_0017DED8()
{
}

INCLUDE_ASM("_Unknown/tu_0017CFE0", getSectionId__10cBxObjNode);

INCLUDE_ASM("_Unknown/tu_0017CFE0", getSortIndex__C10cBxObjNode);

INCLUDE_ASM("_Unknown/tu_0017CFE0", equal__C10cBxObjNodeP10cBxObjNode);

INCLUDE_ASM("_Unknown/tu_0017CFE0", compare__C10cBxObjNodeP10cBxObjNode);

void func_0017DF00()
{
}

void func_0017DF08()
{
}

// The default constructor: defined inline in bxobjnode.h, emitted here by #pragma implementation.
INCLUDE_ASM("_Unknown/tu_0017CFE0", __10cBxObjNode);

INCLUDE_ASM("_Unknown/tu_0017CFE0", func_0017DF30);

INCLUDE_ASM("_Unknown/tu_0017CFE0", func_0017DF70);

INCLUDE_ASM("_Unknown/tu_0017CFE0", func_0017DFB0);

INCLUDE_ASM("_Unknown/tu_0017CFE0", __tf19cBxTypeObjNodeState);

INCLUDE_ASM("_Unknown/tu_0017CFE0", __tf19cBxSortObjNodeState);

INCLUDE_ASM("_Unknown/tu_0017CFE0", func_0017E0B8);
