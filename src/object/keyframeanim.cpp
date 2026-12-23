#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "keyframeanim.h"
#include "math/eamath.h"
#include "ai/aiworld.h"
#include "bx/bxobjnode.h"
#include "object/keyframeanim.h"
#include "realmem.h"
#include "string.h"

void func_00250C10(float angle, float* sine, float* cosine); // the sine and cosine of an angle
#endif

INCLUDE_ASM("object/keyframeanim", __10cAnimFramePC11tAnimRecordf);
#ifdef SKIP_ASM
cAnimFrame::cAnimFrame(const tAnimRecord* record, float time)
{
    init();
    setAnimRecord(record, time);
}
#endif

INCLUDE_ASM("object/keyframeanim", setAnimRecord__10cAnimFramePC11tAnimRecordf);
#ifdef SKIP_ASM
void cAnimFrame::setAnimRecord(const tAnimRecord* record, float time)
{
    AnimRecord = record;
    Vals[0] = record->Unknown00[0];
    Vals[1] = record->Unknown00[1];
    Vals[2] = record->Unknown00[2];
    Vals[3] = record->Unknown00[3] * (EA::Math::kPi / 180.0f);
    Vals[4] = record->Unknown00[4] * (EA::Math::kPi / 180.0f);
    Vals[5] = record->Unknown00[5] * (EA::Math::kPi / 180.0f);
    update(time);
}
#endif

INCLUDE_ASM("object/keyframeanim", init__10cAnimFrame);
#ifdef SKIP_ASM
void cAnimFrame::init()
{
    MEM_fill(Seg, 0, sizeof(Seg));
    MEM_fill(Vals, 0, sizeof(Vals));
    AnimRecord = 0;
}
#endif

INCLUDE_ASM("object/keyframeanim", writeToReplayFrame__14cMeshAnimFrameP14cBxReplayFrame);
#ifdef SKIP_ASM
// Saves the segments and which animation it is, as an offset from the animation data.
void cMeshAnimFrame::writeToReplayFrame(cBxReplayFrame* data)
{
    StateMarker = 0xDEADBEF2;
    StateSize = 0x48;
    data->write(reinterpret_cast<const char*>(this), 0x48);
    int offset = reinterpret_cast<int>(AnimRecord) - D_00346488.Resolver.RefMan.Header->Unknown6C;
    data->write(reinterpret_cast<const char*>(&offset), 4);
}
#endif

INCLUDE_ASM("object/keyframeanim", readFromReplayFrame__14cMeshAnimFrameP14cBxReplayFrame);
#ifdef SKIP_ASM
void cMeshAnimFrame::readFromReplayFrame(cBxReplayFrame* data)
{
    data->read(reinterpret_cast<char*>(this), 0x48);
    int offset;
    data->read(reinterpret_cast<char*>(&offset), 4);
    AnimRecord = reinterpret_cast<const tAnimRecord*>(D_00346488.Resolver.RefMan.Header->Unknown6C + offset);
}
#endif

INCLUDE_ASM("object/keyframeanim", __14cMeshAnimFramePC11tAnimRecordf);
#ifdef SKIP_ASM
cMeshAnimFrame::cMeshAnimFrame(const tAnimRecord* record, float time) : cAnimFrame(record, time)
{
    FrameMatrix = t4Matrix::Identity;
    AnimRecord = record;
    update(time);
}
#endif

INCLUDE_ASM("object/keyframeanim", update__10cAnimFramef);
#ifdef SKIP_ASM
// Evaluates every active channel at time into Vals.
void cAnimFrame::update(float time)
{
    cAnimChannel** channel = reinterpret_cast<cAnimChannel**>(AnimRecord->m_pChannels);
    unsigned int bit = 1;
    float* val = Vals;
    int* seg = Seg;
    for (int i = 0; i < 16; i++, bit <<= 1, val++) {
        if (AnimRecord->m_ChannelMask & bit) {
            cAnimChannel* current = *channel++;
            cAnimSegment* segment = current->getSegment(*seg);
            if (!segment->checkTime(time)) {
                segment = current->nextSegment(*seg, time);
            }
            segment->getValue(time, *val);
            seg++;
        }
    }
}
#endif

INCLUDE_ASM("object/keyframeanim", update__14cMeshAnimFramef);
#ifdef SKIP_ASM
// The matrix of a position and three angles (radians).
static inline void setFrameMatrix(t4Matrix& matrix, const t4Vector& position, const t3Vector& angles)
{
    float sinX;
    float cosX;
    float sinY;
    float cosY;
    float sinZ;
    float cosZ;
    func_00250C10(angles.Vector.X, &sinX, &cosX);
    func_00250C10(angles.Vector.Y, &sinY, &cosY);
    func_00250C10(angles.Vector.Z, &sinZ, &cosZ);
    float sinXsinY = sinX * sinY;
    float cosXsinZ = cosX * sinZ;
    matrix.Rows[0].Vector.X = cosY * cosZ;
    matrix.Rows[0].Vector.Y = -cosY * sinZ;
    matrix.Rows[0].Vector.Z = sinY;
    matrix.Rows[0].Vector.W = 0.0f;
    matrix.Rows[1].Vector.X = sinXsinY * cosZ + cosXsinZ;
    matrix.Rows[1].Vector.Y = cosX * cosZ - sinXsinY * sinZ;
    matrix.Rows[1].Vector.Z = -sinX * cosY;
    matrix.Rows[1].Vector.W = 0.0f;
    matrix.Rows[2].Vector.X = sinX * sinZ - cosX * sinY * cosZ;
    matrix.Rows[2].Vector.Y = cosXsinZ * sinY + sinX * cosZ;
    matrix.Rows[2].Vector.Z = cosX * cosY;
    matrix.Rows[2].Vector.W = 0.0f;
    matrix.Rows[3].Vector.X = position.Vector.X;
    matrix.Rows[3].Vector.Y = position.Vector.Y;
    matrix.Rows[3].Vector.Z = position.Vector.Z;
    matrix.Rows[3].Vector.W = 1.0f;
}

