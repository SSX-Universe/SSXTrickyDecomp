#include "common.h"
#include "main/loadmodules.h"
#include "ai/ai.h"
#include "math/quat.h"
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
            t4Vector normal = !(Unknown2A0 + static_cast<const t4Vector&>(Unknown320) * 0.2f);
            Unknown150 += normal * pop;
        } else {
            t4Vector across = !t4Vector(Unknown2A0.Vector.X, Unknown2A0.Vector.Y, 0.0f, 0.0f);
            t4Vector slip = !(static_cast<const t4Vector&>(Unknown320) - (static_cast<const t4Vector&>(Unknown320) * across) * across);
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

INCLUDE_ASM("_Unknown/tu_00128470", func_00128AE8);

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

INCLUDE_ASM("_Unknown/tu_00128470", func_0012AE18__8cBoarder);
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

// Places the rider's bones, and turns the board to the snow (part of SSX 3's cRider::updateSkeleton).
// 97.2%, see doc/problematic_functions.md
void cBoarder::func_0012AE18()
{
    Unknown79C.func_002083D8(&Unknown4AA0);
    t4Matrix* board = getMatrices(Unknown79C.Unknown3CFC);
    if (Unknown424 == 2) {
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
// 97.1%, see doc/problematic_functions.md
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
    reinterpret_cast<t4Vector&>(Unknown330) = normal % static_cast<const t4Vector&>(Unknown320);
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
