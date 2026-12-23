// Descriptive file name (the real one isn't known).
#include "common.h"
#include "camera/camcontrol.h"
#include "camera/camera.h"
#include "ui/overlayman.h"
#include "util/menu.h"
#include "stdio.h"
#include "_Unknown/tu_00150E38.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "ui/overlaydefaults.h"
#endif

extern int D_0032DE88;
extern int D_00337778;
extern int D_0033777C;
extern int D_00337780;
extern cBxCamera* D_00337788[];
extern int D_00337770;
extern int D_00337774;
extern cMenuSys D_00337E08;

#ifdef SKIP_ASM
CamAnimation D_003366A0[8]; // of the riders a camera scene places
cBxCamera D_003368B0;
#else
extern cBxCamera D_003368B0;
#endif

// A name for each camera mode, ended by mode 13.
struct tCameraModeName {
    int Mode;
    const char* Name;
};
extern tCameraModeName D_00336608[];

float func_001741D0(float angle, float centre);
extern int D_003368A0;

void func_001782D0();
void func_001783E8();
const char* func_00178330();
const char* func_00178310();
const char* func_00178320();
void func_001786D0(int value);

INCLUDE_ASM("camera/camcontrol", __11cCamControli);
#ifdef SKIP_ASM
cCamControl::cCamControl(int bucket) : cBxObjNode(bucket)
{
    D_003368B0.func_00173A88();
    D_00337778 = 1;
    D_00337780 = 0;
    D_0033777C = 1;
    func_001782D0();
    D_00337774 = 0;
    D_003368A0 = 7;
    D_00337770 = 0;
}
#endif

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
    D_00337788[n] = static_cast<cBxCamera*>(object);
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

INCLUDE_ASM("camera/camcontrol", update__11cCamControl);
#ifdef SKIP_ASM
void cCamControl::update()
{
    func_001782D0();
    if (D_00337E08.isActive() || D_00337C58->Unknown730->Unknown38->func_001A77F8()) {
        return;
    }
    if (D_00337774) {
        D_003368B0.func_00177078();
    } else {
        for (int i = 0; i < D_00337780; i++) {
            D_00337788[i]->func_00177078();
        }
    }
    D_0033777C = 0;
}
#endif

INCLUDE_ASM("camera/camcontrol", func_001785C0__Fii);
#ifdef SKIP_ASM
void func_001785C0(int on, int player)
{
    D_00337774 = on;
    D_003368B0.func_00173A88();
    D_00337770 = 0;
    if (on) {
        cAI* ai = D_00337C58->Unknown730->Unknown1C;
        if (player >= ai->getNumPlayers() + ai->Unknown84) {
            player = 0;
        }
        func_00178A28(0.0f, 0.0f, 10.0f, 1.0f, ai->Unknown8C[player]->Unknown460, 0);
        func_001786D0(7);
    }
}
#endif

INCLUDE_ASM("camera/camcontrol", func_00178680__Fi);
#ifdef SKIP_ASM
void func_00178680(int)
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
#ifdef SKIP_ASM
void func_001786D0(int mode)
{
    if (mode < 1 || mode > 8) {
        mode = 7;
    }
    D_003368A0 = mode;
    D_003368B0.func_001776D0(mode);
    D_003368B0.func_00175EB8(1);
    const char* name = "replay start";
    for (int i = 0; D_00336608[i].Mode != 13; i++) {
        if (D_00336608[i].Mode == mode) {
            name = D_00336608[i].Name;
        }
    }
    CamCamera from(name);
    CamCamera to("replay cam");
    *to.func_0016DDA8() = *from.func_0016DDA8();
    *to.func_0016DDB8() = *from.func_0016DDB8();
    D_003368B0.func_00177DB0();
}
#endif

INCLUDE_ASM("camera/camcontrol", func_00178968__FPfT0T0T0Pi);
#ifdef SKIP_ASM
void func_00178968(float* a, float* b, float* c, float* d, int* rider)
{
    CamCamera camera("replay cam");
    tCamData* data = camera.func_0016DDA8();
    tCamLook* look = camera.func_0016DDB8();
    *a = data->Unknown11C->Unknown0DC;
    *b = data->Unknown11C->Unknown100;
    *c = data->Unknown11C->Unknown0CC;
    *d = look->Unknown44->Unknown20;
    *rider = D_00337770;
}
#endif

