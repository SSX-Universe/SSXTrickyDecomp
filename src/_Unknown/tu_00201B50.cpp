#include "common.h"
#ifdef SKIP_ASM
#ifdef SKIP_ASM
#include "_Unknown/tu_00201B50.h"
#include "ai/ai.h"
#include "main/gamedata.h"
#include "string.h"

struct tUnknown341CE8 {
    const char* Unknown0;
    const char* Unknown4;
};
extern const char* D_003419C8[];
extern const char* D_00341A00[];
extern const char* D_00341F98;
extern tUnknown341CE8 D_00341CE8[];
extern tUnknown341CE8 D_00341A38[];
extern const char* D_00341D50[];
void func_002070E8(cAIUnknown79C* model);
#endif
#endif

INCLUDE_ASM("_Unknown/tu_00201B50", __13cAsyncBdrLoad);
#ifdef SKIP_ASM
cAsyncBdrLoad::cAsyncBdrLoad()
{
    for (int i = 0; i < 12; i++) {
        Slots[i].State = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00201B50", _$_13cAsyncBdrLoad);
#ifdef SKIP_ASM
cAsyncBdrLoad::~cAsyncBdrLoad()
{
    for (int i = 0; i < 12; i++) {
        if (Slots[i].State) {
            func_00201C20(i);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00201B50", func_00201C10__13cAsyncBdrLoadP13cAsyncBigFileT1T1);
#ifdef SKIP_ASM
void cAsyncBdrLoad::func_00201C10(cAsyncBigFile* characters, cAsyncBigFile* bodies, cAsyncBigFile* boards)
{
    Unknown08 = characters;
    Unknown0C = bodies;
    Unknown10 = boards;
}
#endif

INCLUDE_ASM("_Unknown/tu_00201B50", func_00201C20__13cAsyncBdrLoadi);
#ifdef SKIP_ASM
void cAsyncBdrLoad::func_00201C20(int index)
{
    tBdrLoadSlot* slot = &Slots[index];
    for (int i = 0; i < 3; i++) {
        if (slot->CharacterFiles[i] >= 0) {
            if (Unknown0C && i == 2) {
                Unknown0C->func_0023C8D0(slot->CharacterFiles[2]);
            } else {
                Unknown08->func_0023C8D0(slot->CharacterFiles[i]);
            }
        }
    }
    for (int i = 0; i < 5; i++) {
        if (slot->BoardFiles[i] >= 0) {
            Unknown10->func_0023C8D0(slot->BoardFiles[i]);
        }
    }
    slot->State = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00201B50", func_00201D30__13cAsyncBdrLoadi);
#ifdef SKIP_ASM
bool cAsyncBdrLoad::func_00201D30(int index)
{
    tBdrLoadSlot* slot = &Slots[index];
    if (slot->State == 1) {
        bool loaded = true;
        for (int i = 0; i < 3; i++) {
            if (slot->CharacterFiles[i] >= 0) {
                if (Unknown0C && i == 2) {
                    loaded = Unknown0C->func_0023C370(slot->CharacterFiles[2]);
                } else {
                    loaded = Unknown08->func_0023C370(slot->CharacterFiles[i]);
                }
                if (!loaded) {
                    break;
                }
            }
        }
        if (loaded) {
            for (int i = 0; i < 5; i++) {
                if (slot->BoardFiles[i] >= 0) {
                    loaded = Unknown10->func_0023C370(slot->BoardFiles[i]);
                    if (!loaded) {
                        break;
                    }
                }
            }
        }
        if (!loaded) {
            return false;
        }
        slot->State = 2;
    }
    return true;
}
#endif

INCLUDE_ASM("_Unknown/tu_00201B50", func_00201E68__13cAsyncBdrLoadP8cBoarderiG14tUnknown201A98);
#ifdef SKIP_ASM
int cAsyncBdrLoad::func_00201E68(cBoarder* rider, int arg, tUnknown201A98 flags)
{
    tAIUnknownEntry* entry = rider->Unknown464;
    for (int i = 0; i < 12; i++) {
        tBdrLoadSlot* slot = &Slots[i];
        if (slot->State == 0) {
            MEM_copy(&slot->Flags, &flags, sizeof(flags));
            slot->State = 1;
            slot->Boarder = rider;
            slot->Unknown08 = arg;
            slot->Flags = flags;
            for (int j = 0; j < 3; j++) {
                slot->CharacterFiles[j] = -1;
            }
            for (int j = 0; j < 5; j++) {
                slot->BoardFiles[j] = -1;
            }
            if (flags.getUnknown8()) {
                slot->CharacterFiles[0] = Unknown08->func_0023C210(D_003419C8[entry->Unknown50], 0x10, 0, 0);
                slot->CharacterFiles[1] = Unknown08->func_0023C210(D_00341A00[entry->Unknown58], 0x10, 0, 0);
            }
            if (flags.getUnknown9()) {
                if (Unknown0C) {
                    slot->CharacterFiles[2] = Unknown0C->func_0023C210(D_00341F98, 0x10, 0, 0);
                } else {
                    slot->CharacterFiles[2] = Unknown08->func_0023C210(D_00341F98, 0x10, 0, 0);
                }
            }
            if (flags.getUnknown12()) {
                slot->BoardFiles[0] = Unknown10->func_0023C210(D_00341CE8[entry->Unknown54].Unknown0, 0x10, 0, 0);
                slot->BoardFiles[1] = Unknown10->func_0023C210(D_00341CE8[entry->Unknown54].Unknown4, 0x10, 0, 0);
            }
            if (flags.getUnknown11()) {
                slot->BoardFiles[2] = Unknown10->func_0023C210(D_00341A38[entry->Unknown4C].Unknown0, 0x10, 0, 0);
                slot->BoardFiles[3] = Unknown10->func_0023C210(D_00341A38[entry->Unknown4C].Unknown4, 0x10, 0, 0);
            }
            if (flags.getUnknown10()) {
                slot->BoardFiles[4] = Unknown10->func_0023C210(D_00341D50[entry->Unknown48], 0x10, 0, 0);
            }
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00201B50", func_002021F8);

INCLUDE_ASM("_Unknown/tu_00201B50", func_002023A8);

INCLUDE_ASM("_Unknown/tu_00201B50", __tf13cAsyncBdrLoad);
