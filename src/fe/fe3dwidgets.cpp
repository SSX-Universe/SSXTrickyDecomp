// Descriptive file name (the real one isn't known).
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "fe3dwidgets.h"
#endif
#include "fe/fe3dwidgets.h"

INCLUDE_ASM("fe/fe3dwidgets", func_002ADCE8);

INCLUDE_ASM("fe/fe3dwidgets", func_002ADDB0);

INCLUDE_ASM("fe/fe3dwidgets", func_002ADE40);

INCLUDE_ASM("fe/fe3dwidgets", func_002ADF18);

INCLUDE_ASM("fe/fe3dwidgets", func_002ADF30);

INCLUDE_ASM("fe/fe3dwidgets", func_002ADF48);

INCLUDE_ASM("fe/fe3dwidgets", func_002ADF88);

INCLUDE_ASM("fe/fe3dwidgets", func_002ADFC8);

INCLUDE_ASM("fe/fe3dwidgets", func_002AE098);

INCLUDE_ASM("fe/fe3dwidgets", func_002AE230);

INCLUDE_ASM("fe/fe3dwidgets", func_002AE3C0__16cFE3DProgressBar);

INCLUDE_ASM("fe/fe3dwidgets", func_002AE760);

INCLUDE_ASM("fe/fe3dwidgets", func_002AE7F0);

INCLUDE_ASM("fe/fe3dwidgets", func_002AE880);

INCLUDE_ASM("fe/fe3dwidgets", func_002AEF28);

INCLUDE_ASM("fe/fe3dwidgets", func_002AF0B8);

INCLUDE_ASM("fe/fe3dwidgets", func_002AF140);

INCLUDE_ASM("fe/fe3dwidgets", func_002AF1C8);

INCLUDE_ASM("fe/fe3dwidgets", func_002AF250);

INCLUDE_ASM("fe/fe3dwidgets", func_002AF2D8);

INCLUDE_ASM("fe/fe3dwidgets", func_002AF360);

INCLUDE_ASM("fe/fe3dwidgets", func_002AF3C8);

INCLUDE_ASM("fe/fe3dwidgets", func_002AF438);

INCLUDE_ASM("fe/fe3dwidgets", func_002AF4A0);

INCLUDE_ASM("fe/fe3dwidgets", func_002AF510);

INCLUDE_ASM("fe/fe3dwidgets", func_002AF550);

INCLUDE_ASM("fe/fe3dwidgets", func_002AF5C0);

INCLUDE_ASM("fe/fe3dwidgets", func_002AF8C0);

INCLUDE_ASM("fe/fe3dwidgets", func_002AFB30);

INCLUDE_ASM("fe/fe3dwidgets", func_002AFE48);

INCLUDE_ASM("fe/fe3dwidgets", func_002AFEC8);

INCLUDE_ASM("fe/fe3dwidgets", func_002AFF90);

INCLUDE_ASM("fe/fe3dwidgets", func_002AFFD0);

INCLUDE_ASM("fe/fe3dwidgets", func_002B0000);

