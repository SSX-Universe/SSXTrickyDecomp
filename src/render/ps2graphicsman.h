#ifndef RENDER_PS2GRAPHICSMAN_H
#define RENDER_PS2GRAPHICSMAN_H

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
class cFont;
class cGridMesh;
struct tBxVertex;
struct tParticleEmitter;
struct tCharModel;
class cAIUnknown79C;
struct tSnowBoxData;
struct tARGB;
struct tMdfBlendedMatrix;
class cUnknown205018;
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

// What func_001E2948 reads a quad's packed corners through (unnamed).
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

// The state of one GS draw call that the draw state manager (render/bxps2tex.h) compares and caches (0x1C bytes; the
// vtable pointer is at 0x18, its one virtual resets the state). Only the offsets are known. Which members are
// bit-fields shows in the order the compiler stores them against the bool flags (they do not alias, plain bytes do).
class tPS2DrawState {
public:
    void func_001EA138();
    virtual void func_001C71B0(); // resets every field to its default, 0xFFFF the two at 8 and 0xA
    /* 0x00 */ unsigned long* Unknown00; // the packet that sets the shader up, 0 for none
    /* 0x04 */ unsigned short Unknown04;
    /* 0x06 */ int Unknown06 : 16;
    /* 0x08 */ short Unknown08;
    /* 0x0A */ short Unknown0A;
    /* 0x0C */ unsigned char Unknown0C;
    /* 0x0D */ unsigned char Unknown0D;
    /* 0x0E */ unsigned int Unknown0E : 8;
    /* 0x0F */ unsigned int Unknown0F : 8;
    /* 0x10 */ unsigned int Unknown10 : 8; // the shader: which microprogram draws (its stores alias the ints, unlike a byte's)
    /* 0x11 */ unsigned int Unknown11 : 8;
    /* 0x12 */ unsigned int Unknown12 : 8;
    /* 0x13 */ unsigned int Unknown13 : 8;
    /* 0x14 */ unsigned char Unknown14;
    /* 0x15 */ unsigned int Unknown15 : 8;
    /* 0x16 */ unsigned int Unknown16 : 8;
    /* 0x17 */ unsigned int Unknown17 : 8;
};

// The draw state the manager keeps in a stack (Tricky's, 0x1C bytes; SSX 3's is 0x14) is the draw state manager's.
typedef tPS2DrawState tDrawState;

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
    virtual void func_001E1088(int value) = 0;
    virtual void func_001E1090() = 0;
    virtual void func_001E10B0() = 0;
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
    virtual void func_001E2948(const tMeshQuadRecord* mesh, t3Vector* verts, t3Vector* normals, t2Vector* uvs) = 0;
    virtual void SetShinyBoarder(bool) {}
    virtual void func_001E9068() = 0;
    virtual void func_001E9038() = 0;
    virtual void func_001E9008(tPatchRecord* patch, const unsigned char* lod, const tPatchCacheRef* cache, bool
                               flag) = 0;
    virtual void AddProjectiveTexture(const t4Vector* vector, const t4Matrix* first, const t4Matrix* second, float value,
                               int index) = 0;
    virtual void func_001DF478(const tCharModel* model, const t4Matrix* matrices) = 0;
    virtual void func_001EA2E8(cUnknown205018* part, float* weights) {}
    virtual void func_001DFE30(int unknown, int unknown2, const unsigned long* matrix, const unsigned long* vector,
                               const unsigned long* vector2) = 0;
    virtual void func_001DFF88(int flag, int unknown, const cAIUnknown79C* model, const tARGB& colour) = 0;
    virtual void func_001EA2E0() {}
    virtual void* getCurrentFrameCount() { return 0; }
    virtual void GenerateBlendedMatrices(const t4Matrix* matrices, int* partOffsets, const tMdfBlendedMatrix* table,
                                        int count, t4Matrix* out) = 0;
    virtual void SetLensFXCallBack(void (*callback)(void* data), void* data) = 0;

    static cPS2GraphicsMan* construct(); // makes the PS2 graphics manager
};

