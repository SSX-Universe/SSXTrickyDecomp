// Descriptive file name (the real one isn't known).
#include "common.h"
#include "camera/camcontrol.h"
#include "stdio.h"

extern int D_0032DE88;
extern int D_0033777C;
extern int D_00337780;
extern void* D_00337788[];
extern int D_003368A0;

void func_001783E8();
const char* func_00178330();
const char* func_00178310();
const char* func_00178320();
void func_001786D0(int value);

INCLUDE_ASM("camera/camcontrol", _$_11cCamControl);
#ifdef SKIP_ASM
cCamControl::~cCamControl()
{
    func_00179068(&D_00336688);
    func_00179068(&D_00336690);
    func_00179068(&D_00336698);
}
#endif

INCLUDE_ASM("camera/camcontrol", func_001782A8__FPvT0);
#ifdef SKIP_ASM
void func_001782A8(void*, void* object)
{
    int n = D_00337780;
    D_00337780 = n + 1;
    D_00337788[n] = object;
}
#endif

INCLUDE_ASM("camera/camcontrol", func_001782D0__Fv);
#ifdef SKIP_ASM
void func_001782D0()
{
    if (D_0033777C == 1) {
        func_001783E8();
    }
    D_0033777C = 0;
}
#endif

INCLUDE_ASM("camera/camcontrol", func_00178310__Fv);
#ifdef SKIP_ASM
const char* func_00178310()
{
    return "commonob";
}
#endif

INCLUDE_ASM("camera/camcontrol", func_00178320__Fv);
#ifdef SKIP_ASM
const char* func_00178320()
{
    return "scripts";
}
#endif

INCLUDE_ASM("camera/camcontrol", func_00178330__Fv);
#ifdef SKIP_ASM
// The name of the current track's data (the track number is D_0032DE88).
const char* func_00178330()
{
    switch (D_0032DE88) {
    case 11:
        return "alaska";
    case 1:
        return "snowdrea";
    case 3:
        return "mesablan";
    case 2:
        return "elysium";
    case 8:
        return "tokyo";
    case 5:
        return "aloha";
    case 7:
        return "untracke";
    case 4:
        return "merqury";
    case 6:
    case 9:
        return "pipedrea";
    case 10:
        return "trick";
    case 0:
        return "garibald";
    }
    return 0;
}
#endif

INCLUDE_ASM("camera/camcontrol", func_001783E8__Fv);
#ifdef SKIP_ASM
// 92.3%, see doc/problematic_functions.md
// Loads the camera data files for the current track, the common ones and the scripts.
void func_001783E8()
{
    const char format[] = "data/camera/%s";
    char path[0x80];
    const char* name = func_00178330();
    if (name) {
        sprintf(path, format, name);
        func_0016E4C0(&D_00336688, path);
    }
    sprintf(path, format, func_00178310());
    func_0016E4C0(&D_00336690, path);
    sprintf(path, format, func_00178320());
    func_0016E4C0(&D_00336698, path);
}
#endif

INCLUDE_ASM("camera/camcontrol", func_001784D0);

INCLUDE_ASM("camera/camcontrol", func_001785C0__Fii);

INCLUDE_ASM("camera/camcontrol", func_00178680__Fv);
#ifdef SKIP_ASM
void func_00178680()
{
    D_003368A0++;
    if (D_003368A0 >= 9) {
        D_003368A0 = 1;
    }
    if (D_003368A0 == 3) {
        D_003368A0 = 4;
    }
    func_001786D0(D_003368A0);
}
#endif

INCLUDE_ASM("camera/camcontrol", func_001786C0__Fv);
#ifdef SKIP_ASM
int func_001786C0()
{
    return D_003368A0;
}
#endif

INCLUDE_ASM("camera/camcontrol", func_001786D0__Fi);

INCLUDE_ASM("camera/camcontrol", func_00178968__FPfT0T0T0Pi);

INCLUDE_ASM("camera/camcontrol", func_00178A28__Fiiffff);

INCLUDE_ASM("camera/camcontrol", func_00178BE8);

void func_00178DC0()
{
}
