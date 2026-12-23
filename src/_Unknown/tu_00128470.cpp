#include "common.h"
#include "ai/ai.h"
#include "math/quat.h"

INCLUDE_ASM("_Unknown/tu_00128470", func_00128470__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_00128470()
{
    func_0011F610(1);
    if (Unknown428 == 10) {
        func_001284E0(0.0f);
        func_00126E30();
    } else {
        Unknown1C8 = Unknown208.Vector.X;
        func_001284E0(0.0f);
        func_0011F608(0xD);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00128470", func_001284E0__8cBoarderf);

INCLUDE_ASM("_Unknown/tu_00128470", func_00128A18);

INCLUDE_ASM("_Unknown/tu_00128470", func_00128AE8);

INCLUDE_ASM("_Unknown/tu_00128470", func_00128E20__8cBoarder);
#ifdef SKIP_ASM
// Turns the rider to the start's direction.
void cBoarder::func_00128E20()
{
    identity(reinterpret_cast<tquat&>(Unknown170));
    func_00128E90(t4Vector(0.0f, 0.0f, 1.0f, 0.0f), -1.5707964f);
}
#endif

INCLUDE_ASM("_Unknown/tu_00128470", func_00128E90__8cBoarderRC8t4Vectorf);
#ifdef SKIP_ASM
// SSX 3's cRider::rotateOrientation: turns the rider about axis.
void cBoarder::func_00128E90(const t4Vector& axis, float angle)
{
    float sine;
    float cosine;
    func_00250C10(angle * 0.5f, &sine, &cosine);
    reinterpret_cast<tquat&>(Unknown170) = multiply(tquat(cosine, sine * axis.Vector.X, sine * axis.Vector.Y, sine * axis.Vector.Z),
                            reinterpret_cast<const tquat&>(Unknown170));
    func_00129008();
}
#endif

INCLUDE_ASM("_Unknown/tu_00128470", func_00129008__8cBoarder);

INCLUDE_ASM("_Unknown/tu_00128470", func_00129500__8cBoarder);

INCLUDE_ASM("_Unknown/tu_00128470", func_00129628__8cBoarder);

INCLUDE_ASM("_Unknown/tu_00128470", func_0012AE18);

INCLUDE_ASM("_Unknown/tu_00128470", func_0012B340);

INCLUDE_ASM("_Unknown/tu_00128470", func_0012BA78);

INCLUDE_ASM("_Unknown/tu_00128470", func_0012BEE0__8cBoarder);

INCLUDE_ASM("_Unknown/tu_00128470", func_0012BFF0);

INCLUDE_ASM("_Unknown/tu_00128470", func_0012C070);

INCLUDE_ASM("_Unknown/tu_00128470", func_0012C088);

INCLUDE_ASM("_Unknown/tu_00128470", func_0012C0B8);
