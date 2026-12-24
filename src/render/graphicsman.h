#ifndef RENDER_GRAPHICSMAN_H
#define RENDER_GRAPHICSMAN_H

// Descriptive file name. The graphics manager's base class and what goes with it, apart from the PS2's own classes.

#include "common.h"
#include "object/materialrecord.h"
#include "math/vector.h"
#include "math/matrix.h"
#include "render/graphicstypes.h"
#include "render/mdfblendedmatrix.h"
#include "math/vector2.h"
#include "shape.h"

class cPS2TexMan;
class cPS2DrawStateMan;
class cBezierMan;
struct tPatchRecord;
struct tPatchCacheRef;
class cPS2GraphicsMan;
class tPS2DrawState;
typedef tPS2DrawState tDrawState;
class cFont;
class cGridMesh;
struct tBxVertex;
struct tParticleEmitter;
struct tCharModel;
class cBoarderModel;
struct tSnowBoxData;
struct tARGB;
struct tMdfBlendedMatrix;
class cBoarderModelPart;
struct tInstanceRecord;
struct tModelRecord;
struct tMeshQuadRecord;

// How cPS2GraphicsMan::RenderModel sorts models with alpha (our names): by their distance only when there is one view.
enum eModelSort {
    MODELSORT_NONE = 0,
    MODELSORT_DEPTH = 1,
};

// How the picture is fitted to the TV.
enum GMDisplayFormat {
    GM_FULLSCREEN = 0,
    GM_WIDESCREEN = 1,
    GM_ANIMORPHIC = 2,
};

// The format of a texture's pixels (SSX 3's names). SSX 3 has more of them, and there INDEX8 is 9.
enum eGMTexelFormat {
    GM_TEXEL_ARGB8888 = 0,
    GM_TEXEL_ARGB1555 = 2,
    GM_TEXEL_INDEX8 = 4, // 8 bit with a palette
};

// The format of a palette's colours (SSX 3's names).
enum eGMClutFormat {
    GM_CLUT_NONE = 0,
    GM_CLUT_ARGB8888 = 1,
};

// How a texture added to the graphics manager is held.
enum eGMTexLockType {
    GM_TEXTYPE_DYNAMIC = 0,
    GM_TEXTYPE_LOCKED = 1,
    GM_TEXTYPE_LOCKED8H = 2,
    GM_TEXTYPE_WINDOW = 3,
    GM_TEXTYPE_VRAM = 4,
};

// How what is drawn is blended with the picture (our names; the values from cGSPacket::setAlpha). S is the new colour, A its
// alpha, D the picture and F the value given to SetFixAlpha.
enum eGMBlendMode {
    GM_BLEND_OPAQUE = 0, // S
    GM_BLEND_KEEP = 1, // D: only the depth and the alpha are drawn
    GM_BLEND_SCALE = 2, // D * A
    GM_BLEND_ALPHA = 3, // S * A + D * (1 - A)
    GM_BLEND_DARKEN = 4, // D * (1 - A)
    GM_BLEND_ADD = 5, // S * A + D
    GM_BLEND_INVERT = 6, // (D - S) * A
    GM_BLEND_SUBTRACT = 7, // D - S * A
    GM_BLEND_BRIGHTEN = 8, // D * (1 + A)
    GM_BLEND_ALPHA_FIXED = 9, // S * F + D * (1 - F)
    GM_BLEND_ADD_FIXED = 10, // S * F + D
};

// How a second texture is put on what the first one drew (our names).
enum eGMSecondTexture {
    GM_SECOND_ALPHA = 0, // blended by its alpha; the first one replaces the picture
    GM_SECOND_INVERT = 1,
    GM_SECOND_SUBTRACT = 2,
    GM_SECOND_KEEP = 3,
    GM_SECOND_ALPHA_FIXED = 4, // these two take SetFixAlpha's value
    GM_SECOND_ADD_FIXED = 5,
};

// What ClipBoxToView and the like say of a box (SSX 3's names, which has them in visualfx/lensfx.h).
enum GMClipCodes {
    GM_CLIPCODE_INSIDE = 0,
    GM_CLIPCODE_OUTSIDE = 1,
    GM_CLIPCODE_CROSSING = 2
};

