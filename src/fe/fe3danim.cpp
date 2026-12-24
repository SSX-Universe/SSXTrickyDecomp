// Descriptive file name (the real one isn't known).
#include "common.h"
#include "bx/core/hashname.h"
#include "math/eamath.h"
#include "bx/appman.h"
#include "object/objunknown346488.h"
#include "object/railmannode.h"
#include "fe/fe3dscene.h"
#include "fe/fe3danim.h"
#include "realmem.h"
#include "object/counternode.h"
#include "ai/ai.h"
#include "object/objnodes.h"
#include "render/lightman.h"
#include "render/graphicsman.h"
#include "video/videostreamman.h"
#ifdef SKIP_ASM
// This order: the file's static initialiser builds the record first.
#include "ui/overlaydefaults.h"
#include "main/gamerender.h"
#include "ui/overlaycolours.h"
#endif

// The scripts a front-end camera can play.
// Descriptive name: The scripts a front-end camera can play.
extern tFE3DCameraScriptEntry kFrontEndCameraScripts[];

INCLUDE_ASM("fe/fe3danim", setInstanceByName__13cFE3DGeometryPc);
#ifdef SKIP_ASM
void cFE3DGeometry::setInstanceByName(char* name)
{
    unsigned int hash = bxStringHash(name);
    Unknown0A0 = reinterpret_cast<tInstanceRecord*>(gCourseData.Resolver.RefMan.findInstanceByHash(hash));
    if (Unknown0A0) {
        Unknown0A0->m_iFlags = (Unknown0A0->m_iFlags & ~2u) | 4;
    }
}
#endif

INCLUDE_ASM("fe/fe3danim", getInstancePosition__13cFE3DGeometryP8t4Vector);
#ifdef SKIP_ASM
void cFE3DGeometry::getInstancePosition(t4Vector* out)
{
    if (Unknown0A0) {
        const t4Matrix& transform = Unknown0A0->m_fmTransform;
        out->Vector.X = transform.Rows[3].Vector.X;
        out->Vector.Y = transform.Rows[3].Vector.Y;
        out->Vector.Z = transform.Rows[3].Vector.Z;
        out->Vector.W = 1.0f;
    }
}
#endif

INCLUDE_ASM("fe/fe3danim", render__13cFE3DGeometryi);
#ifdef SKIP_ASM
// Draws the instance with full ambient light. Unknown70 is added to the draw state's 0x0F meanwhile.
void cFE3DGeometry::render(int value)
{
    if (Unknown0A0 && Visible) {
        cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
        int previous = graphics->GetDrawLayer();
        graphics->SetDrawLayer(previous + DrawLayer);
        tLightMats lights;
        clearLightMats(&lights);
        t4Matrix transform = Unknown0A0->m_fmTransform;
        renderInstance(&gCourseData, Unknown0A0, &transform, &lights);
        graphics->SetDrawLayer(previous);
    }
}
#endif

INCLUDE_ASM("fe/fe3danim", signalInstance__FP10cFE3DThingif);
#ifdef SKIP_ASM
void signalInstance(cFE3DThing* thing, int signal, float arg)
{
    tInstanceRecord* inst = static_cast<cFE3DGeometry*>(thing)->Unknown0A0;
    if (inst && inst->m_pActiveNode) {
        inst->m_pActiveNode->signal(signal, arg);
    }
}
#endif

INCLUDE_ASM("fe/fe3danim", _$_18cFE3DMovieGeometry);
#ifdef SKIP_ASM
cFE3DMovieGeometry::~cFE3DMovieGeometry()
{
    closeMovie();
}
#endif

INCLUDE_ASM("fe/fe3danim", openMovie__18cFE3DMovieGeometryPCc);
#ifdef SKIP_ASM
void cFE3DMovieGeometry::openMovie(const char* file)
{
    if (Unknown0B0 < 0) {
        cVideoStreamMan* movies = static_cast<cVideoStreamMan*>(cAppMan::TheAppMan->FE3D->VideoStreams);
        Unknown0B0 = movies->OpenFile(file, 0x80, 0x80, 1, 0xF);
    }
}
#endif

INCLUDE_ASM("fe/fe3danim", closeMovie__18cFE3DMovieGeometry);
#ifdef SKIP_ASM
void cFE3DMovieGeometry::closeMovie()
{
    if (Unknown0B0 >= 0) {
        static_cast<cVideoStreamMan*>(cAppMan::TheAppMan->FE3D->VideoStreams)->releaseStream(Unknown0B0);
        Unknown0B0 = -1;
    }
}
#endif

INCLUDE_ASM("fe/fe3danim", render__18cFE3DMovieGeometryi);
#ifdef SKIP_ASM
// Draws the instance with the movie's current picture as its material; without a movie, as a plain geometry.
void cFE3DMovieGeometry::render(int value)
{
    if (Unknown0A0 && Visible) {
        cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
        int previous = graphics->GetDrawLayer();
        graphics->SetDrawLayer(previous + DrawLayer);
        if (Unknown0B0 >= 0) {
            int material =
                static_cast<cVideoStreamMan*>(cAppMan::TheAppMan->FE3D->VideoStreams)->getMaterial(Unknown0B0);
            graphics->SetBlendMode(3);
            tLightMats lights;
            t4Vector ambient(1.0f, 0.5f, 0.5f, 0.5f);
            t4Vector direction(0.0f, 0.0f, 0.0f, 1.0f);
            t4Vector colour(0.0f, 0.0f, 0.0f, 0.0f);
            setLightMats(&lights, &ambient, &direction, &colour, &direction, &colour, &direction, &colour);
            graphics->RenderModel(Unknown0A0->m_Model, reinterpret_cast<const tMaterialBlockRecord*>(material),
                                  Unknown0A0->m_fmTransform, &lights.Matrix0, 0, 0);
        } else {
            cFE3DGeometry::render(value);
        }
        graphics->SetDrawLayer(previous);
    }
}
#endif

INCLUDE_ASM("fe/fe3danim", updateStep__9cFE3DAnim);
#ifdef SKIP_ASM
void cFE3DAnim::updateStep()
{
    Unknown0A8 = 1.0f / (Duration * 60.0f * 60.0f);
}
#endif

INCLUDE_ASM("fe/fe3danim", update__9cFE3DAnim);
#ifdef SKIP_ASM
void cFE3DAnim::update()
{
    Progress = Progress + Unknown0A8;
}
#endif

INCLUDE_ASM("fe/fe3danim", render__15cFE3DAnimRotatei);
#ifdef SKIP_ASM
// Descriptive name: writes the four components of a vector.
inline void setVector(t4Vector& v, float x, float y, float z, float w)
{
    v.Vector.X = x;
    v.Vector.Y = y;
    v.Vector.Z = z;
    v.Vector.W = w;
}

