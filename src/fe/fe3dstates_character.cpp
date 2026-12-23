// Descriptive file name (the real one isn't known).
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "fe3dstates_character.h"
#endif
#include "fe/fe3dstates_character.h"
#include "fe/fe3dstates_title.h"
#include "realmem.h"
#ifdef SKIP_ASM
// This order: the file's static initialiser builds the record first.
#include "ui/overlaydefaults.h"
#include "video/videostreamman.h"
#include "ui/overlayman_callees.h"
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_002764A0__25cFE3DStateCharacterSelect);
#ifdef SKIP_ASM
// 97.7%, see doc/problematic_functions.md
cFE3DState* cFE3DStateCharacterSelect::func_002764A0()
{
    cFE3DState* next;
    if (D_00337C58->Unknown734->UnknownF0 == 2) {
        next = new ("f3stcharmod", 0) cFE3DStateUserName;
        static_cast<cFE3DStateUserName*>(next)->Unknown6C = 1;
    } else {
        next = new ("f3stcharaccpt", 0) cFE3DStateCharacterAccept;
    }
    next->func_00276448(func_00276440());
    next->func_00276458(func_00276450());
    next->func_00276410(func_00276408());
    return next;
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_00276D78__25cFE3DStateCharacterSelect);
#ifdef SKIP_ASM
void cFE3DStateCharacterSelect::func_00276D78()
{
    for (int i = 0; i < 12; i++) {
        int character = D_00337C58->Unknown734->func_00265788(i);
        Unknown124[i]->unknownSlot31(reinterpret_cast<tAIUnknownSlotInfo*>(&D_0032B390)->func_00163B10(character));
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_00276460__25cFE3DStateCharacterSelect);

INCLUDE_ASM("fe/fe3dstates_character", func_00274DF0__25cFE3DStateCharacterSelectP10cFE3DState);

INCLUDE_ASM("fe/fe3dstates_character", func_00274F18__25cFE3DStateCharacterSelect);
#ifdef SKIP_ASM
void cFE3DStateCharacterSelect::func_00274F18()
{
    cFE3DState::func_00274F18();
    func_00278840(static_cast<cFE3DWidgetUnknown3C*>(Unknown3C)->Unknown140);
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_00278840__25cFE3DStateCharacterSelectP9cListNode);

INCLUDE_ASM("fe/fe3dstates_character", func_00275148__25cFE3DStateCharacterSelect);
#ifdef SKIP_ASM
void cFE3DStateCharacterSelect::func_00275148()
{
    if (Unknown120->Unknown14) {
        if (UnknownC4 == 0) {
            if (UnknownEC->Unknown14) {
                UnknownEC->unknownSlot4(0);
                UnknownE8->unknownSlot4(0);
                for (int i = 0; i < 10; i++) {
                    UnknownF0[i]->unknownSlot4(0);
                    Unknown118->unknownSlot4(0);
                }
                for (int i = 0; i < 4; i++) {
                    reinterpret_cast<cFE3DWidget*>(UnknownC8[i]->Unknown0F0)->unknownSlot4(1);
                    UnknownD8[i]->unknownSlot4(1);
                }
                UnknownC4 = 270;
            } else {
                UnknownEC->unknownSlot4(1);
                UnknownE8->unknownSlot4(1);
                for (int i = 0; i < 10; i++) {
                    UnknownF0[i]->unknownSlot4(1);
                    Unknown118->unknownSlot4(1);
                }
                for (int i = 0; i < 4; i++) {
                    reinterpret_cast<cFE3DWidget*>(UnknownC8[i]->Unknown0F0)->unknownSlot4(0);
                    UnknownD8[i]->unknownSlot4(0);
                }
                UnknownC4 = 120;
            }
        }
        UnknownC4--;
    }
    cFE3DState::func_00275148();
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_00276428__25cFE3DStateCharacterSelect);
#ifdef SKIP_ASM
void cFE3DStateCharacterSelect::func_00276428()
{
    if (Unknown2E == 0) {
        D_00337C58->Unknown734->Unknown70.func_00262C20();
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_002758C0__25cFE3DStateCharacterSelectP11cFE3DWidgetT1);
#ifdef SKIP_ASM
void cFE3DStateCharacterSelect::func_002758C0(cFE3DWidget* previous, cFE3DWidget* next)
{
    cFE3DState::func_002758C0(previous, next);
    next->unknownSlot3(1);
    if (previous) {
        previous->unknownSlot3(0);
    }
    if (UnknownEC->Unknown14) {
        UnknownC4 = 0x78;
    } else {
        UnknownC4 = 0x10E;
    }
    if (previous) {
        int id = next->ID;
        cFE3D* scene = D_00337C58->Unknown734;
        tFE3DUnknown70* manager = &scene->Unknown70;
        func_00261B38(scene, Unknown2E, scene->Unknown04, id);
        func_00278840(next);
        func_00261EE0(manager, D_00337C58->Unknown734->func_00265788(next->ID));
        scene->Unknown50->func_0026B4E8(id);
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_002759A0__25cFE3DStateCharacterSelectP11cFE3DWidget);
#ifdef SKIP_ASM
// 80.9%, see doc/problematic_functions.md
void cFE3DStateCharacterSelect::func_002759A0(cFE3DWidget* widget)
{
    for (int i = 0; i < 2; i++) {
        if (func_0026CE08(D_00337C58->Unknown734->Unknown74[i])) {
            Unknown2C = i + 1;
            D_0032B390.func_00164950(Unknown2E, i);
            Unknown2D = 0;
            func_00271888(i);
        }
    }
    D_00337C58->Unknown734->UnknownA4->unknownSlot1(-1);
    Unknown28 = 1;
    cFE3D* scene = D_00337C58->Unknown734;
    int player = Unknown2E;
    char id = widget->ID;
    scene->Unknown7C[player].Unknown0 = id;
    scene->Unknown20[scene->Unknown7C[player].Unknown1 % 12]->func_002661E8(1);
    scene->Unknown50->func_0026B8A8(widget->ID);
    func_002749F0();
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_002764A0__25cFE3DStateCharacterModify);

INCLUDE_ASM("fe/fe3dstates_character", func_00276460__25cFE3DStateCharacterModify);
#ifdef SKIP_ASM
void cFE3DStateCharacterModify::func_00276460()
{
    func_00274278(314.0f, Unknown2E == 0 ? 0xDAE : 0xDAF, 0x200A);
    static const int ids[] = { 0xE01, 0xE13, 0xDFA, 0xE16, 0xE1A, 0xE1C };
    cFE3DMenu* menu = static_cast<cFE3DMenu*>(Unknown3C);
    for (int i = 0; i < static_cast<int>(sizeof(ids) / sizeof(ids[0])); i++) {
        cFE3DWSingleLineText* item = new ("f3wsngltxt", 0)
            cFE3DWSingleLineText(this, reinterpret_cast<int>(menu), D_00337C58->Unknown5C);
        item->func_002B4A80(D_003AE520);
        item->func_002B15E8(ids[i]);
        item->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        item->ID = i;
        menu->unknownSlot40(item);
    }
    func_002742E8();
    Unknown20 = 0;
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_00274DF0__25cFE3DStateCharacterModifyP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateCharacterModify::func_00274DF0(cFE3DState* other)
{
    if (other->func_00276430() == 7 && D_00337C58->Unknown734->UnknownF0 == 3
        && static_cast<cFE3DStateTrickBook*>(other)->UnknownF4 == 0) {
        D_00337C58->Unknown734->func_002657A8();
        return;
    }
    cFE3D* scene = D_00337C58->Unknown734;
    func_00262260(&scene->Unknown70);
    char player = Unknown2E;
    char character = (scene->Unknown7C + player)->Unknown1;
    func_00261B38(D_00337C58->Unknown734, player, scene->Unknown04, character);
    scene->Unknown50->func_0026B9F0(character);
    if (other) {
        if (other->Unknown2E != player) {
            if (other->func_00276430() == 4) {
                for (int i = 0; i < 12; i++) {
                    scene->Unknown20[i]->func_00267B18(player);
                }
            }
            scene->Unknown20[character]->func_002661E8(2);
        }
    }
    cFE3DState::func_00274DF0(other);
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_00276418__25cFE3DStateCharacterModify);
#ifdef SKIP_ASM
void cFE3DStateCharacterModify::func_00276418()
{
    if (static_cast<cFE3DWidgetUnknown3C*>(Unknown3C)->Unknown140->ID == 0) {
        cFE3D* scene = D_00337C58->Unknown734;
        if (Unknown2E + 1 == scene->Unknown04) {
            if (scene->UnknownF0 != 3) {
                scene->UnknownA4->unknownSlot10(0);
                D_00337C58->Unknown734->Unknown70.func_00262B78();
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_002758C0__25cFE3DStateCharacterModifyP11cFE3DWidgetT1);
#ifdef SKIP_ASM
void cFE3DStateCharacterModify::func_002758C0(cFE3DWidget* previous, cFE3DWidget* next)
{
    cFE3DState::func_002758C0(previous, next);
    switch (next->ID) {
    case 1:
        func_002B0F68(Unknown4C, 0xCAA);
        func_00261F20(&D_00337C58->Unknown734->Unknown70);
        break;
    case 2:
        func_002B0F68(Unknown4C, 0xCB2);
        func_00261F60(&D_00337C58->Unknown734->Unknown70);
        break;
    case 3:
        func_002B0F68(Unknown4C, 0xCBE);
        func_00261FA0(&D_00337C58->Unknown734->Unknown70);
        break;
    case 4:
        func_002B0F68(Unknown4C, 0xCC4);
        func_00261FE0(&D_00337C58->Unknown734->Unknown70);
        break;
    case 5:
        func_002B0F68(Unknown4C, 0xCC6);
        func_00262020(&D_00337C58->Unknown734->Unknown70);
        break;
    case 0:
        D_00337C58->Unknown734->UnknownA4->unknownSlot1(-1);
        func_002B0F68(Unknown4C, 0xCA8);
        break;
    }
    Unknown4C->unknownSlot39();
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_002759A0__25cFE3DStateCharacterModifyP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateCharacterModify::func_002759A0(cFE3DWidget* widget)
{
    Unknown24 = widget->ID == 0;
    cFE3DState::func_002759A0(widget);
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_002764A0__25cFE3DStateCharacterAccept);
#ifdef SKIP_ASM
// 88.1%, see doc/problematic_functions.md
cFE3DState* cFE3DStateCharacterAccept::func_002764A0()
{
    cFE3DState* next = new ("f3stusrname", 0) cFE3DStateCharacterModify;
    next->func_00276448(func_00276440());
    next->func_00276458(func_00276450());
    next->func_00276410(func_00276408());
    return next;
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_00276460__25cFE3DStateCharacterAccept);
#ifdef SKIP_ASM
void cFE3DStateCharacterAccept::func_00276460()
{
    func_00274208(105.0f, Unknown2E == 0 ? 0xDAE : 0xDAF, 0x200A);
    static const int ids[] = { 0xE01 };
    cFE3DMenu* menu = static_cast<cFE3DMenu*>(Unknown3C);
    for (int i = 0; i < static_cast<int>(sizeof(ids) / sizeof(ids[0])); i++) {
        cFE3DWSingleLineText* item = new ("f3wsngltxt", 0)
            cFE3DWSingleLineText(this, reinterpret_cast<int>(menu), D_00337C58->Unknown5C);
        item->func_002B4A80(D_003AE520);
        item->func_002B15E8(ids[i]);
        item->ID = i;
        menu->unknownSlot40(item);
    }
    func_002742E8();
    Unknown20 = 1;
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_00274DF0__25cFE3DStateCharacterAcceptP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateCharacterAccept::func_00274DF0(cFE3DState* other)
{
    cFE3D* scene = D_00337C58->Unknown734;
    func_00262228(&scene->Unknown70);
    scene->UnknownA4->unknownSlot10(1);
    func_0027A240(static_cast<cFE3DMenu*>(Unknown3C)->Unknown140);
    cFE3DState::func_00274DF0(other);
    if (D_0032B390.Unknown3260 == 0x10) {
        D_0032B390.Unknown3260 = 2;
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_00274EC0__25cFE3DStateCharacterAcceptP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateCharacterAccept::func_00274EC0(cFE3DState* other)
{
    cFE3D* scene = D_00337C58->Unknown734;
    char index = Unknown2E;
    char* value = D_0032B390.func_00164318(index);
    scene->Unknown20[(scene->Unknown7C + index)->Unknown1 % 12]->func_00266190(*value);
    scene->UnknownA4->unknownSlot10(0);
    cFE3DState::func_00274EC0(other);
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_002758C0__25cFE3DStateCharacterAcceptP11cFE3DWidgetT1);
#ifdef SKIP_ASM
void cFE3DStateCharacterAccept::func_002758C0(cFE3DWidget* previous, cFE3DWidget* next)
{
    func_0027A240(next);
    cFE3DState::func_002758C0(previous, next);
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_002759A0__25cFE3DStateCharacterAcceptP11cFE3DWidget);
#ifdef SKIP_ASM
// 87.2%, see doc/problematic_functions.md
void cFE3DStateCharacterAccept::func_002759A0(cFE3DWidget* widget)
{
    cFE3D* scene = D_00337C58->Unknown734;
    D_0032B390.func_00164318(Unknown2E);
    if (scene->Unknown04 - 1 == Unknown2E) {
        D_0032B390.func_001637F8();
    }
    D_0032B390.func_00161A98();
    cFE3DState::func_002759A0(widget);
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_0027A240__25cFE3DStateCharacterAcceptP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateCharacterAccept::func_0027A240(cFE3DWidget* widget)
{
    func_002B0F68(Unknown4C, 0xCA9);
    Unknown4C->unknownSlot39();
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_0027A288__19cFE3DStateTrickBooki);

INCLUDE_ASM("fe/fe3dstates_character", func_0027A4A8__19cFE3DStateTrickBooki);
#ifdef SKIP_ASM
void cFE3DStateTrickBook::func_0027A4A8(int count)
{
    tAIUnknownSlotInfo* slot = reinterpret_cast<tAIUnknownSlotInfo*>(D_0032B390.func_00163F18(*D_0032B390.func_00164318(Unknown2E)));
    int total = slot->func_00164178(count);
    t4Vector size;
    unsigned short text[56];
    func_0017CE38(text, func_002C5160(static_cast<cUnknownTextTable*>(D_00337C58->Unknown50), 0xE6B), total, Unknown58);
    Unknown108->func_002B15D0(text);
    Unknown108->unknownSlot37(&size);
    Unknown108->func_002ACB20(t4Vector((640.0f - size.Vector.X) * 0.5f, Unknown108->Unknown80.Vector.Y, 0.0f, 1.0f));
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_00276460__19cFE3DStateTrickBook);

INCLUDE_ASM("fe/fe3dstates_character", func_00275148__19cFE3DStateTrickBook);

INCLUDE_ASM("fe/fe3dstates_character", func_00274DF0__19cFE3DStateTrickBookP10cFE3DState);

INCLUDE_ASM("fe/fe3dstates_character", func_00274EC0__19cFE3DStateTrickBookP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateTrickBook::func_00274EC0(cFE3DState* other)
{
    func_001545B8();
    if (Unknown64 >= 0) {
        static_cast<cVideoStreamMan*>(D_00337C58->Unknown734->Unknown124)->func_00200098(Unknown64);
        Unknown64 = -1;
        UnknownFC->Unknown110 = static_cast<cFE3DWidgetIndexed*>(Unknown104->Unknown140)->Unknown110;
    }
    static_cast<cVideoStreamMan*>(D_00337C58->Unknown734->Unknown124)->func_00200148();
    Unknown68.func_0023BCC0();
    cFE3DState::func_00274EC0(other);
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_00275888__19cFE3DStateTrickBookP11cFE3DWidget);
#ifdef SKIP_ASM
// Reads the ID through an inline, as retail does (func_002ACF48 is the out-of-line copy).
inline int getID(const cListNode* node)
{
    return node->ID;
}

void cFE3DStateTrickBook::func_00275888(cFE3DWidget* widget)
{
    if (Unknown54) {
        return;
    }
    if (getID(widget) >= 7 && getID(widget) < 12) {
        func_00275468(Unknown3C);
        UnknownFC->Unknown110 = static_cast<cFE3DWidgetIndexed*>(Unknown104->Unknown140)->Unknown110;
        func_002B0FB8(Unknown10C, D_003AF5C8);
    } else {
        UnknownF4 = 1;
        cFE3DState::func_00275888(widget);
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_002759A0__19cFE3DStateTrickBookP11cFE3DWidget);

INCLUDE_ASM("fe/fe3dstates_character", func_002758C0__19cFE3DStateTrickBookP11cFE3DWidgetT1);

INCLUDE_ASM("fe/fe3dstates_character", func_002763A8__19cFE3DStateTrickBook);
#ifdef SKIP_ASM
void cFE3DStateTrickBook::func_002763A8()
{
    if (Unknown2E == 1) {
        char index = *D_0032B390.func_00164318(1);
        int entry = D_0032B390.func_00164330(index);
        D_0032B390.func_001637D0(0);
        D_0032B390.func_001637D0(1);
        D_0032B390.func_001635B8(0, index, entry);
    } else {
        D_0032B390.func_001637D0(1);
    }
    D_0032B390.Roster.Unknown320 = 6;
    D_00337C58->Unknown734->UnknownA4->unknownSlot1(-1);
    D_00337C58->Unknown734->UnknownF0 = 3;
    func_00274878();
    func_00274BE0();
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_0027E918);

INCLUDE_ASM("fe/fe3dstates_character", func_0027F600);

INCLUDE_ASM("fe/fe3dstates_character", func_00282D30);

INCLUDE_ASM("fe/fe3dstates_character", func_00284C70);

INCLUDE_ASM("fe/fe3dstates_character", func_00284F60);

INCLUDE_ASM("fe/fe3dstates_character", func_00285230);

INCLUDE_ASM("fe/fe3dstates_character", func_00276460__22cFE3DStateRiderProfile);

INCLUDE_ASM("fe/fe3dstates_character", func_00275148__22cFE3DStateRiderProfile);
#ifdef SKIP_ASM
void cFE3DStateRiderProfile::func_00275148()
{
    if (Unknown54 == 0) {
        if (func_001F9D28(D_00337C58->Unknown728)) {
            Unknown54 = 1;
        }
    }
    cFE3DState::func_00275148();
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_002764A0__22cFE3DStateRiderProfile);

INCLUDE_ASM("fe/fe3dstates_character", func_00274DF0__22cFE3DStateRiderProfileP10cFE3DState);

INCLUDE_ASM("fe/fe3dstates_character", func_002759A0__22cFE3DStateRiderProfileP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateRiderProfile::func_002759A0(cFE3DWidget* widget)
{
    if (static_cast<cFE3DWidgetUnknown3C*>(Unknown3C)->Unknown140->ID == 2) {
        if (static_cast<cFE3DWidget*>(func_00271848(4))->Unknown0A8) {
            cFE3DState::func_002759A0(widget);
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_00275888__22cFE3DStateRiderProfileP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateRiderProfile::func_00275888(cFE3DWidget* widget)
{
    if (1 == Unknown54) {
        cFE3DState::func_00275888(widget);
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_002758C0__22cFE3DStateRiderProfileP11cFE3DWidgetT1);

INCLUDE_ASM("fe/fe3dstates_character", func_00276460__18cFE3DStateHintBook);
#ifdef SKIP_ASM
void cFE3DStateHintBook::func_00276460()
{
    func_00274208(105.0f, 0xE19, 0x200A);
    static const int ids[] = { 0xE02 };
    cFE3DMenu* menu = static_cast<cFE3DMenu*>(Unknown3C);
    for (int i = 0; i < static_cast<int>(sizeof(ids) / sizeof(ids[0])); i++) {
        cFE3DWSingleLineText* item = new ("f3wsngltxt", 0)
            cFE3DWSingleLineText(this, reinterpret_cast<int>(menu), D_00337C58->Unknown5C);
        item->func_002B4A80(D_003AE520);
        item->func_002B15E8(ids[i]);
        item->ID = i;
        menu->unknownSlot40(item);
    }
    func_002742E8();
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_002759A0__18cFE3DStateHintBookP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateHintBook::func_002759A0(cFE3DWidget* widget)
{
    cFE3DState::func_002759A0(widget);
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", __21cFE3DStateCustomBoard);
#ifdef SKIP_ASM
cFE3DStateCustomBoard::cFE3DStateCustomBoard()
{
    Unknown54 = 0;
    Unknown88 = 0;
    Unknown8C = 0;
    int* b = Unknown78;
    int* a = Unknown68;
    int n = 3;
    do {
        *a = 0;
        n--;
        *b = 0;
        a++;
        b++;
    } while (n >= 0);
    Unknown58 = 0x25;
    Unknown5C = 0x27;
    Unknown60 = 0x28;
    Unknown64 = 0x29;
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_00276460__21cFE3DStateCustomBoard);

INCLUDE_ASM("fe/fe3dstates_character", func_00274DF0__21cFE3DStateCustomBoardP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateCustomBoard::func_00274DF0(cFE3DState* other)
{
    D_00337C58->Unknown734->Unknown50->func_0026BB38(0);
    func_002622C8(&D_00337C58->Unknown734->Unknown70);
    cFE3DState::func_00274DF0(other);
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_00276428__21cFE3DStateCustomBoard);
#ifdef SKIP_ASM
void cFE3DStateCustomBoard::func_00276428()
{
    D_00337C58->Unknown734->Unknown50->func_0026BB38(1);
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_00275888__21cFE3DStateCustomBoardP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateCustomBoard::func_00275888(cFE3DWidget* widget)
{
    int player = Unknown2E;
    cFE3D* scene = D_00337C58->Unknown734;
    D_0032B390.func_00164318(player);
    scene->Unknown20[(scene->Unknown7C + player)->Unknown1 % 12]->func_00267C20(Unknown54);
    cFE3DState::func_00275888(widget);
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_002758C0__21cFE3DStateCustomBoardP11cFE3DWidgetT1);
#ifdef SKIP_ASM
void cFE3DStateCustomBoard::func_002758C0(cFE3DWidget* previous, cFE3DWidget* next)
{
    cFE3DState::func_002758C0(previous, next);
    if (previous) {
        func_0028D668(next);
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_002759A0__21cFE3DStateCustomBoardP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateCustomBoard::func_002759A0(cFE3DWidget* widget)
{
    cFE3D* scene = D_00337C58->Unknown734;
    char index = Unknown2E;
    char* value = D_0032B390.func_00164318(index);
    scene->Unknown20[(scene->Unknown7C + index)->Unknown1 % 12]->func_00266190(*value);
    cFE3DState::func_00275888(widget);
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_0028D668__21cFE3DStateCustomBoardP11cFE3DWidget);

INCLUDE_ASM("fe/fe3dstates_character", func_00276460__20cFE3DStateCustomBody);
#ifdef SKIP_ASM
// An inline returning a reference: retail adds the entry's offset before the character's.
inline tFE3DOutfit& getOutfit(int character, int index)
{
    return D_00332C88[character][index];
}

void cFE3DStateCustomBody::func_00276460()
{
    int player = Unknown2E;
    cFE3D* scene = D_00337C58->Unknown734;
    D_0032B390.func_00164318(player);
    cFE3DCharacter* character = scene->Unknown20[(scene->Unknown7C + player)->Unknown1 % 12];
    func_00274208(105.0f, 0xB6, 0x200A);
    cFE3DMenu* menu = static_cast<cFE3DMenu*>(Unknown3C);
    for (int i = 0; i < 7; i++) {
        cFE3DWSingleLineText* item = new ("f3wsngltxt", 0)
            cFE3DWSingleLineText(this, reinterpret_cast<int>(menu), D_00337C58->Unknown5C);
        item->func_002B4A80(D_003AE520);
        item->ID = i;
        menu->unknownSlot40(item);
        item->func_002B1638(getOutfit(character->func_00267E48(), i).Name);
        item->unknownSlot31(character->func_00267CC0(player, i));
    }
    func_002742E8();
    Unknown20 = 0;
    char current = character->Unknown159;
    Unknown54 = current;
    static_cast<cFE3DMenu*>(Unknown3C)->unknownSlot43(current);
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_00274DF0__20cFE3DStateCustomBodyP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateCustomBody::func_00274DF0(cFE3DState* other)
{
    int player = Unknown2E;
    cFE3D* scene = D_00337C58->Unknown734;
    D_0032B390.func_00164318(player);
    cFE3DCharacter* character = scene->Unknown20[(scene->Unknown7C + player)->Unknown1 % 12];
    static_cast<cFE3DMenu*>(Unknown3C)->unknownSlot43(character->func_00267E30());
    func_0028DE90(static_cast<cFE3DMenu*>(Unknown3C)->Unknown140);
    D_00337C58->Unknown734->Unknown50->func_0026BCB8(0);
    func_00262300(&D_00337C58->Unknown734->Unknown70);
    cFE3DState::func_00274DF0(other);
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_00276428__20cFE3DStateCustomBody);
#ifdef SKIP_ASM
void cFE3DStateCustomBody::func_00276428()
{
    D_00337C58->Unknown734->Unknown50->func_0026BCB8(1);
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_00275888__20cFE3DStateCustomBodyP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateCustomBody::func_00275888(cFE3DWidget* widget)
{
    int player = Unknown2E;
    cFE3D* scene = D_00337C58->Unknown734;
    D_0032B390.func_00164318(player);
    scene->Unknown20[(scene->Unknown7C + player)->Unknown1 % 12]->func_00267C48(Unknown54);
    cFE3DState::func_00275888(widget);
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_002758C0__20cFE3DStateCustomBodyP11cFE3DWidgetT1);
#ifdef SKIP_ASM
void cFE3DStateCustomBody::func_002758C0(cFE3DWidget* previous, cFE3DWidget* next)
{
    cFE3DState::func_002758C0(previous, next);
    if (previous) {
        int player = Unknown2E;
        cFE3D* scene = D_00337C58->Unknown734;
        D_0032B390.func_00164318(player);
        scene->Unknown20[(scene->Unknown7C + player)->Unknown1 % 12]->func_00267C48(next->ID);
    }
    func_0028DE90(next);
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_002759A0__20cFE3DStateCustomBodyP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateCustomBody::func_002759A0(cFE3DWidget* widget)
{
    cFE3D* scene = D_00337C58->Unknown734;
    char index = Unknown2E;
    char* value = D_0032B390.func_00164318(index);
    scene->Unknown20[(scene->Unknown7C + index)->Unknown1 % 12]->func_00266190(*value);
    cFE3DState::func_00275888(widget);
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_0028DE90__20cFE3DStateCustomBodyP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateCustomBody::func_0028DE90(cFE3DWidget* widget)
{
    if (widget->Unknown0A8) {
        func_002B0F68(Unknown4C, 0xCAB);
    } else {
        int texts[6] = {0xCAD, 0xCAE, 0xCAF, 0xCB0, 0xCB1, 0xDCF};
        int id = widget->ID;
        if (id >= 1 && id <= 6) {
            func_002B0F68(Unknown4C, texts[id - 1]);
        } else {
            func_002B0F68(Unknown4C, 0xCAB);
        }
    }
    Unknown4C->unknownSlot39();
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", _GLOBAL_$I$func_00274F18__25cFE3DStateCharacterSelect);

INCLUDE_ASM("fe/fe3dstates_character", func_0028E000);

INCLUDE_ASM("fe/fe3dstates_character", func_0028E008);

INCLUDE_ASM("fe/fe3dstates_character", func_0028E010);

INCLUDE_ASM("fe/fe3dstates_character", func_0028E018);

INCLUDE_ASM("fe/fe3dstates_character", func_0028E020);

INCLUDE_ASM("fe/fe3dstates_character", func_0028E028);

INCLUDE_ASM("fe/fe3dstates_character", func_0028E040);

INCLUDE_ASM("fe/fe3dstates_character", func_0028E090);

INCLUDE_ASM("fe/fe3dstates_character", func_0028E098);

INCLUDE_ASM("fe/fe3dstates_character", func_0028E0A0);

INCLUDE_ASM("fe/fe3dstates_character", func_0028E0B8);

INCLUDE_ASM("fe/fe3dstates_character", _$_20cFE3DStateCustomBody);
#ifdef SKIP_ASM
cFE3DStateCustomBody::~cFE3DStateCustomBody()
{
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", __20cFE3DStateCustomBody);

INCLUDE_ASM("fe/fe3dstates_character", __tf20cFE3DStateCustomBody);

INCLUDE_ASM("fe/fe3dstates_character", _$_21cFE3DStateCustomBoard);
#ifdef SKIP_ASM
cFE3DStateCustomBoard::~cFE3DStateCustomBoard()
{
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", __tf21cFE3DStateCustomBoard);

INCLUDE_ASM("fe/fe3dstates_character", _$_18cFE3DStateHintBook);
#ifdef SKIP_ASM
cFE3DStateHintBook::~cFE3DStateHintBook()
{
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", __18cFE3DStateHintBook);

INCLUDE_ASM("fe/fe3dstates_character", __tf18cFE3DStateHintBook);

INCLUDE_ASM("fe/fe3dstates_character", _$_22cFE3DStateRiderProfile);
#ifdef SKIP_ASM
cFE3DStateRiderProfile::~cFE3DStateRiderProfile()
{
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", __22cFE3DStateRiderProfile);
#ifdef SKIP_ASM
cFE3DStateRiderProfile::cFE3DStateRiderProfile()
{
    Unknown54 = 0;
    Unknown4EC = 0;
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", __tf22cFE3DStateRiderProfile);

INCLUDE_ASM("fe/fe3dstates_character", func_0028E358__19cFE3DStateTrickBook);
#ifdef SKIP_ASM
int cFE3DStateTrickBook::func_0028E358()
{
    return UnknownF4;
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", _$_19cFE3DStateTrickBook);
#ifdef SKIP_ASM
cFE3DStateTrickBook::~cFE3DStateTrickBook()
{
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", __19cFE3DStateTrickBook);
#ifdef SKIP_ASM
cFE3DStateTrickBook::cFE3DStateTrickBook()
    : Unknown54(0), Unknown58(0), Unknown5C(0), Unknown60(-1), Unknown64(-1)
{
    UnknownF4 = 0;
    UnknownF8 = 0;
    UnknownFC = 0;
    Unknown100 = 0;
    Unknown104 = 0;
    Unknown108 = 0;
    Unknown10C = 0;
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_00276430__19cFE3DStateTrickBook);
#ifdef SKIP_ASM
int cFE3DStateTrickBook::func_00276430()
{
    return 7;
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", __tf19cFE3DStateTrickBook);

INCLUDE_ASM("fe/fe3dstates_character", _$_25cFE3DStateCharacterAccept);
#ifdef SKIP_ASM
cFE3DStateCharacterAccept::~cFE3DStateCharacterAccept()
{
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", __25cFE3DStateCharacterAccept);

INCLUDE_ASM("fe/fe3dstates_character", func_00276430__25cFE3DStateCharacterAccept);
#ifdef SKIP_ASM
int cFE3DStateCharacterAccept::func_00276430()
{
    return 5;
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", __tf25cFE3DStateCharacterAccept);

INCLUDE_ASM("fe/fe3dstates_character", _$_25cFE3DStateCharacterModify);
#ifdef SKIP_ASM
cFE3DStateCharacterModify::~cFE3DStateCharacterModify()
{
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", __25cFE3DStateCharacterModify);

INCLUDE_ASM("fe/fe3dstates_character", func_00276430__25cFE3DStateCharacterModify);
#ifdef SKIP_ASM
int cFE3DStateCharacterModify::func_00276430()
{
    return 6;
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", __tf25cFE3DStateCharacterModify);

INCLUDE_ASM("fe/fe3dstates_character", _$_25cFE3DStateCharacterSelect);
#ifdef SKIP_ASM
cFE3DStateCharacterSelect::~cFE3DStateCharacterSelect()
{
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_00276430__25cFE3DStateCharacterSelect);
#ifdef SKIP_ASM
int cFE3DStateCharacterSelect::func_00276430()
{
    return 4;
}
#endif
