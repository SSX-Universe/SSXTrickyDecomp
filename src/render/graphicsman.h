#ifndef RENDER_GRAPHICSMAN_H
#define RENDER_GRAPHICSMAN_H

// Descriptive file name. The graphics manager's base class and what goes with it, apart from the PS2's own classes: retail has the
// functions of cPS2LightMan between those of cGridMesh and tPS2DrawState, so the light manager's header stood between these two.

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
typedef tPS2DrawState tDrawState; // the draw state the manager keeps in a stack (0x1C bytes; SSX 3's is 0x14)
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

// What cPS2GraphicsMan::Unknown640 holds (unnamed): 1 with one view, 0 with two or more.
enum tUnknown640 {
    kUnknown640_0 = 0,
    kUnknown640_1 = 1,
};

// How the picture is fitted to the TV (SSX 3's, from the PSP names).
enum GMDisplayFormat {
    GM_FULLSCREEN = 0,
    GM_WIDESCREEN = 1,
    GM_ANIMORPHIC = 2,
};

// How a texture added to the graphics manager is held (SSX 3's, from the PSP names).
enum eGMTexLockType {
    GM_TEXTYPE_DYNAMIC = 0,
    GM_TEXTYPE_LOCKED = 1,
    GM_TEXTYPE_LOCKED8H = 2,
    GM_TEXTYPE_WINDOW = 3,
    GM_TEXTYPE_VRAM = 4,
};

// What GetMeshQuad reads a quad's packed corners through (unnamed).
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
    /* 0x20 */ int Unknown20; // how many contexts it has, summed over a model's meshes by cUVScrollNode
    /* 0x24 */ char Unknown24[4];
    /* 0x28 */ tMeshQuadContext** Contexts;
};

// One display mode (stride 0x94 in Tricky; SSX 3's is 0xA4). The name comes first; GetScreenWidth and
// GetScreenHeight read the frame size.
struct tDisplayMode {
    /* 0x00 */ char Name[0x80];
    /* 0x80 */ unsigned int FrameWidth;
    /* 0x84 */ unsigned int FrameHeight;
    /* 0x88 */ int FramePSM; // 0 is a 32 bit frame buffer, 1 is 24 bit
    /* 0x8C */ int ZPSM; // 0x31 is a 24 bit z buffer
    /* 0x90 */ int Unknown90;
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

// What SetDrawState applies to the draw state through the setters of slots 55-62 (no names yet).
struct tDrawStateSettings {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int Unknown08;
    /* 0x0C */ float Unknown0C;
    /* 0x10 */ int Unknown10;
    /* 0x14 */ int Unknown14;
    /* 0x18 */ int Unknown18;
    /* 0x1C */ int Unknown1C;
    /* 0x20 */ int Unknown20;
    /* 0x24 */ int Unknown24;
    /* 0x28 */ int Unknown28;
    /* 0x2C */ int Unknown2C;
};

// The list a graphics node is on (descriptive names; an enum because its store doesn't alias the lists' counts).
enum eGraphicsList {
    GRAPHICSLIST_FREE = 0,
    GRAPHICSLIST_USED = 1,
    GRAPHICSLIST_DELETED = 2, // deleted once the frames that draw it are done
    GRAPHICSLIST_NONE = 3
};

// One node of the manager's four-list pool (0x14 bytes). List 3 is the unlinked state.
struct tGraphicsNode {
    /* 0x00 */ tGraphicsNode* Next;
    /* 0x04 */ tGraphicsNode* Prev;
    /* 0x08 */ cGridMesh* Object; // deleted through its virtual destructor
    /* 0x0C */ eGraphicsList ListIndex;
    /* 0x10 */ unsigned int Unknown10;
};

// One strip of a grid mesh's packed vertex data (SSX 3's, unnamed there). Size 0x10.
struct tGridStrip {
    /* 0x0 */ int cnt;
    /* 0x4 */ short* Verts; // 16-bit fixed point
    /* 0x8 */ short* Uvs; // 4.12 fixed point
    /* 0xC */ short* Colours;
};

// The GS DIMX register: a 4x4 dither matrix of 3-bit entries, each followed by a reserved bit (as in SSX 3).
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

// descriptive name: a window rectangle in whole pixels, kept in the draw state manager's cache (8 bytes).
struct tWindowRect {
    /* 0x0 */ unsigned short X;
    /* 0x2 */ unsigned short Y;
    /* 0x4 */ unsigned short W;
    /* 0x6 */ unsigned short H;
};

// The two lighting matrices SetLightMats takes (SSX 3's name; no other member known).
struct tLightMats {
    /* 0x00 */ t4Matrix Matrix0;
    /* 0x40 */ t4Matrix Matrix1;
};

// A viewport's projection (descriptive names; an enum because its store doesn't alias the graphics manager's ints).
enum eProjection {
    PROJECTION_PERSPECTIVE = 0,
    PROJECTION_ORTHOGRAPHIC = 1
};

// One entry of the viewport stack (0x34 bytes; the PS2 build of SSX 3 has a larger one).
struct tViewportEntry {
    /* 0x00 */ eProjection Projection;
    /* 0x04 */ float WindowX;
    /* 0x08 */ float WindowY;
    /* 0x0C */ float WindowW;
    /* 0x10 */ float WindowH;
    /* 0x14 */ float NearZ;
    /* 0x18 */ float FarZ;
    /* 0x1C */ float FOV;
    /* 0x20 */ float ZBias; // SSX 3's name
    /* 0x24 */ float Left; // the orthographic bounds
    /* 0x28 */ float Top;
    /* 0x2C */ float Right;
    /* 0x30 */ float Bottom;
};

// The state of a packet buffer (descriptive names; an enum because DrawFrame's store doesn't alias the manager's ints).
enum eVifBufState {
    VIFBUF_FREE = 0,
    VIFBUF_FILLING = 1,
    VIFBUF_READY = 2,  // queued for the render thread
    VIFBUF_SENDING = 3 // its DMA is running
};

// The graphics manager's interface, abstract but for a few functions (slots 1 to 98; the derived class describes them).
// Tricky's has only 0x14 bytes before the derived class's members, the vtable pointer sits at 0x10.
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
    virtual void func_001E91E8(int mode, int selector) = 0;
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

// The grid mesh base class (vtable pointer at 0). SSX 3's names and slots; pure in retail's vtable.
class cGridMesh {
public:
    virtual ~cGridMesh();
    virtual bool IsOk() = 0; // slot 1
    virtual void Update(t3Vector* verts) = 0; // slot 2
    virtual void Update(t2Vector* uvs) = 0; // slot 3
    virtual void Update(t3Vector* verts, t3Vector* colours) = 0; // slot 4
    virtual void Update(t3Vector* verts, t3Vector* colours, t2Vector* uvs) = 0; // slot 5
    virtual void Render(const t4Matrix* instanceMatrix, const tMaterialBlockRecord* materials, t4Matrix* textureMatrix) = 0; // slot 6
    virtual void Render(const t4Matrix* instanceMatrix, int texture, t4Matrix* textureMatrix) = 0; // slot 7
};

// The PS2 grid mesh. Only what the destructor uses is declared.
class cPS2GridMesh : public cGridMesh {
public:
    cPS2GridMesh(int width, int height, cPS2GraphicsMan* gfxMan, int flags);
    virtual ~cPS2GridMesh();

