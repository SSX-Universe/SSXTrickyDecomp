#include "common.h"
#ifdef SKIP_ASM
#include "ai/ai.h"
#include "ai/aiworld.h"
#include "bx/bxutil.h"
#include "math/eamath.h"
#include "math/matrix.h"
#include "sound/bxaudio.h"
#include "bx/appman.h"
#include "main/gamedata.h"
#include "stdio.h"
#include "string.h"

#include "ui/overlaycolours.h"

extern int D_00337774;
extern const char* D_00336650[]; // for each rider number, the suffix of the names of its own animations, or none
extern int D_003365F8;
extern int D_003365FC;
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

INCLUDE_ASM("_Unknown/tu_00175450", func_00175F50__9cBxCamera);
#ifdef SKIP_ASM
// 97.1%, see doc/problematic_functions.md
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
                Unknown044 = 0;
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
                done = func_00175A08(Name, director.Data->Cues[index].Name, director.Data->Cues[index].Start, current.Time,
                                     director.Data->Cues[index].End, director.Data->Cues[index].Unknown14, 0, 0);
                break;
            case 2:
                done = func_00175A08(Name, director.Data->Cues[index].Name, director.Data->Cues[index].Start, current.Time,
                                     director.Data->Cues[index].End, director.Data->Cues[index].Unknown14, 1, 0);
                break;
            case 3:
                done = func_00175A08(Name, director.Data->Cues[index].Name, director.Data->Cues[index].Start, current.Time,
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
                Unknown038 = 1;
                break;
            case 9:
                Unknown038 = 0;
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
                UnknownEAC = 1;
                break;
            case 0x19:
                UnknownEAC = 0;
                break;
            case 0x20:
                Unknown034 = 0;
                func_00175EB8(1);
                return;
            case 0x1E:
                UnknownEB0 = 1;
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
                Unknown420 = 1;
                break;
            case 0x17:
                D_003365F8 = 1;
                D_00336600 = 0.5f;
                D_003365FC = 0;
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
                Unknown044 = 1;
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
                D_00337C58->Unknown730->Unknown4C = 1;
                break;
            case 0x27:
                D_00337C58->Unknown730->Unknown4C = 0;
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
        if (index < director.Data->Count - 1) {
            moved = true;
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

INCLUDE_ASM("_Unknown/tu_00175450", func_00176850__9cBxCameraP15tCamDirectorCue);
#ifdef SKIP_ASM
// 85.9%, see doc/problematic_functions.md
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
    int i;
    for (i = 0; i < 8; i++) {
        others[i] = -1;
        used[i] = 0;
    }
    for (i = 0; i < 8; i++) {
        if (scene.Actors[i].Unknown10) {
            int who = scene.Actors[i].Who;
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
                    int j = 0;
                    if (D_00337C58->Unknown730->Unknown1C->getNumRiders() > 0) {
                        do {
                            cBoarder* boarder = D_00337C58->Unknown730->func_001814A8(j);
                            if (boarder->Unknown464->Unknown38 == who - 14) {
                                used[j] = 1;
                                break;
                            }
                            j++;
                        } while (j < D_00337C58->Unknown730->Unknown1C->getNumRiders());
                    }
                }
            }
        }
    }
    int count = 0;
    cAI* ai = D_00337C58->Unknown730->Unknown1C;
    for (i = 0; i < ai->getNumRiders(); i++) {
        if (!used[i]) {
            others[count++] = i;
        }
    }

    int next = 0;
    for (i = 0; i < 8; i++) {
        if (scene.Actors[i].Unknown10) {
            int rider = -1;
            int who = scene.Actors[i].Who;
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
            case 25: {
                int j = 0;
                if (D_00337C58->Unknown730->Unknown1C->getNumRiders() > 0) {
                    do {
                        cBoarder* boarder = D_00337C58->Unknown730->func_001814A8(j);
                        if (boarder->Unknown464->Unknown38 == who - 14) {
                            rider = j;
                            break;
                        }
                        j++;
                    } while (j < D_00337C58->Unknown730->Unknown1C->getNumRiders());
                }
                break;
            }
            }
            if (rider != -1) {
                const char* suffix =
                    D_00336650[D_00337C58->Unknown730->func_001814A8(rider)->Unknown464->Unknown38];
                if (suffix) {
                    Resources[i] = CamAnimation(scene.Actors[i].Name, suffix);
                } else {
                    Resources[i] = CamAnimation(scene.Actors[i].Name);
                }
                t4Vector position;
                float angle = scene.Actors[i].Angle;
                if (scene.Actors[i].Unknown1C == 0) {
                    position = t4Vector(t3Vector(scene.Actors[i].Position.Vector.X, scene.Actors[i].Position.Vector.Y,
                                                 scene.Actors[i].Position.Vector.Z), 1.0f);
                } else {
                    float turn = 0.0f;
                    if (!scene.func_00172100(i, &position, &turn)) {
                        position = t4Vector(t3Vector(scene.Actors[i].Position.Vector.X,
                                                     scene.Actors[i].Position.Vector.Y,
                                                     scene.Actors[i].Position.Vector.Z), 1.0f);
                    }
                    angle = func_001741D0(angle + turn, 0.0f);
                }
                if (scene.Actors[i].Unknown18) {
                    t4Vector still(0.0f, 0.0f, 0.0f, 0.0f);
                    D_00337C58->Unknown730->func_001814A8(rider)->func_0011CAE8(position, still, 1, angle, 0.0f);
                }
                Resources[i].func_0016DA10(rider, scene.Actors[i].Unknown18 != 0, position, angle);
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

INCLUDE_ASM("_Unknown/tu_00175450", func_001777D0__FiP8t4VectorPf);
#ifdef SKIP_ASM
// 97.4%, see doc/problematic_functions.md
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
        const t4Matrix* matrix = reinterpret_cast<const t4Matrix*>(D_00346488.func_002550C8(hash));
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

INCLUDE_ASM("_Unknown/tu_00175450", func_001779B8__FiP8t4VectorPf);
#ifdef SKIP_ASM
// 96.9%, see doc/problematic_functions.md
// Descriptive name: turns a rotation and translation into its inverse. A function of its own because retail uses the
// stack slot of its vector again for the vector that comes after it.
static inline void invert(t4Matrix* matrix)
{
    float swap = matrix->Rows[0].Vector.Y;
    matrix->Rows[0].Vector.Y = matrix->Rows[1].Vector.X;
    matrix->Rows[1].Vector.X = swap;
    swap = matrix->Rows[0].Vector.Z;
    matrix->Rows[0].Vector.Z = matrix->Rows[2].Vector.X;
    matrix->Rows[2].Vector.X = swap;
    swap = matrix->Rows[1].Vector.Z;
    matrix->Rows[1].Vector.Z = matrix->Rows[2].Vector.Y;
    matrix->Rows[2].Vector.Y = swap;
    t4Vector origin = -1.0f * t4Vector(matrix->Rows[3]);
    origin.Vector.W = 0.0f;
    origin = func_00178078(*matrix, origin);
    origin.Vector.W = 1.0f;
    matrix->Rows[3] = origin;
}

// The other way round: takes a position from the course's frame to the model's.
int func_001779B8(int which, t4Vector* position, float* angle)
{
    unsigned int hash = getStageAreaModel(which);
    if (hash != 0) {
        const t4Matrix* matrix = reinterpret_cast<const t4Matrix*>(D_00346488.func_002550C8(hash));
        if (matrix) {
            t4Matrix inverse = *matrix;
            invert(&inverse);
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