// SetPixelTest's two tests: what a pixel's depth and alpha must be to be drawn (our names).
enum eGMDepthTest {
    GM_DEPTHTEST_GREATER = 0, // nearer than what is there
    GM_DEPTHTEST_GEQUAL = 1,
    GM_DEPTHTEST_ALWAYS = 2,
};
enum eGMAlphaTest {
    GM_ALPHATEST_NONE = 0,
    GM_ALPHATEST_LESS = 1,
    GM_ALPHATEST_GREATER = 2,
};

// What SetTextureClamp does with texture coordinates outside the texture (our names).
enum eGMTextureClamp {
    GM_CLAMP_REPEAT = 0,
    GM_CLAMP_EDGE = 1,
    GM_CLAMP_NONE = 2, // left as it is: the patches set their own
};

// When a call is drawn within its layer (our names).
enum eGMAlphaSort {
    GM_ALPHASORT_FIRST = 0,
    GM_ALPHASORT_SECOND = 1,
    GM_ALPHASORT_KEY = 2, // after those two, by SetAlphaSort's second value
};

// The programs that VU1 draws with, a value of tPS2DrawState::Shader (our names).
enum eVu1Shader {
    SHADER_NONE = 0,
    SHADER_PATCH_8X8 = 1,
    SHADER_PATCH_6X6 = 2,
    SHADER_PATCH_4X4 = 3,
    SHADER_PATCH_MIXED = 4,
    SHADER_MODEL = 5,
    SHADER_PARTICLES = 6,
    SHADER_SNOW = 7,
    SHADER_CHARACTER = 8,
    SHADER_CHARACTER_SHADOW = 9,
};

// What GetMeshQuad reads a quad's packed corners through.
struct tMeshQuadContext {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Material; // its index in the model's material block
    /* 0x08 */ int Unknown08;
    /* 0x0C */ char* Data; // its DMA packet: UVs at 0x90, normals at 0xD0, vertices at 0x100
    /* 0x10 */ unsigned long* UVOffsetPacket; // descriptive name: RenderModel writes the UV offset here
};
struct tMeshQuadRecord {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ t3Vector BBoxMin; // this name and the next two are the course resolver's (tPS2Mesh)
    /* 0x10 */ t3Vector BBoxMax;
    /* 0x1C */ int Flags; // bit 0: its triangles have two sides
    /* 0x20 */ int NumContexts;
    /* 0x24 */ char Unknown24[4];
    /* 0x28 */ tMeshQuadContext** Contexts;
};

// One display mode.
struct tDisplayMode {
    /* 0x00 */ char Name[0x80];
    /* 0x80 */ unsigned int FrameWidth;
    /* 0x84 */ unsigned int FrameHeight;
    /* 0x88 */ int FramePSM; // the frame buffer's pixel format, SCE_GS_PSM...
    /* 0x8C */ int ZPSM; // the z buffer's
    /* 0x90 */ int Interlace;
};

// The window of the current viewport in whole pixels.
struct tViewportWindow {
    tViewportWindow() {}
    tViewportWindow(int x, int y, int w, int h)
    {
        X = x;
        Y = y;
        W = w;
        H = h;
    }
    /* 0x00 */ int X;
    /* 0x04 */ int Y;
    /* 0x08 */ int W;
    /* 0x0C */ int H;
};

// What SetDrawState applies to the draw state all at once.
struct tDrawStateSettings {
    /* 0x00 */ int DepthMask;
    /* 0x04 */ int DepthTest;
    /* 0x08 */ int AlphaTest;
    /* 0x0C */ float AlphaReference;
    /* 0x10 */ int DrawLayer;
    /* 0x14 */ int BlendMode;
    /* 0x18 */ int AlphaSort;
    /* 0x1C */ int AlphaSortKey;
    /* 0x20 */ int Texture0;
    /* 0x24 */ int Texture1;
    /* 0x28 */ int TextureClamp0;
    /* 0x2C */ int TextureClamp1;
};

// The list a graphics node is on (our names).
enum eGraphicsList {
    GRAPHICSLIST_FREE = 0,
    GRAPHICSLIST_USED = 1,
    GRAPHICSLIST_DELETED = 2, // deleted once the frames that draw it are done
    GRAPHICSLIST_NONE = 3
};

// One node of the manager's object lists.
struct tGraphicsNode {
    /* 0x00 */ tGraphicsNode* Next;
    /* 0x04 */ tGraphicsNode* Prev;
    /* 0x08 */ cGridMesh* Object; // deleted through its virtual destructor
    /* 0x0C */ eGraphicsList ListIndex;
    /* 0x10 */ unsigned int LastFrame; // the frame that last drew the object
};

