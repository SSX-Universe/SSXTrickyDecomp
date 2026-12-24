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
#include "_Unknown/tu_00167208.h"
extern tRiderId kFrontEndRiderOrder[12]; // the riders in the order of the front end

// Descriptive name: the locale text with this id.
static inline const unsigned short* getText(int id)
{
    return LOCALE_getstr(static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50), id);
}
#endif

INCLUDE_RODATA("main/gamedata", D_00379D20);

INCLUDE_ASM("main/gamedata", init__15tAIUnknownTable);
#ifdef SKIP_ASM
void tAIUnknownTable::init()
{
    if (!gpAggressionManager) {
        gpAggressionManager = new ("Aggression Manager", 0) cAggressionManager;
        gpAggressionManager->initRelations();
    }
    resetOptions();
    setupStatPoints();
    Unknown325C = 0;
    Unknown3260 = 1;
}
#endif

INCLUDE_ASM("main/gamedata", resetRivalRace__15tAIUnknownTable);
#ifdef SKIP_ASM
void tAIUnknownTable::resetRivalRace()
{
    Unknown320C.resetRivalRace();
}
#endif

INCLUDE_ASM("main/gamedata", func_00161840__15tAIUnknownTable);
#ifdef SKIP_ASM
void tAIUnknownTable::func_00161840()
{
    Unknown320C.func_0016BCA8();
    for (int i = 0; i < 4; i++) {
        clearNew(getSlotId(i));
    }
}
#endif

