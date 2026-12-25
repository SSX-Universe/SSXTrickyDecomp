#ifdef SKIP_ASM
#pragma implementation "skelsequence.h"
#endif
#include "common.h"
#ifdef SKIP_ASM
#include "math/matrix3.h"
#include "ai/boardermodel.h"
#include "ai/skelsequence.h"
#include "ai/skelsequencelist.h"
#include "ai/animbank.h"
#include "util/menu.h"
#endif

#include "math/eamath.h"

#ifdef SKIP_ASM
const tAnimKey kAnimIDInvalid = { 0xFFFF, 0xFFFF };

// Descriptive name: the shortest turn from one set of angles to another.
t3Vector getShortestTurn(const t3Vector& from, const t3Vector& to);
// Descriptive name: turns part of the way from one set of angles to another.
void blendAngles(const t3Vector& from, const t3Vector& to, t3Vector& out, float amount);
#endif

INCLUDE_ASM("animation/skelsequence", getShortestTurn__FRC8t3VectorT0);
#ifdef SKIP_ASM
// The shortest turn from one set of angles to the other: straight, or by way of the same direction written with every angle
// half a turn further and the second one reversed.
t3Vector getShortestTurn(const t3Vector& from, const t3Vector& to)
{
    t3Vector direct;
    t3Vector flipped;
    direct.Vector.X = minradian(to.Vector.X - from.Vector.X);
    flipped.Vector.X = minradian(to.Vector.X - from.Vector.X + EA::Math::kPi);
    direct.Vector.Y = minradian(to.Vector.Y - from.Vector.Y);
    flipped.Vector.Y = minradian(-to.Vector.Y - from.Vector.Y + EA::Math::kPi);
    direct.Vector.Z = minradian(to.Vector.Z - from.Vector.Z);
    flipped.Vector.Z = minradian(to.Vector.Z - from.Vector.Z + EA::Math::kPi);
    if (EA::Math::fAbs(direct.Vector.X) + EA::Math::fAbs(direct.Vector.Y) + EA::Math::fAbs(direct.Vector.Z)
        < EA::Math::fAbs(flipped.Vector.X) + EA::Math::fAbs(flipped.Vector.Y) + EA::Math::fAbs(flipped.Vector.Z)) {
        return direct;
    }
    return flipped;
}
#endif

INCLUDE_ASM("animation/skelsequence", blendAngles__FRC8t3VectorT0R8t3Vectorf);
#ifdef SKIP_ASM
void blendAngles(const t3Vector& from, const t3Vector& to, t3Vector& out, float amount)
{
    // Doesn't match without the name.
    t3Vector turn = getShortestTurn(from, to);
    out = from + amount * turn;
}
#endif

INCLUDE_ASM("animation/skelsequence", blendArrays__FPP8t3VectorT0Pfi);
#ifdef SKIP_ASM
// Descriptive name: turns each set of angles its own part of the way to its target.
void blendArrays(t3Vector** angles, t3Vector** targets, float* amounts, int count)
{
    for (int i = 0; i < count; i++) {
        blendAngles(*angles[i], *targets[i], *angles[i], amounts[i]);
    }
}
#endif

INCLUDE_ASM("animation/skelsequence", reset__16cBoarderSkeleton);
#ifdef SKIP_ASM
// The joints go back to where the model has them.
void cBoarderSkeleton::reset()
{
    NumAnims = 0;
    HasMorphWeights = 0;
    if (Joints) {
        for (int i = 0; i < NumJoints; i++) {
            JointAngles[i] = Joints[i].StartAngles;
            JointPositions[i] = Joints[i].StartPosition;
        }
    } else {
        for (int i = 0; i < NumJoints; i++) {
            MorphWeights[i] = 0.0f;
        }
    }
}
#endif

