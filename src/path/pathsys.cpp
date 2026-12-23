#include "common.h"
#include "path/pathsys.h"

extern tPathEventNode* D_00337EF0[];

INCLUDE_ASM("path/pathsys", getEventsInRange__5cPathffPPP14tPathEventNodePii);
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

INCLUDE_ASM("path/pathsys", getPathPos__C5cPathfPb);
#ifdef SKIP_ASM
// 4.2%, see doc/problematic_functions.md
// The position at a distance along the path; *onPath tells whether the path is that long.
t4Vector cPath::getPathPos(float distance, bool* onPath) const
{
    t4Vector pos(Start.Vector.X, Start.Vector.Y, Start.Vector.Z, 1.0f);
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
        if (distance < node->Len) {
            return t4Vector(pos.Vector.X + node->Dir.Vector.X * distance, pos.Vector.Y + node->Dir.Vector.Y * distance,
                            pos.Vector.Z + node->Dir.Vector.Z * distance, pos.Vector.W);
        }
        pos.Vector.X += node->Dir.Vector.X * node->Len;
        pos.Vector.Y += node->Dir.Vector.Y * node->Len;
        pos.Vector.Z += node->Dir.Vector.Z * node->Len;
        distance -= node->Len;
    }
}
#endif

INCLUDE_ASM("path/pathsys", getLength__C5cPath);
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

INCLUDE_ASM("path/pathsys", isForkInPath__5cPathff);
#ifdef SKIP_ASM
// 96.4%, see doc/problematic_functions.md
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

INCLUDE_ASM("path/pathsys", isPathInBox__C5cPathRC8t3VectorT1);
#ifdef SKIP_ASM
// 93.3%, see doc/problematic_functions.md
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

INCLUDE_ASM("path/pathsys", _GLOBAL_$I$getEventsInRange__5cPathffPPP14tPathEventNodePii);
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
