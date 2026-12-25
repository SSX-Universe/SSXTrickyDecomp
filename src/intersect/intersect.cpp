#include "common.h"
#ifdef SKIP_ASM
#include "intersect/intersect.h"
#include "bx/appman.h"
#include "object/objunknown346488.h"
#include "animation/bdrload.h"
#include "ai/aistatehandler.h"
#include "object/railmannode.h"
#include "object/animobject.h"
#include "render/valuetimeline.h"
#include "intersect/worldline.h"
#include "main/courseresolve_ps2.h"
#include "main/gamedata.h"
#include "math/eamath.h"
#include "object/scriptnode.h"
#include "render/graphicsman.h"
#include "render/lightman.h"
#include "util/surfprop.h"
#endif

#ifdef SKIP_ASM
// Descriptive name: a cell kept inside a range.
inline int clampCell(int cell, int low, int high)
{
    return cell < low ? low : high < cell ? high : cell;
}

// Descriptive names: a group's place in the table, and the group at a column and row. x and y are kept inside the
// course.
inline int getGroupIndex(cCourseData* table, int x, int y)
{
    return clampCell(x, 0, table->Resolver.RefMan.Table->TGroupWidth - 1) +
           clampCell(y, 0, table->Resolver.RefMan.Table->TGroupHeigth - 1) * table->Resolver.RefMan.Table->TGroupWidth;
}
inline tPS2TGroup* getGroup(cCourseData* table, int x, int y)
{
    return table->Resolver.RefMan.Table->TGroups[getGroupIndex(table, x, y)].Group;
}

// Descriptive name: a corner of a bounding box as a vector.
inline const t3Vector& asVector(const float* corner)
{
    return *reinterpret_cast<const t3Vector*>(corner);
}

// Descriptive name: whether a point is inside a box, seen from above.
inline bool isInside(const t3Vector& boxMin, const t3Vector& boxMax, const t4Vector& position)
{
    return boxMin.Vector.X <= position.Vector.X && position.Vector.X <= boxMax.Vector.X &&
           boxMin.Vector.Y <= position.Vector.Y && position.Vector.Y <= boxMax.Vector.Y;
}

// Descriptive names: an instance's sphere tree and collision mesh for one of its model's meshes.
inline bxSphereTree* getMeshTree(cCourseData* table, const tInstanceRecord* inst, int mesh)
{
    return &table->SphereTrees[inst->Scripts->ModelIndex].Trees[mesh];
}
inline const tPolyModelMesh* getMeshPolyModel(cCourseData* table, const tInstanceRecord* inst, int mesh)
{
    return &table->PolyModelMeshes[inst->Scripts->ModelIndex].Meshes[mesh];
}

#endif

INCLUDE_ASM("intersect/intersect", getGroundHeight__FP11cCourseDataRC8t4VectorPfPiP8t4Vector);
#ifdef SKIP_ASM
int getGroundHeight(cCourseData* table, const t4Vector& position, float* height, int* surface, t4Vector* normal)
{
    t4Vector start = position;
    t4Vector end = position;
    int minX;
    int minY;
    int maxX;
    int maxY;
    resetCellRange(minX, minY, maxX, maxY);
    addToCellRange(position.Vector.X, position.Vector.Y, minX, minY, maxX, maxY);
    for (int x = minX; x <= maxX; x++) {
        for (int y = minY; y <= maxY; y++) {
            tPS2TGroup* group = getGroup(table, x, y);
            if (group && isInside(asVector(group->BBoxMin), asVector(group->BBoxMax), position)) {
                if (group->BBoxMin[2] < start.Vector.Z) {
                    start.Vector.Z = group->BBoxMin[2];
                }
                if (end.Vector.Z < group->BBoxMax[2]) {
                    end.Vector.Z = group->BBoxMax[2];
                }
            }
        }
    }
    if (end.Vector.Z <= start.Vector.Z) {
        return 0;
    }
    tIntersectInfo info;
    cWorldLine line(start, end, (position.Vector.Z - start.Vector.Z) / (end.Vector.Z - start.Vector.Z),
                    kIntPrecision_High);
    // How far along the line the nearest hit is, negative without one.
    float hitParam = terrainIntersect(table, &line, &info, 0);
    int found = 0;
    if (hitParam >= 0.0f) {
        *height = info.Ipos.Vector.Z;
        *surface = info.HitType == kHITTYPE_TERRAIN ? info.Stype : eST_Snow_Packed;
        if (normal) {
            *normal = info.Inorm;
        }
        found = 1;
    }
    return found;
}
#endif