    virtual bool IsOk(); // slot 1 (SSX 3's name and slot)
    virtual void Update(t3Vector* verts); // slot 2 (SSX 3's, packs the vertices into the buffer not in use)
    virtual void Update(t2Vector* uvs); // slot 3 (the same for the UVs)
    virtual void Update(t3Vector* verts, t3Vector* colours); // slot 4 (the vertices and their colours)
    virtual void Update(t3Vector* verts, t3Vector* colours, t2Vector* uvs); // slot 5 (SSX 3's: all three)
    virtual void Render(const t4Matrix* instanceMatrix, const tMaterialBlockRecord* materials, t4Matrix* textureMatrix); // slot 6 (SSX 3's: renders with the first material's texture)
    virtual void Render(const t4Matrix* instanceMatrix, int texture, t4Matrix* textureMatrix); // slot 7

    int GetPacketSize(int numStrip, int stripLen); // splits the strips into chunks; returns one buffer's size (SSX 3's name)
    void BuildPacket(int numStrip, int stripLen, tGridStrip* strips, char* mem); // points the strips into mem (SSX 3's name)
    // Unnamed, SSX 3's names (this is unused here: the scales are constants).
    void PackUv(short* uvs, int index, const t2Vector& uv); // packs a UV to 4.12 fixed point
    void PackColour(short* colours, int index, const t3Vector& colour); // packs a colour to 16-bit fixed point (SSX 3's name; Tricky's takes three floats)
    void PackVertex(short* verts, int index, const t3Vector& pos); // packs a vertex to 16-bit fixed point (Update(verts) calls it)

    /* 0x04 */ struct tGridChunk { // a run of strips that fits one DMA buffer (SSX 3's; GetPacketSize fills these)
        int Size;
        int NumStrips;
        int NumVertices;
    } Chunks[2];
    /* 0x1C */ int NumChunks; // SSX 3's name
    /* 0x20 */ unsigned short m_iWidth; // SSX 3's name
    /* 0x22 */ unsigned short m_iHeight;
    /* 0x24 */ char* m_pMem; // the block that holds the packed vertex data (SSX 3's name)
    /* 0x28 */ int m_ActiveHandle; // the strip buffer last handed to the GS; the other one is updated (SSX 3's name)
    /* 0x2C */ int m_bUpdate; // set once a buffer has new data
    /* 0x30 */ int BufferQwc; // the quadwords of one buffer (SSX 3's name)
    /* 0x34 */ char* Packets[2]; // the two packed vertex buffers in m_pMem (SSX 3's name)
    /* 0x3C */ tGridStrip* Strips[2]; // the two strip buffers (descriptive name)
    /* 0x44 */ int m_iNumStrip; // height - 1
    /* 0x48 */ int m_iStripLen; // width * 2
    /* 0x4C */ cPS2GraphicsMan* m_pGfxMan;
    /* 0x50 */ bool mbOK; // IsOk returns it
    /* 0x54 */ tGraphicsNode* Unknown54; // the node in the graphics manager's pool that DeleteGridMesh frees
};

#endif /* RENDER_GRAPHICSMAN_H */
