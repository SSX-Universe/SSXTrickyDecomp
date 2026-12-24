// Descriptive file name (the real one isn't known).
#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#include "bx/appman.h"
#include "ai/boarder.h"
#include "animation/bdrload.h"
#include "fe/fe3dscene.h"
#include "fe/fe3dcharacter.h"
#endif
#include "ai/boardermodel.h"
#include "realmem.h"
#include "main/gamedata.h"
#include "main/loadmodules.h"
#include "ui/overlayman_callees.h"
#include "render/lightman.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "ui/overlaydefaults.h"
#endif

INCLUDE_ASM("fe/fe3dcharacter", __14cFE3DCharacteri);
#ifdef SKIP_ASM
cFE3DCharacter::cFE3DCharacter(int value)
    : Unknown0A0(3), Unknown0A1(3), Unknown0A4(1), Rider(static_cast<tFE3DCharacterRider>(value)), Unknown0B4(-1),
        Unknown0B8(-1)
{
    Unknown15C = 0;
    Unknown160 = 0;
    Boarder = new ("cBoarder", 0) cBoarder;
    Boarder->func_00116A88(1);
    Entry = new ("gamechar", 0) tRosterEntry;
    cBdrLoad loader;
    loader.createTextures(Boarder, 0);
    Unknown154 = 0;
    Unknown150 = 1.0f;
    updateLights();
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", _$_14cFE3DCharacter);
#ifdef SKIP_ASM
cFE3DCharacter::~cFE3DCharacter()
{
    if (Boarder) {
        delete Boarder;
        Boarder = 0;
    }
    if (Entry) {
        delete Entry;
        Entry = 0;
    }
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", applyLooks__14cFE3DCharacteri);
#ifdef SKIP_ASM
void cFE3DCharacter::applyLooks(int value)
{
    gGameData.setBoard(value, Board);
    gGameData.setBody(value, Body);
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
    Boarder->RiderAnim.reset();
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", fillEntry__14cFE3DCharacter);
#ifdef SKIP_ASM
// Fills in what the boarder is loaded with from the rider and the looks.
void cFE3DCharacter::fillEntry()
{
    const tBoardInfo* board = &gBoardInfo[Rider][Board];
    Entry->IsGoofy = static_cast<tEntryValue>(0);
    Entry->BoardKind = board->Unknown08;
    Entry->Unknown48 = gGameData.getBoardTextureId(Rider, Board);
    Entry->Unknown50 = gGameData.getBodyModelId(Rider, 0);
    Entry->Unknown4C = gGameData.getSuitTextureId(Rider, Body);
    Entry->Unknown58 = gGameData.getHeadModelId(Rider, 0);
    Entry->Unknown54 = gGameData.getHeadTextureId(Rider, 0);
    const tRiderRecord* rider = &gRiderRecords[Rider];
    Entry->Rider = rider->Unknown00;
    Entry->Scale = rider->Unknown24;
    Entry->Unknown3C = rider->Unknown00;
    Entry->Speaker = rider->Unknown34;
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", startLoad__14cFE3DCharacter);
#ifdef SKIP_ASM
void cFE3DCharacter::startLoad()
{
    fillEntry();
    tBoarderLoadFlags flags;
    flags.setForFrontEnd();
    Boarder->setEntry(Rider, Entry);
    Unknown0B4 = cAppMan::TheAppMan->FE3D->Unknown18->startLoad(Boarder, 1, flags);
    Unknown0A0 = 3;
    Unknown160 = 0;
    Unknown15C = 0;
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", cancelLoad__14cFE3DCharacter);
#ifdef SKIP_ASM
void cFE3DCharacter::cancelLoad()
{
    Boarder->func_00116A18(1);
    if (Unknown0B4 >= 0) {
        cAppMan::TheAppMan->FE3D->Unknown18->cancel(Unknown0B4);
        Unknown0B4 = -1;
    }
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", func_002663E8__14cFE3DCharacter);
#ifdef SKIP_ASM
int cFE3DCharacter::func_002663E8()
{
    return Boarder->Model.Loaded;
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", render__14cFE3DCharacteri);
#ifdef SKIP_ASM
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
void cFE3DCharacter::render(int value)
{
    if (Visible && func_002663E8()) {
        cFE3D* fe = cAppMan::TheAppMan->FE3D; // read before the calls
        cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
        t4Matrix matrix = *reinterpret_cast<t4Matrix*>(value);
        if (Unknown0B8 >= 0) {
            t4Vector axis(0.0f, 0.0f, 1.0f, 0.0f);
            rotate(matrix, axis, Unknown0B8 * (-1.0f / 6.0f) * 3.1415927f - 1.5707964f);
            axis = fe->Unknown60;
            matrix.translate(axis);
        }
        t4Matrix copy = matrix;
        Boarder->Model.poseBody(&copy);
        t4Matrix shadow = copy;
        if (Unknown0A4 == 0) {
            shadow.translate(t4Vector(0.0f, 1000.0f, 0.0f, 1.0f));
            rotate(shadow, t4Vector(0.0f, 1.0f, 0.0f, 0.0f), 1.5707964f);
            rotate(shadow, t4Vector(1.0f, 0.0f, 0.0f, 0.0f), 1.5707964f);
            Boarder->Model.getSkeleton(Boarder->Model.PartSkeletons[1])->clearJointAngles();
        }
        Boarder->Model.poseBoard(&shadow);
        Boarder->Model.copyBones();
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
        if (Body == 6) {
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
        setLightMats(&lights, reinterpret_cast<t4Vector*>(&Lights.Ambient), &directions[0],
                      reinterpret_cast<t4Vector*>(&Lights.Colors[0]), &directions[1],
                      reinterpret_cast<t4Vector*>(&Lights.Colors[1]), &directions[2],
                      reinterpret_cast<t4Vector*>(&Lights.Colors[2]));
        graphics->SetLightMats(lights);
        graphics->SetDepthMask(0);
        graphics->SetBlendMode(1);
        Boarder->Model.drawFullDetail(0);
        graphics->SetDepthMask(1);
        graphics->SetBlendMode(3);
        Lights.Ambient.X = red;
        setLightMats(&lights, reinterpret_cast<t4Vector*>(&Lights.Ambient), &directions[0],
                      reinterpret_cast<t4Vector*>(&Lights.Colors[0]), &directions[1],
                      reinterpret_cast<t4Vector*>(&Lights.Colors[1]), &directions[2],
                      reinterpret_cast<t4Vector*>(&Lights.Colors[2]));
        graphics->SetLightMats(lights);
        graphics->SetDepthMask(0);
        Boarder->Model.drawFullDetail(0);
        graphics->SetDepthMask(1);
        graphics->SetPixelTest(1, 2, 0.08f);
        graphics->PopDrawState();
        clearLightMats(&full);
        graphics->SetLightMats(full);
        graphics->SetShinyBoarder(false);
    }
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", update__14cFE3DCharacter);
#ifdef SKIP_ASM
void cFE3DCharacter::update()
{
    if (Unknown160 || Unknown15C) {
        if (Unknown0B4 >= 0) {
            cAppMan::TheAppMan->FE3D->Unknown18->cancel(Unknown0B4);
            Unknown0B4 = -1;
        } else {
            tBoarderLoadFlags flags;
            flags.func_00201AD8();
            flags.Unknown10 = Unknown15C;
            flags.Unknown11 = Unknown160;
            fillEntry();
            Boarder->setEntry(Rider, Entry);
            Unknown0B4 = cAppMan::TheAppMan->FE3D->Unknown18->startLoad(Boarder, 1, flags);
            Unknown15C = 0;
            Unknown160 = 0;
        }
    }
    if (Unknown0B4 >= 0) {
        cAsyncBdrLoad* loader = cAppMan::TheAppMan->FE3D->Unknown18;
        if (loader->isLoaded(Unknown0B4)) {
            loader->finishLoad(Unknown0B4);
            loader->cancel(Unknown0B4);
            Unknown0B4 = -1;
        }
    }
    if (Boarder->Model.Loaded) {
        if (Boarder->RiderAnim.isCurrentAnimEndFlag(kSEQR_Body) && Unknown0A0 == 1) {
            Unknown0A1 = 2;
        }
        if (Unknown0A1 != Unknown0A0) {
            switch (Unknown0A1) {
            case 0:
                Boarder->RiderAnim.play(kAID_FEINIT, 0, PLAY_FROM_START);
                break;
            case 1:
                switch (cAppMan::TheAppMan->FE3D->getNextAnimVariant()) {
                case 0:
                    Boarder->RiderAnim.play(kAID_FE_TRANS1, 0, PLAY_FROM_START);
                    break;
                case 1:
                    Boarder->RiderAnim.play(kAID_FE_TRANS2, 0, PLAY_FROM_START);
                    break;
                case 2:
                    Boarder->RiderAnim.play(kAID_FE_TRANS3, 0, PLAY_FROM_START);
                    break;
                default:
                    Boarder->RiderAnim.play(kAID_FE_TRANS4, 0, PLAY_FROM_START);
                    break;
                }
                break;
            case 2:
                Boarder->RiderAnim.play(kAID_FE_CYCLE, 0, PLAY_FROM_START);
                break;
            }
            Unknown0A0 = Unknown0A1;
        }
        Boarder->RiderAnim.updateAnimation(1.0f);
        Boarder->RiderAnim.expireAnimation();
    }
    updateLights();
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", createTextures__14cFE3DCharacter);
#ifdef SKIP_ASM
void cFE3DCharacter::createTextures()
{
    cBdrLoad loader;
    loader.createTextures(Boarder, 0);
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", setBright__14cFE3DCharacteri);
#ifdef SKIP_ASM
void cFE3DCharacter::setBright(int value)
{
    Unknown154 = value;
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", updateLights__14cFE3DCharacter);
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
void cFE3DCharacter::updateLights()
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
            getPlainLights(&Lights);
        } else if (Unknown150 == 1.0f) {
            getBrightLights(&Lights);
        } else {
            getBrightLights(&bright);
            getPlainLights(&plain);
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

INCLUDE_ASM("fe/fe3dcharacter", getPlainLights__14cFE3DCharacterP20tFE3DCharacterLights);
#ifdef SKIP_ASM
void cFE3DCharacter::getPlainLights(tFE3DCharacterLights* lights)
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

INCLUDE_ASM("fe/fe3dcharacter", getBrightLights__14cFE3DCharacterP20tFE3DCharacterLights);
#ifdef SKIP_ASM
void cFE3DCharacter::getBrightLights(tFE3DCharacterLights* lights)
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
void cFE3DCharacter::blendLights(tFE3DCharacterLights* out, const tFE3DCharacterLights* a, const tFE3DCharacterLights* b,
                                 float amount)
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

INCLUDE_ASM("fe/fe3dcharacter", isBodyBlocked__14cFE3DCharacterccc);
#ifdef SKIP_ASM
int cFE3DCharacter::isBodyBlocked(char first, char id, char bit)
{
    int result = 0;
    if ((bit == gGameData.getBody(id) && Rider == gGameData.getRiderId(id)) || !gGameData.hasBody(first, bit)) {
        result = 1;
    }
    return result;
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", isSameBody__14cFE3DCharacterccc);
#ifdef SKIP_ASM
int cFE3DCharacter::isSameBody(char first, char id, char bit)
{
    int result = 0;
    if (bit == gGameData.getBody(id)) {
        result = Rider == gGameData.getRiderId(id);
    }
    return result;
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", findFreeBody__14cFE3DCharacterccc);
#ifdef SKIP_ASM
char cFE3DCharacter::findFreeBody(char player, char bit, char step)
{
    char result = bit;
    char first = *gGameData.getSlotIdPointer(player);
    if (player > 0) {
        int taken = 0;
        for (char i = 0; i < player; i++) {
            if (Rider == gGameData.getRiderId(*gGameData.getSlotIdPointer(i))) {
                taken = 1;
            }
        }
        if (taken) {
            result = 0;
            for (char j = 0; j < player; j++) {
                if (isSameBody(first, *gGameData.getSlotIdPointer(j), 0)) {
                    result = (step + 7) % 7;
                    break;
                }
            }
        }
    } else if (!gGameData.hasBody(first, bit)) {
        result = 0;
    }
    return result;
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", takeLooks__14cFE3DCharacterc);
#ifdef SKIP_ASM
void cFE3DCharacter::takeLooks(char value)
{
    char id = *gGameData.getSlotIdPointer(value);
    char first = 0;
    char second = 0;
    if (Rider == gGameData.getRiderId(id)) {
        first = gGameData.getBoard(id);
        second = gGameData.getBody(id);
    }
    if (!gGameData.hasBoard(id, first)) {
        first = 0;
    }
    second = findFreeBody(value, gGameData.hasBody(id, second) ? second : 0, 1);
    setBoard(first);
    setBody(second);
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", setBoard__14cFE3DCharacterc);
#ifdef SKIP_ASM
void cFE3DCharacter::setBoard(char value)
{
    if (Board != value) {
        Board = value;
        Unknown15C = 1;
    }
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", setBody__14cFE3DCharacterc);
#ifdef SKIP_ASM
void cFE3DCharacter::setBody(char value)
{
    if (Body != value) {
        Body = value;
        Unknown160 = 1;
    }
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", hasBoard__14cFE3DCharacteric);
#ifdef SKIP_ASM
int cFE3DCharacter::hasBoard(int player, char bit)
{
    return gGameData.hasBoard(*gGameData.getSlotIdPointer(player), bit);
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", canUseBody__14cFE3DCharacteric);
#ifdef SKIP_ASM
int cFE3DCharacter::canUseBody(int player, char bit)
{
    char first = *gGameData.getSlotIdPointer(player);
    if (player > 0) {
        for (char i = 0; i < player; i++) {
            if (isBodyBlocked(first, *gGameData.getSlotIdPointer(i), bit)) {
                return 0;
            }
        }
    }
    return gGameData.hasBody(first, bit);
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

INCLUDE_ASM("fe/fe3dcharacter", clearJointAngles__16cBoarderSkeleton);

INCLUDE_ASM("fe/fe3dcharacter", func_00267F18);