INCLUDE_ASM("intersect/intersect", splineIntersect__FP11cCourseDataRC8t4VectorT1P14tIntersectInfo);
#ifdef SKIP_ASM
// Descriptive name: whether a box is at most radius away from a point on every axis.
inline bool isNear(const t3Vector& boxMin, const t3Vector& boxMax, const t4Vector& position, float radius)
{
    bool near = false;
    if (boxMin.Vector.X <= position.Vector.X + radius && position.Vector.X - radius <= boxMax.Vector.X &&
        boxMin.Vector.Y <= position.Vector.Y + radius && position.Vector.Y - radius <= boxMax.Vector.Y &&
        boxMin.Vector.Z <= position.Vector.Z + radius && position.Vector.Z - radius <= boxMax.Vector.Z) {
        near = true;
    }
    return near;
}
// The point at w on a cubic, and the cubic's tangent there (SSX 3 names).
inline t4Vector splineEval(const t4Matrix& emat, float w)
{
    t4Vector v;
    v.w() = 1.0f;
    v.z() = w;
    v.y() = w * v.z();
    v.x() = w * v.y();
    return emat * v;
}
inline t4Vector splineSlope(const t4Matrix& emat, float w)
{
    t4Vector v;
    v.w() = 0.0f;
    v.z() = 1.0f;
    v.y() = w * 2.0f;
    v.x() = w * 3.0f * w;
    return emat * v;
}

// Descriptive name: rails further away than this on an axis are left out.
static const float kRailSearchDistance = 300.0f;