INCLUDE_ASM("animation/skelsequence", addAnim__16cBoarderSkeletonP13tSequenceAnimfffbi);
#ifdef SKIP_ASM
void cBoarderSkeleton::addAnim(tSequenceAnim* anim, float frame, float weight, float heading, bool isMirrored, int mask)
{
    if (NumAnims < kMaxAnims) {
        AnimFrames[NumAnims] = frame;
        AnimWeights[NumAnims] = weight;
        AnimHeadings[NumAnims] = heading;
        AnimMirrored[NumAnims] = isMirrored;
        AnimMasks[NumAnims] = mask;
        Anims[NumAnims++] = anim;
    }
}
#endif

INCLUDE_ASM("animation/skelsequence", mixAnimations__16cBoarderSkeleton);
#ifdef SKIP_ASM
void cBoarderSkeleton::mixAnimations()
{
    if (!NumAnims) {
        return;
    }
    if (Joints) {
        mixJoints();
    } else {
        mixMorphs();
    }
}
#endif

INCLUDE_ASM("animation/skelsequence", mixMorphs__16cBoarderSkeleton);
#ifdef SKIP_ASM
void cBoarderSkeleton::mixMorphs()
{
    for (int i = 0; i < NumAnims; i++) {
        Anims[i]->setupTracks(Joints, NumJoints);
        for (int j = 0; j < NumJoints; j++) {
            tSequenceAnim* anim = Anims[i];
            tAnimTrack* track = reinterpret_cast<tAnimTrack*>(&anim->Tracks[anim->JointTracks[j]]);
            MorphWeights[j] += AnimWeights[i] * track->getValue(AnimFrames[i]);
        }
    }
    HasMorphWeights = 1;
}
#endif

INCLUDE_ASM("animation/skelsequence", mixJoints__16cBoarderSkeleton);
#ifdef SKIP_ASM
// Sets the rotation by an angle about an axis.
static inline void setRotation(t4Matrix& m, const t4Vector& axis, float angle)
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

// Rotates about an axis behind the matrix.
static inline void rotate(t4Matrix& m, const t4Vector& axis, float angle)
{
    t4Matrix rotation;
    setRotation(rotation, axis, angle);
    m *= rotation;
}

// Descriptive names: the components, for writing and for reading. The match needs them.
static inline float& writeX(t3Vector& v)
{
    return v.Vector.X;
}
static inline float& writeY(t3Vector& v)
{
    return v.Vector.Y;
}
static inline float& writeZ(t3Vector& v)
{
    return v.Vector.Z;
}
static inline float getX(const t3Vector& v)
{
    return v.Vector.X;
}
static inline float getY(const t3Vector& v)
{
    return v.Vector.Y;
}
static inline float getZ(const t3Vector& v)
{
    return v.Vector.Z;
}

// Descriptive name.
static inline t3Vector scale(const t3Vector& v, float factor)
{
    return factor * v;
}

