// Descriptive file name (the real one isn't known).
#include "common.h"
#include "bx/core/hashname.h"
#include "math/eamath.h"
#include "ai/motionstates.h"
#include "bx/appman.h"
#include "animation/bdrload.h"
#include "ai/aistatehandler.h"
#include "object/objunknown346488.h"
#include "object/railmannode.h"
#include "fe/fe3dscene.h"
#include "fe/fe3danim.h"
#include "realmem.h"
#include "object/scriptnode.h"
#include "fe/fe3dsound.h"
#include "object/counternode.h"
#include "ai/ai.h"
#include "object/objnodes.h"
#include "render/lightman.h"
#include "render/graphicsman.h"
#include "video/videostreamman.h"
#ifdef SKIP_ASM
#include "ui/overlaydefaults.h"
#include "main/gamerender.h"
#include "ui/overlaycolours.h"
#endif

// Descriptive name: The scripts a front-end camera can play.
extern tFE3DCameraScriptEntry kFrontEndCameraScripts[];

INCLUDE_ASM("fe/fe3danim", setInstanceByName__13cFE3DGeometryPc);
#ifdef SKIP_ASM
void cFE3DGeometry::setInstanceByName(char* name)
{
    unsigned int hash = bxStringHash(name);
    Instance = reinterpret_cast<tInstanceRecord*>(gCourseData.Resolver.RefMan.findInstanceByHash(hash));
    if (Instance) {
        Instance->m_iFlags = (Instance->m_iFlags & ~2u) | 4;
    }
}
#endif

INCLUDE_ASM("fe/fe3danim", getInstancePosition__13cFE3DGeometryP8t4Vector);
#ifdef SKIP_ASM
void cFE3DGeometry::getInstancePosition(t4Vector* out)
{
    if (Instance) {
        const t4Matrix& transform = Instance->m_fmTransform;
        out->Vector.X = transform.Rows[3].Vector.X;
        out->Vector.Y = transform.Rows[3].Vector.Y;
        out->Vector.Z = transform.Rows[3].Vector.Z;
        out->Vector.W = 1.0f;
    }
}
#endif

INCLUDE_ASM("fe/fe3danim", render__13cFE3DGeometryi);
#ifdef SKIP_ASM
// Draws the instance with full ambient light. DrawLayer is added to the layer meanwhile.
void cFE3DGeometry::render(int value)
{
    if (Instance && Visible) {
        cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
        int previous = graphics->GetDrawLayer();
        graphics->SetDrawLayer(previous + DrawLayer);
        tLightMats lights;
        clearLightMats(&lights);
        t4Matrix transform = Instance->m_fmTransform;
        renderInstance(&gCourseData, Instance, &transform, &lights);
        graphics->SetDrawLayer(previous);
    }
}
#endif

INCLUDE_ASM("fe/fe3danim", signalInstance__FP10cFE3DThingif);
#ifdef SKIP_ASM
void signalInstance(cFE3DThing* thing, int signal, float arg)
{
    tInstanceRecord* inst = static_cast<cFE3DGeometry*>(thing)->Instance;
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
    if (Stream < 0) {
        cVideoStreamMan* movies = static_cast<cVideoStreamMan*>(cAppMan::TheAppMan->FE3D->VideoStreams);
        Stream = movies->OpenFile(file, 128, 128, 1, 15);
    }
}
#endif

INCLUDE_ASM("fe/fe3danim", closeMovie__18cFE3DMovieGeometry);
#ifdef SKIP_ASM
void cFE3DMovieGeometry::closeMovie()
{
    if (Stream >= 0) {
        static_cast<cVideoStreamMan*>(cAppMan::TheAppMan->FE3D->VideoStreams)->releaseStream(Stream);
        Stream = -1;
    }
}
#endif

