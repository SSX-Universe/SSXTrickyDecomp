#ifndef RENDER_PS2GRAPHICSMAN_H
#define RENDER_PS2GRAPHICSMAN_H

#include "common.h"
#include "math/vector.h"
#include "math/matrix.h"

class cPS2TexMan;
class cFont;
class cGridMesh;
struct t2Vector;
struct tARGB;
struct tBxVertex;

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

// An image's header, the pixels following it (EA's SHAPE; SSX 3's stand-in). Only what AddTexture reads is declared.
struct SHAPE {
    /* 0x00 */ int Unknown00; // its low byte is the pixel type, the rest the offset of the next image (the palette)
    /* 0x04 */ short width;
    /* 0x06 */ short height;
    /* 0x08 */ char Unknown08[0x4];
    /* 0x0C */ unsigned int Unknown0C; // the top four bits are the mip level count
};

// The display format the TV is set to (SSX 3 name, size 0x14).
struct tTVDisplayFormat {
    /* 0x00 */ int mDisplayFormat;
    /* 0x04 */ float mfTVYOffset;
    /* 0x08 */ float mfTVYScale;
    /* 0x0C */ float mfXAspectAdjust;
    /* 0x10 */ float mfYAspectAdjust;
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

// The graphics manager's interface. Tricky's has only 0x14 bytes before the derived class's members, the vtable
// pointer sits at 0x10. Only what decompiled code uses is declared.
class cGraphicsMan {
public:
    /* 0x00 */ char Unknown00[0x10];
    // vtable pointer at 0x10
    virtual ~cGraphicsMan();
};

// The window of the current viewport in whole pixels.
struct tViewportWindow {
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

// What func_001E9508 applies to the draw state through the setters of slots 55-62 (no names yet).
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

// A colour with float components, 0 to 1.
struct tRGB {
    tRGB() {}
    tRGB(float r, float g, float b)
    {
        R = r;
        G = g;
        B = b;
    }
    /* 0x00 */ float R;
    /* 0x04 */ float G;
    /* 0x08 */ float B;
};

// An object a graphics node owns, deleted through its virtual destructor.
class tGraphicsNodeObject {
public:
    virtual ~tGraphicsNodeObject();
};

// One node of the manager's four-list pool (0x14 bytes). List 3 is the unlinked state.
struct tGraphicsNode {
    /* 0x00 */ tGraphicsNode* Next;
    /* 0x04 */ tGraphicsNode* Prev;
    /* 0x08 */ tGraphicsNodeObject* Object;
    /* 0x0C */ int ListIndex;
    /* 0x10 */ unsigned int Unknown10;
};

// The grid mesh base class (vtable pointer at 0). Only the destructor is declared.
class cGridMesh {
public:
    virtual ~cGridMesh();
};

// The PS2 grid mesh. Only what the destructor uses is declared.
class cPS2GridMesh : public cGridMesh {
public:
    virtual ~cPS2GridMesh();

