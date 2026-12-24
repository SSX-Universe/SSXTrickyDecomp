#ifndef RENDER_PS2GRAPHICSMAN_H
#define RENDER_PS2GRAPHICSMAN_H

#include "render/graphicsman.h"
#include "render/ps2bezierman.h"
#include "render/ps2lightman.h"
#include "render/ps2drawstate.h"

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
    virtual void InitTextures(int value); // slot 38 (loading screens call it with 0x10)
    virtual void UploadTextures(); // slot 39 (signature unknown, declared to keep the vtable order)
    virtual void PurgeTextures(); // slot 40 (signature unknown, declared to keep the vtable order)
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
    // slot 85: unpacks a mesh quad
    virtual void GetMeshQuad(const tMeshQuadRecord* mesh, t3Vector* verts, t3Vector* normals, t2Vector* uvs);
    virtual void SetShinyBoarder(bool shiny);                  // slot 86
    // Descriptive name: has the patch manager forget its patches.
    virtual void clearPatches(); // slot 87: clears the patch manager's patches
    // Descriptive name: has the patch manager draw its patches.
    virtual void drawPatches(); // slot 88: draws the patch manager's patches
    // Descriptive name: passes a patch on to the patch manager.
    // slot 89: adds a patch to the patch manager
    virtual void addPatch(tPatchRecord* patch, const unsigned char* lod, const tPatchCacheRef* cache, bool flag);
    virtual void AddProjectiveTexture(const t4Vector* vector, const t4Matrix* first, const t4Matrix* second, float value, int index); // slot 90: queues an entry with the patch manager
    // slot 91: draws a rider's model (matrices isn't used)
    virtual void DrawCharModel(const tCharModel* model, const t4Matrix* matrices);
    // slot 92 is the base class's
    virtual void SetShadowCharMatrices(int unknown, int unknown2, const unsigned long* matrix,
        const unsigned long* vector,
                               const unsigned long* vector2); // slot 93: queues a matrix and two vectors for VU1
    // slot 94: draws a rider's shadow model in one colour (the part 1 only if flag is set; unknown is unused)
    virtual void DrawCharShadowModel(int flag, int unknown, const cBoarderModel* model, const tARGB& colour);
    // slot 95 is the base class's
    virtual void* getCurrentFrameCount();                             // slot 96
    // slot 97 (SSX 3's name): blends each entry of table from the bones' matrices, into out or BlendedMats
    virtual void GenerateBlendedMatrices(const t4Matrix* matrices, int* partOffsets, const tMdfBlendedMatrix* table,
                                         int count, t4Matrix* out);
    virtual void SetLensFXCallBack(void (*callback)(void* data), void* data); // slot 98
    // Descriptive name: sends the light matrices and a block of matrices to VU1.
    // slot 99: sends the light matrices and the matrices to VU1
    virtual void sendLightsAndMatrices(int numMatrices, const unsigned long* const* matrices);
    // Descriptive name: sends a block of matrices to VU1.
    // slot 100: sends the matrices alone
    virtual void sendMatrices(int numMatrices, const unsigned long* const* matrices);
    virtual void InitCharMatrices(float scale); // slot 101: divides LightMatrix0 by scale and sends the light matrices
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
    int RunDmaKickThread();
    void FlipDisplayBuffers(bool enable1, bool waitVsync);
    void PageFlip(bool flag);
    // The render thread's entry (arg is the manager). It returns a value: retail makes no tail call here, as in every
    // function that ends in `return call();`.
    static int RenderThreadEntry(void* arg);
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
    /* 0x1714 */ int Unknown1714; // four values the texture manager is set up with (UploadTextures)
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

#endif /* RENDER_PS2GRAPHICSMAN_H */