// The PS2 graphics manager (0x1DA0 bytes, tag "PS2GraphicsMan"). Only the members used by decompiled code are
// declared. Names are SSX 3's (PSP names) for the members and methods that do the same job there; the virtuals are
// in the order of the retail vtable (the slot is in the comment, the type-info entry not counted).
class cPS2GraphicsMan : public cGraphicsMan {
public:
    virtual void Init();                                       // slot 1
    virtual void Purge();                                      // slot 2
    // Descriptive name: Returns the bezier patch manager.
    virtual cBezierMan* GetBezierMan();                       // slot 3: the patch manager
    virtual bool SetDisplayMode(int mode);                     // slot 4
    virtual int SetDisplayMode(int width, int height, int colourBits, int zBits); // slot 5
    virtual int GetDisplayMode(int width, int height, int colourBits, int zBits); // slot 6
    virtual int GetDisplayMode();                              // slot 7
    virtual const char* GetDisplayModeName(int mode);          // slot 8
    virtual int GetNumDisplayModes();                          // slot 9
    virtual unsigned int GetScreenWidth();                     // slot 10
    virtual unsigned int GetScreenHeight();                    // slot 11
    virtual void SetScreenClearColour(const tRGB& colour);     // slot 12
    virtual bool IsRenderReady();                              // slot 13
    virtual bool IsRenderIdle();                               // slot 14
    virtual void DrawFrame(); // slot 15 (SSX 3's: hands the finished frame to the render thread)
    virtual void PushViewport();                               // slot 16
    virtual void PopViewport();                                // slot 17
    virtual void SetViewportWindow(float x, float y, float w, float h); // slot 18
    virtual void SetViewportWindow(const tViewportWindow& window); // slot 19
    virtual void SetViewportPerspective(float fov, float nearZ, float farZ); // slot 20
    virtual void SetViewportOrthographic(float left, float top, float right, float bottom, float nearZ, float farZ); // slot 21
    virtual void SetViewportZBias(float bias, const t4Vector& pos); // slot 22
    virtual tViewportWindow GetViewportWindow();               // slot 23
    virtual float GetViewportFOV();                            // slot 24
    virtual void GetViewportPerspective(float& fov, float& nearZ, float& farZ); // slot 25
    virtual void PushView();                                   // slot 26
    virtual void PopView();                                    // slot 27
    virtual void SetView(float xAngle, float zAngle, float yAngle, const t4Vector& position); // slot 28
    virtual void SetView(const t4Matrix& view);                // slot 29
    virtual const t4Matrix& GetView();                         // slot 30
    virtual void AppendView(const t4Matrix& view);             // slot 31
    virtual void IdentityView();                               // slot 32
    virtual void TranslateView(const t4Vector& translation);   // slot 33
    virtual void RotateView(float angle, const t4Vector& axis); // slot 34
    virtual void SetTVDisplayFormat(GMDisplayFormat format);   // slot 35
    virtual void SetTVDisplayFormat(const tTVDisplayFormat& format); // slot 36
    virtual const tTVDisplayFormat& GetTVDisplayFormat();      // slot 37
    virtual void func_001E1088(int value); // slot 38 (loading screens call it with 0x10)
    virtual void func_001E1090(); // slot 39 (signature unknown, declared to keep the vtable order)
    virtual void func_001E10B0(); // slot 40 (signature unknown, declared to keep the vtable order)
    virtual int AddTexture(const SHAPE* shape, const char* name, eGMTexLockType lockType); // slot 41
    virtual int AddTexture(const char* data, const char* name, unsigned int width, unsigned int height,
                           unsigned int mipLevels, int texelFormat, int clutFormat, const char* clut,
                           eGMTexLockType lockType); // slot 42 (SSX 3's has two more arguments)
    virtual void SetNewTextureData(int textureId, const SHAPE* shape); // slot 43
    virtual void SetNewTextureData(int textureId, const char* data, const char* clut); // slot 44
    virtual int AddLockedFrameTexture(int width, int height, int texelFormat); // slot 45
    // slot 46 (SSX 3's also takes a bool; the caller at 0x00136AB4 passes none)
    virtual bool LockFrameToTexture(int textureId);
    virtual bool RestoreFrameLock();                           // slot 47
    virtual void ShadowClearLockTexture(int textureId, const tARGB& colour); // slot 48
    virtual unsigned int GetTextureWidth(int textureId);       // slot 49
    virtual unsigned int GetTextureHeight(int textureId);      // slot 50
    virtual void PushDrawState();                              // slot 51: pushes a copy of the draw state
    virtual void PopDrawState();                              // slot 52: pops the draw state stack
    virtual void SetDefaultDrawState(); // slot 53 (signature unknown, declared to keep the vtable order)
    virtual void SetDrawState(const tDrawStateSettings& settings); // slot 54
    virtual void SetDepthMask(int value);                     // slot 55
    virtual void SetPixelTest(int value, int value2, float f); // slot 56
    virtual void SetDrawLayer(int value);                     // slot 57
    virtual int GetDrawLayer();                               // slot 58
    virtual void SetBlendMode(int value);                     // slot 59
    virtual void SetAlphaSort(int value, int value2);         // slot 60
    virtual void SetTexture(int textureId, unsigned int context); // slot 61 (SSX 3's: sets one of the two texture ids)
    virtual void SetTextureClamp(int value, int selector);       // slot 62
    virtual void func_001E91E8(int mode, int selector);        // slot 63 (selector is unused)
    virtual unsigned char GetBlendMode();                     // slot 64
    virtual unsigned char GetAlphaSort();                     // slot 65
    virtual void SetLightMats(const tLightMats& mats);         // slot 66
    virtual void DrawMenuStrip(int numVertices, const tBxVertex* vertices, int unknown); // slot 67
    virtual cGridMesh* CreateGridMesh(int width, int height, int flags); // slot 68
    virtual int DeleteGridMesh(cGridMesh* mesh); // slot 69 (PSP name; retail's returns 1)
    virtual void RenderLineStrip(int numVertices, const tBxVertex* vertices, int unknown); // slot 70 (SSX 3's name)
    virtual void DrawSprite(const t4Vector& position, const t2Vector& size, const t2Vector& uv0, const t2Vector& uv1,
                            const tARGB& colour); // slot 71
    virtual void DrawString3D(cFont& font, float x, float y, const char* text, float scaleX, float scaleY, float scaleU,
                              float scaleV, const tARGB& colour, float z); // slot 72 (argument order is SSX 3's)
    virtual void DrawString3D(cFont& font, float x, float y, const unsigned short* text, float scaleX, float scaleY,
                              float scaleU, float scaleV, const tARGB& colour, float z); // slot 73
    virtual void RenderParticleEmitter(const tParticleEmitter& emitter); // slot 74 (SSX 3's name)
    virtual void RenderSnowBoxFlakes(const tSnowBoxData& data); // slot 75 (SSX 3's name; the snowfall code calls it)
    virtual void DrawSphere(const t4Vector& center, float radius, const tARGB& colour, int detail); // slot 76 (SSX 3's name)
    virtual int GetOutCode(const t4Vector& pos); // slot 77: the clip outcode of a world position (SSX 3's name)
    virtual t4Vector GetScreenCoord(const t4Vector& pos); // slot 78: pos in screen pixels (SSX 3's name)
    // Descriptive name: Tests a box against the view with the current matrix.
    virtual int ClipBoxToView(const t4Vector& min, const t4Vector& max); // slot 79: clips a box under the current matrix
    virtual int ClipBoundBox(const t4Vector& min, const t4Vector& max, const t4Matrix& transform); // slot 80 (PSP name; 1 = outside the view)
    // Descriptive name: Tests a box against the guard band.
    virtual int ClipBoxToGuardBand(const t4Vector& min, const t4Vector& max); // slot 81: clips a box under the guard band matrix
    // slot 82 is the base class's
    // slot 83 is the base class's
    // slot 84 (SSX 3's name, its job without the clipping, the deformation and the reflections): draws the model's meshes.
    // texMats are the two texture matrices, animMats the meshes' own if they're animated; uvOffset scrolls the UVs.
    virtual void RenderModel(const tModelRecord* model, const tMaterialBlockRecord* materials,
                             const t4Matrix& transform, const t4Matrix* texMats, const t4Matrix* animMats,
                             const t2Vector* uvOffset);
    virtual void func_001E2948(const tMeshQuadRecord* mesh, t3Vector* verts, t3Vector* normals, t2Vector* uvs); // slot 85: unpacks a mesh quad
    virtual void SetShinyBoarder(bool shiny);                  // slot 86
    virtual void func_001E9068(); // slot 87: clears the patch manager's patches
    virtual void func_001E9038(); // slot 88: draws the patch manager's patches
    virtual void func_001E9008(tPatchRecord* patch, const unsigned char* lod, const tPatchCacheRef* cache, bool flag); // slot 89: adds a patch to the patch manager
    virtual void AddProjectiveTexture(const t4Vector* vector, const t4Matrix* first, const t4Matrix* second, float value, int index); // slot 90: queues an entry with the patch manager
    virtual void func_001DF478(const tCharModel* model, const t4Matrix* matrices); // slot 91: draws a rider's model (matrices isn't used)
    // slot 92 is the base class's
    virtual void func_001DFE30(int unknown, int unknown2, const unsigned long* matrix, const unsigned long* vector,
                               const unsigned long* vector2); // slot 93: queues a matrix and two vectors for VU1
    // slot 94: draws a rider's shadow model in one colour (the part 1 only if flag is set; unknown is unused)
    virtual void func_001DFF88(int flag, int unknown, const cAIUnknown79C* model, const tARGB& colour);
    // slot 95 is the base class's
    virtual void* getCurrentFrameCount();                             // slot 96
    // slot 97 (SSX 3's name): blends each entry of table from the bones' matrices, into out or BlendedMats
    virtual void GenerateBlendedMatrices(const t4Matrix* matrices, int* partOffsets, const tMdfBlendedMatrix* table,
                                         int count, t4Matrix* out);
    virtual void SetLensFXCallBack(void (*callback)(void* data), void* data); // slot 98
    virtual void func_001DEE80(int numMatrices, const unsigned long* const* matrices); // slot 99: sends the light matrices and the matrices to VU1
    virtual void func_001DF2D8(int numMatrices, const unsigned long* const* matrices); // slot 100: sends the matrices alone
    virtual void func_001DF120(float scale); // slot 101: divides LightMatrix0 by scale and sends the light matrices
    void ComputeNetMatrix(); // SSX 3's name
    // Descriptive name: Sets the VU1 program and its packet in the current draw state.
    void SetVu1Program(int value, int value2);
    // Descriptive name: Passes the current draw state and textures to the draw state manager if they have changed.
    void ApplyDrawState(); // sends the draw state manager what changed in the current draw state
    void SetScreenBrightness(float brightness);
    void SetDitherMatrix(const long* fields); // the 16 entries, row by row (SSX 3's name; its entries are ints)
    bool UploadImage(int unknown1, int unknown2, int unknown3, int unknown4, int unknown5); // to the frame buffer (SSX 3's name)
    void UploadImageRows(int src, int dbp, int w, int height, int dbw, int psm, int dsax, int dsay); // SSX 3's name
    bool ClipLineSegment(tBxVertex* vertices, t4Vector* points, int* codes); // SSX 3's name
    int GetBufferBlocks(int width, int height, int psm, int zpsm); // GS memory for the buffers, in blocks
    bool IsZFormatCompatible(int frameFormat, int zFormat);
    void AddDMAToWorld(unsigned long* start, unsigned long* end, bool flag); // queues a packet with the current draw state
    void EnumerateDisplayModes(); // names each display mode "WxHxBPP (size k)"
    void SetRGBScale(const tRGB& colour);
    tRGB GetRGBScale();
    // Descriptive name: Empties the three object lists and puts the 64 nodes in the free one.
    void InitNodeLists();
    // Descriptive name: Moves a node to the front of a list.
    void AddNode(tGraphicsNode* node, int list);
    // Descriptive name: Takes a node out of its list.
    void RemoveNode(tGraphicsNode* node);
    // Descriptive name: Deletes the queued objects that are two frames old, or all of them if forced.
    void DeleteQueuedObjects(int force);
    // Sets the display up from one mode's values. SSX 3's takes the display size and format and a DTV flag too.
    bool ApplyDisplayMode(unsigned int frameWidth, unsigned int frameHeight, unsigned int frameFormat, unsigned int zFormat,
                          short resetMode, short interlace, short fieldMode);
    int CalcSortZ(const t4Vector& point); // the integer depth sort key of a point (SSX 3's name)
    t4Vector ProjectToScreen(const t4Vector& v); // SSX 3's names
    t4Vector ProjectToClip(const t4Vector& v);
    int projOutCode(const t4Vector& point); // the clip outcode of a point already in clip space
    void func_001E9F48(int value);
    void func_001E9F50(int value);
    void func_001E9F58(int value);
    int GetPSMFormat();
    int GetFrameBufferWidth();
    int func_001E9FD0();
    void SetMinFlipWait(int wait); // GS interrupts to wait for while KickState is 4
    // Descriptive name: Returns the draw state manager.
    void* GetDrawStateMan();
    void OnGSInterrupt();  // counts GS interrupts; state 4 -> 5 after MinFlipWait of them
    void OnDMAInterrupt(); // state 1 -> 2, 3 -> 4
    void RunDmaKickThread();
    void FlipDisplayBuffers(bool enable1, bool waitVsync);
    void PageFlip(bool flag);
    static void RenderThreadEntry(void* arg); // the render thread's entry (arg is the manager)
    void SetFixAlpha(unsigned char value, int selector);

