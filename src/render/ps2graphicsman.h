#ifndef RENDER_PS2GRAPHICSMAN_H
#define RENDER_PS2GRAPHICSMAN_H

#include "render/graphicsman.h"
#include "render/ps2bezierman.h"
#include "render/ps2lightman.h"
#include "render/ps2drawstate.h"

// Descriptive name: how many grid meshes and the like the manager can keep track of.
#define MAX_GRAPHICS_NODES 64

// Descriptive name: the size of one of the two buffers that a frame's packets are built in.
#define VIF_BUFFER_SIZE 0x198F80

// What the render thread is doing (our names).
enum eKickState {
    KICK_IDLE = 0,
    KICK_SENDING_FRAME = 1,
    KICK_FRAME_SENT = 2,
    KICK_SENDING_LENS_FX = 3,
    KICK_WAITING_FOR_FLIP = 4, // until enough vertical blanks have passed
    KICK_FLIP = 5,
};

// Which side of the view a point is outside of, as bits (our names).
enum eOutCode {
    OUT_RIGHT = 1,
    OUT_LEFT = 2,
    OUT_BELOW = 4,
    OUT_ABOVE = 8,
    OUT_FAR = 0x10,
    OUT_NEAR = 0x20,
};

// The PS2's graphics manager: it builds each frame's packets, and a thread of its own sends them to the GS.
class cPS2GraphicsMan : public cGraphicsMan {
public:
    virtual void Init();
    virtual void Purge();
    // Descriptive name: Returns the bezier patch manager.
    virtual cBezierMan* GetBezierMan();
    virtual bool SetDisplayMode(int mode);
    virtual int SetDisplayMode(int width, int height, int colourBits, int zBits);
    virtual int GetDisplayMode(int width, int height, int colourBits, int zBits);
    virtual int GetDisplayMode();
    virtual const char* GetDisplayModeName(int mode);
    virtual int GetNumDisplayModes();
    virtual unsigned int GetScreenWidth();
    virtual unsigned int GetScreenHeight();
    virtual void SetScreenClearColour(const tRGB& colour);
    virtual bool IsRenderReady();
    virtual bool IsRenderIdle();
    virtual void DrawFrame();
    virtual void PushViewport();
    virtual void PopViewport();
    virtual void SetViewportWindow(float x, float y, float w, float h);
    virtual void SetViewportWindow(const tViewportWindow& window);
    virtual void SetViewportPerspective(float fov, float nearZ, float farZ);
    virtual void SetViewportOrthographic(float left, float top, float width, float height, float nearZ, float farZ);
    virtual void SetViewportZBias(float bias, const t4Vector& pos);
    virtual tViewportWindow GetViewportWindow();
    virtual float GetViewportFOV();
    virtual void GetViewportPerspective(float& fov, float& nearZ, float& farZ);
    virtual void PushView();
    virtual void PopView();
    virtual void SetView(float xAngle, float zAngle, float yAngle, const t4Vector& position);
    virtual void SetView(const t4Matrix& view);
    virtual const t4Matrix& GetView();
    virtual void AppendView(const t4Matrix& view);
    virtual void IdentityView();
    virtual void TranslateView(const t4Vector& translation);
    virtual void RotateView(float angle, const t4Vector& axis);
    virtual void SetTVDisplayFormat(GMDisplayFormat format);
    virtual void SetTVDisplayFormat(const tTVDisplayFormat& format);
    virtual const tTVDisplayFormat& GetTVDisplayFormat();
    virtual void InitTextures(int memFlags);
    virtual void UploadTextures();
    virtual void PurgeTextures();
    virtual int AddTexture(const SHAPE* shape, const char* name, eGMTexLockType lockType);
    virtual int AddTexture(const char* texels, const char* name, unsigned int width, unsigned int height,
                           unsigned int mipLevels, int texelFormat, int clutFormat, const char* clut,
                           eGMTexLockType lockType);
    virtual void SetNewTextureData(int textureId, const SHAPE* shape);
    virtual void SetNewTextureData(int textureId, const char* image, const char* clut);
    virtual int AddLockedFrameTexture(int width, int height, int texelFormat);