// One strip of a grid mesh's packed vertex data.
struct tGridStrip {
    /* 0x0 */ int cnt;
    /* 0x4 */ short* Verts; // 16-bit fixed point
    /* 0x8 */ short* Uvs; // 4.12 fixed point
    /* 0xC */ short* Colours;
};

// The GS DIMX register: a 4x4 dither matrix of 3-bit entries, each followed by an unused bit.
struct tGS_DIMX {
    unsigned long DM00 : 3;
    unsigned long DM00Reserved : 1;
    unsigned long DM01 : 3;
    unsigned long DM01Reserved : 1;
    unsigned long DM02 : 3;
    unsigned long DM02Reserved : 1;
    unsigned long DM03 : 3;
    unsigned long DM03Reserved : 1;
    unsigned long DM10 : 3;
    unsigned long DM10Reserved : 1;
    unsigned long DM11 : 3;
    unsigned long DM11Reserved : 1;
    unsigned long DM12 : 3;
    unsigned long DM12Reserved : 1;
    unsigned long DM13 : 3;
    unsigned long DM13Reserved : 1;
    unsigned long DM20 : 3;
    unsigned long DM20Reserved : 1;
    unsigned long DM21 : 3;
    unsigned long DM21Reserved : 1;
    unsigned long DM22 : 3;
    unsigned long DM22Reserved : 1;
    unsigned long DM23 : 3;
    unsigned long DM23Reserved : 1;
    unsigned long DM30 : 3;
    unsigned long DM30Reserved : 1;
    unsigned long DM31 : 3;
    unsigned long DM31Reserved : 1;
    unsigned long DM32 : 3;
    unsigned long DM32Reserved : 1;
    unsigned long DM33 : 3;
    unsigned long DM33Reserved : 1;
};

// descriptive name: a window rectangle in whole pixels, kept in the draw state manager's cache.
struct tWindowRect {
    /* 0x0 */ unsigned short X;
    /* 0x2 */ unsigned short Y;
    /* 0x4 */ unsigned short W;
    /* 0x6 */ unsigned short H;
};

// The two lighting matrices SetLightMats takes.
struct tLightMats {
    /* 0x00 */ t4Matrix Matrix0;
    /* 0x40 */ t4Matrix Matrix1;
};

// A viewport's projection (our names).
enum eProjection {
    PROJECTION_PERSPECTIVE = 0,
    PROJECTION_ORTHOGRAPHIC = 1
};

// One entry of the viewport stack.
struct tViewportEntry {
    /* 0x00 */ eProjection Projection;
    /* 0x04 */ float WindowX;
    /* 0x08 */ float WindowY;
    /* 0x0C */ float WindowW;
    /* 0x10 */ float WindowH;
    /* 0x14 */ float NearZ;
    /* 0x18 */ float FarZ;
    /* 0x1C */ float FOV;
    /* 0x20 */ float ZBias; // added to the depth, to draw something in front of what it lies on
    /* 0x24 */ float Left; // the orthographic bounds
    /* 0x28 */ float Top;
    /* 0x2C */ float Right;
    /* 0x30 */ float Bottom;
};

// The state of a packet buffer (our names).
enum eVifBufState {
    VIFBUF_FREE = 0,
    VIFBUF_FILLING = 1,
    VIFBUF_READY = 2,  // queued for the render thread
    VIFBUF_SENDING = 3 // its DMA is running
};