    // Out-of-line copies of inline members (no vtable slot).
    int GS_ID();
    int GS_Revision();
    int WaitVSync(); // waits for the next vertical sync, returns the field
    int GetCurrentField(); // the GS status register's FIELD bit
    void EnableFilter();
    void DisableFilter();
    void SetFilterBrightness(float brightness);
    float GetFilterBrightness();
    cPS2TexMan* GetTextureMan();
    bool IsFrameReady();
    bool func_001E40F0(); // IsRenderIdle's work
    float GetScreenBrightness();

    /* 0x14 */ tViewportEntry ViewportStack[4];
    /* 0xE4 */ int mViewportStackIdx;
    /* 0xE8 */ char UnknownE8[0x8];
    /* 0xF0 */ t4Matrix ViewStack[12]; // SSX 3's name
    /* 0x3F0 */ int mViewStackIdx;
    /* 0x3F4 */ t4Matrix* CurrentView;
    /* 0x3F8 */ t4Matrix* BlendedMats; // a 16-byte aligned buffer (tag "blendedmats")
    /* 0x3FC */ tDrawState DrawStateStack[4]; // descriptive name
    /* 0x46C */ int mDrawStateDepth;
    /* 0x470 */ tDrawState* mCurrentDrawState;
    /* 0x474 */ bool mDrawStateDirty;
    /* 0x478 */ int mDrawStateDirty2;
    /* 0x47C */ cPS2TexMan* mTexMan;
    /* 0x480 */ cPS2DrawStateMan* mDrawStateMan;
    /* 0x484 */ cBezierMan* mBezierMan; // descriptive name
    /* 0x488 */ char Unknown488[0x8];
    // The view state, in SSX 3's order (its descriptive names).
    /* 0x490 */ t4Matrix ViewMatrix;          // a copy of *CurrentView (ComputeNetMatrix)
    /* 0x4D0 */ t4Matrix GuardBandProjMatrix;
    /* 0x510 */ t4Matrix GuardBandMatrix;     // GuardBandProjMatrix * ViewMatrix
    /* 0x550 */ t4Vector GuardBandScale;
    /* 0x560 */ t4Vector GuardBandOffset;
    /* 0x570 */ t4Matrix ProjMatrix;
    /* 0x5B0 */ t4Matrix CurrentNetMatrix;    // ProjMatrix * ViewMatrix
    /* 0x5F0 */ t4Vector ScreenScale;         // clip space to GS pixels, scale
    /* 0x600 */ t4Vector ScreenOffset;        // and offset
    /* 0x610 */ tWindowRect Scissor;
    /* 0x618 */ float CurrentFOV; // the perspective projection's (SSX 3's names)
    /* 0x61C */ float CurrentFarZ;
    /* 0x620 */ float SortZRange;
    /* 0x630 */ t4Vector SortZScale; // what CalcSortZ scales (w) and limits (x) its key with
    /* 0x640 */ tUnknown640 Unknown640; // an enum or another type than int: func_001C72E8 keeps an int over a store to it
    /* 0x644 */ int Unknown644;
    /* 0x648 */ int Unknown648;
    /* 0x64C */ int NumDisplayModes;
    /* 0x650 */ int CurrentDisplayMode;
    /* 0x654 */ tDisplayMode* DisplayModes;
    /* 0x658 */ int DitherEnable; // set with a 16 bit frame buffer (SSX 3's name)
    /* 0x660 */ tGS_DIMX DitherMatrix; // SSX 3's name
    /* 0x668 */ bool FilterEnabled;
    /* 0x66C */ unsigned int RGBScale[3]; // 128 is 1.0
    /* 0x678 */ unsigned int ScreenFade; // 128 is black, 0 full brightness
    /* 0x67C */ float FilterBrightness;  // clamped to 0..2
    /* 0x680 */ unsigned long* VifPtr; // where the next packet goes
    /* 0x684 */ unsigned long* VifBuff; // the start of the current packet buffer
    /* 0x688 */ char* VifBuffMem; // the block the packet buffers are in (SSX 3's name)
    /* 0x68C */ unsigned int VifBuffBase; // the packet buffers, 0x198F80 bytes each
    /* 0x690 */ int CurrentVifBuf;
    /* 0x694 */ unsigned long* ActiveVifHead; // the packet chain's head tag, ended before the DMA kick (descriptive name)
    /* 0x698 */ unsigned int FrameWidth; // the frame buffer's width in pixels (SSX 3's name)
    /* 0x69C */ unsigned int FrameHeight;
    /* 0x6A0 */ unsigned int mFramePSM; // the frame buffer's PSM (SSX 3's name)
    /* 0x6A4 */ int mZPSM; // the z buffer's PSM (SSX 3's name)
    /* 0x6A8 */ short Interlace; // these three go to sceGsResetGraph (SSX 3's names)
    /* 0x6AA */ short FieldMode;
    /* 0x6AC */ short OutputMode; // 2 is NTSC
    /* 0x6B0 */ unsigned int FrameBufferWidth; // in 64 pixel units (SSX 3's name)
    /* 0x6B4 */ int DisplayMagV; // SSX 3's name
    /* 0x6B8 */ int DisplayMagH; // the display's horizontal magnification, less one (SSX 3's name)
    /* 0x6BC */ int FrameBufferPages; // the size of the frame buffer in 8 KB pages (SSX 3's name)
    /* 0x6C0 */ int ZBufferPages; // SSX 3's name
    /* 0x6C4 */ int Unknown6C4;
    /* 0x6C8 */ int FrameBufferBase; // the pages the two buffers start at (SSX 3's names)
    /* 0x6CC */ int DisplayBufferBase;
    /* 0x6D0 */ unsigned int FrameBufferPage; // the frame buffer's base (SSX 3's name)
    /* 0x6D4 */ int Unknown6D4;
    /* 0x6D8 */ volatile int KickState;
    /* 0x6DC */ volatile eVifBufState VifBufState[2];
    /* 0x6E4 */ volatile int ActiveVifBuf; // the packet buffer being sent (RunDmaKickThread)
    /* 0x6E8 */ volatile int ReadyVifBuf; // the packet buffer queued next
    /* 0x6EC */ unsigned long* volatile ReadyVifChain; // its packet chain start
    /* 0x6F0 */ int MinFlipWait; // GS interrupts to wait for while KickState is 4
    /* 0x6F4 */ int FlipWaitCount; // GS interrupts counted so far
    /* 0x6F8 */ int IntcHandlerId; // the GS interrupt handler
    /* 0x6FC */ int DmacHandlerId; // the DMA channel 1 handler
    /* 0x700 */ int SemaId; // signalled from the interrupt handlers
    /* 0x704 */ int FrameSemaId; // a semaphore guarding the frame hand-over
    /* 0x708 */ int ThreadId; // the render thread
    /* 0x70C */ char Unknown70C[0x4];
    /* 0x710 */ char ThreadStack[0x1000]; // the render thread's stack (SSX 3's name)
    /* 0x1710 */ int ZBufferPage; // the page the z buffer starts at (SSX 3's name)
    /* 0x1714 */ int Unknown1714; // four values the texture manager is set up with (func_001E1090)
    /* 0x1718 */ int Unknown1718;
    /* 0x171C */ int Unknown171C;
    /* 0x1720 */ int Unknown1720;
    /* 0x1724 */ unsigned int ScreenClearColour; // 0x00BBGGRR
    /* 0x1730 */ t4Matrix ScreenMatrix;    // view space to GS coordinates (SSX 3's descriptive names)
    /* 0x1770 */ t4Matrix ScreenNetMatrix; // ScreenMatrix * view
    /* 0x17B0 */ t4Vector ScreenMin;
    /* 0x17C0 */ t4Vector ScreenMax;
    /* 0x17D0 */ int NetMatrixValid;
    /* 0x17D4 */ tTVDisplayFormat mTVDisplayFormat;
    /* 0x17E8 */ char Unknown17E8[0x8];
    /* 0x17F0 */ t4Matrix LightMatrix0;
    /* 0x1830 */ t4Matrix LightMatrix1;
    /* 0x1870 */ tGraphicsNode Nodes[64];
    /* 0x1D70 */ tGraphicsNode* ListHeads[3];
    /* 0x1D7C */ int ListCounts[3];
    /* 0x1D88 */ void (*m_lensFxCallback)(void* data);
    /* 0x1D8C */ void* m_lensFxCallbackArg;
    /* 0x1D90 */ int mShinyBoarder;
    /* 0x1D94 */ char Unknown1D94[0xC];
};

