#include "common.h"
#ifdef SKIP_ASM
#include "path/pathsys.h"
#endif

INCLUDE_ASM("_Unknown/tu_00196990", populateDataWithDefaults__10cEventPath);
#ifdef SKIP_ASM
void cEventPath::populateDataWithDefaults()
{
    BaseDistanceLeft = 0.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_00196990", populateData__10cEventPathPcii);
#ifdef SKIP_ASM
void cEventPath::populateData(char* p, int id, int size)
{
    if (!id) {
        pathREAD_float(&BaseDistanceLeft, p);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00196990", getEventsInRange__10cEventPathffPPP14tPathEventNodePii);
#ifdef SKIP_ASM
int cEventPath::getEventsInRange(float l, float h, tPathEventNode*** list, int* typeMask, int index)
{
    return cPath::getEventsInRange(BaseDistanceLeft - l, BaseDistanceLeft - h, list, typeMask, index);
}
#endif

INCLUDE_ASM("_Unknown/tu_00196990", isForkInPath__10cEventPathff);
#ifdef SKIP_ASM
bool cEventPath::isForkInPath(float l, float h)
{
    float start = l < 0.0f ? 0.0f : BaseDistanceLeft - l;
    float end = h < 0.0f ? getLength() : BaseDistanceLeft - h;
    return cPath::isForkInPath(start, end);
}
#endif

INCLUDE_ASM("_Unknown/tu_00196990", _GLOBAL_$I$populateDataWithDefaults__10cEventPath);
#ifdef SKIP_ASM
static const t3Vector D_003CDFA8 = t3Vector(1.0f, 0.0f, 1.0f);
static const t3Vector D_003CDF98 = t3Vector(0.5f, 0.0f, 0.5f);
static const t3Vector D_003CDF88 = t3Vector(0.0f, 0.0f, 1.0f);
static const t3Vector D_003CDF78 = t3Vector(0.0f, 0.0f, 0.5f);
#endif

INCLUDE_ASM("_Unknown/tu_00196990", getBaseDistanceLeft__C10cEventPath);
#ifdef SKIP_ASM
float cEventPath::getBaseDistanceLeft() const
{
    return BaseDistanceLeft;
}
#endif

INCLUDE_RODATA("_Unknown/tu_00196990", D_0038AC10);

INCLUDE_ASM("_Unknown/tu_00196990", __tf10cEventPath);
