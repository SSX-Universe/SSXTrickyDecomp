#include "common.h"
#ifdef SKIP_ASM
#include "fe/fe3dstate.h"
#include "fe/fe3dscene.h"
#include "string.h"
#include "video/videoplayer.h"

cVideoPlayer* func_002B9FD8();

class cFE3DStateVideo : public cFE3DState {
public:
    cFE3DStateVideo();
    virtual ~cFE3DStateVideo();
    virtual int func_00276430();
    virtual void func_00274DF0(cFE3DState* other);
    virtual void func_00274EC0(cFE3DState* other);
    virtual void func_00275148();
    virtual void unknownSlot27();
    void func_002ABA70(int value);
    void func_002ABB50(int value);
    void func_002ABB58(const char* value);

    /* 0x54 */ char Unknown54[0x100];
    /* 0x154 */ cVideoPlayer* Unknown154;
    /* 0x158 */ int Unknown158;
    /* 0x15C */ int Unknown15C;
};
#endif

INCLUDE_ASM("_Unknown/tu_002AB860", func_00275148__15cFE3DStateVideo);
#ifdef SKIP_ASM
void cFE3DStateVideo::func_00275148()
{
    if (!Unknown154) {
        cFE3D* fe = D_00337C58->Unknown734;
        Unknown154 = func_002B9FD8();
        Unknown154->unknownSlot1(Unknown54, Unknown158);
        fe->UnknownF8 = this;
    } else {
        Unknown154->unknownSlot2();
        if (Unknown154->unknownSlot4()) {
            func_002717E8();
        }
    }
}
#endif

void func_002AB910()
{
}

INCLUDE_ASM("_Unknown/tu_002AB860", func_002AB918);

INCLUDE_ASM("_Unknown/tu_002AB860", func_00274DF0__15cFE3DStateVideoP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateVideo::func_00274DF0(cFE3DState* other)
{
    D_00337C58->Unknown734->UnknownA4->unknownSlot32();
}
#endif

INCLUDE_ASM("_Unknown/tu_002AB860", func_00274EC0__15cFE3DStateVideoP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateVideo::func_00274EC0(cFE3DState* other)
{
    cFE3D* fe = D_00337C58->Unknown734;
    tFE3DSceneUnknownA4* scene = fe->UnknownA4;
    fe->UnknownF4 = 0;
    scene->unknownSlot33();
}
#endif

INCLUDE_ASM("_Unknown/tu_002AB860", func_002ABA70__15cFE3DStateVideoi);
#ifdef SKIP_ASM
void cFE3DStateVideo::func_002ABA70(int value)
{
    Unknown158 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_002AB860", func_002ABA78);

INCLUDE_ASM("_Unknown/tu_002AB860", unknownSlot27__15cFE3DStateVideo);
#ifdef SKIP_ASM
void cFE3DStateVideo::unknownSlot27()
{
    Unknown154->unknownSlot3(-1);
}
#endif

INCLUDE_ASM("_Unknown/tu_002AB860", func_002ABB50__15cFE3DStateVideoi);
#ifdef SKIP_ASM
void cFE3DStateVideo::func_002ABB50(int value)
{
    Unknown15C = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_002AB860", func_002ABB58__15cFE3DStateVideoPCc);
#ifdef SKIP_ASM
void cFE3DStateVideo::func_002ABB58(const char* value)
{
    libc__strcpy_newlib_(Unknown54, value);
}
#endif

INCLUDE_ASM("_Unknown/tu_002AB860", _$_15cFE3DStateVideo);
#ifdef SKIP_ASM
cFE3DStateVideo::~cFE3DStateVideo()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_002AB860", __15cFE3DStateVideo);
#ifdef SKIP_ASM
cFE3DStateVideo::cFE3DStateVideo()
{
    Unknown158 = 1;
    Unknown154 = 0;
    Unknown15C = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_002AB860", func_00276430__15cFE3DStateVideo);
#ifdef SKIP_ASM
int cFE3DStateVideo::func_00276430()
{
    return 12;
}
#endif
