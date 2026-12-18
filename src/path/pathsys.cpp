#include "common.h"
#include "path/pathsys.h"

extern tPathEventNode* D_00337EF0[];

INCLUDE_ASM("path/pathsys", getEventsInRange__5cPathffPPP14tPathEventNodePii);
#ifdef SKIP_ASM
// 85%, see doc/problematic_functions.md
int cPath::getEventsInRange(float l, float h, tPathEventNode*** list, int* typeMask, int index)
{
    if (h < l) {
        return 0;
    }
    *list = &D_00337EF0[index];
    int n = 0;
    for (int i = 0; i < NumEvents; i++) {
        tPathEventNode* event = &Events[i];
        if (h < event->ParamStart || event->ParamEnd < l) {
            continue;
        }
        if (l < event->ParamStart || h < event->ParamEnd) {
            *typeMask |= 1 << event->Type;
        }
        (*list)[n++] = event;
    }
    *list = D_00337EF0;
    return n;
}
#endif

INCLUDE_ASM("path/pathsys", func_001979F8);

INCLUDE_ASM("path/pathsys", getLength__C5cPath);
#ifdef SKIP_ASM
// 65%, see doc/problematic_functions.md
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
// 82%, see doc/problematic_functions.md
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
// 93%, see doc/problematic_functions.md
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

INCLUDE_ASM("path/pathsys", func_00197C78);

void cPath::populateData(char* p, int id, int size)
{
}

void cPath::populateDataWithDefaults()
{
}
