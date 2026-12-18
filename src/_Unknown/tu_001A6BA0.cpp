#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "tu_001A6BA0.h"
#endif
#include "ai/ai.h"
#include "_Unknown/tu_001A6BA0.h"

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001A6BA0);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001A6C90);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001A6D38);

INCLUDE_ASM("_Unknown/tu_001A6BA0", __11cOverlayMani);

INCLUDE_ASM("_Unknown/tu_001A6BA0", _$_11cOverlayMan);
#ifdef SKIP_ASM
cOverlayMan::~cOverlayMan()
{
    for (int i = 0; i < 19; i++) {
        if (Items[i]) {
            Items[i]->func_001A7E70(-1);
            delete Items[i];
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001A7758__11cOverlayMan);
#ifdef SKIP_ASM
void cOverlayMan::func_001A7758()
{
    for (int i = 0; i < 19; i++) {
        Items[i]->func_001A7E70(-1);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001A77A8__11cOverlayMan);
#ifdef SKIP_ASM
bool cOverlayMan::func_001A77A8()
{
    for (int i = 0; i < 19; i++) {
        if (Items[i]->func_001C0108()) {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001A77F8__11cOverlayMan);
#ifdef SKIP_ASM
bool cOverlayMan::func_001A77F8()
{
    for (int i = 0; i < 19; i++) {
        if (Items[i]->func_001C00E8()) {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001A7848__11cOverlayManii);
#ifdef SKIP_ASM
void cOverlayMan::func_001A7848(int index, int arg)
{
    Items[index]->func_001A7DB8(arg);
}
#endif

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001A7860__11cOverlayManii);
#ifdef SKIP_ASM
void cOverlayMan::func_001A7860(int index, int arg)
{
    Items[index]->func_001A7E70(arg);
}
#endif

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001A7878__14cScreenOverlayi);
#ifdef SKIP_ASM
// 77.8%, see doc/problematic_functions.md
void cScreenOverlay::func_001A7878(int pad)
{
    D_003381E0 = D_00337C58->Pads->GetPad(pad);
    Flags = pad;
}
#endif

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_0017DF00__11cOverlayMan);

INCLUDE_ASM("_Unknown/tu_001A6BA0", update__11cOverlayMan);
#ifdef SKIP_ASM
void cOverlayMan::update()
{
    for (int i = 0; i < 19; i++) {
        if (Items[i]->Flags) {
            Items[i]->func_001A88F8();
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001A7B30__11cOverlayMan);
#ifdef SKIP_ASM
void cOverlayMan::func_001A7B30()
{
    for (int i = 0; i < 19; i++) {
        Items[i]->func_001C0190();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001A7B88__11cOverlayMan);
#ifdef SKIP_ASM
void cOverlayMan::func_001A7B88()
{
    for (int i = 0; i < 19; i++) {
        Items[i]->func_001C0180();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001A7BE0__11cOverlayMan);
#ifdef SKIP_ASM
int cOverlayMan::func_001A7BE0()
{
    return Items[9]->func_001C01E0();
}
#endif

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001A7C10__11cOverlayMan);
#ifdef SKIP_ASM
cScreenOverlay* cOverlayMan::func_001A7C10()
{
    return Items[7]->func_001C01C8();
}
#endif

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001A7C40__11cOverlayMan);
#ifdef SKIP_ASM
cScreenOverlay* cOverlayMan::func_001A7C40()
{
    return Items[5];
}
#endif

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001A7C48__11cOverlayMan);
#ifdef SKIP_ASM
cScreenOverlay* cOverlayMan::func_001A7C48()
{
    return Items[10];
}
#endif

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001A7C50__11cOverlayMan);
#ifdef SKIP_ASM
cScreenOverlay* cOverlayMan::func_001A7C50()
{
    return Items[14];
}
#endif

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001A7C58__11cOverlayMan);
#ifdef SKIP_ASM
int cOverlayMan::func_001A7C58()
{
    return Items[6]->func_001C01D8();
}
#endif

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001A7C88__11cOverlayMan);
#ifdef SKIP_ASM
int cOverlayMan::func_001A7C88()
{
    return Items[1]->func_001C01D0();
}
#endif

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001A7CB8__11cOverlayMan);
#ifdef SKIP_ASM
int cOverlayMan::func_001A7CB8()
{
    return Items[15]->func_001C01C0();
}
#endif

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001A7CE8__11cOverlayMan);
#ifdef SKIP_ASM
int cOverlayMan::func_001A7CE8()
{
    return Items[17]->func_001C01B8();
}
#endif

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001A7D18__11cOverlayMan);
#ifdef SKIP_ASM
int cOverlayMan::func_001A7D18()
{
    return Items[3]->func_001C01A8();
}
#endif

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001A7D48__11cOverlayMan);
#ifdef SKIP_ASM
int cOverlayMan::func_001A7D48()
{
    return Items[16]->func_001C01B0();
}
#endif