// Mixes the animations into the joints' angles and positions: first the ones that only move some of the joints, then the
// ones for the whole skeleton, which show where the first ones' weight is less than 1.
void cBoarderSkeleton::mixJoints()
{
    static float partWeights[kMaxJoints];
    static t3Vector partAngles[kMaxJoints];
    static t3Vector partPositions[kMaxJoints];
    static float wholeWeights[kMaxJoints];
    static t3Vector wholeAngles[kMaxJoints];
    static t3Vector wholePositions[kMaxJoints];
    static t3Vector position[kMaxJoints];
    static t3Vector angle[kMaxJoints];
    static t3Vector* targets[kMaxJoints];
    static t3Vector* results[kMaxJoints];
    static float amounts[kMaxJoints];

    int count;
    for (int i = 0; i < NumJoints; i++) {
        partWeights[i] = 0.0f;
        wholeWeights[i] = 0.0f;
    }
    // Where this pass adds up: first for a part of the joints, then for the whole skeleton.
    float* sums = partWeights;
    t3Vector* sumAngles = partAngles;
    t3Vector* sumPositions = partPositions;
    for (int pass = 0; pass < 2; pass++) {
        for (int i = 0; i < NumAnims; i++) {
            int mask = AnimMasks[i];
            if (pass == 0 && mask == ALL_JOINTS) {
                continue;
            }
            if (pass == 1 && mask != ALL_JOINTS) {
                continue;
            }
            count = 0;
            Anims[i]->setupTracks(Joints, NumJoints);
            for (int j = 0; j < NumJoints; j++) {
                if (!((mask >> (j + FirstMaskBit)) & 1)) {
                    continue;
                }
                if (partWeights[j] == 1.0f) {
                    continue;
                }
                int joint = AnimMirrored[i] ? Joints[j].MirrorJoint : j;
                int track = Anims[i]->JointTracks[joint];
                if (Joints[j].Flags & kJoint_Position) {
                    if (Joints[j].Flags & kJoint_PositionTracks) {
                        writeX(position[j]) = reinterpret_cast<tAnimTrack*>(&Anims[i]->Tracks[track++])->getValue(AnimFrames[i]);
                        writeY(position[j]) = reinterpret_cast<tAnimTrack*>(&Anims[i]->Tracks[track++])->getValue(AnimFrames[i]);
                        writeZ(position[j]) = reinterpret_cast<tAnimTrack*>(&Anims[i]->Tracks[track++])->getValue(AnimFrames[i]);
                        position[j] *= Scale;
                    } else {
                        position[j] = Joints[joint].StartPosition;
                    }
                    if (Joints[j].ParentPartId == -1) { // the first joint turns with the heading
                        t4Matrix matrix = t4Matrix::Identity;
                        rotate(matrix, t4Vector(0.0f, 0.0f, 1.0f, 0.0f), AnimHeadings[i]);
                        position[j] = as3Matrix(matrix) * position[j];
                    }
                    if (AnimMirrored[i]) {
                        writeX(position[j]) = writeX(position[j]) * getX(Joints[j].MirrorPositionFactors);
                        writeY(position[j]) = writeY(position[j]) * getY(Joints[j].MirrorPositionFactors);
                        writeZ(position[j]) = writeZ(position[j]) * getZ(Joints[j].MirrorPositionFactors);
                    }
                }
                if (Joints[j].Flags & kJoint_Angles) {
                    if (Joints[j].Flags & kJoint_AngleTracks) {
                        writeX(angle[j]) = reinterpret_cast<tAnimTrack*>(&Anims[i]->Tracks[track++])->getValue(AnimFrames[i]);
                        writeY(angle[j]) = reinterpret_cast<tAnimTrack*>(&Anims[i]->Tracks[track++])->getValue(AnimFrames[i]);
                        writeZ(angle[j]) = reinterpret_cast<tAnimTrack*>(&Anims[i]->Tracks[track++])->getValue(AnimFrames[i]);
                    } else {
                        angle[j] = Joints[joint].StartAngles;
                    }
                    if (Joints[j].ParentPartId == -1) {
                        writeZ(angle[j]) += AnimHeadings[i];
                    }
                    if (AnimMirrored[i]) {
                        writeX(angle[j]) =
                            getX(Joints[j].MirrorAngleOffsets) + writeX(angle[j]) * getX(Joints[j].MirrorAngleFactors);
                        writeY(angle[j]) =
                            getY(Joints[j].MirrorAngleOffsets) + writeY(angle[j]) * getY(Joints[j].MirrorAngleFactors);
                        writeZ(angle[j]) =
                            getZ(Joints[j].MirrorAngleOffsets) + writeZ(angle[j]) * getZ(Joints[j].MirrorAngleFactors);
                    }
                }
                // The average so far moves towards this animation by its share of the weight.
                if (sums[j] == 0.0f) {
                    sums[j] = AnimWeights[i];
                    if (Joints[j].Flags & kJoint_Position) {
                        sumPositions[j] = position[j];
                    }
                    if (Joints[j].Flags & kJoint_Angles) {
                        sumAngles[j] = angle[j];
                    }
                } else {
                    float sum = AnimWeights[i] + sums[j];
                    float inverse = 1.0f / sum;
                    float amount = AnimWeights[i] * inverse;
                    float rest = sums[j] * inverse;
                    sums[j] = sum;
                    if (Joints[j].Flags & kJoint_Position) {
                        sumPositions[j] = scale(position[j], amount) + scale(sumPositions[j], rest);
                    }
                    if (Joints[j].Flags & kJoint_Angles) {
                        targets[count] = &angle[j];
                        results[count] = &sumAngles[j];
                        amounts[count] = amount;
                        count++;
                    }
                }
            }
            blendArrays(results, targets, amounts, count);
        }
        sums = wholeWeights;
        sumAngles = wholeAngles;
        sumPositions = wholePositions;
    }
    count = 0;
    for (int i = 0; i < NumJoints; i++) {
        if (partWeights[i] == 1.0f) {
            if (Joints[i].Flags & kJoint_Position) {
                JointPositions[i] = partPositions[i];
            }
            if (Joints[i].Flags & kJoint_Angles) {
                JointAngles[i] = partAngles[i];
            }
        } else if (partWeights[i] == 0.0f) {
            if (Joints[i].Flags & kJoint_Position) {
                JointPositions[i] = wholePositions[i];
            }
            if (Joints[i].Flags & kJoint_Angles) {
                JointAngles[i] = wholeAngles[i];
            }
        } else {
            if (Joints[i].Flags & kJoint_Position) {
                JointPositions[i] = scale(partPositions[i], partWeights[i]) + scale(wholePositions[i], 1.0f - partWeights[i]);
            }
            if (Joints[i].Flags & kJoint_Angles) {
                JointAngles[i] = wholeAngles[i];
                targets[count] = &partAngles[i];
                results[count] = &JointAngles[i];
                amounts[count] = partWeights[i];
                count++;
            }
        }
    }
    blendArrays(results, targets, amounts, count);
}
#endif