// Builds the frame matrix from the position and angle channels.
void cMeshAnimFrame::update(float time)
{
    cAnimFrame::update(time);
    t4Vector position(Vals[0], Vals[1], Vals[2], 1.0f);
    t3Vector angles(-(Vals[3] * (EA::Math::kPi / 180.0f)), -(Vals[4] * (EA::Math::kPi / 180.0f)),
            -(Vals[5] * (EA::Math::kPi / 180.0f)));
    setFrameMatrix(FrameMatrix, position, angles);
}
#endif

INCLUDE_ASM("object/keyframeanim", transform__14cMeshAnimFrameRC8t4Matrix);
#ifdef SKIP_ASM
// Turns and moves the frame matrix by another.
void cMeshAnimFrame::transform(const t4Matrix& matrix)
{
    FrameMatrix = FrameMatrix * matrix;
}
#endif

INCLUDE_ASM("object/keyframeanim", __13cCamAnimFramePC11tAnimRecordf);
#ifdef SKIP_ASM
cCamAnimFrame::cCamAnimFrame(const tAnimRecord* record, float time) : cAnimFrame(record, time)
{
    update(time);
}
#endif

INCLUDE_ASM("object/keyframeanim", update__13cCamAnimFramef);
#ifdef SKIP_ASM
void cCamAnimFrame::update(float time)
{
    cAnimFrame::update(time);
}
#endif

INCLUDE_ASM("object/keyframeanim", nextSegment__12cAnimChannelRif);
#ifdef SKIP_ASM
cAnimSegment* cAnimChannel::nextSegment(int& seg, const float time)
{
    cAnimSegment* segment;
    seg++;
    if (seg < m_NumSegments) {
        segment = getSegment(seg);
        if (segment->checkTime(time)) {
            return segment;
        }
    }
    segment = getSegment(0);
    for (seg = 0; seg < m_NumSegments - 1; seg++, segment++) {
        if (segment->checkEndTime(time)) {
            return segment;
        }
    }
    return segment;
}
#endif

INCLUDE_ASM("object/keyframeanim", getFocalLength__C13cCamAnimFrameRf);
#ifdef SKIP_ASM
void cCamAnimFrame::getFocalLength(float& focalLength) const
{
    focalLength = Vals[11];
}
#endif

INCLUDE_ASM("object/keyframeanim", getAngles__C13cCamAnimFrameR8t3Vector);

INCLUDE_ASM("object/keyframeanim", getPosition__C13cCamAnimFrameR8t4Vector);

INCLUDE_ASM("object/keyframeanim", setAnimRecord__13cCamAnimFrameP11tAnimRecordf);
#ifdef SKIP_ASM
void cCamAnimFrame::setAnimRecord(tAnimRecord* record, float time)
{
    AnimRecord = record;
}
#endif

INCLUDE_ASM("object/keyframeanim", _$_13cCamAnimFrame);
#ifdef SKIP_ASM
cCamAnimFrame::~cCamAnimFrame()
{
}
#endif

INCLUDE_ASM("object/keyframeanim", __13cCamAnimFrame);

INCLUDE_RODATA("object/keyframeanim", D_00391AE0);

INCLUDE_RODATA("object/keyframeanim", D_00391AF8);

INCLUDE_RODATA("object/keyframeanim", D_00391B10);

INCLUDE_ASM("object/keyframeanim", __tf13cCamAnimFrame);

INCLUDE_ASM("object/keyframeanim", getFrameMatrix__C14cMeshAnimFrame);

INCLUDE_ASM("object/keyframeanim", init__14cMeshAnimFrame);
#ifdef SKIP_ASM
void cMeshAnimFrame::init()
{
    FrameMatrix = t4Matrix::Identity;
}
#endif

INCLUDE_ASM("object/keyframeanim", _$_14cMeshAnimFrame);
#ifdef SKIP_ASM
cMeshAnimFrame::~cMeshAnimFrame()
{
}
#endif

INCLUDE_ASM("object/keyframeanim", __14cMeshAnimFrame);

INCLUDE_ASM("object/keyframeanim", __tf14cMeshAnimFrame);

INCLUDE_ASM("object/keyframeanim", _$_10cAnimFrame);
#ifdef SKIP_ASM
cAnimFrame::~cAnimFrame()
{
}
#endif

INCLUDE_ASM("object/keyframeanim", __10cAnimFrame);

INCLUDE_ASM("object/keyframeanim", __tf10cAnimFrame);

INCLUDE_ASM("object/keyframeanim", func_001CBAF8__FPv);
#ifdef SKIP_ASM
// The same code as operator delete, once more.
void func_001CBAF8(void* block)
{
    int offset = reinterpret_cast<int>(block) - D_00345E48.Start;
    int inPool = 0;
    if (offset > 0) {
        inPool = offset < D_00345E48.Size;
    }
    if (inPool) {
        func_0023D420(&D_00345E48, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_RODATA("object/keyframeanim", D_00391BA0);

INCLUDE_ASM("object/keyframeanim", __tf15cAnimFrameState);

INCLUDE_ASM("object/keyframeanim", func_001CBB88);