    virtual bool LockFrameToTexture(int textureId);
    virtual bool RestoreFrameLock();
    virtual void ShadowClearLockTexture(int textureId, const tARGB& colour);
    virtual unsigned int GetTextureWidth(int textureId);
    virtual unsigned int GetTextureHeight(int textureId);
    virtual void PushDrawState();
    virtual void PopDrawState();
    virtual void SetDefaultDrawState();
    virtual void SetDrawState(const tDrawStateSettings& settings);
    virtual void SetDepthMask(int mask);
    virtual void SetPixelTest(int depthTest, int alphaTest, float alphaReference);
    virtual void SetDrawLayer(int layer);
    virtual int GetDrawLayer();
    virtual void SetBlendMode(int mode);
    virtual void SetAlphaSort(int sort, int key);
    virtual void SetTexture(int textureId, unsigned int context);
    virtual void SetTextureClamp(int clamp, int context);
    virtual void SetSecondTextureMode(int mode, int context);
    virtual unsigned char GetBlendMode();
    virtual unsigned char GetAlphaSort();
    virtual void SetLightMats(const tLightMats& mats);
    virtual void DrawMenuStrip(int numVertices, const tBxVertex* vertices, int unused);
    virtual cGridMesh* CreateGridMesh(int width, int height, int memFlags);
    virtual int DeleteGridMesh(cGridMesh* mesh);
    virtual void RenderLineStrip(int numVertices, const tBxVertex* vertices, int unused);
    virtual void DrawSprite(const t4Vector& position, const t2Vector& size, const t2Vector& uv0, const t2Vector& uv1,
                            const tARGB& colour);
    virtual void DrawString3D(cFont& font, float x, float y, const char* text, float scaleX, float scaleY, float scaleU,
                              float scaleV, const tARGB& colour, float z);
    virtual void DrawString3D(cFont& font, float x, float y, const unsigned short* text, float scaleX, float scaleY,
                              float scaleU, float scaleV, const tARGB& colour, float z);
    virtual void RenderParticleEmitter(const tParticleEmitter& emitter);
    virtual void RenderSnowBoxFlakes(const tSnowBoxData& data);
    virtual void DrawSphere(const t4Vector& center, float radius, const tARGB& colour, int detail);
    virtual int GetOutCode(const t4Vector& pos);
    virtual t4Vector GetScreenCoord(const t4Vector& pos);
    // Descriptive name: Tests a box against the view with the current matrix.
    virtual int ClipBoxToView(const t4Vector& min, const t4Vector& max);
    virtual int ClipBoundBox(const t4Vector& min, const t4Vector& max, const t4Matrix& transform);
    // Descriptive name: Tests a box against the guard band.
    virtual int ClipBoxToGuardBand(const t4Vector& min, const t4Vector& max);
    // draws the model's meshes.
    // lightMats are the two matrices of a tLightMats, animMats the meshes' own if they're animated; uvOffset scrolls the UVs.
    virtual void RenderModel(const tModelRecord* model, const tMaterialBlockRecord* materials,
                             const t4Matrix& transform, const t4Matrix* lightMats, const t4Matrix* animMats,
                             const t2Vector* uvOffset);

    virtual void GetMeshQuad(const tPS2Mesh* mesh, t3Vector* verts, t3Vector* normals, t2Vector* uvs);
    virtual void SetShinyBoarder(bool shiny);
    // Descriptive name: has the patch manager forget its patches.
    virtual void clearPatches();
    // Descriptive name: has the patch manager draw its patches.
    virtual void drawPatches();
    // Descriptive name: passes a patch on to the patch manager.
    virtual void addPatch(tPatchRecord* patch, const unsigned char* lod, const tPatchCacheRef* cache, bool clipped);
    virtual void AddProjectiveTexture(const t4Vector* position, const t4Matrix* clipMatrix, const t4Matrix* uvMatrix,
                                      float unusedValue, int texture);

    virtual void DrawCharModel(const tCharModel* model, const t4Matrix* matrices);
    // The number of the bones and their matrices aren't used.
    virtual void SetShadowCharMatrices(int numBones, int bones, const unsigned long* projection,
                                       const unsigned long* scale, const unsigned long* translation);

