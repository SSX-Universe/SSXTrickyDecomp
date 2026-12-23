#include "common.h"
// The name of a camera mode.
struct tCamModeName {
    int Mode;
    const char* Name;
};

#ifdef SKIP_ASM
#include "ai/ai.h"
#include "ai/aiworld.h"
#include "bx/bxutil.h"
#include "camera/camcontrol.h"
#include "camera/camdirector.h"
#include "camera/camregion.h"
#include "math/eamath.h"
#include "math/matrix.h"
#include "sound/bxaudio.h"
#include "bx/appman.h"
#include "main/gamedata.h"
#include "replay/replay.h"
#include "stdio.h"
#include "string.h"

#include "ui/overlaycolours.h"

extern int D_00337774;
extern const char* D_00336650[]; // for each rider number, the suffix of the names of its own animations, or none
extern bool D_003365F8;
extern float D_003365FC;
extern float D_00336600;

void func_00230EE0(cBXAudio* audio, int id);
int func_00230FF8(cBXAudio* audio);
void func_002310C8(cBXAudio* audio, cBoarder* rider, int kind);
int func_002312B0(cBXAudio* audio);

int bxStringHash(char* name);
t4Vector func_00178078(const t4Matrix& matrix, const t4Vector& vector); // the product

float func_001741D0(float angle, float centre);
float func_001704B0(float from, float to, float fromSlope, float toSlope, float amount);
void func_00176720(int* first, int* second, int* before, int* after);

static tRGB CameraMagenta = tRGB(1.0f, 0.0f, 1.0f); // descriptive names
static tRGB CameraPurple = tRGB(0.5f, 0.0f, 0.5f);
static tRGB CameraBlue = tRGB(0.0f, 0.0f, 1.0f);
static tRGB CameraNavy = tRGB(0.0f, 0.0f, 0.5f);
cBxCamera D_00335730;
#endif

