#include "common.h"
#ifdef SKIP_ASM
#include "ai/ai.h"
#include "camera/camera.h"
#include "ai/aiworld.h"
#include "bx/appman.h"
#include "main/gamedata.h"
#include "math/eamath.h"
#include "path/pathsys.h"
#include "string.h"

extern int D_00337774;
extern cBxCamera D_003368B0;
// The jolt func_00174B38 adds to the view (descriptive names in the comments).
extern int D_003365F4;   // the frames the short one has left
extern bool D_003365F8;   // whether the long one runs
extern float D_003365FC; // its time
extern float D_00336600;

int func_0016FB08(t3Vector* position, const t3Vector* target, float size);
float func_001704B0(float from, float to, float fromSlope, float toSlope, float amount);

// The unit vector, or the vector itself when its length is 0 (SSX 3's t3Vector::operator!, t3vect's in the PSP build).
static inline t3vect operator!(const t3vect& v)
{
    float length = ~v;
    if (length != 0.0f) {
        return v / length;
    }
    return v;
}

// Descriptive name: t3Vector's operator/, which retail has in line here (and copies of from other files, 0x173160).
static inline t3Vector divided(const t3Vector& v, float scale)
{
    float inverse = 1.0f / scale;
    return t3Vector(v.Vector.X * inverse, v.Vector.Y * inverse, v.Vector.Z * inverse);
}

// Every component times scale, a real function in retail.
t3Vector func_00102F80(const t3Vector& v, float scale);

static inline t3Vector operator*(float scale, const t3Vector& v) { return func_00102F80(v, scale); }

// Descriptive name. An inline function, as func_00173270 reads the member again for its second comparison.
static inline int riderUnknown428(const cBoarder* boarder) { return boarder->Unknown428; }

// Descriptive name: the point that is amount of the way from a to b. An inline function: with the sum written in place
// in func_00174238, GCC keeps its result in registers, where retail reads it back.
static inline t3Vector mixed(const t3Vector& a, const t3Vector& b, float amount)
{
    return func_00102F80(a, 1.0f - amount) + func_00102F80(b, amount);
}
#endif