INCLUDE_ASM("fe/fe3danim", render__18cFE3DMovieGeometryi);
#ifdef SKIP_ASM
// Draws the instance with the movie's current picture as its material; without a movie, as a plain geometry.
void cFE3DMovieGeometry::render(int value)
{
    if (Instance && Visible) {
        cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
        int previous = graphics->GetDrawLayer();
        graphics->SetDrawLayer(previous + DrawLayer);
        if (Stream >= 0) {
            int material =
                static_cast<cVideoStreamMan*>(cAppMan::TheAppMan->FE3D->VideoStreams)->getMaterial(Stream);
            graphics->SetBlendMode(GM_BLEND_ALPHA);
            tLightMats lights;
            t4Vector ambient(1.0f, 0.5f, 0.5f, 0.5f);
            t4Vector direction(0.0f, 0.0f, 0.0f, 1.0f);
            t4Vector colour(0.0f, 0.0f, 0.0f, 0.0f);
            setLightMats(&lights, &ambient, &direction, &colour, &direction, &colour, &direction, &colour);
            graphics->RenderModel(Instance->m_Model, reinterpret_cast<const tMaterialBlockRecord*>(material),
                                  Instance->m_fmTransform, &lights.Matrix0, 0, 0);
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
    Step = 1.0f / (Duration * 60.0f * 60.0f);
}
#endif

INCLUDE_ASM("fe/fe3danim", update__9cFE3DAnim);
#ifdef SKIP_ASM
void cFE3DAnim::update()
{
    Progress += Step;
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
    if (!Target) {
        t4Matrix copy = *reinterpret_cast<t4Matrix*>(value);
        t4Vector axis(1.0f, 0.0f, 0.0f, 0.0f);
        rotate(copy, axis, From.Vector.X);
        setVector(axis, 0.0f, 1.0f, 0.0f, 0.0f);
        rotate(copy, axis, From.Vector.Y);
        setVector(axis, 0.0f, 0.0f, 1.0f, 0.0f);
        rotate(copy, axis, From.Vector.Z);
        *reinterpret_cast<t4Matrix*>(value) = copy;
    }
}
#endif

INCLUDE_ASM("fe/fe3danim", update__15cFE3DAnimRotate);
#ifdef SKIP_ASM
// Descriptive name: the part of the way from one vector to another. Inlined in retail: written in place, the function
// below drops to 86%.
inline t3Vector getPartOfWay(const t3Vector& from, const t3Vector& to, float fraction)
{
    return t3Vector((to.Vector.X - from.Vector.X) * fraction, (to.Vector.Y - from.Vector.Y) * fraction,
                    (to.Vector.Z - from.Vector.Z) * fraction);
}

void cFE3DAnimRotate::update()
{
    cFE3DAnim::update();
    t3Vector value = getPartOfWay(From, To, Progress);
    value += From;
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
    if (!Target) {
        t4Matrix copy = *reinterpret_cast<t4Matrix*>(value);
        copy.translate(From);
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
        rotate(view, axis, Rotation.Vector.X - EA::Math::kPi / 2.0f);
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
    : Node(0),
      Script(kNumFECam),
      Finished(0)
{
    tCameraNodeData data;
    data.Name = "fecam_modeSelectIntroShape";
    data.Start = 0.0f;
    data.End = -1.0f;
    data.Speed = 30.0f;
    data.Reverse = 0;
    Node = new ("camnode", 0x40000000) cCameraNode(3, &data);
}

// In retail its strings follow the constructor's.
tFE3DCameraScriptEntry kFrontEndCameraScripts[kNumFECam] = {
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
    Node->Speed = Node->Speed * 100.0f;
}
#endif

INCLUDE_ASM("fe/fe3danim", destroyListNode__19cFE3DCameraScripted);
#ifdef SKIP_ASM
void cFE3DCameraScripted::destroyListNode()
{
    if (Node) {
        delete Node;
        Node = 0;
    }
}
#endif

INCLUDE_ASM("fe/fe3danim", render__19cFE3DCameraScriptedi);
#ifdef SKIP_ASM
// Places the view where the script's current frame has the camera.
void cFE3DCameraScripted::render(int value)
{
    if (Visible) {
        const cCamAnimFrame& frame = Node->Frame;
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
        angles.Vector.X *= EA::Math::kPi / 180.0f;
        angles.Vector.Y *= EA::Math::kPi / 180.0f;
        angles.Vector.Z *= EA::Math::kPi / 180.0f;
        position = -1.0f * position;
        position.Vector.W = 1.0f;
        float fov = EA::Math::kPi / 4.0f;
        if (focalLength > 0.0f) {
            fov = EA::Math::fATan(8.9979506f / focalLength) * 2.0f;
        }
        t4Vector axis(1.0f, 0.0f, 0.0f, 0.0f);
        rotate(view, axis, angles.Vector.X - EA::Math::kPi / 2.0f);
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
    Finished = Node->Finished;
}
#endif

INCLUDE_ASM("fe/fe3danim", startScript__19cFE3DCameraScriptedi);
#ifdef SKIP_ASM
void cFE3DCameraScripted::startScript(int index)
{
    tCameraNodeData data;
    data.Name = kFrontEndCameraScripts[index].Name;
    data.Reverse = kFrontEndCameraScripts[index].Reverse;
    data.Speed = kFrontEndCameraScripts[index].Speed;
    if (Script != index) {
        data.Start = kFrontEndCameraScripts[index].Start;
        data.End = kFrontEndCameraScripts[index].End;
        if (Node) {
            delete Node;
        }
        Node = new ("camnode", 0x40000000) cCameraNode(3, &data);
        Node->startAnimation(&data);
        Script = index;
    }
}
#endif

INCLUDE_ASM("fe/fe3danim", __19cFE3DCameraCombined);
#ifdef SKIP_ASM
cFE3DCameraCombined::cFE3DCameraCombined()
    : Place(0),
      CharacterPlace(0),
      VenuePlace(0)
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
    if (Visible) {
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

INCLUDE_ASM("fe/fe3danim", moveToCharacter__19cFE3DCameraCombinedc);
#ifdef SKIP_ASM
void cFE3DCameraCombined::moveToCharacter(char index)
{
    if (index == (CharacterPlace + 1) % 12) {
        switch (index) {
        case kCharacterPlace_Mac:
            startScript(kFECam_CharacterCycleRight + kCharacterPlace_Mac);
            break;
        case kCharacterPlace_Kaori:
            startScript(kFECam_CharacterCycleRight + kCharacterPlace_Kaori);
            break;
        case kCharacterPlace_Psymon:
            startScript(kFECam_CharacterCycleRight + kCharacterPlace_Psymon);
            break;
        case kCharacterPlace_Brodi:
            startScript(kFECam_CharacterCycleRight + kCharacterPlace_Brodi);
            break;
        case kCharacterPlace_Eddie:
            startScript(kFECam_CharacterCycleRight + kCharacterPlace_Eddie);
            break;
        case kCharacterPlace_Elise:
            startScript(kFECam_CharacterCycleRight + kCharacterPlace_Elise);
            break;
        case kCharacterPlace_Marisol:
            startScript(kFECam_CharacterCycleRight + kCharacterPlace_Marisol);
            break;
        case kCharacterPlace_Seeiah:
            startScript(kFECam_CharacterCycleRight + kCharacterPlace_Seeiah);
            break;
        case kCharacterPlace_Luther:
            startScript(kFECam_CharacterCycleRight + kCharacterPlace_Luther);
            break;
        case kCharacterPlace_JP:
            startScript(kFECam_CharacterCycleRight + kCharacterPlace_JP);
            break;
        case kCharacterPlace_Zoe:
            startScript(kFECam_CharacterCycleRight + kCharacterPlace_Zoe);
            break;
        case kCharacterPlace_Moby:
            startScript(kFECam_CharacterCycleRight + kCharacterPlace_Moby);
            break;
        }
    } else {
        switch (index) {
        case kCharacterPlace_Mac:
            startScript(kFECam_CharacterCycleLeft);
            break;
        case kCharacterPlace_Kaori:
            startScript(kFECam_CharacterCycleLeft + 11);
            break;
        case kCharacterPlace_Psymon:
            startScript(kFECam_CharacterCycleLeft + 10);
            break;
        case kCharacterPlace_Brodi:
            startScript(kFECam_CharacterCycleLeft + 9);
            break;
        case kCharacterPlace_Eddie:
            startScript(kFECam_CharacterCycleLeft + 8);
            break;
        case kCharacterPlace_Elise:
            startScript(kFECam_CharacterCycleLeft + 7);
            break;
        case kCharacterPlace_Marisol:
            startScript(kFECam_CharacterCycleLeft + 6);
            break;
        case kCharacterPlace_Seeiah:
            startScript(kFECam_CharacterCycleLeft + 5);
            break;
        case kCharacterPlace_Luther:
            startScript(kFECam_CharacterCycleLeft + 4);
            break;
        case kCharacterPlace_JP:
            startScript(kFECam_CharacterCycleLeft + 3);
            break;
        case kCharacterPlace_Zoe:
            startScript(kFECam_CharacterCycleLeft + 2);
            break;
        case kCharacterPlace_Moby:
            startScript(kFECam_CharacterCycleLeft + 1);
            break;
        }
    }
    CharacterPlace = index;
    Place = kFECamPlace_CharacterCycle;
}
#endif

INCLUDE_ASM("fe/fe3danim", showCharacter__19cFE3DCameraCombinedc);
#ifdef SKIP_ASM
void cFE3DCameraCombined::showCharacter(char index)
{
    switch (index) {
    case kCharacterPlace_Mac:
        startScript(kFECam_CharacterSelectStart + kCharacterPlace_Mac);
        break;
    case kCharacterPlace_Kaori:
        startScript(kFECam_CharacterSelectStart + kCharacterPlace_Kaori);
        break;
    case kCharacterPlace_Psymon:
        startScript(kFECam_CharacterSelectStart + kCharacterPlace_Psymon);
        break;
    case kCharacterPlace_Brodi:
        startScript(kFECam_CharacterSelectStart + kCharacterPlace_Brodi);
        break;
    case kCharacterPlace_Eddie:
        startScript(kFECam_CharacterSelectStart + kCharacterPlace_Eddie);
        break;
    case kCharacterPlace_Elise:
        startScript(kFECam_CharacterSelectStart + kCharacterPlace_Elise);
        break;
    case kCharacterPlace_Marisol:
        startScript(kFECam_CharacterSelectStart + kCharacterPlace_Marisol);
        break;
    case kCharacterPlace_Seeiah:
        startScript(kFECam_CharacterSelectStart + kCharacterPlace_Seeiah);
        break;
    case kCharacterPlace_Luther:
        startScript(kFECam_CharacterSelectStart + kCharacterPlace_Luther);
        break;
    case kCharacterPlace_JP:
        startScript(kFECam_CharacterSelectStart + kCharacterPlace_JP);
        break;
    case kCharacterPlace_Zoe:
        startScript(kFECam_CharacterSelectStart + kCharacterPlace_Zoe);
        break;
    case kCharacterPlace_Moby:
        startScript(kFECam_CharacterSelectStart + kCharacterPlace_Moby);
        break;
    }
    CharacterPlace = index;
    Place = kFECamPlace_CharacterSelectStart;
}
#endif

INCLUDE_ASM("fe/fe3danim", showChosenCharacter__19cFE3DCameraCombinedc);
#ifdef SKIP_ASM
void cFE3DCameraCombined::showChosenCharacter(char index)
{
    switch (index) {
    case kCharacterPlace_Mac:
        startScript(kFECam_CharacterSelect + kCharacterPlace_Mac);
        break;
    case kCharacterPlace_Kaori:
        startScript(kFECam_CharacterSelect + kCharacterPlace_Kaori);
        break;
    case kCharacterPlace_Psymon:
        startScript(kFECam_CharacterSelect + kCharacterPlace_Psymon);
        break;
    case kCharacterPlace_Brodi:
        startScript(kFECam_CharacterSelect + kCharacterPlace_Brodi);
        break;
    case kCharacterPlace_Eddie:
        startScript(kFECam_CharacterSelect + kCharacterPlace_Eddie);
        break;
    case kCharacterPlace_Elise:
        startScript(kFECam_CharacterSelect + kCharacterPlace_Elise);
        break;
    case kCharacterPlace_Marisol:
        startScript(kFECam_CharacterSelect + kCharacterPlace_Marisol);
        break;
    case kCharacterPlace_Seeiah:
        startScript(kFECam_CharacterSelect + kCharacterPlace_Seeiah);
        break;
    case kCharacterPlace_Luther:
        startScript(kFECam_CharacterSelect + kCharacterPlace_Luther);
        break;
    case kCharacterPlace_JP:
        startScript(kFECam_CharacterSelect + kCharacterPlace_JP);
        break;
    case kCharacterPlace_Zoe:
        startScript(kFECam_CharacterSelect + kCharacterPlace_Zoe);
        break;
    case kCharacterPlace_Moby:
        startScript(kFECam_CharacterSelect + kCharacterPlace_Moby);
        break;
    }
    CharacterPlace = index;
    Place = kFECamPlace_CharacterChosen;
}
#endif

INCLUDE_ASM("fe/fe3danim", showCharacterToModify__19cFE3DCameraCombinedc);
#ifdef SKIP_ASM
void cFE3DCameraCombined::showCharacterToModify(char index)
{
    switch (index) {
    case kCharacterPlace_Mac:
        startScript(kFECam_CharacterSelectEnd + kCharacterPlace_Mac);
        break;
    case kCharacterPlace_Kaori:
        startScript(kFECam_CharacterSelectEnd + kCharacterPlace_Kaori);
        break;
    case kCharacterPlace_Psymon:
        startScript(kFECam_CharacterSelectEnd + kCharacterPlace_Psymon);
        break;
    case kCharacterPlace_Brodi:
        startScript(kFECam_CharacterSelectEnd + kCharacterPlace_Brodi);
        break;
    case kCharacterPlace_Eddie:
        startScript(kFECam_CharacterSelectEnd + kCharacterPlace_Eddie);
        break;
    case kCharacterPlace_Elise:
        startScript(kFECam_CharacterSelectEnd + kCharacterPlace_Elise);
        break;
    case kCharacterPlace_Marisol:
        startScript(kFECam_CharacterSelectEnd + kCharacterPlace_Marisol);
        break;
    case kCharacterPlace_Seeiah:
        startScript(kFECam_CharacterSelectEnd + kCharacterPlace_Seeiah);
        break;
    case kCharacterPlace_Luther:
        startScript(kFECam_CharacterSelectEnd + kCharacterPlace_Luther);
        break;
    case kCharacterPlace_JP:
        startScript(kFECam_CharacterSelectEnd + kCharacterPlace_JP);
        break;
    case kCharacterPlace_Zoe:
        startScript(kFECam_CharacterSelectEnd + kCharacterPlace_Zoe);
        break;
    case kCharacterPlace_Moby:
        startScript(kFECam_CharacterSelectEnd + kCharacterPlace_Moby);
        break;
    }
    CharacterPlace = index;
    Place = kFECamPlace_CharacterModify;
}
#endif

INCLUDE_ASM("fe/fe3danim", moveForBoard__19cFE3DCameraCombinedi);
#ifdef SKIP_ASM
void cFE3DCameraCombined::moveForBoard(int flag)
{
    if (flag == 0) {
        switch (CharacterPlace) {
        case kCharacterPlace_Mac:
            startScript(kFECam_ModifyBoard + kCharacterPlace_Mac);
            break;
        case kCharacterPlace_Kaori:
            startScript(kFECam_ModifyBoard + kCharacterPlace_Kaori);
            break;
        case kCharacterPlace_Psymon:
            startScript(kFECam_ModifyBoard + kCharacterPlace_Psymon);
            break;
        case kCharacterPlace_Brodi:
            startScript(kFECam_ModifyBoard + kCharacterPlace_Brodi);
            break;
        case kCharacterPlace_Eddie:
            startScript(kFECam_ModifyBoard + kCharacterPlace_Eddie);
            break;
        case kCharacterPlace_Elise:
            startScript(kFECam_ModifyBoard + kCharacterPlace_Elise);
            break;
        case kCharacterPlace_Marisol:
            startScript(kFECam_ModifyBoard + kCharacterPlace_Marisol);
            break;
        case kCharacterPlace_Seeiah:
            startScript(kFECam_ModifyBoard + kCharacterPlace_Seeiah);
            break;
        case kCharacterPlace_Luther:
            startScript(kFECam_ModifyBoard + kCharacterPlace_Luther);
            break;
        case kCharacterPlace_JP:
            startScript(kFECam_ModifyBoard + kCharacterPlace_JP);
            break;
        case kCharacterPlace_Zoe:
            startScript(kFECam_ModifyBoard + kCharacterPlace_Zoe);
            break;
        case kCharacterPlace_Moby:
            startScript(kFECam_ModifyBoard + kCharacterPlace_Moby);
            break;
        }
    } else {
        switch (CharacterPlace) {
        case kCharacterPlace_Mac:
            startScript(kFECam_ModifyBoardBack + kCharacterPlace_Mac);
            break;
        case kCharacterPlace_Kaori:
            startScript(kFECam_ModifyBoardBack + kCharacterPlace_Kaori);
            break;
        case kCharacterPlace_Psymon:
            startScript(kFECam_ModifyBoardBack + kCharacterPlace_Psymon);
            break;
        case kCharacterPlace_Brodi:
            startScript(kFECam_ModifyBoardBack + kCharacterPlace_Brodi);
            break;
        case kCharacterPlace_Eddie:
            startScript(kFECam_ModifyBoardBack + kCharacterPlace_Eddie);
            break;
        case kCharacterPlace_Elise:
            startScript(kFECam_ModifyBoardBack + kCharacterPlace_Elise);
            break;
        case kCharacterPlace_Marisol:
            startScript(kFECam_ModifyBoardBack + kCharacterPlace_Marisol);
            break;
        case kCharacterPlace_Seeiah:
            startScript(kFECam_ModifyBoardBack + kCharacterPlace_Seeiah);
            break;
        case kCharacterPlace_Luther:
            startScript(kFECam_ModifyBoardBack + kCharacterPlace_Luther);
            break;
        case kCharacterPlace_JP:
            startScript(kFECam_ModifyBoardBack + kCharacterPlace_JP);
            break;
        case kCharacterPlace_Zoe:
            startScript(kFECam_ModifyBoardBack + kCharacterPlace_Zoe);
            break;
        case kCharacterPlace_Moby:
            startScript(kFECam_ModifyBoardBack + kCharacterPlace_Moby);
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
        switch (CharacterPlace) {
        case kCharacterPlace_Mac:
            startScript(kFECam_ModifyOutfit + kCharacterPlace_Mac);
            break;
        case kCharacterPlace_Kaori:
            startScript(kFECam_ModifyOutfit + kCharacterPlace_Kaori);
            break;
        case kCharacterPlace_Psymon:
            startScript(kFECam_ModifyOutfit + kCharacterPlace_Psymon);
            break;
        case kCharacterPlace_Brodi:
            startScript(kFECam_ModifyOutfit + kCharacterPlace_Brodi);
            break;
        case kCharacterPlace_Eddie:
            startScript(kFECam_ModifyOutfit + kCharacterPlace_Eddie);
            break;
        case kCharacterPlace_Elise:
            startScript(kFECam_ModifyOutfit + kCharacterPlace_Elise);
            break;
        case kCharacterPlace_Marisol:
            startScript(kFECam_ModifyOutfit + kCharacterPlace_Marisol);
            break;
        case kCharacterPlace_Seeiah:
            startScript(kFECam_ModifyOutfit + kCharacterPlace_Seeiah);
            break;
        case kCharacterPlace_Luther:
            startScript(kFECam_ModifyOutfit + kCharacterPlace_Luther);
            break;
        case kCharacterPlace_JP:
            startScript(kFECam_ModifyOutfit + kCharacterPlace_JP);
            break;
        case kCharacterPlace_Zoe:
            startScript(kFECam_ModifyOutfit + kCharacterPlace_Zoe);
            break;
        case kCharacterPlace_Moby:
            startScript(kFECam_ModifyOutfit + kCharacterPlace_Moby);
            break;
        }
    } else {
        switch (CharacterPlace) {
        case kCharacterPlace_Mac:
            startScript(kFECam_ModifyOutfitBack + kCharacterPlace_Mac);
            break;
        case kCharacterPlace_Kaori:
            startScript(kFECam_ModifyOutfitBack + kCharacterPlace_Kaori);
            break;
        case kCharacterPlace_Psymon:
            startScript(kFECam_ModifyOutfitBack + kCharacterPlace_Psymon);
            break;
        case kCharacterPlace_Brodi:
            startScript(kFECam_ModifyOutfitBack + kCharacterPlace_Brodi);
            break;
        case kCharacterPlace_Eddie:
            startScript(kFECam_ModifyOutfitBack + kCharacterPlace_Eddie);
            break;
        case kCharacterPlace_Elise:
            startScript(kFECam_ModifyOutfitBack + kCharacterPlace_Elise);
            break;
        case kCharacterPlace_Marisol:
            startScript(kFECam_ModifyOutfitBack + kCharacterPlace_Marisol);
            break;
        case kCharacterPlace_Seeiah:
            startScript(kFECam_ModifyOutfitBack + kCharacterPlace_Seeiah);
            break;
        case kCharacterPlace_Luther:
            startScript(kFECam_ModifyOutfitBack + kCharacterPlace_Luther);
            break;
        case kCharacterPlace_JP:
            startScript(kFECam_ModifyOutfitBack + kCharacterPlace_JP);
            break;
        case kCharacterPlace_Zoe:
            startScript(kFECam_ModifyOutfitBack + kCharacterPlace_Zoe);
            break;
        case kCharacterPlace_Moby:
            startScript(kFECam_ModifyOutfitBack + kCharacterPlace_Moby);
            break;
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3danim", goToPlace__19cFE3DCameraCombinedi);
#ifdef SKIP_ASM
int cFE3DCameraCombined::goToPlace(int value)
{
    if (Place == value) {
        return 0;
    }
    int previous = Place;
    cFE3D* scene = cAppMan::TheAppMan->FE3D;
    int result = 0;
    switch (value) {
    case kFECamPlace_Title:
        result = previous != 0;
        startScript(kFECam_ModeSelectIntroStart);
        break;
    case kFECamPlace_ModeSelect:
        if (previous == kFECamPlace_Title) {
            startScript(kFECam_ModeSelectIntro);
        } else {
            switch (scene->Mode) {
            case kFEMode_Practice:
            case kFEMode_TrickTutorial:
            case kFEMode_FreeRide:
                startScript(kFECam_Practice);
                value = kFECamPlace_Practice;
                break;
            case kFEMode_SingleEvent:
                startScript(kFECam_SingleEvent);
                value = kFECamPlace_SingleEvent;
                break;
            case kFEMode_WorldCircuit:
                startScript(kFECam_WorldCircuit);
                value = kFECamPlace_WorldCircuit;
                break;
            }
        }
        break;
    case kFECamPlace_SingleEvent:
        switch (Place) {
        case kFECamPlace_Practice:
            startScript(kFECam_PracticeToSingleEvent);
            break;
        case kFECamPlace_WorldCircuit:
            startScript(kFECam_WorldCircuitToSingleEvent);
            break;
        }
        break;
    case kFECamPlace_WorldCircuit:
        startScript(kFECam_SingleEventToWorldCircuit);
        break;
    case kFECamPlace_Practice:
        startScript(kFECam_SingleEventToPractice);
        break;
    case kFECamPlace_CharacterSelect:
        switch (scene->Mode) {
        case kFEMode_Practice:
        case kFEMode_TrickTutorial:
        case kFEMode_FreeRide:
            if (cAppMan::TheAppMan->Language == kLanguageJapanese) {
                startScript(kFECam_PracticeToCharactersJP);
            } else {
                startScript(kFECam_PracticeToCharacters);
            }
            break;
        case kFEMode_SingleEvent:
            if (cAppMan::TheAppMan->Language == kLanguageJapanese) {
                startScript(kFECam_SingleEventToCharactersJP);
            } else {
                startScript(kFECam_SingleEventToCharacters);
            }
            break;
        case kFEMode_WorldCircuit:
            if (cAppMan::TheAppMan->Language == kLanguageJapanese) {
                startScript(kFECam_WorldCircuitToCharactersJP);
            } else {
                startScript(kFECam_WorldCircuitToCharacters);
            }
            break;
        }
        break;
    case kFECamPlace_VenueSelect:
        startScript(kFECam_VenueIntro);
        VenuePlace = 0;
        break;
    }
    Place = value;
    return result;
}
#endif

INCLUDE_ASM("fe/fe3danim", moveToPreviousVenue__19cFE3DCameraCombinedc);
#ifdef SKIP_ASM
void cFE3DCameraCombined::moveToPreviousVenue(char index)
{
    switch (index) {
    case 0:
        startScript(kFECam_VenueCycleLeft);
        break;
    case 1:
        startScript(kFECam_VenueCycleLeft + 9);
        break;
    case 2:
        startScript(kFECam_VenueCycleLeft + 8);
        break;
    case 3:
        startScript(kFECam_VenueCycleLeft + 7);
        break;
    case 4:
        startScript(kFECam_VenueCycleLeft + 6);
        break;
    case 5:
        startScript(kFECam_VenueCycleLeft + 5);
        break;
    case 6:
        startScript(kFECam_VenueCycleLeft + 4);
        break;
    case 7:
        startScript(kFECam_VenueCycleLeft + 3);
        break;
    case 8:
        startScript(kFECam_VenueCycleLeft + 2);
        break;
    case 9:
        startScript(kFECam_VenueCycleLeft + 1);
        break;
    }
    VenuePlace = index;
}
#endif

INCLUDE_ASM("fe/fe3danim", moveToNextVenue__19cFE3DCameraCombinedc);
#ifdef SKIP_ASM
void cFE3DCameraCombined::moveToNextVenue(char index)
{
    switch (index) {
    case 0:
        startScript(kFECam_VenueCycleRight);
        break;
    case 1:
        startScript(kFECam_VenueCycleRight + 1);
        break;
    case 2:
        startScript(kFECam_VenueCycleRight + 2);
        break;
    case 3:
        startScript(kFECam_VenueCycleRight + 3);
        break;
    case 4:
        startScript(kFECam_VenueCycleRight + 4);
        break;
    case 5:
        startScript(kFECam_VenueCycleRight + 5);
        break;
    case 6:
        startScript(kFECam_VenueCycleRight + 6);
        break;
    case 7:
        startScript(kFECam_VenueCycleRight + 7);
        break;
    case 8:
        startScript(kFECam_VenueCycleRight + 8);
        break;
    case 9:
        startScript(kFECam_VenueCycleRight + 9);
        break;
    }
    VenuePlace = index;
}
#endif

INCLUDE_ASM("fe/fe3danim", showChosenVenue__19cFE3DCameraCombinedc);
#ifdef SKIP_ASM
void cFE3DCameraCombined::showChosenVenue(char index)
{
    switch (VenuePlace) {
    case 0:
        startScript(kFECam_VenueChoose);
        break;
    case 1:
        startScript(kFECam_VenueChoose + 1);
        break;
    case 2:
        startScript(kFECam_VenueChoose + 2);
        break;
    case 3:
        startScript(kFECam_VenueChoose + 3);
        break;
    case 4:
        startScript(kFECam_VenueChoose + 4);
        break;
    case 5:
        startScript(kFECam_VenueChoose + 5);
        break;
    case 6:
        startScript(kFECam_VenueChoose + 6);
        break;
    case 7:
        startScript(kFECam_VenueChoose + 7);
        break;
    case 8:
        startScript(kFECam_VenueChoose + 8);
        break;
    case 9:
        startScript(kFECam_VenueChoose + 9);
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

INCLUDE_ASM("fe/fe3danim", getVenuePlace__19cFE3DCameraCombined);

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