// Turns the matrix into the rotation by the angle about the axis (SSX 3's t4Matrix::setRotation).
inline void setRotation(t4Matrix& m, const t4Vector& axis, float angle)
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

// Turns the matrix by the angle about the axis (SSX 3's t4Matrix::rotate).
inline void rotate(t4Matrix& m, const t4Vector& axis, float angle)
{
    t4Matrix rotation;
    setRotation(rotation, axis, angle);
    m *= rotation;
}

void cFE3DAnimRotate::render(int value)
{
    if (Target == 0) {
        t4Matrix copy = *reinterpret_cast<t4Matrix*>(value);
        t4Vector axis(1.0f, 0.0f, 0.0f, 0.0f);
        rotate(copy, axis, Unknown0B0.Vector.X);
        setVector(axis, 0.0f, 1.0f, 0.0f, 0.0f);
        rotate(copy, axis, Unknown0B0.Vector.Y);
        setVector(axis, 0.0f, 0.0f, 1.0f, 0.0f);
        rotate(copy, axis, Unknown0B0.Vector.Z);
        *reinterpret_cast<t4Matrix*>(value) = copy;
    }
}
#endif

INCLUDE_ASM("fe/fe3danim", update__15cFE3DAnimRotate);
#ifdef SKIP_ASM
// Descriptive name: the part of the way from one vector to another. Inlined in retail: written in place, the function
// below drops to 86%.
inline t3Vector unknownDelta(const t3Vector& from, const t3Vector& to, float fraction)
{
    return t3Vector((to.Vector.X - from.Vector.X) * fraction, (to.Vector.Y - from.Vector.Y) * fraction,
                    (to.Vector.Z - from.Vector.Z) * fraction);
}

void cFE3DAnimRotate::update()
{
    cFE3DAnim::update();
    t3Vector value = unknownDelta(Unknown0B0, Unknown0BC, Progress);
    value += Unknown0B0;
    if (Target) {
        Target->Rotation = value;
    } else {
        Rotation = value;
    }
}
#endif

INCLUDE_ASM("fe/fe3danim", render__18cFE3DAnimTranslatei);
#ifdef SKIP_ASM
void cFE3DAnimTranslate::render(int value)
{
    if (Target == 0) {
        t4Matrix copy = *reinterpret_cast<t4Matrix*>(value);
        copy.translate(Unknown0B0);
        *reinterpret_cast<t4Matrix*>(value) = copy;
    }
}
#endif

INCLUDE_ASM("fe/fe3danim", __11cFE3DCamera);
#ifdef SKIP_ASM
cFE3DCamera::cFE3DCamera()
    : FieldOfView(EA::Math::kPi / 4.0f),
      NearPlane(20.0f),
      FarPlane(20000.0f)
{
}
#endif

INCLUDE_ASM("fe/fe3danim", drawWorld__11cFE3DCameraPC11cRenderView);
#ifdef SKIP_ASM
void cFE3DCamera::drawWorld(const cRenderView* view)
{
    listGroupsNear(&gCourseData, view, static_cast<int>(FarPlane - 1.0f) / 10000 + 1);
    clipGroups(&gCourseData, view, FarPlane);
}
#endif

INCLUDE_ASM("fe/fe3danim", render__11cFE3DCamerai);
#ifdef SKIP_ASM
void cFE3DCamera::render(int value)
{
    if (Visible) {
        t4Matrix view = t4Matrix::Identity;
        view.Rows[1].Vector.Y = 0.0f;
        view.Rows[2].Vector.Y = 1.0f;
        view.Rows[1].Vector.Z = 1.0f;
        view.Rows[2].Vector.Z = 0.0f;
        t4Vector axis(1.0f, 0.0f, 0.0f, 0.0f);
        rotate(view, axis, Rotation.Vector.X - 3.14159265f / 2.0f);
        setVector(axis, 0.0f, 0.0f, 1.0f, 0.0f);
        rotate(view, axis, Rotation.Vector.Z);
        setVector(axis, 0.0f, 1.0f, 0.0f, 0.0f);
        rotate(view, axis, Rotation.Vector.Y);
        view.translate(Position);
        cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
        graphics->SetViewportPerspective(FieldOfView, NearPlane, FarPlane);
        graphics->SetView(view);
        drawWorld(reinterpret_cast<cRenderView*>(&Position));
    }
}
#endif

INCLUDE_ASM("fe/fe3danim", __19cFE3DCameraScripted);
#ifdef SKIP_ASM
cFE3DCameraScripted::cFE3DCameraScripted()
    : Unknown0B0(0),
      Script(0x9A),
      Finished(0)
{
    tCameraNodeData data;
    data.Name = "fecam_modeSelectIntroShape";
    data.Start = 0.0f;
    data.End = -1.0f;
    data.Speed = 30.0f;
    data.Reverse = 0;
    Unknown0B0 = new ("camnode", 0x40000000) cCameraNode(3, &data);
}

