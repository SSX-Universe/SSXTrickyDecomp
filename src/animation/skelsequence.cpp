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
void fSinCos(float angle, float* sine, float* cosine);
#endif

INCLUDE_ASM("animation/skelsequence", getShortestTurn__FRC8t3VectorT0);
#ifdef SKIP_ASM
// The shortest turn from one set of angles to the other: straight, or by way of the same direction written with every angle
// half a turn further and the second one reversed.
t3Vector getShortestTurn(const t3Vector& from, const t3Vector& to)
{
    t3Vector direct;
    t3Vector other;
    direct.Vector.X = minradian(to.Vector.X - from.Vector.X);
    other.Vector.X = minradian(to.Vector.X - from.Vector.X + 3.1415927f);
    direct.Vector.Y = minradian(to.Vector.Y - from.Vector.Y);
    other.Vector.Y = minradian(-to.Vector.Y - from.Vector.Y + 3.1415927f);
    direct.Vector.Z = minradian(to.Vector.Z - from.Vector.Z);
    other.Vector.Z = minradian(to.Vector.Z - from.Vector.Z + 3.1415927f);
    if (EA::Math::fAbs(direct.Vector.X) + EA::Math::fAbs(direct.Vector.Y) + EA::Math::fAbs(direct.Vector.Z)
        < EA::Math::fAbs(other.Vector.X) + EA::Math::fAbs(other.Vector.Y) + EA::Math::fAbs(other.Vector.Z)) {
        return direct;
    }
    return other;
}
#endif

INCLUDE_ASM("animation/skelsequence", blendAngles__FRC8t3VectorT0R8t3Vectorf);
#ifdef SKIP_ASM
// Turns part of the way.
void blendAngles(const t3Vector& from, const t3Vector& to, t3Vector& out, float amount)
{
    // The match needs the name (74.8% without).
    t3Vector turn = getShortestTurn(from, to);
    out = from + amount * turn;
}
#endif

INCLUDE_ASM("animation/skelsequence", blendArrays__FPP8t3VectorT0Pfi);
#ifdef SKIP_ASM
// Descriptive name: Blends two arrays of values.
void blendArrays(t3Vector** angles, t3Vector** targets, float* amounts, int count)
{
    for (int i = 0; i < count; i++) {
        blendAngles(*angles[i], *targets[i], *angles[i], amounts[i]);
    }
}
#endif

