#include "common.h"
#ifdef SKIP_ASM
#include "gamevecdelete.h"
#endif

#ifdef SKIP_ASM
#include "intersect/tree.h"
#include "math/eamath.h"
#include "math/vector.h"
#include "realmem.h"
#include "ssort.h"
#endif

INCLUDE_ASM("intersect/tree", sphTreeRLE__FPUcT0ii);
#ifdef SKIP_ASM
// Run-length encodes len bytes of in into out: sphTreeUnRLE's counterpart, which nothing calls. Literal blocks are a
// count byte -n and n bytes, runs of at least max(2, minRun) bytes are n - 1 and the byte, both at most 0x7F long; a 0
// ends the data. Returns the bytes written.
int sphTreeRLE(unsigned char* start, unsigned char* in, int len, int minRun)
{
    unsigned char* out = start;
    unsigned char* end = in + len;
    int min = 1;
    if (min < minRun) {
        min = minRun;
    } else {
        min = 2;
    }
    while (in < end) {
        unsigned char* cursor = in;
        int run = 0;
        int numLiterals = 0;
        unsigned char* runEnd;
        while (run == 0 && numLiterals < 0x7F && cursor < end) {
            run = 1;
            runEnd = cursor + 1;
            if (*cursor == cursor[1] && runEnd < end) {
                do {
                    runEnd++;
                    run++;
                } while (*cursor == *runEnd && runEnd < end && run < 0x7F);
            }
            if (runEnd == end && run > 1) {
                run--;
                runEnd = end - 1;
            }
            if (run < min) {
                numLiterals += run;
                run = 0;
                cursor = runEnd;
            }
        }
        if (numLiterals > 0x7F) {
            numLiterals = 0x7F;
        }
        if (numLiterals != 0) {
            MEM_fill(out, -numLiterals, 1);
            out++;
            while (numLiterals-- != 0) {
                *out++ = *in++;
            }
        }
        if (run != 0) {
            run--;
            MEM_fill(out, run, 1);
            out++;
            *out++ = *in++;
            in += run;
        }
    }
    MEM_fill(out, 0, 1);
    out++;
    return out - start;
}
#endif

INCLUDE_ASM("intersect/tree", sphTreeUnRLE__FPUcT0);
#ifdef SKIP_ASM
int sphTreeUnRLE(unsigned char* dest, unsigned char* src)
{
    if (src == 0) {
        return 0;
    }
    unsigned char* out = dest;
    int count;
    do {
        count = *reinterpret_cast<signed char*>(src++);
        if (count < 0) {
            int left = -count;
            do {
                *out++ = *src++;
            } while (--left);
        } else if (count != 0) {
            int left = count + 1;
            do {
                *out++ = *src++;
                src--;
            } while (--left);
            src++;
        }
    } while (count != 0);
    return out - dest;
}
#endif

INCLUDE_ASM("intersect/tree", __10SphereTree);
#ifdef SKIP_ASM
SphereTree::SphereTree()
{
    treeInfo = 0;
    for (int i = 0; i < 8; i++) {
        axis[i] = gSphTreeAlignAxis[i];
    }
    transCenter = t4Vector(0.0f, 0.0f, 0.0f, 1.0f);
}
#endif

INCLUDE_ASM("intersect/tree", _$_10SphereTree);
#ifdef SKIP_ASM
SphereTree::~SphereTree()
{
}
#endif

INCLUDE_ASM("intersect/tree", GetRadius__C10SphereTree);
#ifdef SKIP_ASM
// The root sphere's radius.
float SphereTree::GetRadius() const
{
    assertTrue(treeInfo != 0);
    assertTrue(treeInfo->levels != 0);
    return treeInfo->levels->radius;
}
#endif

INCLUDE_ASM("intersect/tree", AddOffset__10SphereTreeRC8t4Vector);
#ifdef SKIP_ASM
// Puts the centre at the root centre plus the offset.
void SphereTree::AddOffset(const t4Vector& offset)
{
    assertTrue(treeInfo != 0);
    transCenter = t4Vector(treeInfo->rootCenter, 1.0f) + offset;
}
#endif