    /* 0x04 */ char Unknown04[0x20];
    /* 0x24 */ char* Unknown24; // an array the mesh owns
};

// The draw state the manager keeps in a stack (Tricky's, 0x1C bytes; SSX 3's is 0x14). Only the fields used by
// decompiled code are named.
struct tDrawState {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ unsigned short Unknown04;
    /* 0x06 */ short Unknown06;
    /* 0x08 */ short Unknown08;
    /* 0x0A */ short Unknown0A;
    /* 0x0C */ unsigned char Unknown0C;
    /* 0x0D */ unsigned char Unknown0D;
    /* 0x0E */ unsigned char Unknown0E;
    /* 0x0F */ unsigned char Unknown0F;
    /* 0x10 */ unsigned char Unknown10;
    /* 0x11 */ unsigned char Unknown11;
    /* 0x12 */ unsigned char Unknown12;
    /* 0x13 */ unsigned char Unknown13;
    /* 0x14 */ unsigned char Unknown14;
    /* 0x15 */ unsigned char Unknown15;
    /* 0x16 */ unsigned char Unknown16;
    /* 0x17 */ unsigned char Unknown17;
    /* 0x18 */ void* Unknown18; // kept across a push of the draw state
};

// The two lighting matrices SetLightMats takes (SSX 3's name; no other member known).
struct tLightMats {
    /* 0x00 */ t4Matrix Matrix0;
    /* 0x40 */ t4Matrix Matrix1;
};

// One entry of the viewport stack (0x34 bytes; the PS2 build of SSX 3 has a larger one).
struct tViewportEntry {
    /* 0x00 */ int Orthographic; // 1 after SetViewportOrthographic, 0 after SetViewportPerspective
    /* 0x04 */ float WindowX;
    /* 0x08 */ float WindowY;
    /* 0x0C */ float WindowW;
    /* 0x10 */ float WindowH;
    /* 0x14 */ float NearZ;
    /* 0x18 */ float FarZ;
    /* 0x1C */ float FOV;
    /* 0x20 */ char Unknown20[0x4];
    /* 0x24 */ float Left; // the orthographic bounds
    /* 0x28 */ float Top;
    /* 0x2C */ float Right;
    /* 0x30 */ float Bottom;
};

// The PS2 graphics manager (0x1DA0 bytes, tag "PS2GraphicsMan"). Only the members used by decompiled code are
// declared. Names are SSX 3's (PSP names) for the members and methods that do the same job there; the virtuals are
// in the order of the retail vtable (the slot is in the comment, the type-info entry not counted).
class cPS2GraphicsMan : public cGraphicsMan {
public:
    virtual ~cPS2GraphicsMan();
    virtual void Init();                                       // slot 1
    virtual void Purge();                                      // slot 2
    virtual void* func_001EA068();                             // slot 3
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
    virtual void func_001DD4F0(); // slot 15 (signature unknown, declared to keep the vtable order)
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
    virtual void AddLockedFrameTexture(int width, int height, int texelFormat); // slot 45 (void: retail doesn't tail-call the texture manager)
    virtual bool LockFrameToTexture(int textureId, bool flag); // slot 46 (flag is unused)
    virtual bool RestoreFrameLock();                           // slot 47
    virtual void ShadowClearLockTexture(int textureId, const tARGB& colour); // slot 48
    virtual unsigned int GetTextureWidth(int textureId);       // slot 49
    virtual unsigned int GetTextureHeight(int textureId);      // slot 50
    virtual void func_001E9698();                              // slot 51: pushes a copy of the draw state
    virtual void func_001E9670();                              // slot 52: pops the draw state stack
    virtual void func_001E9628(); // slot 53 (signature unknown, declared to keep the vtable order)
    virtual void func_001E9508(const tDrawStateSettings& settings); // slot 54
    virtual void func_001E94E8(int value);                     // slot 55
    virtual void func_001E9478(int value, int value2, float f); // slot 56
    virtual void func_001E9458(int value);                     // slot 57
    virtual unsigned char func_001E9448();                     // slot 58
    virtual void func_001E9418(int value);                     // slot 59
    virtual void func_001E93E8(int value, int value2);         // slot 60
    virtual void func_001E9378(int value, int selector);       // slot 61
    virtual void func_001E9338(int value, int selector);       // slot 62
    virtual void func_001E91E8(int mode);                      // slot 63
    virtual unsigned char func_001EA008();                     // slot 64
    virtual unsigned char func_001E9FF8();                     // slot 65
    virtual void SetLightMats(const tLightMats& mats);         // slot 66
    virtual void DrawMenuStrip(int numVertices, const tBxVertex* vertices, int unknown); // slot 67
    virtual cGridMesh* CreateGridMesh(int width, int height, int flags); // slot 68
    virtual int DeleteGridMesh(cGridMesh* mesh); // slot 69 (PSP name; retail's returns 1)
    virtual void func_001E3260(); // slot 70 (signature unknown, declared to keep the vtable order)
    virtual void DrawSprite(const t4Vector& position, const t2Vector& size, const t2Vector& uv0, const t2Vector& uv1,
                            const tARGB& colour); // slot 71
    virtual void DrawString3D(cFont& font, float x, float y, const char* text, float scaleX, float scaleY, float scaleU,
                              float scaleV, const tARGB& colour, float z); // slot 72 (argument order is SSX 3's)
    virtual void DrawString3D(cFont& font, float x, float y, const unsigned short* text, float scaleX, float scaleY,
                              float scaleU, float scaleV, const tARGB& colour, float z); // slot 73
    virtual void func_001E2A60(); // slot 74 (signature unknown, declared to keep the vtable order)
    virtual void func_001E2E60(); // slot 75 (signature unknown, declared to keep the vtable order)
    virtual void func_001E3A98(); // slot 76 (signature unknown, declared to keep the vtable order)
    virtual void func_001E8210(); // slot 77 (signature unknown, declared to keep the vtable order)
    virtual void func_001E1730(); // slot 78 (signature unknown, declared to keep the vtable order)
    virtual int func_001E1B10(const t4Vector& min, const t4Vector& max); // slot 79: clips a box under the current matrix
    virtual int ClipBoundBox(const t4Vector& min, const t4Vector& max, const t4Matrix& transform); // slot 80 (PSP name; 1 = outside the view)
    virtual void func_001E1E68(); // slot 81 (signature unknown, declared to keep the vtable order)
    virtual void func_001EA300(); // slot 82 (signature unknown, declared to keep the vtable order)
    virtual void func_001EA2F8(); // slot 83 (signature unknown, declared to keep the vtable order)
    virtual void func_001E1F70(); // slot 84 (signature unknown, declared to keep the vtable order)
    virtual void func_001E2948(); // slot 85 (signature unknown, declared to keep the vtable order)
    virtual void SetShinyBoarder(bool shiny);                  // slot 86
    virtual void func_001E9068(); // slot 87 (signature unknown, declared to keep the vtable order)
    virtual void func_001E9038(); // slot 88 (signature unknown, declared to keep the vtable order)
    virtual void func_001E9008(); // slot 89 (signature unknown, declared to keep the vtable order)
    virtual void func_001E8FD8(); // slot 90 (signature unknown, declared to keep the vtable order)
    virtual void func_001DF478(); // slot 91 (signature unknown, declared to keep the vtable order)
    virtual void func_001EA2E8(); // slot 92 (signature unknown, declared to keep the vtable order)
    virtual void func_001DFE30(); // slot 93 (signature unknown, declared to keep the vtable order)
    virtual void func_001DFF88(); // slot 94 (signature unknown, declared to keep the vtable order)
    virtual void func_001EA2E0(); // slot 95 (signature unknown, declared to keep the vtable order)
    virtual void* func_001E9FF0();                             // slot 96
    virtual void func_001E7AC0(); // slot 97 (signature unknown, declared to keep the vtable order)
    virtual void SetLensFXCallBack(void (*callback)(void* data), void* data); // slot 98
    virtual void func_001DEE80(); // slot 99 (signature unknown, declared to keep the vtable order)
    virtual void func_001DF2D8(); // slot 100 (signature unknown, declared to keep the vtable order)
    virtual void func_001DF120(); // slot 101 (signature unknown, declared to keep the vtable order)
    void func_001E93B8(int value, int value2);
    void SetScreenBrightness(float brightness);
    int GetBufferBlocks(int width, int height, int psm, int zpsm); // GS memory for the buffers, in blocks
    bool IsZFormatCompatible(int frameFormat, int zFormat);
    void AddDMAToWorld(unsigned long* start, unsigned long* end, bool flag); // queues a packet with the current draw state
    void EnumerateDisplayModes(); // names each display mode "WxHxBPP (size k)"
    void SetRGBScale(const tRGB& colour);
    tRGB GetRGBScale();
    void func_001DEA88();
    void func_001DEB40(tGraphicsNode* node, int list);
    void func_001DEBD0(tGraphicsNode* node);
    void func_001DEC38(int force);
    // Sets the display up from one mode's values. SSX 3's takes the display size and format and a DTV flag too.
    bool ApplyDisplayMode(unsigned int frameWidth, unsigned int frameHeight, unsigned int frameFormat, unsigned int zFormat,
                          short resetMode, short interlace, short fieldMode);
    int projOutCode(const t4Vector& point); // the clip outcode of a point already in clip space
    void func_001E9F48(int value);
    void func_001E9F50(int value);
    void func_001E9F58(int value);
    int func_001E9FC0();
    int func_001E9FC8();
    int func_001E9FD0();
    void SetMinFlipWait(int wait); // GS interrupts to wait for while KickState is 4
    void* func_001E9FE0();
    void OnGSInterrupt();  // counts GS interrupts; state 4 -> 5 after MinFlipWait of them
    void OnDMAInterrupt(); // state 1 -> 2, 3 -> 4
    void RunDmaKickThread();
    void FlipDisplayBuffers(bool enable1, bool waitVsync);
    void PageFlip(bool flag);
    static void RenderThreadEntry(void* arg); // the render thread's entry (arg is the manager)
    void func_001E91A0(unsigned char value, int selector);