// A vertex of a line strip (SSX 3's name and layout; size 0x30).
struct tBxVertex {
    /* 0x00 */ float U;
    /* 0x04 */ float V;
    /* 0x08 */ float Unknown08;
    /* 0x0C */ float Unknown0C;
    /* 0x10 */ unsigned int R;
    /* 0x14 */ unsigned int G;
    /* 0x18 */ unsigned int B;
    /* 0x1C */ unsigned int A;
    /* 0x20 */ t4Vector Position;
};

// Writes GS line primitives into a packet (SSX 3's class and names; size 0x10 here). RenderLineStrip calls its members
// and retail emits them at the end of the file, so they are inlines defined after it.
class cLineBuilder {
public:
    cLineBuilder(unsigned long*& packet);
    ~cLineBuilder(); // closes the packet and queues it with the current draw state
    void AddVertex(const tBxVertex& vertex, const t4Vector& pos);
    void BeginStrip(const tBxVertex& vertex, const t4Vector& pos);

    /* 0x0 */ unsigned long** mppPacket;
    /* 0x4 */ unsigned long* DMATag;      // the packet's header, reserved by the first strip
    /* 0x8 */ unsigned long* CurrentPrim; // the open strip's tag
    /* 0xC */ int StripLen;               // the open strip's vertex count
};

// The GS (cause 2) and DMA channel 1 interrupt handlers; arg is the graphics manager.
int GSInterruptHandler(int cause, void* arg, void* addr);
int DMAInterruptHandler(int channel, void* arg, void* addr);

#endif /* RENDER_PS2GRAPHICSMAN_H */