INCLUDE_ASM("fe/fe3dwidgets", destroyListNode__13cFE3DWListBox);
#ifdef SKIP_ASM
void cFE3DWListBox::destroyListNode()
{
    Unknown114.destroyList();
    Unknown110 = 0;
    cFE3DWidget::destroyListNode();
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B0150);

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot37__13cFE3DWListBoxP8t4Vector);
#ifdef SKIP_ASM
void cFE3DWListBox::unknownSlot37(t4Vector* out)
{
    if (Unknown110) {
        Unknown110->unknownSlot37(out);
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B0230);

INCLUDE_ASM("fe/fe3dwidgets", func_002B0410);

INCLUDE_ASM("fe/fe3dwidgets", func_002B0428);

INCLUDE_ASM("fe/fe3dwidgets", func_002B0468);

INCLUDE_ASM("fe/fe3dwidgets", destroyListNode__15cFE3DWNameEntry);
#ifdef SKIP_ASM
void cFE3DWNameEntry::destroyListNode()
{
    if (Unknown11C) {
        delete Unknown11C;
        Unknown11C = 0;
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B0528);

INCLUDE_ASM("fe/fe3dwidgets", func_002B0850);

INCLUDE_ASM("fe/fe3dwidgets", func_002B0B90);

INCLUDE_ASM("fe/fe3dwidgets", func_002B0DD8);

INCLUDE_ASM("fe/fe3dwidgets", func_002B0E78);

INCLUDE_ASM("fe/fe3dwidgets", func_002B0EA0);

INCLUDE_ASM("fe/fe3dwidgets", func_002B0F18);

INCLUDE_ASM("fe/fe3dwidgets", func_002B0F68__Fii);

INCLUDE_ASM("fe/fe3dwidgets", func_002B0FB8__FP11cFE3DWidgetPCUs);

INCLUDE_ASM("fe/fe3dwidgets", func_002B1008);

INCLUDE_ASM("fe/fe3dwidgets", func_002B1070);

INCLUDE_ASM("fe/fe3dwidgets", func_002B10C8);

INCLUDE_ASM("fe/fe3dwidgets", func_002B1138);

INCLUDE_ASM("fe/fe3dwidgets", func_002B1328);

INCLUDE_ASM("fe/fe3dwidgets", func_002B1340);

INCLUDE_ASM("fe/fe3dwidgets", func_002B1388);

INCLUDE_ASM("fe/fe3dwidgets", func_002B14B8);

INCLUDE_ASM("fe/fe3dwidgets", func_002B14E0);

INCLUDE_ASM("fe/fe3dwidgets", func_002B15D0);

INCLUDE_ASM("fe/fe3dwidgets", func_002B15E8);

INCLUDE_ASM("fe/fe3dwidgets", func_002B1638);

INCLUDE_ASM("fe/fe3dwidgets", func_002B1650);

INCLUDE_ASM("fe/fe3dwidgets", func_002B1690);

INCLUDE_ASM("fe/fe3dwidgets", func_002B16A0);

INCLUDE_ASM("fe/fe3dwidgets", func_002B16E0);

INCLUDE_ASM("fe/fe3dwidgets", func_002B1758);

INCLUDE_ASM("fe/fe3dwidgets", func_002B1770);

INCLUDE_ASM("fe/fe3dwidgets", func_002B19F8);

INCLUDE_ASM("fe/fe3dwidgets", func_002B1A00);

INCLUDE_ASM("fe/fe3dwidgets", func_002B1A68);

INCLUDE_ASM("fe/fe3dwidgets", func_002B1B20);

INCLUDE_ASM("fe/fe3dwidgets", func_002B1D60);

INCLUDE_ASM("fe/fe3dwidgets", func_002B1DA0);

INCLUDE_ASM("fe/fe3dwidgets", func_002B1DE8);

INCLUDE_ASM("fe/fe3dwidgets", func_002B1E58);

INCLUDE_ASM("fe/fe3dwidgets", func_002B1EA0);

INCLUDE_ASM("fe/fe3dwidgets", func_002B1EE8);

INCLUDE_ASM("fe/fe3dwidgets", func_002B1FA8);

INCLUDE_ASM("fe/fe3dwidgets", func_002B1FF0);

INCLUDE_ASM("fe/fe3dwidgets", func_002B2048);

INCLUDE_ASM("fe/fe3dwidgets", func_002B2080);

INCLUDE_ASM("fe/fe3dwidgets", func_002B2420);

INCLUDE_ASM("fe/fe3dwidgets", func_002B2510);

INCLUDE_ASM("fe/fe3dwidgets", func_002B25C0);

INCLUDE_ASM("fe/fe3dwidgets", func_002B26B0__18cFE3DScrollingTexti);

INCLUDE_ASM("fe/fe3dwidgets", func_002B26B8__18cFE3DScrollingTexti);

INCLUDE_ASM("fe/fe3dwidgets", func_002B26C0__18cFE3DScrollingText);

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot37__18cFE3DScrollingTextP8t4Vector);
#ifdef SKIP_ASM
void cFE3DScrollingText::unknownSlot37(t4Vector* out)
{
    *out = Unknown100;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B26D8__18cFE3DScrollingTextf);

INCLUDE_ASM("fe/fe3dwidgets", func_002B26E0__18cFE3DScrollingText);

INCLUDE_ASM("fe/fe3dwidgets", func_002B26E8__18cFE3DScrollingText);

INCLUDE_ASM("fe/fe3dwidgets", func_002B26F0__18cFE3DScrollingTexti);

INCLUDE_ASM("fe/fe3dwidgets", func_002B26F8__18cFE3DScrollingText);

INCLUDE_ASM("fe/fe3dwidgets", func_002B2700__18cFE3DScrollingTexti);

INCLUDE_ASM("fe/fe3dwidgets", func_002B2708__18cFE3DScrollingText);

INCLUDE_ASM("fe/fe3dwidgets", func_002B2710__18cFE3DScrollingTexti);

INCLUDE_ASM("fe/fe3dwidgets", func_002B2718__18cFE3DScrollingText);

INCLUDE_ASM("fe/fe3dwidgets", func_002B2720__18cFE3DScrollingText);

INCLUDE_ASM("fe/fe3dwidgets", func_002B2728__18cFE3DScrollingTexti);

INCLUDE_ASM("fe/fe3dwidgets", func_002B2730__18cFE3DScrollingText);

INCLUDE_ASM("fe/fe3dwidgets", func_002B2738__18cFE3DScrollingTextf);

INCLUDE_ASM("fe/fe3dwidgets", func_002B2740__18cFE3DScrollingText);

INCLUDE_ASM("fe/fe3dwidgets", func_002B2748__18cFE3DScrollingText);

INCLUDE_ASM("fe/fe3dwidgets", _$_18cFE3DScrollingText);
#ifdef SKIP_ASM
cFE3DScrollingText::~cFE3DScrollingText() {}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B2768);

