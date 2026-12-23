#include "common.h"
#include "object/keyframeanim.h"

INCLUDE_ASM("object/keyframeanim", update__10cAnimFramef);
#ifdef SKIP_ASM
// 83%, see doc/problematic_functions.md
// Evaluates every active channel at time into Vals.
void cAnimFrame::update(float time)
{
    cAnimChannel** channel = reinterpret_cast<cAnimChannel**>(AnimRecord->m_pChannels);
    unsigned int bit = 1;
    cAnimSegment* segment;
    int* seg = Seg;
    float* val = Vals;
    cAnimChannel* current = *channel++;
    int* curSeg = seg++;
    for (int i = 0; i < 16; i++, bit <<= 1, val++) {
        if (AnimRecord->m_ChannelMask & bit) {
            segment = current->getSegment(*curSeg);
            if (!segment->checkTime(time)) {
                segment = current->nextSegment(*curSeg, time);
            }
            *val = segment->getValue(time);
            current = *channel++;
            curSeg = seg++;
        }
    }
}
#endif

INCLUDE_ASM("object/keyframeanim", update__14cMeshAnimFramef);

INCLUDE_ASM("object/keyframeanim", func_001CB658__14cMeshAnimFrameRC8t4Matrix);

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
// 95%, see doc/problematic_functions.md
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
#ifdef SKIP_ASM
void cCamAnimFrame::getAngles(t3Vector& angles) const
{
    angles = t3Vector(Vals[3], Vals[4], Vals[5]);
}
#endif

INCLUDE_ASM("object/keyframeanim", getPosition__C13cCamAnimFrameR8t4Vector);
#ifdef SKIP_ASM
void cCamAnimFrame::getPosition(t4Vector& position) const
{
    position = t4Vector(Vals[0], Vals[1], Vals[2], 1.0f);
}
#endif

INCLUDE_ASM("object/keyframeanim", setAnimRecord__13cCamAnimFrameP11tAnimRecordf);
#ifdef SKIP_ASM
void cCamAnimFrame::setAnimRecord(tAnimRecord* record, float time)
{
    AnimRecord = record;
}
#endif

INCLUDE_ASM("object/keyframeanim", _$_13cCamAnimFrame);

INCLUDE_ASM("object/keyframeanim", __13cCamAnimFrame);
#ifdef SKIP_ASM
cCamAnimFrame::cCamAnimFrame()
{
}
#endif

INCLUDE_ASM("object/keyframeanim", __tf13cCamAnimFrame);

INCLUDE_ASM("object/keyframeanim", getFrameMatrix__C14cMeshAnimFrame);
#ifdef SKIP_ASM
const t4Matrix& cMeshAnimFrame::getFrameMatrix() const
{
    return FrameMatrix;
}
#endif

INCLUDE_ASM("object/keyframeanim", init__14cMeshAnimFrame);
#ifdef SKIP_ASM
// 89%, see doc/problematic_functions.md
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
#ifdef SKIP_ASM
cMeshAnimFrame::cMeshAnimFrame()
{
    init();
}
#endif

INCLUDE_ASM("object/keyframeanim", __tf14cMeshAnimFrame);

INCLUDE_ASM("object/keyframeanim", _$_10cAnimFrame);
#ifdef SKIP_ASM
cAnimFrame::~cAnimFrame()
{
}
#endif
