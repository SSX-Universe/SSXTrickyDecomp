// Descriptive file name (the real one isn't known).
#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#endif
#ifdef SKIP_ASM
#pragma implementation "fe3dcharacter.h"
#endif
#include "fe/fe3dcharacter.h"
#include "ai/ai.h"
#include "realmem.h"
#include "main/gamedata.h"
#include "main/loadmodules.h"
#include "bx/appman.h"
#include "fe/fe3dscene.h"
#include "ui/overlayman_callees.h"
#include "_Unknown/tu_00201B50.h"
#include "render/lightman.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "ui/overlaydefaults.h"
#endif

INCLUDE_ASM("fe/fe3dcharacter", __14cFE3DCharacteri);
#ifdef SKIP_ASM
cFE3DCharacter::cFE3DCharacter(int value)
    : Unknown0A0(3), Unknown0A1(3), Unknown0A4(1), Unknown0B0(static_cast<tFE3DCharacterRider>(value)), Unknown0B4(-1), Unknown0B8(-1)
{
    Unknown15C = 0;
    Unknown160 = 0;
    Unknown0AC = new ("cBoarder", 0) cBoarder;
    Unknown0AC->func_00116A88(1);
    Unknown0A8 = new ("gamechar", 0) tAIUnknownEntry;
    cBdrLoad loader;
    loader.createTextures(Unknown0AC, 0);
    Unknown154 = 0;
    Unknown150 = 1.0f;
    func_002670E8();
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", _$_14cFE3DCharacter);
#ifdef SKIP_ASM
cFE3DCharacter::~cFE3DCharacter()
{
    if (Unknown0AC) {
        delete Unknown0AC;
        Unknown0AC = 0;
    }
    if (Unknown0A8) {
        delete Unknown0A8;
        Unknown0A8 = 0;
    }
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", func_00266190__14cFE3DCharacteri);
#ifdef SKIP_ASM
void cFE3DCharacter::func_00266190(int value)
{
    D_0032B390.setBoard(value, Unknown158);
    D_0032B390.func_00164DF8(value, Unknown159);
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", func_002661E8__14cFE3DCharacterc);
#ifdef SKIP_ASM
void cFE3DCharacter::func_002661E8(char value)
{
    Unknown0A1 = value;
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", func_002661F0__14cFE3DCharacter);
#ifdef SKIP_ASM
void cFE3DCharacter::func_002661F0()
{
    Unknown0A1 = 3;
    Unknown0AC->Unknown46C0.reset();
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", func_00266208__14cFE3DCharacter);
#ifdef SKIP_ASM
// Fills in what the boarder is loaded with from the rider and the looks.
void cFE3DCharacter::func_00266208()
{
    const tBoardInfo* board = &D_00332148[Unknown0B0][Unknown158];
    Unknown0A8->Unknown40 = static_cast<tEntryValue>(0);
    Unknown0A8->Unknown44 = board->Unknown08;
    Unknown0A8->Unknown48 = D_0032B390.func_0016B1D0(Unknown0B0, Unknown158);
    Unknown0A8->Unknown50 = D_0032B390.func_0016B220(Unknown0B0, 0);
    Unknown0A8->Unknown4C = D_0032B390.func_0016B1F8(Unknown0B0, Unknown159);
    Unknown0A8->Unknown58 = D_0032B390.func_0016B270(Unknown0B0, 0);
    Unknown0A8->Unknown54 = D_0032B390.func_0016B248(Unknown0B0, 0);
    const tAIUnknown331EA8* rider = &D_00331EA8[Unknown0B0];
    Unknown0A8->Unknown38 = rider->Unknown00;
    Unknown0A8->Unknown60 = rider->Unknown24;
    Unknown0A8->Unknown3C = rider->Unknown00;
    Unknown0A8->Unknown64 = rider->Unknown34;
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", func_00266320__14cFE3DCharacter);
#ifdef SKIP_ASM
void cFE3DCharacter::func_00266320()
{
    func_00266208();
    tUnknown201A98 flags;
    flags.func_00201A38();
    Unknown0AC->setEntry(Unknown0B0, Unknown0A8);
    Unknown0B4 = cAppMan::TheAppMan->Unknown734->Unknown18->startLoad(Unknown0AC, 1, flags);
    Unknown0A0 = 3;
    Unknown160 = 0;
    Unknown15C = 0;
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", func_00266390__14cFE3DCharacter);
#ifdef SKIP_ASM
void cFE3DCharacter::func_00266390()
{
    Unknown0AC->func_00116A18(1);
    if (Unknown0B4 >= 0) {
        cAppMan::TheAppMan->Unknown734->Unknown18->cancel(Unknown0B4);
        Unknown0B4 = -1;
    }
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", func_002663E8__14cFE3DCharacter);
#ifdef SKIP_ASM
int cFE3DCharacter::func_002663E8()
{
    return Unknown0AC->Unknown79C.Unknown3F14;
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", unknownSlot10__14cFE3DCharacteri);
#ifdef SKIP_ASM
void fSinCos(float angle, float* sine, float* cosine);

// Turns the matrix into the rotation by the angle about the axis (SSX 3's t4Matrix::setRotation).
inline void setRotation(t4Matrix& m, const t4Vector& axis, float angle)
{
    float s;
    float c;
    fSinCos(angle, &s, &c);
    float t = 1.0f - c;
    float tx = t * axis.Vector.X;
    float ty = t * axis.Vector.Y;
    float tz = t * axis.Vector.Z;
    float sx = s * axis.Vector.X;
    float sy = s * axis.Vector.Y;
    float sz = s * axis.Vector.Z;
    m.Rows[0].Vector.X = tx * axis.Vector.X + c;
    m.Rows[1].Vector.X = tx * axis.Vector.Y + sz;
    m.Rows[2].Vector.X = tx * axis.Vector.Z - sy;
    m.Rows[3].Vector.X = 0.0f;
    m.Rows[0].Vector.Y = ty * axis.Vector.X - sz;
    m.Rows[1].Vector.Y = ty * axis.Vector.Y + c;
    m.Rows[2].Vector.Y = ty * axis.Vector.Z + sx;
    m.Rows[3].Vector.Y = 0.0f;
    m.Rows[0].Vector.Z = tz * axis.Vector.X + sy;
    m.Rows[1].Vector.Z = tz * axis.Vector.Y - sx;
    m.Rows[2].Vector.Z = tz * axis.Vector.Z + c;
    m.Rows[3].Vector.Z = 0.0f;
    m.Rows[0].Vector.W = 0.0f;
    m.Rows[1].Vector.W = 0.0f;
    m.Rows[2].Vector.W = 0.0f;
    m.Rows[3].Vector.W = 1.0f;
}

// Turns the matrix by the angle about the axis (SSX 3's t4Matrix::rotate).
inline void rotate(t4Matrix& m, const t4Vector& axis, float angle)
{
    t4Matrix rotation;
    setRotation(rotation, axis, angle);
    m *= rotation;
}

// Draws the rider unless the box around him is out of view: first with ambient light only as far as its red goes, then
// lit by the three lights, which are turned into view space.
void cFE3DCharacter::unknownSlot10(int value)
{
    if (Unknown14 && func_002663E8()) {
        cFE3D* fe = cAppMan::TheAppMan->Unknown734; // read before the calls
        cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
        t4Matrix matrix = *reinterpret_cast<t4Matrix*>(value);
        if (Unknown0B8 >= 0) {
            t4Vector axis(0.0f, 0.0f, 1.0f, 0.0f);
            rotate(matrix, axis, Unknown0B8 * (-1.0f / 6.0f) * 3.1415927f - 1.5707964f);
            axis = fe->Unknown60;
            matrix.translate(axis);
        }
        t4Matrix copy = matrix;
        Unknown0AC->Unknown79C.poseBody(&copy);
        t4Matrix shadow = copy;
        if (Unknown0A4 == 0) {
            shadow.translate(t4Vector(0.0f, 1000.0f, 0.0f, 1.0f));
            rotate(shadow, t4Vector(0.0f, 1.0f, 0.0f, 0.0f), 1.5707964f);
            rotate(shadow, t4Vector(1.0f, 0.0f, 0.0f, 0.0f), 1.5707964f);
            Unknown0AC->Unknown79C.getSkeleton(Unknown0AC->Unknown79C.Unknown3D3C[1])->clearJointAngles();
        }
        Unknown0AC->Unknown79C.poseBoard(&shadow);
        Unknown0AC->Unknown79C.copyBones();
        {
            t4Vector position = copy.Rows[3];
            t4Vector min = position;
            t4Vector max;
            min.x() = position.Vector.X - 70.0f;
            min.y() = position.Vector.Y - 70.0f;
            min.z() = position.Vector.Z + -50.0f;
            min.w() = 1.0f;
            max.x() = position.Vector.X + 70.0f;
            max.y() = position.Vector.Y + 70.0f;
            max.z() = position.Vector.Z + 150.0f;
            max.w() = 1.0f;
            if (graphics->ClipBoxToView(min, max) == 1) {
                return;
            }
        }
        if (Unknown159 == 6) {
            graphics->SetShinyBoarder(true);
        }
        graphics->PushDrawState();
        graphics->SetPixelTest(1, 0, 0.08f);
        graphics->SetDepthMask(0);
        t4Vector directions[3];
        t4Matrix view = graphics->GetView();
        view.transpose();
        tLightMats lights;
        tLightMats full;
        for (int i = 0; i < 3; i++) {
            directions[i] = view * Lights.Directions[i];
        }
        float red = Lights.Ambient.X;
        Lights.Ambient.X = 0.0f;
        func_001CE140(&lights, reinterpret_cast<t4Vector*>(&Lights.Ambient), &directions[0],
                      reinterpret_cast<t4Vector*>(&Lights.Colors[0]), &directions[1],
                      reinterpret_cast<t4Vector*>(&Lights.Colors[1]), &directions[2],
                      reinterpret_cast<t4Vector*>(&Lights.Colors[2]));
        graphics->SetLightMats(lights);
        graphics->SetDepthMask(0);
        graphics->SetBlendMode(1);
        Unknown0AC->Unknown79C.func_00208010(0);
        graphics->SetDepthMask(1);
        graphics->SetBlendMode(3);
        Lights.Ambient.X = red;
        func_001CE140(&lights, reinterpret_cast<t4Vector*>(&Lights.Ambient), &directions[0],
                      reinterpret_cast<t4Vector*>(&Lights.Colors[0]), &directions[1],
                      reinterpret_cast<t4Vector*>(&Lights.Colors[1]), &directions[2],
                      reinterpret_cast<t4Vector*>(&Lights.Colors[2]));
        graphics->SetLightMats(lights);
        graphics->SetDepthMask(0);
        Unknown0AC->Unknown79C.func_00208010(0);
        graphics->SetDepthMask(1);
        graphics->SetPixelTest(1, 2, 0.08f);
        graphics->PopDrawState();
        func_001CE278(&full);
        graphics->SetLightMats(full);
        graphics->SetShinyBoarder(false);
    }
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", unknownSlot12__14cFE3DCharacter);
#ifdef SKIP_ASM
void cFE3DCharacter::unknownSlot12()
{
    if (Unknown160 || Unknown15C) {
        if (Unknown0B4 >= 0) {
            cAppMan::TheAppMan->Unknown734->Unknown18->cancel(Unknown0B4);
            Unknown0B4 = -1;
        } else {
            tUnknown201A98 flags;
            flags.func_00201AD8();
            flags.Unknown10 = Unknown15C;
            flags.Unknown11 = Unknown160;
            func_00266208();
            Unknown0AC->setEntry(Unknown0B0, Unknown0A8);
            Unknown0B4 = cAppMan::TheAppMan->Unknown734->Unknown18->startLoad(Unknown0AC, 1, flags);
            Unknown15C = 0;
            Unknown160 = 0;
        }
    }
    if (Unknown0B4 >= 0) {
        cAsyncBdrLoad* loader = cAppMan::TheAppMan->Unknown734->Unknown18;
        if (loader->isLoaded(Unknown0B4)) {
            loader->finishLoad(Unknown0B4);
            loader->cancel(Unknown0B4);
            Unknown0B4 = -1;
        }
    }
    if (Unknown0AC->Unknown79C.Unknown3F14) {
        if (Unknown0AC->Unknown46C0.isCurrentAnimEndFlag(0) && Unknown0A0 == 1) {
            Unknown0A1 = 2;
        }
        if (Unknown0A1 != Unknown0A0) {
            switch (Unknown0A1) {
            case 0:
                Unknown0AC->Unknown46C0.play(0x2F9, 0, 5);
                break;
            case 1:
                switch (cAppMan::TheAppMan->Unknown734->func_00265758()) {
                case 0:
                    Unknown0AC->Unknown46C0.play(0x2FA, 0, 5);
                    break;
                case 1:
                    Unknown0AC->Unknown46C0.play(0x2FB, 0, 5);
                    break;
                case 2:
                    Unknown0AC->Unknown46C0.play(0x2FC, 0, 5);
                    break;
                default:
                    Unknown0AC->Unknown46C0.play(0x2FD, 0, 5);
                    break;
                }
                break;
            case 2:
                Unknown0AC->Unknown46C0.play(0x2FE, 0, 5);
                break;
            }
            Unknown0A0 = Unknown0A1;
        }
        Unknown0AC->Unknown46C0.updateAnimation(1.0f);
        Unknown0AC->Unknown46C0.expireAnimation();
    }
    func_002670E8();
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", func_002670A0__14cFE3DCharacter);
#ifdef SKIP_ASM
void cFE3DCharacter::func_002670A0()
{
    cBdrLoad loader;
    loader.createTextures(Unknown0AC, 0);
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", func_002670E0__14cFE3DCharacteri);
#ifdef SKIP_ASM
void cFE3DCharacter::func_002670E0(int value)
{
    Unknown154 = value;
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", func_002670E8__14cFE3DCharacter);
#ifdef SKIP_ASM
// Descriptive name: the helper is inlined at both of its calls below.
inline float clampBlend(float value, float low, float high)
{
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}

// Moves the blend between the two light rigs and works out the lights' directions when it has changed.
void cFE3DCharacter::func_002670E8()
{
    tFE3DCharacterLights bright;
    tFE3DCharacterLights plain;
    int changed = 0;
    if (Unknown154) {
        if (Unknown150 < 1.0f) {
            Unknown150 += 1.0f / 15.0f;
            Unknown150 = clampBlend(Unknown150, 0.0f, 1.0f);
            changed = 1;
        }
    } else if (Unknown150 > 0.0f) {
        Unknown150 -= 1.0f / 15.0f;
        Unknown150 = clampBlend(Unknown150, 0.0f, 1.0f);
        changed = 1;
    }
    if (changed) {
        if (Unknown150 == 0.0f) {
            func_002673F8(&Lights);
        } else if (Unknown150 == 1.0f) {
            func_00267508(&Lights);
        } else {
            func_00267508(&bright);
            func_002673F8(&plain);
            blendLights(&Lights, &bright, &plain, Unknown150);
        }
        for (int i = 0; i < 3; i++) {
            float pitch = Lights.Pitch[i] * 0.017453292f;
            float yaw = Lights.Yaw[i] * 0.017453292f;
            t4Vector& direction = Lights.Directions[i];
            direction.Vector.X = fCos(pitch) * fCos(yaw);
            direction.Vector.Y = fSin(yaw);
            direction.Vector.Z = fSin(pitch) * fCos(yaw);
            direction.Vector.W = 0.0f;
            direction = !direction;
            direction.Vector.W = 0.0f;
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", func_002673F8__14cFE3DCharacterP20tFE3DCharacterLights);
#ifdef SKIP_ASM
void cFE3DCharacter::func_002673F8(tFE3DCharacterLights* lights)
{
    lights->Ambient = tVec4F(1.0f, 0.25f, 0.25f, 0.25f);
    lights->Colors[0] = tVec4F(0.0f, 1.25f, 1.25f, 1.25f);
    lights->Pitch[0] = 60.0f;
    lights->Yaw[0] = 0.0f;
    lights->Colors[1] = tVec4F(0.0f, 1.25f, 1.25f, 1.25f);
    lights->Pitch[1] = 120.0f;
    lights->Yaw[1] = 0.0f;
    lights->Colors[2] = tVec4F(0.0f, 0.0f, 0.0f, 0.0f);
    lights->Pitch[2] = 0.0f;
    lights->Yaw[2] = 0.0f;
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", func_00267508__14cFE3DCharacterP20tFE3DCharacterLights);
#ifdef SKIP_ASM
void cFE3DCharacter::func_00267508(tFE3DCharacterLights* lights)
{
    lights->Ambient = tVec4F(1.0f, 0.1f, 0.1f, 0.1f);
    lights->Colors[0] = tVec4F(0.0f, 10.0f, 10.0f, 10.0f);
    lights->Pitch[0] = 75.0f;
    lights->Yaw[0] = 58.0f;
    lights->Colors[1] = tVec4F(0.0f, 2.1f, 1.9f, 1.7f);
    lights->Pitch[1] = 345.0f;
    lights->Yaw[1] = 20.0f;
    lights->Colors[2] = tVec4F(0.0f, 1.0f, 1.0f, 2.0f);
    lights->Pitch[2] = 285.0f;
    lights->Yaw[2] = -20.0f;
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", blendLights__14cFE3DCharacterP20tFE3DCharacterLightsPC20tFE3DCharacterLightsT2f);
#ifdef SKIP_ASM
// Blends two rigs: amount of a and the rest of b.
void cFE3DCharacter::blendLights(tFE3DCharacterLights* out, const tFE3DCharacterLights* a, const tFE3DCharacterLights* b, float amount)
{
    out->Ambient.X = a->Ambient.X * amount + b->Ambient.X * (1.0f - amount);
    out->Ambient.Y = a->Ambient.Y * amount + b->Ambient.Y * (1.0f - amount);
    out->Ambient.Z = a->Ambient.Z * amount + b->Ambient.Z * (1.0f - amount);
    out->Ambient.W = a->Ambient.W * amount + b->Ambient.W * (1.0f - amount);
    for (int i = 0; i < 3; i++) {
        out->Pitch[i] = a->Pitch[i] * amount + b->Pitch[i] * (1.0f - amount);
        out->Yaw[i] = a->Yaw[i] * amount + b->Yaw[i] * (1.0f - amount);
        out->Colors[i].X = a->Colors[i].X * amount + b->Colors[i].X * (1.0f - amount);
        out->Colors[i].Y = a->Colors[i].Y * amount + b->Colors[i].Y * (1.0f - amount);
        out->Colors[i].Z = a->Colors[i].Z * amount + b->Colors[i].Z * (1.0f - amount);
        out->Colors[i].W = a->Colors[i].W * amount + b->Colors[i].W * (1.0f - amount);
    }
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", func_00267858__14cFE3DCharacterccc);
#ifdef SKIP_ASM
int cFE3DCharacter::func_00267858(char first, char id, char bit)
{
    int result = 0;
    if ((bit == D_0032B390.func_00164DC0(id) && Unknown0B0 == D_0032B390.getRiderId(id)) || !D_0032B390.func_00163D98(first, bit)) {
        result = 1;
    }
    return result;
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", func_00267910__14cFE3DCharacterccc);
#ifdef SKIP_ASM
int cFE3DCharacter::func_00267910(char first, char id, char bit)
{
    int result = 0;
    if (bit == D_0032B390.func_00164DC0(id)) {
        result = Unknown0B0 == D_0032B390.getRiderId(id);
    }
    return result;
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", func_002679A0__14cFE3DCharacterccc);
#ifdef SKIP_ASM
char cFE3DCharacter::func_002679A0(char player, char bit, char step)
{
    char result = bit;
    char first = *D_0032B390.func_00164318(player);
    if (player > 0) {
        int taken = 0;
        for (char i = 0; i < player; i++) {
            if (Unknown0B0 == D_0032B390.getRiderId(*D_0032B390.func_00164318(i))) {
                taken = 1;
            }
        }
        if (taken) {
            result = 0;
            for (char j = 0; j < player; j++) {
                if (func_00267910(first, *D_0032B390.func_00164318(j), 0)) {
                    result = (step + 7) % 7;
                    break;
                }
            }
        }
    } else if (!D_0032B390.func_00163D98(first, bit)) {
        result = 0;
    }
    return result;
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", func_00267B18__14cFE3DCharacterc);
#ifdef SKIP_ASM
void cFE3DCharacter::func_00267B18(char value)
{
    char id = *D_0032B390.func_00164318(value);
    char first = 0;
    char second = 0;
    if (Unknown0B0 == D_0032B390.getRiderId(id)) {
        first = D_0032B390.getBoard(id);
        second = D_0032B390.func_00164DC0(id);
    }
    if (!D_0032B390.hasBoard(id, first)) {
        first = 0;
    }
    second = func_002679A0(value, D_0032B390.func_00163D98(id, second) ? second : 0, 1);
    setBoard(first);
    setBody(second);
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", setBoard__14cFE3DCharacterc);
#ifdef SKIP_ASM
void cFE3DCharacter::setBoard(char value)
{
    if (Unknown158 != value) {
        Unknown158 = value;
        Unknown15C = 1;
    }
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", setBody__14cFE3DCharacterc);
#ifdef SKIP_ASM
void cFE3DCharacter::setBody(char value)
{
    if (Unknown159 != value) {
        Unknown159 = value;
        Unknown160 = 1;
    }
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", func_00267C70__14cFE3DCharacteric);
#ifdef SKIP_ASM
int cFE3DCharacter::func_00267C70(int player, char bit)
{
    return D_0032B390.hasBoard(*D_0032B390.func_00164318(player), bit);
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", func_00267CC0__14cFE3DCharacteric);
#ifdef SKIP_ASM
int cFE3DCharacter::func_00267CC0(int player, char bit)
{
    char first = *D_0032B390.func_00164318(player);
    if (player > 0) {
        for (char i = 0; i < player; i++) {
            if (func_00267858(first, *D_0032B390.func_00164318(i), bit)) {
                return 0;
            }
        }
    }
    return D_0032B390.func_00163D98(first, bit);
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", _GLOBAL_$I$__14cFE3DCharacteri);

INCLUDE_ASM("fe/fe3dcharacter", getBody__14cFE3DCharacter);

INCLUDE_ASM("fe/fe3dcharacter", getBoard__14cFE3DCharacter);

INCLUDE_ASM("fe/fe3dcharacter", func_00267E40__14cFE3DCharacteri);

INCLUDE_ASM("fe/fe3dcharacter", getRider__14cFE3DCharacter);

INCLUDE_RODATA("fe/fe3dcharacter", _vt$14cFE3DCharacter);

INCLUDE_ASM("fe/fe3dcharacter", __tf14cFE3DCharacter);

INCLUDE_ASM("fe/fe3dcharacter", func_00267EA0);

INCLUDE_ASM("fe/fe3dcharacter", func_00267EC8);

INCLUDE_ASM("fe/fe3dcharacter", clearJointAngles__13cAIUnknown7C0);
#ifdef SKIP_ASM
// Clears the joints' angles.
void cAIUnknown7C0::clearJointAngles()
{
    MEM_fill(Unknown000, 0, sizeof(Unknown000));
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", func_00267F18);
