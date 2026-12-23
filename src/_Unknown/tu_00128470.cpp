#include "common.h"
#include "main/loadmodules.h"
#include "ai/ai.h"
#include "math/quat.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#endif

// Keeps a value within two limits (SSX 3's name).
static inline float bracket(float low, float value, float high)
{
    return value < low ? low : high < value ? high : value;
}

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
        Unknown1C8 = Unknown208.Vector.X;
        func_001284E0(0.0f);
        func_0011F608(0xD);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00128470", func_001284E0__8cBoarderf);
#ifdef SKIP_ASM
// Makes the rider jump, by how long the crouch lasted (SSX 3's cRider::applyJumpPop).
// 98.1%, see doc/problematic_functions.md
void cBoarder::func_001284E0(float minimum)
{
    float strength = static_cast<unsigned char>(Unknown464->Unknown13[4]) * 0.78700274f * 0.003921569f + 0.09851468f;
    float held = Unknown1C8 - Unknown208.Vector.X;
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
    float lean = Unknown214.Vector.X;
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

INCLUDE_ASM("_Unknown/tu_00128470", func_0012AE18);

INCLUDE_ASM("_Unknown/tu_00128470", func_0012B340);

INCLUDE_ASM("_Unknown/tu_00128470", func_0012BA78);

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

INCLUDE_ASM("_Unknown/tu_00128470", func_0012C070);

INCLUDE_ASM("_Unknown/tu_00128470", func_0012C088);

INCLUDE_ASM("_Unknown/tu_00128470", func_0012C0B8);
