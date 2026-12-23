#include "common.h"
#ifdef SKIP_ASM
#include "ai/ai.h"
#include "sound/bxaudio.h"
#include "bx/appman.h"
#include "main/gamedata.h"
#include "string.h"

#include "ui/overlaycolours.h"

extern int D_00337774;

float func_001704B0(float from, float to, float fromSlope, float toSlope, float amount);
void func_00176720(int* first, int* second, int* before, int* after);

static tRGB CameraMagenta = tRGB(1.0f, 0.0f, 1.0f); // descriptive names
static tRGB CameraPurple = tRGB(0.5f, 0.0f, 0.5f);
static tRGB CameraBlue = tRGB(0.0f, 0.0f, 1.0f);
static tRGB CameraNavy = tRGB(0.0f, 0.0f, 0.5f);
cBxCamera D_00335730;
#endif

INCLUDE_ASM("_Unknown/tu_00175450", func_00175450__9cBxCameraPCcT1if);

INCLUDE_ASM("_Unknown/tu_00175450", func_00175A08__9cBxCameraPCcT1ifffii);
#ifdef SKIP_ASM
int cBxCamera::func_00175A08(const char* from, const char* to, int type, float start, float time, float end, int flag,
                             int arg)
{
    if (time < start) {
        time = start;
    } else if (end < time) {
        time = end;
    }
    float amount = (time - start) / (end - start);
    if (0.0f < amount && amount < 1.0f) {
        switch (type) {
        case 0:
            break;
        case 1:
            amount = func_001704B0(0.0f, 1.0f, 0.0f, 1.0f, amount);
            break;
        case 2:
            amount = func_001704B0(0.0f, 1.0f, 0.0f, 0.0f, amount);
            break;
        case 3:
            amount = func_001704B0(0.0f, 1.0f, 1.0f, 0.0f, amount);
            break;
        }
    }
    if (1.0f < amount) {
        amount = 1.0f;
    }
    int result;
    if (flag) {
        result = func_00175450(from, to, arg, amount);
    } else {
        result = func_00174D28(from, to, amount);
    }
    if (amount >= 1.0f) {
        libc__strcpy_newlib_(Name, to);
    }
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_00175450", func_00175BA0__9cBxCameraPCcif);
#ifdef SKIP_ASM
void cBxCamera::func_00175BA0(const char* name, int arg, float value)
{
    Unknown1E4 = 1;
    CamPath path(name);
    Unknown1E8 = path;
    CamPath& current = Unknown1E8;
    current.func_00170510(Unknown4E8);
    current.Unknown1C = value;
    current.Unknown20 = arg;
}
#endif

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

INCLUDE_ASM("_Unknown/tu_00175450", func_00175CB0__9cBxCamera);
#ifdef SKIP_ASM
void cBxCamera::func_00175CB0()
{
    if (Unknown1E4 == 1) {
        int ended = 0;
        Unknown004 = 1;
        Unknown484 = Unknown1E8.func_00170CA8(Unknown4E8, &ended);
        func_00174238();
        func_00174B38();
        if (ended) {
            func_00175C70();
        }
    }
}
#endif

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
int cBxCamera::func_00175E50()
{
    if (Unknown034 == 1 && Unknown03C == 1 && Unknown040 == 1) {
        return 0;
    }
    return Unknown034;
}
#endif

INCLUDE_ASM("_Unknown/tu_00175450", func_00175E88__9cBxCameraPCc);
#ifdef SKIP_ASM
void cBxCamera::func_00175E88(const char* name)
{
    Unknown04C.Time = 0.0f;
    libc__strcpy_newlib_(Unknown04C.Name, name);
    Unknown04C.Index = 0;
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

INCLUDE_ASM("_Unknown/tu_00175450", func_00176720__FPiT0T0T0);
#ifdef SKIP_ASM
// 94.3%, see doc/problematic_functions.md
void func_00176720(int* first, int* second, int* before, int* after)
{
    *first = -1;
    *second = -1;
    *before = -1;
    *after = -1;
    int i = 0;
    while (i < D_00337C58->Unknown730->Unknown1C->Unknown88) {
        if (D_00337C58->Unknown730->func_001814A8(i)->Unknown38 == 0) {
            *first = i;
        }
        cBoarder* rider = D_00337C58->Unknown730->func_001814A8(i);
        if (rider->Unknown38 == 1) {
            *second = i;
        }
        i++;
    }
    if (*first > 0) {
        *before = *first - 1;
    }
    if (*first < D_00337C58->Unknown730->Unknown1C->Unknown88 - 1) {
        *after = *first + 1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00175450", func_00176850);

INCLUDE_ASM("_Unknown/tu_00175450", func_00176F38__9cBxCamera);
#ifdef SKIP_ASM
// 95.4%, see doc/problematic_functions.md
void cBxCamera::func_00176F38()
{
    if (Unknown210) {
        for (int i = 0; i < 8; i++) {
            if ((Resources + i)->Unknown10) {
                tAIUnknownTable* table = &D_0032B390;
                for (int j = 0; j < table->Roster.Count; j++) {
                    D_00337C58->Unknown730->func_001814A8(j)->Unknown46C0.func_0015EE30();
                }
                (Resources + i)->Unknown10 = 0;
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
        CamAnimation* resource = Resources;
        for (int i = 0; i < 8; i++) {
            if (resource->Unknown10) {
                resource->func_0016DAA8();
            }
            resource++;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00175450", func_00177078__9cBxCamera);

INCLUDE_ASM("_Unknown/tu_00175450", func_00177640__9cBxCamerai);
#ifdef SKIP_ASM
void cBxCamera::func_00177640(int back)
{
    if (!Unknown034 && Mode != 1) {
        if (back) {
            Mode--;
            if (Mode == 3) {
                Mode--;
            }
            if (Mode < 2) {
                Mode = 6;
            }
        } else {
            Mode++;
            if (Mode == 3) {
                Mode++;
            }
            if (Mode > 6) {
                Mode = 2;
            }
        }
        Unknown004 = 1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00175450", func_001776D0__9cBxCamerai);
#ifdef SKIP_ASM
void cBxCamera::func_001776D0(int mode)
{
    if (mode != Mode) {
        Unknown004 = 1;
        Unknown008 = 1;
    }
    Mode = mode;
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

INCLUDE_ASM("_Unknown/tu_00175450", func_00177758__9cBxCameraff);
#ifdef SKIP_ASM
void cBxCamera::func_00177758(float first, float second)
{
    CamCamera camera(Name);
    camera.func_0016DDA8()->func_0016E8F0(first, second * camera.func_0016DDA8()->Unknown11C->Unknown0CC);
}
#endif

INCLUDE_ASM("_Unknown/tu_00175450", func_001777D0);

INCLUDE_ASM("_Unknown/tu_00175450", func_001779B8);

INCLUDE_ASM("_Unknown/tu_00175450", _GLOBAL_$D$D_00335730);

INCLUDE_ASM("_Unknown/tu_00175450", _GLOBAL_$I$D_00335730);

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
#ifdef SKIP_ASM
cBxCamera::~cBxCamera()
{
}
#endif