INCLUDE_ASM("_Unknown/tu_001A6BA0", __14cScreenOverlay);
#ifdef SKIP_ASM
cScreenOverlay::cScreenOverlay()
{
    Unknown04 = D_00337C58->Unknown60;
    Unknown00 = D_00337C58->Unknown728;
    Unknown08 = D_00337C58->Unknown5C;
    Flags = 0;
    Unknown18 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001A7DB8__14cScreenOverlayi);
#ifdef SKIP_ASM
// 64.5%, see doc/problematic_functions.md
void cScreenOverlay::func_001A7DB8(int arg)
{
    unsigned int bit = arg < 0 ? 0xFFFFFFFF : 1 << arg;

    if (func_001C0040()) {
        if (!(Flags & bit)) {
            func_001C0050(arg);
        }
    } else if (Flags == 0) {
        func_001C0050(arg);
    }
    Flags |= bit;
    Unknown18 = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001A7E70__14cScreenOverlayi);
#ifdef SKIP_ASM
// 94.2%, see doc/problematic_functions.md
void cScreenOverlay::func_001A7E70(int arg)
{
    unsigned int bit = arg < 0 ? 0xFFFFFFFF : 1 << arg;

    if (func_001C0040()) {
        if (Flags & bit) {
            func_001C0048(arg);
        }
        Flags &= ~bit;
    } else if (Flags != 0) {
        Flags &= ~bit;
        if (Flags == 0) {
            func_001C0048(arg);
        }
    }
    Unknown18 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001A7F40);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001A8110);

void func_001A82E0()
{
}

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001A82E8);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001A8628);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001A8638);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001A8648);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001A8658);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001A8668);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001A8678);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001A8688);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001A87A0);

void cScreenOverlay::func_001A88F8()
{
}

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001A8900);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001A89B0);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001A8AD8);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001A8B70);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001A8BD8);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001A8C50);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001A8E10);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001A8F28);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001A8FA0);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001A91C8);

void func_001A9920()
{
}

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001A9928);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001A9BB8);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001A9F80);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001AA090);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001AA268);