INCLUDE_ASM("intersect/tree", addOffset__10SphereTreeRC8t4Vector);
#ifdef SKIP_ASM
void SphereTree::addOffset(const t4Vector& offset)
{
    assertTrue(treeInfo != 0);
    transCenter += offset;
}
#endif

INCLUDE_ASM("intersect/tree", TransformAbs__10SphereTreeRC8t4Matrix);
#ifdef SKIP_ASM
// Like TransformRel, but from the starting axes and the root centre.
void SphereTree::TransformAbs(const t4Matrix& matrix)
{
    assertTrue(treeInfo != 0);
    for (int i = 0; i < 4; i++) {
        const t4Vector& a = axis[i] = matrix * gSphTreeAlignAxis[i];
        axis[7 - i] = -1.0f * a;
    }
    transCenter = matrix * t4Vector(treeInfo->rootCenter, 1.0f);
    assertTrue(transCenter.Vector.X > -1e30f && transCenter.Vector.X < 1e30f);
    assertTrue(transCenter.Vector.Y > -1e30f && transCenter.Vector.Y < 1e30f);
    assertTrue(transCenter.Vector.Z > -1e30f && transCenter.Vector.Z < 1e30f);
}
#endif

INCLUDE_ASM("intersect/tree", TransformRel__10SphereTreeRC8t4Matrix);
#ifdef SKIP_ASM
// Rotates the first four axes by the matrix, mirrors them into the other four, then moves the centre.
void SphereTree::TransformRel(const t4Matrix& matrix)
{
    assertTrue(treeInfo != 0);
    for (int i = 0; i < 4; i++) {
        const t4Vector& a = axis[i] = matrix * axis[i];
        axis[7 - i] = -1.0f * a;
    }
    transCenter = matrix * transCenter;
    assertTrue(transCenter.Vector.X > -1e30f && transCenter.Vector.X < 1e30f);
    assertTrue(transCenter.Vector.Y > -1e30f && transCenter.Vector.Y < 1e30f);
    assertTrue(transCenter.Vector.Z > -1e30f && transCenter.Vector.Z < 1e30f);
}
#endif

INCLUDE_ASM("intersect/tree", IsSphereCollision__10SphereTreeRC8t4VectorfR8t4VectorT3);
#ifdef SKIP_ASM
bool SphereTree::IsSphereCollision(const t4Vector& center, float radius, t4Vector& overlap, t4Vector& ipos)
{
    assertTrue(treeInfo != 0);
    if (treeInfo->isCompressed) {
        treeInfo->bitTree = AllocBuf(treeInfo);
    }
    assertTrue(treeInfo->bitTree != 0);
    return isSphereCollision(center, radius, transCenter, 0, 0, overlap, ipos);
}
#endif

INCLUDE_ASM("intersect/tree", IsBoxCollision__10SphereTreeRC8t3VectorT1R8t4VectorT3);
#ifdef SKIP_ASM
bool SphereTree::IsBoxCollision(const t3Vector& boxMin, const t3Vector& boxMax, t4Vector& overlap, t4Vector& ipos)
{
    assertTrue(treeInfo != 0);
    if (treeInfo->isCompressed) {
        treeInfo->bitTree = AllocBuf(treeInfo);
    }
    assertTrue(treeInfo->bitTree != 0);
    return isBoxCollision(boxMin, boxMax, transCenter, 0, 0, overlap, ipos);
}
#endif

INCLUDE_ASM("intersect/tree", IsPlaneCollision__10SphereTreeRC8t4VectorR8t4VectorT2);
#ifdef SKIP_ASM
bool SphereTree::IsPlaneCollision(const t4Vector& plane, t4Vector& overlap, t4Vector& ipos)
{
    assertTrue(treeInfo != 0);
    if (treeInfo->isCompressed) {
        treeInfo->bitTree = AllocBuf(treeInfo);
    }
    assertTrue(treeInfo->bitTree != 0);
    populateSortAxis(plane);
    worstCase = 0.0f;
    checkPlaneCollision(plane, transCenter, 0, 0, overlap, ipos);
    return worstCase < 0.0f;
}
#endif