// The graphics manager's interface. cPS2GraphicsMan has the functions and describes them.
class cGraphicsMan {
public:
    /* 0x00 */ char Unknown00[0x10];
    // vtable pointer at 0x10
    virtual ~cGraphicsMan();
    virtual void Init() = 0;
    virtual void Purge() = 0;
    virtual cBezierMan* GetBezierMan() = 0;
    virtual bool SetDisplayMode(int mode) = 0;
    virtual int SetDisplayMode(int width, int height, int colourBits, int zBits) = 0;
    virtual int GetDisplayMode(int width, int height, int colourBits, int zBits) = 0;
    virtual int GetDisplayMode() = 0;
    virtual const char* GetDisplayModeName(int mode) = 0;
    virtual int GetNumDisplayModes() = 0;
    virtual unsigned int GetScreenWidth() = 0;
    virtual unsigned int GetScreenHeight() = 0;
    virtual void SetScreenClearColour(const tRGB& colour) = 0;
    virtual bool IsRenderReady() { return true; }
    virtual bool IsRenderIdle() { return true; }
    virtual void DrawFrame() = 0;
    virtual void PushViewport() = 0;
    virtual void PopViewport() = 0;
    virtual void SetViewportWindow(float x, float y, float w, float h) = 0;
    virtual void SetViewportWindow(const tViewportWindow& window) = 0;
    virtual void SetViewportPerspective(float fov, float nearZ, float farZ) = 0;
    virtual void SetViewportOrthographic(float left, float top, float right, float bottom, float nearZ, float farZ) = 0;
    virtual void SetViewportZBias(float bias, const t4Vector& pos) = 0;
    virtual tViewportWindow GetViewportWindow() = 0;
    virtual float GetViewportFOV() = 0;
    virtual void GetViewportPerspective(float& fov, float& nearZ, float& farZ) = 0;
    virtual void PushView() = 0;
    virtual void PopView() = 0;
    virtual void SetView(float xAngle, float zAngle, float yAngle, const t4Vector& position) = 0;
    virtual void SetView(const t4Matrix& view) = 0;
    virtual const t4Matrix& GetView() = 0;
    virtual void AppendView(const t4Matrix& view) = 0;
    virtual void IdentityView() = 0;
    virtual void TranslateView(const t4Vector& translation) = 0;
    virtual void RotateView(float angle, const t4Vector& axis) = 0;
    virtual void SetTVDisplayFormat(GMDisplayFormat format) = 0;
    virtual void SetTVDisplayFormat(const tTVDisplayFormat& format) = 0;
    virtual const tTVDisplayFormat& GetTVDisplayFormat() = 0;
    virtual void InitTextures(int value) = 0;
    virtual void UploadTextures() = 0;
    virtual void PurgeTextures() = 0;
    virtual int AddTexture(const SHAPE* shape, const char* name, eGMTexLockType lockType) = 0;
    virtual int AddTexture(const char* data, const char* name, unsigned int width, unsigned int height, unsigned int
                           mipLevels, int texelFormat, int clutFormat, const char* clut, eGMTexLockType lockType) =
                           0;
    virtual void SetNewTextureData(int textureId, const SHAPE* shape) = 0;
    virtual void SetNewTextureData(int textureId, const char* data, const char* clut) = 0;
    virtual int AddLockedFrameTexture(int width, int height, int texelFormat) = 0;
    virtual bool LockFrameToTexture(int textureId) = 0;
    virtual bool RestoreFrameLock() = 0;
    virtual void ShadowClearLockTexture(int textureId, const tARGB& colour) = 0;
    virtual unsigned int GetTextureWidth(int textureId) = 0;
    virtual unsigned int GetTextureHeight(int textureId) = 0;
    virtual void PushDrawState() = 0;
    virtual void PopDrawState() = 0;
    virtual void SetDefaultDrawState() = 0;
    virtual void SetDrawState(const tDrawStateSettings& settings) = 0;
    virtual void SetDepthMask(int value) = 0;
    virtual void SetPixelTest(int value, int value2, float f) = 0;
    virtual void SetDrawLayer(int value) = 0;
    virtual int GetDrawLayer() = 0;
    virtual void SetBlendMode(int value) = 0;
    virtual void SetAlphaSort(int value, int value2) = 0;
    virtual void SetTexture(int textureId, unsigned int context) = 0;
    virtual void SetTextureClamp(int value, int selector) = 0;
    virtual void SetSecondTextureMode(int mode, int selector) = 0;
    virtual unsigned char GetBlendMode() = 0;
    virtual unsigned char GetAlphaSort() = 0;
    virtual void SetLightMats(const tLightMats& mats) = 0;
    virtual void DrawMenuStrip(int numVertices, const tBxVertex* vertices, int unknown) = 0;
    virtual cGridMesh* CreateGridMesh(int width, int height, int flags) = 0;
    virtual int DeleteGridMesh(cGridMesh* mesh) = 0;
    virtual void RenderLineStrip(int numVertices, const tBxVertex* vertices, int unknown) = 0;
    virtual void DrawSprite(const t4Vector& position, const t2Vector& size, const t2Vector& uv0,
                            const t2Vector& uv1, const tARGB& colour) = 0;
    virtual void DrawString3D(cFont& font, float x, float y, const char* text, float scaleX, float scaleY, float
                              scaleU, float scaleV, const tARGB& colour, float z) = 0;
    virtual void DrawString3D(cFont& font, float x, float y, const unsigned short* text, float scaleX, float scaleY,
                              float scaleU, float scaleV, const tARGB& colour, float z) = 0;
    virtual void RenderParticleEmitter(const tParticleEmitter& emitter) = 0;
    virtual void RenderSnowBoxFlakes(const tSnowBoxData& data) = 0;
    virtual void DrawSphere(const t4Vector& center, float radius, const tARGB& colour, int detail) = 0;
    virtual int GetOutCode(const t4Vector& pos) = 0;
    virtual t4Vector GetScreenCoord(const t4Vector& pos) = 0;
    virtual int ClipBoxToView(const t4Vector& min, const t4Vector& max) = 0;
    virtual int ClipBoundBox(const t4Vector& min, const t4Vector& max, const t4Matrix& transform) = 0;
    virtual int ClipBoxToGuardBand(const t4Vector& min, const t4Vector& max) = 0;
    virtual int func_001EA300() { return 0; }
    virtual int func_001EA2F8() { return 0; }
    virtual void RenderModel(const tModelRecord* model, const tMaterialBlockRecord* materials,
                             const t4Matrix& transform, const t4Matrix* texMats, const t4Matrix* animMats,
                             const t2Vector* uvOffset) = 0;
    virtual void GetMeshQuad(const tMeshQuadRecord* mesh, t3Vector* verts, t3Vector* normals, t2Vector* uvs) = 0;
    virtual void SetShinyBoarder(bool) {}
    virtual void clearPatches() = 0;
    virtual void drawPatches() = 0;
    virtual void addPatch(tPatchRecord* patch, const unsigned char* lod, const tPatchCacheRef* cache, bool
                               flag) = 0;
    virtual void AddProjectiveTexture(const t4Vector* vector, const t4Matrix* first, const t4Matrix* second, float value,
                               int index) = 0;
    virtual void DrawCharModel(const tCharModel* model, const t4Matrix* matrices) = 0;
    virtual void func_001EA2E8(cBoarderModelPart* part, float* weights) {}
    virtual void SetShadowCharMatrices(int unknown, int unknown2, const unsigned long* matrix,
        const unsigned long* vector,
                               const unsigned long* vector2) = 0;
    virtual void DrawCharShadowModel(int flag, int unknown, const cBoarderModel* model, const tARGB& colour) = 0;
    virtual void func_001EA2E0() {}
    virtual void* getCurrentFrameCount() { return 0; }
    virtual void GenerateBlendedMatrices(const t4Matrix* matrices, int* partOffsets, const tMdfBlendedMatrix* table,
                                        int count, t4Matrix* out) = 0;
    virtual void SetLensFXCallBack(void (*callback)(void* data), void* data) = 0;

