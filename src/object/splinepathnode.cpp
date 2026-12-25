// Descriptive file name (the real one isn't known).
#include "common.h"
#ifdef SKIP_ASM
// The match needs the headers in this order.
#include "gamevecdelete.h"
#include "ai/motionstates.h"
#include "bx/appman.h"
#include "ai/boarder.h"
#include "ai/boarderhandler.h"
#include "main/memcard.h"
#include "animation/bdrload.h"
#include "ai/aistatehandler.h"
#include "object/scriptnode.h"
#include "object/splinepathnode.h"
#include "ai/ai.h"
#include "ai/player.h"
#include "math/matrix.h"
#include "realmem.h"
#include "render/graphicsman.h"
#include "object/animobject.h"
#include "ui/overlaycolours.h"
#include "render/lightman.h"

// Descriptive names: four more colours of this file's own. The match needs them in this order.
static tRGB PathMagenta = tRGB(1.0f, 0.0f, 1.0f);
static tRGB PathPurple = tRGB(0.5f, 0.0f, 0.5f);
static tRGB PathBlue = tRGB(0.0f, 0.0f, 1.0f);
static tRGB PathDarkBlue = tRGB(0.0f, 0.0f, 0.5f);
#endif

INCLUDE_ASM("object/splinepathnode", __15cSplinePathNodeiP15tInstanceRecordPC15tSplinePathData);
#ifdef SKIP_ASM
cSplinePathNode::cSplinePathNode(int bucket, tInstanceRecord* inst, const tSplinePathData* data)
    : cBxSortObjNode(bucket, ATYPE_SPLINEPATH)
{
    Instance = inst;
    NumPoses = data->NumPoses;
    EndMode = data->EndMode;
    TurnMode = data->TurnMode;
    HeadingOffset = data->HeadingOffset;
    ShowsPath = data->ShowPath != 0;
    Poses = new ("SplinePathModelPoses", MEMF_POOL) tSplinePathPose[NumPoses];
    Path.init(data->Path);
    IsDone = 0;
    Speed = data->Speed * 100.0f / 60.0f;
    Spacing = Path.getLength() / NumPoses;
    Distance = 0.0f;
    PathColour = tARGB(data->PathAlpha, data->PathRed, data->PathGreen, data->PathBlue);
    for (int i = 0; i < NumPoses; i++) {
        Poses[i].Position = t4Vector(0.0f, 0.0f, 0.0f, 1.0f);
        Poses[i].Rotation = t3Vector(0.0f, 0.0f, 0.0f);
    }
    BoxMin = t4Vector(Instance->m_fvMin, 1.0f) - Instance->m_fmTransform.getOffset();
    BoxMax = t4Vector(Instance->m_fvMax, 1.0f) - Instance->m_fmTransform.getOffset();
    // The box becomes a cube, so that it holds the instance whichever way that is turned.
    float low = BoxMin.Vector.X;
    if (BoxMin.Vector.Y < low) {
        low = BoxMin.Vector.Y;
    }
    if (BoxMin.Vector.Z < low) {
        low = BoxMin.Vector.Z;
    }
    BoxMin.Vector.X = low;
    BoxMin.Vector.Y = low;
    BoxMin.Vector.Z = low;
    float high = BoxMax.Vector.X;
    if (high < BoxMax.Vector.Y) {
        high = BoxMax.Vector.Y;
    }
    if (high < BoxMax.Vector.Z) {
        high = BoxMax.Vector.Z;
    }
    BoxMax.Vector.X = high;
    BoxMax.Vector.Y = high;
    BoxMax.Vector.Z = high;
    // Copies can't be hit, only a single object can.
    if (NumPoses == 1 && Instance->m_pActiveNode && (Instance->m_iFlags & INST_SOLID)) {
        Instance->m_pActiveNode->makeBounds();
    }
    Instance->m_iFlags &= ~(INST_DRAWN_BY_COURSE | INST_DRAWN_BY_NODE);
}
#endif

INCLUDE_ASM("object/splinepathnode", __15cSplinePathNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cSplinePathNode::cSplinePathNode(int bucket, cBxReplayFrame* frame)
    : cBxSortObjNode(bucket, frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cSplinePathNodeState*>(this)), sizeof(cSplinePathNodeState));
    Instance = reinterpret_cast<tInstanceRecord*>(readReplayInstance(frame, frame));
    BoxMin = t4Vector(Instance->m_fvMin, 1.0f) - Instance->m_fmTransform.getOffset();
    BoxMax = t4Vector(Instance->m_fvMax, 1.0f) - Instance->m_fmTransform.getOffset();
    Poses = new ("SplinePathModelPoses", MEMF_POOL) tSplinePathPose[NumPoses];
    frame->read(reinterpret_cast<char*>(Poses), NumPoses * sizeof(tSplinePathPose));
    Path.readFromReplayFrame(frame);
}
#endif

