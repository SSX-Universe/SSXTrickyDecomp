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
extern tUnknown341CE8 kBoardModelFiles[];
extern const char* D_00341D50[];
void resetBoards(cAIUnknown79C* model);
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
            cancel(i);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00201B50", func_00201C10__13cAsyncBdrLoadP13cAsyncBigFileT1T1);
#ifdef SKIP_ASM
void cAsyncBdrLoad::func_00201C10(cAsyncBigFile* characters, cAsyncBigFile* bodies, cAsyncBigFile* boards)
{
    CharacterArchive = characters;
    BodyArchive = bodies;
    BoardArchive = boards;
}
#endif

INCLUDE_ASM("_Unknown/tu_00201B50", cancel__13cAsyncBdrLoadi);
#ifdef SKIP_ASM
void cAsyncBdrLoad::cancel(int index)
{
    tBdrLoadSlot* slot = &Slots[index];
    for (int i = 0; i < 3; i++) {
        if (slot->CharacterFiles[i] >= 0) {
            if (BodyArchive && i == 2) {
                BodyArchive->releaseFile(slot->CharacterFiles[2]);
            } else {
                CharacterArchive->releaseFile(slot->CharacterFiles[i]);
            }
        }
    }
    for (int i = 0; i < 5; i++) {
        if (slot->BoardFiles[i] >= 0) {
            BoardArchive->releaseFile(slot->BoardFiles[i]);
        }
    }
    slot->State = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00201B50", isLoaded__13cAsyncBdrLoadi);
#ifdef SKIP_ASM
bool cAsyncBdrLoad::isLoaded(int index)
{
    tBdrLoadSlot* slot = &Slots[index];
    if (slot->State == 1) {
        bool loaded = true;
        for (int i = 0; i < 3; i++) {
            if (slot->CharacterFiles[i] >= 0) {
                if (BodyArchive && i == 2) {
                    loaded = BodyArchive->isLoaded(slot->CharacterFiles[2]);
                } else {
                    loaded = CharacterArchive->isLoaded(slot->CharacterFiles[i]);
                }
                if (!loaded) {
                    break;
                }
            }
        }
        if (loaded) {
            for (int i = 0; i < 5; i++) {
                if (slot->BoardFiles[i] >= 0) {
                    loaded = BoardArchive->isLoaded(slot->BoardFiles[i]);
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

INCLUDE_ASM("_Unknown/tu_00201B50", startLoad__13cAsyncBdrLoadP8cBoarderiG14tUnknown201A98);
#ifdef SKIP_ASM
int cAsyncBdrLoad::startLoad(cBoarder* rider, int arg, tUnknown201A98 flags)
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
                slot->CharacterFiles[0] = CharacterArchive->requestFile(D_003419C8[entry->Unknown50], 0x10, 0, 0);
                slot->CharacterFiles[1] = CharacterArchive->requestFile(D_00341A00[entry->Unknown58], 0x10, 0, 0);
            }
            if (flags.has9()) {
                if (BodyArchive) {
                    slot->CharacterFiles[2] = BodyArchive->requestFile(D_00341F98, 0x10, 0, 0);
                } else {
                    slot->CharacterFiles[2] = CharacterArchive->requestFile(D_00341F98, 0x10, 0, 0);
                }
            }
            if (flags.has12()) {
                slot->BoardFiles[0] = BoardArchive->requestFile(D_00341CE8[entry->Unknown54].Unknown0, 0x10, 0, 0);
                slot->BoardFiles[1] = BoardArchive->requestFile(D_00341CE8[entry->Unknown54].Unknown4, 0x10, 0, 0);
            }
            if (flags.has11()) {
                slot->BoardFiles[2] = BoardArchive->requestFile(kBoardModelFiles[entry->Unknown4C].Unknown0, 0x10, 0, 0);
                slot->BoardFiles[3] = BoardArchive->requestFile(kBoardModelFiles[entry->Unknown4C].Unknown4, 0x10, 0, 0);
            }
            if (flags.has10()) {
                slot->BoardFiles[4] = BoardArchive->requestFile(D_00341D50[entry->Unknown48], 0x10, 0, 0);
            }
            return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00201B50", finishLoad__13cAsyncBdrLoadi);
#ifdef SKIP_ASM
void cAsyncBdrLoad::finishLoad(int index)
{
    tBdrLoadSlot* slot = &Slots[index];
    cBoarder* rider = slot->Boarder;
    for (int i = 0; i < 3; i++) {
        if (slot->CharacterFiles[i] >= 0) {
            if (BodyArchive && i == 2) {
                slot->CharacterData[2] = BodyArchive->getFile(slot->CharacterFiles[2], 0x10);
            } else {
                slot->CharacterData[i] = CharacterArchive->getFile(slot->CharacterFiles[i], 0x10);
            }
        } else {
            slot->CharacterData[i] = 0;
        }
    }
    for (int i = 0; i < 5; i++) {
        if (slot->BoardFiles[i] >= 0) {
            slot->BoardData[i] = BoardArchive->getFile(slot->BoardFiles[i], 0x10);
        } else {
            slot->BoardData[i] = 0;
        }
    }
    if (rider->Unknown79C.isLoaded()) {
        if (slot->Flags.has8()) {
            rider->func_00116A18(!slot->Flags.Unknown13);
        } else if (slot->Flags.has9()) {
            resetBoards(&rider->Unknown79C);
        }
    }
    buildBoarder(slot);
}
#endif

INCLUDE_ASM("_Unknown/tu_00201B50", _GLOBAL_$I$__13cAsyncBdrLoad);

INCLUDE_RODATA("_Unknown/tu_00201B50", _vt$13cAsyncBdrLoad);

INCLUDE_ASM("_Unknown/tu_00201B50", __tf13cAsyncBdrLoad);

INCLUDE_ASM("_Unknown/tu_00201B50", _$_8cBdrLoad);

INCLUDE_ASM("_Unknown/tu_00201B50", __tf8cBdrLoad);

INCLUDE_ASM("_Unknown/tu_00201B50", func_002024E0);

INCLUDE_RODATA("_Unknown/tu_00201B50", D_0039E280);