INCLUDE_ASM("intersect/tree", IsTriCollision__10SphereTreeRC8t4VectorT1T1T1R8t4VectorT5);
#ifdef SKIP_ASM
bool SphereTree::IsTriCollision(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& normal,
                                t4Vector& overlap, t4Vector& ipos)
{
    assertTrue(treeInfo != 0);
    if (treeInfo->isCompressed) {
        treeInfo->bitTree = AllocBuf(treeInfo);
    }
    assertTrue(treeInfo->bitTree != 0);
    populateSortAxis(normal);
    worstCase = 0.0f;
    checkTriCollision(a, b, c, normal, transCenter, 0, 0, overlap, ipos);
    return worstCase < 0.0f;
}
#endif

INCLUDE_ASM("intersect/tree", IsTreeCollision__10SphereTreeR10SphereTreeR8t4VectorT2);
#ifdef SKIP_ASM
bool SphereTree::IsTreeCollision(SphereTree& other, t4Vector& overlap, t4Vector& ipos)
{
    assertTrue(treeInfo != 0);
    assertTrue(other.treeInfo != 0);
    if (treeInfo->isCompressed) {
        treeInfo->bitTree = AllocBuf(treeInfo);
    }
    if (other.treeInfo->isCompressed) {
        other.treeInfo->bitTree = AllocBuf(other.treeInfo);
    }
    assertTrue(treeInfo->bitTree != 0);
    assertTrue(other.treeInfo->bitTree != 0);
    return isTreeCollision(other, transCenter, 0, 0, overlap, ipos);
}
#endif

INCLUDE_ASM("intersect/tree", isTreeCollision__C10SphereTreeRC10SphereTreeRC8t4VectoriiR8t4VectorT5);
#ifdef SKIP_ASM
// Walks this tree's nodes, testing each child sphere against the other tree.
bool SphereTree::isTreeCollision(const SphereTree& other, const t4Vector& nodeCenter, int level, int node,
                                 t4Vector& overlap, t4Vector& ipos) const
{
    unsigned char bits = treeInfo->bitTree[node];
    if (level < treeInfo->depth && level < 4 && bits) {
        float offset = treeInfo->levels[level + 1].cenOffset;
        for (int i = 0; i < 8; i++) {
            if ((bits >> i) & 1) {
                t4Vector childCenter;
                childCenter = nodeCenter + axis[i] * offset;
                if (other.isSphereCollision(childCenter, treeInfo->levels[level].radius, other.transCenter, 0, 0,
                                            overlap, ipos)) {
                    if (isTreeCollision(other, childCenter, level + 1,
                                        node + (i + 1) * treeInfo->levels[level].indexOffset, overlap, ipos)) {
                        return true;
                    }
                }
            }
        }
        return false;
    }
    return true;
}
#endif