bool splineIntersect(cCourseData* table, const t4Vector& position, const t4Vector& direction, tIntersectInfo* info)
{
    bool found = false;
    float nearest = 0.0f;
    int minX;
    int minY;
    int maxX;
    int maxY;
    resetCellRange(minX, minY, maxX, maxY);
    addToCellRange(position.Vector.X, position.Vector.Y, minX, minY, maxX, maxY);
    for (int x = minX; x <= maxX; x++) {
        for (int y = minY; y <= maxY; y++) {
            const tPS2TGroup* group = getGroup(table, x, y);
            if (group && isNear(asVector(group->BBoxMin), asVector(group->BBoxMax), position, kRailSearchDistance)) {
                for (int i = 0; i < gCourseData.Resolver.RefMan.Table->NumINodes; i++) {
                    const tPS2INode* node = &group->Nodes[i];
                    if (!node->isEmpty() &&
                        isNear(asVector(node->BBoxMin), asVector(node->BBoxMax), position, kRailSearchDistance) &&
                        node->NumSplinesInside) {
                        for (int j = 0; j < node->NumSplinesInside; j++) {
                            const cSplineSegment* segment = node->Splines[j].Pointer;
                            const tSplineRecord* spline = segment->mpSpline;
                            if (!spline->isHidden() &&
                                isNear(segment->mBoxMin, segment->mBoxMax, position, kRailSearchDistance)) {
                                // The chord nearest the point, then a golden section search around it (SSX 3's
                                // staticSplineSegmentIntersect).
                                int k;
                                t4Vector lastp;
                                const float kTopSplit = 0.618034f;
                                const float kBottomSplit = 1.0f - kTopSplit;
                                float dist0, dist1, dist2, dist3;
                                float x0 = 0.0f;
                                float x3 = 1.0f;
                                t4Vector nextp;
                                t4Vector chord;
                                lastp = splineEval(segment->mBasisMat, x0);
                                float closestDist = ~(position - lastp);
                                int closest = 0;
                                for (k = 1; k < 5; k++) {
                                    nextp = splineEval(segment->mBasisMat, k * 0.25f);
                                    chord = nextp - lastp;
                                    float t = ((position - lastp) * chord) / (chord * chord);
                                    if (t < 0.0f) {
                                        t = 0.0f;
                                    }
                                    if (t > 1.0f) {
                                        t = 1.0f;
                                    }
                                    chord = lastp + t * chord;
                                    float chordDist = ~(position - chord);
                                    if (chordDist < closestDist) {
                                        closest = k;
                                        closestDist = chordDist;
                                    }
                                    lastp = nextp;
                                }
                                // Where the search starts and ends for each of the chords.
                                const float minx[5] = {0.0f, 0.0f, 0.0f, 0.25f, 0.25f};
                                const float maxx[5] = {0.75f, 0.75f, 1.0f, 1.0f, 1.0f};
                                x0 = minx[closest];
                                x3 = maxx[closest];
                                float x1 = x0 + (x3 - x0) * kBottomSplit;
                                float x2 = x0 + (x3 - x0) * kTopSplit;
                                lastp = splineEval(segment->mBasisMat, x0);
                                dist0 = ~(lastp - position);
                                lastp = splineEval(segment->mBasisMat, x1);
                                dist1 = ~(lastp - position);
                                lastp = splineEval(segment->mBasisMat, x2);
                                dist2 = ~(lastp - position);
                                lastp = splineEval(segment->mBasisMat, x3);
                                dist3 = ~(lastp - position);
                                float lastd = dist2;
                                float lastt = x2;
                                for (k = 0; k < 24 && !(EA::Math::fAbs(x3 - x0) <= 0.0005f); k++) {
                                    if (dist2 < dist1) {
                                        x0 = x1;
                                        x1 = x2;
                                        x2 = x1 * kTopSplit + x3 * kBottomSplit;
                                        lastp = splineEval(segment->mBasisMat, x2);
                                        float probe = ~(lastp - position);
                                        dist0 = dist1;
                                        dist1 = dist2;
                                        dist2 = probe;
                                        lastt = x2;
                                        lastd = dist2;
                                    } else {
                                        x3 = x2;
                                        x2 = x1;
                                        x1 = x2 * kTopSplit + x0 * kBottomSplit;
                                        lastp = splineEval(segment->mBasisMat, x1);
                                        float probe = ~(lastp - position);
                                        dist3 = dist2;
                                        dist2 = dist1;
                                        dist1 = probe;
                                        lastt = x1;
                                        lastd = dist1;
                                    }
                                }
                                if (!found || lastd < nearest) {
                                    found = true;
                                    nearest = lastd;
                                    info->Ipos = lastp;
                                    info->Inorm = !splineSlope(segment->mBasisMat, lastt);
                                    info->Stype = spline ? spline->m_eSurfaceType : eST_Metal_Surface;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return found;
}
#endif

INCLUDE_ASM("intersect/intersect", keepBrightestLights__FPfP20tBoarderRenderVectorP8t4VectorPC8t4VectorPC20tBoarderRenderVector);
#ifdef SKIP_ASM
void keepBrightestLights(float* brightnesses, tBoarderRenderVector* colours, t4Vector* directions,
                         const t4Vector* direction, const tBoarderRenderVector* colour)
{
    float brightness = EA::Math::fAbs(colour->Values[1] + colour->Values[2] + colour->Values[3]);
    if (brightnesses[0] < brightness) {
        if (brightnesses[1] < brightness) {
            brightnesses[0] = brightnesses[1];
            colours[0] = colours[1];
            directions[0] = directions[1];
            if (brightnesses[2] < brightness) {
                brightnesses[1] = brightnesses[2];
                colours[1] = colours[2];
                directions[1] = directions[2];
                brightnesses[2] = brightness;
                colours[2] = *colour;
                directions[2] = *direction;
            } else {
                brightnesses[1] = brightness;
                colours[1] = *colour;
                directions[1] = *direction;
            }
        } else {
            brightnesses[0] = brightness;
            colours[0] = *colour;
            directions[0] = *direction;
        }
    }
}
#endif

INCLUDE_ASM("intersect/intersect", getLightsAt__FP11cCourseDataPC6t4vectP20tBoarderRenderVectorT2T2);
#ifdef SKIP_ASM

// Descriptive name: how much of a light is left at a distance. From 100 on it falls with the distance, its square or its cube.
inline float lightFalloff(int decayRate, float distance)
{
    switch (decayRate) {
    case 1:
        if (distance < 100.0f) {
            return 1.0f;
        }
        return 100.0f / distance;
    case 2:
        if (!(distance < 100.0f)) {
            return 10000.0f / (distance * distance);
        }
        break;
    case 3:
        if (!(distance < 100.0f)) {
            return 1000000.0f / (distance * distance * distance);
        }
        break;
    }
    return 1.0f;
}
// Descriptive name: base to the power of a whole number.
inline float power(float base, int exponent)
{
    float result = 1.0f;
    if (exponent == 0) {
        return result;
    }
    if (exponent < 0) {
        base = 1.0f / base;
        exponent = -exponent;
    }
    if (base == 0.0f) {
        return 0.0f;
    }
    for (;;) {
        if (exponent & 1) {
            result *= base;
        }
        exponent >>= 1;
        if (exponent == 0) {
            return result;
        }
        base *= base;
    }
}
// Descriptive name: a value kept between 0 and 1.
inline float clampUnit(float x)
{
    return (x < 0.0f ? 0.0f : x) > 1.0f ? 1.0f : (x < 0.0f ? 0.0f : x);
}
// Descriptive name: a colour times another, part by part.
inline void tintLight(tBoarderRenderVector& colour, const tBoarderRenderVector& tint)
{
    colour.Values[0] *= tint.Values[0];
    colour.Values[1] *= tint.Values[1];
    colour.Values[2] *= tint.Values[2];
    colour.Values[3] *= tint.Values[3];
}
// Descriptive name: adds a light's colour, scaled.
inline void addLight(tBoarderRenderVector& colour, const tLightRecord* light, float scale)
{
    colour.Values[1] += light->Colour.Vector.X * scale;
    colour.Values[2] += light->Colour.Vector.Y * scale;
    colour.Values[3] += light->Colour.Vector.Z * scale;
}

// 99.1%, see doc/problematic_functions.md
// The course's light at a point: the ambient colour, and the colours and directions of the three brightest lights.
void getLightsAt(cCourseData* table, const t4vect* position, tBoarderRenderVector* ambient,
                   tBoarderRenderVector* colours, tBoarderRenderVector* directions)
{
    *ambient = tBoarderRenderVector(1.0f, 0.0f, 0.0f, 0.0f);
    t4Vector* lightDirections = reinterpret_cast<t4Vector*>(directions);
    float brightnesses[3];
    int i;
    for (i = 0; i < 3; i++) {
        colours[i] = tBoarderRenderVector(0.0f, 0.0f, 0.0f, 0.0f);
        lightDirections[i] = t4Vector(1.0f, 0.0f, 0.0f, 0.0f);
        brightnesses[i] = 0.0f;
    }
    // The inode that the point is in has the list of lights that reach it.
    const t4Vector& point = *static_cast<const t4Vector*>(position);
    float x = point.Vector.X;
    float y = point.Vector.Y;
    int column = EA::Math::floatToInt((x - table->Resolver.RefMan.Table->BBoxMin[0] + table->Resolver.RefMan.Table->TGroupSize) /
                                         table->Resolver.RefMan.Table->TGroupSize) - 1;
    int row = EA::Math::floatToInt((y - table->Resolver.RefMan.Table->BBoxMin[1] + table->Resolver.RefMan.Table->TGroupSize) /
                                      table->Resolver.RefMan.Table->TGroupSize) - 1;
    const tPS2TGroup* group = getGroup(table, column, row);
    if (!group) {
        return;
    }
    t3Vector centre = asVector3(
        t4Vector(column * table->Resolver.RefMan.Table->TGroupSize + table->Resolver.RefMan.Table->TGroupSize * 0.5f +
                     table->Resolver.RefMan.Table->BBoxMin[0],
                 row * table->Resolver.RefMan.Table->TGroupSize + table->Resolver.RefMan.Table->TGroupSize * 0.5f +
                     table->Resolver.RefMan.Table->BBoxMin[1],
                 0.0f, 1.0f));
    const tPS2INode* node =
        table->getINodeInGroup(group, x - centre.Vector.X, y - centre.Vector.Y);
    const tLightRef* lights = node->LightsCrossing;
    bool tinted = false;
    tBoarderRenderVector tint;
    {
        t3Vector black;
        black.Vector.X = 0.0f;
        black.Vector.Y = 0.0f;
        black.Vector.Z = 0.0f;
        tint.Values[0] = 1.0f;
        tint.Values[1] = black.Vector.X;
        tint.Values[2] = black.Vector.Y;
        tint.Values[3] = black.Vector.Z;
    }
    // First the lights that only change the colour of the others: they add up to the tint.
    for (i = 0; i < node->NumLightsCrossing; i++) {
        const tLightRecord* light = lights[i].Pointer;
        if (light->m_iFlags & LIGHT_TINTS_OTHERS) {
            switch (light->m_eLightType) {
            case eNEWLight_Point: {
                t4Vector direction = t4Vector(light->m_fvWorldPos, 1.0f) - point;
                float distance = ~direction;
                addLight(tint, light, lightFalloff(light->DecayRate, distance));
                tinted = true;
                break;
            }
            case eNEWLight_Spot: {
                t4Vector direction = t4Vector(light->m_fvWorldPos, 1.0f) - point;
                float distance = ~direction;
                direction /= distance;
                float cosine = -(direction * t4Vector(light->m_fvDirection, 0.0f));
                if (light->SpotCosine < cosine) {
                    float intensity = lightFalloff(light->DecayRate, distance);
                    intensity *= power(cosine, static_cast<int>(light->SpotFalloff));
                    addLight(tint, light, intensity);
                    tinted = true;
                }
                break;
            }
            }
        }
    }
    if (tinted) {
        tint.Values[1] = clampUnit(tint.Values[1] + 1.0f);
        tint.Values[2] = clampUnit(tint.Values[2] + 1.0f);
        tint.Values[3] = clampUnit(tint.Values[3] + 1.0f);
    }
    // Then the lights themselves.
    for (i = 0; i < node->NumLightsCrossing; i++) {
        const tLightRecord* light = lights[i].Pointer;
        if (!(light->m_iFlags & LIGHT_TINTS_OTHERS)) {
            switch (light->m_eLightType) {
            case eNEWLight_Point: {
                t4Vector direction = t4Vector(light->m_fvWorldPos, 1.0f) - point;
                float distance = ~direction;
                direction /= distance;
                float intensity = lightFalloff(light->DecayRate, distance);
                tBoarderRenderVector colour(0.0f, light->Colour.Vector.X * intensity,
                                            light->Colour.Vector.Y * intensity,
                                            light->Colour.Vector.Z * intensity);
                if (tinted && !(light->m_iFlags & LIGHT_NOT_TINTED)) {
                    tintLight(colour, tint);
                }
                keepBrightestLights(brightnesses, colours, lightDirections, &direction, &colour);
                break;
            }
            case eNEWLight_Ambient:
                ambient->Values[1] += light->Colour.Vector.X;
                ambient->Values[2] += light->Colour.Vector.Y;
                ambient->Values[3] += light->Colour.Vector.Z;
                if (tinted && !(light->m_iFlags & LIGHT_NOT_TINTED)) {
                    tintLight(*ambient, tint);
                }
                break;
            case eNEWLight_Directional: {
                tBoarderRenderVector colour(0.0f, light->Colour.Vector.X, light->Colour.Vector.Y,
                                            light->Colour.Vector.Z);
                if (tinted && !(light->m_iFlags & LIGHT_NOT_TINTED)) {
                    tintLight(colour, tint);
                }
                t4Vector direction = -1.0f * t4Vector(light->m_fvDirection, 0.0f);
                keepBrightestLights(brightnesses, colours, lightDirections, &direction, &colour);
                break;
            }
            case eNEWLight_Spot: {
                t4Vector direction = t4Vector(light->m_fvWorldPos, 1.0f) - point;
                float distance = ~direction;
                direction /= distance;
                float cosine = -(direction * t4Vector(light->m_fvDirection, 0.0f));
                if (light->SpotCosine < cosine) {
                    float intensity = lightFalloff(light->DecayRate, distance);
                    intensity *= power(cosine, static_cast<int>(light->SpotFalloff));
                    tBoarderRenderVector colour(0.0f, intensity * light->Colour.Vector.X,
                                                intensity * light->Colour.Vector.Y,
                                                intensity * light->Colour.Vector.Z);
                    if (tinted && !(light->m_iFlags & LIGHT_NOT_TINTED)) {
                        tintLight(colour, tint);
                    }
                    keepBrightestLights(brightnesses, colours, lightDirections, &direction, &colour);
                }
                break;
            }
            }
        }
    }
}
#endif

INCLUDE_ASM("intersect/intersect", replaceDimmestLight__FPfPC20tBoarderRenderVector);
#ifdef SKIP_ASM
int replaceDimmestLight(float* brightnesses, const tBoarderRenderVector* colour)
{
    float brightness = EA::Math::fAbs(colour->Values[1] + colour->Values[2] + colour->Values[3]);
    int lowest = 0;
    for (int i = 1; i < 4; i++) {
        if (brightnesses[i] < brightnesses[lowest]) {
            lowest = i;
        }
    }
    if (brightnesses[lowest] < brightness) {
        brightnesses[lowest] = brightness;
        return lowest;
    }
    return -1;
}
#endif

INCLUDE_ASM("intersect/intersect", terrainIntersect__FP11cCourseDataP19cWorldIntersectTypeP14tIntersectInfoP8tIntHint);
#ifdef SKIP_ASM
float terrainIntersect(cCourseData* table, cWorldIntersectType* test, tIntersectInfo* info, tIntHint* hint)
{
    float best = 1.0e20f; // no hit yet
    float ideal = test->GetIdealParam(); // below 0 the first hit will do
    bool noGems = gGameData.Roster.Mode != kGameModePracticeShowoff && gGameData.Roster.Mode != kGameModeCircuitShowoff;
    const t4Vector& center = test->boxCenter;
    tIntersectInfo hit;
    int minX;
    int minY;
    int maxX;
    int maxY;
    resetCellRange(minX, minY, maxX, maxY);
    t4Vector point(center.Vector.X, center.Vector.Y, center.Vector.Z, 1.0f);
    t4Vector normal;
    tAIFwdDiff* diff;
    float t;
    addToCellRange(point.Vector.X, point.Vector.Y, minX, minY, maxX, maxY);
    for (int x = minX; x <= maxX; x++) {
        for (int y = minY; y <= maxY; y++) {
            tPS2TGroup* group = getGroup(table, x, y);
            if (group && test->IsInBox(asVector(group->BBoxMin), asVector(group->BBoxMax))) {
                const tPS2INode* node = group->Nodes;
                for (int i = 0; i < gCourseData.Resolver.RefMan.Table->NumINodes; i++, node++) {
                    int numModels = noGems ? node->NumModelsInside : node->NumModelsAndGemsInside;
                    if ((node->NumPatchesInside || numModels) &&
                        test->IsInBox(asVector(node->BBoxMin), asVector(node->BBoxMax))) {
                        const tPatchRef* patches = node->Patches;
                        for (int j = 0; j < node->NumPatchesInside; j++, patches++) {
                            const tPatchRecord* patch = patches->Pointer;
                            if ((patch->m_iFlags >= 0 || !noGems) && patch->m_eSurfaceType != eST_NoCollision &&
                                test->IsInBox(patch->m_fvMin, patch->m_fvMax)) {
                                gCourseData.getFwdDiff(patch, &diff);
                                if (test->IsPatchInt(patch, diff, point, normal, t, hint)) {
                                    if (hint) {
                                        hint->GroupIndex = getGroupIndex(table, x, y);
                                        hint->INodeIndex = i;
                                        hint->PatchIndex = j;
                                    }
                                    if (EA::Math::fAbs(t - ideal) < EA::Math::fAbs(best - ideal) &&
                                        !test->IsIgnored(normal, t)) {
                                        info->Ipos = point;
                                        info->Inorm = normal;
                                        info->Inst = 0;
                                        info->Stype = patch->m_eSurfaceType;
                                        info->SphTree = 0;
                                        info->HitType = kHITTYPE_TERRAIN;
                                        if (ideal < 0.0f) {
                                            return t;
                                        }
                                        best = t;
                                    }
                                }
                            }
                        }
                        tInstanceRecord** models = node->Models;
                        for (int j = 0; j < numModels; j++) {
                            tInstanceRecord* inst = models[j];
                            if (inst->Scripts->SurfaceType != eST_Undefined && (inst->m_iFlags & INST_CAN_BE_HIT) &&
                                test->IsInBox(inst->m_fvMin, inst->m_fvMax)) {
                                float t = instanceIntersect(table, test, &hit, inst);
                                if (t >= 0.0f && EA::Math::fAbs(t - ideal) < EA::Math::fAbs(best - ideal) &&
                                    !test->IsIgnored(hit.Inorm, t)) {
                                    *info = hit;
                                    if (ideal < 0.0f) {
                                        return t;
                                    }
                                    best = t;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return best == 1.0e20f ? -1.0f : best;
}
#endif

INCLUDE_ASM("intersect/intersect", staticObjectIntersect__FP11cCourseDataP19cWorldIntersectTypeP14tIntersectInfo);
#ifdef SKIP_ASM
float staticObjectIntersect(cCourseData* table, cWorldIntersectType* test, tIntersectInfo* info)
{
    int numINodes = gCourseData.Resolver.RefMan.Table->NumINodes;
    int minX;
    int minY;
    int maxX;
    int maxY;
    resetCellRange(minX, minY, maxX, maxY);
    addToCellRange(test->boxCenter.Vector.X, test->boxCenter.Vector.Y, minX, minY, maxX, maxY);
    for (int x = minX; x <= maxX; x++) {
        for (int y = minY; y <= maxY; y++) {
            tPS2TGroup* group = getGroup(table, x, y);
            if (group && test->IsInBox(asVector(group->BBoxMin), asVector(group->BBoxMax))) {
                for (int i = 0; i < numINodes; i++) {
                    tPS2INode* node = &group->Nodes[i];
                    if (!node->isEmpty() && test->IsInBox(asVector(node->BBoxMin), asVector(node->BBoxMax))) {
                        const tRaceRoster* roster = gGameData.getRoster();
                        int numModels = roster->Mode == kGameModePracticeShowoff ||
                                        roster->Mode == kGameModeCircuitShowoff ?
                                            node->NumModelsAndGemsInside :
                                            node->NumModelsInside;
                        for (int j = 0; j < numModels; j++) {
                            tInstanceRecord* inst = node->Models[j];
                            if ((inst->m_iFlags & INST_CAN_BE_HIT) && inst->Scripts->SurfaceType == eST_Undefined) {
                                if (inst->m_pActiveNode && inst->m_pActiveNode->isAnimObject()) {
                                    // It may have turned: a cube from its lowest offset to its highest is tested.
                                    t4Vector boxMin =
                                        t4Vector(inst->m_fvMin, 1.0f) - getMatrixPosition(inst->m_fmTransform);
                                    t4Vector boxMax =
                                        t4Vector(inst->m_fvMax, 1.0f) - getMatrixPosition(inst->m_fmTransform);
                                    float low = boxMin.Vector.X;
                                    if (boxMin.Vector.Y < low) {
                                        low = boxMin.Vector.Y;
                                    }
                                    if (boxMin.Vector.Z < low) {
                                        low = boxMin.Vector.Z;
                                    }
                                    boxMin.Vector.X = low;
                                    boxMin.Vector.Y = low;
                                    boxMin.Vector.Z = low;
                                    float high = boxMax.Vector.X;
                                    if (high < boxMax.Vector.Y) {
                                        high = boxMax.Vector.Y;
                                    }
                                    if (high < boxMax.Vector.Z) {
                                        high = boxMax.Vector.Z;
                                    }
                                    boxMax.Vector.X = high;
                                    boxMax.Vector.Y = high;
                                    boxMax.Vector.Z = high;
                                    boxMin += getMatrixPosition(inst->m_fmTransform);
                                    boxMax += getMatrixPosition(inst->m_fmTransform);
                                    if (!test->IsInBox(boxMin, boxMax)) {
                                        continue;
                                    }
                                } else if (!test->IsInBox(inst->m_fvMin, inst->m_fvMax)) {
                                    continue;
                                }
                                float t = instanceIntersect(table, test, info, inst);
                                if (t >= 0.0f) {
                                    return t;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return -1.0f;
}
#endif

INCLUDE_ASM("intersect/intersect", instanceIntersect__FP11cCourseDataP19cWorldIntersectTypeP14tIntersectInfoP15tInstanceRecord);
#ifdef SKIP_ASM
float instanceIntersect(cCourseData* table, cWorldIntersectType* test, tIntersectInfo* info, tInstanceRecord* inst)
{
    float best = 1.0e20f; // no hit yet
    int method = inst->Scripts->Method;
    if (method != kIntersect_SphereTrees && method != kIntersect_Meshes && method != kIntersect_Boxes) {
        return -1.0f;
    }
    const t4Matrix* root = &inst->m_fmTransform; // as in SSX 3's instanceIntersect
    float ideal = test->GetIdealParam();
    tModelRecord* model = inst->m_Model;
    const tModelMesh* mesh = model->m_Meshes;
    t4Matrix matrices[24];
    bool animated = false;
    if (inst->m_pActiveNode) {
        animated = inst->m_pActiveNode->isAnimObject();
    }
    int frame = 0;
    int collideMesh = 0;
    for (int i = 0; i < model->m_iNumMeshes; i++, mesh++) {
        // The mesh's matrix, from the animation or its own, on top of its parent's.
        if (mesh->Animation && animated) {
            int parentMesh = mesh->Parent;
            if (parentMesh != -1) {
                matrices[i] = *getAnimObjectNode(*inst->m_pActiveNode).getFrameMatrix(frame++) * matrices[parentMesh];
            } else {
                matrices[i] = *getAnimObjectNode(*inst->m_pActiveNode).getFrameMatrix(frame++);
            }
        } else {
            if (mesh->Matrix) {
                matrices[i] = *mesh->Matrix;
            } else {
                matrices[i] = t4Matrix::Identity;
            }
            if (mesh->Parent != -1) {
                matrices[i] = matrices[i] * matrices[mesh->Parent];
            }
        }
        // The test is moved into the mesh's space, and a hit back into the world.
        t4Matrix world = matrices[i] * *root;
        t4Matrix inverse = world;
        inverse.transposeInverse();
        if (i != 0) {
            test->UnTransform();
        }
        test->Transform(inverse);
        if (mesh->MeshLodHi) {
            t4Vector point;
            t4Vector normal;
            float t;
            bool hit;
            bxSphereTree* tree = 0;
            if (method == kIntersect_Boxes) {
                hit = test->IsBoxInt(mesh->MeshLodHi->BBoxMin, mesh->MeshLodHi->BBoxMax, &point, &normal, &t);
            } else if (method == kIntersect_SphereTrees) {
                tree = getMeshTree(table, inst, collideMesh++);
                hit = test->IsSphTreeInt(tree, &point, &normal, &t);
            } else {
                const tPolyModelMesh* polyMesh = getMeshPolyModel(table, inst, collideMesh++);
                hit = test->IsMeshInt(polyMesh, mesh->MeshLodHi->Flags & 1, &point, &normal, &t);
            }
            if (hit && EA::Math::fAbs(t - ideal) < EA::Math::fAbs(best - ideal)) {
                info->Ipos = world * point;
                info->Inorm = world * normal;
                if (inst->Scripts->SurfaceType != eST_Undefined) {
                    if (mesh->Animation) {
                        info->HitType = kHITTYPE_ANIMATED;
                    } else {
                        info->HitType = kHITTYPE_TERRAIN;
                    }
                    info->Stype = inst->Scripts->SurfaceType;
                    info->Inst = inst;
                } else {
                    info->HitType = kHITTYPE_MODEL;
                    info->Stype = eST_Undefined;
                    info->Inst = inst;
                }
                info->SphTree = tree;
                if (ideal < 0.0f) {
                    test->UnTransform();
                    return t;
                }
                best = t;
            }
        }
    }
    test->UnTransform();
    return best == 1.0e20f ? -1.0f : best;
}
#endif

INCLUDE_ASM("intersect/intersect", hitsSolid__FP11cCourseDataP19cWorldIntersectTypeP14tIntersectInfo);
#ifdef SKIP_ASM
bool hitsSolid(cCourseData* table, cWorldIntersectType* test, tIntersectInfo* info)
{
    if (terrainIntersect(&gCourseData, test, info, 0) > 0.0f) {
        return true;
    }
    if (staticObjectIntersect(&gCourseData, test, info) > 0.0f && info->Inst && (info->Inst->m_iFlags & INST_SOLID) &&
        info->Inst->Scripts->Mass != 0.0f) {
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("intersect/intersect", getFwdDiff__11cCourseDataPC12tPatchRecordPP10tAIFwdDiff);
#ifdef SKIP_ASM
void cCourseData::getFwdDiff(const tPatchRecord* patch, tAIFwdDiff** diff)
{
    FwdDiffCache.GetFwdDiff(patch, diff);
}
#endif

INCLUDE_ASM("intersect/intersect", func_0025C758__FRC8t4MatrixRC8t4Vector);

INCLUDE_ASM("intersect/intersect", func_0025C798__FRC8t4Vectorf);

INCLUDE_RODATA("intersect/intersect", D_003A78D8);

INCLUDE_RODATA("intersect/intersect", D_003A78E0);

