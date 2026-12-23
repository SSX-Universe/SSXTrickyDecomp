#include "common.h"
#include "ai/ai.h"
#include "bx/appman.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("_Unknown/tu_00125088", func_00125088__8cBoarder);

INCLUDE_ASM("_Unknown/tu_00125088", func_001257A0);

INCLUDE_ASM("_Unknown/tu_00125088", func_00125A00);

INCLUDE_ASM("_Unknown/tu_00125088", func_00125C48__8cBoarderRC8t4Vector);
#ifdef SKIP_ASM
void cBoarder::func_00125C48(const t4Vector& vector)
{
    float change = vector * Unknown2F0;
    float total = Unknown2E4;
    Unknown2E4 = total + (change > 0.0f ? 1.0f - change : 1.0f);
    Unknown2F0 = vector;
}
#endif

INCLUDE_ASM("_Unknown/tu_00125088", func_00125CB8__8cBoarder);

INCLUDE_ASM("_Unknown/tu_00125088", func_00126250__8cBoarder);

INCLUDE_ASM("_Unknown/tu_00125088", func_00126540);

INCLUDE_ASM("_Unknown/tu_00125088", func_00126748__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_00126748()
{
    Unknown470.Update();
    Unknown470.GetBoundBox(reinterpret_cast<tBoundBox&>(Unknown6E0));
    D_00337C58->Unknown730->Unknown30->func_0014FE68(&Unknown700);
}
#endif

INCLUDE_ASM("_Unknown/tu_00125088", func_001267A0__8cBoarderRC8t4Vector);
#ifdef SKIP_ASM
// Moves the rider's collision spheres and box (SSX 3's cRider::moveFromCollision).
void cBoarder::func_001267A0(const t4Vector& offset)
{
    t4Vector move = offset; // retail works this out too and then moves by offset
    if (Unknown424 == 2) {
        float depth = offset * Unknown2A0;
        if (depth < 0.0f) {
            move = offset + depth * Unknown2A0;
        }
    }
    Unknown470.ApplyOffset(offset);
    static_cast<t4Vector&>(Unknown6E0[0]) += offset;
    static_cast<t4Vector&>(Unknown6E0[1]) += offset;
    D_00337C58->Unknown730->Unknown30->func_0014FE68(&Unknown700);
}
#endif

INCLUDE_ASM("_Unknown/tu_00125088", func_00126888);

INCLUDE_ASM("_Unknown/tu_00125088", func_00126908);

INCLUDE_ASM("_Unknown/tu_00125088", func_00126918);