// In retail its strings follow the constructor's.
tFE3DCameraScriptEntry kFrontEndCameraScripts[154] = {
    { "fecam_modeSelectIntroShape", 0.0f, 0.0f, 30.0f, 0 },
    { "fecam_modeSelectIntroShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_modeSelectWC_SEShape", 0.0f, 0.0f, 30.0f, 0 },
    { "fecam_modeSelectSE_WCShape", 0.0f, 0.0f, 30.0f, 0 },
    { "fecam_modeSelectPR_SEShape", 0.0f, 0.0f, 30.0f, 0 },
    { "fecam_modeSelectSE_WCShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_modeSelectSE_PRShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_modeSelectWC_SEShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_modeSelectPR_SEShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_modeSelectWC_charSelectShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_modeSelectSE_charSelectShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_modeSelectPR_charSelectShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_modeSelectWC_charSelectJPShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_modeSelectSE_charSelectJPShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_modeSelectPR_charSelectJPShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_charSelect_cycleRightShape", 176.0f, 192.0f, 30.0f, 0 },
    { "fecam_charSelect_cycleRightShape", 0.0f, 16.0f, 30.0f, 0 },
    { "fecam_charSelect_cycleRightShape", 16.0f, 32.0f, 30.0f, 0 },
    { "fecam_charSelect_cycleRightShape", 32.0f, 48.0f, 30.0f, 0 },
    { "fecam_charSelect_cycleRightShape", 48.0f, 64.0f, 30.0f, 0 },
    { "fecam_charSelect_cycleRightShape", 64.0f, 80.0f, 30.0f, 0 },
    { "fecam_charSelect_cycleRightShape", 80.0f, 96.0f, 30.0f, 0 },
    { "fecam_charSelect_cycleRightShape", 96.0f, 112.0f, 30.0f, 0 },
    { "fecam_charSelect_cycleRightShape", 112.0f, 128.0f, 30.0f, 0 },
    { "fecam_charSelect_cycleRightShape", 128.0f, 144.0f, 30.0f, 0 },
    { "fecam_charSelect_cycleRightShape", 144.0f, 160.0f, 30.0f, 0 },
    { "fecam_charSelect_cycleRightShape", 160.0f, 176.0f, 30.0f, 0 },
    { "fecam_charSelect_cycleLeftShape", 176.0f, 192.0f, 30.0f, 0 },
    { "fecam_charSelect_cycleLeftShape", 0.0f, 16.0f, 30.0f, 0 },
    { "fecam_charSelect_cycleLeftShape", 16.0f, 32.0f, 30.0f, 0 },
    { "fecam_charSelect_cycleLeftShape", 32.0f, 48.0f, 30.0f, 0 },
    { "fecam_charSelect_cycleLeftShape", 48.0f, 64.0f, 30.0f, 0 },
    { "fecam_charSelect_cycleLeftShape", 64.0f, 80.0f, 30.0f, 0 },
    { "fecam_charSelect_cycleLeftShape", 80.0f, 96.0f, 30.0f, 0 },
    { "fecam_charSelect_cycleLeftShape", 96.0f, 112.0f, 30.0f, 0 },
    { "fecam_charSelect_cycleLeftShape", 112.0f, 128.0f, 30.0f, 0 },
    { "fecam_charSelect_cycleLeftShape", 128.0f, 144.0f, 30.0f, 0 },
    { "fecam_charSelect_cycleLeftShape", 144.0f, 160.0f, 30.0f, 0 },
    { "fecam_charSelect_cycleLeftShape", 160.0f, 176.0f, 30.0f, 0 },
    { "fecam_charSelect_selectMacShape", 0.0f, 0.0f, 30.0f, 0 },
    { "fecam_charSelect_selectKaoriShape", 0.0f, 0.0f, 30.0f, 0 },
    { "fecam_charSelect_selectPsymonShape", 0.0f, 0.0f, 30.0f, 0 },
    { "fecam_charSelect_selectBrodiShape", 0.0f, 0.0f, 30.0f, 0 },
    { "fecam_charSelect_selectEddieShape", 0.0f, 0.0f, 30.0f, 0 },
    { "fecam_charSelect_selectEliseShape", 0.0f, 0.0f, 30.0f, 0 },
    { "fecam_charSelect_selectMarisolShape", 0.0f, 0.0f, 30.0f, 0 },
    { "fecam_charSelect_selectSeeiahShape", 0.0f, 0.0f, 30.0f, 0 },
    { "fecam_charSelect_selectLutherShape", 0.0f, 0.0f, 30.0f, 0 },
    { "fecam_charSelect_selectJPShape", 0.0f, 0.0f, 30.0f, 0 },
    { "fecam_charSelect_selectZoeShape", 0.0f, 0.0f, 30.0f, 0 },
    { "fecam_charSelect_selectMobyShape", 0.0f, 0.0f, 30.0f, 0 },
    { "fecam_charSelect_selectMacShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_charSelect_selectKaoriShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_charSelect_selectPsymonShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_charSelect_selectBrodiShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_charSelect_selectEddieShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_charSelect_selectEliseShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_charSelect_selectMarisolShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_charSelect_selectSeeiahShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_charSelect_selectLutherShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_charSelect_selectJPShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_charSelect_selectZoeShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_charSelect_selectMobyShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_charSelect_selectMacShape", -1.0f, -1.0f, 30.0f, 0 },
    { "fecam_charSelect_selectKaoriShape", -1.0f, -1.0f, 30.0f, 0 },
    { "fecam_charSelect_selectPsymonShape", -1.0f, -1.0f, 30.0f, 0 },
    { "fecam_charSelect_selectBrodiShape", -1.0f, -1.0f, 30.0f, 0 },
    { "fecam_charSelect_selectEddieShape", -1.0f, -1.0f, 30.0f, 0 },
    { "fecam_charSelect_selectEliseShape", -1.0f, -1.0f, 30.0f, 0 },
    { "fecam_charSelect_selectMarisolShape", -1.0f, -1.0f, 30.0f, 0 },
    { "fecam_charSelect_selectSeeiahShape", -1.0f, -1.0f, 30.0f, 0 },
    { "fecam_charSelect_selectLutherShape", -1.0f, -1.0f, 30.0f, 0 },
    { "fecam_charSelect_selectJPShape", -1.0f, -1.0f, 30.0f, 0 },
    { "fecam_charSelect_selectZoeShape", -1.0f, -1.0f, 30.0f, 0 },
    { "fecam_charSelect_selectMobyShape", -1.0f, -1.0f, 30.0f, 0 },
    { "fecam_charSelect_modifyBoardMacShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_charSelect_modifyBoardKaoriShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_charSelect_modifyBoardPsymonShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_charSelect_modifyBoardBrodiShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_charSelect_modifyBoardEddieShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_charSelect_modifyBoardEliseShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_charSelect_modifyBoardMarisolShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_charSelect_modifyBoardSeeiahShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_charSelect_modifyBoardLutherShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_charSelect_modifyBoardJPShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_charSelect_modifyBoardZoeShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_charSelect_modifyBoardMobyShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_charSelect_modifyBoardMacShape", 0.0f, -1.0f, 30.0f, 1 },
    { "fecam_charSelect_modifyBoardKaoriShape", 0.0f, -1.0f, 30.0f, 1 },
    { "fecam_charSelect_modifyBoardPsymonShape", 0.0f, -1.0f, 30.0f, 1 },
    { "fecam_charSelect_modifyBoardBrodiShape", 0.0f, -1.0f, 30.0f, 1 },
    { "fecam_charSelect_modifyBoardEddieShape", 0.0f, -1.0f, 30.0f, 1 },
    { "fecam_charSelect_modifyBoardEliseShape", 0.0f, -1.0f, 30.0f, 1 },
    { "fecam_charSelect_modifyBoardMarisolShape", 0.0f, -1.0f, 30.0f, 1 },
    { "fecam_charSelect_modifyBoardSeeiahShape", 0.0f, -1.0f, 30.0f, 1 },
    { "fecam_charSelect_modifyBoardLutherShape", 0.0f, -1.0f, 30.0f, 1 },
    { "fecam_charSelect_modifyBoardJPShape", 0.0f, -1.0f, 30.0f, 1 },
    { "fecam_charSelect_modifyBoardZoeShape", 0.0f, -1.0f, 30.0f, 1 },
    { "fecam_charSelect_modifyBoardMobyShape", 0.0f, -1.0f, 30.0f, 1 },
    { "fecam_charSelect_modifyOutfitMacShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_charSelect_modifyOutfitKaoriShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_charSelect_modifyOutfitPsymonShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_charSelect_modifyOutfitBrodiShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_charSelect_modifyOutfitEddieShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_charSelect_modifyOutfitEliseShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_charSelect_modifyOutfitMarisolShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_charSelect_modifyOutfitSeeiahShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_charSelect_modifyOutfitLutherShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_charSelect_modifyOutfitJPShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_charSelect_modifyOutfitZoeShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_charSelect_modifyOutfitMobyShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_charSelect_modifyOutfitMacShape", 0.0f, -1.0f, 30.0f, 1 },
    { "fecam_charSelect_modifyOutfitKaoriShape", 0.0f, -1.0f, 30.0f, 1 },
    { "fecam_charSelect_modifyOutfitPsymonShape", 0.0f, -1.0f, 30.0f, 1 },
    { "fecam_charSelect_modifyOutfitBrodiShape", 0.0f, -1.0f, 30.0f, 1 },
    { "fecam_charSelect_modifyOutfitEddieShape", 0.0f, -1.0f, 30.0f, 1 },
    { "fecam_charSelect_modifyOutfitEliseShape", 0.0f, -1.0f, 30.0f, 1 },
    { "fecam_charSelect_modifyOutfitMarisolShape", 0.0f, -1.0f, 30.0f, 1 },
    { "fecam_charSelect_modifyOutfitSeeiahShape", 0.0f, -1.0f, 30.0f, 1 },
    { "fecam_charSelect_modifyOutfitLutherShape", 0.0f, -1.0f, 30.0f, 1 },
    { "fecam_charSelect_modifyOutfitJPShape", 0.0f, -1.0f, 30.0f, 1 },
    { "fecam_charSelect_modifyOutfitZoeShape", 0.0f, -1.0f, 30.0f, 1 },
    { "fecam_charSelect_modifyOutfitMobyShape", 0.0f, -1.0f, 30.0f, 1 },
    { "fecam_venueSelect_introShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_venueSelect_cycleRightShape", 216.0f, 240.0f, 30.0f, 0 },
    { "fecam_venueSelect_cycleRightShape", 0.0f, 24.0f, 30.0f, 0 },
    { "fecam_venueSelect_cycleRightShape", 24.0f, 48.0f, 30.0f, 0 },
    { "fecam_venueSelect_cycleRightShape", 48.0f, 72.0f, 30.0f, 0 },
    { "fecam_venueSelect_cycleRightShape", 72.0f, 96.0f, 30.0f, 0 },
    { "fecam_venueSelect_cycleRightShape", 96.0f, 120.0f, 30.0f, 0 },
    { "fecam_venueSelect_cycleRightShape", 120.0f, 144.0f, 30.0f, 0 },
    { "fecam_venueSelect_cycleRightShape", 144.0f, 168.0f, 30.0f, 0 },
    { "fecam_venueSelect_cycleRightShape", 168.0f, 192.0f, 30.0f, 0 },
    { "fecam_venueSelect_cycleRightShape", 192.0f, 216.0f, 30.0f, 0 },
    { "fecam_venueSelect_cycleLeftShape", 216.0f, 240.0f, 30.0f, 0 },
    { "fecam_venueSelect_cycleLeftShape", 0.0f, 24.0f, 30.0f, 0 },
    { "fecam_venueSelect_cycleLeftShape", 24.0f, 48.0f, 30.0f, 0 },
    { "fecam_venueSelect_cycleLeftShape", 48.0f, 72.0f, 30.0f, 0 },
    { "fecam_venueSelect_cycleLeftShape", 72.0f, 96.0f, 30.0f, 0 },
    { "fecam_venueSelect_cycleLeftShape", 96.0f, 120.0f, 30.0f, 0 },
    { "fecam_venueSelect_cycleLeftShape", 120.0f, 144.0f, 30.0f, 0 },
    { "fecam_venueSelect_cycleLeftShape", 144.0f, 168.0f, 30.0f, 0 },
    { "fecam_venueSelect_cycleLeftShape", 168.0f, 192.0f, 30.0f, 0 },
    { "fecam_venueSelect_cycleLeftShape", 192.0f, 216.0f, 30.0f, 0 },
    { "fecam_venueSelect_chooseGariShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_venueSelect_chooseSnowdreamShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_venueSelect_chooseAlysiumShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_venueSelect_chooseMesaBlancaShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_venueSelect_chooseMercuryShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_venueSelect_chooseAlohaShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_venueSelect_choosePipedreamShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_venueSelect_chooseUntrackedShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_venueSelect_chooseTokyoShape", 0.0f, -1.0f, 30.0f, 0 },
    { "fecam_venueSelect_chooseAlaskaShape", 0.0f, -1.0f, 30.0f, 0 },
};
#endif

