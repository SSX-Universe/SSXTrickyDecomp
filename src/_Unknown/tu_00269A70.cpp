#include "common.h"
#ifdef SKIP_ASM
#include "ai/aiworld.h"
#include "fe/fe3danim.h"
#include "object/counternode.h"

int bxStringHash(char* name);
#endif

INCLUDE_ASM("_Unknown/tu_00269A70", func_00269A70__13cFE3DGeometryPc);
#ifdef SKIP_ASM
void cFE3DGeometry::func_00269A70(char* name)
{
    unsigned int hash = bxStringHash(name);
    Unknown0A0 = reinterpret_cast<tInstanceRecord*>(D_00346488.Resolver.RefMan.func_002550C8(hash));
    if (Unknown0A0) {
        Unknown0A0->m_iFlags = (Unknown0A0->m_iFlags & ~2u) | 4;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00269A70", func_00269AD0__13cFE3DGeometryP8t4Vector);
#ifdef SKIP_ASM
void cFE3DGeometry::func_00269AD0(t4Vector* out)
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