INCLUDE_ASM("_Unknown/tu_00175450", func_00175450__9cBxCameraPCcT1if);
#ifdef SKIP_ASM
int cBxCamera::func_00175450(const char* from, const char* to, int arg, float amount)
{
    CamCamera first(from);
    CamCamera second(to);
    CamCamera blend("replay cam");
    tCamData* firstData = first.func_0016DDA8();
    tCamData* secondData = second.func_0016DDA8();
    tCamData* data = blend.func_0016DDA8();
    tCamLook* look = blend.func_0016DDB8();

    *data->Unknown11C = *firstData->Unknown11C;
    *look->Unknown44 = *first.func_0016DDB8()->Unknown44;

    float turn = func_001741D0(secondData->Unknown11C->Unknown0DC, firstData->Unknown11C->Unknown0DC);
    if (arg) {
        if (turn < 0.0f) {
            turn += 6.2831855f;
        } else {
            turn += -6.2831855f;
        }
    }
    turn = firstData->Unknown11C->Unknown0DC + turn * amount;
    data->Unknown11C->Unknown0DC = turn;
    float angle = firstData->Unknown11C->Unknown100;
    data->Unknown11C->Unknown100 = angle + func_001741D0(secondData->Unknown11C->Unknown100, angle) * amount;
    data->Unknown11C->Unknown0CC =
        firstData->Unknown11C->Unknown0CC +
        (secondData->Unknown11C->Unknown0CC - firstData->Unknown11C->Unknown0CC) * amount;

    tCamShot shot;
    data->func_0016E900(&Unknown484, UnknownB68, Unknown004, 0);
    look->func_001722E8(&Unknown484, UnknownB68, Unknown004, &Unknown010, UnknownEAC, 0, 0.0f);
    shot = Unknown484;
    second.func_0016DDB8()->func_001722E8(&shot, UnknownB68, Unknown004, &Unknown010, UnknownEAC, 0, 0.0f);
    Unknown484.Unknown0C += func_001741D0(shot.Unknown0C, Unknown484.Unknown0C) * amount;
    Unknown484.Unknown10 += func_001741D0(shot.Unknown10, Unknown484.Unknown10) * amount;
    Unknown484.Unknown14 += func_001741D0(shot.Unknown14, Unknown484.Unknown14) * amount;
    Unknown484.Unknown18 += (shot.Unknown18 - Unknown484.Unknown18) * amount;
    func_00174238();
    func_00174C58(first);
    if (amount >= 1.0f) {
        Unknown018 = 1;
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00175450", func_00175A08__9cBxCameraPCcT1fffiii);
#ifdef SKIP_ASM
int cBxCamera::func_00175A08(const char* from, const char* to, float start, float time, float end, int type,
                             int flag, int arg)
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

INCLUDE_ASM("_Unknown/tu_00175450", func_00175BA0__9cBxCameraPCcfi);
#ifdef SKIP_ASM
void cBxCamera::func_00175BA0(const char* name, float value, int arg)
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
        bool ended = false;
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
        Unknown020 = 0.0f;
        Unknown038 = false;
        Unknown420 = false;
        Unknown044 = false;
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
    UnknownEB0 = false;
    Unknown034 = 0;
    Unknown038 = false;
    Unknown03C = 0;
    Unknown420 = false;
    Unknown044 = false;
}
#endif

INCLUDE_RODATA("_Unknown/tu_00175450", D_00382DF0);

INCLUDE_RODATA("_Unknown/tu_00175450", D_00382E08);

INCLUDE_RODATA("_Unknown/tu_00175450", D_00382E18);

INCLUDE_RODATA("_Unknown/tu_00175450", D_00382E28);

INCLUDE_RODATA("_Unknown/tu_00175450", D_00382E38);

INCLUDE_RODATA("_Unknown/tu_00175450", D_00382E48);

INCLUDE_RODATA("_Unknown/tu_00175450", D_00382E58);

INCLUDE_RODATA("_Unknown/tu_00175450", D_00382E68);

INCLUDE_RODATA("_Unknown/tu_00175450", D_00382E78);

INCLUDE_ASM("_Unknown/tu_00175450", func_00175F50__9cBxCamera);
#ifdef SKIP_ASM
// Moves the camera's script on by a frame and does what its cues say. A script that has ended goes back to the one that
// called it.
void cBxCamera::func_00175F50()
{
    float time = Unknown04C.Time;
    int& index = Unknown04C.Index;
    tCamProgress& current = Unknown04C;
    Unknown03C = 0;
    if (Unknown034 != 1 || Unknown1E4) {
        return;
    }
    current.Time = time + 1.0f / 60.0f;
    CamDirector director(Unknown04C.Name);
    if (!director.Data) {
        func_00175EB8(1);
        return;
    }
    bool moved = false;
    while (director.Data->Cues[index].Start < current.Time) {
        int done = 0;
        if (Unknown044) {
            done = func_00230FF8(D_00343050) != 0;
            if (done) {
                Unknown044 = false;
            }
        }
        if (!done) {
            switch (director.Data->Cues[index].Type) {
            case 0:
                if (moved || (index == 0 && time == 0.0f)) {
                    if (libc__strcmp(Name, director.Data->Cues[index].Name) != 0) {
                        func_00177DB0();
                    }
                }
                func_00174C98(director.Data->Cues[index].Name);
                break;
            case 1:
            case 0x1C:
                done = func_00175A08(Name, director.Data->Cues[index].Name, director.Data->Cues[index].Start,
                                     current.Time,
                                     director.Data->Cues[index].End, director.Data->Cues[index].Unknown14, 0, 0);
                break;
            case 2:
                done = func_00175A08(Name, director.Data->Cues[index].Name, director.Data->Cues[index].Start,
                                     current.Time,
                                     director.Data->Cues[index].End, director.Data->Cues[index].Unknown14, 1, 0);
                break;
            case 3:
                done = func_00175A08(Name, director.Data->Cues[index].Name, director.Data->Cues[index].Start,
                                     current.Time,
                                     director.Data->Cues[index].End, director.Data->Cues[index].Unknown14, 1, 1);
                break;
            case 4:
                if (moved || (index == 0 && time == 0.0f)) {
                    func_00175BA0(director.Data->Cues[index].Name, director.Data->Cues[index].Unknown18,
                                  director.Data->Cues[index].Unknown14);
                    return;
                }
                break;
            case 5:
                func_001776D0(4);
                break;
            case 6:
                func_001776D0(5);
                break;
            case 0xA:
                if (BXrand() % 100 < fabsf(director.Data->Cues[index].Unknown1C)) {
                    func_00175E88(director.Data->Cues[index].Name);
                    func_00175F50();
                    return;
                }
                break;
            case 0xB:
                if (Unknown048 < 16) {
                    Unknown064[Unknown048++] = Unknown04C;
                    func_00175E88(director.Data->Cues[index].Name);
                    func_00175F50();
                    return;
                }
                func_00175EB8(1);
                return;
            case 7:
                Unknown03C = 1;
                Unknown040 = 1;
                func_00174C98(Name);
                return;
            case 8:
                Unknown038 = true;
                break;
            case 9:
                Unknown038 = false;
                break;
            case 0xD:
                func_00177DB0();
                break;
            case 0xE:
                func_00176850(&director.Data->Cues[index]);
                break;
            case 0xF:
                func_00176F38();
                break;
            case 0xC:
                if (!Unknown038) {
                    func_00174C98(Name);
                }
                break;
            case 0x18:
                UnknownEAC = true;
                break;
            case 0x19:
                UnknownEAC = false;
                break;
            case 0x20:
                Unknown034 = 0;
                func_00175EB8(1);
                return;
            case 0x1E:
                UnknownEB0 = true;
                break;
            case 0x1F:
                if (!Resources[0].func_0016DB88()) {
                    Unknown040 = 0;
                    Unknown03C = 1;
                    func_00174C98(Name);
                    return;
                }
                break;
            case 0x1B:
                if (Unknown4E8[0].Boarder && !Unknown4E8[0].Boarder->Unknown114) {
                    func_00175EB8(1);
                    return;
                }
                break;
            case 0x11:
                D_00343050->func_00214E08();
                break;
            case 0x12:
                D_00343050->func_00214E00();
                break;
            case 0x16:
                Unknown424 = director.Data->Cues[index].Unknown1C;
                Unknown420 = true;
                break;
            case 0x17:
                D_003365F8 = true;
                D_003365FC = 0.0f;
                D_00336600 = 0.5f;
                break;
            case 0x21:
                if (!func_002312B0(D_00343050)) {
                    func_00230EE0(D_00343050, director.Data->Cues[index].Unknown28);
                }
                break;
            case 0x22:
                D_00343050->func_00231318();
                break;
            case 0x28:
                Unknown044 = true;
                break;
            case 0x29:
                func_002310C8(D_00343050, Unknown4E8[0].Boarder, 0);
                break;
            case 0x2A:
                func_002310C8(D_00343050, Unknown4E8[0].Boarder, 2);
                break;
            case 0x2B:
                func_002310C8(D_00343050, Unknown4E8[0].Boarder, 1);
                break;
            case 0x25: {
                char name[32];
                sprintf(name, "CameraScript_%d", director.Data->Cues[index].Unknown28);
                func_0013BAD8(name);
                break;
            }
            case 0x26:
                D_00337C58->Unknown730->Unknown4C = true;
                break;
            case 0x27:
                D_00337C58->Unknown730->Unknown4C = false;
                break;
            case 0x10:
            case 0x13:
            case 0x14:
            case 0x15:
            case 0x1A:
            case 0x1D:
            case 0x23:
            case 0x24:
            case 0x2C:
                break;
            }
        }
        if (director.Data->Cues[index].End <= current.Time) {
            done = 1;
        }
        if (!done) {
            break;
        }
        if (Unknown00C == 3) {
            Unknown00C = 0;
        }
        moved = true;
        if (index < director.Data->Count - 1) {
            index++;
        } else {
            for (;;) {
                if (Unknown048 == 0) {
                    func_00175EB8(0);
                    return;
                }
                Unknown04C = Unknown064[Unknown048 - 1];
                Unknown048--;
                CamDirector caller(Unknown04C.Name);
                int last = index++;
                if (last < caller.Data->Count - 1) {
                    func_00175F50();
                    return;
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00175450", func_00176720__FPiT0T0T0);
#ifdef SKIP_ASM
void func_00176720(int* first, int* second, int* before, int* after)
{
    *first = -1;
    *second = -1;
    *before = -1;
    *after = -1;
    for (int i = 0; i < D_00337C58->Unknown730->Unknown1C->getNumRiders(); i++) {
        if (D_00337C58->Unknown730->func_001814A8(i)->Unknown38 == 0) {
            *first = i;
        }
        if (D_00337C58->Unknown730->func_001814A8(i)->Unknown38 == 1) {
            *second = i;
        }
    }
    if (*first > 0) {
        *before = *first - 1;
    }
    if (*first < D_00337C58->Unknown730->Unknown1C->getNumRiders() - 1) {
        *after = *first + 1;
    }
}
#endif

#ifdef SKIP_ASM
// Descriptive name: the index of the rider who is this character, or -1.
static inline int riderOfCharacter(int character)
{
    for (int i = 0; i < D_00337C58->Unknown730->Unknown1C->getNumRiders(); i++) {
        if (D_00337C58->Unknown730->func_001814A8(i)->Unknown464->Unknown38 == character) {
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_RODATA("_Unknown/tu_00175450", D_00382F58);

INCLUDE_RODATA("_Unknown/tu_00175450", D_00382F60);

INCLUDE_RODATA("_Unknown/tu_00175450", D_00382F68);

INCLUDE_RODATA("_Unknown/tu_00175450", D_00382F70);

INCLUDE_RODATA("_Unknown/tu_00175450", D_00382F78);

INCLUDE_RODATA("_Unknown/tu_00175450", D_00382F80);

INCLUDE_RODATA("_Unknown/tu_00175450", D_00382F88);

INCLUDE_RODATA("_Unknown/tu_00175450", D_00382F90);

INCLUDE_RODATA("_Unknown/tu_00175450", D_00382F98);

INCLUDE_RODATA("_Unknown/tu_00175450", D_00382FA0);

INCLUDE_RODATA("_Unknown/tu_00175450", D_00382FA8);

INCLUDE_RODATA("_Unknown/tu_00175450", D_00382FB0);

INCLUDE_ASM("_Unknown/tu_00175450", func_00176850__9cBxCameraP15tCamDirectorCue);
#ifdef SKIP_ASM
// 79.7%, see doc/problematic_functions.md
// Starts the scene a cue names: finds the riders for its actors and gives each its animation and its place.
void cBxCamera::func_00176850(tCamDirectorCue* cue)
{
    func_00176F38();
    Unknown210 = 1;
    Unknown214 = CamScene(cue->Name);
    CamScene& scene = Unknown214;

    int first = -1;
    int second = -1;
    int before = -1;
    int after = -1;
    func_00176720(&first, &second, &before, &after);

    int others[8];
    int used[8];
    for (int i = 0; i < 8; i++) {
        others[i] = -1;
        used[i] = 0;
    }
    for (int i = 0; i < 8; i++) {
        if (scene.Data->Actors[i].Unknown10) {
            int who = scene.Data->Actors[i].Who;
            if (who == 0) {
                used[first] = 1;
            } else if (who == 10 && second != -1) {
                used[second] = 1;
            } else if (who == 11 && before != -1) {
                used[before] = 1;
            } else if (who == 12 && after != -1) {
                used[after] = 1;
            } else if (who < 26) {
                if (who >= 14) {
                    int found = riderOfCharacter(who - 14);
                    if (found != -1) {
                        used[found] = 1;
                    }
                }
            }
        }
    }
    int count = 0;
    cAI* ai = D_00337C58->Unknown730->Unknown1C;
    for (int i = 0; i < ai->getNumRiders(); i++) {
        if (!used[i]) {
            others[count++] = i;
        }
    }

    int next = 0;
    for (int i = 0; i < 8; i++) {
        if (scene.Data->Actors[i].Unknown10) {
            int rider = -1;
            int who = scene.Data->Actors[i].Who;
            switch (who) {
            case 0:
                if (first != -1) {
                    rider = first;
                }
                break;
            case 10:
                if (second != -1) {
                    rider = second;
                }
                break;
            case 11:
                if (before != -1) {
                    rider = before;
                }
                break;
            case 12:
                if (after != -1) {
                    rider = after;
                }
                break;
            case 13:
                if (others[next] != -1) {
                    rider = others[next++];
                }
                break;
            case 14:
            case 15:
            case 16:
            case 17:
            case 18:
            case 19:
            case 20:
            case 21:
            case 22:
            case 23:
            case 24:
            case 25:
                rider = riderOfCharacter(who - 14);
                break;
            }
            if (rider != -1) {
                const char* suffix =
                    D_00336650[D_00337C58->Unknown730->func_001814A8(rider)->Unknown464->Unknown38];
                if (suffix) {
                    Resources[i] = CamAnimation(scene.Data->Actors[i].Name, suffix);
                } else {
                    Resources[i] = CamAnimation(scene.Data->Actors[i].Name);
                }
                t4Vector position;
                float angle = scene.Data->Actors[i].Angle;
                if (scene.Data->Actors[i].Unknown1C == 0) {
                    position = t4Vector(t3Vector(scene.Data->Actors[i].Position.Vector.X,
                                                 scene.Data->Actors[i].Position.Vector.Y,
                                                 scene.Data->Actors[i].Position.Vector.Z), 1.0f);
                } else {
                    float turn = 0.0f;
                    if (!scene.func_00172100(i, &position, &turn)) {
                        position = t4Vector(t3Vector(scene.Data->Actors[i].Position.Vector.X,
                                                     scene.Data->Actors[i].Position.Vector.Y,
                                                     scene.Data->Actors[i].Position.Vector.Z), 1.0f);
                    }
                    angle = func_001741D0(angle + turn, 0.0f);
                }
                if (scene.Data->Actors[i].Unknown18) {
                    t4Vector still(0.0f, 0.0f, 0.0f, 0.0f);
                    D_00337C58->Unknown730->func_001814A8(rider)->func_0011CAE8(position, still, 1, angle, 0.0f);
                }
                Resources[i].func_0016DA10(rider, scene.Data->Actors[i].Unknown18 != 0, position, angle);
            } else {
                Resources[i].Unknown10 = 0;
            }
        } else {
            Resources[i].Unknown10 = 0;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00175450", func_00176F38__9cBxCamera);
#ifdef SKIP_ASM
// 87.2%, see doc/problematic_functions.md
void cBxCamera::func_00176F38()
{
    if (Unknown210) {
        for (int i = 0; i < 8; i++) {
            if ((Resources + i)->Unknown10) {
                for (int j = 0; j < D_0032B390.getRoster()->Count; j++) {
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
#ifdef SKIP_ASM
// 95.1%, see doc/problematic_functions.md
// A camera for a mode of the camera.
extern tCamModeName D_00336608[]; // ends with mode 13
extern cBxCamera* D_003365F0;

void* func_0016E408(void** file, int kind);              // the file's first record of the kind
void* func_0016E468(void** file, void* record, int kind); // the one after it

void cBxCamera::func_00177078()
{
    int i = 0;
    func_00174010();
    if (UnknownEA8 == 1 && !UnknownEB0) {
        int single = D_00337774;
        do {
            void** file;
            if (i == 0) {
                file = &D_00336688;
            } else if (i == 1) {
                file = &D_00336690;
            } else {
                file = &D_00336698;
            }
            i++;
            tCamRegionData* data = static_cast<tCamRegionData*>(func_0016E408(file, 4));
            while (data) {
                CamRegion region(data);
                if ((!single && region.Data->Unknown164 != 0) ||
                    (single == 1 && Mode == 7 && region.Data->Unknown168 != 0)) {
                    int skip = 0;
                    cBoarder* boarder = Unknown4E8[region.Data->Unknown154].Boarder;
                    if (boarder) {
                        if (region.Data->Unknown16C && boarder->Unknown418 < 0) {
                            skip = 1;
                        }
                        if (region.Data->Unknown170 && !boarder->Unknown114) {
                            skip = 1;
                        }
                        if (region.Data->Unknown172 && !boarder->func_0011F488()) {
                            skip = 1;
                        }
                    }
                    if (!skip) {
                        if (region.Data->Unknown15C && region.func_00171E28(Unknown4E8, Unknown828, 0)) {
                            func_00175DE0(region.Data->Unknown120, 1);
                            break;
                        }
                        if (region.Data->Unknown158 && region.func_00171E28(Unknown4E8, Unknown828, 1)) {
                            func_00175DE0(region.Data->Unknown12F, 1);
                            break;
                        }
                        if (region.Data->Unknown160 && !func_00175E50() &&
                            region.func_00171E28(Unknown4E8, Unknown828, 2)) {
                            if (!Unknown034 || libc__strcmp(region.Data->Unknown13E, Unknown04C.Name)) {
                                func_00175DE0(region.Data->Unknown13E, 1);
                            }
                            break;
                        }
                    }
                }
                data = static_cast<tCamRegionData*>(func_0016E468(file, data, 4));
            }
        } while (i < 3);
    }

    Unknown010 += 1.0f / 60.0f;
    int running = Unknown034;
    cReplay* replay = D_00337C58->Unknown730->Unknown40;
    Unknown01C = 0;
    if (!replay || (replay->State != kPlaybackInput && !replay->isEndOfPlayback()) || Unknown004) {
        func_00175F50();
        func_00175CB0();
        func_00177020();
    } else {
        func_00174B38();
    }
    if (running && Unknown01C) {
        return;
    }

    int mode = Mode;
    if (mode != 1 && !D_00337774 && Unknown4E8[0].Boarder && Unknown4E8[0].Boarder->Unknown428 != 18) {
        if (!UnknownEB4 && (Unknown4E8[0].Boarder->getUnknown424() == 5 ||
                            Unknown4E8[0].Boarder->getUnknown424() == 6)) {
            Unknown020 += 0.029166667f;
            if (Unknown020 > 0.98f) {
                Unknown020 = 0.98f;
            }
        } else if (Unknown020 > 0.0f) {
            Unknown020 -= 0.003f;
            if (Unknown020 < 0.0f) {
                Unknown020 = 0.0f;
            }
        }
    }
    if (Unknown4E8[0].Boarder->getUnknown424() != 5 && Unknown4E8[0].Boarder->getUnknown424() != 6) {
        UnknownEB4 = 0;
    }

    const char* name = "replay cam";
    if (!D_00337774) {
        for (int i = 0; D_00336608[i].Mode != 13; i++) {
            if (D_00336608[i].Mode == mode) {
                name = D_00336608[i].Name;
            }
        }
    }
    switch (mode) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        func_00174C70(name);
        break;
    case 10: {
        {
        const tCamShot* shot = D_003365F0->func_00173C18();
        CamCamera camera("manual target");
        tCamData* data = camera.func_0016DDA8();
        tCamLook* look = camera.func_0016DDB8();
        data->func_001703A0(shot->Unknown00.Vector.X, shot->Unknown00.Vector.Y, shot->Unknown00.Vector.Z);
        look->func_001730C0(0.0f, 0.0f, 0.0f, shot->Unknown18);
        }
        func_00174C70("manual target");
        break;
    }
    case 8:
        func_00174C70("replay cam");
        break;
    case 7:
    case 9:
    default:
        func_00174C70("chase far");
        break;
    }
}
#endif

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
            Unknown020 = 0.0f;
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

INCLUDE_ASM("_Unknown/tu_00175450", func_001777D0__FiP8t4VectorPf);
#ifdef SKIP_ASM
// Descriptive name: the hash of the name of the start area's model (which: 1) or the finish area's (2).
static inline unsigned int getStageAreaModel(int which)
{
    switch (which) {
    case 0:
        return 0;
    case 1:
        return bxStringHash("Mdl_StageArea_Start_0");
    case 2:
        return bxStringHash("Mdl_StageArea_Finish_0");
    }
}

// Takes a position from the frame of the start area's model (which: 1) or the finish area's (2) to the course's, and
// gives the direction the model faces. Whether there is such a model.
int func_001777D0(int which, t4Vector* position, float* angle)
{
    unsigned int hash = getStageAreaModel(which);
    if (hash != 0) {
        const t4Matrix* matrix = reinterpret_cast<const t4Matrix*>(D_00346488.Resolver.RefMan.func_002550C8(hash));
        if (matrix) {
            position->Vector.W = 1.0f;
            *position = *matrix * *position;
            t4Vector direction = *matrix * t4Vector(1.0f, 0.0f, 0.0f, 0.0f);
            *angle = EA::Math::fATan2(direction.Vector.Y, direction.Vector.X);
            return 1;
        }
    }
    return 0;
}
#endif

#ifdef SKIP_ASM
// Inverts a matrix whose first three rows are a rotation: the rotation's transpose, and the offset through it (SSX 3's
// t4Matrix::transposeInverse, a PSP name).
static inline void transposeInverse(t4Matrix& matrix)
{
    float swap = matrix.Rows[0].Vector.Y;
    matrix.Rows[0].Vector.Y = matrix.Rows[1].Vector.X;
    matrix.Rows[1].Vector.X = swap;
    swap = matrix.Rows[0].Vector.Z;
    matrix.Rows[0].Vector.Z = matrix.Rows[2].Vector.X;
    matrix.Rows[2].Vector.X = swap;
    swap = matrix.Rows[1].Vector.Z;
    matrix.Rows[1].Vector.Z = matrix.Rows[2].Vector.Y;
    matrix.Rows[2].Vector.Y = swap;
    t4Vector origin = -1.0f * matrix.getOffset();
    origin.Vector.W = 0.0f;
    origin = func_00178078(matrix, origin);
    origin.Vector.W = 1.0f;
    matrix.Rows[3] = origin;
}
#endif

INCLUDE_ASM("_Unknown/tu_00175450", func_001779B8__FiP8t4VectorPf);
#ifdef SKIP_ASM
// The other way round: takes a position from the course's frame to the model's.
int func_001779B8(int which, t4Vector* position, float* angle)
{
    unsigned int hash = getStageAreaModel(which);
    if (hash != 0) {
        const t4Matrix* matrix = reinterpret_cast<const t4Matrix*>(D_00346488.Resolver.RefMan.func_002550C8(hash));
        if (matrix) {
            t4Matrix inverse = *matrix;
            transposeInverse(inverse);
            *position = inverse * *position;
            t4Vector direction = *matrix * t4Vector(1.0f, 0.0f, 0.0f, 0.0f);
            position->Vector.W = 0.0f;
            *angle = -EA::Math::fATan2(direction.Vector.Y, direction.Vector.X);
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00175450", _GLOBAL_$D$D_00335730);

INCLUDE_ASM("_Unknown/tu_00175450", _GLOBAL_$I$D_00335730);

INCLUDE_RODATA("_Unknown/tu_00175450", D_00383068);

INCLUDE_RODATA("_Unknown/tu_00175450", D_00383080);

INCLUDE_RODATA("_Unknown/tu_00175450", _vt$9cBxCamera);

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

INCLUDE_ASM("_Unknown/tu_00175450", __tf9cBxCamera);

INCLUDE_ASM("_Unknown/tu_00175450", func_00177F00);

INCLUDE_ASM("_Unknown/tu_00175450", func_00177F50);

INCLUDE_ASM("_Unknown/tu_00175450", func_00177F58);

INCLUDE_ASM("_Unknown/tu_00175450", func_00177FA8);

INCLUDE_ASM("_Unknown/tu_00175450", func_00177FB0);

INCLUDE_ASM("_Unknown/tu_00175450", func_00178000);

INCLUDE_ASM("_Unknown/tu_00175450", func_00178008);

INCLUDE_ASM("_Unknown/tu_00175450", func_00178010);

INCLUDE_ASM("_Unknown/tu_00175450", func_00178038);

INCLUDE_ASM("_Unknown/tu_00175450", func_00178078__FRC8t4MatrixRC8t4Vector);

INCLUDE_ASM("_Unknown/tu_00175450", func_001780B8);

INCLUDE_ASM("_Unknown/tu_00175450", func_001780E8);

INCLUDE_ASM("_Unknown/tu_00175450", func_00178120);

INCLUDE_ASM("_Unknown/tu_00175450", func_00178150);

INCLUDE_ASM("_Unknown/tu_00175450", func_00178180);

extern const char D_00382E08[];
extern const char D_00382E18[];
extern const char D_00382E28[];
extern const char D_00382E38[];
extern const char D_00382E48[];
extern const char D_00382E58[];
extern const char D_00382E68[];
extern const char D_00382DE0[];
extern const char D_00382F58[];
extern const char D_00382F60[];
extern const char D_00382F68[];
extern const char D_00382F70[];
extern const char D_00382F78[];
extern const char D_00382F80[];
extern const char D_00382F88[];
extern const char D_00382F90[];
extern const char D_00382F98[];
extern const char D_00382FA0[];
extern const char D_00382FA8[];
extern const char D_00382FB0[];
tCamModeName D_00336608[8] = {
    { 1, D_00382E08 },
    { 2, D_00382E18 },
    { 3, D_00382E28 },
    { 4, D_00382E38 },
    { 5, D_00382E48 },
    { 6, D_00382E58 },
    { 8, D_00382E68 },
    { 13, D_00382DE0 },
};
int D_00336648 = 0;
int D_0033664C = 0;
const char* D_00336650[14] = {
    D_00382F58, D_00382F60, D_00382F68, D_00382F70, D_00382F78, D_00382F80, D_00382F88, D_00382F90, D_00382F98,
    D_00382FA0, D_00382FA8, D_00382FB0, 0, 0,
};
void* D_00336688 = 0;
int D_0033668C = 0; // nothing refers to it, as 0x336694 and 0x33669C
void* D_00336690 = 0;
int D_00336694 = 0;
void* D_00336698 = 0;
int D_0033669C = 0;