INCLUDE_ASM("fe/fe3danim", rushScript__19cFE3DCameraScripted);
#ifdef SKIP_ASM
void cFE3DCameraScripted::rushScript()
{
    Unknown0B0->Speed = Unknown0B0->Speed * 100.0f;
}
#endif

INCLUDE_ASM("fe/fe3danim", destroyListNode__19cFE3DCameraScripted);
#ifdef SKIP_ASM
void cFE3DCameraScripted::destroyListNode()
{
    if (Unknown0B0) {
        delete Unknown0B0;
        Unknown0B0 = 0;
    }
}
#endif

INCLUDE_ASM("fe/fe3danim", render__19cFE3DCameraScriptedi);
#ifdef SKIP_ASM
// Places the view where the script's current frame has the camera.
void cFE3DCameraScripted::render(int value)
{
    if (Visible) {
        const cCamAnimFrame& frame = Unknown0B0->Frame;
        t4Matrix view = t4Matrix::Identity;
        view.Rows[1].Vector.Y = 0.0f;
        view.Rows[2].Vector.Y = 1.0f;
        view.Rows[1].Vector.Z = 1.0f;
        view.Rows[2].Vector.Z = 0.0f;
        t4Vector position;
        t4Vector eye;
        t3Vector angles;
        frame.getAngles(angles);
        frame.getPosition(position);
        float focalLength = frame.Vals[11];
        eye = position;
        angles.Vector.X *= 3.14159265f / 180.0f;
        angles.Vector.Y *= 3.14159265f / 180.0f;
        angles.Vector.Z *= 3.14159265f / 180.0f;
        position = -1.0f * position;
        position.Vector.W = 1.0f;
        float fov = 3.14159265f / 4.0f;
        if (focalLength > 0.0f) {
            fov = EA::Math::fATan(8.9979506f / focalLength) * 2.0f;
        }
        t4Vector axis(1.0f, 0.0f, 0.0f, 0.0f);
        rotate(view, axis, angles.Vector.X - 3.14159265f / 2.0f);
        setVector(axis, 0.0f, 0.0f, 1.0f, 0.0f);
        rotate(view, axis, angles.Vector.Z);
        setVector(axis, 0.0f, 1.0f, 0.0f, 0.0f);
        rotate(view, axis, angles.Vector.Y);
        view.translate(position);
        Rotation = angles;
        FieldOfView = fov;
        Position = position;
        cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
        graphics->SetViewportPerspective(fov, NearPlane, FarPlane);
        graphics->SetView(view);
        drawWorld(reinterpret_cast<cRenderView*>(&eye));
    }
}
#endif