    virtual void DrawCharShadowModel(int withBoard, int unused, const cBoarderModel* model, const tARGB& colour);
    virtual void* getCurrentFrameCount();
    // blends each entry of table from the bones' matrices, into out or BlendedMats
    virtual void GenerateBlendedMatrices(const t4Matrix* matrices, int* partOffsets, const tMdfBlendedMatrix* table,
                                         int count, t4Matrix* out);
    virtual void SetLensFXCallBack(void (*callback)(void* data), void* data);
    // Descriptive name: sends the light matrices and a block of matrices to VU1.
    virtual void sendLightsAndMatrices(int numMatrices, const unsigned long* const* matrices);
    // Descriptive name: sends a block of matrices to VU1.
    virtual void sendMatrices(int numMatrices, const unsigned long* const* matrices);
    virtual void InitCharMatrices(float scale);
    void ComputeNetMatrix();
    // Descriptive name: Sets the VU1 program and its packet in the current draw state.
    void SetVu1Program(int shader, int program);
    // Descriptive name: Passes the current draw state and textures to the draw state manager if they have changed.
    void ApplyDrawState(); // sends the draw state manager what changed in the current draw state
    // Descriptive names: how much of the last picture stays on the screen, 0 for none and 1 for a still picture.
    void SetLastPictureWeight(float weight);
    void SetDitherMatrix(const long* fields); // the 16 entries, row by row
    bool UploadImage(int x, int y, int width, int height, int source); // to the frame buffer
    void UploadImageRows(int src, int dbp, int w, int height, int dbw, int psm, int dsax, int dsay);
    bool ClipLineSegment(tBxVertex* vertices, t4Vector* points, int* codes);
    int GetBufferBlocks(int width, int height, int psm, int zpsm); // GS memory for the buffers, in blocks
    bool IsZFormatCompatible(int frameFormat, int zFormat);
    // Queues a packet with the current draw state. If that
    // state is new, linked has it drawn right after the last one instead of being sorted on its own.
    void AddDMAToWorld(unsigned long* start, unsigned long* end, bool linked);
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
    // Sets the display up from one mode's values.
    bool ApplyDisplayMode(unsigned int frameWidth, unsigned int frameHeight, unsigned int frameFormat,
                          unsigned int zFormat, short resetMode, short interlace, short fieldMode);
    int CalcSortZ(const t4Vector& point); // the integer depth sort key of a point
    t4Vector ProjectToScreen(const t4Vector& v);
    t4Vector ProjectToClip(const t4Vector& v);
    int projOutCode(const t4Vector& point); // the clip outcode of a point already in clip space
    void setModelSort(int sort);
    void setEnvMapTexture(int textureId);
    void setEnvMapTexture2(int textureId);
    int GetPSMFormat();
    int GetFrameBufferWidth();
    int getDisplayBufferPage();
    void SetMinFlipWait(int wait); // vertical blanks to wait for while KickState is KICK_WAITING_FOR_FLIP
    // Descriptive name: Returns the draw state manager.
    void* GetDrawStateMan();
    void OnGSInterrupt();  // counts vertical blanks; after MinFlipWait of them it is time to flip
    void OnDMAInterrupt(); // what KickState says was being sent has been sent
    int RunDmaKickThread();
    void FlipDisplayBuffers(bool showPicture, bool waitVsync);
    void PageFlip(bool showPicture);
    // The render thread's entry.
    static int RenderThreadEntry(void* graphicsMan);
    void SetFixAlpha(unsigned char alpha, int context);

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
    bool isRenderThreadIdle(); // IsRenderIdle's work
    float GetLastPictureWeight();

