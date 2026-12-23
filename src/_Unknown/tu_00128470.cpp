#include "common.h"
#include "main/loadmodules.h"
#include "ai/ai.h"
#include "math/quat.h"
#include "_Unknown/tu_00259030.h"
#include "intersect/worldline.h"
#include "object/objunknown346488.h"
#include "math/matrix3.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#endif

void func_00106DC0(cBoarder* rider); // empty (_Unknown/unk_00106DC0)
t4Vector func_00128A18(const t4Vector& direction, const t4Vector& other);

INCLUDE_ASM("_Unknown/tu_00128470", func_00128470__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_00128470()
{
    func_0011F610(1);
    if (Unknown428 == 10) {
        func_001284E0(0.0f);
        func_00126E30();
    } else {
        Unknown1C8 = Unknown208.X;
        func_001284E0(0.0f);
        func_0011F608(0xD);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00128470", func_001284E0__8cBoarderf);
#ifdef SKIP_ASM
// Makes the rider jump, by how long the crouch lasted (SSX 3's cRider::applyJumpPop).
void cBoarder::func_001284E0(float minimum)
{
    float strength = Unknown464->Unknown0E[9] * 0.78700274f * 0.003921569f + 0.09851468f;
    float held = Unknown1C8 - Unknown208.X;
    float pop = held < 0.0f ? 0.0f : held;
    float speed = ~Unknown150;
    pop *= pop * strength;
    if (speed < 993.4801f) {
        pop *= speed * 0.88093346f + 24.678448f;
    } else {
        pop *= 899.86835f;
    }
    if (pop < minimum) {
        pop = minimum;
    }
    bool isPipe = false;
    if (Unknown424 == 3) {
        Unknown150 += Unknown1A0 * pop;
    } else {
        float cosMin = func_00250E98(0.87266463f);
        float cosMax = func_00250E98(1.2217305f);
        float steep = (Unknown2A0.Vector.Z - cosMin) * (1.0f / (cosMax - cosMin));
        if (Unknown320.Vector.Z < 0.0f || steep < 0.0f || Unknown150.Vector.Z < 0.0f) {
            t4Vector normal = !(Unknown2A0 + Unknown320 * 0.2f);
            Unknown150 += normal * pop;
        } else {
            t4Vector across = !t4Vector(Unknown2A0.Vector.X, Unknown2A0.Vector.Y, 0.0f, 0.0f);
            t4Vector slip = !(Unknown320 - (Unknown320 * across) * across);
            float sinMin = func_00250D60(0.0f);
            float sinMax = func_00250D60(0.34906584f);
            float blend = steep * (slip.Vector.Z - sinMin) * (1.0f / (sinMax - sinMin));
            blend = bracket(0.0f, blend, 0.9f);
            isPipe = true;
            float rest = 1.0f - blend;
            t4Vector normal = !(rest * Unknown2A0 + blend * slip);
            Unknown150 = (rest * Unknown150 + (blend * speed) * slip) * 0.5f + normal * pop;
        }
    }
    func_0011B018(Unknown5820.func_00156618(Unknown1B4 != Unknown464->Unknown40, Unknown1DC, isPipe, 0));
}
#endif

INCLUDE_ASM("_Unknown/tu_00128470", func_00128A18__FRC8t4VectorT0);
#ifdef SKIP_ASM
// The way up of a surface along direction; other when direction is vertical.
t4Vector func_00128A18(const t4Vector& direction, const t4Vector& other)
{
    t4Vector side = direction % t4Vector(0.0f, 0.0f, 1.0f, 0.0f);
    float length = ~side;
    if (length > 0.0001f) {
        side /= length;
        return direction % side;
    }
    return other;
}
#endif

INCLUDE_ASM("_Unknown/tu_00128470", func_00128AE8__8cBoarder);
#ifdef SKIP_ASM
// Finds the surface under the board: its type, normal and height, and the axes along it. False in the air.
// 89.0%, see doc/problematic_functions.md
bool cBoarder::func_00128AE8()
{
    tIntersectInfo info;
    t4Vector start = Unknown140 + (Unknown464->Unknown60 * Unknown244.Vector.X) * Unknown330;
    t4Vector above = start + -100.0f * Unknown2A0;
    t4Vector below = start + 200.0f * Unknown2A0;
    cWorldLine line(above, below, 0.5f, kIntPrecision_High);
    if (func_0025AFF8(&D_00346488, &line, &info, reinterpret_cast<tIntHint*>(&Unknown430)) < 0.0f) {
        Unknown2A0 = t4Vector(0.0f, 0.0f, 1.0f, 0.0f);
        Unknown320 = !(Unknown180 - (Unknown180 * Unknown2A0) * Unknown2A0);
        Unknown330 = Unknown2A0 % Unknown320;
        Unknown2B0 = Unknown180;
        Unknown2E0 = tUnknown2E0_3;
        return false;
    }
    if (Unknown290 != info.Stype) {
        Unknown290 = info.Stype;
        Unknown29C = 0x80000001;
    } else if (Unknown29C >= 0) {
        Unknown29C = 0;
    }
    Unknown2A0 = info.Inorm;
    Unknown2D0 = info.Ipos;
    Unknown320 = !(Unknown180 - (Unknown180 * Unknown2A0) * Unknown2A0);
    Unknown330 = Unknown2A0 % Unknown320;
    Unknown1BC = (start - info.Ipos) * Unknown2A0;
    Unknown2B0 = func_00128A18(Unknown2A0, Unknown180);
    Unknown2E0 = static_cast<tUnknown2E0>(info.HitType);
    return true;
}
#endif

INCLUDE_ASM("_Unknown/tu_00128470", func_00128E20__8cBoarder);
#ifdef SKIP_ASM
// Turns the rider to the start's direction.
void cBoarder::func_00128E20()
{
    identity(reinterpret_cast<tquat&>(Unknown170));
    func_00128E90(t4Vector(0.0f, 0.0f, 1.0f, 0.0f), -1.5707964f);
}
#endif

INCLUDE_ASM("_Unknown/tu_00128470", func_00128E90__8cBoarderRC8t4Vectorf);
#ifdef SKIP_ASM
// SSX 3's cRider::rotateOrientation: turns the rider about axis.
void cBoarder::func_00128E90(const t4Vector& axis, float angle)
{
    float sine;
    float cosine;
    func_00250C10(angle * 0.5f, &sine, &cosine);
    reinterpret_cast<tquat&>(Unknown170) = multiply(tquat(cosine, sine * axis.Vector.X, sine * axis.Vector.Y, sine * axis.Vector.Z),
                            reinterpret_cast<const tquat&>(Unknown170));
    func_00129008();
}
#endif

INCLUDE_ASM("_Unknown/tu_00128470", func_00129008__8cBoarder);
#ifdef SKIP_ASM
// SSX 3's cRider::updateOrientationImplicit: makes the axes of the rotation.
// 99.2%, see doc/problematic_functions.md
void cBoarder::func_00129008()
{
    reinterpret_cast<tquat&>(Unknown170).normalize();
    const tquat& rotation = reinterpret_cast<const tquat&>(Unknown170);
    Unknown190 = rotation.xform(t4Vector(1.0f, 0.0f, 0.0f, 0.0f));
    Unknown180 = rotation.xform(t4Vector(0.0f, 1.0f, 0.0f, 0.0f));
    Unknown1A0 = rotation.xform(t4Vector(0.0f, 0.0f, 1.0f, 0.0f));
    Unknown1B0 = EA::Math::fATan2(Unknown180.Vector.Y, Unknown180.Vector.X);
}
#endif

INCLUDE_ASM("_Unknown/tu_00128470", func_00129500__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_00129500()
{
    float lean = Unknown214.X;
    if (Unknown424 == 3) {
        Unknown244.RateSlide(0.0f, 66.666664f);
    } else {
        float speed = ~Unknown150 * 0.69444442f;
        float target = lean * -60.0f;
        if (speed < 1.0f) {
            target *= speed;
        }
        Unknown244.RateSlide(target, 66.666664f);
    }
    Unknown2C0 = !(Unknown2C0 + Unknown2A0 * 0.5f);
}
#endif

INCLUDE_ASM("_Unknown/tu_00128470", func_00129628__8cBoarder);
#ifdef SKIP_ASM
// SSX 3's t4Matrix::setRotation.
static inline void setRotation(t4Matrix& matrix, const t4Vector& axis, float angle)
{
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
    matrix.Rows[0].Vector.X = tx * axis.Vector.X + c;
    matrix.Rows[1].Vector.X = tx * axis.Vector.Y + sz;
    matrix.Rows[2].Vector.X = tx * axis.Vector.Z - sy;
    matrix.Rows[3].Vector.X = 0.0f;
    matrix.Rows[0].Vector.Y = ty * axis.Vector.X - sz;
    matrix.Rows[1].Vector.Y = ty * axis.Vector.Y + c;
    matrix.Rows[2].Vector.Y = ty * axis.Vector.Z + sx;
    matrix.Rows[3].Vector.Y = 0.0f;
    matrix.Rows[0].Vector.Z = tz * axis.Vector.X + sy;
    matrix.Rows[1].Vector.Z = tz * axis.Vector.Y - sx;
    matrix.Rows[2].Vector.Z = tz * axis.Vector.Z + c;
    matrix.Rows[3].Vector.Z = 0.0f;
    matrix.Rows[0].Vector.W = 0.0f;
    matrix.Rows[1].Vector.W = 0.0f;
    matrix.Rows[2].Vector.W = 0.0f;
    matrix.Rows[3].Vector.W = 1.0f;
}

// SSX 3's t4Matrix::preRotate: turns the matrix about its own place.
static inline void preRotate(t4Matrix& matrix, const t4Vector& axis, float angle)
{
    t4Matrix old(matrix);
    t4Vector offset;
    offset = old.Rows[3];
    old.Rows[3] = t4Vector(0.0f, 0.0f, 0.0f, 1.0f);
    setRotation(matrix, axis, angle);
    matrix.Rows[3] = offset;
    matrix *= old;
}

// Descriptive name.
static inline t4Matrix* getMatrices(cAIUnknown3CF8* bones)
{
    return bones ? bones->Unknown4 : 0;
}

// Descriptive name: the turn of a quaternion as a matrix.
static inline void setRotation(t4Matrix& matrix, const tquat& q)
{
    float x2 = q.V.Vector.X + q.V.Vector.X;
    float y2 = q.V.Vector.Y + q.V.Vector.Y;
    float z2 = q.V.Vector.Z + q.V.Vector.Z;
    float xx = q.V.Vector.X * x2;
    float yy = q.V.Vector.Y * y2;
    float zz = q.V.Vector.Z * z2;
    float xy = q.V.Vector.X * y2;
    float xz = q.V.Vector.X * z2;
    float yz = q.V.Vector.Y * z2;
    float wx = q.W * x2;
    float wy = q.W * y2;
    float wz = q.W * z2;
    matrix.Rows[0].Vector.X = 1.0f - yy - zz;
    matrix.Rows[1].Vector.X = xy - wz;
    matrix.Rows[2].Vector.X = xz + wy;
    matrix.Rows[3].Vector.X = 0.0f;
    matrix.Rows[0].Vector.Y = xy + wz;
    matrix.Rows[1].Vector.Y = 1.0f - xx - zz;
    matrix.Rows[2].Vector.Y = yz - wx;
    matrix.Rows[3].Vector.Y = 0.0f;
    matrix.Rows[0].Vector.Z = xz - wy;
    matrix.Rows[1].Vector.Z = yz + wx;
    matrix.Rows[2].Vector.Z = 1.0f - xx - yy;
    matrix.Rows[3].Vector.Z = 0.0f;
    matrix.Rows[0].Vector.W = 0.0f;
    matrix.Rows[1].Vector.W = 0.0f;
    matrix.Rows[2].Vector.W = 0.0f;
    matrix.Rows[3].Vector.W = 1.0f;
}

// SSX 3's t4Matrix::rotate.
static inline void rotate(t4Matrix& matrix, const t4Vector& axis, float angle)
{
    t4Matrix rotation;
    setRotation(rotation, axis, angle);
    matrix *= rotation;
}

// Descriptive name: replaces the turn of a matrix and leaves its place.
static inline void set3Matrix(t4Matrix& matrix, const t3Matrix& rotation)
{
    matrix.Rows[0].Vector.X = rotation.M[0][0];
    matrix.Rows[0].Vector.Y = rotation.M[0][1];
    matrix.Rows[0].Vector.Z = rotation.M[0][2];
    matrix.Rows[1].Vector.X = rotation.M[1][0];
    matrix.Rows[1].Vector.Y = rotation.M[1][1];
    matrix.Rows[1].Vector.Z = rotation.M[1][2];
    matrix.Rows[2].Vector.X = rotation.M[2][0];
    matrix.Rows[2].Vector.Y = rotation.M[2][1];
    matrix.Rows[2].Vector.Z = rotation.M[2][2];
}

// Descriptive name: sets one row of a matrix.
static inline void setRow(t4Matrix& matrix, int row, t4Vector value)
{
    t4Vector v = value;
    matrix.Rows[row] = v;
}

// Makes the rider's matrix from his rotation and place, places the board and the feet with it, and finds the four
// corners of the board.
// 99.9%, see doc/problematic_functions.md
void cBoarder::func_00129628()
{
    setRotation(Unknown4AA0, reinterpret_cast<const tquat&>(Unknown170));
    t4Matrix& matrix = Unknown4AA0;
    if (Unknown214.Vector.X != 0.0f && Unknown424 != 3) {
        if (Unknown420 == 2) {
            rotate(Unknown4AA0, t4Vector(0.0f, 1.0f, 0.0f, 0.0f), Unknown214.Vector.X * 1.13446403f);
        } else if (Unknown420 == 0) {
            rotate(Unknown4AA0, t4Vector(0.0f, 1.0f, 0.0f, 0.0f), Unknown214.Vector.X * 0.87266463f);
        } else {
            rotate(Unknown4AA0, t4Vector(0.0f, 1.0f, 0.0f, 0.0f), Unknown214.Vector.X * 0.87266463f);
        }
    }
    setRow(matrix, 3, Unknown140 + Unknown308 * Unknown2C0 + Unknown464->Unknown60 * Unknown244.Vector.X * Unknown330);
    if (Unknown1D0 != 0.0f || Unknown1D4 != 0.0f) {
        float height = Unknown79C.getSkeleton(Unknown79C.Unknown3D3C)->getMiddle().Vector.Z;
        matrix.translate(t4Vector(0.0f, 0.0f, height, 1.0f));
        rotate(Unknown4AA0, t4Vector(0.0f, 0.0f, 1.0f, 0.0f), Unknown1D0);
        rotate(matrix, t4Vector(1.0f, 0.0f, 0.0f, 0.0f), Unknown1D4);
        Unknown4AA0.translate(t4Vector(0.0f, 0.0f, -height, 1.0f));
    }
    t4Vector center(Unknown79C.getSkeleton(Unknown79C.Unknown3D3C)->getMiddle(), 1.0f);
    func_0012AE18(Unknown30C);
    if (Unknown464->Unknown78) {
        t4Vector before = Unknown4AA0 * center;
        rotate(Unknown4AA0, t4Vector(0.0f, 0.0f, 1.0f, 0.0f), -Unknown168);
        t4Vector after = Unknown4AA0 * center;
        setRow(matrix, 3, getRow(matrix, 3) + before - after);
    }
    int sequence = Unknown46C0.func_0015FDD0(0);
    if ((Unknown428 != 1 || sequence == 0x1FC) && sequence != 0x291 && sequence != 0x2AB && Unknown46C0.func_0015EEC0(0) != 0x10) {
        t4Vector place = center;
        if (Unknown424 == 2 || Unknown424 == 4) {
            place += Unknown2C0 * Unknown1C0 * Unknown464->Unknown60;
        }
        t4Vector first;
        t4Vector second;
        if (Unknown464->Unknown78) {
            if (Unknown424 == 2 || Unknown424 == 3) {
                float sine;
                float cosine;
                func_00250C10(Unknown164 * (-0.00785398204f / Unknown464->Unknown60), &sine, &cosine);
                t4Vector base = Unknown140 - getRow(Unknown4AA0, 3);
                base = getRow(matrix, 3) + base * Unknown1A0 * Unknown1A0;
                float width = Unknown464->Unknown60 * 15.0f;
                float reach = Unknown464->Unknown60 * 60.0f;
                float lift = Unknown464->Unknown60 * 25.0f;
                first = base + width * Unknown190 + reach * bracket(-0.8f, cosine, 0.8f) * Unknown180 +
                        lift * (sine < 0.1f ? 0.1f : sine) * Unknown1A0;
                second = base - width * Unknown190 - reach * bracket(-0.8f, cosine, 0.8f) * Unknown180 -
                         lift * (0.1f < sine ? 0.1f : sine) * Unknown1A0;
                Unknown4AA0.translate(place - center + t4Vector(0.0f, 0.0f, 0.0f, 1.0f));
                Unknown79C.func_002083F8(&Unknown4AA0, &first, &second);
            } else {
                Unknown4AA0.translate(place - center + t4Vector(0.0f, 0.0f, 0.0f, 1.0f));
                Unknown79C.func_002083E8(&Unknown4AA0);
            }
            t4Matrix* bones = getMatrices(Unknown79C.Unknown3CF8);
            rotate(bones[4], t4Vector(1.0f, 0.0f, 0.0f, 0.0f), Unknown168);
            t4Matrix* board = getMatrices(Unknown79C.Unknown3CFC);
            setRow(*board, 3, getRow(*board, 3) - 15.0f * getRow(*board, 1) + 30.0f * getRow(*board, 0));
        } else {
            Unknown4AA0.translate(place - center + t4Vector(0.0f, 0.0f, 0.0f, 1.0f));
            first = Unknown79C.func_00208398(1, 1, &Unknown4A60);
            second = Unknown79C.func_00208398(1, 0, &Unknown4A60);
            Unknown79C.func_002083F8(&Unknown4AA0, &first, &second);
            t4Matrix* bones = getMatrices(Unknown79C.Unknown3CF8);
            t4Matrix* board = getMatrices(Unknown79C.Unknown3CFC);
            set3Matrix(bones[15], as3Matrix(*board) * Unknown3D0);
            set3Matrix(bones[18], as3Matrix(*board) * Unknown3F4);
        }
    } else {
        Unknown79C.func_002083E8(&Unknown4AA0);
    }
    Unknown4AA0.translate(center);
    const t4Matrix& board = Unknown4A60;
    t4Vector middle = getRow(Unknown4A60, 3);
    float front;
    float back;
    float half;
    if (Unknown420 == 0) {
        front = 96.0936813f;
        back = 98.0285797f;
        half = 16.2265091f;
    } else if (Unknown420 == 1) {
        front = 84.922966f;
        back = 84.0726318f;
        half = 16.2327843f;
    } else {
        front = 114.155472f;
        back = 124.238388f;
        half = 15.9989929f;
    }
    if (Unknown464->Unknown40) {
        float swap = front;
        front = back;
        back = swap;
    }
    t4Vector tip = middle + front * Unknown464->Unknown60 * getRow(Unknown4A60, 0);
    t4Vector tail = middle - back * Unknown464->Unknown60 * getRow(Unknown4A60, 0);
    t4Vector side = half * Unknown464->Unknown60 * getRow(board, 2);
    Unknown5760.Rows[0] = tip + side;
    Unknown5760.Rows[1] = tip - side;
    Unknown5760.Rows[2] = tail + side;
    Unknown5760.Rows[3] = tail - side;
}
#endif

INCLUDE_ASM("_Unknown/tu_00128470", func_0012AE18__8cBoarderf);
#ifdef SKIP_ASM
// Places the rider's bones, and turns the board to the snow (part of SSX 3's cRider::updateSkeleton).
void cBoarder::func_0012AE18(float)
{
    Unknown79C.func_002083D8(&Unknown4AA0);
    t4Matrix* board = getMatrices(Unknown79C.Unknown3CFC);
    float align = 1.0f; // SSX 3 makes this a member (BoardAlign), and tests it here too
    if (align != 0.0f && Unknown424 == 2) {
        t4Vector side;
        side = board->Rows[0];
        t4Vector axis = Unknown2C0 % side;
        float sine = ~axis;
        if (sine > 1e-8f) {
            axis /= sine;
            if (sine > 0.99999f) {
                sine = 0.99999f;
            }
            if (Unknown2C0 * side > 0.0f) {
                preRotate(*board, axis, -EA::Math::fACos(sine));
            } else {
                preRotate(*board, axis, EA::Math::fACos(sine));
            }
        }
        if (Unknown1CC > 0.0f) {
            board->translate(t4Vector(0.0f, 0.0f, 0.0f, 1.0f) + Unknown2A0 * Unknown1CC);
        }
    }
    Unknown4A60 = *board;
}
#endif

INCLUDE_ASM("_Unknown/tu_00128470", func_0012B340__8cBoarderR8t4VectorT1fi);
#ifdef SKIP_ASM
// Descriptive names: a place and a velocity, or how fast the two change.
struct tFlight {
    tFlight() {}
    tFlight(const t4Vector& place, const t4Vector& velocity) : Place(place), Velocity(velocity) {}
    tFlight operator+(const tFlight& other) const { return tFlight(Place + other.Place, Velocity + other.Velocity); }
    tFlight operator*(float scale) const { return tFlight(Place * scale, Velocity * scale); }
    tFlight operator/(float divisor) const { return tFlight(Place / divisor, Velocity / divisor); }

    /* 0x00 */ t4Vector Place;
    /* 0x10 */ t4Vector Velocity;
};

// Descriptive name: the change of a rider in the air. Drag on the horizontal velocity, and a weaker gravity while rising
// (what SSX 3's cAirPredictor::simOneTick does in one step).
static inline void getChange(const tFlight& flight, tFlight& change)
{
    float gravity = -1900.83594f;
    if (flight.Velocity.Vector.Z > 0.0f) {
        gravity = -850.241394f;
    }
    change.Place = flight.Velocity;
    t4Vector fall(0.0f, 0.0f, gravity, 0.0f);
    t4Vector drag(flight.Velocity.Vector.X * -0.200024784f, flight.Velocity.Vector.Y * -0.200024784f, 0.0f, 0.0f);
    change.Velocity = fall + drag;
}

// Flies the rider for a time (Runge-Kutta, in steps of 0.2 s if fine). Not fine, each round takes the whole time as its
// step, as retail does.
// 98.7%, see doc/problematic_functions.md
void cBoarder::func_0012B340(t4Vector& position, t4Vector& velocity, float time, int fine)
{
    Unknown1C4 = 3347.22217f;
    float step = time;
    while (time > 0.0f) {
        if (fine) {
            step = time > 0.2f ? 0.2f : time;
        }
        tFlight change1;
        tFlight change2;
        tFlight change3;
        tFlight change4;
        tFlight flight(position, velocity);
        getChange(flight, change1);
        change1 = change1 * step;
        getChange(flight + change1 / 2.0f, change2);
        change2 = change2 * step;
        getChange(flight + change2 / 2.0f, change3);
        change3 = change3 * step;
        getChange(flight + change3, change4);
        change4 = change4 * step;
        flight = flight + (change1 + change4) / 6.0f + (change2 + change3) / 3.0f;
        position = flight.Place;
        velocity = flight.Velocity;
        float speed = ~velocity;
        if (speed > Unknown1C4) {
            velocity *= Unknown1C4 / speed;
        }
        time -= 0.2f;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00128470", func_0012BA78__8cBoarderRC8t4VectorRfT2);
#ifdef SKIP_ASM
// Descriptive name: whether a rail or a wall isn't what the rider touched.
static inline bool isLandable(int surface)
{
    return surface != 6 && surface != 10;
}

// Whether the rider lands on his feet; gives how far the board is off the snow's direction and off its way up.
// 98.6%, see doc/problematic_functions.md
bool cBoarder::func_0012BA78(const t4Vector& normal, float& angle, float& turn)
{
    cAIUnknown46C0* sequences = &Unknown46C0;
    if (sequences->func_0015EEC0(0) == 0xE || sequences->func_0015EEC0(0) == 0xF || sequences->func_0015EEC0(0) == 0x10) {
        if (!sequences->func_0015FFB8(4, 0)) {
            return false;
        }
    }
    if (!isLandable(Unknown290)) {
        return false;
    }
    if (Unknown290 == 0) {
        return false;
    }
    func_0011F608(1);
    static_cast<t4Vector&>(Unknown320) = !(Unknown180 - (Unknown180 * normal) * normal);
    reinterpret_cast<t4Vector&>(Unknown330) = normal % Unknown320;
    t4Vector direction = !Unknown150;
    direction = !(direction - (direction * Unknown1A0) * Unknown1A0);
    angle = EA::Math::fACos(bracket(-0.9999999f, Unknown180 * direction, 0.9999999f));
    turn = -EA::Math::fATan2(Unknown180 * normal, Unknown1A0 * normal);
    float landing = turn;
    if (EA::Math::fAbs(angle) > 1.5707964f) {
        landing = -landing;
    }
    landing *= static_cast<unsigned char>(Unknown464->Unknown13[3]) * -1.0374061f * 0.003921569f + 2.0408039f;
    if (landing <= 2.6840878f && landing >= -2.9678249f) {
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("_Unknown/tu_00128470", func_0012BEE0__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_0012BEE0()
{
    if (Unknown428 == 0xF) {
        func_0011F608(1);
    }
    func_00106DC0(this);
    if (Unknown1DC == 3 || Unknown1DC == 4) {
        if (Unknown420 == 2 && Unknown464->Unknown40 != 0) {
            Unknown46C0.setHeadingOffset(3.1415927f);
        } else {
            Unknown46C0.setHeadingOffset(0.0f);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00128470", _GLOBAL_$I$func_00128470__8cBoarder);

INCLUDE_ASM("_Unknown/tu_00128470", func_0012C070__FP8t4Vectorffff);
#ifdef SKIP_ASM
t4Vector* func_0012C070(t4Vector* vector, float x, float y, float z, float w)
{
    vector->Vector.X = x;
    vector->Vector.Y = y;
    vector->Vector.Z = z;
    vector->Vector.W = w;
    return vector;
}
#endif

INCLUDE_ASM("_Unknown/tu_00128470", func_0012C088__FRC8t4Vectorf);
#ifdef SKIP_ASM
t4Vector func_0012C088(const t4Vector& vector, float scale)
{
    return vector * scale;
}
#endif

INCLUDE_ASM("_Unknown/tu_00128470", func_0012C0B8__FRC8t3Vectorf);
#ifdef SKIP_ASM
t3Vector func_0012C0B8(const t3Vector& vector, float scale)
{
    return vector * scale;
}
#endif