INCLUDE_ASM("_Unknown/tu_001731F8", func_001731F8__10tCamTarget);
#ifdef SKIP_ASM
// Takes the rider's position and speed; the target doesn't move by itself.
void tCamTarget::func_001731F8()
{
    if (Boarder) {
        Position = getRow(Boarder->Unknown4AA0, 3);
        Speed = Boarder->Unknown1B0;
        Direction = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001731F8", func_00173270__10tCamTargeti);
#ifdef SKIP_ASM
// Follows the rider: his position and speed, and the direction he goes in, smoothed unless restart is set.
void tCamTarget::func_00173270(int restart)
{
    if (Boarder) {
        if ((Direction.x() == 0.0f && Direction.y() == 0.0f) || ~Direction < 0.5f) {
            restart = 1;
        }
        if (riderUnknown428(Boarder) != 18 && Boarder->getUnknown424() == 5) {
            if (!restart) {
                Direction = (0.99f * static_cast<const t3Vector&>(!Direction)) * ~Boarder->Unknown150 +
                            asVector3(0.01f * Boarder->Unknown150);
            } else {
                Direction = Boarder->Unknown150;
            }
        } else if (riderUnknown428(Boarder) != 18 && Boarder->getUnknown424() == 6) {
            if (!restart) {
                Direction = (0.95f * static_cast<const t3Vector&>(!Direction)) * ~Boarder->Unknown150 +
                            asVector3(0.05f * Boarder->Unknown150);
            } else {
                Direction = Boarder->Unknown150;
            }
        } else {
            Speed = Boarder->Unknown1B0;
            if (restart) {
                if (~Boarder->Unknown150 < 10.0f) {
                    Direction = Boarder->Unknown180;
                } else {
                    Direction = Boarder->Unknown150;
                }
            } else {
                if (~Boarder->Unknown150 < 10.0f) {
                    Direction = (0.95f * static_cast<const t3Vector&>(!Direction)) +
                                asVector3(0.05f * Boarder->Unknown180);
                } else {
                    Direction = (0.95f * static_cast<const t3Vector&>(!Direction)) +
                                asVector3(0.05f * !Boarder->Unknown150);
                }
            }
        }
        Position = getRow(Boarder->Unknown4AA0, 3);
    }
    Direction = static_cast<const t3Vector&>(!Direction);
}
#endif

INCLUDE_ASM("_Unknown/tu_001731F8", __9cBxCamera);
#ifdef SKIP_ASM
cBxCamera::cBxCamera()
{
    D_003365F4 = 0;
    D_003365F8 = false;
    D_003365FC = 0.0f;
    D_00336600 = 0.0f;
    func_00173A88();
}
#endif

INCLUDE_ASM("_Unknown/tu_001731F8", func_001739F0__9cBxCamera);
#ifdef SKIP_ASM
// Puts the view at the start of the course's first path.
void cBxCamera::func_001739F0()
{
    Unknown42C.Unknown00 = t4Vector(D_00337FB8.func_00197EF0()->Start, 1.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_001731F8", func_00173A60__9cBxCamera);
#ifdef SKIP_ASM
void cBxCamera::func_00173A60()
{
    if (D_00337774) {
        D_003368B0.func_00177DB0();
    } else {
        func_00177DB0();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001731F8", func_00173A88__9cBxCamera);
#ifdef SKIP_ASM
void cBxCamera::func_00173A88()
{
    Unknown000 = 1;
    func_00173A98();
}
#endif

INCLUDE_ASM("_Unknown/tu_001731F8", func_00173A98__9cBxCamera);
#ifdef SKIP_ASM
void cBxCamera::func_00173A98()
{
    func_00173EB8();
    Unknown020 = 0.0f;
    Unknown004 = 1;
    Unknown008 = 1;
    PreviousMode = 4;
    Unknown00C = 0;
    UnknownEA8 = 0;
    UnknownEB0 = false;
    Unknown018 = 0;
    Unknown01C = 0;
    Unknown034 = 0;
    Unknown038 = false;
    Unknown03C = 0;
    Unknown1E4 = 0;
    Unknown210 = 0;
    Unknown420 = false;
    Unknown044 = false;
    UnknownEB4 = 0;
    Unknown048 = 0;
    UnknownEAC = false;
    Unknown42C.Unknown00.Vector.X = 0.0f;
    Unknown42C.Unknown00.Vector.Y = 0.0f;
    Unknown42C.Unknown00.Vector.Z = 0.0f;
    Unknown42C.Unknown0C = 0.0f;
    Unknown42C.Unknown14 = 0.0f;
    Unknown42C.Unknown10 = 0.0f;
    Unknown42C.Unknown18 = 1.5f;
    Unknown42C.Unknown4C = 0.0f;
    Unknown42C.Unknown50 = 0.0f;
    Unknown484 = Unknown42C;
    Unknown4DC = Unknown42C.Unknown00;
}
#endif

INCLUDE_ASM("_Unknown/tu_001731F8", func_00173C18__9cBxCamera);
#ifdef SKIP_ASM
// 71.7%, see doc/problematic_functions.md
const tCamShot* cBxCamera::func_00173C18()
{
    if (D_00337774 && this != &D_003368B0) {
        return D_003368B0.func_00173C18();
    }
    return &Unknown42C;
}
#endif

INCLUDE_ASM("_Unknown/tu_001731F8", func_00173C48__9cBxCamera);
#ifdef SKIP_ASM
const tCamShot* cBxCamera::func_00173C48() { return &Unknown42C; }
#endif

#ifdef SKIP_ASM
// Descriptive name: the target of a rider's character, from 14 on, is that rider. Inlined in retail: with the loop written
// in place in func_00173C50 and a break, the function falls to 67.8%.
inline void cBxCamera::setCharacterTarget(int index)
{
    for (int i = 14; i < 26; i++) {
        if (D_00337C58->Unknown730->func_001814A8(index)->Unknown464->Unknown38 == i - 14) {
            Unknown4E8[i].Boarder = D_00337C58->Unknown730->func_001814A8(index);
            return;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001731F8", func_00173C50__9cBxCameraP8cBoarder);
#ifdef SKIP_ASM
// Sets the targets up for a rider: himself first, the others after him, then the ones before and after him in the
// list of riders, and at 14 the place of each rider's character.
void cBxCamera::func_00173C50(cBoarder* rider)
{
    if (this != &D_003368B0) {
        D_003368B0.func_00173C50(rider);
    }
    Unknown4E8[0].Boarder = rider;
    for (int j = 14; j < 26; j++) {
        Unknown4E8[j].Boarder = 0;
    }
    Unknown4E8[11].Boarder = 0;
    Unknown4E8[12].Boarder = 0;
    int next = 1;
    for (int i = 0; i < D_00337C58->Unknown730->Unknown1C->getNumRiders(); i++) {
        if (D_00337C58->Unknown730->func_001814A8(i) != Unknown4E8[0].Boarder) {
            Unknown4E8[next++].Boarder = D_00337C58->Unknown730->func_001814A8(i);
        } else {
            if (i > 0) {
                Unknown4E8[11].Boarder = D_00337C58->Unknown730->func_001814A8(i - 1);
            }
            if (i < D_00337C58->Unknown730->Unknown1C->getNumRiders() - 1) {
                Unknown4E8[12].Boarder = D_00337C58->Unknown730->func_001814A8(i + 1);
            }
        }
        setCharacterTarget(i);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001731F8", func_00173E08__9cBxCamera);
#ifdef SKIP_ASM
int cBxCamera::func_00173E08()
{
    int value = 1;
    switch (Mode) {
    case 2:
        value = 0;
        break;
    case 4:
        value = 1;
        break;
    case 5:
        value = 2;
        break;
    case 6:
        value = 3;
        break;
    }
    return value;
}
#endif

INCLUDE_ASM("_Unknown/tu_001731F8", func_00173E70__9cBxCamerai);
#ifdef SKIP_ASM
void cBxCamera::func_00173E70(int back)
{
    if (back) {
        Unknown000--;
        if (Unknown000 < 0) {
            Unknown000 = 3;
        }
    } else {
        Unknown000++;
        if (Unknown000 >= 4) {
            Unknown000 = 0;
        }
    }
    func_00173EB8();
}
#endif

INCLUDE_ASM("_Unknown/tu_001731F8", func_00173EB0__9cBxCamerai);
#ifdef SKIP_ASM
void cBxCamera::func_00173EB0(int value)
{
    Unknown000 = value;
    func_00173EB8();
}
#endif

INCLUDE_ASM("_Unknown/tu_001731F8", func_00173EB8__9cBxCamera);
#ifdef SKIP_ASM
// Goes to the mode the player chose.
void cBxCamera::func_00173EB8()
{
    switch (Unknown000) {
    case 0:
        Mode = 2;
        func_00175EB8(1);
        break;
    case 1:
        Mode = 4;
        func_00175EB8(1);
        break;
    case 2:
        Mode = 5;
        func_00175EB8(1);
        break;
    case 3:
        Mode = 6;
        func_00175EB8(1);
        break;
    default:
        Mode = 4;
        func_00175EB8(1);
        break;
    }
    Unknown004 = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001731F8", func_00173F60__9cBxCamerai);
#ifdef SKIP_ASM
// The index of a target's rider.
int cBxCamera::func_00173F60(int target)
{
    const tCamTarget& entry = Unknown4E8[target]; // looked up once, before the search: the match needs it
    for (int i = 0; i < D_00337C58->Unknown730->Unknown1C->getNumRiders(); i++) {
        if (entry.Boarder == D_00337C58->Unknown730->func_001814A8(i)) {
            return i;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001731F8", func_00174008__9cBxCamera);
#ifdef SKIP_ASM
cBoarder* cBxCamera::func_00174008() { return Unknown4E8[0].Boarder; }
#endif

INCLUDE_ASM("_Unknown/tu_001731F8", func_00174010__9cBxCamera);
#ifdef SKIP_ASM
void cBxCamera::func_00174010()
{
    int i;
    for (i = 0; i < 26; i++) {
        Unknown828[i] = Unknown4E8[i];
    }
    UnknownEA8 = 1;
    for (i = 0; i < D_00337C58->Unknown730->Unknown1C->getNumRiders(); i++) {
        Unknown4E8[i].func_00173270(Unknown004);
    }
    if (Unknown4E8[0].Boarder) {
        Unknown4E8[8].Boarder = Unknown4E8[0].Boarder;
        Unknown4E8[8].Position = Unknown4E8[0].Boarder->Unknown57B0.getUnknown10();
    }
    for (i = 0; i < 16; i++) {
        Unknown4E8[10 + i].func_001731F8();
    }
    if (Unknown00C < 3) {
        for (i = 0; i < 26; i++) {
            UnknownB68[i] = Unknown4E8[i];
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001731F8", func_001741D0__Fff);
#ifdef SKIP_ASM
// The difference of two angles, in [-pi, pi).
float func_001741D0(float angle, float centre) { return minradian(angle - centre); }
#endif

INCLUDE_ASM("_Unknown/tu_001731F8", func_00174238__9cBxCamera);
#ifdef SKIP_ASM
// Moves the view (Unknown42C) towards where the camera wants it (Unknown484), or puts it there.
void cBxCamera::func_00174238()
{
    Unknown01C = 1;
    t3Vector target = Unknown484.Unknown00;
    if (Unknown00C < 3) {
        Unknown42C.Unknown34 = CAMSHOTVALUE_0;
    }
    if (!Unknown004 && !Unknown484.Unknown54) {
        if (!Unknown018 || (Unknown484.Unknown38 && Unknown484.Unknown3C > 0)) {
            Unknown4DC = mixed(Unknown4DC, Unknown484.Unknown00, 0.2f);
            target = Unknown4DC;
        } else {
            Unknown4DC = Unknown484.Unknown00;
        }
        // How long the position takes, as `frames` is for the angles. A local because retail divides 1.0 by it at run time
        // (div.s at 0x001743E4); the compiler folds a literal.
        float positionFrames = 1.0f;
        float frames = Unknown484.Unknown48;
        if (frames < 50.0f && Unknown020 > 0.0f) {
            frames = Unknown020 * 20.0f + 10.0f;
        }
        if (Unknown00C < 3) {
            Unknown42C.Unknown00 += divided(target - Unknown42C.Unknown00, positionFrames);
        }
        if (Unknown484.Unknown30) {
            if (Unknown020 > 0.0f) {
                func_0016FB08(&Unknown42C.Unknown00, &Unknown484.Unknown24, 50.0f);
            }
            if (func_001741D0(Unknown484.Unknown0C, Unknown484.Unknown4C) < 0.0f) {
                Unknown484.Unknown0C = func_001741D0(Unknown484.Unknown0C + 3.1415927f, 0.0f);
                Unknown484.Unknown10 = func_001741D0(3.1415927f, Unknown484.Unknown10);
            }
        }
        if (Unknown00C == 3) {
            Unknown484 = Unknown42C;
        }
        Unknown42C.Unknown0C += func_001741D0(Unknown484.Unknown0C, Unknown42C.Unknown0C) / frames;
        Unknown42C.Unknown10 += func_001741D0(Unknown484.Unknown10, Unknown42C.Unknown10) / frames;
        Unknown42C.Unknown14 += func_001741D0(Unknown484.Unknown14, Unknown42C.Unknown14) / 25.0f;
        Unknown42C.Unknown18 += (Unknown484.Unknown18 - Unknown42C.Unknown18) / frames;
    } else {
        Unknown484.Unknown54 = CAMSHOTVALUE_0;
        if (Unknown484.Unknown30) {
            if (func_001741D0(Unknown484.Unknown0C, Unknown484.Unknown4C) < 0.0f) {
                Unknown484.Unknown0C = func_001741D0(Unknown484.Unknown0C + 3.1415927f, 0.0f);
                Unknown484.Unknown10 = func_001741D0(3.1415927f, Unknown484.Unknown10);
            }
        }
        if (Unknown00C == 3) {
            Unknown484 = Unknown42C;
        }
        Unknown42C = Unknown484;
        Unknown4DC = Unknown484.Unknown00;
        if (Unknown484.Unknown30 && Unknown020 > 0.0f) {
            func_0016FB08(&Unknown42C.Unknown00, &Unknown484.Unknown24, 50.0f);
        }
        Unknown010 = 500.0f;
    }
    if (!Unknown008) {
        Unknown004 = 0;
    }
    Unknown008 = 0;
    Unknown018 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001731F8", func_00174888__9cBxCameraPCc);
#ifdef SKIP_ASM
// Works out where a camera wants the view and moves the view.
void cBxCamera::func_00174888(const char* name)
{
    CamCamera camera(name);
    if (!Unknown004) {
        if (Unknown01C) {
            return;
        }
        tCamShot before = Unknown484;
        UnknownEB4 = camera.func_0016DDA8()->func_0016E900(&Unknown484, UnknownB68, Unknown004, 0);
        Unknown484.Unknown00 = before.Unknown00 + (Unknown484.Unknown00 - before.Unknown00) * (1.0f - Unknown020);
    } else {
        camera.func_0016DDA8()->func_0016E900(&Unknown484, UnknownB68, Unknown004, 0);
    }
    switch (Mode) {
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        // Retail reads Unknown210 here and does the same either way.
        if (Unknown210) {
            camera.func_0016DDB8()->func_001722E8(&Unknown484, UnknownB68, Unknown004, &Unknown010, UnknownEAC, 1,
                                                  0.0f);
        } else {
            camera.func_0016DDB8()->func_001722E8(&Unknown484, UnknownB68, Unknown004, &Unknown010, UnknownEAC, 1,
                                                  0.0f);
        }
        break;
    default:
        camera.func_0016DDB8()->func_001722E8(&Unknown484, UnknownB68, Unknown004, &Unknown010, UnknownEAC, 0, 0.0f);
        break;
    }
    func_00174238();
}
#endif

INCLUDE_ASM("_Unknown/tu_001731F8", func_00174B38__9cBxCamera);
#ifdef SKIP_ASM
void cBxCamera::func_00174B38()
{
    if (D_003365F8) {
        Unknown42C.Unknown20 = func_001704B0(0.7f, 0.0f, 1.6f, 0.0f, D_003365FC / 0.6f);
        if (Unknown42C.Unknown20 > 0.99f) {
            Unknown42C.Unknown20 = 0.99f;
        }
        D_003365FC += 1.0f / 60.0f;
        if (D_003365FC >= 0.6f) {
            D_003365F8 = false;
        }
    } else {
        Unknown42C.Unknown20 = 0.0f;
    }
    if (D_003365F4 > 0) {
        D_003365F4--;
        Unknown42C.Unknown20 = 1.0f;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001731F8", func_00174C30__Fv);
#ifdef SKIP_ASM
void func_00174C30()
{
    D_003365FC = 0.0f;
    D_003365F8 = true;
}
#endif

INCLUDE_ASM("_Unknown/tu_001731F8", func_00174C48__Fv);
#ifdef SKIP_ASM
void func_00174C48() { D_003365F4 = 10; }
#endif

INCLUDE_ASM("_Unknown/tu_001731F8", func_00174C58__9cBxCameraR9CamCamera);
#ifdef SKIP_ASM
void cBxCamera::func_00174C58(CamCamera& camera)
{
    Unknown42C.Unknown1C = camera.Data->Unknown168;
    func_00174B38();
}
#endif

INCLUDE_ASM("_Unknown/tu_001731F8", func_00174C70__9cBxCameraPCc);
#ifdef SKIP_ASM
void cBxCamera::func_00174C70(const char* name)
{
    if (!Unknown034 && !Unknown1E4) {
        func_00174C98(name);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001731F8", func_00174C98__9cBxCameraPCc);
#ifdef SKIP_ASM
void cBxCamera::func_00174C98(const char* name)
{
    libc__strcpy_newlib_(Name, name);
    CamCamera camera(name);
    if (camera.Data->Unknown170) {
        Unknown00C++;
        if (Unknown00C > 3) {
            Unknown00C = 3;
        }
    } else {
        Unknown00C = 0;
    }
    func_00174888(name);
    func_00174C58(camera);
}
#endif

INCLUDE_ASM("_Unknown/tu_001731F8", func_00174D28__9cBxCameraPCcT1f);
#ifdef SKIP_ASM
// Moves the view from one camera to another; amount goes from 0 to 1. Returns whether it is there.
int cBxCamera::func_00174D28(const char* from, const char* to, float amount)
{
    static tCamShot first = Unknown484;
    static tCamShot second = Unknown484;
    int restart = 0;
    if (amount <= 0.0f) {
        first = Unknown484;
        second = Unknown484;
        restart = 1;
    }
    float time = 0.0f;
    CamCamera firstCamera(from);
    firstCamera.func_0016DDA8()->func_0016E900(&first, UnknownB68, Unknown004, &time);
    firstCamera.func_0016DDB8()->func_001722E8(&first, UnknownB68, Unknown004, &Unknown010, UnknownEAC, 0, time);
    CamCamera secondCamera(to);
    secondCamera.func_0016DDA8()->func_0016E900(&second, UnknownB68, restart, &time);
    secondCamera.func_0016DDB8()->func_001722E8(&second, UnknownB68, restart, &Unknown010, UnknownEAC, 0, time);
    if (amount >= 1.0f) {
        Unknown484 = second;
        Unknown484.Unknown30 = CAMSHOTVALUE_0;
        func_00174238();
        func_00174C58(secondCamera);
        Unknown018 = 1;
        return 1;
    }
    Unknown484.Unknown00 = (second.Unknown00 - first.Unknown00) * amount + first.Unknown00;
    Unknown484.Unknown0C = first.Unknown0C + func_001741D0(second.Unknown0C, first.Unknown0C) * amount;
    Unknown484.Unknown10 = first.Unknown10 + func_001741D0(second.Unknown10, first.Unknown10) * amount;
    Unknown484.Unknown14 = first.Unknown14 + func_001741D0(second.Unknown14, first.Unknown14) * amount;
    Unknown484.Unknown18 = first.Unknown18 + (second.Unknown18 - first.Unknown18) * amount;
    Unknown484.Unknown30 = CAMSHOTVALUE_0;
    func_00174238();
    func_00174C58(firstCamera);
    return 0;
}
#endif

// The unit's .data, at the end of the file (doc/data_sections.md).
#include "camera/camera.h"

extern cBxCamera D_00335730;
cBxCamera* D_003365F0 = &D_00335730;
int D_003365F4 = 0;
bool D_003365F8 = false;
float D_003365FC = 0.0f;
float D_00336600 = 0.0f;
