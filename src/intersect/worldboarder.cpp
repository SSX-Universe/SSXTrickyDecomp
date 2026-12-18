// Descriptive file name (the real one isn't known).
#include "common.h"
#include "intersect/worldboarder.h"

INCLUDE_ASM("intersect/worldboarder", func_002578C0);

INCLUDE_ASM("intersect/worldboarder", Transform__13cWorldBoarderRC8t4Matrixf);
#ifdef SKIP_ASM
// 74%, see doc/problematic_functions.md
void cWorldBoarder::Transform(const t4Matrix& matrix, float scale)
{
    localTree = *st;
    st = &localTree;
    localTree.ApplyTransform(matrix, scale);
    IsTransformed = 1;
}
#endif

INCLUDE_ASM("intersect/worldboarder", UnTransform__13cWorldBoarder);
#ifdef SKIP_ASM
void cWorldBoarder::UnTransform()
{
    st = origSt;
    IsTransformed = 0;
}
#endif

INCLUDE_ASM("intersect/worldboarder", func_00257988);

INCLUDE_ASM("intersect/worldboarder", func_00257A50);

INCLUDE_ASM("intersect/worldboarder", func_00257AF8);

INCLUDE_ASM("intersect/worldboarder", func_00257BA8);

INCLUDE_ASM("intersect/worldboarder", GetIdealParam__C13cWorldBoarder);
#ifdef SKIP_ASM
float cWorldBoarder::GetIdealParam() const
{
    return Precision != 0 ? st->boundRad * 2.0f : -1.0f;
}
#endif

INCLUDE_ASM("intersect/worldboarder", func_00257C80__13cWorldBoarderi);
#ifdef SKIP_ASM
void cWorldBoarder::func_00257C80(int value)
{
    Unknown2F0 = value;
}
#endif

INCLUDE_ASM("intersect/worldboarder", func_00257C88__13cWorldBoarderRC8t4Vector);
#ifdef SKIP_ASM
// 50%, see doc/problematic_functions.md
void cWorldBoarder::func_00257C88(const t4Vector& vector)
{
    Unknown2D0 = 1;
    Unknown2E0 = vector;
}
#endif

INCLUDE_ASM("intersect/worldboarder", _$_13cWorldBoarder);
#ifdef SKIP_ASM
cWorldBoarder::~cWorldBoarder()
{
}
#endif