INCLUDE_ASM("intersect/tree", isSphereCollision__C10SphereTreeRC8t4VectorfT1iiR8t4VectorT6);
#ifdef SKIP_ASM
// Tests the sphere against this node. A leaf in contact fills in overlap, the way out of it, and ipos, the
// contact point.
bool SphereTree::isSphereCollision(const t4Vector& center, float radius, const t4Vector& nodeCenter, int level,
                                   int node, t4Vector& overlap, t4Vector& ipos) const
{
    float sum = radius + treeInfo->levels[level].radius;
    t4Vector delta = center - nodeCenter;
    float distSq = delta * delta;
    if (distSq < sum * sum) {
        float distance;
        unsigned char bits = treeInfo->bitTree[node];
        if (level < treeInfo->depth && bits) {
            distance = treeInfo->levels[level + 1].cenOffset;
            for (int i = 0; i < 8; i++) {
                if ((bits >> i) & 1) {
                    t4Vector childCenter = nodeCenter + axis[i] * distance;
                    if (isSphereCollision(center, radius, childCenter, level + 1,
                                          (i + 1) * treeInfo->levels[level].indexOffset + node, overlap, ipos)) {
                        return true;
                    }
                }
            }
            return false;
        }
        t4Vector dir = !delta;
        distance = sum - EA::Math::fSqrt(distSq);
        overlap = dir * distance;
        ipos = center - dir * (radius - distance);
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("intersect/tree", isBoxCollision__C10SphereTreeRC8t3VectorT1RC8t4VectoriiR8t4VectorT6);
#ifdef SKIP_ASM
bool SphereTree::isBoxCollision(const t3Vector& boxMin, const t3Vector& boxMax, const t4Vector& nodeCenter, int level,
                                int node, t4Vector& overlap, t4Vector& ipos) const
{
    t4Vector point;
    t4Vector normal;
    float depth;
    if (!gIsBoxSphereInt(boxMin, boxMax, nodeCenter, treeInfo->levels[level].radius, point, normal, depth)) {
        return false;
    }
    unsigned char bits = treeInfo->bitTree[node];
    if (level < treeInfo->depth && bits) {
        float offset = treeInfo->levels[level + 1].cenOffset;
        for (int i = 0; i < 8; i++) {
            if ((bits >> i) & 1) {
                t4Vector childCenter = nodeCenter + axis[i] * offset;
                if (isBoxCollision(boxMin, boxMax, childCenter, level + 1,
                                   (i + 1) * treeInfo->levels[level].indexOffset + node, overlap, ipos)) {
                    return true;
                }
            }
        }
        return false;
    }
    ipos = point;
    overlap = depth * normal;
    return true;
}
#endif

INCLUDE_ASM("intersect/tree", checkPlaneCollision__10SphereTreeRC8t4VectorT1iiR8t4VectorT5);
#ifdef SKIP_ASM
void SphereTree::checkPlaneCollision(const t4Vector& plane, const t4Vector& nodeCenter, int level, int node,
                                     t4Vector& overlap, t4Vector& ipos)
{
    t4Vector normal = plane;
    float planeDist = normal * nodeCenter - (&plane)[1].Vector.X;
    float nodeRadius = treeInfo->levels[level].radius;
    if (!(planeDist < nodeRadius + worstCase)) {
        return;
    }
    float distance;
    unsigned char bits = treeInfo->bitTree[node];
    if (level < treeInfo->depth && bits) {
        distance = treeInfo->levels[level + 1].cenOffset;
        for (int i = 0; i < 8; i++) {
            int k = sortAxis[i];
            if ((bits >> k) & 1) {
                t4Vector childCenter = nodeCenter + axis[k] * distance;
                checkPlaneCollision(plane, childCenter, level + 1, (k + 1) * treeInfo->levels[level].indexOffset + node,
                                    overlap, ipos);
            }
        }
        return;
    }
    distance = planeDist - nodeRadius;
    if (distance < worstCase) {
        overlap = normal * distance;
        ipos = nodeCenter - normal * planeDist;
        worstCase = distance;
    }
}
#endif

INCLUDE_ASM("intersect/tree", checkTriCollision__10SphereTreeRC8t4VectorT1T1T1T1iiR8t4VectorT8);
#ifdef SKIP_ASM
// Whether a sphere touches the segment that starts at a corner and runs along dir. offset is the sphere's centre from that
// corner, centerDistSq its squared length.
static inline bool tree_raySphereIntersect(const t4Vector& offset, float centerDistSq, const t4Vector& dir,
                                           float radiusSq)
{
    float length = ~dir;
    float along = (offset * dir) / length;
    if (along < 0.0f) {
        return false;
    }
    float distSq = centerDistSq - along * along;
    if (radiusSq < distSq) {
        return false;
    }
    if (length < along - EA::Math::fSqrt(radiusSq - distSq)) {
        return false;
    }
    return true;
}

void SphereTree::checkTriCollision(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& normal,
                                   const t4Vector& nodeCenter, int level, int node, t4Vector& overlap, t4Vector& ipos)
{
    float planeDist = normal * (nodeCenter - a);
    float radius = treeInfo->levels[level].radius;
    if (level == 0 && planeDist < 0.0f) {
        return;
    }
    if (!(planeDist < radius + worstCase)) {
        return;
    }
    bool leaf = false;
    int bits = treeInfo->bitTree[node];
    if (!(level < treeInfo->depth && level < 3 && bits)) {
        leaf = true;
    }
    t4Vector planePoint = nodeCenter - normal * planeDist;
    if (!isSphereInsideTri(a, b, c, planePoint, radius)) {
        if (leaf) {
            return;
        }
        // Spheres under 20 are taken to miss it.
        if (radius < 20.0f) {
            return;
        }
        // Big spheres can still touch the triangle's corner a or one of its edges.
        t4Vector fromA = nodeCenter - a;
        float radiusSq = radius * radius;
        float distSqA = fromA * fromA;
        if (radiusSq < distSqA) {
            // Doesn't match without the names of the first two edges.
            t4Vector edgeAB = b - a;
            bool miss = !tree_raySphereIntersect(fromA, distSqA, edgeAB, radiusSq);
            if (miss) {
                t4Vector edgeAC = c - a;
                miss = !tree_raySphereIntersect(fromA, distSqA, edgeAC, radiusSq);
                if (miss) {
                    t4Vector fromB = nodeCenter - b;
                    float distSqB = fromB * fromB;
                    t4Vector edgeBC = c - b;
                    miss = !tree_raySphereIntersect(fromB, distSqB, edgeBC, radiusSq);
                    if (miss) {
                        return;
                    }
                }
            }
        }
    }
    if (!leaf) {
        float offset = treeInfo->levels[level + 1].cenOffset;
        for (int i = 0; i < 8; i++) {
            int k = sortAxis[i];
            if ((bits >> k) & 1) {
                t4Vector childCenter = nodeCenter + axis[k] * offset;
                checkTriCollision(a, b, c, normal, childCenter, level + 1,
                                  (k + 1) * treeInfo->levels[level].indexOffset + node, overlap, ipos);
            }
        }
        return;
    }
    float distance = planeDist - radius;
    if (distance < worstCase) {
        overlap = normal * -distance;
        ipos = planePoint;
        worstCase = distance;
    }
}
#endif

INCLUDE_ASM("intersect/tree", populateSortAxis__10SphereTreeRC8t4Vector);
#ifdef SKIP_ASM
// Orders the eight axes by how far they point against the direction.
void SphereTree::populateSortAxis(const t4Vector& direction)
{
    int keys[8];
    t4Vector scaled = -1000.0f * direction;
    for (int i = 0; i < 4; i++) {
        int key = static_cast<int>(axis[i] * scaled);
        keys[i] = key;
        keys[7 - i] = -key;
        sortAxis[i] = i;
        sortAxis[7 - i] = 7 - i;
    }
    SORT_shell(8, keys, sortAxis);
}
#endif

INCLUDE_ASM("intersect/tree", isSphereInsideTri__C10SphereTreeRC8t4VectorT1T1T1f);

INCLUDE_ASM("intersect/tree", GetCenter__C10SphereTree);

INCLUDE_ASM("intersect/tree", GetInvMomentOfInertia__C10SphereTree);

INCLUDE_ASM("intersect/tree", GetMomentOfInertia__C10SphereTree);

INCLUDE_ASM("intersect/tree", GetCenterOfMass__C10SphereTree);

INCLUDE_RODATA("intersect/tree", _vt$10SphereTree);

INCLUDE_ASM("intersect/tree", __tf10SphereTree);

INCLUDE_RODATA("intersect/tree", D_003A40D8);

INCLUDE_ASM("intersect/tree", _$_18SphereTreeBufCache);

INCLUDE_ASM("intersect/tree", __tf18SphereTreeBufCache);

INCLUDE_RODATA("intersect/tree", _vt$18SphereTreeBufCache);

INCLUDE_ASM("intersect/tree", func_0023B588);

INCLUDE_ASM("intersect/tree", func_0023B5B8);
