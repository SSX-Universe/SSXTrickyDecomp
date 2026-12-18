#ifndef RENDER_PS2GRAPHICSMAN_H
#define RENDER_PS2GRAPHICSMAN_H

#include "common.h"
#include "math/vector.h"
#include "math/matrix.h"

class cPS2TexMan;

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
    /* 0x88 */ char Unknown88[0xC];
};

// The graphics manager's interface. Tricky's has only 0x14 bytes before the derived class's members, the vtable
// pointer sits at 0x10. Only what decompiled code uses is declared.
class cGraphicsMan {
public:
    /* 0x00 */ char Unknown00[0x10];
    // vtable pointer at 0x10
    virtual ~cGraphicsMan();
};

// The draw state the manager keeps in a stack (Tricky's, 0x1C bytes; SSX 3's is 0x14). Only the fields used by
// decompiled code are named.
struct tDrawState {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ unsigned short Unknown04;
    /* 0x06 */ char Unknown06[0x2];
    /* 0x08 */ short Unknown08;
    /* 0x0A */ short Unknown0A;
    /* 0x0C */ unsigned char Unknown0C;
    /* 0x0D */ unsigned char Unknown0D;
    /* 0x0E */ unsigned char Unknown0E;
    /* 0x0F */ unsigned char Unknown0F;
    /* 0x10 */ unsigned char Unknown10;
    /* 0x11 */ unsigned char Unknown11;
    /* 0x12 */ char Unknown12[0x2];
    /* 0x14 */ unsigned char Unknown14;
    /* 0x15 */ unsigned char Unknown15;
    /* 0x16 */ unsigned char Unknown16;
    /* 0x17 */ unsigned char Unknown17;
    /* 0x18 */ char Unknown18[0x4];
};

// One entry of the viewport stack (0x34 bytes; the PS2 build of SSX 3 has a larger one).
struct tViewportEntry {
    /* 0x00 */ char Unknown00[0x14];
    /* 0x14 */ float NearZ;
    /* 0x18 */ float FarZ;
    /* 0x1C */ float FOV;
    /* 0x20 */ char Unknown20[0x14];
};

// The PS2 graphics manager (0x1DA0 bytes, tag "PS2GraphicsMan"). Only the members used by decompiled code are
// declared. Names are SSX 3's (PSP names) for the members and methods that do the same job there; the virtuals are
// in the order of the retail vtable (the slot is in the comment, the type-info entry not counted).
class cPS2GraphicsMan : public cGraphicsMan {
public:
    virtual ~cPS2GraphicsMan();
    virtual int GetDisplayMode();                              // slot 7
    virtual const char* GetDisplayModeName(int mode);          // slot 8
    virtual int GetNumDisplayModes();                          // slot 9
    virtual unsigned int GetScreenWidth();                     // slot 10
    virtual unsigned int GetScreenHeight();                    // slot 11
    virtual bool IsRenderReady();                              // slot 13
    virtual bool IsRenderIdle();                               // slot 14
    virtual float GetViewportFOV();                            // slot 24
    virtual void GetViewportPerspective(float& fov, float& nearZ, float& farZ); // slot 25
    virtual void PushView();                                   // slot 26
    virtual void PopView();                                    // slot 27
    virtual void SetView(const t4Matrix& view);                // slot 29
    virtual const t4Matrix& GetView();                         // slot 30
    virtual void IdentityView();                               // slot 32
    virtual void SetTVDisplayFormat(const tTVDisplayFormat& format); // slot 36
    virtual const tTVDisplayFormat& GetTVDisplayFormat();      // slot 37
    // Slots 51-65 set fields of the current draw state and mark it dirty (no names yet).
    virtual void func_001E9670();                              // slot 52: pops the draw state stack
    virtual void func_001E94E8(int value);                     // slot 55
    virtual void func_001E9458(int value);                     // slot 57
    virtual unsigned char func_001E9448();                     // slot 58
    virtual void func_001E9418(int value);                     // slot 59
    virtual void func_001E93E8(int value, int value2);         // slot 60
    virtual void func_001E9378(int value, int selector);       // slot 61
    virtual void func_001E9338(int value, int selector);       // slot 62
    virtual unsigned char func_001EA008();                     // slot 64
    virtual unsigned char func_001E9FF8();                     // slot 65
    virtual void SetShinyBoarder(bool shiny);                  // slot 86
    virtual void SetLensFXCallBack(void (*callback)(void* data), void* data); // slot 98

    void func_001E93B8(int value, int value2);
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
    /* 0x480 */ char Unknown480[0x1CC];
    /* 0x64C */ int NumDisplayModes;
    /* 0x650 */ int CurrentDisplayMode;
    /* 0x654 */ tDisplayMode* DisplayModes;
    /* 0x658 */ char Unknown658[0x10];
    /* 0x668 */ int FilterEnabled;
    /* 0x66C */ char Unknown66C[0xC];
    /* 0x678 */ unsigned int ScreenFade; // 128 is black, 0 full brightness
    /* 0x67C */ float FilterBrightness;  // clamped to 0..2
    /* 0x680 */ char Unknown680[0x10];
    /* 0x690 */ int CurrentVifBuf;
    /* 0x694 */ char Unknown694[0x44];
    /* 0x6D8 */ volatile int KickState;
    /* 0x6DC */ volatile int VifBufState[2];
    /* 0x6E4 */ char Unknown6E4[0x10EC];
    /* 0x17D0 */ int NetMatrixValid;
    /* 0x17D4 */ tTVDisplayFormat mTVDisplayFormat;
    /* 0x17E8 */ char Unknown17E8[0x5A0];
    /* 0x1D88 */ void (*m_lensFxCallback)(void* data);
    /* 0x1D8C */ void* m_lensFxCallbackArg;
    /* 0x1D90 */ int mShinyBoarder;
    /* 0x1D94 */ char Unknown1D94[0xC];
};

#endif /* RENDER_PS2GRAPHICSMAN_H */