INCLUDE_ASM("fe/fe3dwidgets", __tf18cFE3DScrollingText);

INCLUDE_ASM("fe/fe3dwidgets", func_002B2970__15cFE3DWNameEntryic);

INCLUDE_ASM("fe/fe3dwidgets", func_002B2980__15cFE3DWNameEntryi);

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot26__15cFE3DWNameEntry);

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot12__15cFE3DWNameEntry);
#ifdef SKIP_ASM
void cFE3DWNameEntry::unknownSlot12()
{
    if (Unknown10) {
        unknownSlot8();
    }
    if (Unknown0A0) {
        if (Unknown11C) {
            Unknown11C->unknownSlot12();
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B2A08__15cFE3DWNameEntryP11cFE3DWidget);

INCLUDE_ASM("fe/fe3dwidgets", func_002B2A10__15cFE3DWNameEntryf);

INCLUDE_ASM("fe/fe3dwidgets", func_002B2A18__15cFE3DWNameEntry);

INCLUDE_ASM("fe/fe3dwidgets", func_002B2A20__15cFE3DWNameEntryi);

INCLUDE_ASM("fe/fe3dwidgets", func_002B2A28__15cFE3DWNameEntry);

INCLUDE_ASM("fe/fe3dwidgets", _$_15cFE3DWNameEntry);
#ifdef SKIP_ASM
cFE3DWNameEntry::~cFE3DWNameEntry()
{
    destroyListNode();
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B2A78);

INCLUDE_ASM("fe/fe3dwidgets", __tf15cFE3DWNameEntry);

INCLUDE_ASM("fe/fe3dwidgets", func_002B2CA8__13cFE3DWListBox);

INCLUDE_ASM("fe/fe3dwidgets", _$_13cFE3DWListBox);
#ifdef SKIP_ASM
cFE3DWListBox::~cFE3DWListBox()
{
    destroyListNode();
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B2D00);

INCLUDE_ASM("fe/fe3dwidgets", func_002B2EC0);

INCLUDE_ASM("fe/fe3dwidgets", __tf13cFE3DWListBox);

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot22__11cFE3DWEntry);
#ifdef SKIP_ASM
int cFE3DWEntry::unknownSlot22()
{
    return 1;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B30D8);

INCLUDE_ASM("fe/fe3dwidgets", func_002B3158__11cFE3DWEntry);
#ifdef SKIP_ASM
int cFE3DWEntry::func_002B3158()
{
    return (Unknown130 & 0xC) == 0;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B3168__11cFE3DWEntry);
#ifdef SKIP_ASM
int cFE3DWEntry::func_002B3168()
{
    return (Unknown130 >> 3) & 1;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B3178__11cFE3DWEntry);
#ifdef SKIP_ASM
int cFE3DWEntry::func_002B3178()
{
    return (Unknown130 >> 2) & 1;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B3188__11cFE3DWEntry);
#ifdef SKIP_ASM
int cFE3DWEntry::func_002B3188()
{
    return Unknown130 == 0;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B3198__11cFE3DWEntry);
#ifdef SKIP_ASM
int cFE3DWEntry::func_002B3198()
{
    return (Unknown130 & 3) == 0;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B31A8__11cFE3DWEntry);
#ifdef SKIP_ASM
int cFE3DWEntry::func_002B31A8()
{
    return (Unknown130 >> 1) & 1;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B31B8__11cFE3DWEntry);
#ifdef SKIP_ASM
int cFE3DWEntry::func_002B31B8()
{
    return Unknown130 & 1;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B31C8__11cFE3DWEntryi);
#ifdef SKIP_ASM
void cFE3DWEntry::func_002B31C8(int value)
{
    Unknown130 = value;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B31D0__11cFE3DWEntry);
#ifdef SKIP_ASM
int cFE3DWEntry::func_002B31D0()
{
    return Unknown130;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B31D8__11cFE3DWEntryRC8t4Vector);
#ifdef SKIP_ASM
void cFE3DWEntry::func_002B31D8(const t4Vector& value)
{
    Unknown140 = value;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B31E8__11cFE3DWEntry);
#ifdef SKIP_ASM
// 20%, see doc/problematic_functions.md
t4Vector cFE3DWEntry::func_002B31E8()
{
    return Unknown140;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B31F8__11cFE3DWEntry);
#ifdef SKIP_ASM
int cFE3DWEntry::func_002B31F8()
{
    return (Unknown11C & 0xC) == 0;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B3208__11cFE3DWEntry);
#ifdef SKIP_ASM
int cFE3DWEntry::func_002B3208()
{
    return (Unknown11C >> 3) & 1;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B3218__11cFE3DWEntry);
#ifdef SKIP_ASM
int cFE3DWEntry::func_002B3218()
{
    return (Unknown11C >> 2) & 1;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B3228__11cFE3DWEntry);
#ifdef SKIP_ASM
int cFE3DWEntry::func_002B3228()
{
    return Unknown11C == 0;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B3238__11cFE3DWEntry);
#ifdef SKIP_ASM
int cFE3DWEntry::func_002B3238()
{
    return (Unknown11C & 3) == 0;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B3248__11cFE3DWEntry);
#ifdef SKIP_ASM
int cFE3DWEntry::func_002B3248()
{
    return (Unknown11C >> 1) & 1;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B3258__11cFE3DWEntry);
#ifdef SKIP_ASM
int cFE3DWEntry::func_002B3258()
{
    return Unknown11C & 1;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B3268__11cFE3DWEntryi);
#ifdef SKIP_ASM
void cFE3DWEntry::func_002B3268(int value)
{
    Unknown11C = value;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B3270__11cFE3DWEntry);
#ifdef SKIP_ASM
int cFE3DWEntry::func_002B3270()
{
    return Unknown11C;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B3278__11cFE3DWEntryRC8t4Vector);
#ifdef SKIP_ASM
void cFE3DWEntry::func_002B3278(const t4Vector& value)
{
    Unknown120 = value;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B3288__11cFE3DWEntry);
#ifdef SKIP_ASM
// 20%, see doc/problematic_functions.md
t4Vector cFE3DWEntry::func_002B3288()
{
    return Unknown120;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B3298__11cFE3DWEntryf);
#ifdef SKIP_ASM
void cFE3DWEntry::func_002B3298(float value)
{
    Unknown118 = value;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B32A0__11cFE3DWEntry);
#ifdef SKIP_ASM
float cFE3DWEntry::func_002B32A0()
{
    return Unknown118;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B32A8__11cFE3DWEntryP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DWEntry::func_002B32A8(cFE3DWidget* value)
{
    if (Unknown114) {
        delete Unknown114;
    }
    Unknown114 = value;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B32F8__11cFE3DWEntry);
#ifdef SKIP_ASM
cFE3DWidget* cFE3DWEntry::func_002B32F8()
{
    return Unknown114;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B3300);

INCLUDE_ASM("fe/fe3dwidgets", func_002B3350__11cFE3DWEntry);
#ifdef SKIP_ASM
int cFE3DWEntry::func_002B3350()
{
    return Unknown110;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", _$_11cFE3DWEntry);

INCLUDE_ASM("fe/fe3dwidgets", func_002B33A0);

INCLUDE_ASM("fe/fe3dwidgets", func_002B35D0);

INCLUDE_ASM("fe/fe3dwidgets", __tf11cFE3DWEntry);

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot23__16cFE3DProgressBar);
#ifdef SKIP_ASM
int cFE3DProgressBar::unknownSlot23()
{
    return 1;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot39__16cFE3DProgressBar);
#ifdef SKIP_ASM
void cFE3DProgressBar::unknownSlot39()
{
    func_002AE3C0();
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B37E8__16cFE3DProgressBarff);
#ifdef SKIP_ASM
void cFE3DProgressBar::func_002B37E8(float x, float y)
{
    Unknown180 = x;
    Unknown184 = y;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B37F8__16cFE3DProgressBarff);
#ifdef SKIP_ASM
void cFE3DProgressBar::func_002B37F8(float x, float y)
{
    Unknown178 = x;
    Unknown17C = y;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B3808__16cFE3DProgressBari);
#ifdef SKIP_ASM
void cFE3DProgressBar::func_002B3808(int value)
{
    Unknown174 = value;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B3810__16cFE3DProgressBari);
#ifdef SKIP_ASM
void cFE3DProgressBar::func_002B3810(int value)
{
    Unknown170 = value;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B3818__16cFE3DProgressBari);
#ifdef SKIP_ASM
void cFE3DProgressBar::func_002B3818(int value)
{
    Unknown16C = value;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B3820__16cFE3DProgressBarf);
#ifdef SKIP_ASM
void cFE3DProgressBar::func_002B3820(float y)
{
    unknownSlot38(t4Vector(Unknown100.Vector.X, y, 0.0f, 0.0f));
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B3860__16cFE3DProgressBarf);
#ifdef SKIP_ASM
void cFE3DProgressBar::func_002B3860(float x)
{
    unknownSlot38(t4Vector(x, Unknown100.Vector.Y, 0.0f, 0.0f));
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B38A0__16cFE3DProgressBari);
#ifdef SKIP_ASM
void cFE3DProgressBar::func_002B38A0(int value)
{
    Unknown168 = value;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B38A8__16cFE3DProgressBarRC6tVec4F);
#ifdef SKIP_ASM
void cFE3DProgressBar::func_002B38A8(const tVec4F& value)
{
    Unknown140 = value;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B38D0__16cFE3DProgressBarRC6tVec4F);
#ifdef SKIP_ASM
void cFE3DProgressBar::func_002B38D0(const tVec4F& value)
{
    Unknown130 = value;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B38F8__16cFE3DProgressBarRC6tVec4F);
#ifdef SKIP_ASM
void cFE3DProgressBar::func_002B38F8(const tVec4F& value)
{
    Unknown120 = value;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B3920__16cFE3DProgressBarRC6tVec4F);
#ifdef SKIP_ASM
void cFE3DProgressBar::func_002B3920(const tVec4F& value)
{
    Unknown110 = value;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B3948__16cFE3DProgressBarf);
#ifdef SKIP_ASM
void cFE3DProgressBar::func_002B3948(float value)
{
    Unknown164 = value;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B3950__16cFE3DProgressBarf);
#ifdef SKIP_ASM
void cFE3DProgressBar::func_002B3950(float value)
{
    Unknown160 = value;
    func_002AE3C0();
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B3958__16cFE3DProgressBarf);
#ifdef SKIP_ASM
void cFE3DProgressBar::func_002B3958(float value)
{
    Unknown15C = value;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B3960__16cFE3DProgressBarf);
#ifdef SKIP_ASM
void cFE3DProgressBar::func_002B3960(float value)
{
    Unknown158 = value;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B3968__16cFE3DProgressBarf);
#ifdef SKIP_ASM
void cFE3DProgressBar::func_002B3968(float value)
{
    Unknown154 = value;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B3970__16cFE3DProgressBarf);
#ifdef SKIP_ASM
void cFE3DProgressBar::func_002B3970(float value)
{
    Unknown150 = value;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B3978__16cFE3DProgressBar);
#ifdef SKIP_ASM
int cFE3DProgressBar::func_002B3978()
{
    return Unknown174;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B3980__16cFE3DProgressBar);
#ifdef SKIP_ASM
int cFE3DProgressBar::func_002B3980()
{
    return Unknown170;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B3988__16cFE3DProgressBar);
#ifdef SKIP_ASM
int cFE3DProgressBar::func_002B3988()
{
    return Unknown16C;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B3990__16cFE3DProgressBar);
#ifdef SKIP_ASM
float cFE3DProgressBar::func_002B3990()
{
    return Unknown100.Vector.Y;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B3998__16cFE3DProgressBar);
#ifdef SKIP_ASM
float cFE3DProgressBar::func_002B3998()
{
    return Unknown100.Vector.X;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B39A0__16cFE3DProgressBar);
#ifdef SKIP_ASM
int cFE3DProgressBar::func_002B39A0()
{
    return Unknown168;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B39A8__16cFE3DProgressBar);
#ifdef SKIP_ASM
float cFE3DProgressBar::func_002B39A8()
{
    return Unknown164;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B39B0__16cFE3DProgressBar);
#ifdef SKIP_ASM
float cFE3DProgressBar::func_002B39B0()
{
    return Unknown160;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B39B8);

INCLUDE_ASM("fe/fe3dwidgets", func_002B3A20);

INCLUDE_ASM("fe/fe3dwidgets", func_002B3A68);

INCLUDE_ASM("fe/fe3dwidgets", func_002B3D10);

INCLUDE_ASM("fe/fe3dwidgets", func_002B3EC8__16cFE3DProgressBari);
#ifdef SKIP_ASM
void cFE3DProgressBar::func_002B3EC8(int value)
{
    Unknown18C = value;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B3ED0__16cFE3DProgressBar);
#ifdef SKIP_ASM
int cFE3DProgressBar::func_002B3ED0()
{
    return Unknown18C;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B3ED8__16cFE3DProgressBari);
#ifdef SKIP_ASM
void cFE3DProgressBar::func_002B3ED8(int value)
{
    Unknown188 = value;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B3EE0__16cFE3DProgressBar);
#ifdef SKIP_ASM
int cFE3DProgressBar::func_002B3EE0()
{
    return Unknown188;
}
#endif

INCLUDE_ASM("fe/fe3dwidgets", __tf16cFE3DProgressBar);

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot20__14cFE3DTiledIcon);

INCLUDE_ASM("fe/fe3dwidgets", func_002B3F40__14cFE3DTiledIconff);

INCLUDE_ASM("fe/fe3dwidgets", func_002B3F50__14cFE3DTiledIcon);

INCLUDE_ASM("fe/fe3dwidgets", func_002B3F58__14cFE3DTiledIcon);

INCLUDE_ASM("fe/fe3dwidgets", _$_14cFE3DTiledIcon);
#ifdef SKIP_ASM
cFE3DTiledIcon::~cFE3DTiledIcon() {}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B3F78);

