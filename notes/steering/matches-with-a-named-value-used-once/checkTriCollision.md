Back in the source under bulletin 111: w16-onsplit 0672812e.

`SphereTree::checkTriCollision` (`_Unknown/tu_00239960`) matches with the names `edgeAB` and `edgeAC` for two edges that are used once; without them 99.8%. `edgeBC` makes no difference.

```cpp
void SphereTree::checkTriCollision(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& normal,
                                   const t4Vector& nodeCenter, int level, int node, t4Vector& hitPos, t4Vector& hitNorm)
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
        if (radius < 20.0f) {
            return;
        }
        // Big spheres can still touch the triangle's corner a or one of its edges.
        t4Vector fromA = nodeCenter - a;
        float radiusSq = radius * radius;
        float distSqA = fromA * fromA;
        if (radiusSq < distSqA) {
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
                                  (k + 1) * treeInfo->levels[level].indexOffset + node, hitPos, hitNorm);
            }
        }
        return;
    }
    float distance = planeDist - radius;
    if (distance < worstCase) {
        hitPos = normal * -distance;
        hitNorm = planePoint;
        worstCase = distance;
    }
}
```
