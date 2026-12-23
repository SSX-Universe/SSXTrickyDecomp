#include "common.h"
#ifdef SKIP_ASM
#include "_Unknown/tu_00154688.h"
#include "ui/overlayman.h"

// descriptive name
struct tTrickInfoEntry {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ float Unknown04;
    /* 0x08 */ int OffsetX;
    /* 0x0C */ int OffsetY;
    /* 0x10 */ int Advance;
    /* 0x14 */ int RecordIndex;
};
extern tTrickInfoEntry D_0031E0F0[];
#include "ui/overlaycolours.h"
#include "ui/overlaydefaults.h"
#endif

INCLUDE_ASM("_Unknown/tu_00154688", func_00154688__10cTrickInfoP16cLessonRiderLinkii);
#ifdef SKIP_ASM
void cTrickInfo::func_00154688(cLessonRiderLink* link, int arg0, int arg1)
{
    Unknown08 = arg0;
    Unknown0C = arg1;
    Unknown10 = func_00154E20(link);
}
#endif

INCLUDE_ASM("_Unknown/tu_00154688", func_001546C8);

INCLUDE_ASM("_Unknown/tu_00154688", func_00154B18__14cGameTrickInfoP16cLessonRiderLinkff);

INCLUDE_ASM("_Unknown/tu_00154688", __14cGameTrickInfo);
#ifdef SKIP_ASM
cGameTrickInfo::cGameTrickInfo()
{
    Unknown14 = 240.0f;
    Unknown18 = 20.0f;
    Unknown20 = 1.0f;
    Unknown00 = 0;
    Unknown04 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00154688", func_001550E0__14cGameTrickInfoPfif);
#ifdef SKIP_ASM
void cGameTrickInfo::func_001550E0(float* x, int index, float y)
{
    float dx = D_0031E0F0[index].OffsetX;
    y += D_0031E0F0[index].OffsetY;
    func_0014EED0(func_001F9E50(D_00337C58->Unknown728, D_0031E0F0[index].RecordIndex),
                  *x + dx, y, 0, 1.0f, 1.0f);
    *x += D_0031E0F0[index].Advance;
}
#endif

INCLUDE_ASM("_Unknown/tu_00154688", func_00154E20__14cGameTrickInfoP16cLessonRiderLink);

INCLUDE_ASM("_Unknown/tu_00154688", _GLOBAL_$I$func_00154688__10cTrickInfoP16cLessonRiderLinkii);

INCLUDE_ASM("_Unknown/tu_00154688", func_00155040__FPvffiff);
#ifdef SKIP_ASM
#include "ui/overlayrecord.h"

void func_00155040(void* record, float a, float b, int arg, float c, float d)
{
    tOverlayRecord* entry = static_cast<tOverlayRecord*>(record);
    func_001FC178(record, a, b, arg, entry->ScaleX * c, entry->ScaleY * d);
}
#endif

INCLUDE_ASM("_Unknown/tu_00154688", _$_14cGameTrickInfo);
#ifdef SKIP_ASM
cGameTrickInfo::~cGameTrickInfo()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00154688", __tf14cGameTrickInfo);

INCLUDE_ASM("_Unknown/tu_00154688", func_001550C0__14cGameTrickInfoi);
#ifdef SKIP_ASM
void cGameTrickInfo::func_001550C0(int value)
{
    Unknown04 = value;
}
#endif

void func_001550C8()
{
}

INCLUDE_ASM("_Unknown/tu_00154688", func_00154E20__10cTrickInfoP16cLessonRiderLink);
#ifdef SKIP_ASM
float cTrickInfo::func_00154E20(cLessonRiderLink* link)
{
    return 0.0f;
}
#endif

void func_001550E0()
{
}

void func_001550E8()
{
}

INCLUDE_ASM("_Unknown/tu_00154688", func_001550F0__10cTrickInfoi);
#ifdef SKIP_ASM
void cTrickInfo::func_001550F0(int value)
{
    Unknown00 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00154688", _$_10cTrickInfo);
#ifdef SKIP_ASM
cTrickInfo::~cTrickInfo()
{
}
#endif
