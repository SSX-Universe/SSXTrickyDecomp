// Descriptive file name (the real one isn't known).
#include "common.h"
#ifdef SKIP_ASM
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

INCLUDE_ASM("ui/hudoverlay", func_001A1E50);

INCLUDE_ASM("ui/hudoverlay", func_001A1EB0);

INCLUDE_ASM("ui/hudoverlay", func_001A88F8__11cHUDOverlay);

INCLUDE_ASM("ui/hudoverlay", func_001C0060__11cHUDOverlay);

INCLUDE_ASM("ui/hudoverlay", func_001C0058__11cHUDOverlay);

INCLUDE_ASM("ui/hudoverlay", func_001A2C40);

INCLUDE_ASM("ui/hudoverlay", func_001A4F70);

INCLUDE_ASM("ui/hudoverlay", func_001A6860);

INCLUDE_ASM("ui/hudoverlay", func_001A68F8);

INCLUDE_ASM("ui/hudoverlay", func_001A6998);

INCLUDE_ASM("ui/hudoverlay", func_001A6AB8__11cHUDOverlayRC8t4Vector);
#ifdef SKIP_ASM
void cHUDOverlay::func_001A6AB8(const t4Vector& v)
{
    func_0014F5F0(v.Vector.X, v.Vector.Y, v.Vector.Z, v.Vector.W);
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
