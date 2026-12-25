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
cFE3DCharacter::cFE3DCharacter(int rider)
    : Anim(kCharacterAnim_None),
      NextAnim(kCharacterAnim_None),
      ShowBoard(1),
      Rider(static_cast<tFE3DCharacterRider>(rider)),
      LoadHandle(-1),
      Place(-1)
{
    BoardChanged = 0;
    BodyChanged = 0;
    Boarder = new ("cBoarder", 0) cBoarder;
    Boarder->createModelBanks(1);
    Entry = new ("gamechar", 0) tRosterEntry;
    cBdrLoad loader;
    loader.createTextures(Boarder, 0);
    Bright = 0;
    LightBlend = 1.0f;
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
void cFE3DCharacter::applyLooks(int player)
{
    gGameData.setBoard(player, Board);
    gGameData.setOutfit(player, Body);
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", setAnim__14cFE3DCharacterc);
#ifdef SKIP_ASM
void cFE3DCharacter::setAnim(char anim)
{
    NextAnim = anim;
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", resetAnim__14cFE3DCharacter);
#ifdef SKIP_ASM
void cFE3DCharacter::resetAnim()
{
    NextAnim = kCharacterAnim_None;
    Boarder->RiderAnim.reset();
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", fillEntry__14cFE3DCharacter);
#ifdef SKIP_ASM
void cFE3DCharacter::fillEntry()
{
    const tBoardInfo* board = &gBoardInfo[Rider][Board];
    Entry->IsGoofy = static_cast<tEntryValue>(0);
    Entry->BoardKind = board->Kind;
    Entry->BoardTexture = gGameData.getBoardTextureId(Rider, Board);
    Entry->BodyModel = gGameData.getBodyModelId(Rider, 0);
    Entry->SuitTexture = gGameData.getSuitTextureId(Rider, Body);
    Entry->HeadModel = gGameData.getHeadModelId(Rider, 0);
    Entry->HeadTexture = gGameData.getHeadTextureId(Rider, 0);
    const tRiderRecord* rider = &gRiderRecords[Rider];
    Entry->Rider = rider->Rider;
    Entry->Scale = rider->Scale;
    Entry->AnimRider = rider->Rider;
    Entry->Speaker = rider->Speaker;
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
    LoadHandle = cAppMan::TheAppMan->FE3D->BoarderLoader->startLoad(Boarder, 1, flags);
    Anim = kCharacterAnim_None;
    BodyChanged = 0;
    BoardChanged = 0;
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", cancelLoad__14cFE3DCharacter);
#ifdef SKIP_ASM
void cFE3DCharacter::cancelLoad()
{
    Boarder->dropModel(1);
    if (LoadHandle >= 0) {
        cAppMan::TheAppMan->FE3D->BoarderLoader->cancel(LoadHandle);
        LoadHandle = -1;
    }
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", isLoaded__14cFE3DCharacter);
#ifdef SKIP_ASM
int cFE3DCharacter::isLoaded()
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

// Draws the rider unless the box around them is out of view: first with the ambient light's alpha at 0, then with its
// own. The three lights are turned into view space.
void cFE3DCharacter::render(int parentMatrix)
{
    if (Visible && isLoaded()) {
        cFE3D* fe = cAppMan::TheAppMan->FE3D;
        cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
        t4Matrix matrix = *reinterpret_cast<t4Matrix*>(parentMatrix);
        if (Place >= 0) {
            t4Vector axis(0.0f, 0.0f, 1.0f, 0.0f);
            rotate(matrix, axis, Place * (-1.0f / 6.0f) * 3.1415927f - 1.5707964f);
            axis = fe->CharacterOffset;
            matrix.translate(axis);
        }
        t4Matrix body = matrix;
        Boarder->Model.poseBody(&body);
        t4Matrix board = body;
        // A hidden board is moved far away instead of being left out.
        if (ShowBoard == 0) {
            board.translate(t4Vector(0.0f, 1000.0f, 0.0f, 1.0f));
            rotate(board, t4Vector(0.0f, 1.0f, 0.0f, 0.0f), 1.5707964f);
            rotate(board, t4Vector(1.0f, 0.0f, 0.0f, 0.0f), 1.5707964f);
            Boarder->Model.getSkeleton(Boarder->Model.PartSkeletons[1])->clearJointAngles();
        }
        Boarder->Model.poseBoard(&board);
        Boarder->Model.copyBones();
        {
            t4Vector position = body.Rows[3];
            t4Vector min = position;
            t4Vector max;
            min.x() = position.Vector.X - 70.0f;
            min.y() = position.Vector.Y - 70.0f;
            // Only the added negative number matches.
            min.z() = position.Vector.Z + -50.0f;
            min.w() = 1.0f;
            max.x() = position.Vector.X + 70.0f;
            max.y() = position.Vector.Y + 70.0f;
            max.z() = position.Vector.Z + 150.0f;
            max.w() = 1.0f;
            if (graphics->ClipBoxToView(min, max) == GM_CLIPCODE_OUTSIDE) {
                return;
            }
        }
        if (Body == kNumOutfits - 1) { // the last outfit shines
            graphics->SetShinyBoarder(true);
        }
        graphics->PushDrawState();
        graphics->SetPixelTest(GM_DEPTHTEST_GEQUAL, GM_ALPHATEST_NONE, 0.08f);
        graphics->SetDepthMask(0);
        t4Vector directions[3];
        t4Matrix view = graphics->GetView();
        view.transpose();
        tLightMats lights;
        tLightMats full;
        for (int i = 0; i < 3; i++) {
            directions[i] = view * Lights.Directions[i];
        }
        float alpha = Lights.Ambient.A;
        Lights.Ambient.A = 0.0f;
        setLightMats(&lights, reinterpret_cast<t4Vector*>(&Lights.Ambient), &directions[0],
                      reinterpret_cast<t4Vector*>(&Lights.Colors[0]), &directions[1],
                      reinterpret_cast<t4Vector*>(&Lights.Colors[1]), &directions[2],
                      reinterpret_cast<t4Vector*>(&Lights.Colors[2]));
        graphics->SetLightMats(lights);
        graphics->SetDepthMask(0);
        graphics->SetBlendMode(GM_BLEND_KEEP);
        Boarder->Model.drawFullDetail(0);
        graphics->SetDepthMask(1);
        graphics->SetBlendMode(GM_BLEND_ALPHA);
        Lights.Ambient.A = alpha;
        setLightMats(&lights, reinterpret_cast<t4Vector*>(&Lights.Ambient), &directions[0],
                      reinterpret_cast<t4Vector*>(&Lights.Colors[0]), &directions[1],
                      reinterpret_cast<t4Vector*>(&Lights.Colors[1]), &directions[2],
                      reinterpret_cast<t4Vector*>(&Lights.Colors[2]));
        graphics->SetLightMats(lights);
        graphics->SetDepthMask(0);
        Boarder->Model.drawFullDetail(0);
        graphics->SetDepthMask(1);
        graphics->SetPixelTest(GM_DEPTHTEST_GEQUAL, GM_ALPHATEST_GREATER, 0.08f);
        graphics->PopDrawState();
        clearLightMats(&full);
        graphics->SetLightMats(full);
        graphics->SetShinyBoarder(false);
    }
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", update__14cFE3DCharacter);
#ifdef SKIP_ASM
// Loads the outfit and the board that were changed, and starts the next animation.
void cFE3DCharacter::update()
{
    if (BodyChanged || BoardChanged) {
        // A load that still runs is for the old choice.
        if (LoadHandle >= 0) {
            cAppMan::TheAppMan->FE3D->BoarderLoader->cancel(LoadHandle);
            LoadHandle = -1;
        } else {
            tBoarderLoadFlags flags;
            flags.setForNewBoard();
            flags.BoardTexture = BoardChanged;
            flags.SuitTextures = BodyChanged;
            fillEntry();
            Boarder->setEntry(Rider, Entry);
            LoadHandle = cAppMan::TheAppMan->FE3D->BoarderLoader->startLoad(Boarder, 1, flags);
            BoardChanged = 0;
            BodyChanged = 0;
        }
    }
    if (LoadHandle >= 0) {
        cAsyncBdrLoad* loader = cAppMan::TheAppMan->FE3D->BoarderLoader;
        if (loader->isLoaded(LoadHandle)) {
            loader->finishLoad(LoadHandle);
            loader->cancel(LoadHandle);
            LoadHandle = -1;
        }
    }
    if (Boarder->Model.Loaded) {
        // After the pose for a new choice the rider stands and waits.
        if (Boarder->RiderAnim.isCurrentAnimEndFlag(kSEQR_Body) && Anim == kCharacterAnim_Transition) {
            NextAnim = kCharacterAnim_Cycle;
        }
        if (NextAnim != Anim) {
            switch (NextAnim) {
            case kCharacterAnim_Init:
                Boarder->RiderAnim.play(kAID_FEINIT, 0, PLAY_FROM_START);
                break;
            case kCharacterAnim_Transition:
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
            case kCharacterAnim_Cycle:
                Boarder->RiderAnim.play(kAID_FE_CYCLE, 0, PLAY_FROM_START);
                break;
            }
            Anim = NextAnim;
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
void cFE3DCharacter::setBright(int bright)
{
    Bright = bright;
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", updateLights__14cFE3DCharacter);
#ifdef SKIP_ASM
// Descriptive name.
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

// Fades between the plain and the bright lights and works out their directions while that goes on.
void cFE3DCharacter::updateLights()
{
    tFE3DCharacterLights bright;
    tFE3DCharacterLights plain;
    int changed = 0;
    if (Bright) {
        if (LightBlend < 1.0f) {
            LightBlend += 1.0f / 15.0f;
            LightBlend = clampBlend(LightBlend, 0.0f, 1.0f);
            changed = 1;
        }
    } else if (LightBlend > 0.0f) {
        LightBlend -= 1.0f / 15.0f;
        LightBlend = clampBlend(LightBlend, 0.0f, 1.0f);
        changed = 1;
    }
    if (changed) {
        if (LightBlend == 0.0f) {
            getPlainLights(&Lights);
        } else if (LightBlend == 1.0f) {
            getBrightLights(&Lights);
        } else {
            getBrightLights(&bright);
            getPlainLights(&plain);
            blendLights(&Lights, &bright, &plain, LightBlend);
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
    lights->Ambient = tARGB(1.0f, 0.25f, 0.25f, 0.25f);
    lights->Colors[0] = tARGB(0.0f, 1.25f, 1.25f, 1.25f);
    lights->Pitch[0] = 60.0f;
    lights->Yaw[0] = 0.0f;
    lights->Colors[1] = tARGB(0.0f, 1.25f, 1.25f, 1.25f);
    lights->Pitch[1] = 120.0f;
    lights->Yaw[1] = 0.0f;
    lights->Colors[2] = tARGB(0.0f, 0.0f, 0.0f, 0.0f);
    lights->Pitch[2] = 0.0f;
    lights->Yaw[2] = 0.0f;
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", getBrightLights__14cFE3DCharacterP20tFE3DCharacterLights);
#ifdef SKIP_ASM
void cFE3DCharacter::getBrightLights(tFE3DCharacterLights* lights)
{
    lights->Ambient = tARGB(1.0f, 0.1f, 0.1f, 0.1f);
    lights->Colors[0] = tARGB(0.0f, 10.0f, 10.0f, 10.0f);
    lights->Pitch[0] = 75.0f;
    lights->Yaw[0] = 58.0f;
    lights->Colors[1] = tARGB(0.0f, 2.1f, 1.9f, 1.7f);
    lights->Pitch[1] = 345.0f;
    lights->Yaw[1] = 20.0f;
    lights->Colors[2] = tARGB(0.0f, 1.0f, 1.0f, 2.0f);
    lights->Pitch[2] = 285.0f;
    lights->Yaw[2] = -20.0f;
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", blendLights__14cFE3DCharacterP20tFE3DCharacterLightsPC20tFE3DCharacterLightsT2f);
#ifdef SKIP_ASM
// Mixes two sets of lights: amount of a, the rest of b.
void cFE3DCharacter::blendLights(tFE3DCharacterLights* out, const tFE3DCharacterLights* a, const tFE3DCharacterLights* b,
                                 float amount)
{
    out->Ambient.A = a->Ambient.A * amount + b->Ambient.A * (1.0f - amount);
    out->Ambient.R = a->Ambient.R * amount + b->Ambient.R * (1.0f - amount);
    out->Ambient.G = a->Ambient.G * amount + b->Ambient.G * (1.0f - amount);
    out->Ambient.B = a->Ambient.B * amount + b->Ambient.B * (1.0f - amount);
    for (int i = 0; i < 3; i++) {
        out->Pitch[i] = a->Pitch[i] * amount + b->Pitch[i] * (1.0f - amount);
        out->Yaw[i] = a->Yaw[i] * amount + b->Yaw[i] * (1.0f - amount);
        out->Colors[i].A = a->Colors[i].A * amount + b->Colors[i].A * (1.0f - amount);
        out->Colors[i].R = a->Colors[i].R * amount + b->Colors[i].R * (1.0f - amount);
        out->Colors[i].G = a->Colors[i].G * amount + b->Colors[i].G * (1.0f - amount);
        out->Colors[i].B = a->Colors[i].B * amount + b->Colors[i].B * (1.0f - amount);
    }
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", isBodyBlocked__14cFE3DCharacterccc);
#ifdef SKIP_ASM
int cFE3DCharacter::isBodyBlocked(char slot, char otherSlot, char body)
{
    int blocked = 0;
    if ((body == gGameData.getOutfit(otherSlot) && Rider == gGameData.getRiderId(otherSlot))
        || !gGameData.hasOutfit(slot, body)) {
        blocked = 1;
    }
    return blocked;
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", isSameBody__14cFE3DCharacterccc);
#ifdef SKIP_ASM
int cFE3DCharacter::isSameBody(char slot, char otherSlot, char body)
{
    int same = 0;
    if (body == gGameData.getOutfit(otherSlot)) {
        same = Rider == gGameData.getRiderId(otherSlot);
    }
    return same;
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", findFreeBody__14cFE3DCharacterccc);
#ifdef SKIP_ASM
char cFE3DCharacter::findFreeBody(char player, char body, char step)
{
    char freeBody = body;
    char slot = *gGameData.getSlotIdPointer(player);
    if (player > 0) {
        int sameRider = 0;
        for (char i = 0; i < player; i++) {
            if (Rider == gGameData.getRiderId(*gGameData.getSlotIdPointer(i))) {
                sameRider = 1;
            }
        }
        // The first outfit, or the next one in the direction of the step if a player before them has that.
        if (sameRider) {
            freeBody = 0;
            for (char i = 0; i < player; i++) {
                if (isSameBody(slot, *gGameData.getSlotIdPointer(i), 0)) {
                    freeBody = (step + kNumOutfits) % kNumOutfits;
                    break;
                }
            }
        }
    } else if (!gGameData.hasOutfit(slot, body)) {
        freeBody = 0;
    }
    return freeBody;
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", takeLooks__14cFE3DCharacterc);
#ifdef SKIP_ASM
void cFE3DCharacter::takeLooks(char player)
{
    char slot = *gGameData.getSlotIdPointer(player);
    char board = 0;
    char body = 0;
    if (Rider == gGameData.getRiderId(slot)) {
        board = gGameData.getBoard(slot);
        body = gGameData.getOutfit(slot);
    }
    if (!gGameData.hasBoard(slot, board)) {
        board = 0;
    }
    body = findFreeBody(player, gGameData.hasOutfit(slot, body) ? body : 0, 1);
    setBoard(board);
    setOutfit(body);
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", setBoard__14cFE3DCharacterc);
#ifdef SKIP_ASM
void cFE3DCharacter::setBoard(char board)
{
    if (Board != board) {
        Board = board;
        BoardChanged = 1;
    }
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", setOutfit__14cFE3DCharacterc);
#ifdef SKIP_ASM
void cFE3DCharacter::setOutfit(char body)
{
    if (Body != body) {
        Body = body;
        BodyChanged = 1;
    }
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", hasBoard__14cFE3DCharacteric);
#ifdef SKIP_ASM
int cFE3DCharacter::hasBoard(int player, char board)
{
    return gGameData.hasBoard(*gGameData.getSlotIdPointer(player), board);
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", canUseBody__14cFE3DCharacteric);
#ifdef SKIP_ASM
int cFE3DCharacter::canUseBody(int player, char body)
{
    char slot = *gGameData.getSlotIdPointer(player);
    if (player > 0) {
        for (char i = 0; i < player; i++) {
            if (isBodyBlocked(slot, *gGameData.getSlotIdPointer(i), body)) {
                return 0;
            }
        }
    }
    return gGameData.hasOutfit(slot, body);
}
#endif

INCLUDE_ASM("fe/fe3dcharacter", _GLOBAL_$I$__14cFE3DCharacteri);

INCLUDE_ASM("fe/fe3dcharacter", getOutfit__14cFE3DCharacter);

INCLUDE_ASM("fe/fe3dcharacter", getBoard__14cFE3DCharacter);

INCLUDE_ASM("fe/fe3dcharacter", setPlace__14cFE3DCharacteri);

INCLUDE_ASM("fe/fe3dcharacter", getRider__14cFE3DCharacter);

INCLUDE_RODATA("fe/fe3dcharacter", _vt$14cFE3DCharacter);

INCLUDE_ASM("fe/fe3dcharacter", __tf14cFE3DCharacter);

INCLUDE_ASM("fe/fe3dcharacter", func_00267EA0);

INCLUDE_ASM("fe/fe3dcharacter", func_00267EC8);

INCLUDE_ASM("fe/fe3dcharacter", clearJointAngles__16cBoarderSkeleton);

INCLUDE_ASM("fe/fe3dcharacter", func_00267F18);
