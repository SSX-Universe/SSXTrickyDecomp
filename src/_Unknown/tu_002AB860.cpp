#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "tu_002AB860.h"
#include "_Unknown/tu_002AB860.h"
#include "fe/fe3dscene.h"
#include "string.h"
#include "ui/overlaydefaults.h"
#include "ui/overlaycolours.h"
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

INCLUDE_ASM("_Unknown/tu_002AB860", func_00276460__15cFE3DStateVideo);
#ifdef SKIP_ASM
void cFE3DStateVideo::func_00276460()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_002AB860", func_002717E8__15cFE3DStateVideo);
#ifdef SKIP_ASM
void cFE3DStateVideo::func_002717E8()
{
    cFE3D* fe = D_00337C58->Unknown734;
    bool ended = Unknown154->unknownSlot5() != 0;
    fe->UnknownF8 = 0;
    delete Unknown154;
    Unknown154 = 0;
    if (ended) {
        fe->UnknownA4->func_00271478(6);
    }
    fe->UnknownA8.func_00275B90();
    if (Unknown15C) {
        fe->UnknownA8.func_00275B10(reinterpret_cast<cFE3DState*>(Unknown15C));
    }
    delete this;
}
#endif

INCLUDE_ASM("_Unknown/tu_002AB860", func_00274DF0__15cFE3DStateVideoP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateVideo::func_00274DF0(cFE3DState* other)
{
    D_00337C58->Unknown734->UnknownA4->func_002713C0();
}
#endif

INCLUDE_ASM("_Unknown/tu_002AB860", func_00274EC0__15cFE3DStateVideoP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateVideo::func_00274EC0(cFE3DState* other)
{
    cFE3D* fe = D_00337C58->Unknown734;
    cFE3DSoundBase* scene = fe->UnknownA4;
    fe->UnknownF4 = 0;
    scene->func_002713B8();
}
#endif

INCLUDE_ASM("_Unknown/tu_002AB860", func_002ABA70__15cFE3DStateVideoi);
#ifdef SKIP_ASM
void cFE3DStateVideo::func_002ABA70(int value)
{
    Unknown158 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_002AB860", _GLOBAL_$I$func_00275148__15cFE3DStateVideo);

INCLUDE_ASM("_Unknown/tu_002AB860", unknownSlot27__15cFE3DStateVideo);
#ifdef SKIP_ASM
void cFE3DStateVideo::unknownSlot27()
{
    Unknown154->unknownSlot3(-1);
}
#endif

INCLUDE_ASM("_Unknown/tu_002AB860", func_002ABB50__15cFE3DStateVideoP10cFE3DState);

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

INCLUDE_ASM("_Unknown/tu_002AB860", func_00276430__15cFE3DStateVideo);
#ifdef SKIP_ASM
int cFE3DStateVideo::func_00276430()
{
    return 12;
}
#endif

INCLUDE_RODATA("_Unknown/tu_002AB860", D_003B5000);

INCLUDE_RODATA("_Unknown/tu_002AB860", D_003B5010);

INCLUDE_ASM("_Unknown/tu_002AB860", __tf15cFE3DStateVideo);