INCLUDE_ASM("fe/fe3dwidgets", func_002B4190);

INCLUDE_ASM("fe/fe3dwidgets", __tf14cFE3DTiledIcon);

INCLUDE_ASM("fe/fe3dwidgets", unknownSlot19__9cFE3DIcon);

INCLUDE_ASM("fe/fe3dwidgets", func_002B43F0__9cFE3DIconi);

INCLUDE_ASM("fe/fe3dwidgets", func_002B43F8__9cFE3DIconi);

INCLUDE_ASM("fe/fe3dwidgets", func_002B4400__9cFE3DIcon);

INCLUDE_ASM("fe/fe3dwidgets", _$_9cFE3DIcon);
#ifdef SKIP_ASM
cFE3DIcon::~cFE3DIcon() {}
#endif

INCLUDE_ASM("fe/fe3dwidgets", func_002B4420);

INCLUDE_ASM("fe/fe3dwidgets", func_002B4620);

INCLUDE_ASM("fe/fe3dwidgets", __tf9cFE3DIcon);

INCLUDE_ASM("fe/fe3dwidgets", func_002B4828);

INCLUDE_ASM("fe/fe3dwidgets", func_002B4830);

INCLUDE_ASM("fe/fe3dwidgets", func_002B4858);

INCLUDE_ASM("fe/fe3dwidgets", func_002B48A8);