INCLUDE_ASM("animation/skelsequence", reset__16cBoarderSkeleton);
#ifdef SKIP_ASM
// Starts over: no animations, and the joints as the model has them.
void cBoarderSkeleton::reset()
{
    NumAnims = 0;
    Unknown288 = 0;
    if (Joints) {
        for (int i = 0; i < NumJoints; i++) {
            JointAngles[i] = Joints[i].Unknown24;
            JointPositions[i] = Joints[i].Unknown18;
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
// Adds an animation to the ones that are mixed.
void cBoarderSkeleton::addAnim(tSequenceAnim* anim, float frame, float weight, float value, bool isMirrored, int count)
{
    if (NumAnims < 10) {
        AnimFrames[NumAnims] = frame;
        AnimWeights[NumAnims] = weight;
        Unknown308[NumAnims] = value;
        AnimMirrored[NumAnims] = isMirrored;
        AnimMasks[NumAnims] = count;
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
// Adds up the weights of the morph targets.
void cBoarderSkeleton::mixMorphs()
{
    for (int i = 0; i < NumAnims; i++) {
        Anims[i]->setupTracks(Joints, NumJoints);
        for (int j = 0; j < NumJoints; j++) {
            tSequenceAnim* anim = Anims[i];
            tAnimTrack* track = reinterpret_cast<tAnimTrack*>(&anim->Unknown0A4[anim->Unknown02C[j]]);
            MorphWeights[j] += AnimWeights[i] * track->getValue(AnimFrames[i]);
        }
    }
    Unknown288 = 1;
}
#endif

INCLUDE_ASM("animation/skelsequence", mixJoints__16cBoarderSkeleton);
#ifdef SKIP_ASM
// Descriptive name: SSX 3's t4Matrix::setRotation, the rotation by an angle about an axis.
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

// Descriptive name: SSX 3's t4Matrix::rotate.
static inline void rotate(t4Matrix& m, const t4Vector& axis, float angle)
{
    t4Matrix rotation;
    setRotation(rotation, axis, angle);
    m *= rotation;
}

// Descriptive name.
static inline t3Vector operator*(const t3Matrix& m, const t3Vector& v)
{
    t3Vector r;
    r.Vector.X = m.Matrix.M[0][0] * v.Vector.X + m.Matrix.M[1][0] * v.Vector.Y + m.Matrix.M[2][0] * v.Vector.Z;
    r.Vector.Y = m.Matrix.M[0][1] * v.Vector.X + m.Matrix.M[1][1] * v.Vector.Y + m.Matrix.M[2][1] * v.Vector.Z;
    r.Vector.Z = m.Matrix.M[0][2] * v.Vector.X + m.Matrix.M[1][2] * v.Vector.Y + m.Matrix.M[2][2] * v.Vector.Z;
    return r;
}

// Descriptive names: the components, for writing and for reading. mixJoints matches only with them: retail keeps the
// address of every component it writes.
static inline float& refX(t3Vector& v)
{
    return v.Vector.X;
}
static inline float& refY(t3Vector& v)
{
    return v.Vector.Y;
}
static inline float& refZ(t3Vector& v)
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
    static float weights[22];
    static t3Vector angles[22];
    static t3Vector positions[22];
    static float weights2[22];
    static t3Vector angles2[22];
    static t3Vector positions2[22];
    static t3Vector position[22];
    static t3Vector angle[22];
    static t3Vector* targets[22];
    static t3Vector* results[22];
    static float amounts[22];

    int count;
    for (int i = 0; i < NumJoints; i++) {
        weights[i] = 0.0f;
        weights2[i] = 0.0f;
    }
    float* sums = weights;
    t3Vector* sumAngles = angles;
    t3Vector* sumPositions = positions;
    for (int pass = 0; pass < 2; pass++) {
        for (int i = 0; i < NumAnims; i++) {
            int mask = AnimMasks[i];
            if (pass == 0 && mask == 0xFFFFFFFF) {
                continue;
            }
            if (pass == 1 && mask != 0xFFFFFFFF) {
                continue;
            }
            count = 0;
            Anims[i]->setupTracks(Joints, NumJoints);
            for (int j = 0; j < NumJoints; j++) {
                if (!((mask >> (j + Unknown390)) & 1)) {
                    continue;
                }
                if (weights[j] == 1.0f) {
                    continue;
                }
                int joint = AnimMirrored[i] ? Joints[j].Unknown16 : j;
                int track = Anims[i]->Unknown02C[joint];
                if (Joints[j].Flags & 5) {
                    if (Joints[j].Flags & 1) {
                        refX(position[j]) =
                            reinterpret_cast<tAnimTrack*>(&Anims[i]->Unknown0A4[track++])->getValue(AnimFrames[i]);
                        refY(position[j]) =
                            reinterpret_cast<tAnimTrack*>(&Anims[i]->Unknown0A4[track++])->getValue(AnimFrames[i]);
                        refZ(position[j]) =
                            reinterpret_cast<tAnimTrack*>(&Anims[i]->Unknown0A4[track++])->getValue(AnimFrames[i]);
                        position[j] *= Scale;
                    } else {
                        position[j] = Joints[joint].Unknown18;
                    }
                    if (Joints[j].Unknown10 == -1) {
                        t4Matrix matrix = t4Matrix::Identity;
                        rotate(matrix, t4Vector(0.0f, 0.0f, 1.0f, 0.0f), Unknown308[i]);
                        position[j] = as3Matrix(matrix) * position[j];
                    }
                    if (AnimMirrored[i]) {
                        refX(position[j]) = refX(position[j]) * getX(Joints[j].Unknown48);
                        refY(position[j]) = refY(position[j]) * getY(Joints[j].Unknown48);
                        refZ(position[j]) = refZ(position[j]) * getZ(Joints[j].Unknown48);
                    }
                }
                if (Joints[j].Flags & 0xA) {
                    if (Joints[j].Flags & 2) {
                        refX(angle[j]) =
                            reinterpret_cast<tAnimTrack*>(&Anims[i]->Unknown0A4[track++])->getValue(AnimFrames[i]);
                        refY(angle[j]) =
                            reinterpret_cast<tAnimTrack*>(&Anims[i]->Unknown0A4[track++])->getValue(AnimFrames[i]);
                        refZ(angle[j]) =
                            reinterpret_cast<tAnimTrack*>(&Anims[i]->Unknown0A4[track++])->getValue(AnimFrames[i]);
                    } else {
                        angle[j] = Joints[joint].Unknown24;
                    }
                    if (Joints[j].Unknown10 == -1) {
                        refZ(angle[j]) += Unknown308[i];
                    }
                    if (AnimMirrored[i]) {
                        refX(angle[j]) = getX(Joints[j].Unknown30) + refX(angle[j]) * getX(Joints[j].Unknown3C);
                        refY(angle[j]) = getY(Joints[j].Unknown30) + refY(angle[j]) * getY(Joints[j].Unknown3C);
                        refZ(angle[j]) = getZ(Joints[j].Unknown30) + refZ(angle[j]) * getZ(Joints[j].Unknown3C);
                    }
                }
                if (sums[j] == 0.0f) {
                    sums[j] = AnimWeights[i];
                    if (Joints[j].Flags & 5) {
                        sumPositions[j] = position[j];
                    }
                    if (Joints[j].Flags & 0xA) {
                        sumAngles[j] = angle[j];
                    }
                } else {
                    float sum = AnimWeights[i] + sums[j];
                    float inverse = 1.0f / sum;
                    float amount = AnimWeights[i] * inverse;
                    float rest = sums[j] * inverse;
                    sums[j] = sum;
                    if (Joints[j].Flags & 5) {
                        sumPositions[j] = scale(position[j], amount) + scale(sumPositions[j], rest);
                    }
                    if (Joints[j].Flags & 0xA) {
                        targets[count] = &angle[j];
                        results[count] = &sumAngles[j];
                        amounts[count] = amount;
                        count++;
                    }
                }
            }
            blendArrays(results, targets, amounts, count);
        }
        sums = weights2;
        sumAngles = angles2;
        sumPositions = positions2;
    }
    count = 0;
    for (int i = 0; i < NumJoints; i++) {
        if (weights[i] == 1.0f) {
            if (Joints[i].Flags & 5) {
                JointPositions[i] = positions[i];
            }
            if (Joints[i].Flags & 0xA) {
                JointAngles[i] = angles[i];
            }
        } else if (weights[i] == 0.0f) {
            if (Joints[i].Flags & 5) {
                JointPositions[i] = positions2[i];
            }
            if (Joints[i].Flags & 0xA) {
                JointAngles[i] = angles2[i];
            }
        } else {
            if (Joints[i].Flags & 5) {
                JointPositions[i] = scale(positions[i], weights[i]) + scale(positions2[i], 1.0f - weights[i]);
            }
            if (Joints[i].Flags & 0xA) {
                JointAngles[i] = angles2[i];
                targets[count] = &angles[i];
                results[count] = &JointAngles[i];
                amounts[count] = weights[i];
                count++;
            }
        }
    }
    blendArrays(results, targets, amounts, count);
}
#endif

INCLUDE_ASM("animation/skelsequence", unknownSlot2__13cSkelSequence);
#ifdef SKIP_ASM
void cSkelSequence::unknownSlot2()
{
    Unknown08 += Unknown0C;
    if (Unknown08 >= 1.0f) {
        Unknown08 = 1.0f;
        Unknown0C = 0.0f;
        return;
    }
    if (Unknown08 <= 0.0f) {
        Unknown0C = 0.0f;
        Unknown24 = 1;
        Unknown08 = 0.0f;
    }
}
#endif

INCLUDE_ASM("animation/skelsequence", writeToReplayFrame__13cSkelSequenceP14cBxReplayFrame);
#ifdef SKIP_ASM
void cSkelSequence::writeToReplayFrame(cBxReplayFrame* data)
{
    StateSize = sizeof(cSkelSequenceState);
    StateMarker = 0xDEADBF18;
    data->write(reinterpret_cast<const char*>(this), sizeof(cSkelSequenceState));
}
#endif

INCLUDE_ASM("animation/skelsequence", readFromReplayFrame__13cSkelSequenceP14cBxReplayFrame);
#ifdef SKIP_ASM
void cSkelSequence::readFromReplayFrame(cBxReplayFrame* data)
{
    data->read(reinterpret_cast<char*>(this), sizeof(cSkelSequenceState));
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

INCLUDE_ASM("animation/skelsequence", func_00203B00__17tSkelSequenceListP13cSkelSequence);
#ifdef SKIP_ASM
void tSkelSequenceList::func_00203B00(cSkelSequence* node)
{
    node->Previous->Next = node->Next;
    node->Next->Previous = node->Previous;
    node->Next = 0;
    node->Previous = 0;
    node->unknownSlot1();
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

INCLUDE_ASM("animation/skelsequence", func_00203BD8__17tSkelSequenceListP13cSkelSequence);
#ifdef SKIP_ASM
void tSkelSequenceList::func_00203BD8(cSkelSequence* node)
{
    node->Previous->Next = node->Next;
    node->Next->Previous = node->Previous;
    node->Next = 0;
    node->Previous = 0;
    node->unknownSlot0();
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
        node->unknownSlot0();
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

INCLUDE_ASM("animation/skelsequence", unknownSlot1__13cSkelSequence);
#ifdef SKIP_ASM
void cSkelSequence::unknownSlot1()
{
    Unknown18 = 0xFFFFFFFF;
    Unknown24 = 0;
    Unknown28 = 0;
    Unknown0C = 0.0f;
    Unknown14 = 0;
    Unknown1C = 0;
    Unknown08 = 1.0f;
    Previous = 0;
    Next = 0;
    Unknown10 = 1.0f;
    Unknown20 = 0;
}
#endif

INCLUDE_ASM("animation/skelsequence", unknownSlot0__13cSkelSequence);
#ifdef SKIP_ASM
void cSkelSequence::unknownSlot0()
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