INCLUDE_ASM("object/splinepathnode", _$_15cSplinePathNode);
#ifdef SKIP_ASM
cSplinePathNode::~cSplinePathNode()
{
    delete[] Poses;
}
#endif

INCLUDE_ASM("object/splinepathnode", update__15cSplinePathNode);
#ifdef SKIP_ASM
void cSplinePathNode::update()
{
    if (IsDone) {
        return;
    }
    if (!Instance->m_pActiveNode || (Instance->m_iFlags & INST_STOPPED)) {
        delete this;
        return;
    }
    t4Vector direction(0.0f, 0.0f, 0.0f, 0.0f);
    updatePoses(&direction);
    Distance += Speed;
    if (Distance < 0.0f) {
        Distance = 0.0f;
        if (EndMode == kSplinePathEnd_TurnBack) {
            Speed = -Speed;
        }
    }
    if (Distance >= Path.getLength()) {
        if (EndMode == kSplinePathEnd_Done) {
            IsDone = 1;
        } else if (EndMode == kSplinePathEnd_Stop) {
            Speed = 0.0f;
        } else if (EndMode == kSplinePathEnd_TurnBack) {
            Speed = -Speed;
        } else {
            Distance -= Path.getLength();
        }
    } else if ((Instance->m_iFlags & INST_SOLID) && EndMode == kSplinePathEnd_Stop) {
        updateSpeed(&direction); // it keeps ahead of the leading player
    }
    if (NumPoses == 1 && Instance->m_pActiveNode && (Instance->m_iFlags & INST_SOLID)) {
        Instance->m_pActiveNode->setPosition(Poses[0].Position, Poses[0].Rotation);
    }
}
#endif

INCLUDE_ASM("object/splinepathnode", updatePoses__15cSplinePathNodeP8t4Vector);
#ifdef SKIP_ASM
void cSplinePathNode::updatePoses(t4Vector* direction)
{
    float distance = Distance;

    for (int i = 0; i < NumPoses; i++) {
        updatePose(i, direction, distance);
        distance += Spacing;
        if (distance >= Path.getLength()) {
            distance -= Path.getLength();
        }
    }
}
#endif

INCLUDE_ASM("object/splinepathnode", updatePose__15cSplinePathNodeiP8t4Vectorf);
#ifdef SKIP_ASM
void cSplinePathNode::updatePose(int index, t4Vector* direction, float distance)
{
    float pitch = 0.0f;
    float roll = 0.0f; // stays 0; the match needs it in the pitch below

    Path.getPos(&Poses[index].Position, direction, distance);
    float heading = HeadingOffset + EA::Math::kPi / 2.0f;
    if (EndMode == kSplinePathEnd_TurnBack && Speed < 0.0f) {
        heading += EA::Math::kPi;
    }
    if (TurnMode != kSplinePathTurn_Pitch && TurnMode != kSplinePathTurn_None) {
        heading -= EA::Math::fATan2(direction->Vector.Y, direction->Vector.X);
    }
    if (TurnMode != kSplinePathTurn_Heading && TurnMode != kSplinePathTurn_None) {
        if (Speed < 0.0f) {
            pitch = roll + direction->Vector.Z;
        } else {
            pitch = roll - direction->Vector.Z;
        }
    }
    Poses[index].Rotation = t3Vector(pitch, roll, heading);
}
#endif

INCLUDE_ASM("object/splinepathnode", updateSpeed__15cSplinePathNodeP8t4Vector);
#ifdef SKIP_ASM
void cSplinePathNode::updateSpeed(t4Vector* direction)
{
    cPlayer* leader = cAppMan::TheAppMan->Game->AI->Players[0];
    for (int i = 1; i < cAppMan::TheAppMan->getGame()->AI->NumberOfPlayersAllocated; i++) {
        cPlayer* player = cAppMan::TheAppMan->Game->AI->Players[i];
        if (player->RaceRanking < leader->RaceRanking) {
            leader = player;
        }
    }
    float distance = Poses[0].Position * *direction;
    float target = static_cast<const t4Vector&>(leader->Position) * *direction + 6000.0f; // 60 m on
    Speed = (distance - target) / -10.0f;
}
#endif