    // Out-of-line copies of inline members (no vtable slot).
    int GS_ID();
    int GS_Revision();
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
    /* 0xE8 */ char UnknownE8[0x308];
    /* 0x3F0 */ int mViewStackIdx;
    /* 0x3F4 */ t4Matrix* CurrentView;
    /* 0x3F8 */ char Unknown3F8[0x74];
    /* 0x46C */ int mDrawStateDepth;
    /* 0x470 */ tDrawState* mCurrentDrawState;
    /* 0x474 */ int mDrawStateDirty;
    /* 0x478 */ int mDrawStateDirty2;
    /* 0x47C */ cPS2TexMan* mTexMan;
    /* 0x480 */ void* Unknown480;
    /* 0x484 */ void* Unknown484;
    /* 0x488 */ char Unknown488[0x1B8];
    /* 0x640 */ int Unknown640;
    /* 0x644 */ int Unknown644;
    /* 0x648 */ int Unknown648;
    /* 0x64C */ int NumDisplayModes;
    /* 0x650 */ int CurrentDisplayMode;
    /* 0x654 */ tDisplayMode* DisplayModes;
    /* 0x658 */ char Unknown658[0x10];
    /* 0x668 */ int FilterEnabled;
    /* 0x66C */ unsigned int RGBScale[3]; // 128 is 1.0
    /* 0x678 */ unsigned int ScreenFade; // 128 is black, 0 full brightness
    /* 0x67C */ float FilterBrightness;  // clamped to 0..2
    /* 0x680 */ unsigned long* VifPtr; // where the next packet goes
    /* 0x684 */ char Unknown684[0xC];
    /* 0x690 */ int CurrentVifBuf;
    /* 0x694 */ char Unknown694[0xC];
    /* 0x6A0 */ int Unknown6A0;
    /* 0x6A4 */ char Unknown6A4[0xC];
    /* 0x6B0 */ int Unknown6B0;
    /* 0x6B4 */ char Unknown6B4[0x10];
    /* 0x6C4 */ int Unknown6C4;
    /* 0x6C8 */ char Unknown6C8[0xC];
    /* 0x6D4 */ int Unknown6D4;
    /* 0x6D8 */ volatile int KickState;
    /* 0x6DC */ volatile int VifBufState[2];
    /* 0x6E4 */ int ActiveVifBuf; // the packet buffer being sent (RunDmaKickThread)
    /* 0x6E8 */ int ReadyVifBuf; // the packet buffer queued next
    /* 0x6EC */ unsigned int ReadyVifChain; // its packet chain start
    /* 0x6F0 */ int MinFlipWait; // GS interrupts to wait for while KickState is 4
    /* 0x6F4 */ int FlipWaitCount; // GS interrupts counted so far
    /* 0x6F8 */ int IntcHandlerId; // the GS interrupt handler
    /* 0x6FC */ int DmacHandlerId; // the DMA channel 1 handler
    /* 0x700 */ int SemaId; // signalled from the interrupt handlers
    /* 0x704 */ int FrameSemaId; // a semaphore guarding the frame hand-over
    /* 0x708 */ int ThreadId; // the render thread
    /* 0x70C */ char Unknown70C[0x1018];
    /* 0x1724 */ unsigned int ScreenClearColour; // 0x00BBGGRR
    /* 0x1728 */ char Unknown1728[0x88];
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

#endif /* RENDER_PS2GRAPHICSMAN_H */
