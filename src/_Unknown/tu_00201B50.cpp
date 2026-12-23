#include "common.h"

struct tUnknown341CE8 {
    const char* Unknown0;
    const char* Unknown4;
};
#ifdef SKIP_ASM
#include "gamedelete.h"
#endif
#ifdef SKIP_ASM
#include "_Unknown/tu_00201B50.h"
#include "ai/ai.h"
#include "main/gamedata.h"
#include "string.h"
// The interface colours this file's static initialiser sets up (0x002023A8).
#include "ui/overlaycolours.h"

extern const char* D_003419C8[];
extern const char* D_00341A00[];
extern const char* D_00341F98;
extern tUnknown341CE8 D_00341CE8[];
extern tUnknown341CE8 D_00341A38[];
extern const char* D_00341D50[];
void func_002070E8(cAIUnknown79C* model);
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
            if (flags.has8()) {
                slot->CharacterFiles[0] = Unknown08->func_0023C210(D_003419C8[entry->Unknown50], 0x10, 0, 0);
                slot->CharacterFiles[1] = Unknown08->func_0023C210(D_00341A00[entry->Unknown58], 0x10, 0, 0);
            }
            if (flags.has9()) {
                if (Unknown0C) {
                    slot->CharacterFiles[2] = Unknown0C->func_0023C210(D_00341F98, 0x10, 0, 0);
                } else {
                    slot->CharacterFiles[2] = Unknown08->func_0023C210(D_00341F98, 0x10, 0, 0);
                }
            }
            if (flags.has12()) {
                slot->BoardFiles[0] = Unknown10->func_0023C210(D_00341CE8[entry->Unknown54].Unknown0, 0x10, 0, 0);
                slot->BoardFiles[1] = Unknown10->func_0023C210(D_00341CE8[entry->Unknown54].Unknown4, 0x10, 0, 0);
            }
            if (flags.has11()) {
                slot->BoardFiles[2] = Unknown10->func_0023C210(D_00341A38[entry->Unknown4C].Unknown0, 0x10, 0, 0);
                slot->BoardFiles[3] = Unknown10->func_0023C210(D_00341A38[entry->Unknown4C].Unknown4, 0x10, 0, 0);
            }
            if (flags.has10()) {
                slot->BoardFiles[4] = Unknown10->func_0023C210(D_00341D50[entry->Unknown48], 0x10, 0, 0);
            }
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00201B50", func_002021F8__13cAsyncBdrLoadi);
#ifdef SKIP_ASM
void cAsyncBdrLoad::func_002021F8(int index)
{
    tBdrLoadSlot* slot = &Slots[index];
    cBoarder* rider = slot->Boarder;
    for (int i = 0; i < 3; i++) {
        if (slot->CharacterFiles[i] >= 0) {
            if (Unknown0C && i == 2) {
                slot->CharacterData[2] = Unknown0C->func_0023C398(slot->CharacterFiles[2], 0x10);
            } else {
                slot->CharacterData[i] = Unknown08->func_0023C398(slot->CharacterFiles[i], 0x10);
            }
        } else {
            slot->CharacterData[i] = 0;
        }
    }
    for (int i = 0; i < 5; i++) {
        if (slot->BoardFiles[i] >= 0) {
            slot->BoardData[i] = Unknown10->func_0023C398(slot->BoardFiles[i], 0x10);
        } else {
            slot->BoardData[i] = 0;
        }
    }
    if (rider->Unknown79C.isLoaded()) {
        if (slot->Flags.has8()) {
            rider->func_00116A18(!slot->Flags.Unknown13);
        } else if (slot->Flags.has9()) {
            func_002070E8(&rider->Unknown79C);
        }
    }
    func_00201138(slot);
}
#endif

INCLUDE_ASM("_Unknown/tu_00201B50", _GLOBAL_$I$__13cAsyncBdrLoad);

INCLUDE_RODATA("_Unknown/tu_00201B50", _vt$13cAsyncBdrLoad);