#ifdef SKIP_ASM
// Descriptive name: turns a matrix by an angle about an axis.
static inline void rotateMatrix(t4Matrix& matrix, const t4Vector& axis, float angle)
{
    t4Matrix rotation;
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
    rotation.Rows[0].Vector.X = tx * axis.Vector.X + c;
    rotation.Rows[1].Vector.X = tx * axis.Vector.Y + sz;
    rotation.Rows[2].Vector.X = tx * axis.Vector.Z - sy;
    rotation.Rows[3].Vector.X = 0.0f;
    rotation.Rows[0].Vector.Y = ty * axis.Vector.X - sz;
    rotation.Rows[1].Vector.Y = ty * axis.Vector.Y + c;
    rotation.Rows[2].Vector.Y = ty * axis.Vector.Z + sx;
    rotation.Rows[3].Vector.Y = 0.0f;
    rotation.Rows[0].Vector.Z = tz * axis.Vector.X + sy;
    rotation.Rows[1].Vector.Z = tz * axis.Vector.Y - sx;
    rotation.Rows[2].Vector.Z = tz * axis.Vector.Z + c;
    rotation.Rows[3].Vector.Z = 0.0f;
    rotation.Rows[0].Vector.W = 0.0f;
    rotation.Rows[1].Vector.W = 0.0f;
    rotation.Rows[2].Vector.W = 0.0f;
    rotation.Rows[3].Vector.W = 1.0f;
    matrix *= rotation;
}
#endif

INCLUDE_ASM("object/splinepathnode", render__15cSplinePathNode);
#ifdef SKIP_ASM
// Draws the instance's model at each position that is in view.
void cSplinePathNode::render()
{
    if (ShowsPath) {
        Path.draw(&PathColour);
    }
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    tModelRecord* model = Instance->m_Model;
    for (int i = 0; i < NumPoses; i++) {
        t4Vector min = BoxMin + Poses[i].Position;
        t4Vector max = BoxMax + Poses[i].Position;
        if (graphics->ClipBoxToView(min, max) != GM_CLIPCODE_OUTSIDE) {
            t4Matrix transform = t4Matrix::Identity;
            rotateMatrix(transform, t4Vector(0.0f, 0.0f, 1.0f, 0.0f), Poses[i].Rotation.Vector.Z);
            rotateMatrix(transform, t4Vector(0.0f, 1.0f, 0.0f, 0.0f), Poses[i].Rotation.Vector.Y);
            rotateMatrix(transform, t4Vector(1.0f, 0.0f, 0.0f, 0.0f), Poses[i].Rotation.Vector.X);
            transform.Rows[3].Quad = Poses[i].Position.Quad;
            if (Instance->m_pActiveNode && Instance->m_pActiveNode->isAnimObject()) {
                getAnimObjectNode(*Instance->m_pActiveNode).drawInstance(&transform, 0);
            } else {
                tLightMats lights;
                clearLightMats(&lights);
                graphics->RenderModel(model, Instance->m_MaterialBlock, transform, lights.getMatrices(), 0, 0);
            }
        }
    }
}
#endif

INCLUDE_ASM("object/splinepathnode", writeToReplayFrame__15cSplinePathNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cSplinePathNode::writeToReplayFrame(cBxReplayFrame* frame)
{
    cBxSortObjNode::writeToReplayFrame(frame);
    cSplinePathNodeState* state = this;
    state->StateSize = sizeof(cSplinePathNodeState);
    state->StateMarker = kStateMarker_SplinePathNode;
    frame->write(reinterpret_cast<const char*>(state), sizeof(cSplinePathNodeState));
    writeReplayInstance(frame, Instance, frame);
    frame->write(reinterpret_cast<const char*>(Poses), NumPoses * sizeof(tSplinePathPose));
    Path.writeToReplayFrame(frame);
}
#endif

INCLUDE_ASM("object/splinepathnode", _GLOBAL_$I$__15cSplinePathNodeiP15tInstanceRecordPC15tSplinePathData);

INCLUDE_ASM("object/splinepathnode", setColour__15cSplinePathNodeRC4tRGB);

INCLUDE_ASM("object/splinepathnode", setSpeed__15cSplinePathNodef);

INCLUDE_RODATA("object/splinepathnode", D_0039A6F0);

INCLUDE_RODATA("object/splinepathnode", D_0039A6F8);

INCLUDE_RODATA("object/splinepathnode", _vt$15cSplinePathNode);

INCLUDE_ASM("object/splinepathnode", __tf15cSplinePathNode);

INCLUDE_ASM("object/splinepathnode", _$_13cSplineCursor);

INCLUDE_ASM("object/splinepathnode", func_001FB3E8);

INCLUDE_ASM("object/splinepathnode", func_001FB428);

INCLUDE_RODATA("object/splinepathnode", D_0039A798);

INCLUDE_ASM("object/splinepathnode", __tf20cSplinePathNodeState);
