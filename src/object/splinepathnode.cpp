// Descriptive file name (the real one isn't known).
#include "common.h"
#ifdef SKIP_ASM
#include "gamevecdelete.h"
#endif
#ifdef SKIP_ASM
#include "ai/ai.h" // before the node's header: retail's name strings have the node after the rider's classes
#include "object/splinepathnode.h"
#include "ai/player.h"
#include "math/matrix.h"
#include "realmem.h"
#include "render/ps2graphicsman.h"
#include "_Unknown/tu_00198810.h"
#include "ui/overlaycolours.h"

// Four more colours of this file's own, and the order retail's initialiser sets them up in. Descriptive names.
static tRGB PathMagenta = tRGB(1.0f, 0.0f, 1.0f);
static tRGB PathPurple = tRGB(0.5f, 0.0f, 0.5f);
static tRGB PathBlue = tRGB(0.0f, 0.0f, 1.0f);
static tRGB PathDarkBlue = tRGB(0.0f, 0.0f, 0.5f);

void func_00250C10(float angle, float* sine, float* cosine); // the sine and cosine of an angle
void func_001CE278(tLightMats* mats);
cAnimObjectNode& func_0017D1C8(cControllerNode& node); // the node a controller is part of
#endif

INCLUDE_ASM("object/splinepathnode", __15cSplinePathNodeiP15tInstanceRecordPC15tSplinePathData);
#ifdef SKIP_ASM
cSplinePathNode::cSplinePathNode(int bucket, tInstanceRecord* inst, const tSplinePathData* data)
    : cBxSortObjNode(bucket, 0x3EA)
{
    Instance = inst;
    NumPoses = data->NumPoses;
    Unknown34 = data->Unknown10;
    Unknown38 = data->Unknown14;
    Unknown44 = data->Unknown20;
    Unknown3C = data->Unknown24 != 0;
    Poses = new ("SplinePathModelPoses", 0x40000000) tSplinePathPose[NumPoses];
    Path.func_002514C0(data->Path);
    Unknown40 = 0;
    Speed = data->Speed * 100.0f / 60.0f;
    Spacing = Path.getLength() / NumPoses;
    Distance = 0.0f;
    Unknown54 = tUnknown1FA108(data->Unknown28, data->Unknown2C, data->Unknown30, data->Unknown34);
    for (int i = 0; i < NumPoses; i++) {
        Poses[i].Position = t4Vector(0.0f, 0.0f, 0.0f, 1.0f);
        Poses[i].Rotation = t3Vector(0.0f, 0.0f, 0.0f);
    }
    Unknown80 = t4Vector(static_cast<const t3Vector&>(Instance->m_fvMin), 1.0f) - reinterpret_cast<const t4Matrix*>(Instance)->getOffset();
    Unknown90 = t4Vector(static_cast<const t3Vector&>(Instance->m_fvMax), 1.0f) - reinterpret_cast<const t4Matrix*>(Instance)->getOffset();
    float low = Unknown80.Vector.X;
    if (Unknown80.Vector.Y < low) {
        low = Unknown80.Vector.Y;
    }
    if (Unknown80.Vector.Z < low) {
        low = Unknown80.Vector.Z;
    }
    Unknown80.Vector.X = low;
    Unknown80.Vector.Y = low;
    Unknown80.Vector.Z = low;
    float high = Unknown90.Vector.X;
    if (high < Unknown90.Vector.Y) {
        high = Unknown90.Vector.Y;
    }
    if (high < Unknown90.Vector.Z) {
        high = Unknown90.Vector.Z;
    }
    Unknown90.Vector.X = high;
    Unknown90.Vector.Y = high;
    Unknown90.Vector.Z = high;
    if (NumPoses == 1 && Instance->m_pActiveNode && (Instance->m_iFlags & 0x80)) {
        Instance->m_pActiveNode->func_0013B760();
    }
    Instance->m_iFlags &= ~6u;
}
#endif