INCLUDE_ASM("animation/skelsequence", update__13cSkelSequence);
#ifdef SKIP_ASM
void cSkelSequence::update()
{
    Weight += FadeSpeed;
    if (Weight >= 1.0f) {
        Weight = 1.0f;
        FadeSpeed = 0.0f;
        return;
    }
    if (Weight <= 0.0f) {
        FadeSpeed = 0.0f;
        HasExpired = 1;
        Weight = 0.0f;
    }
}
#endif

INCLUDE_ASM("animation/skelsequence", writeToReplayFrame__13cSkelSequenceP14cBxReplayFrame);
#ifdef SKIP_ASM
void cSkelSequence::writeToReplayFrame(cBxReplayFrame* frame)
{
    StateSize = sizeof(cSkelSequenceState);
    StateMarker = kStateMarker_SkelSequence;
    frame->write(reinterpret_cast<const char*>(this), sizeof(cSkelSequenceState));
}
#endif

INCLUDE_ASM("animation/skelsequence", readFromReplayFrame__13cSkelSequenceP14cBxReplayFrame);
#ifdef SKIP_ASM
void cSkelSequence::readFromReplayFrame(cBxReplayFrame* frame)
{
    frame->read(reinterpret_cast<char*>(this), sizeof(cSkelSequenceState));
}
#endif

INCLUDE_ASM("animation/skelsequence", addHead__17tSkelSequenceListP13cSkelSequence);
#ifdef SKIP_ASM
void tSkelSequenceList::addHead(cSkelSequence* node)
{
    node->Previous = &Head;
    node->Next = Head.Next;
    Head.Next->Previous = node;
    Head.Next = node;
}
#endif

INCLUDE_ASM("animation/skelsequence", remove__17tSkelSequenceListP13cSkelSequence);
#ifdef SKIP_ASM
void tSkelSequenceList::remove(cSkelSequence* node)
{
    node->Previous->Next = node->Next;
    node->Next->Previous = node->Previous;
    node->Next = 0;
    node->Previous = 0;
    node->clear();
}
#endif

INCLUDE_ASM("animation/skelsequence", init__17tSkelSequenceList);
#ifdef SKIP_ASM
void tSkelSequenceList::init()
{
    cSkelSequence* tail = &Tail;
    Head.Previous = 0;
    Head.Next = tail;
    tail->Previous = &Head;
    tail->Next = 0;
}
#endif

INCLUDE_ASM("animation/skelsequence", get__17tSkelSequenceListi);
#ifdef SKIP_ASM
cSkelSequence* tSkelSequenceList::get(int index)
{
    int i = 0;
    for (cSkelSequence* node = Head.Next; node != &Tail; node = node->Next) {
        if (i == index) {
            return node;
        }
        i++;
    }
    return 0;
}
#endif