INCLUDE_ASM("fe/fe3danim", update__19cFE3DCameraScripted);
#ifdef SKIP_ASM
void cFE3DCameraScripted::update()
{
    updateActivity();
    Finished = Unknown0B0->Finished;
}
#endif

INCLUDE_ASM("fe/fe3danim", startScript__19cFE3DCameraScriptedi);
#ifdef SKIP_ASM
void cFE3DCameraScripted::startScript(int index)
{
    tCameraNodeData data;
    data.Name = kFrontEndCameraScripts[index].Name;
    data.Reverse = kFrontEndCameraScripts[index].Unknown10;
    data.Speed = kFrontEndCameraScripts[index].Unknown0C;
    if (Script != index) {
        data.Start = kFrontEndCameraScripts[index].Unknown04;
        data.End = kFrontEndCameraScripts[index].Unknown08;
        if (Unknown0B0) {
            delete Unknown0B0;
        }
        Unknown0B0 = new ("camnode", 0x40000000) cCameraNode(3, &data);
        Unknown0B0->startAnimation(&data);
        Script = index;
    }
}
#endif

INCLUDE_ASM("fe/fe3danim", __19cFE3DCameraCombined);
#ifdef SKIP_ASM
cFE3DCameraCombined::cFE3DCameraCombined()
    : Unknown180(0),
      Unknown184(0),
      Unknown185(0)
{
    Current = &Scripted;
}
#endif

INCLUDE_ASM("fe/fe3danim", update__19cFE3DCameraCombined);
#ifdef SKIP_ASM
void cFE3DCameraCombined::update()
{
    Current->update();
}
#endif

INCLUDE_ASM("fe/fe3danim", render__19cFE3DCameraCombinedi);
#ifdef SKIP_ASM
void cFE3DCameraCombined::render(int value)
{
    if (Visible != 0) {
        Current->render(value);
    }
}
#endif

INCLUDE_ASM("fe/fe3danim", isFinished__19cFE3DCameraCombined);
#ifdef SKIP_ASM
int cFE3DCameraCombined::isFinished()
{
    return Current->isFinished();
}
#endif

INCLUDE_RODATA("fe/fe3danim", D_003AA900);

INCLUDE_RODATA("fe/fe3danim", D_003AA918);

INCLUDE_RODATA("fe/fe3danim", D_003AA938);

INCLUDE_RODATA("fe/fe3danim", D_003AA940);

INCLUDE_RODATA("fe/fe3danim", D_003AA960);

INCLUDE_RODATA("fe/fe3danim", D_003AA980);

INCLUDE_RODATA("fe/fe3danim", D_003AA9A0);

INCLUDE_RODATA("fe/fe3danim", D_003AA9C0);

INCLUDE_RODATA("fe/fe3danim", D_003AA9E8);

INCLUDE_RODATA("fe/fe3danim", D_003AAA10);

INCLUDE_RODATA("fe/fe3danim", D_003AAA38);

INCLUDE_RODATA("fe/fe3danim", D_003AAA60);

INCLUDE_RODATA("fe/fe3danim", D_003AAA88);

INCLUDE_RODATA("fe/fe3danim", D_003AAAB0);

INCLUDE_RODATA("fe/fe3danim", D_003AAAD8);

INCLUDE_RODATA("fe/fe3danim", D_003AAAF8);

INCLUDE_RODATA("fe/fe3danim", D_003AAB18);

INCLUDE_RODATA("fe/fe3danim", D_003AAB40);

INCLUDE_RODATA("fe/fe3danim", D_003AAB68);

INCLUDE_RODATA("fe/fe3danim", D_003AAB90);

INCLUDE_RODATA("fe/fe3danim", D_003AABB8);

INCLUDE_RODATA("fe/fe3danim", D_003AABE0);

INCLUDE_RODATA("fe/fe3danim", D_003AAC08);

INCLUDE_RODATA("fe/fe3danim", D_003AAC30);

INCLUDE_RODATA("fe/fe3danim", D_003AAC58);

INCLUDE_RODATA("fe/fe3danim", D_003AAC78);

INCLUDE_RODATA("fe/fe3danim", D_003AAC98);

INCLUDE_RODATA("fe/fe3danim", D_003AACC0);

INCLUDE_RODATA("fe/fe3danim", D_003AACE8);

INCLUDE_RODATA("fe/fe3danim", D_003AAD10);

INCLUDE_RODATA("fe/fe3danim", D_003AAD38);

INCLUDE_RODATA("fe/fe3danim", D_003AAD60);

INCLUDE_RODATA("fe/fe3danim", D_003AAD88);

INCLUDE_RODATA("fe/fe3danim", D_003AADB0);

INCLUDE_RODATA("fe/fe3danim", D_003AADE0);

INCLUDE_RODATA("fe/fe3danim", D_003AAE08);

INCLUDE_RODATA("fe/fe3danim", D_003AAE30);

INCLUDE_RODATA("fe/fe3danim", D_003AAE58);

INCLUDE_RODATA("fe/fe3danim", D_003AAE80);

INCLUDE_RODATA("fe/fe3danim", D_003AAEA8);

INCLUDE_RODATA("fe/fe3danim", D_003AAED0);

INCLUDE_RODATA("fe/fe3danim", D_003AAEF8);

INCLUDE_RODATA("fe/fe3danim", D_003AAF28);

INCLUDE_RODATA("fe/fe3danim", D_003AAF50);

