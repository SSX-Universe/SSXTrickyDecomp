#include "common.h"
#include "path/pathsys.h"
#include "ai/boarderstate.h"
#include "math/eamath.h"

extern tPathEventNode* D_00337EF0[];
extern int D_00337E70[0x20]; // the ID of each event type in the path data (SSX 3's kEventTypeToUID)

INCLUDE_ASM("path/basepath", initPath__5cPathPc);
#ifdef SKIP_ASM
// The data starts with a list of extra blocks (type, size, contents), then the counts, the start point and
// bounds, and the nodes and events.
int cPath::initPath(char* data)
{
    char* start = data;
    populateDataWithDefaults();
    int numBlocks;
    pathREAD_tInt32(&numBlocks, data);
    data += 4;
    for (int i = 0; i < numBlocks; i++) {
        int type;
        int size;
        pathREAD_tInt32(&type, data);
        data += 4;
        pathREAD_tInt32(&size, data);
        data += 4;
        populateData(data, type, size);
        data += size;
    }
    int value;
    pathREAD_tInt32(&value, data);
    data += 4;
    NumNodes = value;
    pathREAD_tInt32(&value, data);
    data += 4;
    NumEvents = value;
    pathREAD_t3Vector(&Start, data);
    data += sizeof(t3Vector);
    pathREAD_t3Vector(&MinBound, data);
    data += sizeof(t3Vector);
    pathREAD_t3Vector(&MaxBound, data);
    data += sizeof(t3Vector);
    Nodes = reinterpret_cast<tPathNode*>(data);
    for (int i = 0; i < NumNodes; i++) {
        populateNode(data, &Nodes[i]);
        data += sizeof(tPathNode);
    }
    Events = reinterpret_cast<tPathEventNode*>(data);
    for (int i = 0; i < NumEvents; i++) {
        populateEvent(data, &Events[i]);
        data += sizeof(tPathEventNode);
    }
    return data - start;
}
#endif

INCLUDE_ASM("path/basepath", populateNode__5cPathPcPQ25cPath9tPathNode);
#ifdef SKIP_ASM
void cPath::populateNode(char* data, tPathNode* node)
{
    pathREAD_t3Vector(&node->Dir, data);
    func_00198750(&node->Len, data + 0xC);
}
#endif

INCLUDE_ASM("path/basepath", populateEvent__5cPathPcP14tPathEventNode);
#ifdef SKIP_ASM
// Reads an event: its type's ID, argument, and the stretch of the path it covers.
void cPath::populateEvent(char* data, tPathEventNode* node)
{
    int uid;
    pathREAD_tInt32(&uid, data);
    data += 4;
    node->Type = tPathEventType_0;
    for (int i = 0; i < 0x20; i++) {
        if (D_00337E70[i] == uid) {
            node->Type = static_cast<tPathEventType>(i);
            break;
        }
    }
    pathREAD_tInt32(&node->Arg, data);
    data += 4;
    func_00198750(&node->ParamStart, data);
    data += 4;
    func_00198750(&node->ParamEnd, data);
}
#endif

INCLUDE_ASM("path/basepath", func_00197250__5cPathRC6t4vectP6t4vectPf);
#ifdef SKIP_ASM
// SSX 3's intersectPath, always measured in x and y only.
float cPath::func_00197250(const t4vect& position, t4vect* nearest, float* distance)
{
    t4Vector cur(Start, 1.0f);
    float bestDistSq = 1e37f;
    float param = 0.0f;
    float distSq = 0.0f;
    float total = 0.0f;
    for (int i = 0; i < NumNodes; i++) {
        t4Vector dir(Nodes[i].Dir, 0.0f);
        float len = Nodes[i].Len;
        t4Vector diff = static_cast<const t4Vector&>(position) - cur;
        float along = diff.Vector.X * dir.Vector.X + diff.Vector.Y * dir.Vector.Y;
        float t = bracket(0.0f, along, len);
        t4Vector point = cur + t * dir;
        diff = static_cast<const t4Vector&>(position) - point;
        float sq = diff.Vector.X * diff.Vector.X + diff.Vector.Y * diff.Vector.Y;
        if (sq < bestDistSq) {
            bestDistSq = sq;
            distSq = sq;
            param = total + t;
            *nearest = point;
        }
        total += len;
        cur += len * dir;
    }
    *distance = EA::Math::fSqrt(distSq);
    return param;
}
#endif