INCLUDE_ASM("animation/skelsequence", getCount__17tSkelSequenceList);
#ifdef SKIP_ASM
int tSkelSequenceList::getCount()
{
    int count = 0;
    for (cSkelSequence* node = Head.Next; node != &Tail; node = node->Next) {
        count++;
    }
    return count;
}
#endif

INCLUDE_ASM("animation/skelsequence", expire__17tSkelSequenceListP13cSkelSequence);
#ifdef SKIP_ASM
void tSkelSequenceList::expire(cSkelSequence* node)
{
    node->Previous->Next = node->Next;
    node->Next->Previous = node->Previous;
    node->Next = 0;
    node->Previous = 0;
    node->destroy();
}
#endif

INCLUDE_ASM("animation/skelsequence", clear__17tSkelSequenceList);
#ifdef SKIP_ASM
void tSkelSequenceList::clear()
{
    cSkelSequence* tail = &Tail;
    cSkelSequence* node = Head.Next;
    while (node != tail) {
        cSkelSequence* next = node->Next;
        node->destroy();
        node = next;
    }
    init();
}
#endif

INCLUDE_ASM("animation/skelsequence", setNext__13cSkelSequenceP13cSkelSequence);
#ifdef SKIP_ASM
void cSkelSequence::setNext(cSkelSequence* node)
{
    Next = node;
}
#endif

INCLUDE_ASM("animation/skelsequence", setPrevious__13cSkelSequenceP13cSkelSequence);
#ifdef SKIP_ASM
void cSkelSequence::setPrevious(cSkelSequence* node)
{
    Previous = node;
}
#endif

INCLUDE_ASM("animation/skelsequence", getNext__13cSkelSequence);
#ifdef SKIP_ASM
cSkelSequence* cSkelSequence::getNext()
{
    return Next;
}
#endif

INCLUDE_ASM("animation/skelsequence", getPrevious__13cSkelSequence);
#ifdef SKIP_ASM
cSkelSequence* cSkelSequence::getPrevious()
{
    return Previous;
}
#endif

INCLUDE_ASM("animation/skelsequence", unlink__13cSkelSequence);
#ifdef SKIP_ASM
void cSkelSequence::unlink()
{
    Previous->Next = Next;
    Next->Previous = Previous;
    Next = 0;
    Previous = 0;
}
#endif

INCLUDE_ASM("animation/skelsequence", insertAfter__13cSkelSequenceP13cSkelSequence);
#ifdef SKIP_ASM
void cSkelSequence::insertAfter(cSkelSequence* node)
{
    node->Previous = this;
    node->Next = Next;
    Next->Previous = node;
    Next = node;
}
#endif

INCLUDE_ASM("animation/skelsequence", clear__13cSkelSequence);
#ifdef SKIP_ASM
void cSkelSequence::clear()
{
    GraftingMask = ALL_JOINTS;
    HasExpired = 0;
    Unknown28 = 0;
    FadeSpeed = 0.0f;
    HeadingOffset = 0.0f;
    Unknown1C = 0;
    Weight = 1.0f;
    Previous = 0;
    Next = 0;
    FrameRateFactor = 1.0f;
    IsLooping = 0;
}
#endif

INCLUDE_ASM("animation/skelsequence", destroy__13cSkelSequence);
#ifdef SKIP_ASM
void cSkelSequence::destroy()
{
}
#endif

INCLUDE_ASM("animation/skelsequence", __13cSkelSequence);

INCLUDE_RODATA("animation/skelsequence", kAnimIDInvalid);

INCLUDE_RODATA("animation/skelsequence", D_0039E470);

INCLUDE_ASM("animation/skelsequence", __tf13cSkelSequence);

INCLUDE_ASM("animation/skelsequence", func_00203DC8);

INCLUDE_ASM("animation/skelsequence", __tf18cSkelSequenceState);

INCLUDE_ASM("animation/skelsequence", func_00203E48);