    /* 0x14 */ tViewportEntry ViewportStack[4];
    /* 0xE4 */ int mViewportStackIdx;
    /* 0xF0 */ t4Matrix ViewStack[12];
    /* 0x3F0 */ int mViewStackIdx;
    /* 0x3F4 */ t4Matrix* CurrentView;
    /* 0x3F8 */ t4Matrix* BlendedMats; // a 16-byte aligned buffer (tag "blendedmats")
    /* 0x3FC */ tDrawState DrawStateStack[4];
    /* 0x46C */ int mDrawStateDepth;
    /* 0x470 */ tDrawState* mCurrentDrawState;
    /* 0x474 */ bool mDrawStateDirty; // the current draw state has changed, but not its textures
    /* 0x478 */ int mTexturesDirty; // Descriptive name: its textures have changed
    /* 0x47C */ cPS2TexMan* mTexMan;
    /* 0x480 */ cPS2DrawStateMan* mDrawStateMan;
    /* 0x484 */ cBezierMan* mBezierMan;
    // The view state.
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
    /* 0x618 */ float CurrentFOV; // the perspective projection's
    /* 0x61C */ float CurrentFarZ;
    /* 0x620 */ float SortZRange;
    /* 0x630 */ t4Vector SortZScale; // what CalcSortZ scales (w) and limits (x) its key with
    /* 0x640 */ eModelSort ModelSort; // how RenderModel sorts models with alpha
    /* 0x644 */ int EnvMapTexture; // the environment that shiny parts of a rider's model reflect
    /* 0x648 */ int EnvMapTexture2; // the one for materials with a negative EnvMap
    /* 0x64C */ int NumDisplayModes;
    /* 0x650 */ int CurrentDisplayMode;
    /* 0x654 */ tDisplayMode* DisplayModes;
    /* 0x658 */ int DitherEnable; // set with a 16 bit frame buffer
    /* 0x660 */ tGS_DIMX DitherMatrix;
    /* 0x668 */ bool FilterEnabled;
    /* 0x66C */ unsigned int RGBScale[3]; // 128 is 1.0
    /* 0x678 */ unsigned int ScreenFade; // the weight of the new picture over the last one, 128 shows only the new one
    /* 0x67C */ float FilterBrightness;  // clamped to 0..2
    /* 0x680 */ unsigned long* VifPtr; // where the next packet goes
    /* 0x684 */ unsigned long* VifBuff; // the start of the current packet buffer
    /* 0x688 */ char* VifBuffMem; // the block the packet buffers are in
    /* 0x68C */ unsigned int VifBuffBase; // the packet buffers, VIF_BUFFER_SIZE bytes each
    /* 0x690 */ int CurrentVifBuf;
    /* 0x694 */ unsigned long* ActiveVifHead; // the packet chain's head tag, ended before the DMA kick
    /* 0x698 */ unsigned int FrameWidth; // the frame buffer's width in pixels
    /* 0x69C */ unsigned int FrameHeight;
    /* 0x6A0 */ unsigned int mFramePSM; // the frame buffer's PSM
    /* 0x6A4 */ int mZPSM; // the z buffer's PSM
    /* 0x6A8 */ short Interlace; // these three go to sceGsResetGraph
    /* 0x6AA */ short FieldMode;
    /* 0x6AC */ short OutputMode; // 2 is NTSC
    /* 0x6B0 */ unsigned int FrameBufferWidth; // in 64 pixel units
    /* 0x6B4 */ int DisplayMagV;
    /* 0x6B8 */ int DisplayMagH; // the display's horizontal magnification, less one
    /* 0x6BC */ int FrameBufferPages; // the size of the frame buffer in 8 KB pages
    /* 0x6C0 */ int ZBufferPages;
    /* 0x6C4 */ int FrameCount;
    /* 0x6C8 */ int FrameBufferBase; // the pages the two buffers start at
    /* 0x6CC */ int DisplayBufferBase;
    /* 0x6D0 */ unsigned int FrameBufferPage; // the frame buffer's base
    /* 0x6D4 */ int DisplayBufferPage; // the page of the buffer that the TV shows
    /* 0x6D8 */ volatile int KickState;
    /* 0x6DC */ volatile eVifBufState VifBufState[2];
    /* 0x6E4 */ volatile int ActiveVifBuf; // the packet buffer being sent (RunDmaKickThread)
    /* 0x6E8 */ volatile int ReadyVifBuf; // the packet buffer queued next
    /* 0x6EC */ unsigned long* volatile ReadyVifChain; // its packet chain start
    /* 0x6F0 */ int MinFlipWait; // vertical blanks to wait for while KickState is KICK_WAITING_FOR_FLIP
    /* 0x6F4 */ int FlipWaitCount; // vertical blanks counted so far
    /* 0x6F8 */ int IntcHandlerId; // the vertical blank handler
    /* 0x6FC */ int DmacHandlerId; // the DMA channel 1 handler
    /* 0x700 */ int SemaId; // signalled from the interrupt handlers
    /* 0x704 */ int FrameSemaId; // a semaphore guarding the frame hand-over
    /* 0x708 */ int ThreadId; // the render thread
    /* 0x710 */ char ThreadStack[0x1000] __attribute__((aligned(16))); // the render thread's stack
    /* 0x1710 */ int ZBufferPage; // the page the z buffer starts at
    /* 0x1714 */ int TextureMemory; // the GS memory behind the buffers, in units of 256 bytes
    /* 0x1718 */ int TextureMemorySize;
    /* 0x171C */ int High8Memory; // 24 bit buffers leave their high 8 bits free for textures
    /* 0x1720 */ int High8MemorySize;
    /* 0x1724 */ unsigned int ScreenClearColour; // 0x00BBGGRR
    /* 0x1730 */ t4Matrix ScreenMatrix;    // view space to GS coordinates
    /* 0x1770 */ t4Matrix ScreenNetMatrix; // ScreenMatrix * view
    /* 0x17B0 */ t4Vector ScreenMin;
    /* 0x17C0 */ t4Vector ScreenMax;
    /* 0x17D0 */ int NetMatrixValid;
    /* 0x17D4 */ tTVDisplayFormat mTVDisplayFormat;
    /* 0x17F0 */ t4Matrix LightDirections; // the two of tLightMats
    /* 0x1830 */ t4Matrix LightColours;
    /* 0x1870 */ tGraphicsNode Nodes[MAX_GRAPHICS_NODES];
    /* 0x1D70 */ tGraphicsNode* ListHeads[3];
    /* 0x1D7C */ int ListCounts[3];
    /* 0x1D88 */ void (*m_lensFxCallback)(void* data);
    /* 0x1D8C */ void* m_lensFxCallbackArg;
    /* 0x1D90 */ int mShinyBoarder;
};

