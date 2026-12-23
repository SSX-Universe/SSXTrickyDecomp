#include "common.h"
#ifdef SKIP_ASM
#include "ai/aiworld.h"
#include "fe/fe3danim.h"
#include "object/counternode.h"

int bxStringHash(char* name);
#endif

INCLUDE_ASM("_Unknown/tu_00269A70", setInstanceByName__13cFE3DGeometryPc);
#ifdef SKIP_ASM
void cFE3DGeometry::setInstanceByName(char* name)
{
    unsigned int hash = bxStringHash(name);
    Unknown0A0 = reinterpret_cast<tInstanceRecord*>(gCourseData.Resolver.RefMan.findInstanceByHash(hash));
    if (Unknown0A0) {
        Unknown0A0->m_iFlags = (Unknown0A0->m_iFlags & ~2u) | 4;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00269A70", getInstancePosition__13cFE3DGeometryP8t4Vector);
#ifdef SKIP_ASM
void cFE3DGeometry::getInstancePosition(t4Vector* out)
{
    if (Unknown0A0) {
        const t4Matrix& transform = Unknown0A0->m_fmTransform;
        out->Vector.X = transform.Rows[3].Vector.X;
        out->Vector.Y = transform.Rows[3].Vector.Y;
        out->Vector.Z = transform.Rows[3].Vector.Z;
        out->Vector.W = 1.0f;
    }
}
#endif