INCLUDE_ASM("object/splinepathnode", __15cSplinePathNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cSplinePathNode::cSplinePathNode(int bucket, cBxReplayFrame* data)
    : cBxSortObjNode(bucket, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cSplinePathNodeState*>(this)), sizeof(cSplinePathNodeState));
    Instance = reinterpret_cast<tInstanceRecord*>(func_00192DF0(data, data));
    Unknown80 = t4Vector(static_cast<const t3Vector&>(Instance->m_fvMin), 1.0f) - reinterpret_cast<const t4Matrix*>(Instance)->getOffset();
    Unknown90 = t4Vector(static_cast<const t3Vector&>(Instance->m_fvMax), 1.0f) - reinterpret_cast<const t4Matrix*>(Instance)->getOffset();
    Poses = new ("SplinePathModelPoses", 0x40000000) tSplinePathPose[NumPoses];
    data->read(reinterpret_cast<char*>(Poses), NumPoses * sizeof(tSplinePathPose));
    Path.func_00251A28(data);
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
    if (Unknown40) {
        return;
    }
    if (!Instance->m_pActiveNode || (Instance->m_iFlags & 0x800)) {
        delete this;
        return;
    }
    t4Vector direction(0.0f, 0.0f, 0.0f, 0.0f);
    func_001FA838(&direction);
    Distance += Speed;
    if (Distance < 0.0f) {
        Distance = 0.0f;
        if (Unknown34 == 2) {
            Speed = -Speed;
        }
    }
    if (Distance >= Path.getLength()) {
        if (Unknown34 == 0) {
            Unknown40 = 1;
        } else if (Unknown34 == 3) {
            Speed = 0.0f;
        } else if (Unknown34 == 2) {
            Speed = -Speed;
        } else {
            Distance -= Path.getLength();
        }
    } else if ((Instance->m_iFlags & 0x80) && Unknown34 == 3) {
        func_001FAAD0(&direction);
    }
    if (NumPoses == 1 && Instance->m_pActiveNode && (Instance->m_iFlags & 0x80)) {
        Instance->m_pActiveNode->func_0013B758(Poses[0].Position, Poses[0].Rotation);
    }
}
#endif

INCLUDE_ASM("object/splinepathnode", func_001FA838__15cSplinePathNodeP8t4Vector);
#ifdef SKIP_ASM
void cSplinePathNode::func_001FA838(t4Vector* direction)
{
    float distance = Distance;

    for (int i = 0; i < NumPoses; i++) {
        func_001FA8D8(i, direction, distance);
        distance += Spacing;
        if (distance >= Path.getLength()) {
            distance -= Path.getLength();
        }
    }
}
#endif

INCLUDE_ASM("object/splinepathnode", func_001FA8D8__15cSplinePathNodeiP8t4Vectorf);
#ifdef SKIP_ASM
void cSplinePathNode::func_001FA8D8(int index, t4Vector* direction, float distance)
{
    float pitch = 0.0f;
    float roll = 0.0f; // stays 0; retail works the pitch out from this second variable, not from pitch itself

    Path.func_002515C8(&Poses[index].Position, direction, distance);
    float heading = Unknown44 + EA::Math::kPi / 2.0f;
    if (Unknown34 == 2 && Speed < 0.0f) {
        heading += EA::Math::kPi;
    }
    if (Unknown38 != 2 && Unknown38 != 3) {
        heading -= EA::Math::fATan2(direction->Vector.Y, direction->Vector.X);
    }
    if (Unknown38 != 1 && Unknown38 != 3) {
        if (Speed < 0.0f) {
            pitch = roll + direction->Vector.Z;
        } else {
            pitch = roll - direction->Vector.Z;
        }
    }
    Poses[index].Rotation = t3Vector(pitch, roll, heading);
}
#endif

INCLUDE_ASM("object/splinepathnode", func_001FAAD0__15cSplinePathNodeP8t4Vector);
#ifdef SKIP_ASM
void cSplinePathNode::func_001FAAD0(t4Vector* direction)
{
    cPlayer* last = D_00337C58->Unknown730->Unknown1C->Unknown8C[0];
    for (int i = 1; i < D_00337C58->Unknown730->Unknown1C->getNumPlayers(); i++) {
        cPlayer* player = D_00337C58->Unknown730->Unknown1C->Unknown8C[i];
        if (player->Unknown110 < last->Unknown110) {
            last = player;
        }
    }
    float distance = Poses[0].Position * *direction;
    float target = static_cast<const t4Vector&>(last->Unknown140) * *direction + 6000.0f;
    Speed = (distance - target) / -10.0f;
}
#endif