    static cPS2GraphicsMan* construct(); // makes the PS2 graphics manager
};

// A grid mesh's interface; cPS2GridMesh has the functions.
class cGridMesh {
public:
    virtual ~cGridMesh();
    virtual bool IsOk() = 0;
    virtual void Update(t3Vector* verts) = 0;
    virtual void Update(t2Vector* uvs) = 0;
    virtual void Update(t3Vector* verts, t3Vector* colours) = 0;
    virtual void Update(t3Vector* verts, t3Vector* colours, t2Vector* uvs) = 0;
    virtual void Render(const t4Matrix* instanceMatrix, const tMaterialBlockRecord* materials,
                        t4Matrix* textureMatrix) = 0;
    virtual void Render(const t4Matrix* instanceMatrix, int texture, t4Matrix* textureMatrix) = 0;
};

// A vertex of a line strip.
struct tBxVertex {
    /* 0x00 */ float U;
    /* 0x04 */ float V;
    /* 0x08 */ float Q; // the texture's perspective, 1 for flat drawing
    /* 0x0C */ float Pad;
    /* 0x10 */ unsigned int R;
    /* 0x14 */ unsigned int G;
    /* 0x18 */ unsigned int B;
    /* 0x1C */ unsigned int A;
    /* 0x20 */ t4Vector Position;
};

#endif /* RENDER_GRAPHICSMAN_H */