// Writes strips of lines into a packet.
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

// The vertical blank and VIF1 DMA interrupt handlers.
int GSInterruptHandler(int cause, void* graphicsMan, void* addr);
int DMAInterruptHandler(int channel, void* graphicsMan, void* addr);

// The PS2 grid mesh: a grid of quads whose points can be changed every frame.
class cPS2GridMesh : public cGridMesh {
public:
    cPS2GridMesh(int width, int height, cPS2GraphicsMan* gfxMan, int memFlags);
    virtual ~cPS2GridMesh();

    virtual bool IsOk();
    virtual void Update(t3Vector* verts);
    virtual void Update(t2Vector* uvs);
    virtual void Update(t3Vector* verts, t3Vector* colours);
    virtual void Update(t3Vector* verts, t3Vector* colours, t2Vector* uvs);
    virtual void Render(const t4Matrix* instanceMatrix, const tMaterialBlockRecord* materials, t4Matrix* lightMats);
    virtual void Render(const t4Matrix* instanceMatrix, int texture, t4Matrix* lightMats);

    int GetPacketSize(int numStrip, int stripLen); // splits the strips into chunks; returns one buffer's size
    void BuildPacket(int numStrip, int stripLen, tGridStrip* strips, char* mem); // points the strips into mem
    void PackUv(short* uvs, int index, const t2Vector& uv); // packs a UV to 4.12 fixed point
    void PackColour(short* colours, int index, const t3Vector& colour); // packs a colour to 16-bit fixed point
    void PackVertex(short* verts, int index, const t3Vector& pos); // packs a vertex to 16-bit fixed point

    /* 0x04 */ struct tGridChunk { // a run of strips that fits one DMA buffer; GetPacketSize fills these
        int Size;
        int NumStrips;
        int NumVertices;
    } Chunks[2];
    /* 0x1C */ int NumChunks;
    /* 0x20 */ unsigned short m_iWidth;
    /* 0x22 */ unsigned short m_iHeight;
    /* 0x24 */ char* m_pMem; // the block that holds the packed vertex data
    /* 0x28 */ int m_ActiveHandle; // the strip buffer last handed to the GS; the other one is updated
    /* 0x2C */ int m_bUpdate; // set once a buffer has new data
    /* 0x30 */ int BufferQwc; // the quadwords of one buffer
    /* 0x34 */ char* Packets[2]; // the two packed vertex buffers in m_pMem
    /* 0x3C */ tGridStrip* Strips[2]; // the two strip buffers
    /* 0x44 */ int m_iNumStrip; // height - 1
    /* 0x48 */ int m_iStripLen; // width * 2
    /* 0x4C */ cPS2GraphicsMan* m_pGfxMan;
    /* 0x50 */ bool mbOK; // IsOk returns it
    /* 0x54 */ tGraphicsNode* Node; // its node in the graphics manager's lists
};

#endif /* RENDER_PS2GRAPHICSMAN_H */