INCLUDE_ASM("path/basepath", func_00197478__5cPathRC6t4vectP6t4vectPfP13tAIUnknown390);
#ifdef SKIP_ASM
// 98.0%, see doc/problematic_functions.md
// As func_00197250, but resumes from the last result when it holds a segment, and stores the segment the nearest
// point is on back into it. A resumed search stops at the first segment whose nearest point is inside it, or once
// it is more than 3000 units past where it started.
float cPath::func_00197478(const t4vect& position, t4vect* nearest, float* distance, tAIUnknown390* last)
{
    float bestDistSq = 1e37f;
    float param = 0.0f;
    float distSq = 0.0f;
    bool resume = last->Unknown14 >= 0;
    t4Vector cur;
    float total;
    float limit;
    int i;
    if (resume) {
        total = last->Unknown10;
        i = last->Unknown14;
        cur = last->Unknown00;
        limit = total + 3000.0f;
    } else {
        i = 0;
        total = 0.0f;
        limit = 1e37f;
        cur = t4Vector(Start, 1.0f);
    }
    for (; i < NumNodes; i++) {
        t4Vector dir(Nodes[i].Dir, 0.0f);
        float len = Nodes[i].Len;
        t4Vector diff = static_cast<const t4Vector&>(position) - cur;
        float along = diff.Vector.X * dir.Vector.X + diff.Vector.Y * dir.Vector.Y;
        float t = bracket(0.0f, along, len);
        t4Vector point = cur + t * dir;
        diff = static_cast<const t4Vector&>(position) - point;
        float sq = diff.Vector.X * diff.Vector.X + diff.Vector.Y * diff.Vector.Y;
        if (sq < bestDistSq) {
            bestDistSq = sq;
            distSq = sq;
            param = total + t;
            *nearest = point;
            last->Unknown00 = cur;
            last->Unknown10 = total;
            last->Unknown14 = i;
            if (resume && t == along) {
                break;
            }
        }
        if (total > limit) {
            break;
        }
        total += len;
        cur += len * dir;
    }
    *distance = EA::Math::fSqrt(distSq);
    return param;
}
#endif

INCLUDE_ASM("path/basepath", func_00197738__5cPathf);
#ifdef SKIP_ASM
// The direction of the segment that holds the distance (SSX 3's getPathHeading).
t4Vector cPath::func_00197738(float distance)
{
    for (int i = 0;; i++) {
        tPathNode* node = &Nodes[i];
        if (i == NumNodes - 1 || distance <= node->Len) {
            return t4Vector(node->Dir, 0.0f);
        }
        distance -= node->Len;
    }
}
#endif