void func_001AA628()
{
}

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001AA630);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001AAC08);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001AACB0);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001AAE10);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001AAE88);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001AAEC0);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001AB028);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001AB148);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001AB1A0);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001AB9F8);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001ABC00);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001ABE70);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001AC080);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001AC130);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001AC410);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001AC580);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001AC678);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001AC7E0);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001ACE00);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001AD198);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001AD628);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001ADD28);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001C0050__17cCountdownOverlayi);
#ifdef SKIP_ASM
// 92.3%, see doc/problematic_functions.md
void cCountdownOverlay::func_001C0050(int arg)
{
    Unknown2C = 90;
    float time = D_00337C58->Unknown730->Unknown1C->Unknown08 * (1.0f / 60.0f);
    int count = -static_cast<int>(time);
    Unknown30 = count + 1;
    Unknown34 = 1.0f - time - count;
}
#endif

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001A88F8__17cCountdownOverlay);
#ifdef SKIP_ASM
// 84.4%, see doc/problematic_functions.md
void cCountdownOverlay::func_001A88F8()
{
    if (D_00337C58->Unknown730->Unknown38->func_001A77F8()) {
        return;
    }
    cAI* ai = D_00337C58->Unknown730->Unknown1C;
    if (ai->CurrentAIState == AIS_Countdown) {
        float time = ai->Unknown08 * (1.0f / 60.0f);
        int count = -static_cast<int>(time);
        Unknown30 = count + 1;
        Unknown34 = 1.0f - time - count;
    } else {
        Unknown2C--;
        if (Unknown2C < 0) {
            D_00337C58->Unknown730->Unknown38->func_001A7860(4, -1);
        } else {
            Unknown30 = 0;
            Unknown34 = 1.0f - Unknown2C / 90.0f;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001C0060__17cCountdownOverlay);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001A88F8__20cPopAsyncLoadOverlay);
#ifdef SKIP_ASM
void cPopAsyncLoadOverlay::func_001A88F8()
{
    Unknown2C++;
}
#endif

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001C0060__20cPopAsyncLoadOverlay);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001C0058__20cPopAsyncLoadOverlay);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001C0050__17cPopFinishOverlayi);
#ifdef SKIP_ASM
// 84.3%, see doc/problematic_functions.md
void cPopFinishOverlay::func_001C0050(int arg)
{
    if (arg < 0) {
        arg = 0;
    }
    Entries[arg].Unknown38 = 0;
    Entries[arg].Unknown04 = 8;
    Entries[arg].Unknown08 = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001C0048__17cPopFinishOverlayi);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001A88F8__17cPopFinishOverlay);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001C0060__17cPopFinishOverlay);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001C0058__17cPopFinishOverlay);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001C0060__17cBlackFadeOverlay);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001AF470);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001AF720);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001AF940);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001AF950);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001B0188);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001B07F8);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001B0998);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001B0BB8);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001B1278);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001B16F0);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001B1AA8);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001B1BA8);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001B1CF0);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001B2158);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001B2428);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001B32C0);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001B38F0);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001B3A00);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001B3E30);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001B3EC8);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001B3F50);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001B4120);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001B4240);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001B4250);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001B44C0);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001B4890);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001B4950);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001B4D98);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001B5878);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001B58C0);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001B5BF8);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001B5EF8);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001B6458);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001B6468);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001B65F0);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001B6AC0);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001B6B90);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001B6D60);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001B7068);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001B7078);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001B73E0);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001B7D98);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001B81B8);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001B8548);

void func_001B8560()
{
}

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001B8568);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001B8658);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001B8718);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001B8BB8);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001B8D08);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001B9530);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001B9968);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001B9B80);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BA0F0);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BA138);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BA170);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BA178);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BA1C0);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BA1F8);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BA200);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BA208);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BA2F0);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BA300);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BA330);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BA788);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BB670);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BB678);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BBB30);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BBF20);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BC6A0);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BC6A8);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BC8A0);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BCD28);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BD188);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BD190);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BD2B0);

void func_001BD308()
{
}

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BD310);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BD358);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BD3B8);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BD898);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BDA18);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BDA30);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BDA38);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BDA40);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BDC10);

INCLUDE_ASM("_Unknown/tu_001A6BA0", __tf23cSelectNextEventOverlay);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BDD88);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BDD90);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BDD98);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BDF68);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BE088);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BE0E0);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BE0E8);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BE2C8);

INCLUDE_ASM("_Unknown/tu_001A6BA0", __tf25cPointDistributionOverlay);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BE450);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BE468);

INCLUDE_ASM("_Unknown/tu_001A6BA0", __tf24cLessonControllerOverlay);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BE4F0);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BE508);

INCLUDE_ASM("_Unknown/tu_001A6BA0", __tf14cLessonOverlay);