INCLUDE_ASM("_Unknown/tu_00201B50", __tf13cAsyncBdrLoad);

INCLUDE_ASM("_Unknown/tu_00201B50", _$_8cBdrLoad);
#ifdef SKIP_ASM
cBdrLoad::~cBdrLoad()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00201B50", __tf8cBdrLoad);

INCLUDE_ASM("_Unknown/tu_00201B50", func_002024E0);

// The unit's initialised data. It follows the functions: GCC names the static initialiser after the first global
// that a file defines, and retail's is named after a function.
extern const char D_0039B730[];
extern const char D_0039B750[];
extern const char D_0039B770[];
extern const char D_0039B790[];
extern const char D_0039B7B0[];
extern const char D_0039B7D0[];
extern const char D_0039B7F0[];
extern const char D_0039B810[];
extern const char D_0039B830[];
extern const char D_0039B850[];
extern const char D_0039B870[];
extern const char D_0039B890[];
extern const char D_0039B8B0[];
extern const char D_0039B8D0[];
extern const char D_0039B8F0[];
extern const char D_0039B910[];
extern const char D_0039B930[];
extern const char D_0039B950[];
extern const char D_0039B970[];
extern const char D_0039B990[];
extern const char D_0039B9B0[];
extern const char D_0039B9D0[];
extern const char D_0039B9F0[];
extern const char D_0039BA10[];
extern const char D_0039BA30[];
extern const char D_0039BA50[];
extern const char D_0039BA70[];
extern const char D_0039BA90[];
extern const char D_0039BAB0[];
extern const char D_0039BAD0[];
extern const char D_0039BAF0[];
extern const char D_0039BB10[];
extern const char D_0039BB30[];
extern const char D_0039BB50[];
extern const char D_0039BB70[];
extern const char D_0039BB90[];
extern const char D_0039BBB0[];
extern const char D_0039BBD0[];
extern const char D_0039BBF0[];
extern const char D_0039BC10[];
extern const char D_0039BC30[];
extern const char D_0039BC50[];
extern const char D_0039BC70[];
extern const char D_0039BC90[];
extern const char D_0039BCB0[];
extern const char D_0039BCD0[];
extern const char D_0039BCF0[];
extern const char D_0039BD10[];
extern const char D_0039BD30[];
extern const char D_0039BD50[];
extern const char D_0039BD70[];
extern const char D_0039BD90[];
extern const char D_0039BDB0[];
extern const char D_0039BDD0[];
extern const char D_0039BDF0[];
extern const char D_0039BE10[];
extern const char D_0039BE30[];
extern const char D_0039BE50[];
extern const char D_0039BE70[];
extern const char D_0039BE90[];
extern const char D_0039BEB0[];
extern const char D_0039BED0[];
extern const char D_0039BEF0[];
extern const char D_0039BF10[];
extern const char D_0039BF30[];
extern const char D_0039BF50[];
extern const char D_0039BF70[];
extern const char D_0039BF90[];
extern const char D_0039BFB0[];
extern const char D_0039BFD0[];
extern const char D_0039BFF0[];
extern const char D_0039C010[];
extern const char D_0039C030[];
extern const char D_0039C048[];
extern const char D_0039C060[];
extern const char D_0039C078[];
extern const char D_0039C090[];
extern const char D_0039C0A8[];
extern const char D_0039C0C0[];
extern const char D_0039C0D8[];
extern const char D_0039C0F0[];
extern const char D_0039C108[];
extern const char D_0039C120[];
extern const char D_0039C138[];
extern const char D_0039C150[];
extern const char D_0039C170[];
extern const char D_0039C190[];
extern const char D_0039C1B0[];
extern const char D_0039C1D0[];
extern const char D_0039C1F0[];
extern const char D_0039C210[];
extern const char D_0039C230[];
extern const char D_0039C250[];
extern const char D_0039C270[];
extern const char D_0039C290[];
extern const char D_0039C2B0[];
extern const char D_0039C2D0[];
extern const char D_0039C2F0[];
extern const char D_0039C310[];
extern const char D_0039C330[];
extern const char D_0039C350[];
extern const char D_0039C370[];
extern const char D_0039C390[];
extern const char D_0039C3B0[];
extern const char D_0039C3D0[];
extern const char D_0039C3F0[];
extern const char D_0039C410[];
extern const char D_0039C430[];
extern const char D_0039C450[];
extern const char D_0039C470[];
extern const char D_0039C490[];
extern const char D_0039C4B0[];
extern const char D_0039C4D0[];
extern const char D_0039C4F0[];
extern const char D_0039C510[];
extern const char D_0039C530[];
extern const char D_0039C550[];
extern const char D_0039C570[];
extern const char D_0039C590[];
extern const char D_0039C5B0[];
extern const char D_0039C5D0[];
extern const char D_0039C5F0[];
extern const char D_0039C610[];
extern const char D_0039C630[];
extern const char D_0039C650[];
extern const char D_0039C670[];
extern const char D_0039C690[];
extern const char D_0039C6B0[];
extern const char D_0039C6D0[];
extern const char D_0039C6F0[];
extern const char D_0039C710[];
extern const char D_0039C730[];
extern const char D_0039C750[];
extern const char D_0039C770[];
extern const char D_0039C790[];
extern const char D_0039C7B0[];
extern const char D_0039C7D0[];
extern const char D_0039C7F0[];
extern const char D_0039C810[];
extern const char D_0039C830[];
extern const char D_0039C850[];
extern const char D_0039C870[];
extern const char D_0039C890[];
extern const char D_0039C8B0[];
extern const char D_0039C8D0[];
extern const char D_0039C8F0[];
extern const char D_0039C910[];
extern const char D_0039C930[];
extern const char D_0039C950[];
extern const char D_0039C970[];
extern const char D_0039C990[];
extern const char D_0039C9B0[];
extern const char D_0039C9D0[];
extern const char D_0039C9F0[];
extern const char D_0039CA08[];
extern const char D_0039CA20[];
extern const char D_0039CA40[];
extern const char D_0039CA60[];
extern const char D_0039CA78[];
extern const char D_0039CA90[];
extern const char D_0039CAA8[];
extern const char D_0039CAC0[];
extern const char D_0039CAE0[];
extern const char D_0039CB00[];
extern const char D_0039CB20[];
extern const char D_0039CB40[];
extern const char D_0039CB60[];
extern const char D_0039CB80[];
extern const char D_0039CBA0[];
extern const char D_0039CBC0[];
extern const char D_0039CBE0[];
extern const char D_0039CC00[];
extern const char D_0039CC18[];
// The files of the board and character models.
tUnknown341CE8 D_00341A38[86] = {
    { D_0039B730, D_0039B750 }, { D_0039B770, D_0039B790 },
    { D_0039B7B0, D_0039B7D0 }, { D_0039B7F0, D_0039B810 },
    { D_0039B830, D_0039B850 }, { D_0039B870, D_0039B890 },
    { D_0039B870, D_0039B890 }, { D_0039B8B0, D_0039B8D0 },
    { D_0039B8F0, D_0039B910 }, { D_0039B930, D_0039B950 },
    { D_0039B970, D_0039B990 }, { D_0039B9B0, D_0039B9D0 },
    { D_0039B9F0, D_0039BA10 }, { D_0039B9F0, D_0039BA10 },
    { D_0039BA30, D_0039BA50 }, { D_0039BA70, D_0039BA90 },
    { D_0039BAB0, D_0039BAD0 }, { D_0039BAF0, D_0039BB10 },
    { D_0039BB30, D_0039BB50 }, { D_0039BB70, D_0039BB90 },
    { D_0039BB70, D_0039BB90 }, { D_0039BBB0, D_0039BBD0 },
    { D_0039BBF0, D_0039BC10 }, { D_0039BC30, D_0039BC50 },
    { D_0039BC70, D_0039BC90 }, { D_0039BCB0, D_0039BCD0 },
    { D_0039BCF0, D_0039BD10 }, { D_0039BCF0, D_0039BD10 },
    { D_0039BD30, D_0039BD50 }, { D_0039BD70, D_0039BD90 },
    { D_0039BDB0, D_0039BDD0 }, { D_0039BDF0, D_0039BE10 },
    { D_0039BE30, D_0039BE50 }, { D_0039BE70, D_0039BE90 },
    { D_0039BE70, D_0039BE90 }, { D_0039BEB0, D_0039BED0 },
    { D_0039BEF0, D_0039BF10 }, { D_0039BF30, D_0039BF50 },
    { D_0039BF70, D_0039BF90 }, { D_0039BFB0, D_0039BFD0 },
    { D_0039BFF0, D_0039C010 }, { D_0039BFF0, D_0039C010 },
    { D_0039C030, D_0039C048 }, { D_0039C060, D_0039C078 },
    { D_0039C090, D_0039C0A8 }, { D_0039C0C0, D_0039C0D8 },
    { D_0039C0F0, D_0039C108 }, { D_0039C120, D_0039C138 },
    { D_0039C120, D_0039C138 }, { D_0039C150, D_0039C170 },
    { D_0039C190, D_0039C1B0 }, { D_0039C1D0, D_0039C1F0 },
    { D_0039C210, D_0039C230 }, { D_0039C250, D_0039C270 },
    { D_0039C290, D_0039C2B0 }, { D_0039C290, D_0039C2B0 },
    { D_0039C2D0, D_0039C2F0 }, { D_0039C310, D_0039C330 },
    { D_0039C350, D_0039C370 }, { D_0039C390, D_0039C3B0 },
    { D_0039C3D0, D_0039C3F0 }, { D_0039C410, D_0039C430 },
    { D_0039C410, D_0039C430 }, { D_0039C450, D_0039C470 },
    { D_0039C490, D_0039C4B0 }, { D_0039C4D0, D_0039C4F0 },
    { D_0039C510, D_0039C530 }, { D_0039C550, D_0039C570 },
    { D_0039C590, D_0039C5B0 }, { D_0039C590, D_0039C5B0 },
    { D_0039C5D0, D_0039C5F0 }, { D_0039C610, D_0039C630 },
    { D_0039C650, D_0039C670 }, { D_0039C690, D_0039C6B0 },
    { D_0039C6D0, D_0039C6F0 }, { D_0039C710, D_0039C730 },
    { D_0039C710, D_0039C730 }, { D_0039C750, D_0039C770 },
    { D_0039C790, D_0039C7B0 }, { D_0039C7D0, D_0039C7F0 },
    { D_0039C810, D_0039C830 }, { D_0039C850, D_0039C870 },
    { D_0039C890, D_0039C8B0 }, { D_0039C890, D_0039C8B0 },
    { D_0039C8D0, D_0039C8F0 }, { D_0039C910, D_0039C170 }
};
tUnknown341CE8 D_00341CE8[13] = {
    { D_0039C930, D_0039C950 }, { D_0039C970, D_0039C990 },
    { D_0039C9B0, D_0039C9D0 }, { D_0039C9F0, D_0039CA08 },
    { D_0039CA20, D_0039CA40 }, { D_0039CA60, D_0039CA78 },
    { D_0039CA90, D_0039CAA8 }, { D_0039CAC0, D_0039CAE0 },
    { D_0039CB00, D_0039CB20 }, { D_0039CB40, D_0039CB60 },
    { D_0039CB80, D_0039CBA0 }, { D_0039CBC0, D_0039CBE0 },
    { D_0039CC00, D_0039CC18 }
};

// The unit's .data, at the end of the file (doc/data_sections.md).
#include "_Unknown/tu_00201B50_data.inc"

INCLUDE_RODATA("_Unknown/tu_00201B50", D_0039E280);