INCLUDE_ASM("path/basepath", func_001977A0__5cPathii);
#ifdef SKIP_ASM
// The first event of a type with an argument, or 0.
tPathEventNode* cPath::func_001977A0(int type, int arg)
{
    tPathEventNode* event = Events;
    for (int i = 0; i < NumEvents; i++, event++) {
        if (event->Type == type && event->Arg == arg) {
            return event;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("path/basepath", func_001977F0__5cPathi);
#ifdef SKIP_ASM
// The first event of a type, or 0.
tPathEventNode* cPath::func_001977F0(int type)
{
    tPathEventNode* event = Events;
    for (int i = 0; i < NumEvents; i++, event++) {
        if (event->Type == type) {
            return event;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("path/basepath", getProximity__C5cPathRC6t4vect);
#ifdef SKIP_ASM
float cPath::getProximity(const t4vect& position) const
{
    float dx = 0.0f;
    float dy = 0.0f;
    float dz = 0.0f;
    if (position.Vector.X < MinBound.Vector.X) {
        dx = MinBound.Vector.X - position.Vector.X;
    } else if (position.Vector.X > MaxBound.Vector.X) {
        dx = position.Vector.X - MaxBound.Vector.X;
    }
    const t3Vector& lo = MinBound;
    if (position.Vector.Y < lo.Vector.Y) {
        dy = lo.Vector.Y - position.Vector.Y;
    } else if (position.Vector.Y > MaxBound.Vector.Y) {
        dy = position.Vector.Y - MaxBound.Vector.Y;
    }
    if (position.Vector.Z < lo.Vector.Z) {
        dz = lo.Vector.Z - position.Vector.Z;
    } else if (position.Vector.Z > MaxBound.Vector.Z) {
        dz = position.Vector.Z - MaxBound.Vector.Z;
    }
    if (dx > dy) {
        if (dx < dz) {
            return dz;
        }
        return dx;
    }
    if (dy < dz) {
        return dz;
    }
    return dy;
}
#endif

INCLUDE_ASM("path/basepath", getEventsInRange__5cPathffPPP14tPathEventNodePii);
#ifdef SKIP_ASM
int cPath::getEventsInRange(float l, float h, tPathEventNode*** list, int* typeMask, int index)
{
    if (h < l) {
        return 0;
    }
    *list = &D_00337EF0[index];
    int n = 0;
    for (int i = 0; i < NumEvents; i++) {
        if (h < Events[i].ParamStart || Events[i].ParamEnd < l) {
            continue;
        }
        if (l < Events[i].ParamStart || h < Events[i].ParamEnd) {
            *typeMask |= 1 << Events[i].Type;
        }
        (*list)[n++] = &Events[i];
    }
    *list = D_00337EF0;
    return n;
}
#endif

INCLUDE_ASM("path/basepath", getPathPos__C5cPathfPb);
#ifdef SKIP_ASM
t4Vector cPath::getPathPos(float distance, bool* onPath) const
{
    t4Vector pos(Start, 1.0f);
    if (onPath) {
        *onPath = true;
    }
    for (int i = 0;; i++) {
        const tPathNode* node = &Nodes[i];
        if (i == NumNodes) {
            if (onPath) {
                *onPath = false;
            }
            return pos;
        }
        float len = node->Len;
        if (distance < len) {
            return pos + distance * t4Vector(node->Dir, 0.0f);
        }
        distance -= len;
        pos += len * t4Vector(node->Dir, 0.0f);
    }
}
#endif

INCLUDE_ASM("path/basepath", getLength__C5cPath);
#ifdef SKIP_ASM
float cPath::getLength() const
{
    float len = 0.0f;
    int i = 0;
    if (NumNodes > 0) {
        do {
            len += Nodes[i].Len;
            i++;
        } while (i < NumNodes);
    }
    return len;
}
#endif

INCLUDE_ASM("path/basepath", isForkInPath__5cPathff);
#ifdef SKIP_ASM
bool cPath::isForkInPath(float l, float h)
{
    for (int i = 0; i < NumEvents; i++) {
        if (!(h < Events[i].ParamStart) && !(Events[i].ParamEnd < l)) {
            if (Events[i].Type == 0x1F) {
                return true;
            }
        }
    }
    return false;
}
#endif

INCLUDE_ASM("path/basepath", isPathInBox__C5cPathRC8t3VectorT1);
#ifdef SKIP_ASM
bool cPath::isPathInBox(const t3Vector& boxMin, const t3Vector& boxMax) const
{
    const t3Vector& lo = MinBound;
    if (boxMax.Vector.X < lo.Vector.X) {
        return false;
    }
    if (boxMax.Vector.Y < lo.Vector.Y) {
        return false;
    }
    const t3Vector& hi = MaxBound;
    if (hi.Vector.X < boxMin.Vector.X) {
        return false;
    }
    if (boxMin.Vector.Y > hi.Vector.Y) {
        return false;
    }
    return true;
}
#endif

INCLUDE_ASM("path/basepath", _GLOBAL_$I$initPath__5cPathPc);
#ifdef SKIP_ASM
static const t3Vector D_003CE228 = t3Vector(1.0f, 0.0f, 1.0f);
static const t3Vector D_003CE218 = t3Vector(0.5f, 0.0f, 0.5f);
static const t3Vector D_003CE208 = t3Vector(0.0f, 0.0f, 1.0f);
static const t3Vector D_003CE1F8 = t3Vector(0.0f, 0.0f, 0.5f);
#endif

void cPath::populateData(char* p, int id, int size)
{
}

void cPath::populateDataWithDefaults()
{
}

INCLUDE_ASM("path/basepath", getNumEvents__C5cPath);
#ifdef SKIP_ASM
int cPath::getNumEvents() const
{
    return NumEvents;
}
#endif

INCLUDE_ASM("path/basepath", getAllEvents__5cPath);
#ifdef SKIP_ASM
tPathEventNode* cPath::getAllEvents()
{
    return Events;
}
#endif

INCLUDE_ASM("path/basepath", getStart__C5cPath);
#ifdef SKIP_ASM
t4Vector cPath::getStart() const
{
    return t4Vector(Start, 1.0f);
}
#endif

INCLUDE_ASM("path/basepath", __tf5cPath);

INCLUDE_ASM("path/basepath", func_00197D70__FRC8t4Vectorf);
#ifdef SKIP_ASM
// The same code as the inline operator* in math/vector.h.
t4Vector func_00197D70(const t4Vector& a, float scale)
{
    return a * scale;
}
#endif

// The unit's initialised data. It follows the functions: GCC names the static initialiser after the first global
// that a file defines, and retail's is named after a function.
// The ID of each event type in the path data (SSX 3's kEventTypeToUID).
int D_00337E70[0x20] = {
    -1, 0, 1, 2, 3, 4, 5, 6,
    7, 8, 9, 10, 11, 12, 13, 14,
    15, 16, 17, 18, 19, 20, 21, 22,
    23, 100, 101, 102, 103, 104, 105, 300
};
tPathEventNode* D_00337EF0[50] = { 0 };