INCLUDE_ASM("_Unknown/tu_001A6BA0", _$_17cBlackFadeOverlay);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BE5A8);

INCLUDE_ASM("_Unknown/tu_001A6BA0", __tf17cBlackFadeOverlay);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001C0050__20cPopAsyncLoadOverlayi);

INCLUDE_ASM("_Unknown/tu_001A6BA0", _$_20cPopAsyncLoadOverlay);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BE650);

INCLUDE_ASM("_Unknown/tu_001A6BA0", __tf20cPopAsyncLoadOverlay);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001C0040__17cPopFinishOverlay);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001C01C8__17cPopFinishOverlay);

INCLUDE_ASM("_Unknown/tu_001A6BA0", _$_17cPopFinishOverlay);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BE700);

INCLUDE_ASM("_Unknown/tu_001A6BA0", __tf17cPopFinishOverlay);

INCLUDE_ASM("_Unknown/tu_001A6BA0", _$_17cCountdownOverlay);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BE7A0);

INCLUDE_ASM("_Unknown/tu_001A6BA0", __tf17cCountdownOverlay);

void func_001BE828()
{
}

void func_001BE830()
{
}

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BE838);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BE840);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BE848);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BE850);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BE858);

INCLUDE_ASM("_Unknown/tu_001A6BA0", __tf17cPauseMenuOverlay);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BEAB8);

INCLUDE_ASM("_Unknown/tu_001A6BA0", __tf16cUnlockedOverlay);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BECD0);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BECD8);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BEEA8);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BEF00);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BEF08);

INCLUDE_ASM("_Unknown/tu_001A6BA0", __tf16cNextRaceOverlay);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BF130);

INCLUDE_ASM("_Unknown/tu_001A6BA0", __tf21cHiScoreRecordOverlay);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BF348);

INCLUDE_ASM("_Unknown/tu_001A6BA0", __tf20cViewHiScoresOverlay);

void func_001BF558()
{
}

void func_001BF560()
{
}

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BF568);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BF570);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BF578);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BF580);

INCLUDE_ASM("_Unknown/tu_001A6BA0", __tf19cRaceResultsOverlay);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BF918);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BF980);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BF9D8);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BFA08);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BFA30);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BFA50);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BFA70);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BFA90);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BFAB0);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BFAC8);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BFAE0);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BFAF8);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BFB10);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BFB20);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BFB30);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BFB40);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BFB50);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BFB68);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BFB80);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BFBB0);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BFBE0);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BFBF8);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BFC10);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BFC40);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BFC70);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BFD70);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BFDC8);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BFDE8);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BFDF8);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BFE00);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BFF08);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BFF68);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BFF78);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001BFFC8);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001C0018__C14cScreenOverlay);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001C0020);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001C0040__14cScreenOverlay);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001C0048__14cScreenOverlayi);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001C0050__14cScreenOverlayi);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001C0058__14cScreenOverlay);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001C0060__14cScreenOverlay);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001C0068);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001C00D8__C14cScreenOverlay);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001C00E8__C14cScreenOverlay);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001C0108__C14cScreenOverlay);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001C0128__14cScreenOverlayii);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001C0138__14cScreenOverlayP10cPadDevice);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001C0148__14cScreenOverlay);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001C0180__14cScreenOverlay);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001C0190__14cScreenOverlay);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001C01A0__14cScreenOverlay);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001C01A8__14cScreenOverlay);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001C01B0__14cScreenOverlay);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001C01B8__14cScreenOverlay);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001C01C0__14cScreenOverlay);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001C01C8__14cScreenOverlay);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001C01D0__14cScreenOverlay);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001C01D8__14cScreenOverlay);

INCLUDE_ASM("_Unknown/tu_001A6BA0", func_001C01E0__14cScreenOverlay);

INCLUDE_ASM("_Unknown/tu_001A6BA0", _$_14cScreenOverlay);
