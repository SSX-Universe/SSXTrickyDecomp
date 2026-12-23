// Descriptive file name (the real one isn't known).
#include "common.h"
#include "main/gamedata.h"
#include "realmem.h"
#include "ai/ai.h"
#include "bx/appman.h"
#include "sound/bxaudio.h"
#include "ui/overlayman_callees.h"
#include "string.h"
#include "bx/bxutil.h"
#include "ssort.h"
#include <stdio.h>

#ifdef SKIP_ASM
// Named by its allocation tag "Aggression Manager" (0x379D40, in func_001617A0).
class cAggressionManager {
public:
    void func_00167208();
    int func_00167DA0(int index, int rider);
    void func_00167EA0(int count, tAIUnknownEntry* entries, tAIUnknownTableSlot* slots);

    /* 0x000 */ char Unknown000[0x900];
};
extern cAggressionManager* D_003352B4;

// Descriptive name: the locale text with this id.
static inline const unsigned short* getText(int id)
{
    return func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), id);
}
#endif

INCLUDE_ASM("main/gamedata", func_001617A0__15tAIUnknownTable);
#ifdef SKIP_ASM
void tAIUnknownTable::func_001617A0()
{
    if (!D_003352B4) {
        D_003352B4 = new ("Aggression Manager", 0) cAggressionManager;
        D_003352B4->func_00167208();
    }
    func_00161B40();
    func_00166A58();
    Unknown325C = 0;
    Unknown3260 = 1;
}
#endif

INCLUDE_ASM("main/gamedata", func_00161838__15tAIUnknownTable);
#ifdef SKIP_ASM
void tAIUnknownTable::func_00161838()
{
    Unknown320C.func_0016BCA0();
}
#endif

INCLUDE_ASM("main/gamedata", func_00161840__15tAIUnknownTable);
#ifdef SKIP_ASM
void tAIUnknownTable::func_00161840()
{
    Unknown320C.func_0016BCA8();
    for (int i = 0; i < 4; i++) {
        func_00165400(func_00166580(i));
    }
}
#endif

INCLUDE_ASM("main/gamedata", func_001618A0__15tAIUnknownTable);
#ifdef SKIP_ASM
int tAIUnknownTable::func_001618A0()
{
    return Unknown320C.func_0016BBD0();
}
#endif

INCLUDE_ASM("main/gamedata", func_001618C0__15tAIUnknownTable);
#ifdef SKIP_ASM
int tAIUnknownTable::func_001618C0()
{
    return Unknown320C.func_0016BC30();
}
#endif

INCLUDE_ASM("main/gamedata", func_001618E0__15tAIUnknownTable);
#ifdef SKIP_ASM
int tAIUnknownTable::func_001618E0()
{
    return Unknown320C.func_0016BC40();
}
#endif

INCLUDE_ASM("main/gamedata", func_00161900__15tAIUnknownTablei);
#ifdef SKIP_ASM
int tAIUnknownTable::func_00161900(int index)
{
    return func_00166580(index) >= 0;
}
#endif

INCLUDE_ASM("main/gamedata", func_00161928__15tAIUnknownTable);
#ifdef SKIP_ASM
// Copies the sound system's volumes and speaker mode into the options; whether anything has changed since the save.
int tAIUnknownTable::func_00161928()
{
    if (D_00343050) {
        float volume = D_00343050->GetCurrSetVolume(0);
        if (volume != Options.Unknown1650) {
            Options.Unknown1650 = volume;
            Unknown3258 = 1;
        }
        volume = D_00343050->GetCurrSetVolume(1);
        if (volume != Options.Unknown1654) {
            Options.Unknown1654 = volume;
            Unknown3258 = 1;
        }
        volume = D_00343050->GetCurrSetVolume(2);
        if (volume != Options.Unknown1658) {
            Options.Unknown1658 = volume;
            Unknown3258 = 1;
        }
        volume = D_00343050->Unknown383C;
        if (volume != Options.Unknown165C) {
            Options.Unknown165C = volume;
            Unknown3258 = 1;
        }
        volume = D_00343050->GetCurrSetVolume(3);
        if (volume != Options.Unknown1660) {
            Options.Unknown1660 = volume;
            Unknown3258 = 1;
        }
        volume = D_00343050->GetCurrSetVolume(4);
        if (volume != Options.Unknown1664) {
            Options.Unknown1664 = volume;
            Unknown3258 = 1;
        }
        int mode = D_00343050->func_0021E688();
        if (mode != Options.Unknown166C) {
            Options.Unknown166C = mode;
            Unknown3258 = 1;
        }
    }
    return Unknown3258;
}
#endif

INCLUDE_ASM("main/gamedata", func_00161A98__15tAIUnknownTable);
#ifdef SKIP_ASM
void tAIUnknownTable::func_00161A98()
{
    if (D_00343050 == 0) {
        Unknown3258 = 0;
    } else {
        D_00343050->SetCurrVolume(0, Options.Unknown1650);
        D_00343050->SetCurrVolume(1, Options.Unknown1654);
        D_00343050->SetCurrVolume(2, Options.Unknown1658);
        D_00343050->SetCurrVolume(3, Options.Unknown1660);
        D_00343050->SetCurrVolume(4, Options.Unknown1664);
        D_00343050->func_00212210(Options.Unknown165C);
        D_00343050->func_00212270(Options.Unknown166C);
        Unknown3258 = 0;
    }
    func_00166A58();
}
#endif

INCLUDE_ASM("main/gamedata", func_00161B40__15tAIUnknownTable);

INCLUDE_ASM("main/gamedata", func_00163358__15tAIUnknownTable);
#ifdef SKIP_ASM
void tAIUnknownTable::func_00163358()
{
    for (int i = 0; i < 4; i++) {
        switch (D_00337C58->Unknown58) {
        case 0:
        case 1:
        case 4:
            sprintf(Options.PlayerNames[i], "PLAYER%d", i + 1);
            break;
        case 3:
            sprintf(Options.PlayerNames[i], "JOUEUR%d", i + 1);
            break;
        case 2:
            sprintf(Options.PlayerNames[i], "SPIELER%d", i + 1);
            break;
        }
    }
}
#endif

