#include "common.h"
#include "path/pathsys.h"

extern tPathEventNode* D_00337EF0[];

INCLUDE_ASM("path/pathsys", initPath__5cPathPc);

INCLUDE_ASM("path/pathsys", func_00197130);

INCLUDE_ASM("path/pathsys", func_00197170);

INCLUDE_ASM("path/pathsys", func_00197250__5cPathRC6t4vectP6t4vectPf);

INCLUDE_ASM("path/pathsys", func_00197478__5cPathRC6t4vectP6t4vectPfP13tAIUnknown390);

INCLUDE_ASM("path/pathsys", func_00197738__5cPathf);

INCLUDE_ASM("path/pathsys", func_001977A0);

INCLUDE_ASM("path/pathsys", func_001977F0__5cPathi);

INCLUDE_ASM("path/pathsys", func_00197830);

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

INCLUDE_ASM("path/pathsys", func_00197CF0);

INCLUDE_ASM("path/pathsys", func_00197CF8);

INCLUDE_ASM("path/pathsys", func_00197D00);

INCLUDE_ASM("path/pathsys", __tf5cPath);

INCLUDE_ASM("path/pathsys", func_00197D70);
