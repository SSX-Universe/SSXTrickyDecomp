#include "common.h"
#ifdef SKIP_ASM
#include "ai/ai.h"
#include "sound/bxaudio.h"
#include "bx/appman.h"
#include "main/gamedata.h"
#include "string.h"

extern int D_00337774;
#endif

INCLUDE_ASM("_Unknown/tu_00175450", func_00175450);

INCLUDE_ASM("_Unknown/tu_00175450", func_00175A08);

INCLUDE_ASM("_Unknown/tu_00175450", func_00175BA0);

INCLUDE_ASM("_Unknown/tu_00175450", func_00175C70__9cBxCamera);
#ifdef SKIP_ASM
void cBxCamera::func_00175C70()
{
    if (Unknown1E4 == 1) {
        func_00177DB0();
    }
    Unknown1E4 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00175450", func_00175CB0);

INCLUDE_ASM("_Unknown/tu_00175450", func_00175DE0__9cBxCameraPCci);
#ifdef SKIP_ASM
void cBxCamera::func_00175DE0(const char* name, int arg)
{
    if (arg) {
        func_00175C70();
        func_00176F38();
        Unknown00C = 0;
        Unknown020 = 0;
        Unknown038 = 0;
        Unknown420 = 0;
        Unknown044 = 0;
        Unknown034 = 1;
        func_00175E88(name);
        Unknown048 = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00175450", func_00175E50__9cBxCamera);
#ifdef SKIP_ASM
// 86.1%, see doc/problematic_functions.md
int cBxCamera::func_00175E50()
{
    if (Unknown034 != 1 || Unknown03C != 1 || Unknown040 == 1) {
        return 0;
    }
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00175450", func_00175E88__9cBxCameraPCc);
#ifdef SKIP_ASM
void cBxCamera::func_00175E88(const char* name)
{
    Unknown04C = 0;
    libc__strcpy_newlib_(NextName, name);
    Unknown060 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00175450", func_00175EB8__9cBxCamerai);
#ifdef SKIP_ASM
void cBxCamera::func_00175EB8(int arg)
{
    if (Unknown034 == 1) {
        if (arg) {
            D_00343050->func_00231318();
        }
        if (libc__strcmp(Name, "chase near") || Mode != 4) {
            func_00177DB0();
        }
    }
    func_00176F38();
    func_00175C70();
    UnknownEB0 = 0;
    Unknown034 = 0;
    Unknown038 = 0;
    Unknown03C = 0;
    Unknown420 = 0;
    Unknown044 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00175450", func_00175F50);

INCLUDE_ASM("_Unknown/tu_00175450", func_00176720);

INCLUDE_ASM("_Unknown/tu_00175450", func_00176850);

INCLUDE_ASM("_Unknown/tu_00175450", func_00176F38__9cBxCamera);
#ifdef SKIP_ASM
// 82.2%, see doc/problematic_functions.md
void cBxCamera::func_00176F38()
{
    if (Unknown210) {
        tAIUnknownRoster* roster = &D_0032B390.Roster;
        for (int i = 0; i < 8; i++) {
            if (Resources[i].Unknown10) {
                for (int j = 0; j < roster->Count; j++) {
                    D_00337C58->Unknown730->func_001814A8(j)->Unknown46C0.func_0015EE30();
                }
                Resources[i].Unknown10 = 0;
            }
        }
        Unknown210 = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00175450", func_00177020__9cBxCamera);
#ifdef SKIP_ASM
void cBxCamera::func_00177020()
{
    if (Unknown210) {
        tCameraResource* resource = Resources;
        for (int i = 0; i < 8; i++) {
            if (resource->Unknown10) {
                resource->func_0016DAA8();
            }
            resource++;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00175450", func_00177078);

INCLUDE_ASM("_Unknown/tu_00175450", func_00177640);

INCLUDE_ASM("_Unknown/tu_00175450", func_001776D0__9cBxCamerai);
#ifdef SKIP_ASM
// 74.2%, see doc/problematic_functions.md
void cBxCamera::func_001776D0(int mode)
{
    if (mode != Mode) {
        Unknown008 = 1;
        Unknown004 = 1;
        Mode = mode;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00175450", func_001776F0__9cBxCamerai);
#ifdef SKIP_ASM
void cBxCamera::func_001776F0(int value)
{
    if (!Unknown034 && !D_00337774) {
        if (value == 1 && Mode != 3) {
            PreviousMode = Mode;
            Unknown020 = 0;
            func_001776D0(3);
        } else if (value == 0 && Mode == 3) {
            func_001776D0(PreviousMode);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00175450", func_00177758);

INCLUDE_ASM("_Unknown/tu_00175450", func_001777D0);

INCLUDE_ASM("_Unknown/tu_00175450", func_001779B8);

INCLUDE_ASM("_Unknown/tu_00175450", func_00177C50);

INCLUDE_ASM("_Unknown/tu_00175450", func_00177C60);

INCLUDE_ASM("_Unknown/tu_00175450", func_00177D48);

INCLUDE_ASM("_Unknown/tu_00175450", func_00177D98);

INCLUDE_ASM("_Unknown/tu_00175450", func_00177DA0);

INCLUDE_ASM("_Unknown/tu_00175450", func_00177DA8__9cBxCamera);
#ifdef SKIP_ASM
int cBxCamera::func_00177DA8()
{
    return Unknown03C;
}
#endif

INCLUDE_ASM("_Unknown/tu_00175450", func_00177DB0__9cBxCamera);
#ifdef SKIP_ASM
void cBxCamera::func_00177DB0()
{
    Unknown004 = 1;
    Unknown008 = 1;
    D_00343050->BANKMONITOR_CameraChange();
}
#endif

INCLUDE_ASM("_Unknown/tu_00175450", func_00177DD0__9cBxCamera);
#ifdef SKIP_ASM
int cBxCamera::func_00177DD0()
{
    return Mode;
}
#endif

INCLUDE_ASM("_Unknown/tu_00175450", _$_9cBxCamera);