INCLUDE_ASM("fe/fe3dwidgets", func_002B48B0);

INCLUDE_ASM("fe/fe3dwidgets", __tf18cFE3DWColouredText);

INCLUDE_ASM("fe/fe3dwidgets", func_002B4940);

INCLUDE_ASM("fe/fe3dwidgets", func_002B4948);

INCLUDE_ASM("fe/fe3dwidgets", func_002B4960);

INCLUDE_ASM("fe/fe3dwidgets", func_002B4998);

INCLUDE_ASM("fe/fe3dwidgets", __tf28cFE3DWBufferedSingleLineText);

INCLUDE_ASM("fe/fe3dwidgets", func_002B4A28);

INCLUDE_ASM("fe/fe3dwidgets", func_002B4A30);

INCLUDE_ASM("fe/fe3dwidgets", func_002B4A38);

INCLUDE_ASM("fe/fe3dwidgets", func_002B4A40);

INCLUDE_ASM("fe/fe3dwidgets", func_002B4A48);

INCLUDE_ASM("fe/fe3dwidgets", func_002B4A50);

INCLUDE_ASM("fe/fe3dwidgets", func_002B4A80);

INCLUDE_ASM("fe/fe3dwidgets", func_002B4A88);

INCLUDE_ASM("fe/fe3dwidgets", func_002B4A90);

