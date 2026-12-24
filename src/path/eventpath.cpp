#ifdef SKIP_ASM
#pragma implementation "eventpath.h"
#endif
#include "common.h"
#ifdef SKIP_ASM
#include "path/pathsys.h"
#endif

// Descriptive name: the extra block that an event path has in the path data.
enum tEventPathBlock { kEventPathBlock_BaseDistanceLeft = 0 };

INCLUDE_ASM("path/eventpath", populateDataWithDefaults__10cEventPath);
#ifdef SKIP_ASM
void cEventPath::populateDataWithDefaults()
{
    BaseDistanceLeft = 0.0f;
}
#endif

INCLUDE_ASM("path/eventpath", populateData__10cEventPathPcii);
#ifdef SKIP_ASM
void cEventPath::populateData(char* p, int id, int size)
{
    if (id == kEventPathBlock_BaseDistanceLeft) {
        pathREAD_float(&BaseDistanceLeft, p);
    }
}
#endif

INCLUDE_ASM("path/eventpath", getEventsInRange__10cEventPathffPPP14tPathEventNodePii);
#ifdef SKIP_ASM
int cEventPath::getEventsInRange(float l, float h, tPathEventNode*** list, int* typeMask, int index)
{
    return cPath::getEventsInRange(BaseDistanceLeft - l, BaseDistanceLeft - h, list, typeMask, index);
}
#endif

INCLUDE_ASM("path/eventpath", isForkInPath__10cEventPathff);
#ifdef SKIP_ASM
// A distance below zero stands for the start or the end of the path.
bool cEventPath::isForkInPath(float l, float h)
{
    float start = l < 0.0f ? 0.0f : BaseDistanceLeft - l;
    float end = h < 0.0f ? getLength() : BaseDistanceLeft - h;
    return cPath::isForkInPath(start, end);
}
#endif

INCLUDE_ASM("path/eventpath", _GLOBAL_$I$populateDataWithDefaults__10cEventPath);
#ifdef SKIP_ASM
// Descriptive names: colours that the file makes and doesn't use.
static const t3Vector EventPathMagenta = t3Vector(1.0f, 0.0f, 1.0f);
static const t3Vector EventPathPurple = t3Vector(0.5f, 0.0f, 0.5f);
static const t3Vector EventPathBlue = t3Vector(0.0f, 0.0f, 1.0f);
static const t3Vector EventPathDarkBlue = t3Vector(0.0f, 0.0f, 0.5f);
#endif

INCLUDE_ASM("path/eventpath", getBaseDistanceLeft__C10cEventPath);

INCLUDE_RODATA("path/eventpath", D_0038AC10);

INCLUDE_ASM("path/eventpath", __tf10cEventPath);