INCLUDE_ASM("main/gamedata", isLastCourse__15tAIUnknownTable);
#ifdef SKIP_ASM
int tAIUnknownTable::isLastCourse()
{
    return Unknown320C.isLastCourse();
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

INCLUDE_ASM("main/gamedata", isSlotUsed__15tAIUnknownTablei);
#ifdef SKIP_ASM
int tAIUnknownTable::isSlotUsed(int index)
{
    return getSlotId(index) >= 0;
}
#endif

INCLUDE_ASM("main/gamedata", takeSoundOptions__15tAIUnknownTable);
#ifdef SKIP_ASM
// Copies the sound system's volumes and speaker mode into the options; whether anything has changed since the save.
int tAIUnknownTable::takeSoundOptions()
{
    if (gpBXAudio) {
        float volume = gpBXAudio->GetCurrSetVolume(0);
        if (volume != Options.Unknown1650) {
            Options.Unknown1650 = volume;
            Unknown3258 = 1;
        }
        volume = gpBXAudio->GetCurrSetVolume(1);
        if (volume != Options.Unknown1654) {
            Options.Unknown1654 = volume;
            Unknown3258 = 1;
        }
        volume = gpBXAudio->GetCurrSetVolume(2);
        if (volume != Options.Unknown1658) {
            Options.Unknown1658 = volume;
            Unknown3258 = 1;
        }
        volume = gpBXAudio->Unknown383C;
        if (volume != Options.Unknown165C) {
            Options.Unknown165C = volume;
            Unknown3258 = 1;
        }
        volume = gpBXAudio->GetCurrSetVolume(3);
        if (volume != Options.Unknown1660) {
            Options.Unknown1660 = volume;
            Unknown3258 = 1;
        }
        volume = gpBXAudio->GetCurrSetVolume(4);
        if (volume != Options.Unknown1664) {
            Options.Unknown1664 = volume;
            Unknown3258 = 1;
        }
        int mode = gpBXAudio->func_0021E690();
        if (mode != Options.Unknown166C) {
            Options.Unknown166C = mode;
            Unknown3258 = 1;
        }
    }
    return Unknown3258;
}
#endif

INCLUDE_ASM("main/gamedata", applyOptions__15tAIUnknownTable);
#ifdef SKIP_ASM
void tAIUnknownTable::applyOptions()
{
    if (gpBXAudio == 0) {
        Unknown3258 = 0;
    } else {
        gpBXAudio->SetCurrVolume(0, Options.Unknown1650);
        gpBXAudio->SetCurrVolume(1, Options.Unknown1654);
        gpBXAudio->SetCurrVolume(2, Options.Unknown1658);
        gpBXAudio->SetCurrVolume(3, Options.Unknown1660);
        gpBXAudio->SetCurrVolume(4, Options.Unknown1664);
        gpBXAudio->func_00212210(Options.Unknown165C);
        gpBXAudio->func_00212270(Options.Unknown166C);
        Unknown3258 = 0;
    }
    setupStatPoints();
}
#endif

INCLUDE_RODATA("main/gamedata", D_00379D58);

INCLUDE_ASM("main/gamedata", resetOptions__15tAIUnknownTable);
#ifdef SKIP_ASM
// Gives everything that is saved its starting values.
void tAIUnknownTable::resetOptions()
{
    MEM_fill(&Options, 0, sizeof(Options));
    Options.Unknown1668 = 2;
    Options.Unknown1670 = 1;
    Options.Unknown1674 = 1;
    Options.Unknown1678 = 1;
    Options.Unknown16B4 = 1;
    Options.Unknown169C = 1;
    Options.Unknown16A0[0] = 1;
    Options.Unknown16A0[1] = 1;
    Options.Unknown16AC = 0.5f;
    Options.Unknown16B0 = 6;
    Options.Unknown16B8 = 5;
    Options.Unknown167C = 0;
    Options.Unknown1680 = 0;
    Options.Unknown1694 = 0;
    Options.Unknown1698 = 0;
    Options.Unknown16A8 = 0;
    for (int i = 0; i < 4; i++) {
        Options.Unknown1684[i] = 0;
    }
    resetPlayerNames();
    for (int i = 0; i < 4; i++) {
        Slots[i].Id = -1;
        Slots[i].Unknown08 = -1;
        Slots[i].Unknown14 = 0;
        Slots[i].Unknown18 = 0;
        Slots[i].Unknown04 = 0;
        Slots[i].Name = 0;
    }
    for (int i = 0; i < 12; i++) {
        resetProgress(i);
    }
    for (int i = 0; i < 13; i++) {
        Options.Unknown16BC[i].A.init(0, 1, 5);
        Options.Unknown16BC[i].B.init(1, 0, 5);
        Options.Unknown16BC[i].C.init(0, 1, 1);
    }
    Options.Unknown16BC[0].A.Entries[0].Unknown10 = 22500;
    Options.Unknown16BC[0].B.Entries[0].Unknown10 = 150000;
    Options.Unknown16BC[0].C.Entries[0].Unknown10 = 24000;
    strcpy(Options.Unknown16BC[0].A.Entries[0].Unknown00, "SOZ");
    strcpy(Options.Unknown16BC[0].B.Entries[0].Unknown00, "SOZ");
    strcpy(Options.Unknown16BC[0].C.Entries[0].Unknown00, "SOZ");
    Options.Unknown16BC[0].A.Entries[1].Unknown10 = 24000;
    Options.Unknown16BC[0].B.Entries[1].Unknown10 = 125000;
    Options.Unknown16BC[0].C.Entries[1].Unknown10 = 24000;
    strcpy(Options.Unknown16BC[0].A.Entries[1].Unknown00, "PONCH");
    strcpy(Options.Unknown16BC[0].B.Entries[1].Unknown00, "PONCH");
    strcpy(Options.Unknown16BC[0].C.Entries[1].Unknown00, "PONCH");
    Options.Unknown16BC[0].A.Entries[2].Unknown10 = 25500;
    Options.Unknown16BC[0].B.Entries[2].Unknown10 = 100000;
    Options.Unknown16BC[0].C.Entries[2].Unknown10 = 24000;
    strcpy(Options.Unknown16BC[0].A.Entries[2].Unknown00, "CALEB");
    strcpy(Options.Unknown16BC[0].B.Entries[2].Unknown00, "CALEB");
    strcpy(Options.Unknown16BC[0].C.Entries[2].Unknown00, "CALEB");
    Options.Unknown16BC[0].A.Entries[3].Unknown10 = 27000;
    Options.Unknown16BC[0].B.Entries[3].Unknown10 = 75000;
    Options.Unknown16BC[0].C.Entries[3].Unknown10 = 24000;
    strcpy(Options.Unknown16BC[0].A.Entries[3].Unknown00, "ALEC");
    strcpy(Options.Unknown16BC[0].B.Entries[3].Unknown00, "ALEC");
    strcpy(Options.Unknown16BC[0].C.Entries[3].Unknown00, "ALEC");
    Options.Unknown16BC[0].A.Entries[4].Unknown10 = 30000;
    Options.Unknown16BC[0].B.Entries[4].Unknown10 = 50000;
    Options.Unknown16BC[0].C.Entries[4].Unknown10 = 24000;
    strcpy(Options.Unknown16BC[0].A.Entries[4].Unknown00, "JASHA");
    strcpy(Options.Unknown16BC[0].B.Entries[4].Unknown00, "JASHA");
    strcpy(Options.Unknown16BC[0].C.Entries[4].Unknown00, "JASHA");
    Options.Unknown16BC[1].A.Entries[0].Unknown10 = 17500;
    Options.Unknown16BC[1].B.Entries[0].Unknown10 = 200000;
    Options.Unknown16BC[1].C.Entries[0].Unknown10 = 17500;
    strcpy(Options.Unknown16BC[1].A.Entries[0].Unknown00, "VIKI");
    strcpy(Options.Unknown16BC[1].B.Entries[0].Unknown00, "VIKI");
    strcpy(Options.Unknown16BC[1].C.Entries[0].Unknown00, "VIKI");
    Options.Unknown16BC[1].A.Entries[1].Unknown10 = 19000;
    Options.Unknown16BC[1].B.Entries[1].Unknown10 = 125000;
    Options.Unknown16BC[1].C.Entries[1].Unknown10 = 17500;
    strcpy(Options.Unknown16BC[1].A.Entries[1].Unknown00, "CAT");
    strcpy(Options.Unknown16BC[1].B.Entries[1].Unknown00, "CAT");
    strcpy(Options.Unknown16BC[1].C.Entries[1].Unknown00, "CAT");
    Options.Unknown16BC[1].A.Entries[2].Unknown10 = 21000;
    Options.Unknown16BC[1].B.Entries[2].Unknown10 = 100000;
    Options.Unknown16BC[1].C.Entries[2].Unknown10 = 17500;
    strcpy(Options.Unknown16BC[1].A.Entries[2].Unknown00, "NAOMI");
    strcpy(Options.Unknown16BC[1].B.Entries[2].Unknown00, "NAOMI");
    strcpy(Options.Unknown16BC[1].C.Entries[2].Unknown00, "NAOMI");
    Options.Unknown16BC[1].A.Entries[3].Unknown10 = 23000;
    Options.Unknown16BC[1].B.Entries[3].Unknown10 = 75000;
    Options.Unknown16BC[1].C.Entries[3].Unknown10 = 17500;
    strcpy(Options.Unknown16BC[1].A.Entries[3].Unknown00, "AKIRA K");
    strcpy(Options.Unknown16BC[1].B.Entries[3].Unknown00, "AKIRA K");
    strcpy(Options.Unknown16BC[1].C.Entries[3].Unknown00, "AKIRA K");
    Options.Unknown16BC[1].A.Entries[4].Unknown10 = 25000;
    Options.Unknown16BC[1].B.Entries[4].Unknown10 = 60000;
    Options.Unknown16BC[1].C.Entries[4].Unknown10 = 17500;
    strcpy(Options.Unknown16BC[1].A.Entries[4].Unknown00, "KAHN");
    strcpy(Options.Unknown16BC[1].B.Entries[4].Unknown00, "KAHN");
    strcpy(Options.Unknown16BC[1].C.Entries[4].Unknown00, "KAHN");
    Options.Unknown16BC[3].A.Entries[0].Unknown10 = 20000;
    Options.Unknown16BC[3].B.Entries[0].Unknown10 = 250000;
    Options.Unknown16BC[3].C.Entries[0].Unknown10 = 22500;
    strcpy(Options.Unknown16BC[3].A.Entries[0].Unknown00, "EASE3");
    strcpy(Options.Unknown16BC[3].B.Entries[0].Unknown00, "EASE3");
    strcpy(Options.Unknown16BC[3].C.Entries[0].Unknown00, "EASE3");
    Options.Unknown16BC[3].A.Entries[1].Unknown10 = 21000;
    Options.Unknown16BC[3].B.Entries[1].Unknown10 = 225000;
    Options.Unknown16BC[3].C.Entries[1].Unknown10 = 22500;
    strcpy(Options.Unknown16BC[3].A.Entries[1].Unknown00, "FRESHG");
    strcpy(Options.Unknown16BC[3].B.Entries[1].Unknown00, "FRESHG");
    strcpy(Options.Unknown16BC[3].C.Entries[1].Unknown00, "FRESHG");
    Options.Unknown16BC[3].A.Entries[2].Unknown10 = 23500;
    Options.Unknown16BC[3].B.Entries[2].Unknown10 = 165000;
    Options.Unknown16BC[3].C.Entries[2].Unknown10 = 22500;
    strcpy(Options.Unknown16BC[3].A.Entries[2].Unknown00, "EVB");
    strcpy(Options.Unknown16BC[3].B.Entries[2].Unknown00, "EVB");
    strcpy(Options.Unknown16BC[3].C.Entries[2].Unknown00, "EVB");
    Options.Unknown16BC[3].A.Entries[3].Unknown10 = 25000;
    Options.Unknown16BC[3].B.Entries[3].Unknown10 = 155000;
    Options.Unknown16BC[3].C.Entries[3].Unknown10 = 22500;
    strcpy(Options.Unknown16BC[3].A.Entries[3].Unknown00, "MAKAYLA");
    strcpy(Options.Unknown16BC[3].B.Entries[3].Unknown00, "MAKAYLA");
    strcpy(Options.Unknown16BC[3].C.Entries[3].Unknown00, "MAKAYLA");
    Options.Unknown16BC[3].A.Entries[4].Unknown10 = 27000;
    Options.Unknown16BC[3].B.Entries[4].Unknown10 = 125000;
    Options.Unknown16BC[3].C.Entries[4].Unknown10 = 22500;
    strcpy(Options.Unknown16BC[3].A.Entries[4].Unknown00, "TRACY");
    strcpy(Options.Unknown16BC[3].B.Entries[4].Unknown00, "TRACY");
    strcpy(Options.Unknown16BC[3].C.Entries[4].Unknown00, "TRACY");
    Options.Unknown16BC[11].A.Entries[0].Unknown10 = 29500;
    Options.Unknown16BC[11].B.Entries[0].Unknown10 = 300000;
    Options.Unknown16BC[11].C.Entries[0].Unknown10 = 29500;
    strcpy(Options.Unknown16BC[11].A.Entries[0].Unknown00, "BORANATOR");
    strcpy(Options.Unknown16BC[11].B.Entries[0].Unknown00, "BORANATOR");
    strcpy(Options.Unknown16BC[11].C.Entries[0].Unknown00, "BORANATOR");
    Options.Unknown16BC[11].A.Entries[1].Unknown10 = 30500;
    Options.Unknown16BC[11].B.Entries[1].Unknown10 = 285000;
    Options.Unknown16BC[11].C.Entries[1].Unknown10 = 29500;
    strcpy(Options.Unknown16BC[11].A.Entries[1].Unknown00, "SITO");
    strcpy(Options.Unknown16BC[11].B.Entries[1].Unknown00, "SITO");
    strcpy(Options.Unknown16BC[11].C.Entries[1].Unknown00, "SITO");
    Options.Unknown16BC[11].A.Entries[2].Unknown10 = 31500;
    Options.Unknown16BC[11].B.Entries[2].Unknown10 = 225000;
    Options.Unknown16BC[11].C.Entries[2].Unknown10 = 29500;
    strcpy(Options.Unknown16BC[11].A.Entries[2].Unknown00, "LVT SWEET");
    strcpy(Options.Unknown16BC[11].B.Entries[2].Unknown00, "LVT SWEET");
    strcpy(Options.Unknown16BC[11].C.Entries[2].Unknown00, "LVT SWEET");
    Options.Unknown16BC[11].A.Entries[3].Unknown10 = 33000;
    Options.Unknown16BC[11].B.Entries[3].Unknown10 = 175000;
    Options.Unknown16BC[11].C.Entries[3].Unknown10 = 29500;
    strcpy(Options.Unknown16BC[11].A.Entries[3].Unknown00, "BUCKNER");
    strcpy(Options.Unknown16BC[11].B.Entries[3].Unknown00, "BUCKNER");
    strcpy(Options.Unknown16BC[11].C.Entries[3].Unknown00, "BUCKNER");
    Options.Unknown16BC[11].A.Entries[4].Unknown10 = 34500;
    Options.Unknown16BC[11].B.Entries[4].Unknown10 = 150000;
    Options.Unknown16BC[11].C.Entries[4].Unknown10 = 29500;
    strcpy(Options.Unknown16BC[11].A.Entries[4].Unknown00, "CHAISE");
    strcpy(Options.Unknown16BC[11].B.Entries[4].Unknown00, "CHAISE");
    strcpy(Options.Unknown16BC[11].C.Entries[4].Unknown00, "CHAISE");
    Options.Unknown16BC[6].A.Entries[0].Unknown10 = 7711;
    Options.Unknown16BC[6].B.Entries[0].Unknown10 = 400000;
    Options.Unknown16BC[6].C.Entries[0].Unknown10 = 7711;
    strcpy(Options.Unknown16BC[6].A.Entries[0].Unknown00, "ANNIE");
    strcpy(Options.Unknown16BC[6].B.Entries[0].Unknown00, "ANNIE");
    strcpy(Options.Unknown16BC[6].C.Entries[0].Unknown00, "ANNIE");
    Options.Unknown16BC[6].A.Entries[1].Unknown10 = 7712;
    Options.Unknown16BC[6].B.Entries[1].Unknown10 = 350000;
    Options.Unknown16BC[6].C.Entries[1].Unknown10 = 7711;
    strcpy(Options.Unknown16BC[6].A.Entries[1].Unknown00, "THE PLUM");
    strcpy(Options.Unknown16BC[6].B.Entries[1].Unknown00, "THE PLUM");
    strcpy(Options.Unknown16BC[6].C.Entries[1].Unknown00, "THE PLUM");
    Options.Unknown16BC[6].A.Entries[2].Unknown10 = 7713;
    Options.Unknown16BC[6].B.Entries[2].Unknown10 = 275000;
    Options.Unknown16BC[6].C.Entries[2].Unknown10 = 7711;
    strcpy(Options.Unknown16BC[6].A.Entries[2].Unknown00, "TAZ");
    strcpy(Options.Unknown16BC[6].B.Entries[2].Unknown00, "TAZ");
    strcpy(Options.Unknown16BC[6].C.Entries[2].Unknown00, "TAZ");
    Options.Unknown16BC[6].A.Entries[3].Unknown10 = 7714;
    Options.Unknown16BC[6].B.Entries[3].Unknown10 = 240000;
    Options.Unknown16BC[6].C.Entries[3].Unknown10 = 7711;
    strcpy(Options.Unknown16BC[6].A.Entries[3].Unknown00, "TBJ");
    strcpy(Options.Unknown16BC[6].B.Entries[3].Unknown00, "TBJ");
    strcpy(Options.Unknown16BC[6].C.Entries[3].Unknown00, "TBJ");
    Options.Unknown16BC[6].A.Entries[4].Unknown10 = 7715;
    Options.Unknown16BC[6].B.Entries[4].Unknown10 = 225000;
    Options.Unknown16BC[6].C.Entries[4].Unknown10 = 7711;
    strcpy(Options.Unknown16BC[6].A.Entries[4].Unknown00, "SPINTACK");
    strcpy(Options.Unknown16BC[6].B.Entries[4].Unknown00, "SPINTACK");
    strcpy(Options.Unknown16BC[6].C.Entries[4].Unknown00, "SPINTACK");
    Options.Unknown16BC[8].A.Entries[0].Unknown10 = 25000;
    Options.Unknown16BC[8].B.Entries[0].Unknown10 = 150000;
    Options.Unknown16BC[8].C.Entries[0].Unknown10 = 27000;
    strcpy(Options.Unknown16BC[8].A.Entries[0].Unknown00, "LIL LAR");
    strcpy(Options.Unknown16BC[8].B.Entries[0].Unknown00, "LIL LAR");
    strcpy(Options.Unknown16BC[8].C.Entries[0].Unknown00, "LIL LAR");
    Options.Unknown16BC[8].A.Entries[1].Unknown10 = 26500;
    Options.Unknown16BC[8].B.Entries[1].Unknown10 = 100000;
    Options.Unknown16BC[8].C.Entries[1].Unknown10 = 27000;
    strcpy(Options.Unknown16BC[8].A.Entries[1].Unknown00, "SPB");
    strcpy(Options.Unknown16BC[8].B.Entries[1].Unknown00, "SPB");
    strcpy(Options.Unknown16BC[8].C.Entries[1].Unknown00, "SPB");
    Options.Unknown16BC[8].A.Entries[2].Unknown10 = 28000;
    Options.Unknown16BC[8].B.Entries[2].Unknown10 = 80000;
    Options.Unknown16BC[8].C.Entries[2].Unknown10 = 27000;
    strcpy(Options.Unknown16BC[8].A.Entries[2].Unknown00, "JD");
    strcpy(Options.Unknown16BC[8].B.Entries[2].Unknown00, "JD");
    strcpy(Options.Unknown16BC[8].C.Entries[2].Unknown00, "JD");
    Options.Unknown16BC[8].A.Entries[3].Unknown10 = 30000;
    Options.Unknown16BC[8].B.Entries[3].Unknown10 = 65000;
    Options.Unknown16BC[8].C.Entries[3].Unknown10 = 27000;
    strcpy(Options.Unknown16BC[8].A.Entries[3].Unknown00, "LB");
    strcpy(Options.Unknown16BC[8].B.Entries[3].Unknown00, "LB");
    strcpy(Options.Unknown16BC[8].C.Entries[3].Unknown00, "LB");
    Options.Unknown16BC[8].A.Entries[4].Unknown10 = 32000;
    Options.Unknown16BC[8].B.Entries[4].Unknown10 = 50000;
    Options.Unknown16BC[8].C.Entries[4].Unknown10 = 27000;
    strcpy(Options.Unknown16BC[8].A.Entries[4].Unknown00, "TBBJ");
    strcpy(Options.Unknown16BC[8].B.Entries[4].Unknown00, "TBBJ");
    strcpy(Options.Unknown16BC[8].C.Entries[4].Unknown00, "TBBJ");
    Options.Unknown16BC[2].A.Entries[0].Unknown10 = 32500;
    Options.Unknown16BC[2].B.Entries[0].Unknown10 = 250000;
    Options.Unknown16BC[2].C.Entries[0].Unknown10 = 34500;
    strcpy(Options.Unknown16BC[2].A.Entries[0].Unknown00, "HYCO");
    strcpy(Options.Unknown16BC[2].B.Entries[0].Unknown00, "HYCO");
    strcpy(Options.Unknown16BC[2].C.Entries[0].Unknown00, "HYCO");
    Options.Unknown16BC[2].A.Entries[1].Unknown10 = 34000;
    Options.Unknown16BC[2].B.Entries[1].Unknown10 = 215000;
    Options.Unknown16BC[2].C.Entries[1].Unknown10 = 34500;
    strcpy(Options.Unknown16BC[2].A.Entries[1].Unknown00, "CONOR");
    strcpy(Options.Unknown16BC[2].B.Entries[1].Unknown00, "CONOR");
    strcpy(Options.Unknown16BC[2].C.Entries[1].Unknown00, "CONOR");
    Options.Unknown16BC[2].A.Entries[2].Unknown10 = 35500;
    Options.Unknown16BC[2].B.Entries[2].Unknown10 = 185000;
    Options.Unknown16BC[2].C.Entries[2].Unknown10 = 34500;
    strcpy(Options.Unknown16BC[2].A.Entries[2].Unknown00, "CHUCKY");
    strcpy(Options.Unknown16BC[2].B.Entries[2].Unknown00, "CHUCKY");
    strcpy(Options.Unknown16BC[2].C.Entries[2].Unknown00, "CHUCKY");
    Options.Unknown16BC[2].A.Entries[3].Unknown10 = 37000;
    Options.Unknown16BC[2].B.Entries[3].Unknown10 = 100000;
    Options.Unknown16BC[2].C.Entries[3].Unknown10 = 34500;
    strcpy(Options.Unknown16BC[2].A.Entries[3].Unknown00, "NATZ");
    strcpy(Options.Unknown16BC[2].B.Entries[3].Unknown00, "NATZ");
    strcpy(Options.Unknown16BC[2].C.Entries[3].Unknown00, "NATZ");
    Options.Unknown16BC[2].A.Entries[4].Unknown10 = 38500;
    Options.Unknown16BC[2].B.Entries[4].Unknown10 = 65000;
    Options.Unknown16BC[2].C.Entries[4].Unknown10 = 34500;
    strcpy(Options.Unknown16BC[2].A.Entries[4].Unknown00, "LUCAS");
    strcpy(Options.Unknown16BC[2].B.Entries[4].Unknown00, "LUCAS");
    strcpy(Options.Unknown16BC[2].C.Entries[4].Unknown00, "LUCAS");
    Options.Unknown16BC[5].A.Entries[0].Unknown10 = 15500;
    Options.Unknown16BC[5].B.Entries[0].Unknown10 = 175000;
    Options.Unknown16BC[5].C.Entries[0].Unknown10 = 16500;
    strcpy(Options.Unknown16BC[5].A.Entries[0].Unknown00, "YOURPAL");
    strcpy(Options.Unknown16BC[5].B.Entries[0].Unknown00, "YOURPAL");
    strcpy(Options.Unknown16BC[5].C.Entries[0].Unknown00, "YOURPAL");
    Options.Unknown16BC[5].A.Entries[1].Unknown10 = 17000;
    Options.Unknown16BC[5].B.Entries[1].Unknown10 = 160000;
    Options.Unknown16BC[5].C.Entries[1].Unknown10 = 16500;
    strcpy(Options.Unknown16BC[5].A.Entries[1].Unknown00, "JJ");
    strcpy(Options.Unknown16BC[5].B.Entries[1].Unknown00, "JJ");
    strcpy(Options.Unknown16BC[5].C.Entries[1].Unknown00, "JJ");
    Options.Unknown16BC[5].A.Entries[2].Unknown10 = 18000;
    Options.Unknown16BC[5].B.Entries[2].Unknown10 = 100000;
    Options.Unknown16BC[5].C.Entries[2].Unknown10 = 16500;
    strcpy(Options.Unknown16BC[5].A.Entries[2].Unknown00, "SMURRAY");
    strcpy(Options.Unknown16BC[5].B.Entries[2].Unknown00, "SMURRAY");
    strcpy(Options.Unknown16BC[5].C.Entries[2].Unknown00, "SMURRAY");
    Options.Unknown16BC[5].A.Entries[3].Unknown10 = 19500;
    Options.Unknown16BC[5].B.Entries[3].Unknown10 = 80000;
    Options.Unknown16BC[5].C.Entries[3].Unknown10 = 16500;
    strcpy(Options.Unknown16BC[5].A.Entries[3].Unknown00, "ABBEY");
    strcpy(Options.Unknown16BC[5].B.Entries[3].Unknown00, "ABBEY");
    strcpy(Options.Unknown16BC[5].C.Entries[3].Unknown00, "ABBEY");
    Options.Unknown16BC[5].A.Entries[4].Unknown10 = 21000;
    Options.Unknown16BC[5].B.Entries[4].Unknown10 = 75000;
    Options.Unknown16BC[5].C.Entries[4].Unknown10 = 16500;
    strcpy(Options.Unknown16BC[5].A.Entries[4].Unknown00, "TOAD");
    strcpy(Options.Unknown16BC[5].B.Entries[4].Unknown00, "TOAD");
    strcpy(Options.Unknown16BC[5].C.Entries[4].Unknown00, "TOAD");
    Options.Unknown16BC[9].A.Entries[0].Unknown10 = 7711;
    Options.Unknown16BC[9].B.Entries[0].Unknown10 = 200000;
    Options.Unknown16BC[9].C.Entries[0].Unknown10 = 7711;
    strcpy(Options.Unknown16BC[9].A.Entries[0].Unknown00, "PRETTYBOY");
    strcpy(Options.Unknown16BC[9].B.Entries[0].Unknown00, "PRETTYBOY");
    strcpy(Options.Unknown16BC[9].C.Entries[0].Unknown00, "PRETTYBOY");
    Options.Unknown16BC[9].A.Entries[1].Unknown10 = 7712;
    Options.Unknown16BC[9].B.Entries[1].Unknown10 = 190000;
    Options.Unknown16BC[9].C.Entries[1].Unknown10 = 7711;
    strcpy(Options.Unknown16BC[9].A.Entries[1].Unknown00, "JESTER");
    strcpy(Options.Unknown16BC[9].B.Entries[1].Unknown00, "JESTER");
    strcpy(Options.Unknown16BC[9].C.Entries[1].Unknown00, "JESTER");
    Options.Unknown16BC[9].A.Entries[2].Unknown10 = 7713;
    Options.Unknown16BC[9].B.Entries[2].Unknown10 = 180000;
    Options.Unknown16BC[9].C.Entries[2].Unknown10 = 7711;
    strcpy(Options.Unknown16BC[9].A.Entries[2].Unknown00, "SILVERSRF");
    strcpy(Options.Unknown16BC[9].B.Entries[2].Unknown00, "SILVERSRF");
    strcpy(Options.Unknown16BC[9].C.Entries[2].Unknown00, "SILVERSRF");
    Options.Unknown16BC[9].A.Entries[3].Unknown10 = 7714;
    Options.Unknown16BC[9].B.Entries[3].Unknown10 = 170000;
    Options.Unknown16BC[9].C.Entries[3].Unknown10 = 7711;
    strcpy(Options.Unknown16BC[9].A.Entries[3].Unknown00, "SICKBOY");
    strcpy(Options.Unknown16BC[9].B.Entries[3].Unknown00, "SICKBOY");
    strcpy(Options.Unknown16BC[9].C.Entries[3].Unknown00, "SICKBOY");
    Options.Unknown16BC[9].A.Entries[4].Unknown10 = 7715;
    Options.Unknown16BC[9].B.Entries[4].Unknown10 = 160000;
    Options.Unknown16BC[9].C.Entries[4].Unknown10 = 7711;
    strcpy(Options.Unknown16BC[9].A.Entries[4].Unknown00, "NEOPOLITN");
    strcpy(Options.Unknown16BC[9].B.Entries[4].Unknown00, "NEOPOLITN");
    strcpy(Options.Unknown16BC[9].C.Entries[4].Unknown00, "NEOPOLITN");
    Options.Unknown16BC[4].A.Entries[0].Unknown10 = 27000;
    Options.Unknown16BC[4].B.Entries[0].Unknown10 = 200000;
    Options.Unknown16BC[4].C.Entries[0].Unknown10 = 27500;
    strcpy(Options.Unknown16BC[4].A.Entries[0].Unknown00, "QUANTUM");
    strcpy(Options.Unknown16BC[4].B.Entries[0].Unknown00, "QUANTUM");
    strcpy(Options.Unknown16BC[4].C.Entries[0].Unknown00, "QUANTUM");
    Options.Unknown16BC[4].A.Entries[1].Unknown10 = 28000;
    Options.Unknown16BC[4].B.Entries[1].Unknown10 = 150000;
    Options.Unknown16BC[4].C.Entries[1].Unknown10 = 27500;
    strcpy(Options.Unknown16BC[4].A.Entries[1].Unknown00, "WHARGOUL");
    strcpy(Options.Unknown16BC[4].B.Entries[1].Unknown00, "WHARGOUL");
    strcpy(Options.Unknown16BC[4].C.Entries[1].Unknown00, "WHARGOUL");
    Options.Unknown16BC[4].A.Entries[2].Unknown10 = 29500;
    Options.Unknown16BC[4].B.Entries[2].Unknown10 = 120000;
    Options.Unknown16BC[4].C.Entries[2].Unknown10 = 27500;
    strcpy(Options.Unknown16BC[4].A.Entries[2].Unknown00, "JOSH");
    strcpy(Options.Unknown16BC[4].B.Entries[2].Unknown00, "JOSH");
    strcpy(Options.Unknown16BC[4].C.Entries[2].Unknown00, "JOSH");
    Options.Unknown16BC[4].A.Entries[3].Unknown10 = 30500;
    Options.Unknown16BC[4].B.Entries[3].Unknown10 = 75000;
    Options.Unknown16BC[4].C.Entries[3].Unknown10 = 27500;
    strcpy(Options.Unknown16BC[4].A.Entries[3].Unknown00, "PJ");
    strcpy(Options.Unknown16BC[4].B.Entries[3].Unknown00, "PJ");
    strcpy(Options.Unknown16BC[4].C.Entries[3].Unknown00, "PJ");
    Options.Unknown16BC[4].A.Entries[4].Unknown10 = 32000;
    Options.Unknown16BC[4].B.Entries[4].Unknown10 = 50000;
    Options.Unknown16BC[4].C.Entries[4].Unknown10 = 27500;
    strcpy(Options.Unknown16BC[4].A.Entries[4].Unknown00, "MADELEINE");
    strcpy(Options.Unknown16BC[4].B.Entries[4].Unknown00, "MADELEINE");
    strcpy(Options.Unknown16BC[4].C.Entries[4].Unknown00, "MADELEINE");
    Options.Unknown16BC[7].A.Entries[0].Unknown10 = 7711;
    Options.Unknown16BC[7].B.Entries[0].Unknown10 = 200000;
    Options.Unknown16BC[7].C.Entries[0].Unknown10 = 7711;
    strcpy(Options.Unknown16BC[7].A.Entries[0].Unknown00, "BOB");
    strcpy(Options.Unknown16BC[7].B.Entries[0].Unknown00, "BOB");
    strcpy(Options.Unknown16BC[7].C.Entries[0].Unknown00, "BOB");
    Options.Unknown16BC[7].A.Entries[1].Unknown10 = 7712;
    Options.Unknown16BC[7].B.Entries[1].Unknown10 = 160000;
    Options.Unknown16BC[7].C.Entries[1].Unknown10 = 7711;
    strcpy(Options.Unknown16BC[7].A.Entries[1].Unknown00, "AIR JER");
    strcpy(Options.Unknown16BC[7].B.Entries[1].Unknown00, "AIR JER");
    strcpy(Options.Unknown16BC[7].C.Entries[1].Unknown00, "AIR JER");
    Options.Unknown16BC[7].A.Entries[2].Unknown10 = 7713;
    Options.Unknown16BC[7].B.Entries[2].Unknown10 = 140000;
    Options.Unknown16BC[7].C.Entries[2].Unknown10 = 7711;
    strcpy(Options.Unknown16BC[7].A.Entries[2].Unknown00, "RIPPER");
    strcpy(Options.Unknown16BC[7].B.Entries[2].Unknown00, "RIPPER");
    strcpy(Options.Unknown16BC[7].C.Entries[2].Unknown00, "RIPPER");
    Options.Unknown16BC[7].A.Entries[3].Unknown10 = 7714;
    Options.Unknown16BC[7].B.Entries[3].Unknown10 = 120000;
    Options.Unknown16BC[7].C.Entries[3].Unknown10 = 7711;
    strcpy(Options.Unknown16BC[7].A.Entries[3].Unknown00, "RIDESGOOD");
    strcpy(Options.Unknown16BC[7].B.Entries[3].Unknown00, "RIDESGOOD");
    strcpy(Options.Unknown16BC[7].C.Entries[3].Unknown00, "RIDESGOOD");
    Options.Unknown16BC[7].A.Entries[4].Unknown10 = 7715;
    Options.Unknown16BC[7].B.Entries[4].Unknown10 = 100000;
    Options.Unknown16BC[7].C.Entries[4].Unknown10 = 7711;
    strcpy(Options.Unknown16BC[7].A.Entries[4].Unknown00, "YAKBAR");
    strcpy(Options.Unknown16BC[7].B.Entries[4].Unknown00, "YAKBAR");
    strcpy(Options.Unknown16BC[7].C.Entries[4].Unknown00, "YAKBAR");
    Options.Unknown0000 = 0x407;
    Options.Unknown0004 = (1 << kFrontEndRiderOrder[0]) | (1 << kFrontEndRiderOrder[1]) | (1 << kFrontEndRiderOrder[2]) | (1 << kFrontEndRiderOrder[3]);
    Unknown3260 = 2;
    Unknown36FC = 0;
    for (int i = 0; i < 12; i++) {
        for (int j = 0; j < 13; j++) {
            Options.Unknown00F8[i].Unknown60.Unknown38[j] = 0;
            Options.Unknown00F8[i].UnknownFC[j] = -1;
            Options.Unknown00F8[i].Unknown130[j] = -1;
        }
        Options.Unknown00F8[i].Unknown60.Unknown00[0].Value = 0;
        Options.Unknown00F8[i].Unknown60.Unknown00[0].Track = COURSE_NONE;
        Options.Unknown00F8[i].Unknown60.Unknown00[1].Value = 0;
        Options.Unknown00F8[i].Unknown60.Unknown00[1].Track = COURSE_NONE;
        Options.Unknown00F8[i].Unknown60.Unknown00[2].Value = 0;
        Options.Unknown00F8[i].Unknown60.Unknown00[2].Track = COURSE_NONE;
        Options.Unknown00F8[i].Unknown60.Unknown00[3].Value = 0;
        Options.Unknown00F8[i].Unknown60.Unknown00[3].Track = COURSE_NONE;
        Options.Unknown00F8[i].Unknown60.Unknown20[0].Value = 0.0f;
        Options.Unknown00F8[i].Unknown60.Unknown20[0].Track = COURSE_NONE;
        Options.Unknown00F8[i].Unknown60.Unknown20[1].Value = 0.0f;
        Options.Unknown00F8[i].Unknown60.Unknown20[1].Track = COURSE_NONE;
        Options.Unknown00F8[i].Unknown60.Unknown20[2].Value = 0.0f;
        Options.Unknown00F8[i].Unknown60.Unknown20[2].Track = COURSE_NONE;
    }
    takeSoundOptions();
    applyOptions();
    Roster.Unknown338 = 0;
    Unknown3714[0] = 0;
    Unknown0004 = 0;
    func_00166C70();
}
#endif

INCLUDE_RODATA("main/gamedata", D_00379D88);

INCLUDE_RODATA("main/gamedata", D_00379D90);

INCLUDE_RODATA("main/gamedata", D_00379D98);

INCLUDE_RODATA("main/gamedata", D_00379DA0);

INCLUDE_RODATA("main/gamedata", D_00379DA8);

INCLUDE_RODATA("main/gamedata", D_00379DB0);

INCLUDE_RODATA("main/gamedata", D_00379DB8);

INCLUDE_RODATA("main/gamedata", D_00379DC0);

INCLUDE_RODATA("main/gamedata", D_00379DC8);

INCLUDE_RODATA("main/gamedata", D_00379DD0);

INCLUDE_RODATA("main/gamedata", D_00379DE0);

INCLUDE_RODATA("main/gamedata", D_00379DE8);

INCLUDE_RODATA("main/gamedata", D_00379DF8);

INCLUDE_RODATA("main/gamedata", D_00379E00);

INCLUDE_RODATA("main/gamedata", D_00379E08);

INCLUDE_RODATA("main/gamedata", D_00379E10);

INCLUDE_RODATA("main/gamedata", D_00379E20);

INCLUDE_RODATA("main/gamedata", D_00379E28);

INCLUDE_RODATA("main/gamedata", D_00379E30);

INCLUDE_RODATA("main/gamedata", D_00379E40);

INCLUDE_RODATA("main/gamedata", D_00379E48);

INCLUDE_RODATA("main/gamedata", D_00379E50);

INCLUDE_RODATA("main/gamedata", D_00379E58);

INCLUDE_RODATA("main/gamedata", D_00379E60);

INCLUDE_RODATA("main/gamedata", D_00379E68);

INCLUDE_RODATA("main/gamedata", D_00379E70);

INCLUDE_RODATA("main/gamedata", D_00379E78);

INCLUDE_RODATA("main/gamedata", D_00379E80);

INCLUDE_RODATA("main/gamedata", D_00379E88);

INCLUDE_RODATA("main/gamedata", D_00379E90);

INCLUDE_RODATA("main/gamedata", D_00379E98);

INCLUDE_RODATA("main/gamedata", D_00379EA0);

INCLUDE_RODATA("main/gamedata", D_00379EA8);

INCLUDE_RODATA("main/gamedata", D_00379EB0);

INCLUDE_RODATA("main/gamedata", D_00379EB8);

INCLUDE_RODATA("main/gamedata", D_00379EC8);

INCLUDE_RODATA("main/gamedata", D_00379ED0);

INCLUDE_RODATA("main/gamedata", D_00379EE0);

INCLUDE_RODATA("main/gamedata", D_00379EE8);

INCLUDE_RODATA("main/gamedata", D_00379EF8);

INCLUDE_RODATA("main/gamedata", D_00379F00);

INCLUDE_RODATA("main/gamedata", D_00379F10);

INCLUDE_RODATA("main/gamedata", D_00379F18);

INCLUDE_RODATA("main/gamedata", D_00379F20);

INCLUDE_RODATA("main/gamedata", D_00379F30);

INCLUDE_RODATA("main/gamedata", D_00379F38);

INCLUDE_RODATA("main/gamedata", D_00379F40);

INCLUDE_RODATA("main/gamedata", D_00379F48);

INCLUDE_RODATA("main/gamedata", D_00379F58);

INCLUDE_ASM("main/gamedata", resetPlayerNames__15tAIUnknownTable);
#ifdef SKIP_ASM
void tAIUnknownTable::resetPlayerNames()
{
    for (int i = 0; i < 4; i++) {
        switch (cAppMan::TheAppMan->Unknown58) {
        case kLanguageAmerican:
        case kLanguageBritish:
        case kLanguageJapanese:
            sprintf(Options.PlayerNames[i], "PLAYER%d", i + 1);
            break;
        case kLanguageFrench:
            sprintf(Options.PlayerNames[i], "JOUEUR%d", i + 1);
            break;
        case kLanguageGerman:
            sprintf(Options.PlayerNames[i], "SPIELER%d", i + 1);
            break;
        }
    }
}
#endif

INCLUDE_ASM("main/gamedata", getRecords__15tAIUnknownTableii);
#ifdef SKIP_ASM
tAIUnknownCoursePart* tAIUnknownTable::getRecords(int which, int index)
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

INCLUDE_ASM("main/gamedata", getRankName__15tAIUnknownTablei);
#ifdef SKIP_ASM
const unsigned short* tAIUnknownTable::getRankName(int n)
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

INCLUDE_ASM("main/gamedata", getHeat__15tAIUnknownTable);
#ifdef SKIP_ASM
unsigned short tAIUnknownTable::getHeat()
{
    return static_cast<unsigned short>(Roster.Unknown330);
}
#endif

INCLUDE_ASM("main/gamedata", setupSlot__15tAIUnknownTableiii);
#ifdef SKIP_ASM
void tAIUnknownTable::setupSlot(int slot, int id, int rider)
{
    if (slot < 0) {
        slot = 0;
        while (slot < 4 && Slots[slot].Id >= 0) {
            slot++;
        }
    }
    if (getLastRider(id) != rider) {
        Slots[slot].Unknown1C = Options.Records[rider];
    } else {
        Slots[slot].Unknown1C = Slots[slot].Unknown30;
    }
    if (id >= 0) {
        Slots[slot].Id = id;
    }
    Slots[slot].Unknown14 = reinterpret_cast<tAIUnknownSlotInfo*>(&Slots[slot].Unknown1C);
    Slots[slot].Unknown18 = &Options.Unknown00F8[rider];
    Slots[slot].Unknown04 = Options.Unknown1684[id];
    Slots[slot].Name = Options.PlayerNames[slot];
    Slots[slot].Unknown10 = 0;
    Unknown320C.init(&Slots[slot]);
    setupStatPoints();
}
#endif

INCLUDE_ASM("main/gamedata", clearSlot__15tAIUnknownTablei);
#ifdef SKIP_ASM
void tAIUnknownTable::clearSlot(int index)
{
    Slots[index].Id = -1;
    Slots[index].Unknown14 = 0;
    Slots[index].Unknown18 = 0;
}
#endif

INCLUDE_ASM("main/gamedata", saveRecords__15tAIUnknownTable);
#ifdef SKIP_ASM
// Copies each rider's record from the slot of the first player using it back into the saved records.
void tAIUnknownTable::saveRecords()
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

INCLUDE_ASM("main/gamedata", setupRoster__15tAIUnknownTable);
#ifdef SKIP_ASM
void tAIUnknownTable::setupRoster()
{
    if (Roster.Unknown31C == 10) {
        Roster.Unknown320 = kGameMode6;
    }
    setupEvent();
    int i;
    for (i = 0; i < Roster.Count; i++) {
        Roster.Entries[i].Index = i;
    }
    for (; i < 6; i++) {
        Roster.Entries[i].Index = -1;
    }
    saveRecords();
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
    setupRoster();
}
#endif

INCLUDE_ASM("main/gamedata", func_00163AB0__15tAIUnknownTable);
#ifdef SKIP_ASM
void tAIUnknownTable::func_00163AB0()
{
    if (Roster.Unknown320 == 4 || Roster.Unknown320 == 5) {
        Unknown3260 = Unknown320C.nextRace();
    } else {
        if (Roster.Unknown320 == 6) {
            Roster.Unknown320 = kGameMode4;
        }
        Unknown3260 = 2;
    }
    setupStatPoints();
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

INCLUDE_ASM("main/gamedata", isCourseOpen__15tAIUnknownTableii);
#ifdef SKIP_ASM
bool tAIUnknownTable::isCourseOpen(int mode, int index)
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

INCLUDE_ASM("main/gamedata", isThisCourseOpen__15tAIUnknownTablei);
#ifdef SKIP_ASM
int tAIUnknownTable::isThisCourseOpen(int which)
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

INCLUDE_ASM("main/gamedata", hasBoard__15tAIUnknownTableii);
#ifdef SKIP_ASM
int tAIUnknownTable::hasBoard(int id, int bit)
{
    if (D_003352A0) {
        return 1;
    }
    return (Slots[findSlot(id)].Unknown18->Unknown58 >> bit) & 1;
}
#endif

INCLUDE_ASM("main/gamedata", func_00163D98__15tAIUnknownTableii);
#ifdef SKIP_ASM
int tAIUnknownTable::func_00163D98(int id, int bit)
{
    if (D_003352A0) {
        return 1;
    }
    return (Slots[findSlot(id)].Unknown18->Unknown5C >> bit) & 1;
}
#endif

INCLUDE_ASM("main/gamedata", isSingleEvent__15tAIUnknownTable);
#ifdef SKIP_ASM
int tAIUnknownTable::isSingleEvent()
{
    int mode = Roster.Unknown320;
    return mode != 6 && mode != 4 && mode != 5;
}
#endif

INCLUDE_ASM("main/gamedata", getMedal__15tAIUnknownTableii);
#ifdef SKIP_ASM
int tAIUnknownTable::getMedal(int mode, int index)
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

INCLUDE_ASM("main/gamedata", resetRider__15tAIUnknownTablei);
#ifdef SKIP_ASM
void tAIUnknownTable::resetRider(int id)
{
    int index = findSlot(id);
    resetProgress(Slots[index].Unknown14->Unknown00);
    Slots[index].Unknown1C = Options.Records[Slots[index].Unknown14->Unknown00];
    setupStatPoints();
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
    return &Slots[findSlot(id)].Unknown18->Unknown14;
}
#endif

INCLUDE_ASM("main/gamedata", func_00163F50__15tAIUnknownTablei);
#ifdef SKIP_ASM
int* tAIUnknownTable::func_00163F50(int id)
{
    return &Slots[findSlot(id)].Unknown10;
}
#endif

INCLUDE_ASM("main/gamedata", countNew__15tAIUnknownTablei);
#ifdef SKIP_ASM
int tAIUnknownTable::countNew(int id)
{
    unsigned int bits = Slots[findSlot(id)].Unknown10;
    int count = 0;
    while (bits) {
        count += bits & 1;
        bits >>= 1;
    }
    return count;
}
#endif

INCLUDE_ASM("main/gamedata", getProgress__15tAIUnknownTablei);
#ifdef SKIP_ASM
tAIUnknownSlotExtra* tAIUnknownTable::getProgress(int id)
{
    return Slots[findSlot(id)].Unknown18;
}
#endif

INCLUDE_ASM("main/gamedata", isPageComplete__18tAIUnknownSlotInfoi);
#ifdef SKIP_ASM
int tAIUnknownSlotInfo::isPageComplete(int count)
{
    return countDoneOnPage(count) == getPageSize(count);
}
#endif

INCLUDE_ASM("main/gamedata", countCompletePages__18tAIUnknownSlotInfo);
#ifdef SKIP_ASM
int tAIUnknownSlotInfo::countCompletePages()
{
    int i = 0;
    while (isPageComplete(i)) {
        i++;
    }
    return i;
}
#endif

INCLUDE_ASM("main/gamedata", getPage__Fi);
#ifdef SKIP_ASM
int getPage(int count)
{
    if (count < 5) {
        return 0;
    } else if (count < 10) {
        return 1;
    } else if (count < 15) {
        return 2;
    } else if (count < 20) {
        return 3;
    } else if (count <= 24) {
        return 4;
    }
    return 5;
}
#endif

INCLUDE_ASM("main/gamedata", getPageSize__Fi);
#ifdef SKIP_ASM
int getPageSize(int count)
{
    return 5;
}
#endif

INCLUDE_RODATA("main/gamedata", D_00379FA8);

INCLUDE_RODATA("main/gamedata", D_00379FD0);

INCLUDE_ASM("main/gamedata", getFirstOfPage__Fi);
#ifdef SKIP_ASM
int getFirstOfPage(int count)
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

INCLUDE_ASM("main/gamedata", countDoneOnPage__18tAIUnknownSlotInfoi);
#ifdef SKIP_ASM
int tAIUnknownSlotInfo::countDoneOnPage(int count)
{
    int n = 0;
    for (int i = 0; i < getPageSize(count); i++) {
        if (isDone(i + getFirstOfPage(count))) {
            n++;
        }
    }
    return n;
}
#endif

INCLUDE_ASM("main/gamedata", getFirstNotDone__18tAIUnknownSlotInfo);
#ifdef SKIP_ASM
int tAIUnknownSlotInfo::getFirstNotDone()
{
    int i = 0;
    do {
        if (!isDone(i)) {
            return i;
        }
        i++;
    } while (i < 30);
    return -1;
}
#endif

INCLUDE_ASM("main/gamedata", isDone__18tAIUnknownSlotInfoi);
#ifdef SKIP_ASM
int tAIUnknownSlotInfo::isDone(int bit)
{
    if (!((Unknown08 >> bit) & 1) && !((Unknown04 >> bit) & 1)) {
        return 0;
    }
    return 1;
}
#endif

INCLUDE_ASM("main/gamedata", countPlayers__15tAIUnknownTable);
#ifdef SKIP_ASM
int tAIUnknownTable::countPlayers()
{
    int n = 0;
    for (int i = 0; i < 4; i++) {
        int slot = findSlot(i);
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

INCLUDE_ASM("main/gamedata", getRiderId__15tAIUnknownTablei);
#ifdef SKIP_ASM
int tAIUnknownTable::getRiderId(int id)
{
    return Slots[findSlot(id)].Unknown14->Unknown00;
}
#endif

INCLUDE_ASM("main/gamedata", getPoints__15tAIUnknownTablei);
#ifdef SKIP_ASM
int tAIUnknownTable::getPoints(int id)
{
    return AvailablePoints[findSlot(id)];
}
#endif

INCLUDE_ASM("main/gamedata", raiseStat__15tAIUnknownTableii);
#ifdef SKIP_ASM
int tAIUnknownTable::raiseStat(int id, int stat)
{
    int index = findSlot(id);
    if (AvailablePoints[index] > 0 && CurrentStats[index][stat] < MaxStats[index][stat]) {
        AvailablePoints[index]--;
        CurrentStats[index][stat]++;
        Slots[index].Unknown18->Stats[stat]++;
        int rider = Slots[index].Unknown14->Unknown00;
        // The points left and then the stat, as parts of their maximum; the match needs the name (97.1% without).
        float ratio = static_cast<float>(AvailablePoints[index]) / Unknown3840[index];
        Slots[index].Unknown18->ScaledPoints = static_cast<int>(ratio * PointScale[index]);
        ratio = static_cast<float>(CurrentStats[index][stat]) / MaxStats[index][stat];
        Slots[index].Unknown18->ScaledStats[stat] = static_cast<int>(ratio * gRiderRecords[rider].StatScale[stat]);
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("main/gamedata", lowerStat__15tAIUnknownTableii);
#ifdef SKIP_ASM
int tAIUnknownTable::lowerStat(int id, int stat)
{
    int index = findSlot(id);
    if (CurrentStats[index][stat] > MinStats[index][stat]) {
        AvailablePoints[index]++;
        CurrentStats[index][stat]--;
        Slots[index].Unknown18->Stats[stat]--;
        int rider = Slots[index].Unknown14->Unknown00;
        // The points left and then the stat, as parts of their maximum; the match needs the name (98.3% without).
        float ratio = static_cast<float>(AvailablePoints[index]) / Unknown3840[index];
        Slots[index].Unknown18->ScaledPoints = static_cast<int>(ratio * PointScale[index]);
        ratio = static_cast<float>(CurrentStats[index][stat]) / MaxStats[index][stat];
        Slots[index].Unknown18->ScaledStats[stat] = static_cast<int>(ratio * gRiderRecords[rider].StatScale[stat]);
        return 1;
    }
    return 0;
}
#endif

void func_00164630()
{
}

INCLUDE_ASM("main/gamedata", getStats__15tAIUnknownTableiP10tRiderStat);
#ifdef SKIP_ASM
void tAIUnknownTable::getStats(int id, tRiderStat* stats)
{
    int index = findSlot(id);
    tAIUnknownSlotInfo* info = Slots[index].Unknown14;
    fillStats(&Slots[index], &gBoardInfo[info->Unknown00][info->Unknown10], stats);
}
#endif

INCLUDE_ASM("main/gamedata", getStatsWithBoard__15tAIUnknownTableiiP10tRiderStat);
#ifdef SKIP_ASM
void tAIUnknownTable::getStatsWithBoard(int id, int board, tRiderStat* stats)
{
    int index = findSlot(id);
    fillStats(&Slots[index], &gBoardInfo[Slots[index].Unknown14->Unknown00][board], stats);
}
#endif

INCLUDE_ASM("main/gamedata", getRankTextId__15tAIUnknownTablei);
#ifdef SKIP_ASM
int tAIUnknownTable::getRankTextId(int id)
{
    tAIUnknownSlotExtra* extra = Slots[findSlot(id)].Unknown18;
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

INCLUDE_ASM("main/gamedata", getRankText__15tAIUnknownTablei);
#ifdef SKIP_ASM
const unsigned short* tAIUnknownTable::getRankText(int id)
{
    cUnknownTextTable* table = static_cast<cUnknownTextTable*>(cAppMan::TheAppMan->Unknown50);
    return LOCALE_getstr(table, getRankTextId(id));
}
#endif

INCLUDE_ASM("main/gamedata", getRank__15tAIUnknownTablei);
#ifdef SKIP_ASM
int tAIUnknownTable::getRank(int id)
{
    tAIUnknownSlotExtra* extra = Slots[findSlot(id)].Unknown18;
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

INCLUDE_ASM("main/gamedata", getPlayerName__15tAIUnknownTablei);
#ifdef SKIP_ASM
char* tAIUnknownTable::getPlayerName(int id)
{
    return Slots[findSlot(id)].Name;
}
#endif

INCLUDE_ASM("main/gamedata", setSlotId__15tAIUnknownTableii);
#ifdef SKIP_ASM
void tAIUnknownTable::setSlotId(int index, int id)
{
    Slots[index].Id = id;
}
#endif

INCLUDE_ASM("main/gamedata", setPlayerName__15tAIUnknownTableiPCc);
#ifdef SKIP_ASM
// Gives the player with this id a new name, unless the name is empty or blank.
char* tAIUnknownTable::setPlayerName(int id, const char* name)
{
    int slot = findSlot(id);
    char* dest = Slots[slot].Name;
    if (*name == 0) {
        return dest;
    }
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
    tAIUnknownSlotInfo* info = Slots[findSlot(id)].Unknown14;
    return func_0016B1D0(info->Unknown00, info->Unknown10);
}
#endif

INCLUDE_ASM("main/gamedata", func_00164B10__15tAIUnknownTableii);
#ifdef SKIP_ASM
int tAIUnknownTable::func_00164B10(int id, int value)
{
    return func_0016B1D0(Slots[findSlot(id)].Unknown14->Unknown00, value);
}
#endif

INCLUDE_ASM("main/gamedata", func_00164B60__15tAIUnknownTablei);
#ifdef SKIP_ASM
int tAIUnknownTable::func_00164B60(int id)
{
    tAIUnknownSlotInfo* info = Slots[findSlot(id)].Unknown14;
    return func_0016B1F8(info->Unknown00, info->Unknown0C);
}
#endif

INCLUDE_ASM("main/gamedata", func_00164BA8__15tAIUnknownTableii);
#ifdef SKIP_ASM
int tAIUnknownTable::func_00164BA8(int id, int value)
{
    return func_0016B1F8(Slots[findSlot(id)].Unknown14->Unknown00, value);
}
#endif

INCLUDE_ASM("main/gamedata", func_00164BF8__15tAIUnknownTablei);
#ifdef SKIP_ASM
int tAIUnknownTable::func_00164BF8(int id)
{
    tAIUnknownSlotInfo* info = Slots[findSlot(id)].Unknown14;
    return func_0016B220(info->Unknown00, info->Unknown0C);
}
#endif

INCLUDE_ASM("main/gamedata", func_00164C40__15tAIUnknownTableii);
#ifdef SKIP_ASM
int tAIUnknownTable::func_00164C40(int id, int value)
{
    return func_0016B220(Slots[findSlot(id)].Unknown14->Unknown00, value);
}
#endif

INCLUDE_ASM("main/gamedata", func_00164C90__15tAIUnknownTablei);
#ifdef SKIP_ASM
int tAIUnknownTable::func_00164C90(int id)
{
    tAIUnknownSlotInfo* info = Slots[findSlot(id)].Unknown14;
    return func_0016B248(info->Unknown00, info->Unknown0C);
}
#endif

INCLUDE_ASM("main/gamedata", func_00164CD8__15tAIUnknownTableii);
#ifdef SKIP_ASM
int tAIUnknownTable::func_00164CD8(int id, int value)
{
    return func_0016B248(Slots[findSlot(id)].Unknown14->Unknown00, value);
}
#endif

INCLUDE_ASM("main/gamedata", func_00164D28__15tAIUnknownTablei);
#ifdef SKIP_ASM
int tAIUnknownTable::func_00164D28(int id)
{
    tAIUnknownSlotInfo* info = Slots[findSlot(id)].Unknown14;
    return func_0016B270(info->Unknown00, info->Unknown0C);
}
#endif

INCLUDE_ASM("main/gamedata", func_00164D70__15tAIUnknownTableii);
#ifdef SKIP_ASM
int tAIUnknownTable::func_00164D70(int id, int value)
{
    return func_0016B270(Slots[findSlot(id)].Unknown14->Unknown00, value);
}
#endif

INCLUDE_ASM("main/gamedata", func_00164DC0__15tAIUnknownTablei);
#ifdef SKIP_ASM
int tAIUnknownTable::func_00164DC0(int id)
{
    return Slots[findSlot(id)].Unknown14->Unknown0C;
}
#endif

INCLUDE_ASM("main/gamedata", func_00164DF8__15tAIUnknownTableii);
#ifdef SKIP_ASM
void tAIUnknownTable::func_00164DF8(int id, int value)
{
    Slots[findSlot(id)].Unknown14->Unknown0C = value;
}
#endif

INCLUDE_ASM("main/gamedata", getBoard__15tAIUnknownTablei);
#ifdef SKIP_ASM
int tAIUnknownTable::getBoard(int id)
{
    return Slots[findSlot(id)].Unknown14->Unknown10;
}
#endif

INCLUDE_ASM("main/gamedata", setBoard__15tAIUnknownTableii);
#ifdef SKIP_ASM
void tAIUnknownTable::setBoard(int id, int value)
{
    Slots[findSlot(id)].Unknown14->Unknown10 = value;
}
#endif

INCLUDE_ASM("main/gamedata", func_00164EC0__15tAIUnknownTablei);
#ifdef SKIP_ASM
int tAIUnknownTable::func_00164EC0(int id)
{
    return Slots[findSlot(id)].Unknown14->Unknown08;
}
#endif

INCLUDE_ASM("main/gamedata", func_00164EF8__15tAIUnknownTableii);
#ifdef SKIP_ASM
void tAIUnknownTable::func_00164EF8(int id, int value)
{
    Slots[findSlot(id)].Unknown14->Unknown08 = value;
}
#endif

INCLUDE_ASM("main/gamedata", func_00164F40__15tAIUnknownTablei);
#ifdef SKIP_ASM
bool tAIUnknownTable::func_00164F40(int id)
{
    return Slots[findSlot(id)].Unknown14->Unknown04;
}
#endif

INCLUDE_ASM("main/gamedata", func_00164F78__15tAIUnknownTableib);
#ifdef SKIP_ASM
void tAIUnknownTable::func_00164F78(int id, bool value)
{
    Slots[findSlot(id)].Unknown14->Unknown04 = value;
}
#endif

INCLUDE_ASM("main/gamedata", endRace__15tAIUnknownTable);
#ifdef SKIP_ASM
// Descriptive names. The three record lists of a course (tAIUnknownRecord150). An enum: with an int here the stores into the
// list below come in another order than retail's.
enum tRecordList {
    kRecordList_A,
    kRecordList_B,
    kRecordList_C
};

// Descriptive member names. A course record that a rider of the race has beaten (unnamed); the list ends with a
// negative rider. Size 0x10.
struct tAIUnknown32ECA0 {
    /* 0x0 */ int Rider;
    /* 0x4 */ tRecordList Kind; // the list it is in
    /* 0x8 */ tAIUnknownCoursePart* Part;
    /* 0xC */ tAIUnknownCourseEntry* Entry;
};
extern tAIUnknown32ECA0 D_0032ECA0[5];

// Puts an entry in the list where its value belongs; 0 when it isn't good enough.
tAIUnknownCourseEntry* insertRecord(tAIUnknownCoursePart* part, int value, const tAIUnknownCourseEntry* entry);

// Ends a race: enters the riders of the players in the course's record lists.
void tAIUnknownTable::endRace()
{
    int i;
    if (Roster.Unknown320 == 3 || Roster.Unknown320 == 5) {
        for (i = 0; i < Roster.Count; i++) {
            cBoarder* rider = cAppMan::TheAppMan->Unknown730->getRider(i);
            if (Roster.Entries[i].Unknown65 >= 0 && rider->Unknown418 <= 0) {
                clearNew(Roster.Entries[i].Unknown65);
            }
        }
    }
    Unknown320C.func_0016BCB0();
    setupStatPoints();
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
                int slot = findSlot(rider->Unknown65);
                libc__strcpy_newlib_(entry.Unknown00, getPlayerName(rider->Unknown65));
                entry.Unknown0C = Slots[slot].Unknown14->Unknown00;
                tAIUnknownCourseEntry* added =
                    insertRecord(&record->B, Unknown3264.Unknown30[index].Unknown7C, &entry);
                if (added) {
                    D_0032ECA0[count].Rider = rider->Unknown65;
                    D_0032ECA0[count].Kind = kRecordList_B;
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
                int slot = findSlot(rider->Unknown65);
                libc__strcpy_newlib_(entry.Unknown00, getPlayerName(rider->Unknown65));
                entry.Unknown0C = Slots[slot].Unknown14->Unknown00;
                tAIUnknownCourseEntry* added = insertRecord(&record->A, Unknown3264.Unknown18[index], &entry);
                if (added) {
                    D_0032ECA0[count].Rider = rider->Unknown65;
                    D_0032ECA0[count].Kind = kRecordList_A;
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
        int slot = findSlot(rider->Unknown65);
        libc__strcpy_newlib_(entry.Unknown00, getPlayerName(rider->Unknown65));
        entry.Unknown0C = Slots[slot].Unknown14->Unknown00;
        tAIUnknownCourseEntry* added = insertRecord(&record->C, Unknown3264.Unknown18[index], &entry);
        if (added) {
            D_0032ECA0[count].Rider = rider->Unknown65;
            D_0032ECA0[count].Kind = kRecordList_C;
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

INCLUDE_ASM("main/gamedata", clearNew__15tAIUnknownTablei);
#ifdef SKIP_ASM
void tAIUnknownTable::clearNew(int id)
{
    if (id < 0) {
        return;
    }
    int i = findSlot(id);
    if (Slots[i].Id < 0) {
        return;
    }
    Slots[i].Unknown18->Unknown1C &= ~Slots[i].Unknown10;
    Slots[i].Unknown10 = 0;
}
#endif

INCLUDE_ASM("main/gamedata", fillStats__15tAIUnknownTableP19tAIUnknownTableSlotP10tBoardInfoP10tRiderStat);
#ifdef SKIP_ASM
void tAIUnknownTable::fillStats(tAIUnknownTableSlot* slot, tBoardInfo* board, tRiderStat* stats)
{
    int index = findSlot(slot->Id);
    tAIUnknownSlotExtra* extra = slot->Unknown18;
    for (int i = 0; i < 4; i++) {
        int bonus = static_cast<int>(board->Bonuses[i] * 0.1f);
        stats[i].Unknown00 = MinStats[index][i];
        stats[i].Unknown04 = extra->Stats[i];
        stats[i].BoardBonus = bonus;
        stats[i].Total = MaxStats[index][i] + stats[i].BoardBonus;
        if (D_003352AC) {
            stats[i].Unknown04 = MaxStats[index][i];
        }
    }
}
#endif

INCLUDE_ASM("main/gamedata", setupEvent__15tAIUnknownTable);
#ifdef SKIP_ASM
void tAIUnknownTable::setupEvent()
{
    MEM_fill(&Unknown3264, 0, sizeof(Unknown3264));
    switch (Roster.Unknown320) {
    case 4:
    case 5:
        Unknown320C.setup();
        break;
    case 2:
        setupRace();
        break;
    case 7:
        func_00166450();
        break;
    case 6:
        setupPractice();
        break;
    case 8:
        func_00165A40();
        break;
    case 9:
        setupComputers();
        break;
    case 0:
        Roster.Count = 6;
        setupRace();
        break;
    case 3:
        setupVersus();
        break;
    default:
        setupVersus();
        break;
    }
}
#endif

INCLUDE_ASM("main/gamedata", resetRecord__15tAIUnknownTableP16tAIUnknown331EA8P18tAIUnknownRecord14);
#ifdef SKIP_ASM
void tAIUnknownTable::resetRecord(tAIUnknown331EA8* src, tAIUnknownRecord14* out)
{
    out->Unknown00 = src->Unknown00;
    out->Unknown04 = src->Unknown28;
    out->Unknown08 = src->Unknown30;
    out->Unknown10 = static_cast<tEntryValue>(0);
    out->Unknown0C = static_cast<tEntryValue>(0);
}
#endif

INCLUDE_ASM("main/gamedata", setupSingle__15tAIUnknownTable);
#ifdef SKIP_ASM
void tAIUnknownTable::setupSingle()
{
    Roster.Unknown330 = 3;
    for (int i = 0; i < 4; i++) {
        if (Slots[i].Id >= 0) {
            Slots[i].Unknown04 = Options.Unknown1684[Slots[i].Id];
            setupPlayer(&Slots[i], &Roster.Entries[0]);
            Roster.Count = 1;
            break;
        }
    }
    gpAggressionManager->setupRoster(Roster.Count, Roster.Entries, Slots);
    D_0032ECF0.func_00168720(Roster.Entries[0].Unknown38, Roster.Unknown31C, Roster.Unknown320, 3);
    D_0032ECF0.func_00168B88(&Roster);
}
#endif

INCLUDE_ASM("main/gamedata", setupPractice__15tAIUnknownTable);
#ifdef SKIP_ASM
// As setupSingle, but the rider starts with middling stats and none of his unlocked record.
void tAIUnknownTable::setupPractice()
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
            setupPlayer(&Slots[i], &Roster.Entries[0]);
            Slots[i].Unknown14->Unknown10 = saved;
            *Slots[i].Unknown18 = extra;
            break;
        }
    }
    Roster.Count = 1;
    gpAggressionManager->setupRoster(Roster.Count, Roster.Entries, Slots);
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
        setupComputer(&gRiderRecords[riders[i]], 0, &Roster.Entries[i]);
    }
    gpAggressionManager->setupRoster(Roster.Count, Roster.Entries, Slots);
    D_0032ECF0.func_00168720(Roster.Entries[0].Unknown38, Roster.Unknown31C, Roster.Unknown320, 3);
    D_0032ECF0.func_00168B88(&Roster);
}
#endif

INCLUDE_ASM("main/gamedata", setupComputers__15tAIUnknownTable);
#ifdef SKIP_ASM
// The same with as many riders as the options ask for.
void tAIUnknownTable::setupComputers()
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
        setupComputer(&gRiderRecords[riders[i]], 0, &Roster.Entries[i]);
    }
    gpAggressionManager->setupRoster(Roster.Count, Roster.Entries, Slots);
    D_0032ECF0.func_00168720(Roster.Entries[0].Unknown38, Roster.Unknown31C, Roster.Unknown320, 3);
    D_0032ECF0.func_00168B88(&Roster);
}
#endif

INCLUDE_ASM("main/gamedata", setupRace__15tAIUnknownTable);
#ifdef SKIP_ASM
// Fills the roster for a race: the players' riders, then their rivals, then others at random, in a random order.
void tAIUnknownTable::setupRace()
{
    tRiderId riders[6];
    int slots[6];
    tAIUnknownSlotExtra* extra = 0;
    int used = 0;
    int count = 0;
    Roster.Unknown330 = 3;
    for (int i = 0; i < 6; i++) {
        riders[i] = RIDER_COUNT;
        slots[i] = -1;
    }
    for (int i = 0; i < 4 && count != Roster.Count; i++) {
        if (Slots[i].Id >= 0) {
            riders[count] = Slots[i].Unknown14->Unknown00;
            slots[count] = i;
            used |= 1 << riders[count];
            extra = Slots[i].Unknown18;
            count++;
        }
    }
    if (riders[0] == 12) {
        riders[0] = static_cast<tRiderId>(BXrand() % 12);
        used |= 1 << riders[0];
        count++;
    }
    D_0032ECF0.func_00168720(riders[0], Roster.Unknown31C, Roster.Unknown320, 3);
    tRaceRivals* rivals = D_0032ECF0.getRivals();
    for (int i = 0; i < 5 && count != Roster.Count; i++) {
        if (rivals->Riders[i] != 12 && !((used >> rivals->Riders[i]) & 1)) {
            riders[count] = rivals->Riders[i];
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
            tRiderId rider = RIDER_COUNT;
            for (int i = 0; i < 12; i++) {
                if (weights[i] > most) {
                    most = weights[i];
                    rider = static_cast<tRiderId>(i);
                }
            }
            weights[rider] = -1;
            riders[count] = rider;
            count++;
        }
    }
    if (Roster.Count >= 2) {
        tRiderId first = riders[0];
        tRiderId rider;
        int slot;
        for (int i = 0; i < Roster.Count; i++) {
            int j = BXrand() % Roster.Count;
            {
                slot = slots[j];
                rider = riders[j];
                int otherSlot = slots[i];
                tRiderId otherRider = riders[i];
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
                slot = slots[1];
                rider = riders[1];
                int otherSlot = slots[place];
                tRiderId otherRider = riders[place];
                slots[1] = otherSlot;
                riders[1] = otherRider;
                slots[place] = slot;
                riders[place] = rider;
            }
            place = 1;
        }
        if (rivals->Riders[0] != 12) {
            int other = -1;
            for (int i = 0; i < Roster.Count && other == -1; i++) {
                if (riders[i] == rivals->Riders[0]) {
                    other = i;
                }
            }
            if (other >= 0) {
                if (place == 0) {
                    if (other == 1) {
                        other = 0;
                    }
                    {
                        slot = slots[0];
                        rider = riders[0];
                        int otherSlot = slots[1];
                        tRiderId otherRider = riders[1];
                        slots[0] = otherSlot;
                        riders[0] = otherRider;
                        slots[1] = slot;
                        riders[1] = rider;
                    }
                    place = 1;
                }
                {
                    slot = slots[place - 1];
                    rider = riders[place - 1];
                    int otherSlot = slots[other];
                    tRiderId otherRider = riders[other];
                    slots[place - 1] = otherSlot;
                    riders[place - 1] = otherRider;
                    slots[other] = slot;
                    riders[other] = rider;
                }
            }
        }
        if (rivals->Riders[1] != 12) {
            int other = -1;
            for (int i = 0; i < Roster.Count && other == -1; i++) {
                if (riders[i] == rivals->Riders[1]) {
                    other = i;
                }
            }
            if (other >= 0) {
                if (place == Roster.Count - 1) {
                    if (other == Roster.Count - 2) {
                        other = place;
                    }
                    {
                        slot = slots[place];
                        rider = riders[place];
                        int otherSlot = slots[Roster.Count - 2];
                        tRiderId otherRider = riders[Roster.Count - 2];
                        slots[place] = otherSlot;
                        riders[place] = otherRider;
                        slots[Roster.Count - 2] = slot;
                        riders[Roster.Count - 2] = rider;
                    }
                    place = Roster.Count - 2;
                }
                {
                    slot = slots[place + 1];
                    rider = riders[place + 1];
                    int otherSlot = slots[other];
                    tRiderId otherRider = riders[other];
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
        tRiderId rider = riders[i];
        if (slot < 0) {
            if (extra) {
                setupComputer(&gRiderRecords[rider], &extra->Values[rider], &Roster.Entries[i]);
            } else {
                setupComputer(&gRiderRecords[rider], 0, &Roster.Entries[i]);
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
            setupPlayer(&Slots[slot], &Roster.Entries[i]);
            Slots[slot].Unknown14->Unknown0C = outfit;
        }
    }
    D_0032ECF0.func_00168B88(&Roster);
    gpAggressionManager->setupRoster(Roster.Count, Roster.Entries, Slots);
}
#endif

INCLUDE_ASM("main/gamedata", func_00166450__15tAIUnknownTable);
#ifdef SKIP_ASM
void tAIUnknownTable::func_00166450()
{
    setupVersus();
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

INCLUDE_ASM("main/gamedata", setupVersus__15tAIUnknownTable);
#ifdef SKIP_ASM
void tAIUnknownTable::setupVersus()
{
    Roster.Count = 0;
    for (int i = 0; i < 4; i++) {
        if (Slots[i].Id >= 0) {
            Roster.Count++;
        }
    }
    setupRace();
}
#endif

INCLUDE_ASM("main/gamedata", getLastRider__15tAIUnknownTablei);
#ifdef SKIP_ASM
int tAIUnknownTable::getLastRider(int id)
{
    if (id < 0) {
        return 12;
    }
    int i = findSlot(id);
    if (Slots[i].Unknown08 != id) {
        return -1;
    }
    return Slots[i].Unknown30.Unknown00;
}
#endif

INCLUDE_ASM("main/gamedata", findSlot__15tAIUnknownTablei);
#ifdef SKIP_ASM
int tAIUnknownTable::findSlot(int id)
{
    for (int i = 0; i < 4; i++) {
        if (Slots[i].Id == id) {
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("main/gamedata", getSlotId__15tAIUnknownTablei);
#ifdef SKIP_ASM
char tAIUnknownTable::getSlotId(int index)
{
    return Slots[index].Id;
}
#endif

INCLUDE_ASM("main/gamedata", findEntry__15tAIUnknownTablei);
#ifdef SKIP_ASM
int tAIUnknownTable::findEntry(int index)
{
    int id = getSlotId(index);
    for (int i = 0; i < Roster.Count; i++) {
        if (Roster.Entries[i].Unknown65 == id) {
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("main/gamedata", resetProgress__15tAIUnknownTablei);
#ifdef SKIP_ASM
// Gives a rider's saved record its starting values.
void tAIUnknownTable::resetProgress(int index)
{
    resetRecord(&gRiderRecords[index], &Options.Records[index]);
    tAIUnknownSlotExtra* extra = &Options.Unknown00F8[index];
    for (int i = 0; i < 13; i++) {
        extra->Unknown24[i].C = 0;
        extra->Unknown24[i].D = 0;
        extra->Unknown24[i].B = 3;
        extra->Unknown24[i].A = 3;
    }
    extra->Unknown24[0].C = 1;
    extra->Unknown24[0].D = 1;
    extra->Unknown04 = 0;
    extra->Unknown08 = 0;
    extra->ScaledPoints = 0;
    extra->Unknown58 = 0;
    extra->Unknown5C = 0;
    for (int i = 0; i < 12; i++) {
        if (riderBoard(index, i).Unknown0C == 0) {
            extra->Unknown58 |= 1 << i;
        }
    }
    extra->Unknown5C = 1;
    averageStats(extra->ScaledStats, gRiderRecords[index].Unknown0C);
    for (int i = 0; i < 4; i++) {
        extra->Stats[i] = static_cast<int>(extra->ScaledStats[i] * 0.4f + 0.5f);
    }
    for (int i = 0; i < 12; i++) {
        extra->Values[i].Unknown00 = 0;
        extra->Values[i].Unknown04 = gpAggressionManager->func_00167DA0(i, index);
    }
    Unknown3258 = 1;
}
#endif

INCLUDE_ASM("main/gamedata", allocReplayFile__15tAIUnknownTable);
#ifdef SKIP_ASM
void tAIUnknownTable::allocReplayFile()
{
    Unknown3700 = 0x80000;
    Unknown36FC = REAL__MEM_alloc("Replay load", 0x80000, 0x10);
}
#endif