INCLUDE_ASM("fe/fe3dwidgets", func_002B4A98);

INCLUDE_ASM("fe/fe3dwidgets", func_002B4AA0);

INCLUDE_ASM("fe/fe3dwidgets", func_002B4AA8);

INCLUDE_ASM("fe/fe3dwidgets", func_002B4AB0);

INCLUDE_ASM("fe/fe3dwidgets", __tf20cFE3DWSingleLineText);

INCLUDE_ASM("fe/fe3dwidgets", func_002B4CB8);

INCLUDE_ASM("fe/fe3dwidgets", func_002B4CC0);

INCLUDE_ASM("fe/fe3dwidgets", func_002B4CC8);

INCLUDE_ASM("fe/fe3dwidgets", func_002B4CD8);

INCLUDE_ASM("fe/fe3dwidgets", func_002B4CE8);

INCLUDE_ASM("fe/fe3dwidgets", func_002B4D38);

INCLUDE_ASM("fe/fe3dwidgets", func_002B4D90);

INCLUDE_ASM("fe/fe3dwidgets", func_002B4DE0);

INCLUDE_ASM("fe/fe3dwidgets", func_002B4DE8);

INCLUDE_ASM("fe/fe3dwidgets", func_002B4DF0);

INCLUDE_ASM("fe/fe3dwidgets", func_002B4E60);

INCLUDE_ASM("fe/fe3dwidgets", func_002B4EA0);

INCLUDE_ASM("fe/fe3dwidgets", func_002B4EA8);

INCLUDE_ASM("fe/fe3dwidgets", func_002B4EB8);

INCLUDE_ASM("fe/fe3dwidgets", func_002B4EC0);

INCLUDE_ASM("fe/fe3dwidgets", func_002B4EC8);

INCLUDE_ASM("fe/fe3dwidgets", func_002B4ED0);