INCLUDE_ASM("camera/camcontrol", func_00178A28__Fffffii);
#ifdef SKIP_ASM
void func_00178A28(float a, float b, float c, float d, int rider, int update)
{
    CamCamera camera("replay cam");
    tCamData* data = camera.func_0016DDA8();
    tCamLook* look = camera.func_0016DDB8();
    if (b > 1.0f) {
        b = 1.0f;
    } else if (b < -1.0f) {
        b = -1.0f;
    }
    if (c < 200.0f) {
        c = 200.0f;
    } else if (c > 1200.0f) {
        c = 1200.0f;
    }
    if (d * c < 300.0f) {
        d = 300.0f / c;
    }
    if (d < 0.5f) {
        d = 0.5f;
    } else if (d > 1.9f) {
        d = 1.9f;
    }
    data->Unknown11C->Unknown0DC = a;
    data->Unknown11C->Unknown100 = b;
    data->Unknown11C->Unknown0CC = c;
    look->Unknown44->Unknown20 = d;
    D_003368B0.func_00173C50(D_00337C58->Unknown730->func_001814A8(rider));
    D_00337770 = rider;
    if (update) {
        D_003368B0.func_00177DB0();
    }
}
#endif

INCLUDE_RODATA("camera/camcontrol", D_00383920);

INCLUDE_ASM("camera/camcontrol", func_00178BE8__Fif);
#ifdef SKIP_ASM
void func_00178BE8(int command, float scale)
{
    float angle = scale * 0.034906585f;
    float distance = scale * 5.0f;
    float zoom = scale * 0.0055555557f;
    float a;
    float b;
    float c;
    float d;
    int rider;
    func_00178968(&a, &b, &c, &d, &rider);
    switch (command) {
    case 0:
        a -= angle;
        break;
    case 1:
        a += angle;
        break;
    case 2:
        b -= angle;
        break;
    case 3:
        b += angle;
        break;
    case 8:
        c -= distance;
        break;
    case 9:
        c += distance;
        break;
    case 6:
        d -= zoom;
        break;
    case 7:
        d += zoom;
        break;
    case 4:
        rider++;
        if (rider >= D_00337C58->Unknown730->Unknown1C->Unknown88) {
            rider = 0;
        }
        D_003368B0.func_00177DB0();
        D_00337788[0]->func_00177DB0();
        break;
    case 5:
        rider--;
        if (rider < 0) {
            rider = D_00337C58->Unknown730->Unknown1C->Unknown88 - 1;
        }
        D_003368B0.func_00177DB0();
        D_00337788[0]->func_00177DB0();
        break;
    }
    func_001741D0(a, 0.0f);
    func_00178A28(a, b, c, d, rider, 0);
}
#endif

// Empty, but retail's vtable has it in place of the base's.
void cCamControl::func_0017DF00()
{
}

INCLUDE_ASM("camera/camcontrol", _GLOBAL_$D$D_003366A0);

INCLUDE_ASM("camera/camcontrol", _GLOBAL_$I$D_003366A0);

INCLUDE_ASM("camera/camcontrol", func_00178F20__Fv);
#ifdef SKIP_ASM
int func_00178F20()
{
    return D_00337770;
}
#endif

INCLUDE_ASM("camera/camcontrol", func_00178F30__Fv);
#ifdef SKIP_ASM
cBxCamera* func_00178F30()
{
    return &D_003368B0;
}
#endif

INCLUDE_ASM("camera/camcontrol", func_00178F40__Fv);
#ifdef SKIP_ASM
int func_00178F40()
{
    return D_00337774;
}
#endif

INCLUDE_RODATA("camera/camcontrol", _vt$11cCamControl);

INCLUDE_ASM("camera/camcontrol", __tf11cCamControl);
