# func_00119220__8cBoarderfi (ai/boarder)

Rejected (coordinator, 2026-12-23): the local `roster` is only a pointer to a member of a global, nothing is loaded.
Matches with it; 98.4% with `D_0032B390.Roster.Count` in place, 98.75% with a getter for the count on tAIUnknownRoster.
Same case as func_001B16F0 (w14).

```cpp
// Descriptive name: another rider near the place this one is put at, and the plane along his way. Size 0x30.
struct tNearRider {
    /* 0x00 */ cBoarder* Rider;
    /* 0x10 */ t4Vector Side; // to the side of his way, in the ground plane
    /* 0x20 */ float Distance;
    /* 0x24 */ int IsPassed; // whether the place was moved away from him already
    /* 0x28 */ float Gap; // how far the place is from his way, to one side or the other
    /* 0x2C */ int Direction; // to which side the place was moved
};

// Puts the rider at his place on the AI path, height above the ground and in the path's direction. With avoid, beside the
// riders within 1,000 units: 200 to the side of each one's way.
void cBoarder::func_00119220(float height, int avoid)
{
    Unknown350 = Unknown57A4->getResetPos(Unknown344);
    t4Vector direction = Unknown57A4->func_00197738(Unknown344);
    float heading = EA::Math::fATan2(direction.Vector.Y, direction.Vector.X);
    if (avoid) {
        tNearRider riders[6];
        int count = 0;
        tAIUnknownRoster* roster = D_0032B390.getRoster();
        for (int i = 0; i < roster->Count; i++) {
            cBoarder* other = D_00337C58->Unknown730->func_001814A8(i);
            if (other != this && ~(other->Unknown140 - Unknown350) < 1000.0f) {
                riders[count].Rider = other;
                riders[count].IsPassed = 0;
                count++;
            }
        }
        if (count) {
            for (int i = 0; i < count; i++) {
                cBoarder* other = riders[i].Rider;
                t4Vector way = !other->Unknown150;
                t4Vector across = way % t4Vector(0.0f, 0.0f, 1.0f, 0.0f);
                t4Vector side = !across;
                riders[i].Side = side;
                riders[i].Distance = -(other->Unknown140 * side);
            }
            t4Vector offset(0.0f, 0.0f, 0.0f, 0.0f);
            int isMoved = 0;
            int last = -1;
            while (true) {
                float nearest = 200.0f;
                int index = -1;
                for (int i = 0; i < count; i++) {
                    if (!riders[i].IsPassed) {
                        float gap = (Unknown350 + offset) * riders[i].Side + riders[i].Distance;
                        if (EA::Math::fAbs(gap) < 199.0f && EA::Math::fAbs(gap) < nearest) {
                            riders[i].Gap = gap;
                            nearest = EA::Math::fAbs(gap);
                            index = i;
                        }
                    }
                }
                if (index < 0) {
                    break;
                }
                int away = 1;
                for (int i = 0; i < count; i++) {
                    if (riders[i].IsPassed) {
                        float agreement;
                        if ((riders[index].Gap >= 0.0f && away > 0) || (riders[index].Gap < 0.0f && away < 0)) {
                            if (riders[i].Direction > 0) {
                                agreement = riders[i].Side * riders[index].Side;
                            } else {
                                agreement = (-1.0f * riders[i].Side) * riders[index].Side;
                            }
                        } else {
                            if (riders[i].Direction > 0) {
                                agreement = riders[i].Side * (-1.0f * riders[index].Side);
                            } else {
                                agreement = (-1.0f * riders[i].Side) * (-1.0f * riders[index].Side);
                            }
                        }
                        if (agreement <= 0.0f) {
                            away = -1;
                        }
                    }
                }
                float amount;
                if (riders[index].Gap >= 0.0f) {
                    if (away > 0) {
                        riders[index].Direction = 1;
                        amount = 200.0f - riders[index].Gap;
                    } else {
                        riders[index].Direction = -1;
                        amount = -(riders[index].Gap + 200.0f);
                    }
                } else {
                    if (away > 0) {
                        riders[index].Direction = -1;
                        amount = -(riders[index].Gap + 200.0f);
                    } else {
                        riders[index].Direction = 1;
                        amount = 200.0f - riders[index].Gap;
                    }
                }
                last = index;
                isMoved = 1;
                offset += amount * riders[last].Side;
                riders[last].IsPassed = 1;
            }
            if (isMoved) {
                bool isBlocked = false;
                if (~offset > 800.0f) {
                    isBlocked = true;
                }
                t4Vector up(0.0f, 0.0f, height, 0.0f);
                tIntersectInfo info;
                cWorldLine line(Unknown350 + up, Unknown350 + up + offset, 0.5f, kIntPrecision_Med);
                if (func_0025AFF8(&D_00346488, &line, &info, 0) >= 0.0f) {
                    isBlocked = true;
                }
                if (!isBlocked) {
                    t4Vector way = !riders[last].Rider->Unknown150;
                    if (way * direction > 0.866f) {
                        direction = way;
                        heading = EA::Math::fATan2(direction.Vector.Y, direction.Vector.X);
                    }
                    Unknown350 += offset;
                } else {
                    func_00119D30(Unknown374 + 500.0f, height, 0);
                }
            }
        }
    }
    direction.Vector.X *= 833.33331f;
    direction.Vector.Y *= 833.33331f;
    direction.Vector.Z = 0.0f;
    if (!func_0011F430()) {
        Unknown24 = 0.0f;
    }
    func_0011CAE8(Unknown350, direction, 0, heading, height);
    if (Unknown38 >= 0) {
        D_00337C58->Unknown730->func_00181D40(Unknown38)->Unknown10->func_00173A60();
    }
}
```