INCLUDE_RODATA("fe/fe3danim", D_003AAF78);

INCLUDE_RODATA("fe/fe3danim", D_003AAFA0);

INCLUDE_RODATA("fe/fe3danim", D_003AAFD0);

INCLUDE_RODATA("fe/fe3danim", D_003AB000);

INCLUDE_RODATA("fe/fe3danim", D_003AB030);

INCLUDE_RODATA("fe/fe3danim", D_003AB058);

INCLUDE_RODATA("fe/fe3danim", D_003AB080);

INCLUDE_RODATA("fe/fe3danim", D_003AB0A8);

INCLUDE_RODATA("fe/fe3danim", D_003AB0C8);

INCLUDE_RODATA("fe/fe3danim", D_003AB0F0);

INCLUDE_RODATA("fe/fe3danim", D_003AB118);

INCLUDE_RODATA("fe/fe3danim", D_003AB140);

INCLUDE_RODATA("fe/fe3danim", D_003AB168);

INCLUDE_RODATA("fe/fe3danim", D_003AB190);

INCLUDE_RODATA("fe/fe3danim", D_003AB1B8);

INCLUDE_RODATA("fe/fe3danim", D_003AB1E0);

INCLUDE_RODATA("fe/fe3danim", D_003AB208);

INCLUDE_RODATA("fe/fe3danim", D_003AB230);

INCLUDE_RODATA("fe/fe3danim", D_003AB258);

INCLUDE_RODATA("fe/fe3danim", D_003AB280);

INCLUDE_ASM("fe/fe3danim", func_0026B4E8__19cFE3DCameraCombinedc);
#ifdef SKIP_ASM
void cFE3DCameraCombined::func_0026B4E8(char index)
{
    if (index == (Unknown184 + 1) % 12) {
        switch (index) {
        case RIDER_EDDIE:
            startScript(0xf);
            break;
        case RIDER_KAORI:
            startScript(0x10);
            break;
        case RIDER_LUTHER:
            startScript(0x11);
            break;
        case RIDER_MAC:
            startScript(0x12);
            break;
        case RIDER_MOBY:
            startScript(0x13);
            break;
        case RIDER_ZOE:
            startScript(0x14);
            break;
        case RIDER_JP:
            startScript(0x15);
            break;
        case RIDER_ELISE:
            startScript(0x16);
            break;
        case RIDER_PSYMON:
            startScript(0x17);
            break;
        case RIDER_SEEIAH:
            startScript(0x18);
            break;
        case RIDER_BRODI:
            startScript(0x19);
            break;
        case RIDER_MARISOL:
            startScript(0x1a);
            break;
        }
    } else {
        switch (index) {
        case RIDER_EDDIE:
            startScript(0x1b);
            break;
        case RIDER_KAORI:
            startScript(0x26);
            break;
        case RIDER_LUTHER:
            startScript(0x25);
            break;
        case RIDER_MAC:
            startScript(0x24);
            break;
        case RIDER_MOBY:
            startScript(0x23);
            break;
        case RIDER_ZOE:
            startScript(0x22);
            break;
        case RIDER_JP:
            startScript(0x21);
            break;
        case RIDER_ELISE:
            startScript(0x20);
            break;
        case RIDER_PSYMON:
            startScript(0x1f);
            break;
        case RIDER_SEEIAH:
            startScript(0x1e);
            break;
        case RIDER_BRODI:
            startScript(0x1d);
            break;
        case RIDER_MARISOL:
            startScript(0x1c);
            break;
        }
    }
    Unknown184 = index;
    Unknown180 = 7;
}
#endif

INCLUDE_ASM("fe/fe3danim", func_0026B760__19cFE3DCameraCombinedc);
#ifdef SKIP_ASM
void cFE3DCameraCombined::func_0026B760(char index)
{
    switch (index) {
    case RIDER_EDDIE:
        startScript(0x27);
        break;
    case RIDER_KAORI:
        startScript(0x28);
        break;
    case RIDER_LUTHER:
        startScript(0x29);
        break;
    case RIDER_MAC:
        startScript(0x2a);
        break;
    case RIDER_MOBY:
        startScript(0x2b);
        break;
    case RIDER_ZOE:
        startScript(0x2c);
        break;
    case RIDER_JP:
        startScript(0x2d);
        break;
    case RIDER_ELISE:
        startScript(0x2e);
        break;
    case RIDER_PSYMON:
        startScript(0x2f);
        break;
    case RIDER_SEEIAH:
        startScript(0x30);
        break;
    case RIDER_BRODI:
        startScript(0x31);
        break;
    case RIDER_MARISOL:
        startScript(0x32);
        break;
    }
    Unknown184 = index;
    Unknown180 = 8;
}
#endif

INCLUDE_ASM("fe/fe3danim", func_0026B8A8__19cFE3DCameraCombinedc);
#ifdef SKIP_ASM
void cFE3DCameraCombined::func_0026B8A8(char index)
{
    switch (index) {
    case RIDER_EDDIE:
        startScript(0x33);
        break;
    case RIDER_KAORI:
        startScript(0x34);
        break;
    case RIDER_LUTHER:
        startScript(0x35);
        break;
    case RIDER_MAC:
        startScript(0x36);
        break;
    case RIDER_MOBY:
        startScript(0x37);
        break;
    case RIDER_ZOE:
        startScript(0x38);
        break;
    case RIDER_JP:
        startScript(0x39);
        break;
    case RIDER_ELISE:
        startScript(0x3a);
        break;
    case RIDER_PSYMON:
        startScript(0x3b);
        break;
    case RIDER_SEEIAH:
        startScript(0x3c);
        break;
    case RIDER_BRODI:
        startScript(0x3d);
        break;
    case RIDER_MARISOL:
        startScript(0x3e);
        break;
    }
    Unknown184 = index;
    Unknown180 = 9;
}
#endif

INCLUDE_ASM("fe/fe3danim", func_0026B9F0__19cFE3DCameraCombinedc);
#ifdef SKIP_ASM
void cFE3DCameraCombined::func_0026B9F0(char index)
{
    switch (index) {
    case RIDER_EDDIE:
        startScript(0x3f);
        break;
    case RIDER_KAORI:
        startScript(0x40);
        break;
    case RIDER_LUTHER:
        startScript(0x41);
        break;
    case RIDER_MAC:
        startScript(0x42);
        break;
    case RIDER_MOBY:
        startScript(0x43);
        break;
    case RIDER_ZOE:
        startScript(0x44);
        break;
    case RIDER_JP:
        startScript(0x45);
        break;
    case RIDER_ELISE:
        startScript(0x46);
        break;
    case RIDER_PSYMON:
        startScript(0x47);
        break;
    case RIDER_SEEIAH:
        startScript(0x48);
        break;
    case RIDER_BRODI:
        startScript(0x49);
        break;
    case RIDER_MARISOL:
        startScript(0x4a);
        break;
    }
    Unknown184 = index;
    Unknown180 = 10;
}
#endif