#ifdef SKIP_ASM
// Turns matrix by angle about axis (SSX 3's t4Matrix::rotate).
static inline void rotateMatrix(t4Matrix& matrix, const t4Vector& axis, float angle)
{
    t4Matrix rotation;
    float s;
    float c;
    func_00250C10(angle, &s, &c);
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

INCLUDE_ASM("object/splinepathnode", func_0017DF00__15cSplinePathNode);
#ifdef SKIP_ASM
// Draws the instance's model at each position that is in view.
void cSplinePathNode::func_0017DF00()
{
    if (Unknown3C) {
        Path.func_00251748(&Unknown54);
    }
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    tModelRecord* model = Instance->m_Model;
    for (int i = 0; i < NumPoses; i++) {
        t4Vector min = Unknown80 + Poses[i].Position;
        t4Vector max = Unknown90 + Poses[i].Position;
        if (graphics->func_001E1B10(min, max) != 1) {
            t4Matrix transform = t4Matrix::Identity;
            rotateMatrix(transform, t4Vector(0.0f, 0.0f, 1.0f, 0.0f), Poses[i].Rotation.Vector.Z);
            rotateMatrix(transform, t4Vector(0.0f, 1.0f, 0.0f, 0.0f), Poses[i].Rotation.Vector.Y);
            rotateMatrix(transform, t4Vector(1.0f, 0.0f, 0.0f, 0.0f), Poses[i].Rotation.Vector.X);
            transform.Rows[3].Quad = Poses[i].Position.Quad;
            if (Instance->m_pActiveNode && Instance->m_pActiveNode->func_0017DD78()) {
                func_0017D1C8(*Instance->m_pActiveNode).func_00199320(&transform, 0);
            } else {
                tLightMats lights;
                func_001CE278(&lights);
                graphics->RenderModel(model, Instance->m_MaterialBlock, transform, &lights.Matrix0, 0, 0);
            }
        }
    }
}
#endif

INCLUDE_ASM("object/splinepathnode", writeToReplayFrame__15cSplinePathNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cSplinePathNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cBxSortObjNode::writeToReplayFrame(data);
    cSplinePathNodeState* state = this;
    state->StateSize = sizeof(cSplinePathNodeState);
    state->StateMarker = 0xDEADBF1C;
    data->write(reinterpret_cast<const char*>(state), sizeof(cSplinePathNodeState));
    func_00192F30(data, reinterpret_cast<cAIUnknownRefItem*>(Instance), data);
    data->write(reinterpret_cast<const char*>(Poses), NumPoses * sizeof(tSplinePathPose));
    Path.func_002519B0(data);
}
#endif

INCLUDE_ASM("object/splinepathnode", _GLOBAL_$I$__15cSplinePathNodeiP15tInstanceRecordPC15tSplinePathData);

INCLUDE_ASM("object/splinepathnode", func_001FB300__15cSplinePathNodeRC4tRGB);
#ifdef SKIP_ASM
void cSplinePathNode::func_001FB300(const tRGB& colour)
{
    Unknown54 = tUnknown1FA108(1.0f, colour.R, colour.G, colour.B);
}
#endif

INCLUDE_ASM("object/splinepathnode", func_001FB350__15cSplinePathNodef);
#ifdef SKIP_ASM
void cSplinePathNode::func_001FB350(float speed)
{
    Speed = speed / 60.0f;
}
#endif

INCLUDE_RODATA("object/splinepathnode", D_0039A6F8);

INCLUDE_RODATA("object/splinepathnode", _vt$15cSplinePathNode);

INCLUDE_ASM("object/splinepathnode", __tf15cSplinePathNode);

INCLUDE_ASM("object/splinepathnode", _$_14cUnknown2514C0);
#ifdef SKIP_ASM
cUnknown2514C0::~cUnknown2514C0()
{
}
#endif

INCLUDE_ASM("object/splinepathnode", func_001FB3E8);

INCLUDE_ASM("object/splinepathnode", func_001FB428);

INCLUDE_RODATA("object/splinepathnode", D_0039A798);

INCLUDE_ASM("object/splinepathnode", __tf20cSplinePathNodeState);