INCLUDE_ASM("main/gamedata", func_00163468__15tAIUnknownTableii);
#ifdef SKIP_ASM
tAIUnknownCoursePart* tAIUnknownTable::func_00163468(int which, int index)
{
    if (which == 0) {
        return &Options.Unknown16BC[index].A;
    }
    if (which == 1) {
        return &Options.Unknown16BC[index].B;
    }
    if (which == 2) {
        return &Options.Unknown16BC[index].C;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/gamedata", func_001634C0__15tAIUnknownTablei);
#ifdef SKIP_ASM
const unsigned short* tAIUnknownTable::func_001634C0(int n)
{
    if (n == 0) {
        return getText(0x17);
    }
    if (n == 1) {
        return getText(0x18);
    }
    if (n == 2) {
        return getText(0x19);
    }
    if (n == 3) {
        return getText(0x1A);
    }
    if (n == 4) {
        return getText(0x1B);
    }
    if (n == 5) {
        return getText(0x1C);
    }
    if (n == 6) {
        return getText(0x1D);
    }
    if (n == 7) {
        return getText(0x1E);
    }
    if (n == 8) {
        return getText(0x1F);
    }
    if (n == 9) {
        return getText(0x20);
    }
    return 0;
}
#endif

INCLUDE_ASM("main/gamedata", func_001635B0__15tAIUnknownTable);
#ifdef SKIP_ASM
unsigned short tAIUnknownTable::func_001635B0()
{
    return static_cast<unsigned short>(Roster.Unknown330);
}
#endif

INCLUDE_ASM("main/gamedata", func_001635B8__15tAIUnknownTableiii);
#ifdef SKIP_ASM
// 95.1%, see doc/problematic_functions.md
void tAIUnknownTable::func_001635B8(int slot, int id, int rider)
{
    if (slot < 0) {
        slot = 0;
        while (slot < 4 && Slots[slot].Id >= 0) {
            slot++;
        }
    }
    if (func_001664E8(id) != rider) {
        Slots[slot].Unknown1C = Options.Records[rider];
    } else {
        Slots[slot].Unknown1C = Slots[slot].Unknown30;
    }
    if (id >= 0) {
        Slots[slot].Id = id;
    }
    Slots[slot].Unknown04 = Options.Unknown1684[id];
    Slots[slot].Unknown18 = &Options.Unknown00F8[rider];
    Slots[slot].Unknown14 = reinterpret_cast<tAIUnknownSlotInfo*>(&Slots[slot].Unknown1C);
    Slots[slot].Name = Options.PlayerNames[slot];
    Slots[slot].Unknown10 = 0;
    Unknown320C.func_0016BBA0(&Slots[slot]);
    func_00166A58();
}
#endif

INCLUDE_ASM("main/gamedata", func_001637D0__15tAIUnknownTablei);
#ifdef SKIP_ASM
void tAIUnknownTable::func_001637D0(int index)
{
    Slots[index].Id = -1;
    Slots[index].Unknown14 = 0;
    Slots[index].Unknown18 = 0;
}
#endif

INCLUDE_ASM("main/gamedata", func_001637F8__15tAIUnknownTable);
#ifdef SKIP_ASM
// Copies each rider's record from the slot of the first player using it back into the saved records.
void tAIUnknownTable::func_001637F8()
{
    int players[12];
    tAIUnknownRecord14* records[12];
    int i;
    for (i = 0; i < 12; i++) {
        players[i] = 4;
        records[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        if (Slots[i].Id >= 0) {
            int rider = Slots[i].Unknown14->Unknown00;
            if (Slots[i].Id < players[rider]) {
                players[rider] = Slots[i].Id;
                records[rider] = &Slots[i].Unknown1C;
            }
        }
    }
    for (i = 0; i < 12; i++) {
        if (players[i] != 4) {
            if (func_002CE04C(&Options.Records[i], sizeof(tAIUnknownRecord14))
                != func_002CE04C(records[i], sizeof(tAIUnknownRecord14))) {
                Options.Records[i] = *records[i];
                Unknown3258 = 1;
            }
        }
    }
}
#endif

INCLUDE_ASM("main/gamedata", func_00163980__15tAIUnknownTable);
#ifdef SKIP_ASM
void tAIUnknownTable::func_00163980()
{
    if (Roster.Unknown31C == 10) {
        Roster.Unknown320 = 6;
    }
    func_00165558();
    int i;
    for (i = 0; i < Roster.Count; i++) {
        Roster.Entries[i].Index = i;
    }
    for (; i < 6; i++) {
        Roster.Entries[i].Index = -1;
    }
    func_001637F8();
    for (i = 0; i < 4; i++) {
        Slots[i].Unknown08 = Slots[i].Id;
        Slots[i].Unknown30 = Slots[i].Unknown1C;
    }
    Roster.Unknown328 = BXrand();
    Roster.Unknown324 = BXrand();
}
#endif

INCLUDE_ASM("main/gamedata", func_00163AA8__15tAIUnknownTable);
#ifdef SKIP_ASM
void tAIUnknownTable::func_00163AA8()
{
    func_00163980();
}
#endif

INCLUDE_ASM("main/gamedata", func_00163AB0__15tAIUnknownTable);
#ifdef SKIP_ASM
void tAIUnknownTable::func_00163AB0()
{
    if (Roster.Unknown320 == 4 || Roster.Unknown320 == 5) {
        Unknown3260 = Unknown320C.func_0016C3B0();
    } else {
        if (Roster.Unknown320 == 6) {
            Roster.Unknown320 = 4;
        }
        Unknown3260 = 2;
    }
    func_00166A58();
}
#endif

INCLUDE_ASM("main/gamedata", func_00163B10__18tAIUnknownSlotInfoi);
#ifdef SKIP_ASM
int tAIUnknownSlotInfo::func_00163B10(int bit)
{
    if (D_003352A0) {
        return 1;
    }
    return (Unknown0C >> bit) & 1;
}
#endif

INCLUDE_ASM("main/gamedata", func_00163B38__15tAIUnknownTablei);
#ifdef SKIP_ASM
int tAIUnknownTable::func_00163B38(int bit)
{
    int masks[10] = {0x400, 0x400, 0x4C0, 0x480, 0x4C0, 0x4C0, 0x1FF, 0x4C0, 0x400, 0};
    return (masks[Roster.Unknown320] >> bit) & 1;
}
#endif

INCLUDE_ASM("main/gamedata", func_00163BB8__15tAIUnknownTableii);
#ifdef SKIP_ASM
int tAIUnknownTable::func_00163BB8(int mode, int index)
{
    int masks[10] = {0xFFFFFBFF, 0xFFFFFBFF, 0xFFFFFB3F, 0xFFFFFB7F, 0xFFFFFB3F,
                     0xFFFFFB3F, 0xFFFFFE00, 0xFFFFFB3F, 0xFFFFFBFF, 0xFFFFFFFF};
    if (D_003352A0) {
        return (masks[mode] >> index) & 1;
    }
    if (mode - 4 < 3U) {
        if (index == 10) {
            return 1;
        }
        if (Slots[0].Id < 0) {
            return 0;
        }
        if (mode == 4) {
            return Slots[0].Unknown18->Unknown24[index].C;
        }
        return Slots[0].Unknown18->Unknown24[index].D;
    }
    return (Options.Unknown0000 & (1 << index) & masks[mode]) != 0;
}
#endif

INCLUDE_ASM("main/gamedata", func_00163CC0__15tAIUnknownTablei);
#ifdef SKIP_ASM
int tAIUnknownTable::func_00163CC0(int which)
{
    if (D_003352A0) {
        return 1;
    }
    if (which - 4 < 2U) {
        if (Slots[0].Id < 0) {
            return 0;
        }
        if (which == 4) {
            return Slots[0].Unknown18->Unknown24[Roster.Unknown31C].C;
        }
        return Slots[0].Unknown18->Unknown24[Roster.Unknown31C].D;
    }
    return 1;
}
#endif

INCLUDE_ASM("main/gamedata", func_00163D30__15tAIUnknownTableii);
#ifdef SKIP_ASM
int tAIUnknownTable::func_00163D30(int id, int bit)
{
    if (D_003352A0) {
        return 1;
    }
    return (Slots[func_00166550(id)].Unknown18->Unknown58 >> bit) & 1;
}
#endif

INCLUDE_ASM("main/gamedata", func_00163D98__15tAIUnknownTableii);
#ifdef SKIP_ASM
int tAIUnknownTable::func_00163D98(int id, int bit)
{
    if (D_003352A0) {
        return 1;
    }
    return (Slots[func_00166550(id)].Unknown18->Unknown5C >> bit) & 1;
}
#endif

INCLUDE_ASM("main/gamedata", func_00163E00__15tAIUnknownTable);
#ifdef SKIP_ASM
int tAIUnknownTable::func_00163E00()
{
    int mode = Roster.Unknown320;
    return mode != 6 && mode != 4 && mode != 5;
}
#endif

INCLUDE_ASM("main/gamedata", func_00163E28__15tAIUnknownTableii);
#ifdef SKIP_ASM
int tAIUnknownTable::func_00163E28(int mode, int index)
{
    if (Slots[0].Id < 0) {
        return 3;
    }
    if (mode == 4) {
        return Slots[0].Unknown18->Unknown24[index].B;
    }
    if (mode != 5) {
        return 3;
    }
    return Slots[0].Unknown18->Unknown24[index].A;
}
#endif

INCLUDE_ASM("main/gamedata", func_00163E70__15tAIUnknownTablei);
#ifdef SKIP_ASM
void tAIUnknownTable::func_00163E70(int id)
{
    int index = func_00166550(id);
    func_00166600(Slots[index].Unknown14->Unknown00);
    Slots[index].Unknown1C = Options.Records[Slots[index].Unknown14->Unknown00];
    func_00166A58();
}
#endif

INCLUDE_ASM("main/gamedata", func_00163F08__18tAIUnknownSlotInfo);
#ifdef SKIP_ASM
int tAIUnknownSlotInfo::func_00163F08()
{
    return Unknown04;
}
#endif

INCLUDE_ASM("main/gamedata", func_00163F10__15tAIUnknownTablePCc);
#ifdef SKIP_ASM
void tAIUnknownTable::func_00163F10(const char* name)
{
    libc__strcpy_newlib_(Unknown3714, name);
}
#endif

INCLUDE_ASM("main/gamedata", func_00163F18__15tAIUnknownTablei);
#ifdef SKIP_ASM
int* tAIUnknownTable::func_00163F18(int id)
{
    return &Slots[func_00166550(id)].Unknown18->Unknown14;
}
#endif

INCLUDE_ASM("main/gamedata", func_00163F50__15tAIUnknownTablei);
#ifdef SKIP_ASM
int* tAIUnknownTable::func_00163F50(int id)
{
    return &Slots[func_00166550(id)].Unknown10;
}
#endif

INCLUDE_ASM("main/gamedata", func_00163F88__15tAIUnknownTablei);
#ifdef SKIP_ASM
int tAIUnknownTable::func_00163F88(int id)
{
    unsigned int bits = Slots[func_00166550(id)].Unknown10;
    int count = 0;
    while (bits) {
        count += bits & 1;
        bits >>= 1;
    }
    return count;
}
#endif

INCLUDE_ASM("main/gamedata", func_00163FE8__15tAIUnknownTablei);
#ifdef SKIP_ASM
tAIUnknownSlotExtra* tAIUnknownTable::func_00163FE8(int id)
{
    return Slots[func_00166550(id)].Unknown18;
}
#endif

INCLUDE_ASM("main/gamedata", func_00164020__18tAIUnknownSlotInfoi);
#ifdef SKIP_ASM
int tAIUnknownSlotInfo::func_00164020(int count)
{
    return func_00164178(count) == func_00164108(count);
}
#endif

INCLUDE_ASM("main/gamedata", func_00164060__18tAIUnknownSlotInfo);
#ifdef SKIP_ASM
int tAIUnknownSlotInfo::func_00164060()
{
    int i = 0;
    while (func_00164020(i)) {
        i++;
    }
    return i;
}
#endif

INCLUDE_ASM("main/gamedata", func_001640A8__Fi);
#ifdef SKIP_ASM
// 58.5%, see doc/problematic_functions.md
int func_001640A8(int count)
{
    if (count < 5) {
        return 0;
    }
    if (count < 10) {
        return 1;
    }
    if (count < 15) {
        return 2;
    }
    if (count < 20) {
        return 3;
    }
    return count > 24 ? 5 : 4;
}
#endif

INCLUDE_ASM("main/gamedata", func_00164108__Fi);
#ifdef SKIP_ASM
int func_00164108(int count)
{
    return 5;
}
#endif

INCLUDE_ASM("main/gamedata", func_00164110__Fi);
#ifdef SKIP_ASM
int func_00164110(int count)
{
    switch (count) {
    case 0:
        return 0;
    case 1:
        return 5;
    case 2:
        return 10;
    case 3:
        return 15;
    case 4:
        return 20;
    case 5:
        return 25;
    case 6:
        return 30;
    default:
        return 0;
    }
}
#endif

INCLUDE_ASM("main/gamedata", func_00164178__18tAIUnknownSlotInfoi);
#ifdef SKIP_ASM
int tAIUnknownSlotInfo::func_00164178(int count)
{
    int n = 0;
    for (int i = 0; i < func_00164108(count); i++) {
        if (func_00164258(i + func_00164110(count))) {
            n++;
        }
    }
    return n;
}
#endif

INCLUDE_ASM("main/gamedata", func_001641F8__18tAIUnknownSlotInfo);
#ifdef SKIP_ASM
int tAIUnknownSlotInfo::func_001641F8()
{
    int i = 0;
    do {
        if (!func_00164258(i)) {
            return i;
        }
        i++;
    } while (i < 30);
    return -1;
}
#endif

INCLUDE_ASM("main/gamedata", func_00164258__18tAIUnknownSlotInfoi);
#ifdef SKIP_ASM
// 82.5%, see doc/problematic_functions.md
int tAIUnknownSlotInfo::func_00164258(int bit)
{
    int result = 1;
    if (!((Unknown08 >> bit) & 1)) {
        result = (Unknown04 >> bit) & 1;
    }
    return result;
}
#endif

INCLUDE_ASM("main/gamedata", func_00164288__15tAIUnknownTable);
#ifdef SKIP_ASM
int tAIUnknownTable::func_00164288()
{
    int n = 0;
    for (int i = 0; i < 4; i++) {
        int slot = func_00166550(i);
        if (slot >= 0) {
            if (Slots[slot].Unknown14) {
                n++;
            }
        }
    }
    return n;
}
#endif

INCLUDE_ASM("main/gamedata", func_00164318__15tAIUnknownTablei);
#ifdef SKIP_ASM
char* tAIUnknownTable::func_00164318(int index)
{
    return &Slots[index].Id;
}
#endif

INCLUDE_ASM("main/gamedata", func_00164330__15tAIUnknownTablei);
#ifdef SKIP_ASM
int tAIUnknownTable::func_00164330(int id)
{
    return Slots[func_00166550(id)].Unknown14->Unknown00;
}
#endif

INCLUDE_ASM("main/gamedata", func_00164368__15tAIUnknownTablei);
#ifdef SKIP_ASM
int tAIUnknownTable::func_00164368(int id)
{
    return AvailablePoints[func_00166550(id)];
}
#endif

INCLUDE_ASM("main/gamedata", func_00164398__15tAIUnknownTableii);
#ifdef SKIP_ASM
// 95.9%, see doc/problematic_functions.md
int tAIUnknownTable::func_00164398(int id, int stat)
{
    int index = func_00166550(id);
    if (AvailablePoints[index] > 0 && CurrentStats[index][stat] < MaxStats[index][stat]) {
        AvailablePoints[index]--;
        CurrentStats[index][stat]++;
        Slots[index].Unknown18->Stats[stat]++;
        int rider = Slots[index].Unknown14->Unknown00;
        Slots[index].Unknown18->ScaledPoints =
            static_cast<int>((static_cast<float>(AvailablePoints[index]) / Unknown3840[index]) * PointScale[index]);
        Slots[index].Unknown18->ScaledStats[stat] =
            static_cast<int>((static_cast<float>(CurrentStats[index][stat]) / MaxStats[index][stat]) *
                  D_00331EA8[rider].StatScale[stat]);
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/gamedata", func_001644E8__15tAIUnknownTableii);
#ifdef SKIP_ASM
// 96.1%, see doc/problematic_functions.md
int tAIUnknownTable::func_001644E8(int id, int stat)
{
    int index = func_00166550(id);
    if (CurrentStats[index][stat] > MinStats[index][stat]) {
        AvailablePoints[index]++;
        CurrentStats[index][stat]--;
        Slots[index].Unknown18->Stats[stat]--;
        int rider = Slots[index].Unknown14->Unknown00;
        Slots[index].Unknown18->ScaledPoints =
            static_cast<int>((static_cast<float>(AvailablePoints[index]) / Unknown3840[index]) * PointScale[index]);
        Slots[index].Unknown18->ScaledStats[stat] =
            static_cast<int>((static_cast<float>(CurrentStats[index][stat]) / MaxStats[index][stat]) *
                  D_00331EA8[rider].StatScale[stat]);
        return 1;
    }
    return 0;
}
#endif

void func_00164630()
{
}

INCLUDE_ASM("main/gamedata", func_00164638__15tAIUnknownTableiP10tRiderStat);
#ifdef SKIP_ASM
void tAIUnknownTable::func_00164638(int id, tRiderStat* stats)
{
    int index = func_00166550(id);
    tAIUnknownSlotInfo* info = Slots[index].Unknown14;
    func_00165468(&Slots[index], &D_00332148[info->Unknown00][info->Unknown10], stats);
}
#endif

INCLUDE_ASM("main/gamedata", func_001646B0__15tAIUnknownTableiiP10tRiderStat);
#ifdef SKIP_ASM
void tAIUnknownTable::func_001646B0(int id, int board, tRiderStat* stats)
{
    int index = func_00166550(id);
    func_00165468(&Slots[index], &D_00332148[Slots[index].Unknown14->Unknown00][board], stats);
}
#endif

INCLUDE_ASM("main/gamedata", func_00164730__15tAIUnknownTablei);
#ifdef SKIP_ASM
int tAIUnknownTable::func_00164730(int id)
{
    tAIUnknownSlotExtra* extra = Slots[func_00166550(id)].Unknown18;
    int total = extra->Unknown04 + extra->Unknown08;
    if (total >= 240) {
        return 0x17;
    }
    if (total >= 200) {
        return 0x18;
    }
    if (total >= 160) {
        return 0x19;
    }
    if (total >= 120) {
        return 0x1A;
    }
    if (total >= 90) {
        return 0x1B;
    }
    if (total >= 60) {
        return 0x1C;
    }
    if (total >= 35) {
        return 0x1D;
    }
    if (total >= 20) {
        return 0x1E;
    }
    if (total >= 5) {
        return 0x1F;
    }
    if (total >= 0) {
        return 0x20;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/gamedata", func_00164808__15tAIUnknownTablei);
#ifdef SKIP_ASM
const unsigned short* tAIUnknownTable::func_00164808(int id)
{
    cUnknownTextTable* table = static_cast<cUnknownTextTable*>(D_00337C58->Unknown50);
    return func_002C5160(table, func_00164730(id));
}
#endif

INCLUDE_ASM("main/gamedata", func_00164840__15tAIUnknownTablei);
#ifdef SKIP_ASM
int tAIUnknownTable::func_00164840(int id)
{
    tAIUnknownSlotExtra* extra = Slots[func_00166550(id)].Unknown18;
    int total = extra->Unknown04 + extra->Unknown08;
    if (total >= 240) {
        return 0;
    }
    if (total >= 200) {
        return 1;
    }
    if (total >= 160) {
        return 2;
    }
    if (total >= 120) {
        return 3;
    }
    if (total >= 90) {
        return 4;
    }
    if (total >= 60) {
        return 5;
    }
    if (total >= 35) {
        return 6;
    }
    if (total >= 20) {
        return 7;
    }
    if (total >= 5) {
        return 8;
    }
    if (total >= 0) {
        return 9;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/gamedata", func_00164918__15tAIUnknownTablei);
#ifdef SKIP_ASM
char* tAIUnknownTable::func_00164918(int id)
{
    return Slots[func_00166550(id)].Name;
}
#endif

INCLUDE_ASM("main/gamedata", func_00164950__15tAIUnknownTableii);
#ifdef SKIP_ASM
void tAIUnknownTable::func_00164950(int index, int id)
{
    Slots[index].Id = id;
}
#endif

INCLUDE_ASM("main/gamedata", func_00164968__15tAIUnknownTableiPCc);
#ifdef SKIP_ASM
// 92.9%, see doc/problematic_functions.md
char* tAIUnknownTable::func_00164968(int id, const char* name)
{
    int slot = func_00166550(id);
    char* dest = Slots[slot].Name;
    const char* c;
    for (c = name; *c; c++) {
        if (*c != ' ') {
            break;
        }
    }
    if (*c == 0) {
        return dest;
    }
    while (*name) {
        if (*dest != *name) {
            Unknown3258 = 1;
        }
        *dest = *name;
        name++;
        dest++;
    }
    *dest = 0;
    for (int i = 0; i < Roster.Count; i++) {
        if (Roster.Entries[i].Unknown65 == id) {
            libc__strcpy_newlib_(Roster.Entries[i].Name, Slots[slot].Name);
            break;
        }
    }
    return Slots[slot].Name;
}
#endif

INCLUDE_ASM("main/gamedata", func_00164AC8__15tAIUnknownTablei);
#ifdef SKIP_ASM
int tAIUnknownTable::func_00164AC8(int id)
{
    tAIUnknownSlotInfo* info = Slots[func_00166550(id)].Unknown14;
    return func_0016B1D0(info->Unknown00, info->Unknown10);
}
#endif

INCLUDE_ASM("main/gamedata", func_00164B10__15tAIUnknownTableii);
#ifdef SKIP_ASM
int tAIUnknownTable::func_00164B10(int id, int value)
{
    return func_0016B1D0(Slots[func_00166550(id)].Unknown14->Unknown00, value);
}
#endif

INCLUDE_ASM("main/gamedata", func_00164B60__15tAIUnknownTablei);
#ifdef SKIP_ASM
int tAIUnknownTable::func_00164B60(int id)
{
    tAIUnknownSlotInfo* info = Slots[func_00166550(id)].Unknown14;
    return func_0016B1F8(info->Unknown00, info->Unknown0C);
}
#endif

INCLUDE_ASM("main/gamedata", func_00164BA8__15tAIUnknownTableii);
#ifdef SKIP_ASM
int tAIUnknownTable::func_00164BA8(int id, int value)
{
    return func_0016B1F8(Slots[func_00166550(id)].Unknown14->Unknown00, value);
}
#endif

INCLUDE_ASM("main/gamedata", func_00164BF8__15tAIUnknownTablei);
#ifdef SKIP_ASM
int tAIUnknownTable::func_00164BF8(int id)
{
    tAIUnknownSlotInfo* info = Slots[func_00166550(id)].Unknown14;
    return func_0016B220(info->Unknown00, info->Unknown0C);
}
#endif

INCLUDE_ASM("main/gamedata", func_00164C40__15tAIUnknownTableii);
#ifdef SKIP_ASM
int tAIUnknownTable::func_00164C40(int id, int value)
{
    return func_0016B220(Slots[func_00166550(id)].Unknown14->Unknown00, value);
}
#endif

INCLUDE_ASM("main/gamedata", func_00164C90__15tAIUnknownTablei);
#ifdef SKIP_ASM
int tAIUnknownTable::func_00164C90(int id)
{
    tAIUnknownSlotInfo* info = Slots[func_00166550(id)].Unknown14;
    return func_0016B248(info->Unknown00, info->Unknown0C);
}
#endif

INCLUDE_ASM("main/gamedata", func_00164CD8__15tAIUnknownTableii);
#ifdef SKIP_ASM
int tAIUnknownTable::func_00164CD8(int id, int value)
{
    return func_0016B248(Slots[func_00166550(id)].Unknown14->Unknown00, value);
}
#endif

INCLUDE_ASM("main/gamedata", func_00164D28__15tAIUnknownTablei);
#ifdef SKIP_ASM
int tAIUnknownTable::func_00164D28(int id)
{
    tAIUnknownSlotInfo* info = Slots[func_00166550(id)].Unknown14;
    return func_0016B270(info->Unknown00, info->Unknown0C);
}
#endif

INCLUDE_ASM("main/gamedata", func_00164D70__15tAIUnknownTableii);
#ifdef SKIP_ASM
int tAIUnknownTable::func_00164D70(int id, int value)
{
    return func_0016B270(Slots[func_00166550(id)].Unknown14->Unknown00, value);
}
#endif

INCLUDE_ASM("main/gamedata", func_00164DC0__15tAIUnknownTablei);
#ifdef SKIP_ASM
int tAIUnknownTable::func_00164DC0(int id)
{
    return Slots[func_00166550(id)].Unknown14->Unknown0C;
}
#endif

INCLUDE_ASM("main/gamedata", func_00164DF8__15tAIUnknownTableii);
#ifdef SKIP_ASM
void tAIUnknownTable::func_00164DF8(int id, int value)
{
    Slots[func_00166550(id)].Unknown14->Unknown0C = value;
}
#endif

INCLUDE_ASM("main/gamedata", func_00164E40__15tAIUnknownTablei);
#ifdef SKIP_ASM
int tAIUnknownTable::func_00164E40(int id)
{
    return Slots[func_00166550(id)].Unknown14->Unknown10;
}
#endif

INCLUDE_ASM("main/gamedata", func_00164E78__15tAIUnknownTableii);
#ifdef SKIP_ASM
void tAIUnknownTable::func_00164E78(int id, int value)
{
    Slots[func_00166550(id)].Unknown14->Unknown10 = value;
}
#endif

INCLUDE_ASM("main/gamedata", func_00164EC0__15tAIUnknownTablei);
#ifdef SKIP_ASM
int tAIUnknownTable::func_00164EC0(int id)
{
    return Slots[func_00166550(id)].Unknown14->Unknown08;
}
#endif

INCLUDE_ASM("main/gamedata", func_00164EF8__15tAIUnknownTableii);
#ifdef SKIP_ASM
void tAIUnknownTable::func_00164EF8(int id, int value)
{
    Slots[func_00166550(id)].Unknown14->Unknown08 = value;
}
#endif

INCLUDE_ASM("main/gamedata", func_00164F40__15tAIUnknownTablei);
#ifdef SKIP_ASM
int tAIUnknownTable::func_00164F40(int id)
{
    return Slots[func_00166550(id)].Unknown14->Unknown04;
}
#endif

INCLUDE_ASM("main/gamedata", func_00164F78__15tAIUnknownTableii);
#ifdef SKIP_ASM
void tAIUnknownTable::func_00164F78(int id, int value)
{
    Slots[func_00166550(id)].Unknown14->Unknown04 = value;
}
#endif

INCLUDE_ASM("main/gamedata", func_00164FC0__15tAIUnknownTable);
#ifdef SKIP_ASM
// 93.7%, see doc/problematic_functions.md
// Descriptive member names. A course record that a rider of the race has beaten (unnamed); the list ends with a
// negative rider. Size 0x10.
struct tAIUnknown32ECA0 {
    /* 0x0 */ int Rider;
    /* 0x4 */ int Kind; // which of the course's three lists it is in
    /* 0x8 */ tAIUnknownCoursePart* Part;
    /* 0xC */ tAIUnknownCourseEntry* Entry;
};
extern tAIUnknown32ECA0 D_0032ECA0[5];

// Puts an entry in the list where its value belongs; 0 when it isn't good enough.
tAIUnknownCourseEntry* func_00166968(tAIUnknownCoursePart* part, int value, const tAIUnknownCourseEntry* entry);

// Ends a race: enters the riders of the players in the course's record lists.
void tAIUnknownTable::func_00164FC0()
{
    int i;
    if (Roster.Unknown320 == 3 || Roster.Unknown320 == 5) {
        for (i = 0; i < Roster.Count; i++) {
            cBoarder* rider = D_00337C58->Unknown730->func_001814A8(i);
            if (Roster.Entries[i].Unknown65 >= 0 && rider->Unknown418 <= 0) {
                func_00165400(Roster.Entries[i].Unknown65);
            }
        }
    }
    Unknown320C.func_0016BCB0();
    func_00166A58();
    for (i = 0; i < 4; i++) {
        if (Slots[i].Unknown10) {
            Unknown3258 = 1;
        }
        Slots[i].Unknown10 = 0;
    }
    for (i = 0; i < 5; i++) {
        D_0032ECA0[i].Rider = -1;
    }
    int count = 0;
    tAIUnknownCourseEntry entry;
    tAIUnknownRecord150* record = &Options.Unknown16BC[Roster.Unknown31C];
    switch (Roster.Unknown320) {
    case 3:
    case 5:
        for (i = 0; i < Roster.Count; i++) {
            int index = Unknown3264.Unknown00[i];
            tAIUnknownEntry* rider = &Roster.Entries[index];
            if (rider->Unknown65 >= 0) {
                int slot = func_00166550(rider->Unknown65);
                libc__strcpy_newlib_(entry.Unknown00, func_00164918(rider->Unknown65));
                entry.Unknown0C = Slots[slot].Unknown14->Unknown00;
                tAIUnknownCourseEntry* added =
                    func_00166968(&record->B, Unknown3264.Unknown30[index].Unknown7C, &entry);
                if (added) {
                    D_0032ECA0[count].Rider = rider->Unknown65;
                    D_0032ECA0[count].Kind = 1;
                    D_0032ECA0[count].Part = &record->B;
                    D_0032ECA0[count].Entry = added;
                    count++;
                }
            }
        }
        break;
    case 2:
    case 4:
        for (i = 0; i < Roster.Count; i++) {
            int index = Unknown3264.Unknown00[i];
            tAIUnknownEntry* rider = &Roster.Entries[index];
            if (rider->Unknown65 >= 0) {
                int slot = func_00166550(rider->Unknown65);
                libc__strcpy_newlib_(entry.Unknown00, func_00164918(rider->Unknown65));
                entry.Unknown0C = Slots[slot].Unknown14->Unknown00;
                tAIUnknownCourseEntry* added = func_00166968(&record->A, Unknown3264.Unknown18[index], &entry);
                if (added) {
                    D_0032ECA0[count].Rider = rider->Unknown65;
                    D_0032ECA0[count].Kind = 0;
                    D_0032ECA0[count].Part = &record->A;
                    D_0032ECA0[count].Entry = added;
                    count++;
                }
            }
        }
        break;
    case 7: {
        int index = Unknown3264.Unknown00[0];
        tAIUnknownEntry* rider = &Roster.Entries[index];
        int slot = func_00166550(rider->Unknown65);
        libc__strcpy_newlib_(entry.Unknown00, func_00164918(rider->Unknown65));
        entry.Unknown0C = Slots[slot].Unknown14->Unknown00;
        tAIUnknownCourseEntry* added = func_00166968(&record->C, Unknown3264.Unknown18[index], &entry);
        if (added) {
            D_0032ECA0[count].Rider = rider->Unknown65;
            D_0032ECA0[count].Kind = 2;
            D_0032ECA0[count].Part = &record->C;
            D_0032ECA0[count].Entry = added;
            count++;
        }
        break;
    }
    }
    if (count > 0) {
        Unknown3258 = 1;
    }
}
#endif

INCLUDE_ASM("main/gamedata", func_00165400__15tAIUnknownTablei);
#ifdef SKIP_ASM
void tAIUnknownTable::func_00165400(int id)
{
    if (id < 0) {
        return;
    }
    int i = func_00166550(id);
    if (Slots[i].Id < 0) {
        return;
    }
    Slots[i].Unknown18->Unknown1C &= ~Slots[i].Unknown10;
    Slots[i].Unknown10 = 0;
}
#endif

INCLUDE_ASM("main/gamedata", func_00165468__15tAIUnknownTableP19tAIUnknownTableSlotP10tBoardInfoP10tRiderStat);
#ifdef SKIP_ASM
// 90.1%, see doc/problematic_functions.md
void tAIUnknownTable::func_00165468(tAIUnknownTableSlot* slot, tBoardInfo* board, tRiderStat* stats)
{
    int index = func_00166550(slot->Id);
    tAIUnknownSlotExtra* extra = slot->Unknown18;
    int* base = MaxStats[index];
    for (int i = 0; i < 4; i++) {
        int bonus = static_cast<int>(board->Bonuses[i] * 0.1f);
        stats[i].Unknown00 = MinStats[index][i];
        stats[i].Unknown04 = extra->Stats[i];
        stats[i].BoardBonus = bonus;
        stats[i].Total = base[i] + stats[i].BoardBonus;
        if (D_003352AC) {
            stats[i].Unknown04 = base[i];
        }
    }
}
#endif

INCLUDE_ASM("main/gamedata", func_00165558__15tAIUnknownTable);
#ifdef SKIP_ASM
void tAIUnknownTable::func_00165558()
{
    MEM_fill(&Unknown3264, 0, sizeof(Unknown3264));
    switch (Roster.Unknown320) {
    case 4:
    case 5:
        Unknown320C.func_0016BC50();
        break;
    case 2:
        func_00165CF0();
        break;
    case 7:
        func_00166450();
        break;
    case 6:
        func_00165778();
        break;
    case 8:
        func_00165A40();
        break;
    case 9:
        func_00165B98();
        break;
    case 0:
        Roster.Count = 6;
        func_00165CF0();
        break;
    case 3:
        func_001664B0();
        break;
    default:
        func_001664B0();
        break;
    }
}
#endif

INCLUDE_ASM("main/gamedata", func_00165660__15tAIUnknownTableP16tAIUnknown331EA8P18tAIUnknownRecord14);
#ifdef SKIP_ASM
void tAIUnknownTable::func_00165660(tAIUnknown331EA8* src, tAIUnknownRecord14* out)
{
    out->Unknown00 = src->Unknown00;
    out->Unknown04 = src->Unknown28;
    out->Unknown08 = src->Unknown30;
    out->Unknown10 = static_cast<tEntryValue>(0);
    out->Unknown0C = static_cast<tEntryValue>(0);
}
#endif

INCLUDE_ASM("main/gamedata", func_00165688__15tAIUnknownTable);
#ifdef SKIP_ASM
// 93.3%, see doc/problematic_functions.md
void tAIUnknownTable::func_00165688()
{
    Roster.Unknown330 = 3;
    for (int i = 0; i < 4; i++) {
        if (Slots[i].Id >= 0) {
            Slots[i].Unknown04 = Options.Unknown1684[Slots[i].Id];
            func_0016A9D8(&Slots[i], &Roster.Entries[0]);
            Roster.Count = 1;
            break;
        }
    }
    D_003352B4->func_00167EA0(Roster.Count, Roster.Entries, Slots);
    D_0032ECF0.func_00168720(Roster.Entries[0].Unknown38, Roster.Unknown31C, Roster.Unknown320, 3);
    D_0032ECF0.func_00168B88(&Roster);
}
#endif

INCLUDE_ASM("main/gamedata", func_00165778__15tAIUnknownTable);
#ifdef SKIP_ASM
// As func_00165688, but the rider starts with middling stats and none of his unlocked record.
void tAIUnknownTable::func_00165778()
{
    Roster.Unknown330 = 3;
    for (int i = 0; i < 4; i++) {
        if (Slots[i].Id >= 0) {
            Slots[i].Unknown04 = Options.Unknown1684[Slots[i].Id];
            int saved = Slots[i].Unknown14->Unknown10;
            Slots[i].Unknown14->Unknown10 = 0;
            tAIUnknownSlotExtra extra = *Slots[i].Unknown18;
            Slots[i].Unknown18->ScaledStats[0] = 45;
            Slots[i].Unknown18->ScaledStats[1] = 45;
            Slots[i].Unknown18->ScaledStats[2] = 45;
            Slots[i].Unknown18->ScaledStats[3] = 45;
            func_0016A9D8(&Slots[i], &Roster.Entries[0]);
            Slots[i].Unknown14->Unknown10 = saved;
            *Slots[i].Unknown18 = extra;
            break;
        }
    }
    Roster.Count = 1;
    D_003352B4->func_00167EA0(Roster.Count, Roster.Entries, Slots);
    D_0032ECF0.func_00168720(Roster.Entries[0].Unknown38, Roster.Unknown31C, Roster.Unknown320, 3);
    D_0032ECF0.func_00168B88(&Roster);
}
#endif

INCLUDE_ASM("main/gamedata", func_00165A40__15tAIUnknownTable);
#ifdef SKIP_ASM
// Fills the roster with six riders in random order.
void tAIUnknownTable::func_00165A40()
{
    int riders[12];
    int keys[12];
    int i;
    Roster.Unknown330 = 3;
    Roster.Count = 6;
    for (i = 0; i < 12; i++) {
        riders[i] = i;
        keys[i] = BXrand();
    }
    SORT_shell(12, keys, riders);
    for (i = 0; i < Roster.Count; i++) {
        func_0016AE68(&D_00331EA8[riders[i]], 0, &Roster.Entries[i]);
    }
    D_003352B4->func_00167EA0(Roster.Count, Roster.Entries, Slots);
    D_0032ECF0.func_00168720(Roster.Entries[0].Unknown38, Roster.Unknown31C, Roster.Unknown320, 3);
    D_0032ECF0.func_00168B88(&Roster);
}
#endif

INCLUDE_ASM("main/gamedata", func_00165B98__15tAIUnknownTable);
#ifdef SKIP_ASM
// The same with as many riders as the options ask for.
void tAIUnknownTable::func_00165B98()
{
    int riders[12];
    int keys[12];
    int i;
    Roster.Unknown330 = 3;
    Roster.Count = Options.Unknown16B0;
    for (i = 0; i < 12; i++) {
        riders[i] = i;
        keys[i] = BXrand();
    }
    SORT_shell(12, keys, riders);
    for (i = 0; i < Roster.Count; i++) {
        func_0016AE68(&D_00331EA8[riders[i]], 0, &Roster.Entries[i]);
    }
    D_003352B4->func_00167EA0(Roster.Count, Roster.Entries, Slots);
    D_0032ECF0.func_00168720(Roster.Entries[0].Unknown38, Roster.Unknown31C, Roster.Unknown320, 3);
    D_0032ECF0.func_00168B88(&Roster);
}
#endif

INCLUDE_ASM("main/gamedata", func_00165CF0__15tAIUnknownTable);
#ifdef SKIP_ASM
// 96.2%, see doc/problematic_functions.md
// Fills the roster for a race: the players' riders, then their rivals, then others at random, in a random order.
void tAIUnknownTable::func_00165CF0()
{
    int riders[6];
    int slots[6];
    tAIUnknownSlotExtra* extra = 0;
    int used = 0;
    int count = 0;
    Roster.Unknown330 = 3;
    for (int i = 0; i < 6; i++) {
        riders[i] = 12;
        slots[i] = -1;
    }
    for (int i = 0; i < 4 && count != Roster.Count; i++) {
        if (Slots[i].Id >= 0) {
            slots[count] = i;
            int rider = Slots[i].Unknown14->Unknown00;
            riders[count] = rider;
            used |= 1 << rider;
            extra = Slots[i].Unknown18;
            count++;
        }
    }
    if (riders[0] == 12) {
        riders[0] = BXrand() % 12;
        used |= 1 << riders[0];
        count++;
    }
    D_0032ECF0.func_00168720(riders[0], Roster.Unknown31C, Roster.Unknown320, 3);
    int* rivals = D_0032ECF0.func_00168B80();
    for (int i = 0; i < 5 && count != Roster.Count; i++) {
        if (rivals[i] != 12 && !((used >> rivals[i]) & 1)) {
            riders[count] = rivals[i];
            used |= 1 << riders[count];
            count++;
        }
    }
    if (count < Roster.Count) {
        int weights[12];
        for (int i = 0; i < 12; i++) {
            if ((used >> i) & 1) {
                weights[i] = -1;
            } else {
                weights[i] = BXrand() % 10000;
            }
        }
        while (count < Roster.Count) {
            int most = -1;
            int rider = 12;
            for (int i = 0; i < 12; i++) {
                if (weights[i] > most) {
                    most = weights[i];
                    rider = i;
                }
            }
            weights[rider] = -1;
            riders[count] = rider;
            count++;
        }
    }
    if (Roster.Count >= 2) {
        int first = riders[0];
        int rider;
        int slot;
        for (int i = 0; i < Roster.Count; i++) {
            int j = BXrand() % Roster.Count;
            {
                rider = riders[j];
                slot = slots[j];
                int otherSlot = slots[i];
                int otherRider = riders[i];
                slots[j] = otherSlot;
                riders[j] = otherRider;
                slots[i] = slot;
                riders[i] = rider;
            }
        }
        int place = 0;
        while (place < Roster.Count && riders[place] != first) {
            place++;
        }
        if (Roster.Unknown31C == 11 && (place == 2 || place == 3)) {
            {
                rider = riders[1];
                slot = slots[1];
                int otherSlot = slots[place];
                int otherRider = riders[place];
                slots[1] = otherSlot;
                riders[1] = otherRider;
                slots[place] = slot;
                riders[place] = rider;
            }
            place = 1;
        }
        if (rivals[0] != 12) {
            int other = -1;
            for (int i = 0; i < Roster.Count && other == -1; i++) {
                if (riders[i] == rivals[0]) {
                    other = i;
                }
            }
            if (other >= 0) {
                if (place == 0) {
                    if (other == 1) {
                        other = 0;
                    }
                    {
                        rider = riders[0];
                        slot = slots[0];
                        int otherSlot = slots[1];
                        int otherRider = riders[1];
                        slots[0] = otherSlot;
                        riders[0] = otherRider;
                        slots[1] = slot;
                        riders[1] = rider;
                    }
                    place = 1;
                }
                {
                    rider = riders[place - 1];
                    slot = slots[place - 1];
                    int otherSlot = slots[other];
                    int otherRider = riders[other];
                    slots[place - 1] = otherSlot;
                    riders[place - 1] = otherRider;
                    slots[other] = slot;
                    riders[other] = rider;
                }
            }
        }
        if (rivals[1] != 12) {
            int other = -1;
            for (int i = 0; i < Roster.Count && other == -1; i++) {
                if (riders[i] == rivals[1]) {
                    other = i;
                }
            }
            if (other >= 0) {
                if (place == Roster.Count - 1) {
                    if (other == Roster.Count - 2) {
                        other = place;
                    }
                    {
                        rider = riders[place];
                        slot = slots[place];
                        int otherSlot = slots[Roster.Count - 2];
                        int otherRider = riders[Roster.Count - 2];
                        slots[place] = otherSlot;
                        riders[place] = otherRider;
                        slots[Roster.Count - 2] = slot;
                        riders[Roster.Count - 2] = rider;
                    }
                    place = Roster.Count - 2;
                }
                {
                    rider = riders[place + 1];
                    slot = slots[place + 1];
                    int otherSlot = slots[other];
                    int otherRider = riders[other];
                    slots[place + 1] = otherSlot;
                    riders[place + 1] = otherRider;
                    slots[other] = slot;
                    riders[other] = rider;
                }
            }
        }
    }
    for (int i = 0; i < Roster.Count; i++) {
        int slot = slots[i];
        int rider = riders[i];
        if (slot < 0) {
            if (extra) {
                func_0016AE68(&D_00331EA8[rider], &extra->Values[rider], &Roster.Entries[i]);
            } else {
                func_0016AE68(&D_00331EA8[rider], 0, &Roster.Entries[i]);
            }
        } else {
            int outfit = Slots[slot].Unknown14->Unknown0C;
            // An outfit that another player's same rider wears is changed, and the new one is checked again.
            int j = 0;
            while (j < 4) {
                if (j != slot && Slots[j].Id >= 0 && Slots[j].Unknown14->Unknown00 == rider &&
                    Slots[j].Unknown14->Unknown0C == Slots[slot].Unknown14->Unknown0C) {
                    Slots[slot].Unknown14->Unknown0C = (Slots[j].Unknown14->Unknown0C + 1) % 7;
                } else {
                    j++;
                }
            }
            Slots[slot].Unknown04 = Options.Unknown1684[Slots[slot].Id];
            func_0016A9D8(&Slots[slot], &Roster.Entries[i]);
            Slots[slot].Unknown14->Unknown0C = outfit;
        }
    }
    D_0032ECF0.func_00168B88(&Roster);
    D_003352B4->func_00167EA0(Roster.Count, Roster.Entries, Slots);
}
#endif

INCLUDE_ASM("main/gamedata", func_00166450__15tAIUnknownTable);
#ifdef SKIP_ASM
void tAIUnknownTable::func_00166450()
{
    func_001664B0();
    int count = Roster.Count;
    int i = 0;
    if (count > 0) {
        do {
            Roster.Entries[i].Unknown70 = 1.0f;
            i++;
        } while (i < count);
    }
}
#endif

INCLUDE_ASM("main/gamedata", func_001664B0__15tAIUnknownTable);
#ifdef SKIP_ASM
void tAIUnknownTable::func_001664B0()
{
    Roster.Count = 0;
    for (int i = 0; i < 4; i++) {
        if (Slots[i].Id >= 0) {
            Roster.Count++;
        }
    }
    func_00165CF0();
}
#endif

INCLUDE_ASM("main/gamedata", func_001664E8__15tAIUnknownTablei);
#ifdef SKIP_ASM
int tAIUnknownTable::func_001664E8(int id)
{
    if (id < 0) {
        return 12;
    }
    int i = func_00166550(id);
    if (Slots[i].Unknown08 != id) {
        return -1;
    }
    return Slots[i].Unknown30.Unknown00;
}
#endif

INCLUDE_ASM("main/gamedata", func_00166550__15tAIUnknownTablei);
#ifdef SKIP_ASM
int tAIUnknownTable::func_00166550(int id)
{
    for (int i = 0; i < 4; i++) {
        if (Slots[i].Id == id) {
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("main/gamedata", func_00166580__15tAIUnknownTablei);
#ifdef SKIP_ASM
char tAIUnknownTable::func_00166580(int index)
{
    return Slots[index].Id;
}
#endif

INCLUDE_ASM("main/gamedata", func_00166598__15tAIUnknownTablei);
#ifdef SKIP_ASM
int tAIUnknownTable::func_00166598(int index)
{
    int id = func_00166580(index);
    for (int i = 0; i < Roster.Count; i++) {
        if (Roster.Entries[i].Unknown65 == id) {
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("main/gamedata", func_00166600__15tAIUnknownTablei);
#ifdef SKIP_ASM
// 76.7%, see doc/problematic_functions.md
// Gives a rider's saved record its starting values.
void tAIUnknownTable::func_00166600(int index)
{
    int i;
    func_00165660(&D_00331EA8[index], &Options.Records[index]);
    tAIUnknownSlotExtra* extra = &Options.Unknown00F8[index];
    for (i = 0; i < 13; i++) {
        extra->Unknown24[i].C = 0;
        extra->Unknown24[i].D = 0;
        extra->Unknown24[i].B = 3;
        extra->Unknown24[i].A = 3;
    }
    extra->Unknown24[0].D = 1;
    extra->Unknown24[0].C = 1;
    extra->Unknown04 = 0;
    extra->Unknown08 = 0;
    extra->ScaledPoints = 0;
    extra->Unknown58 = 0;
    extra->Unknown5C = 0;
    for (i = 0; i < 12; i++) {
        if (D_00332148[index][i].Unknown0C == 0) {
            extra->Unknown58 |= 1 << i;
        }
    }
    extra->Unknown5C = 1;
    func_0016B298(extra->ScaledStats, D_00331EA8[index].Unknown0C);
    for (i = 0; i < 4; i++) {
        extra->Stats[i] = static_cast<int>(extra->ScaledStats[i] * 0.4f + 0.5f);
    }
    for (i = 0; i < 12; i++) {
        extra->Values[i].Unknown00 = 0;
        extra->Values[i].Unknown04 = D_003352B4->func_00167DA0(i, index);
    }
    Unknown3258 = 1;
}
#endif

INCLUDE_ASM("main/gamedata", func_00166800__15tAIUnknownTable);
#ifdef SKIP_ASM
void tAIUnknownTable::func_00166800()
{
    Unknown3700 = 0x80000;
    Unknown36FC = REAL__MEM_alloc("Replay load", 0x80000, 0x10);
}
#endif
