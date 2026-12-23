#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "fe3dstate.h"
#endif
#include "fe/fe3dstate.h"

INCLUDE_ASM("_Unknown/tu_002AD250", unknownSlot5__11cFE3DWidget);
#ifdef SKIP_ASM
// 83.4%, see doc/problematic_functions.md
void cFE3DWidget::unknownSlot5()
{
    if (Unknown20 < 5 && Unknown20 >= 3) {
        t4Vector size;
        unknownSlot37(&size);
        func_002AC348(Unknown20, size);
    } else {
        cFE3DThing::unknownSlot5();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002AD250", unknownSlot7__11cFE3DWidget);

INCLUDE_ASM("_Unknown/tu_002AD250", unknownSlot8__11cFE3DWidget);

INCLUDE_ASM("_Unknown/tu_002AD250", func_002AD728);

void func_002AD7D0()
{
}

INCLUDE_ASM("_Unknown/tu_002AD250", unknownSlot15__11cFE3DWidget);
#ifdef SKIP_ASM
int cFE3DWidget::unknownSlot15()
{
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_002AD250", func_002AD7E0__11cFE3DWidget);
#ifdef SKIP_ASM
cFE3DState* cFE3DWidget::func_002AD7E0()
{
    return Unknown0EC;
}
#endif

INCLUDE_ASM("_Unknown/tu_002AD250", func_002AD7E8__11cFE3DWidgetffff);
#ifdef SKIP_ASM
void cFE3DWidget::func_002AD7E8(float x, float y, float z, float w)
{
    unknownSlot38(t4Vector(x, y, z, w));
}
#endif

INCLUDE_ASM("_Unknown/tu_002AD250", unknownSlot38__11cFE3DWidgetRC8t4Vector);
#ifdef SKIP_ASM
void cFE3DWidget::unknownSlot38(const t4Vector& value)
{
    Unknown100 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_002AD250", unknownSlot37__11cFE3DWidgetP8t4Vector);
#ifdef SKIP_ASM
void cFE3DWidget::unknownSlot37(t4Vector* out)
{
    *out = Unknown100;
}
#endif

INCLUDE_ASM("_Unknown/tu_002AD250", unknownSlot36__11cFE3DWidgetP8t3VectorT1);
#ifdef SKIP_ASM
// 86.5%, see doc/problematic_functions.md
void cFE3DWidget::unknownSlot36(t3Vector* min, t3Vector* max)
{
    const t3Vector* pos = reinterpret_cast<const t3Vector*>(&Unknown80);
    t4Vector size;
    *min = *pos;
    unknownSlot37(&size);
    max->Vector.X = pos->Vector.X + size.Vector.X;
    max->Vector.Y = pos->Vector.Y + size.Vector.Y;
    max->Vector.Z = pos->Vector.Z + size.Vector.Z;
}
#endif

INCLUDE_ASM("_Unknown/tu_002AD250", unknownSlot35__11cFE3DWidgetRC6tVec4F);
#ifdef SKIP_ASM
void cFE3DWidget::unknownSlot35(const tVec4F& value)
{
    Unknown0DC = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_002AD250", unknownSlot34__11cFE3DWidgetRC6tVec4F);
#ifdef SKIP_ASM
void cFE3DWidget::unknownSlot34(const tVec4F& value)
{
    Unknown0CC = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_002AD250", unknownSlot33__11cFE3DWidgetRC6tVec4F);
#ifdef SKIP_ASM
void cFE3DWidget::unknownSlot33(const tVec4F& value)
{
    Unknown0BC = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_002AD250", unknownSlot32__11cFE3DWidgetRC6tVec4F);
#ifdef SKIP_ASM
void cFE3DWidget::unknownSlot32(const tVec4F& value)
{
    Unknown0AC = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_002AD250", func_002AD988__11cFE3DWidget);

INCLUDE_ASM("_Unknown/tu_002AD250", unknownSlot31__11cFE3DWidgeti);

INCLUDE_ASM("_Unknown/tu_002AD250", unknownSlot30__11cFE3DWidgeti);

INCLUDE_ASM("_Unknown/tu_002AD250", unknownSlot29__11cFE3DWidgeti);

INCLUDE_ASM("_Unknown/tu_002AD250", func_002ADA38__11cFE3DWidget);
#ifdef SKIP_ASM
int cFE3DWidget::func_002ADA38()
{
    return Unknown0A8;
}
#endif

INCLUDE_ASM("_Unknown/tu_002AD250", func_002ADA40__11cFE3DWidget);
#ifdef SKIP_ASM
int cFE3DWidget::func_002ADA40()
{
    return Unknown0A4;
}
#endif

INCLUDE_ASM("_Unknown/tu_002AD250", func_002ADA48__11cFE3DWidget);
#ifdef SKIP_ASM
int cFE3DWidget::func_002ADA48()
{
    return Unknown0A0;
}
#endif

INCLUDE_ASM("_Unknown/tu_002AD250", func_002ADA50__11cFE3DWidget);
#ifdef SKIP_ASM
int cFE3DWidget::func_002ADA50()
{
    return reinterpret_cast<int>(Unknown0F0);
}
#endif

INCLUDE_ASM("_Unknown/tu_002AD250", func_002ADA58__11cFE3DWidgetii);
#ifdef SKIP_ASM
void cFE3DWidget::func_002ADA58(int type, int value)
{
    D_00347E10[0] = type;
    D_00347E10[0x10] = value;
    D_00347E10[0xF] = 1;
    unknownSlot28(D_00347E10);
}
#endif

INCLUDE_ASM("_Unknown/tu_002AD250", unknownSlot28__11cFE3DWidgetPCi);
#ifdef SKIP_ASM
int cFE3DWidget::unknownSlot28(const int* message)
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_002AD250", _$_11cFE3DWidget);
#ifdef SKIP_ASM
cFE3DWidget::~cFE3DWidget()
{
}
#endif
