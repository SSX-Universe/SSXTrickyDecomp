// Descriptive file name (the real one isn't known).
#include "common.h"
#include "math/eamath.h"
#ifdef SKIP_ASM
#include "ai/ai.h"
#include "ui/hudoverlay.h"
#include "ui/overlayman_callees.h"

extern int D_003381E4;
extern tHUDTable D_0033CA40[];
#endif

INCLUDE_ASM("ui/hudoverlay", func_0019E888);

INCLUDE_ASM("ui/hudoverlay", func_001C0050__11cHUDOverlayi);
#ifdef SKIP_ASM
void cHUDOverlay::func_001C0050(int arg)
{
    func_001A1968();
}
#endif

INCLUDE_ASM("ui/hudoverlay", func_001C0048__11cHUDOverlayi);
#ifdef SKIP_ASM
void cHUDOverlay::func_001C0048(int arg)
{
    func_001A1968();
}
#endif

INCLUDE_ASM("ui/hudoverlay", func_001A1968__11cHUDOverlay);

INCLUDE_ASM("ui/hudoverlay", func_001A1E50__11cHUDOverlayfi);
#ifdef SKIP_ASM
// 96.8%, see doc/problematic_functions.md
bool cHUDOverlay::func_001A1E50(float position, int type)
{
    for (int i = 0; i < 25; i++) {
        if (MarkerTypes[i] == type) {
            float distance = position - MarkerPositions[i];
            if (__builtin_fabsf(distance) < 500.0f) {
                return true;
            }
        }
    }
    return false;
}
#endif

INCLUDE_ASM("ui/hudoverlay", func_001A1EB0__11cHUDOverlay);
#ifdef SKIP_ASM
void cHUDOverlay::func_001A1EB0()
{
    if (func_0017F158(D_00337C58->Unknown730) == 0) {
        Unknown104 = Unknown10C;
    } else if (func_0017F158(D_00337C58->Unknown730) == 1) {
        Unknown104 = Unknown108;
    } else {
        Unknown104 = Unknown110;
    }
}
#endif

INCLUDE_ASM("ui/hudoverlay", func_001A88F8__11cHUDOverlay);

INCLUDE_ASM("ui/hudoverlay", func_001C0060__11cHUDOverlay);

INCLUDE_ASM("ui/hudoverlay", func_001C0058__11cHUDOverlay);

INCLUDE_ASM("ui/hudoverlay", func_001A2C40);

INCLUDE_ASM("ui/hudoverlay", func_001A4F70);

INCLUDE_ASM("ui/hudoverlay", func_001A6860__11cHUDOverlayi);
#ifdef SKIP_ASM
void cHUDOverlay::func_001A6860(int index)
{
    switch (D_00337C58->Unknown730->Unknown298) {
    case 1:
        D_003381E4 = 0;
        break;
    case 2:
        if (!D_00337C58->Unknown730->func_0017F190()) {
            if (index == 0) {
                D_003381E4 = 1;
            } else if (index == 1) {
                D_003381E4 = 2;
            }
        }
        break;
    }
}
#endif

INCLUDE_ASM("ui/hudoverlay", func_001A68F8__11cHUDOverlayff);
#ifdef SKIP_ASM
float cHUDOverlay::func_001A68F8(float time, float scale)
{
    if (time > 0.25f) {
        return 0.0f;
    }
    float angle = time * EA::Math::kPi * 4.0f;
    float size = (1.0f - time) * 0.5f;
    if (size < 0.05f) {
        return 0.0f;
    }
    return func_00250D60(angle) * size * scale;
}
#endif

INCLUDE_ASM("ui/hudoverlay", func_001A6998);

INCLUDE_ASM("ui/hudoverlay", func_001A6AB8__14cUnknown337FE8RC5tARGB);
#ifdef SKIP_ASM
void cUnknown337FE8::func_001A6AB8(const tARGB& colour)
{
    func_0014F5F0(colour.A, colour.R, colour.G, colour.B);
}
#endif

INCLUDE_ASM("ui/hudoverlay", func_001A6AD0__11cHUDOverlayi);
#ifdef SKIP_ASM
void cHUDOverlay::func_001A6AD0(int index)
{
    D_003381E4 = index;
}
#endif

INCLUDE_ASM("ui/hudoverlay", func_001A6AE0__11cHUDOverlay);
#ifdef SKIP_ASM
int cHUDOverlay::func_001A6AE0()
{
    return D_003381E4;
}
#endif

INCLUDE_ASM("ui/hudoverlay", func_001A6AF0__11cHUDOverlayi);
#ifdef SKIP_ASM
tHUDEntry* cHUDOverlay::func_001A6AF0(int index)
{
    return &D_0033CA40[D_003381E4].Entries[index];
}
#endif

INCLUDE_ASM("ui/hudoverlay", _$_11cHUDOverlay);
#ifdef SKIP_ASM
cHUDOverlay::~cHUDOverlay()
{
}
#endif
