#include "common.h"
#ifdef SKIP_ASM
// The order is retail's: its .rodata has the type names of these headers' classes, the last declared first.
#include "ai/motionstates.h"
#include "bx/appman.h"
#include "util/menu.h"
#include "ai/boardercache.h"
#include "main/lessonman.h"
#include "ai/boarderhandler.h"
#include "_Unknown/tu_00201B50.h"
#include "ai/aistatehandler.h"
#include "ai/ai.h"
#include "main/loadmodules.h"
#include "math/quat.h"
#include "_Unknown/tu_00257DC0.h"
#include "intersect/worldline.h"
#include "math/matrix3.h"
#include "ui/overlaycolours.h"
#include "object/railmannode.h"
#include "object/scriptnode.h"
#include "sound/soundsys.h"
#include "sound/asyncsys.h"

void func_00106DC0(cBoarder* rider); // empty (_Unknown/unk_00106DC0)
t4Vector func_00128A18(const t4Vector& direction, const t4Vector& other);
#endif

INCLUDE_ASM("_Unknown/tu_00128470", func_00128470__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_00128470()
{
    setMotionState(1);
    if (ControlState == CS_Jump) {
        applyJumpPop(0.0f);
        leavePrewind();
    } else {
        Unknown1C8 = Crouch.X;
        applyJumpPop(0.0f);
        setControlState(CS_NaturalAir);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00128470", applyJumpPop__8cBoarderf);
#ifdef SKIP_ASM
// Makes the rider jump, by how long the crouch lasted (SSX 3's cRider::applyJumpPop).
void cBoarder::applyJumpPop(float minimum)
{
    float strength = Entry->Stats[9] * 0.78700274f * 0.003921569f + 0.09851468f;
    float held = Unknown1C8 - Crouch.X;
    float pop = held < 0.0f ? 0.0f : held;
    float speed = ~Velocity;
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
    if (MotionState == 3) {
        Velocity += Up * pop;
    } else {
        float cosMin = fCos(0.87266463f);
        float cosMax = fCos(1.2217305f);
        float steep = (GroundNormal.Vector.Z - cosMin) * (1.0f / (cosMax - cosMin));
        if (SlipDir.Vector.Z < 0.0f || steep < 0.0f || Velocity.Vector.Z < 0.0f) {
            t4Vector normal = !(GroundNormal + SlipDir * 0.2f);
            Velocity += normal * pop;
        } else {
            t4Vector across = !t4Vector(GroundNormal.Vector.X, GroundNormal.Vector.Y, 0.0f, 0.0f);
            t4Vector slip = !(SlipDir - (SlipDir * across) * across);
            float sinMin = fSin(0.0f);
            float sinMax = fSin(0.34906584f);
            float blend = steep * (slip.Vector.Z - sinMin) * (1.0f / (sinMax - sinMin));
            blend = bracket(0.0f, blend, 0.9f);
            isPipe = true;
            float rest = 1.0f - blend;
            t4Vector normal = !(rest * GroundNormal + blend * slip);
            Velocity = (rest * Velocity + (blend * speed) * slip) * 0.5f + normal * pop;
        }
    }
    flagEventBoostPowerUp(RiderMetrix.evTakeoff(IsRidingFakie != Entry->IsGoofy, RailslideMode, isPipe, 0));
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

INCLUDE_ASM("_Unknown/tu_00128470", updateGround__8cBoarder);
#ifdef SKIP_ASM
// Finds the surface under the board: its type, normal and height, and the axes along it. False in the air.
bool cBoarder::updateGround()
{
    tIntersectInfo info;
    t4Vector start = Position + (Entry->Scale * Unknown244.X) * DigDir;
    t4Vector above = start + -100.0f * GroundNormal;
    t4Vector below = start + 200.0f * GroundNormal;
    cWorldLine line(above, below, 0.5f, kIntPrecision_High);
    if (terrainIntersect(&gCourseData, &line, &info, reinterpret_cast<tIntHint*>(&Unknown430)) < 0.0f) {
        GroundNormal = t4Vector(0.0f, 0.0f, 1.0f, 0.0f);
        SlipDir = !(Forward - (Forward * GroundNormal) * GroundNormal);
        DigDir = GroundNormal % SlipDir;
        Unknown2B0 = Forward;
        HitType = tUnknown2E0_3;
        return false;
    }
    if (SurfaceType != info.Stype) {
        SurfaceType = info.Stype;
        Unknown29C = 0x80000001;
    } else if (Unknown29C >= 0) {
        Unknown29C = 0;
    }
    GroundNormal = info.Inorm;
    SurfacePos = info.Ipos;
    SlipDir = !(Forward - (Forward * GroundNormal) * GroundNormal);
    DigDir = GroundNormal % SlipDir;
    SnowOffset = (start - info.Ipos) * GroundNormal;
    Unknown2B0 = func_00128A18(GroundNormal, Forward);
    HitType = static_cast<tUnknown2E0>(info.HitType);
    return true;
}
#endif

INCLUDE_ASM("_Unknown/tu_00128470", resetOrientation__8cBoarder);
#ifdef SKIP_ASM
// Turns the rider to the start's direction.
void cBoarder::resetOrientation()
{
    identity(reinterpret_cast<tquat&>(Rotation));
    rotateOrientation(t4Vector(0.0f, 0.0f, 1.0f, 0.0f), -1.5707964f);
}
#endif

INCLUDE_ASM("_Unknown/tu_00128470", rotateOrientation__8cBoarderRC8t4Vectorf);
#ifdef SKIP_ASM
// SSX 3's cRider::rotateOrientation: turns the rider about axis.
void cBoarder::rotateOrientation(const t4Vector& axis, float angle)
{
    float sine;
    float cosine;
    fSinCos(angle * 0.5f, &sine, &cosine);
    reinterpret_cast<tquat&>(Rotation) =
        multiply(tquat(cosine, sine * axis.Vector.X, sine * axis.Vector.Y, sine * axis.Vector.Z),
                            reinterpret_cast<const tquat&>(Rotation));
    updateOrientationImplicit();
}
#endif

INCLUDE_ASM("_Unknown/tu_00128470", updateOrientationImplicit__8cBoarder);
#ifdef SKIP_ASM
// SSX 3's cRider::updateOrientationImplicit: makes the axes of the rotation.
void cBoarder::updateOrientationImplicit()
{
    reinterpret_cast<tquat&>(Rotation).normalize();
    const tquat& rotation = reinterpret_cast<const tquat&>(Rotation);
    Side = rotation.xform(t4Vector(1.0f, 0.0f, 0.0f, 0.0f));
    Forward = rotation.xform(t4Vector(0.0f, 1.0f, 0.0f, 0.0f));
    Up = rotation.xform(t4Vector(0.0f, 0.0f, 1.0f, 0.0f));
    Heading = EA::Math::fATan2(Forward.Vector.Y, Forward.Vector.X);
}
#endif

INCLUDE_ASM("_Unknown/tu_00128470", func_00129500__8cBoarder);
#ifdef SKIP_ASM
void cBoarder::func_00129500()
{
    float lean = Lean.X;
    if (MotionState == 3) {
        Unknown244.RateSlide(0.0f, 66.666664f);
    } else {
        float speed = ~Velocity * 0.69444442f;
        float target = lean * -60.0f;
        if (speed < 1.0f) {
            target *= speed;
        }
        Unknown244.RateSlide(target, 66.666664f);
    }
    DampGroundNormal = !(DampGroundNormal + GroundNormal * 0.5f);
}
#endif

INCLUDE_ASM("_Unknown/tu_00128470", func_00129628__8cBoarder);
#ifdef SKIP_ASM
// SSX 3's t4Matrix::setRotation.
static inline void setRotation(t4Matrix& matrix, const t4Vector& axis, float angle)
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
static inline t4Matrix* getMatrices(cUnknown205018* bones)
{
    return bones ? bones->Matrices : 0;
}

// Descriptive name: the turn of a quaternion as a matrix.
static inline void setRotation(t4Matrix& matrix, const tquat& q)
{
    float x2 = q.X + q.X;
    float y2 = q.Y + q.Y;
    float z2 = q.Z + q.Z;
    float xx = q.X * x2;
    float yy = q.Y * y2;
    float zz = q.Z * z2;
    float xy = q.X * y2;
    float xz = q.X * z2;
    float yz = q.Y * z2;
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
    matrix.Rows[0].Vector.X = rotation.Matrix.M[0][0];
    matrix.Rows[0].Vector.Y = rotation.Matrix.M[0][1];
    matrix.Rows[0].Vector.Z = rotation.Matrix.M[0][2];
    matrix.Rows[1].Vector.X = rotation.Matrix.M[1][0];
    matrix.Rows[1].Vector.Y = rotation.Matrix.M[1][1];
    matrix.Rows[1].Vector.Z = rotation.Matrix.M[1][2];
    matrix.Rows[2].Vector.X = rotation.Matrix.M[2][0];
    matrix.Rows[2].Vector.Y = rotation.Matrix.M[2][1];
    matrix.Rows[2].Vector.Z = rotation.Matrix.M[2][2];
}

// Makes the rider's matrix from his rotation and place, places the board and the feet with it, and finds the four
// corners of the board.
void cBoarder::func_00129628()
{
    setRotation(RiderMatrix, reinterpret_cast<const tquat&>(Rotation));
    if (Lean.X != 0.0f && MotionState != 3) {
        if (BoardKind == 2) {
            rotate(RiderMatrix, t4Vector(0.0f, 1.0f, 0.0f, 0.0f), Lean.X * 1.13446403f);
        } else if (BoardKind == 0) {
            rotate(RiderMatrix, t4Vector(0.0f, 1.0f, 0.0f, 0.0f), Lean.X * 0.87266463f);
        } else {
            rotate(RiderMatrix, t4Vector(0.0f, 1.0f, 0.0f, 0.0f), Lean.X * 0.87266463f);
        }
    }
    RiderMatrix.setOffset(Position + Unknown308 * DampGroundNormal + Entry->Scale * Unknown244.X * DigDir);
    if (SpinAngle != 0.0f || FlipAngle != 0.0f) {
        float height = Model.getSkeleton(Model.PartSkeletons[0])->getMiddle().Vector.Z;
        RiderMatrix.translate(t4Vector(0.0f, 0.0f, height, 1.0f));
        rotate(RiderMatrix, t4Vector(0.0f, 0.0f, 1.0f, 0.0f), SpinAngle);
        rotate(RiderMatrix, t4Vector(1.0f, 0.0f, 0.0f, 0.0f), FlipAngle);
        RiderMatrix.translate(t4Vector(0.0f, 0.0f, -height, 1.0f));
    }
    t4Vector center(Model.getSkeleton(Model.PartSkeletons[0])->getMiddle(), 1.0f);
    func_0012AE18(Unknown30C);
    if (Entry->Unknown78) {
        t4Vector before = RiderMatrix * center;
        rotate(RiderMatrix, t4Vector(0.0f, 0.0f, 1.0f, 0.0f), -Unknown168);
        t4Vector after = RiderMatrix * center;
        RiderMatrix.setOffset(RiderMatrix.getOffset() + before - after);
    }
    int sequence = RiderAnim.getCurrentAnimID(0);
    if ((ControlState != CS_Void || sequence == 0x1FC) && sequence != 0x291 && sequence != 0x2AB &&
        RiderAnim.getCurrentAnimCategory(0) != 0x10) {
        t4Vector place = center;
        if (MotionState == 2 || MotionState == 4) {
            place += DampGroundNormal * KneeOffset * Entry->Scale;
        }
        t4Vector first;
        t4Vector second;
        if (Entry->Unknown78) {
            if (MotionState == 2 || MotionState == 3) {
                float sine;
                float cosine;
                fSinCos(Unknown164 * (-0.00785398204f / Entry->Scale), &sine, &cosine);
                t4Vector base = Position - RiderMatrix.getOffset();
                base = RiderMatrix.getOffset() + base * Up * Up;
                float width = Entry->Scale * 15.0f;
                float reach = Entry->Scale * 60.0f;
                float lift = Entry->Scale * 25.0f;
                first = base + width * Side + reach * bracket(-0.8f, cosine, 0.8f) * Forward +
                        lift * (sine < 0.1f ? 0.1f : sine) * Up;
                second = base - width * Side - reach * bracket(-0.8f, cosine, 0.8f) * Forward -
                         lift * (0.1f < sine ? 0.1f : sine) * Up;
                RiderMatrix.translate(place - center + t4Vector(0.0f, 0.0f, 0.0f, 1.0f));
                Model.poseBodyWithIK(&RiderMatrix, &first, &second);
            } else {
                RiderMatrix.translate(place - center + t4Vector(0.0f, 0.0f, 0.0f, 1.0f));
                Model.poseBody(&RiderMatrix);
            }
            t4Matrix* bones = getMatrices(Model.Parts[0]);
            rotate(bones[4], t4Vector(1.0f, 0.0f, 0.0f, 0.0f), Unknown168);
            t4Matrix* board = getMatrices(Model.Parts[1]);
            board->setOffset(board->getOffset() - 15.0f * board->getYAxis() + 30.0f * board->getXAxis());
        } else {
            RiderMatrix.translate(place - center + t4Vector(0.0f, 0.0f, 0.0f, 1.0f));
            first = Model.transformHotSpot(1, 1, &BoardMatrix);
            second = Model.transformHotSpot(1, 0, &BoardMatrix);
            Model.poseBodyWithIK(&RiderMatrix, &first, &second);
            t4Matrix* bones = getMatrices(Model.Parts[0]);
            t4Matrix* board = getMatrices(Model.Parts[1]);
            set3Matrix(bones[15], as3Matrix(*board) * Unknown3D0);
            set3Matrix(bones[18], as3Matrix(*board) * Unknown3F4);
        }
    } else {
        Model.poseBody(&RiderMatrix);
    }
    RiderMatrix.translate(center);
    const t4Matrix& board = BoardMatrix;
    t4Vector middle = BoardMatrix.getOffset();
    float front;
    float back;
    float half;
    if (BoardKind == 0) {
        front = 96.0936813f;
        back = 98.0285797f;
        half = 16.2265091f;
    } else if (BoardKind == 1) {
        front = 84.922966f;
        back = 84.0726318f;
        half = 16.2327843f;
    } else {
        front = 114.155472f;
        back = 124.238388f;
        half = 15.9989929f;
    }
    if (Entry->IsGoofy) {
        float swap = front;
        front = back;
        back = swap;
    }
    t4Vector tip = middle + front * Entry->Scale * BoardMatrix.getXAxis();
    t4Vector tail = middle - back * Entry->Scale * BoardMatrix.getXAxis();
    t4Vector side = half * Entry->Scale * board.getZAxis();
    Unknown5760.Rows[0] = tip + side;
    Unknown5760.Rows[1] = tip - side;
    Unknown5760.Rows[2] = tail + side;
    Unknown5760.Rows[3] = tail - side;
}
#endif

INCLUDE_ASM("_Unknown/tu_00128470", func_0012AE18__8cBoarderf);
#ifdef SKIP_ASM
// Places the rider's bones, and turns the board to the snow (part of SSX 3's cRider::updateSkeleton).
// 97.2%, see doc/problematic_functions.md
void cBoarder::func_0012AE18(float)
{
    Model.poseBoard(&RiderMatrix);
    t4Matrix* board = getMatrices(Model.Parts[1]);
    if (MotionState == 2) {
        t4Vector side;
        side = board->Rows[0];
        t4Vector axis = DampGroundNormal % side;
        float sine = ~axis;
        if (sine > 1e-8f) {
            axis /= sine;
            if (sine > 0.99999f) {
                sine = 0.99999f;
            }
            if (DampGroundNormal * side > 0.0f) {
                preRotate(*board, axis, -EA::Math::fACos(sine));
            } else {
                preRotate(*board, axis, EA::Math::fACos(sine));
            }
        }
        if (ChatterMag > 0.0f) {
            board->translate(t4Vector(0.0f, 0.0f, 0.0f, 1.0f) + GroundNormal * ChatterMag);
        }
    }
    BoardMatrix = *board;
}
#endif

INCLUDE_ASM("_Unknown/tu_00128470", predictFlight__8cBoarderfR8t4VectorT2i);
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
    t4Vector fall(0.0f, 0.0f, gravity, 0.0f);
    change.Place = flight.Velocity;
    t4Vector drag(flight.Velocity.Vector.X * -0.200024784f, flight.Velocity.Vector.Y * -0.200024784f, 0.0f, 0.0f);
    change.Velocity = fall + drag;
}

// Flies the rider for a time (Runge-Kutta, in steps of 0.2 s if fine). Not fine, each round takes the whole time as its
// step, as retail does.
void cBoarder::predictFlight(float time, t4Vector& position, t4Vector& velocity, int fine)
{
    TerminalVelocity = 3347.22217f;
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
        if (speed > TerminalVelocity) {
            velocity *= TerminalVelocity / speed;
        }
        time -= 0.2f;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00128470", checkLanding__8cBoarderRC8t4VectorRfT2);
#ifdef SKIP_ASM
// Descriptive name: whether a rail or a wall isn't what the rider touched.
static inline bool isLandable(int surface)
{
    return surface != 6 && surface != 10;
}

// Whether the rider lands on his feet; gives how far the board is off the snow's direction and off its way up.
bool cBoarder::checkLanding(const t4Vector& normal, float& angle, float& turn)
{
    cAIUnknown46C0* sequences = &RiderAnim;
    if (sequences->getCurrentAnimCategory(0) == 0xE || sequences->getCurrentAnimCategory(0) == 0xF || sequences->getCurrentAnimCategory(0) == 0x10) {
        if (!sequences->isCurrentAnimEventSet(4, 0)) {
            return false;
        }
    }
    if (!isLandable(SurfaceType)) {
        return false;
    }
    if (SurfaceType == 0) {
        return false;
    }
    setControlState(CS_Void);
    static_cast<t4Vector&>(SlipDir) = !(Forward - (Forward * normal) * normal);
    reinterpret_cast<t4Vector&>(DigDir) = normal % SlipDir;
    t4Vector direction = !Velocity;
    direction = !(direction - (direction * Up) * Up);
    angle = EA::Math::fACos(bracket(-0.9999999f, Forward * direction, 0.9999999f));
    turn = -EA::Math::fATan2(Forward * normal, Up * normal);
    float landing = turn;
    if (EA::Math::fAbs(angle) > 1.5707964f) {
        landing = -landing;
    }
    landing *= Entry->Stats[8] * -1.0374061f * 0.003921569f + 2.0408039f;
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
    if (ControlState == CS_Railslide) {
        setControlState(CS_Void);
    }
    func_00106DC0(this);
    if (RailslideMode == 3 || RailslideMode == 4) {
        if (BoardKind == 2 && Entry->IsGoofy != 0) {
            RiderAnim.setHeadingOffset(3.1415927f);
        } else {
            RiderAnim.setHeadingOffset(0.0f);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00128470", _GLOBAL_$I$func_00128470__8cBoarder);

// The compiler writes the last three: t4Vector's constructor, its scaling and t3Vector's.
INCLUDE_ASM("_Unknown/tu_00128470", func_0012C070__FP8t4Vectorffff);

INCLUDE_ASM("_Unknown/tu_00128470", func_0012C088__FRC8t4Vectorf);

INCLUDE_ASM("_Unknown/tu_00128470", func_0012C0B8__FRC8t3Vectorf);