INCLUDE_ASM("fe/fe3danim", moveForBoard__19cFE3DCameraCombinedi);
#ifdef SKIP_ASM
void cFE3DCameraCombined::moveForBoard(int flag)
{
    if (flag == 0) {
        switch (Unknown184) {
        case RIDER_EDDIE:
            startScript(0x4b);
            break;
        case RIDER_KAORI:
            startScript(0x4c);
            break;
        case RIDER_LUTHER:
            startScript(0x4d);
            break;
        case RIDER_MAC:
            startScript(0x4e);
            break;
        case RIDER_MOBY:
            startScript(0x4f);
            break;
        case RIDER_ZOE:
            startScript(0x50);
            break;
        case RIDER_JP:
            startScript(0x51);
            break;
        case RIDER_ELISE:
            startScript(0x52);
            break;
        case RIDER_PSYMON:
            startScript(0x53);
            break;
        case RIDER_SEEIAH:
            startScript(0x54);
            break;
        case RIDER_BRODI:
            startScript(0x55);
            break;
        case RIDER_MARISOL:
            startScript(0x56);
            break;
        }
    } else {
        switch (Unknown184) {
        case RIDER_EDDIE:
            startScript(0x57);
            break;
        case RIDER_KAORI:
            startScript(0x58);
            break;
        case RIDER_LUTHER:
            startScript(0x59);
            break;
        case RIDER_MAC:
            startScript(0x5a);
            break;
        case RIDER_MOBY:
            startScript(0x5b);
            break;
        case RIDER_ZOE:
            startScript(0x5c);
            break;
        case RIDER_JP:
            startScript(0x5d);
            break;
        case RIDER_ELISE:
            startScript(0x5e);
            break;
        case RIDER_PSYMON:
            startScript(0x5f);
            break;
        case RIDER_SEEIAH:
            startScript(0x60);
            break;
        case RIDER_BRODI:
            startScript(0x61);
            break;
        case RIDER_MARISOL:
            startScript(0x62);
            break;
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3danim", moveForBody__19cFE3DCameraCombinedi);
#ifdef SKIP_ASM
void cFE3DCameraCombined::moveForBody(int flag)
{
    if (flag == 0) {
        switch (Unknown184) {
        case RIDER_EDDIE:
            startScript(0x63);
            break;
        case RIDER_KAORI:
            startScript(0x64);
            break;
        case RIDER_LUTHER:
            startScript(0x65);
            break;
        case RIDER_MAC:
            startScript(0x66);
            break;
        case RIDER_MOBY:
            startScript(0x67);
            break;
        case RIDER_ZOE:
            startScript(0x68);
            break;
        case RIDER_JP:
            startScript(0x69);
            break;
        case RIDER_ELISE:
            startScript(0x6a);
            break;
        case RIDER_PSYMON:
            startScript(0x6b);
            break;
        case RIDER_SEEIAH:
            startScript(0x6c);
            break;
        case RIDER_BRODI:
            startScript(0x6d);
            break;
        case RIDER_MARISOL:
            startScript(0x6e);
            break;
        }
    } else {
        switch (Unknown184) {
        case RIDER_EDDIE:
            startScript(0x6f);
            break;
        case RIDER_KAORI:
            startScript(0x70);
            break;
        case RIDER_LUTHER:
            startScript(0x71);
            break;
        case RIDER_MAC:
            startScript(0x72);
            break;
        case RIDER_MOBY:
            startScript(0x73);
            break;
        case RIDER_ZOE:
            startScript(0x74);
            break;
        case RIDER_JP:
            startScript(0x75);
            break;
        case RIDER_ELISE:
            startScript(0x76);
            break;
        case RIDER_PSYMON:
            startScript(0x77);
            break;
        case RIDER_SEEIAH:
            startScript(0x78);
            break;
        case RIDER_BRODI:
            startScript(0x79);
            break;
        case RIDER_MARISOL:
            startScript(0x7a);
            break;
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3danim", goToPlace__19cFE3DCameraCombinedi);
#ifdef SKIP_ASM
int cFE3DCameraCombined::goToPlace(int value)
{
    if (Unknown180 == value) {
        return 0;
    }
    int previous = Unknown180;
    cFE3D* scene = cAppMan::TheAppMan->FE3D;
    int result = 0;
    switch (value) {
    case 1:
        result = previous != 0;
        startScript(0);
        break;
    case 2:
        if (previous == 1) {
            startScript(1);
        } else {
            switch (scene->UnknownF0) {
            case 1:
            case 3:
            case 4:
                startScript(4);
                value = 4;
                break;
            case 0:
                startScript(3);
                value = 5;
                break;
            case 2:
                startScript(2);
                value = 3;
                break;
            }
        }
        break;
    case 5:
        switch (Unknown180) {
        case 4:
            startScript(8);
            break;
        case 3:
            startScript(7);
            break;
        }
        break;
    case 3:
        startScript(5);
        break;
    case 4:
        startScript(6);
        break;
    case 6:
        switch (scene->UnknownF0) {
        case 1:
        case 3:
        case 4:
            if (cAppMan::TheAppMan->Language == kLanguageJapanese) {
                startScript(0xE);
            } else {
                startScript(0xB);
            }
            break;
        case 0:
            if (cAppMan::TheAppMan->Language == kLanguageJapanese) {
                startScript(0xD);
            } else {
                startScript(0xA);
            }
            break;
        case 2:
            if (cAppMan::TheAppMan->Language == kLanguageJapanese) {
                startScript(0xC);
            } else {
                startScript(9);
            }
            break;
        }
        break;
    case 11:
        startScript(0x7B);
        Unknown185 = 0;
        break;
    }
    Unknown180 = value;
    return result;
}
#endif

INCLUDE_ASM("fe/fe3danim", func_0026C090__19cFE3DCameraCombinedc);
#ifdef SKIP_ASM
void cFE3DCameraCombined::func_0026C090(char index)
{
    switch (index) {
    case 0:
        startScript(0x86);
        break;
    case 1:
        startScript(0x8f);
        break;
    case 2:
        startScript(0x8e);
        break;
    case 3:
        startScript(0x8d);
        break;
    case 4:
        startScript(0x8c);
        break;
    case 5:
        startScript(0x8b);
        break;
    case 6:
        startScript(0x8a);
        break;
    case 7:
        startScript(0x89);
        break;
    case 8:
        startScript(0x88);
        break;
    case 9:
        startScript(0x87);
        break;
    }
    Unknown185 = index;
}
#endif

INCLUDE_ASM("fe/fe3danim", func_0026C1A8__19cFE3DCameraCombinedc);
#ifdef SKIP_ASM
void cFE3DCameraCombined::func_0026C1A8(char index)
{
    switch (index) {
    case 0:
        startScript(0x7c);
        break;
    case 1:
        startScript(0x7d);
        break;
    case 2:
        startScript(0x7e);
        break;
    case 3:
        startScript(0x7f);
        break;
    case 4:
        startScript(0x80);
        break;
    case 5:
        startScript(0x81);
        break;
    case 6:
        startScript(0x82);
        break;
    case 7:
        startScript(0x83);
        break;
    case 8:
        startScript(0x84);
        break;
    case 9:
        startScript(0x85);
        break;
    }
    Unknown185 = index;
}
#endif

INCLUDE_ASM("fe/fe3danim", func_0026C2C0__19cFE3DCameraCombinedc);
#ifdef SKIP_ASM
void cFE3DCameraCombined::func_0026C2C0(char index)
{
    switch (Unknown185) {
    case 0:
        startScript(0x90);
        break;
    case 1:
        startScript(0x91);
        break;
    case 2:
        startScript(0x92);
        break;
    case 3:
        startScript(0x93);
        break;
    case 4:
        startScript(0x94);
        break;
    case 5:
        startScript(0x95);
        break;
    case 6:
        startScript(0x96);
        break;
    case 7:
        startScript(0x97);
        break;
    case 8:
        startScript(0x98);
        break;
    case 9:
        startScript(0x99);
        break;
    }
}
#endif

INCLUDE_ASM("fe/fe3danim", startScript__19cFE3DCameraCombinedi);
#ifdef SKIP_ASM
void cFE3DCameraCombined::startScript(int index)
{
    Current = &Scripted;
    Scripted.startScript(index);
}
#endif

INCLUDE_ASM("fe/fe3danim", _GLOBAL_$I$setInstanceByName__13cFE3DGeometryPc);

INCLUDE_ASM("fe/fe3danim", func_0026C428__19cFE3DCameraCombined);

INCLUDE_ASM("fe/fe3danim", rushScript__19cFE3DCameraCombined);

INCLUDE_ASM("fe/fe3danim", isScripted__19cFE3DCameraCombined);

INCLUDE_ASM("fe/fe3danim", _$_19cFE3DCameraCombined);

INCLUDE_RODATA("fe/fe3danim", _vt$19cFE3DCameraCombined);

INCLUDE_RODATA("fe/fe3danim", _vt$19cFE3DCameraScripted);

INCLUDE_RODATA("fe/fe3danim", _vt$11cFE3DCamera);

INCLUDE_RODATA("fe/fe3danim", _vt$18cFE3DAnimTranslate);

INCLUDE_RODATA("fe/fe3danim", _vt$15cFE3DAnimRotate);

INCLUDE_RODATA("fe/fe3danim", _vt$9cFE3DAnim);

INCLUDE_RODATA("fe/fe3danim", _vt$18cFE3DMovieGeometry);

INCLUDE_RODATA("fe/fe3danim", _vt$13cFE3DGeometry);

INCLUDE_ASM("fe/fe3danim", __tf19cFE3DCameraCombined);

INCLUDE_ASM("fe/fe3danim", isFinished__19cFE3DCameraScripted);

INCLUDE_ASM("fe/fe3danim", getScript__19cFE3DCameraScripted);

INCLUDE_ASM("fe/fe3danim", _$_19cFE3DCameraScripted);

INCLUDE_ASM("fe/fe3danim", __tf19cFE3DCameraScripted);

INCLUDE_ASM("fe/fe3danim", isFinished__11cFE3DCamera);

INCLUDE_ASM("fe/fe3danim", setFarPlane__11cFE3DCameraf);

INCLUDE_ASM("fe/fe3danim", getFarPlane__11cFE3DCamera);

INCLUDE_ASM("fe/fe3danim", setNearPlane__11cFE3DCameraf);

INCLUDE_ASM("fe/fe3danim", getNearPlane__11cFE3DCamera);

INCLUDE_ASM("fe/fe3danim", setFieldOfView__11cFE3DCameraf);

INCLUDE_ASM("fe/fe3danim", getFieldOfView__11cFE3DCamera);

INCLUDE_ASM("fe/fe3danim", _$_11cFE3DCamera);

INCLUDE_ASM("fe/fe3danim", __tf11cFE3DCamera);

INCLUDE_ASM("fe/fe3danim", setRange__18cFE3DAnimTranslateRC8t4VectorT1);

INCLUDE_ASM("fe/fe3danim", _$_18cFE3DAnimTranslate);

INCLUDE_ASM("fe/fe3danim", __18cFE3DAnimTranslate);

INCLUDE_ASM("fe/fe3danim", __tf18cFE3DAnimTranslate);

INCLUDE_ASM("fe/fe3danim", setRange__15cFE3DAnimRotateRC8t3VectorT1);

INCLUDE_ASM("fe/fe3danim", _$_15cFE3DAnimRotate);

INCLUDE_ASM("fe/fe3danim", __15cFE3DAnimRotate);

INCLUDE_ASM("fe/fe3danim", __tf15cFE3DAnimRotate);

INCLUDE_ASM("fe/fe3danim", setTarget__9cFE3DAnimP10cFE3DThing);

INCLUDE_ASM("fe/fe3danim", setProgress__9cFE3DAnimf);

INCLUDE_ASM("fe/fe3danim", getProgress__9cFE3DAnim);

INCLUDE_ASM("fe/fe3danim", setDuration__9cFE3DAnimf);

INCLUDE_ASM("fe/fe3danim", _$_9cFE3DAnim);

INCLUDE_ASM("fe/fe3danim", __9cFE3DAnim);

INCLUDE_ASM("fe/fe3danim", __tf9cFE3DAnim);

INCLUDE_ASM("fe/fe3danim", __18cFE3DMovieGeometry);

INCLUDE_ASM("fe/fe3danim", __tf18cFE3DMovieGeometry);

INCLUDE_ASM("fe/fe3danim", _$_13cFE3DGeometry);

INCLUDE_ASM("fe/fe3danim", __13cFE3DGeometry);

INCLUDE_ASM("fe/fe3danim", __tf13cFE3DGeometry);

INCLUDE_ASM("fe/fe3danim", func_0026CD98);
