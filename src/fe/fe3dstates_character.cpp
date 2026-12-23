// Descriptive file name (the real one isn't known).
#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#endif
#ifdef SKIP_ASM
#pragma implementation "fe3dstates_character.h"
#endif
#include "ai/ai.h"
#include "fe/fe3dstates_character.h"
#include "fe/fe3dstates_title.h"
#include "fe/fe3dtextentry.h"
#include "_Unknown/tu_002AB860.h"
#include "_Unknown/tu_001F8C98.h"
#include "realmem.h"
#include "stdio.h"
#include "video/videostreamman.h"
#ifdef SKIP_ASM
// This order: the file's static initialiser builds the record first.
#include "ui/overlaydefaults.h"
#include "ui/overlayman_callees.h"
#include "ui/overlaycolours.h"
#endif

INCLUDE_ASM("fe/fe3dstates_character", __25cFE3DStateCharacterSelect);
#ifdef SKIP_ASM
cFE3DStateCharacterSelect::cFE3DStateCharacterSelect()
{
    for (int i = 0; i < 4; i++) {
        UnknownC8[i] = 0;
        UnknownD8[i] = 0;
    }
    UnknownB4[0] = 0x25;
    UnknownB4[1] = 0x27;
    UnknownB4[2] = 0x28;
    UnknownB4[3] = 0x29;
    Unknown120 = 0;
}
#endif

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF4B0);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF4C0);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF4F0);

INCLUDE_ASM("fe/fe3dstates_character", func_002764A0__25cFE3DStateCharacterSelect);
#ifdef SKIP_ASM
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

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF520);

INCLUDE_ASM("fe/fe3dstates_character", func_00276460__25cFE3DStateCharacterSelect);
#ifdef SKIP_ASM
// 92.5%, see doc/problematic_functions.md
void cFE3DStateCharacterSelect::func_00276460()
{
    func_00274208(105.0f, Unknown2E == 0 ? 0xDA7 : 0xDA8, 0x200A);
    Unknown3C->func_0026F9B0(1, 0);
    Unknown3C->func_0026F9B0(0, 3);
    Unknown3C->func_0026F9B0(6, 3);
    Unknown3C->func_0026F9B0(2, 1);
    Unknown3C->func_0026F9B0(3, 2);
    Unknown3C->func_0026F9B0(4, 1);
    Unknown3C->func_0026F9B0(5, 1);
    cFE3DMenu* menu = Unknown3C;
    menu->func_0026F700(1);
    for (int i = 0; i < 12; i++) {
        int character = D_00337C58->Unknown734->func_00265788(i);
        cFE3DWSingleLineText* item = new ("f3wsngltxt", 0)
            cFE3DWSingleLineText(this, 0, D_00337C58->Unknown5C);
        Unknown124[i] = item;
        item->func_002B4A80(D_003AE520);
        item->func_002B1638(D_00331EA8[character].Unknown04);
        item->ID = i;
        menu->unknownSlot40(item);
        Unknown84[i] = &D_00331EA8[character];
    }
    func_00276D78();
    Unknown120 = new ("f3CHARattribGroup", 0) cFE3DWGroup(this, Unknown44);
    static_cast<cFE3DWGroup*>(Unknown44)->func_002762E0(Unknown120);
    for (int i = 0; i < 4; i++) {
        float y = i * 15.0f + 45.0f;
        cFE3DWGroup* group = static_cast<cFE3DWGroup*>(Unknown120);
        cFE3DWTextEntry* entry = new ("f3wtxtentry", 0) cFE3DWTextEntry(this, group, D_00337C58->Unknown60);
        cFE3DProgressBar* bar = new ("f3bar", 0) cFE3DProgressBar(this, entry);
        entry->func_002B32A8(bar);
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A80(0.7f);
        entry->func_002ACB20(t4Vector(170.0f, y, 0.0f, 1.0f));
        entry->Unknown11C = 1;
        entry->Unknown130 = 2;
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B15E8(UnknownB4[i]);
        entry->Unknown110->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        entry->Unknown70 = 3;
        entry->Unknown118 = 8.0f;
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A90(1);
        bar->func_002B3818(0x1F);
        bar->func_002B3810(0x1E);
        bar->func_002B3808(0x1D);
        bar->func_002B37E8(100.0f, 1.0f);
        bar->func_002AD7E8(250.0f, 10.0f, 0.0f, 0.0f);
        bar->func_002B3970(100.0f);
        bar->func_002B3950(0.0f);
        bar->func_002B38A8(tVec4F(1.0f, 1.0f, 0.0f, 0.0f));
        entry->unknownSlot39();
        cFE3DWBufferedSingleLineText* value = new ("f3wsngltxt", 0)
            cFE3DWBufferedSingleLineText(this, group, D_00337C58->Unknown60);
        value->func_002B1638("10/100");
        value->func_002B4A80(0.7f);
        value->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        value->Unknown70 = 3;
        value->func_002B4A90(1);
        value->func_002ACB20(t4Vector(
            450.0f, y - D_00337C58->Unknown60->MaxCharHeight * value->func_002B4A88() * 0.5f, 0.0f, 1.0f));
        UnknownC8[i] = bar;
        UnknownD8[i] = value;
        group->func_002762E0(entry);
        group->func_002762E0(value);
    }
    cFE3DWGroup* group = static_cast<cFE3DWGroup*>(Unknown120);
    float width = func_002759C8(0x1C)->ScaleX;
    float height = func_002759C8(0x1C)->ScaleY;
    cFE3DWSingleLineText* status = new ("f3charstatus", 0)
        cFE3DWSingleLineText(this, group, D_00337C58->Unknown60);
    status->func_002B4A90(1);
    status->func_002B1638("ZZZZZZZZ");
    status->func_002B4A80(0.8f);
    status->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
    {
        t4Vector size;
        status->unknownSlot37(&size);
        status->func_002ACB20(t4Vector(250.0f, 75.0f - height - size.Vector.Y - 5.0f, 0.0f, 1.0f));
    }
    status->unknownSlot4(0);
    status->Unknown70 = 3;
    group->func_002762E0(status);
    UnknownEC = status;
    cFE3DWTextEntry* rank = new ("f3rdrranktxt", 0) cFE3DWTextEntry(this, group, D_00337C58->Unknown60);
    UnknownE8 = rank;
    static_cast<cFE3DWSingleLineText*>(rank->Unknown110)->func_002B15E8(0xDD);
    UnknownE8->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
    static_cast<cFE3DWSingleLineText*>(static_cast<cFE3DWEntry*>(UnknownE8)->Unknown110)->func_002B4A80(0.8f);
    static_cast<cFE3DWSingleLineText*>(static_cast<cFE3DWEntry*>(UnknownE8)->Unknown110)->func_002B4A90(1);
    UnknownE8->unknownSlot4(0);
    static_cast<cFE3DWEntry*>(UnknownE8)->Unknown11C = 1;
    UnknownE8->func_002ACB20(t4Vector(250.0f - width - 6.0f, 75.0f, 0.0f, 1.0f));
    UnknownE8->Unknown70 = 3;
    UnknownE8->unknownSlot39();
    group->func_002762E0(UnknownE8);
    for (int i = 0; i < 10; i++) {
        cFE3DIcon* icon = new ("f3charrankICN", 0) cFE3DIcon(this, group);
        icon->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        icon->func_002ACB20(t4Vector(i * (width + 6.0f) + 250.0f, 75.0f, 0.0f, 1.0f));
        icon->func_002AD7E8(width, height, 0.0f, 0.0f);
        icon->func_002B43F8(0x1C);
        icon->func_002B43F0(0x60);
        icon->unknownSlot4(0);
        icon->Unknown70 = 4;
        group->func_002762E0(icon);
        UnknownF0[i] = icon;
    }
    cFE3DIcon* current = new ("f3currRankICN", 0) cFE3DIcon(this, group);
    current->func_002B43F8(-5);
    Unknown118 = current;
    current->func_002ACB20(t4Vector(250.0f, 73.0f, 0.0f, 1.0f));
    Unknown118->func_002AD7E8(3.0f, func_002759C8(0x1B)->ScaleY + 9.0f, 0.0f, 0.0f);
    Unknown118->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
    static_cast<cFE3DIcon*>(Unknown118)->func_002B43F0(0x60);
    Unknown118->unknownSlot4(0);
    Unknown118->Unknown70 = 3;
    group->func_002762E0(Unknown118);
    Unknown11C = new ("f3boadType", 0) cFE3DWSingleLineText(this, Unknown44, D_00337C58->Unknown60);
    Unknown11C->func_002B4A80(D_003AE540);
    Unknown11C->Unknown70 = 8;
    Unknown11C->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
    Unknown11C->func_002B4A90(1);
    Unknown11C->func_002ACB20(t4Vector(D_003AE538, 18.0f, 0.0f, 1.0f));
    Unknown11C->func_002B1638(D_003AF5C8);
    static_cast<cFE3DWGroup*>(Unknown44)->func_002762E0(Unknown11C);
    func_002742E8();
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_00274DF0__25cFE3DStateCharacterSelectP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateCharacterSelect::func_00274DF0(cFE3DState* other)
{
    func_00276D78();
    Unknown28 = 0;
    int player = Unknown2E;
    cFE3D* scene = D_00337C58->Unknown734;
    int selected;
    if (scene->func_00265AF8()) {
        selected = scene->func_002658E8(D_0032B390.func_00164330(*D_0032B390.func_00164318(player)));
    } else {
        selected = (scene->Unknown7C + player)->Unknown1;
    }
    Unknown3C->unknownSlot43(selected);
    func_00261B38(scene, player, scene->Unknown04, selected);
    func_00278840(Unknown3C->Unknown140);
    cFE3DCameraCombined* camera = scene->Unknown50;
    cListNode* entry = Unknown3C->Unknown140;
    if (D_00337C58->Unknown734->func_00265AF8()) {
        camera->func_0026B8A8(entry->ID);
    } else {
        camera->func_0026B760(entry->ID);
    }
    if (other->func_00276430() == 6 && other->Unknown2E < Unknown2E) {
        for (int i = 0; i < 12; i++) {
            scene->Unknown20[i]->func_00267B18(Unknown2E);
        }
        scene->getCharacter(player);
    }
    for (int i = 0; i < 12; i++) {
        if (D_00337C58->Unknown734->func_00265AF8() && i == selected) {
            scene->Unknown20[i]->func_002661E8(1);
        } else {
            scene->Unknown20[i]->func_002661E8(0);
        }
    }
    scene->UnknownA4->func_00271470(1);
    if (!D_00337C58->Unknown734->func_00265AF8()) {
        func_002621A0(&scene->Unknown70);
    }
    cFE3DState::func_00274DF0(other);
    if (D_00337C58->Unknown734->func_00265AF8()) {
        func_00274B48();
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_00274F18__25cFE3DStateCharacterSelect);
#ifdef SKIP_ASM
void cFE3DStateCharacterSelect::func_00274F18()
{
    cFE3DState::func_00274F18();
    func_00278840(Unknown3C->Unknown140);
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_00278840__25cFE3DStateCharacterSelectP9cListNode);
#ifdef SKIP_ASM
// Shows the stats of the character under the cursor.
void cFE3DStateCharacterSelect::func_00278840(cListNode* cursor)
{
    cFE3D* scene = D_00337C58->Unknown734;
    int character = scene->func_00265788(cursor->ID);
    if (static_cast<cFE3DWidget*>(cursor)->Unknown0A8) {
        int player = Unknown2E;
        D_0032B390.func_001635B8(player, -1, character);
        int id = *D_0032B390.func_00164318(player);
        tRiderStat stats[4];
        D_0032B390.func_001646B0(id, scene->getCharacter(player)->func_00267E38(), stats);
        for (int i = 0; i < 4; i++) {
            UnknownC8[i]->func_002B3860(stats[i].Total * 5.0f);
            UnknownC8[i]->func_002B3970(stats[i].Total);
            UnknownC8[i]->func_002B3950(stats[i].Unknown04);
            UnknownC8[i]->func_002B37E8(stats[i].Total, 1.0f);
            UnknownC8[i]->func_002B3960(static_cast<float>(stats[i].Unknown04) + static_cast<float>(stats[i].BoardBonus));
            char text[16];
            sprintf(text, "%d/%d", stats[i].Unknown04 + stats[i].BoardBonus, stats[i].Total);
            UnknownD8[i]->func_002B1638(text);
        }
        int level = D_0032B390.func_00164840(id);
        for (int i = 0; i < 10; i++) {
            if (i != level) {
                UnknownF0[i]->Unknown110 = 0x1C;
            } else {
                UnknownF0[i]->Unknown110 = 0x1B;
            }
        }
        float x = UnknownF0[level]->Unknown80.Vector.X;
        Unknown118->func_002ACB20(t4Vector(x, Unknown118->Unknown80.Vector.Y, 0.0f, 1.0f));
        t4Vector size;
        UnknownEC->func_002B15E8(D_0032B390.func_00164730(id));
        UnknownEC->unknownSlot37(&size);
        UnknownEC->func_002ACB20(t4Vector(x - size.Vector.X * 0.5f, UnknownEC->Unknown80.Vector.Y, 0.0f, 1.0f));
        int name = D_0032B390.func_00164730(id);
        int count = 9 - D_0032B390.func_00164840(id);
        float right = UnknownF0[count]->Unknown80.Vector.X;
        UnknownEC->func_002B15E8(name);
        UnknownEC->unknownSlot37(&size);
        UnknownEC->func_002ACB20(t4Vector(right - size.Vector.X * 0.5f, UnknownEC->Unknown80.Vector.Y, 0.0f, 1.0f));
        tVec4F from(1.0f, 0.953f, 0.729f, 0.106f);
        tVec4F to(1.0f, 1.0f, 0.0f, 0.0f);
        for (int i = 0; i <= count; i++) {
            float fraction = i / 10.0f;
            tVec4F colour(from.X + (to.X - from.X) * fraction,
                          from.Y + (to.Y - from.Y) * fraction,
                          from.Z + (to.Z - from.Z) * fraction,
                          from.W + (to.W - from.W) * fraction);
            UnknownF0[i]->unknownSlot9(colour);
            UnknownF0[i]->Unknown110 = 0x1B;
        }
        for (int i = count + 1; i < 10; i++) {
            UnknownF0[i]->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
            UnknownF0[i]->Unknown110 = 0x1C;
        }
        Unknown118->func_002ACB20(t4Vector(right, Unknown118->Unknown80.Vector.Y, 0.0f, 1.0f));
        Unknown120->unknownSlot4(1);
        func_002B0FB8(Unknown4C, D_003AF5C8);
    } else {
        Unknown120->unknownSlot4(0);
        int i;
        for (i = 0; i < 12; i++) {
            if (D_003352C0[i] == character) {
                break;
            }
        }
        int names[] = { 0xDC5, 0xDC6, 0xDC7, 0xDC8, 0xDC9, 0xDCA, 0xDCB, 0xDCC };
        i -= 4;
        func_002B0F68(Unknown4C, names[i]);
    }
    Unknown4C->unknownSlot39();
    int kind;
    switch (riderBoard(character, 0).Unknown08) {
    case 0:
    default:
        kind = 0x13;
        break;
    case 1:
        kind = 0x14;
        break;
    case 2:
        kind = 0x12;
        break;
    }
    Unknown11C->func_002B15E8(kind);
}
#endif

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
                    UnknownC8[i]->Unknown0F0->unknownSlot4(1);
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
                    UnknownC8[i]->Unknown0F0->unknownSlot4(0);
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
    D_00337C58->Unknown734->UnknownA4->func_002714B8(-1);
    Unknown28 = 1;
    cFE3D* scene = D_00337C58->Unknown734;
    int player = Unknown2E;
    scene->func_00265C10(player, widget->ID);
    scene->getCharacter(player)->func_002661E8(1);
    scene->Unknown50->func_0026B8A8(widget->ID);
    func_002749F0();
}
#endif

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF548);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF558);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF560);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF568);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF578);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF588);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF598);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF5A8);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF5B8);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF5C8);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF5D0);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF5D8);

INCLUDE_ASM("fe/fe3dstates_character", func_002764A0__25cFE3DStateCharacterModify);
#ifdef SKIP_ASM
cFE3DState* cFE3DStateCharacterModify::func_002764A0()
{
    cFE3DState* next = 0;
    cFE3D* scene = D_00337C58->Unknown734;
    int id = Unknown3C->Unknown140->ID;
    if (id == 0) {
        if (Unknown2E + 1 == scene->Unknown04) {
            if (scene->UnknownF0 == 4) {
                next = new ("f3stvenuesel", 0) cFE3DStateVenueSel;
            } else if (scene->UnknownF0 == 3) {
                scene->UnknownA4->func_00271468();
                D_00337C58->Unknown734->UnknownA4->func_002714B8(-1);
                scene->func_002657A8();
            } else {
                next = new ("f3steventsel", 0) cFE3DStateEventSel;
            }
        } else {
            char player = func_00276408() + 1;
            next = scene->func_00265970(this);
            next->Unknown2E = player;
            char pad = Unknown2D;
            if (pad == 1) {
                D_0032B390.func_00164950(player, 1);
                pad = -2;
            } else {
                D_0032B390.func_00164950(player, 0);
                pad = ~pad;
            }
            next->Unknown2D = pad;
        }
    } else {
        switch (id) {
        case 5:
            scene->UnknownA4->func_002714B8(0x23);
            next = new ("f3stusrname", 0) cFE3DStateUserName;
            next->func_00276448(func_00276440());
            next->func_00276458(func_00276450());
            next->func_00276410(func_00276408());
            static_cast<cFE3DStateUserName*>(next)->Unknown6C = 0;
            break;
        case 4:
            scene->UnknownA4->func_002714B8(0x22);
            next = new ("f3sttkbk", 0) cFE3DStateTrickBook;
            next->func_00276448(func_00276440());
            next->func_00276410(func_00276408());
            next->func_00276458(func_00276450());
            break;
        case 3:
            scene->UnknownA4->func_002714B8(0x20);
            next = new ("f3stprofile", 0) cFE3DStateRiderProfile;
            next->func_00276448(func_00276440());
            next->func_00276410(func_00276408());
            next->func_00276458(func_00276450());
            break;
        case 2:
            scene->UnknownA4->func_002714B8(0x1F);
            next = new ("f3stboard", 0) cFE3DStateCustomBoard;
            next->func_00276448(func_00276440());
            next->func_00276410(func_00276408());
            next->func_00276458(func_00276450());
            break;
        case 1:
            scene->UnknownA4->func_002714B8(0x1E);
            next = new ("f3stoutfit", 0) cFE3DStateCustomBody;
            next->func_00276448(func_00276440());
            next->func_00276410(func_00276408());
            next->func_00276458(func_00276450());
            break;
        default:
            return 0;
        }
    }
    return next;
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_00276460__25cFE3DStateCharacterModify);
#ifdef SKIP_ASM
void cFE3DStateCharacterModify::func_00276460()
{
    func_00274278(314.0f, Unknown2E == 0 ? 0xDAE : 0xDAF, 0x200A);
    static const int ids[] = { 0xE01, 0xE13, 0xDFA, 0xE16, 0xE1A, 0xE1C };
    cFE3DMenu* menu = Unknown3C;
    for (int i = 0; i < static_cast<int>(sizeof(ids) / sizeof(ids[0])); i++) {
        cFE3DWSingleLineText* item = new ("f3wsngltxt", 0)
            cFE3DWSingleLineText(this, menu, D_00337C58->Unknown5C);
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
    if (Unknown3C->Unknown140->ID == 0) {
        cFE3D* scene = D_00337C58->Unknown734;
        if (Unknown2E + 1 == scene->Unknown04) {
            if (scene->UnknownF0 != 3) {
                scene->UnknownA4->func_00271470(0);
                D_00337C58->Unknown734->Unknown70.func_00262B78();
            }
        }
    }
}
#endif

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF618);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF628);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF638);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF648);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF658);

INCLUDE_RODATA("fe/fe3dstates_character", jtbl_003AF670);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF688);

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
        D_00337C58->Unknown734->UnknownA4->func_002714B8(-1);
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
    cFE3DMenu* menu = Unknown3C;
    for (int i = 0; i < static_cast<int>(sizeof(ids) / sizeof(ids[0])); i++) {
        cFE3DWSingleLineText* item = new ("f3wsngltxt", 0)
            cFE3DWSingleLineText(this, menu, D_00337C58->Unknown5C);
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
    scene->UnknownA4->func_00271470(1);
    func_0027A240(Unknown3C->Unknown140);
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
    scene->getCharacter(index)->func_00266190(*value);
    scene->UnknownA4->func_00271470(0);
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
void cFE3DStateCharacterAccept::func_002759A0(cFE3DWidget* widget)
{
    cFE3D* scene = D_00337C58->Unknown734;
    int player = Unknown2E;
    D_0032B390.func_00164318(player);
    scene->getCharacter(player);
    if (Unknown2E == scene->Unknown04 - 1) {
        D_0032B390.func_001637F8();
        D_0032B390.func_00161A98();
    }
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

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF6B8);

INCLUDE_ASM("fe/fe3dstates_character", func_0027A288__19cFE3DStateTrickBooki);
#ifdef SKIP_ASM
void cFE3DStateTrickBook::func_0027A288(int index)
{
    if (Unknown60 == index) {
        return;
    }
    func_00275468(0);
    Unknown60 = index;
    if (index >= 0 && index < 6) {
        int file;
        switch (D_0032B390.func_00164330(*D_0032B390.func_00164318(Unknown2E))) {
        case 0:
            file = 0x60;
            break;
        case 1:
            file = 0x108;
            break;
        case 2:
            file = 0xD0;
            break;
        case 3:
            file = 0x140;
            break;
        case 4:
            file = 0x178;
            break;
        case 5:
            file = 0x1B0;
            break;
        case 6:
            file = 0x98;
            break;
        case 7:
            file = 0x28;
            break;
        case 8:
            file = 0x1E8;
            break;
        case 9:
            file = 0x220;
            break;
        case 10:
            file = 0x258;
            break;
        case 11:
            file = 0x290;
            break;
        }
        static_cast<cUnknown1F8C98*>(D_00337C58->Unknown728)->func_001F9B08(file + index, 1);
        Unknown54 = 1;
        int first = index * 5 + 6;
        Unknown5C = file + first;
        Unknown58 = 5;
        UnknownFC->Unknown110 = -5;
        UnknownFC->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
        for (int i = 0; i < 5; i++) {
            cFE3DIcon* entry = static_cast<cFE3DIcon*>(Unknown104->func_0026F970(i));
            entry->Unknown110 = -5;
            entry->unknownSlot7();
            entry->Unknown30 = 0;
            entry->Unknown24 = 0;
            entry->unknownSlot4(0);
        }
        tVec4F colour;
        func_0019E840(index, &colour);
        Unknown100->unknownSlot9(colour);
        func_0027A4A8(index);
    }
}
#endif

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

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF6F0);

INCLUDE_ASM("fe/fe3dstates_character", func_00276460__19cFE3DStateTrickBook);
#ifdef SKIP_ASM
// 99.3%, see doc/problematic_functions.md
void cFE3DStateTrickBook::func_00276460()
{
    static const int titles[6] = { 0xDFB, 0xDFC, 0xDFD, 0xDFE, 0xDFF, 0xE00 }; // string ids of the menu's entries
    func_00274208(105.0f, 0xDB0, 0x800E);
    setTrickBookKeys(Unknown3C);
    func_002718F0(0x800A);
    Unknown18 = 0;
    int character = *D_0032B390.func_00164318(Unknown2E); // the rider's character number
    cFE3DMenu* menu = Unknown3C; // the state's menu
    for (int i = 0; i < 6; i++) {
        cFE3DWSingleLineText* item = new ("f3wsngltxt", 0) cFE3DWSingleLineText(this, menu, D_00337C58->Unknown5C);
        item->func_002B4A80(D_003AE520);
        item->func_002B15E8(titles[i]);
        item->ID = i;
        menu->unknownSlot40(item);
    }

    cFE3DIcon* shade = new ("f3icnblackcirc", 0) cFE3DIcon(this, 0);
    shade->unknownSlot9(tVec4F(1.0f, 1.1137f, 0.8627f, 0.0f));
    shade->func_002AD7E8(640.0f, 480.0f, 0.0f, 0.0f);
    shade->func_002ACB20(t4Vector(0.0f, 0.0f, 0.0f, 1.0f));
    func_002763F0(shade);
    cFE3DTiledIcon* tile = new ("f3tileiconTB", 0) cFE3DTiledIcon(this, 0);
    tile->Unknown70 = 1;
    tile->unknownSlot9(tVec4F(0.3921f, 1.0f, 1.0f, 1.0f));
    tile->Unknown110 = 0x3C;
    tile->func_002B3F40(6.0f, 1.0f);
    tile->func_002AD7E8(640.0f, 80.0f, 0.0f, 0.0f);
    tile->func_002ACB20(t4Vector(0.0f, 320.0f, 0.0f, 1.0f));
    tile->Unknown114 = 4;
    func_002763F0(tile);
    cFE3DIcon* portrait = new ("f3icnchar", 0) cFE3DIcon(this, 0);
    portrait->unknownSlot9(tVec4F(0.88f, 0.1f, 0.1f, 0.1f));
    portrait->Unknown70 = 2;
    portrait->func_002AD7E8(195.0f, 195.0f, 0.0f, 0.0f);
    portrait->func_002ACB20(t4Vector(0.0f, 150.0f, 0.0f, 1.0f));
    {
        t4Vector from(1.0f, 0.5f, 0.5f, 0.8f); // the tween's first value
        t4Vector to(1.0f, 1.0f, 1.0f, 1.0f); // and its last
        portrait->func_002AC348(5, from);
        portrait->func_002AC3B0(5, to, D_00348020, 2);
    }
    portrait->unknownSlot31(1);
    portrait->unknownSlot3(1);
    Unknown110 = portrait;
    portrait->Unknown110 = -5;
    func_002763F0(portrait);

    cFE3DWSingleLineText* name = new ("f3plrname", 0) cFE3DWSingleLineText(this, 0, D_00337C58->Unknown5C);
    name->Unknown118 = 1.0f;
    name->unknownSlot33(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
    name->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
    name->Unknown70 = 3;
    int rider = D_0032B390.func_00164330(character); // the rider's entry in the rider table
    name->func_002B1638(riderRecord(rider).Unknown04);
    {
        t4Vector iconSize;
        t4Vector nameSize;
        Unknown110->unknownSlot37(&iconSize);
        name->unknownSlot37(&nameSize);
        name->func_002ACB20(t4Vector(
            Unknown110->Unknown80.Vector.X + (iconSize.Vector.X - nameSize.Vector.X) * 0.5f, 105.0f, 0.0f, 1.0f));
    }
    func_002763F0(name);
    // the size of picture 0x2B, for the grid behind the trick's text
    float gridWidth = func_002759C8(0x2B)->ScaleX;
    float gridHeight = func_002759C8(0x2B)->ScaleY;
    cFE3DIcon* grid = new ("f3icngrd", 0) cFE3DIcon(this, 0);
    grid->Unknown110 = 0x2B;
    Unknown100 = grid;
    Unknown100->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
    Unknown100->Unknown70 = 2;
    Unknown100->func_002AD7E8(gridWidth, gridHeight, 0.0f, 0.0f);
    Unknown100->func_002ACB20(t4Vector(480.0f, 105.0f, 0.0f, 1.0f));
    func_002763F0(Unknown100);

    Unknown10C = new ("f3trickname", 0) cFE3DWText(this, 0, D_00337C58->Unknown60);
    Unknown10C->func_002AD7E8(150.0f, 175.0f, 0.0f, 0.0f);
    setPosition(Unknown10C, 460.0f, 142.0f);
    Unknown10C->Unknown70 = 2;
    Unknown10C->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
    static_cast<cFE3DWText*>(Unknown10C)->func_002B4CC8(0.85f);
    static_cast<cFE3DWText*>(Unknown10C)->func_002B4EA8(false);
    static_cast<cFE3DWText*>(Unknown10C)->func_002B4DE0(true);
    func_002763F0(Unknown10C);
    UnknownFC = new ("f3icnTRICK", 0) cFE3DIcon(this, 0);
    UnknownFC->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
    UnknownFC->Unknown70 = 4;
    UnknownFC->func_002AD7E8(257.0f, 158.0f, 0.0f, 0.0f);
    UnknownFC->func_002ACB20(t4Vector(320.0f, 205.0f, 0.0f, 1.0f));
    UnknownFC->Unknown114 = 0x60;
    func_002763F0(UnknownFC);

    // the frame's pieces are half as high as picture 0x29
    float frameHeight = func_002759C8(0x29)->ScaleY * 0.5f;
    cFE3DIcon* icon = new ("f3dframe", 0) cFE3DIcon(this, 0);
    icon->Unknown70 = 5;
    icon->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
    icon->Unknown110 = 0x29;
    icon->func_002AD7E8(128.5f, frameHeight, 0.0f, 0.0f);
    icon->func_002ACB20(t4Vector(191.5f, 126.0f, 0.0f, 1.0f));
    icon->Unknown114 = 5;
    func_002763F0(icon);
    icon = new ("f3dframe", 0) cFE3DIcon(this, 0);
    icon->Unknown70 = 5;
    icon->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
    icon->Unknown110 = 0x29;
    icon->func_002AD7E8(128.5f, frameHeight, 0.0f, 0.0f);
    icon->func_002ACB20(t4Vector(320.0f, 126.0f, 0.0f, 1.0f));
    icon->Unknown114 = 4;
    func_002763F0(icon);
    icon = new ("f3dframe", 0) cFE3DIcon(this, 0);
    icon->Unknown70 = 5;
    icon->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
    icon->Unknown110 = 0x29;
    icon->func_002AD7E8(79.0f, frameHeight, 0.0f, 0.0f);
    icon->func_002ACB20(t4Vector(448.5f, 126.0f, 0.0f, 1.0f));
    icon->Unknown114 = 0x12;
    func_002763F0(icon);
    icon = new ("f3dframe", 0) cFE3DIcon(this, 0);
    icon->Unknown70 = 5;
    icon->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
    icon->Unknown110 = 0x29;
    icon->func_002AD7E8(79.0f, frameHeight, 0.0f, 0.0f);
    icon->func_002ACB20(t4Vector(448.5f, 205.0f, 0.0f, 1.0f));
    icon->Unknown114 = 0x13;
    func_002763F0(icon);
    icon = new ("f3dframe", 0) cFE3DIcon(this, 0);
    icon->Unknown70 = 5;
    icon->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
    icon->Unknown110 = 0x29;
    icon->func_002AD7E8(128.5f, frameHeight, 0.0f, 0.0f);
    icon->func_002ACB20(t4Vector(320.0f, 284.0f, 0.0f, 1.0f));
    icon->Unknown114 = 2;
    func_002763F0(icon);
    icon = new ("f3dframe", 0) cFE3DIcon(this, 0);
    icon->Unknown70 = 5;
    icon->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
    icon->Unknown110 = 0x29;
    icon->func_002AD7E8(128.5f, frameHeight, 0.0f, 0.0f);
    icon->func_002ACB20(t4Vector(191.5f, 284.0f, 0.0f, 1.0f));
    icon->Unknown114 = 3;
    func_002763F0(icon);
    icon = new ("f3dframe", 0) cFE3DIcon(this, 0);
    icon->Unknown70 = 5;
    icon->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
    icon->Unknown110 = 0x29;
    icon->func_002AD7E8(79.0f, frameHeight, 0.0f, 0.0f);
    icon->func_002ACB20(t4Vector(191.5f, 205.0f, 0.0f, 1.0f));
    icon->Unknown114 = 0x19;
    func_002763F0(icon);
    icon = new ("f3dframe", 0) cFE3DIcon(this, 0);
    icon->Unknown70 = 5;
    icon->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
    icon->Unknown110 = 0x29;
    icon->func_002AD7E8(79.0f, frameHeight, 0.0f, 0.0f);
    icon->func_002ACB20(t4Vector(191.5f, 126.0f, 0.0f, 1.0f));
    icon->Unknown114 = 0x18;
    func_002763F0(icon);
    cFE3DWGroup* group = new ("f3wgrpTricks", 0) cFE3DWGroup(this, 0);
    group->Unknown70 = 3;
    // the black bar behind the list is as high as picture 0x29
    float barHeight = func_002759C8(0x29)->ScaleY;
    cFE3DIcon* back = new ("f3icnblackcirc", 0) cFE3DIcon(this, group);
    back->Unknown110 = 0x29;
    back->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
    back->func_002AD7E8(320.0f, barHeight, 0.0f, 0.0f);
    back->Unknown114 = 1;
    back->func_002ACB20(t4Vector(0.0f, 0.0f, 0.0f, 1.0f));
    group->func_002762E0(back);
    back = new ("f3icnblackcirc", 0) cFE3DIcon(this, group);
    back->Unknown110 = 0x29;
    back->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
    back->func_002AD7E8(320.0f, barHeight, 0.0f, 0.0f);
    back->func_002ACB20(t4Vector(320.0f, 0.0f, 0.0f, 1.0f));
    group->func_002762E0(back);
    back = new ("f3icnblackcirc", 0) cFE3DIcon(this, group);
    back->Unknown110 = -5;
    back->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
    back->func_002AD7E8(640.0f, 165.0f, 0.0f, 0.0f);
    back->func_002ACB20(t4Vector(0.0f, barHeight, 0.0f, 1.0f));
    group->func_002762E0(back);

    cFE3DWList* list = new ("f3wlstTricks", 0) cFE3DWList(this, group, 2, 0, 0, 1);
    setTrickBookKeys(list);
    list->unknownSlot44();
    list->func_002B6818(3);
    list->Unknown15C = 9.0f;
    list->func_002ACB20(t4Vector(68.0f, 10.0f, 0.0f, 1.0f));
    list->Unknown158 = 0;
    list->unknownSlot29(0);
    list->Unknown70 = 1;
    // the arrows' sizes (30.000002f is the value retail loads)
    static_cast<cFE3DWidget*>(list->Unknown148)->func_002AD7E8(30.000002f, 40.0f, 0.0f, 0.0f);
    static_cast<cFE3DWidget*>(list->Unknown14C)->func_002AD7E8(30.000002f, 40.0f, 0.0f, 0.0f);
    setPosition(list->Unknown148, 29.0f, 15.0f);
    setPosition(list->Unknown14C, 563.0f, 15.0f);
    list->Unknown144 = 1;
    for (int i = 0; i < 5; i++) {
        cFE3DIcon* entry = new ("f3icnTrick", 0) cFE3DIcon(this, list);
        entry->func_002AD7E8(90.0f, 50.0f, 0.0f, 0.0f);
        entry->ID = i + 7;
        entry->unknownSlot32(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        entry->unknownSlot33(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        entry->unknownSlot34(tVec4F(1.0f, 1.0f, 0.3f, 0.3f));
        entry->unknownSlot35(tVec4F(1.0f, 1.0f, 0.3f, 0.3f));
        {
            t4Vector from(1.0f, 0.0f, 0.0f, 0.0f); // the tween's first value
            t4Vector to(1.0f, 0.5f, 0.5f, 0.8f); // and its last
            entry->func_002AC348(5, from);
            entry->func_002AC3B0(5, to, D_00348020, 1);
        }
        entry->unknownSlot31(1);
        list->unknownSlot40(entry);
    }
    group->func_002762E0(list);
    group->unknownSlot3(1);
    Unknown104 = list;
    cFE3DIcon* slider = new ("f3tbslider", 0) cFE3DIcon(this, Unknown104);
    slider->func_002AD7E8(100.0f, 60.0f, 0.0f, 0.0f);
    slider->Unknown70 = 2;
    slider->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
    {
        t4Vector from(1.0f, 1.0f, 1.0f, 1.0f); // the tween's first value
        slider->Unknown110 = 0x2E;
        t4Vector to(1.0f, 0.953f, 0.729f, 0.106f); // and its last
        slider->func_002AC348(5, from);
        slider->func_002AC3B0(5, to, 30, 2);
    }
    slider->unknownSlot3(1);
    static_cast<cFE3DWList*>(Unknown104)->Unknown194 = slider;

    cFE3DWBufferedSingleLineText* count = new ("f3bufsngltxt", 0)
        cFE3DWBufferedSingleLineText(this, group, D_00337C58->Unknown5C);
    Unknown108 = count;
    count->func_002B1638("3 / 10 Tricks Completed");
    Unknown108->Unknown118 = 0.7f;
    Unknown108->unknownSlot33(tVec4F(1.0f, 0.953f, 0.729f, 0.106f));
    Unknown108->unknownSlot9(tVec4F(1.0f, 0.953f, 0.729f, 0.106f));
    Unknown108->Unknown70 = 4;
    {
        t4Vector size;
        Unknown108->unknownSlot37(&size);
        Unknown108->func_002ACB20(t4Vector((640.0f - size.Vector.X) * 0.5f, 65.0f, 0.0f, 1.0f));
    }
    static_cast<cFE3DWGroup*>(Unknown44)->func_002762E0(Unknown108);
    UnknownF8 = group;
    group->unknownSlot39();
    group->func_002ACB20(t4Vector(0.0f, 305.0f, 0.0f, 1.0f));
    func_002763F0(group);
    Unknown60 = -1;
    func_002742E8();
    // the slider starts 5 up and left of the list's first entry
    {
        t4Vector position = static_cast<cFE3DWidget*>(Unknown104->func_0026F970(0))->Unknown80;
        position[0] -= 5.0f;
        position[1] -= 5.0f;
        placeThing(static_cast<cFE3DWList*>(Unknown104)->Unknown194, position);
    }
    func_00275468(0);
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_00275148__19cFE3DStateTrickBook);
#ifdef SKIP_ASM
void cFE3DStateTrickBook::func_00275148()
{
    char character = *D_0032B390.func_00164318(Unknown2E);
    if (Unknown64 >= 0
        && static_cast<cVideoStreamMan*>(D_00337C58->Unknown734->Unknown124)->func_002002E8(Unknown64)) {
        static_cast<cVideoStreamMan*>(D_00337C58->Unknown734->Unknown124)->func_00200098(Unknown64);
        Unknown64 = -1;
        UnknownFC->Unknown110 = static_cast<cFE3DIcon*>(Unknown104->Unknown140)->Unknown110;
    }
    if (Unknown54 == 2) {
        if (func_001F9D28(D_00337C58->Unknown728)) {
            Unknown110->Unknown110 = 0x86;
            Unknown110->unknownSlot3(0);
            Unknown110->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
            Unknown54 = 0;
            func_0027A288(0);
        }
    } else if (Unknown54 == 1) {
        if (func_001F9D28(D_00337C58->Unknown728)) {
            tAIUnknownSlotInfo* slot = reinterpret_cast<tAIUnknownSlotInfo*>(D_0032B390.func_00163F18(character));
            int first = Unknown3C->Unknown140->ID * 5;
            for (int i = 0; i < Unknown58; i++) {
                cFE3DIcon* entry = static_cast<cFE3DIcon*>(Unknown104->func_0026F970(i));
                entry->unknownSlot4(1);
                entry->unknownSlot3(0);
                if (slot->func_00164258(first + i)) {
                    entry->unknownSlot31(1);
                } else {
                    entry->unknownSlot31(0);
                }
                entry->Unknown110 = i + 0x7C;
            }
            Unknown104->unknownSlot43(0);
            float gap = Unknown104->Unknown15C;
            float step = gap + 90.0f;
            float x = (640.0f - Unknown58 * step) * 0.5f;
            Unknown104->func_002ACB20(t4Vector(x, Unknown104->Unknown80.Vector.Y, 0.0f, 1.0f));
            t4Vector size;
            cFE3DWidget* left = static_cast<cFE3DWidget*>(Unknown104->Unknown148);
            left->unknownSlot37(&size);
            left->func_002ACB20(t4Vector(x - size.Vector.X - gap, left->Unknown80.Vector.Y, 0.0f, 1.0f));
            cFE3DThing* right = Unknown104->Unknown14C;
            right->func_002ACB20(t4Vector(x + Unknown58 * step, right->Unknown80.Vector.Y, 0.0f, 1.0f));
            UnknownFC->Unknown110 = static_cast<cFE3DIcon*>(Unknown104->Unknown140)->Unknown110;
            UnknownFC->unknownSlot9(Unknown104->Unknown140->Unknown60);
            Unknown54 = 0;
            if (Unknown30 == 0) {
                func_00275468(Unknown3C);
            }
        }
    }
    cFE3DState::func_00275148();
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_00274DF0__19cFE3DStateTrickBookP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateTrickBook::func_00274DF0(cFE3DState* other)
{
    D_00337C58->Unknown734->UnknownA4->func_00271420();
    UnknownF4 = 0;
    func_00154580();
    char character = *D_0032B390.func_00164318(Unknown2E);
    int rider = D_0032B390.func_00164330(character);
    if (Unknown110->Unknown110 == -5) {
        int file;
        if (rider == 0) {
            file = 5;
        } else if (rider == 1) {
            file = 8;
        } else if (rider == 2) {
            file = 7;
        } else if (rider == 3) {
            file = 9;
        } else if (rider == 4) {
            file = 10;
        } else if (rider == 5) {
            file = 11;
        } else if (rider == 6) {
            file = 6;
        } else if (rider == 7) {
            file = 4;
        } else if (rider == 8) {
            file = 12;
        } else if (rider == 9) {
            file = 13;
        } else if (rider == 10) {
            file = 14;
        } else if (rider == 11) {
            file = 15;
        }
        static_cast<cUnknown1F8C98*>(D_00337C58->Unknown728)->func_001F9B90(file, 1);
        Unknown54 = 2;
    } else if (Unknown60 == -1 && Unknown54 == 0) {
        func_0027A288(0);
    }
    char path[0x100];
    sprintf(path, "data/video/tb/tb_%s.big", riderRecord(rider).Prefix);
    Unknown68.func_0023BC28(path, 0x10);
    int level = reinterpret_cast<tAIUnknownSlotInfo*>(D_0032B390.func_00163F18(character))->func_00164060();
    for (int i = 0; i < 6; i++) {
        if (i <= level) {
            static_cast<cFE3DWidget*>(Unknown3C->func_0026F970(i))->unknownSlot4(1);
        } else {
            static_cast<cFE3DWidget*>(Unknown3C->func_0026F970(i))->unknownSlot4(0);
        }
    }
    Unknown3C->unknownSlot39();
    cFE3DState::func_00274DF0(other);
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_00274EC0__19cFE3DStateTrickBookP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateTrickBook::func_00274EC0(cFE3DState* other)
{
    func_001545B8();
    if (Unknown64 >= 0) {
        static_cast<cVideoStreamMan*>(D_00337C58->Unknown734->Unknown124)->func_00200098(Unknown64);
        Unknown64 = -1;
        UnknownFC->Unknown110 = static_cast<cFE3DIcon*>(Unknown104->Unknown140)->Unknown110;
    }
    static_cast<cVideoStreamMan*>(D_00337C58->Unknown734->Unknown124)->func_00200148();
    Unknown68.func_0023BCC0();
    cFE3DState::func_00274EC0(other);
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_00275888__19cFE3DStateTrickBookP11cFE3DWidget);
#ifdef SKIP_ASM
// Reads the ID through an inline, as retail does (func_002ACF48 is the out-of-line copy).
// Descriptive name: getID.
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
        UnknownFC->Unknown110 = static_cast<cFE3DIcon*>(Unknown104->Unknown140)->Unknown110;
        func_002B0FB8(Unknown10C, D_003AF5C8);
    } else {
        UnknownF4 = 1;
        cFE3DState::func_00275888(widget);
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_002759A0__19cFE3DStateTrickBookP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateTrickBook::func_002759A0(cFE3DWidget* widget)
{
    if (Unknown54) {
        return;
    }
    char character = *D_0032B390.func_00164318(Unknown2E);
    if (getID(widget) < 6 && getID(widget) >= 0) {
        if (Unknown60 != getID(widget)) {
            func_0027A288(getID(widget));
            Unknown104->unknownSlot43(0);
        }
        func_00275468(Unknown104);
        UnknownFC->Unknown110 = static_cast<cFE3DIcon*>(Unknown104->Unknown140)->Unknown110;
        UnknownFC->unknownSlot9(Unknown104->Unknown140->Unknown60);
    } else if (getID(widget) >= 7 && getID(widget) < 12) {
        int entry = getID(widget) - 7;
        int trick = Unknown60 * 5 + entry;
        int rider = D_0032B390.func_00164330(character);
        char path[0x100];
        sprintf(path, "data\\video\\tb\\%s_%03d.sss", riderRecord(rider).Prefix, trick);
        if (Unknown64 < 0) {
            Unknown64 = static_cast<cVideoStreamMan*>(D_00337C58->Unknown734->Unknown124)->OpenFile(path, 128, 128, 1, 15);
            tOverlayRecord picture = *func_002759C8(0x7B);
            picture.Unknown00 =
                static_cast<cVideoStreamMan*>(D_00337C58->Unknown734->Unknown124)->GetGsMemoryHandle(Unknown64);
            picture.ScaleX = 128.0f;
            picture.ScaleY = 128.0f;
            static_cast<cUnknown1F8C98*>(D_00337C58->Unknown728)->func_001F9EE8(0x7B, picture);
            UnknownFC->Unknown110 = 0x7B;
        }
    } else {
        cFE3DState::func_002759A0(widget);
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_002758C0__19cFE3DStateTrickBookP11cFE3DWidgetT1);
#ifdef SKIP_ASM
void cFE3DStateTrickBook::func_002758C0(cFE3DWidget* previous, cFE3DWidget* next)
{
    if (Unknown64 >= 0) {
        static_cast<cVideoStreamMan*>(D_00337C58->Unknown734->Unknown124)->func_00200098(Unknown64);
        Unknown64 = -1;
    }
    char character = *D_0032B390.func_00164318(Unknown2E);
    if (getID(next) >= 0 && getID(next) < 6) {
        func_0027A4A8(next->ID);
        func_002718F0(0x800A);
        if (Unknown110->Unknown110 != -5 && Unknown54 == 0) {
            func_0027A288(next->ID);
        }
        func_002B0F68(Unknown4C, 0xDD9);
    } else if (getID(next) >= 7 && getID(next) < 12) {
        int entry = next->ID - 7;
        UnknownFC->Unknown110 = static_cast<cFE3DIcon*>(next)->Unknown110;
        UnknownFC->unknownSlot9(next->Unknown60);
        int trick = Unknown60 * 5 + entry;
        char text[0x70];
        tVec4F colour;
        gGenTrickName(text, &func_00154638(D_0032B390.func_00164330(character), trick)->Name);
        func_0019E840(trick / 5, &colour);
        Unknown100->unknownSlot9(colour);
        func_002B0FB8(Unknown10C, text);
        Unknown10C->unknownSlot39();
        func_002718F0(0x800C);
        if (next->Unknown0A8) {
            static_cast<cFE3DWidget*>(func_00271848(4))->unknownSlot31(1);
        } else {
            static_cast<cFE3DWidget*>(func_00271848(4))->unknownSlot31(0);
        }
        func_002B0F68(Unknown4C, 0xDDA);
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_002763A8__19cFE3DStateTrickBookP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateTrickBook::func_002763A8(cFE3DWidget* widget)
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
    D_0032B390.Roster.Unknown320 = kGameMode6;
    D_00337C58->Unknown734->UnknownA4->func_002714B8(-1);
    D_00337C58->Unknown734->UnknownF0 = 3;
    func_00274878();
    func_00274BE0();
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_0027E918__22cFE3DStateRiderProfile);
#ifdef SKIP_ASM
void cFE3DStateRiderProfile::func_0027E918()
{
    cFE3DIcon* back = new ("f3drdrprflback", 0) cFE3DIcon(this, 0);
    back->unknownSlot9(tVec4F(1.0f, 0.6235f, 0.8392f, 0.8274f));
    back->func_002AD7E8(460.0f, 480.0f, 0.0f, 0.0f);
    back->func_002ACB20(t4Vector(180.0f, 0.0f, 0.0f, 1.0f));
    back->Unknown70 = 0;
    func_002763F0(back);
    cFE3DIcon* portrait = new ("f3drdrPIC", 0) cFE3DIcon(this, 0);
    portrait->func_002AD7E8(180.0f, 364.0f, 0.0f, 0.0f);
    portrait->func_002ACB20(t4Vector(0.0f, 58.0f, 0.0f, 1.0f));
    portrait->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
    portrait->Unknown110 = 0x7C;
    portrait->Unknown70 = 2;
    func_002763F0(portrait);
    Unknown4EC = portrait;
    cFE3DTiledIcon* edge = new ("f3dtldIconEdge", 0) cFE3DTiledIcon(this, 0);
    edge->Unknown110 = 0x28;
    edge->func_002AD7E8(func_002759C8(0x28)->ScaleX, 364.0f, 0.0f, 0.0f);
    edge->unknownSlot9(tVec4F(1.0f, 0.3912f, 0.5265f, 0.5191f));
    edge->func_002ACB20(t4Vector(180.0f - func_002759C8(0x28)->ScaleX, 58.0f, 0.0f, 1.0f));
    edge->Unknown70 = 3;
    edge->func_002B3F40(1.0f, 480.0f / func_002759C8(0x28)->ScaleY);
    func_002763F0(edge);
    cFE3DIcon* bar = new ("f3dltrbox", 0) cFE3DIcon(this, 0);
    bar->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
    bar->Unknown110 = -5;
    bar->func_002ACB20(t4Vector(0.0f, 0.0f, 0.0f, 1.0f));
    bar->func_002AD7E8(640.0f, 58.0f, 0.0f, 0.0f);
    bar->Unknown70 = 2;
    func_002763F0(bar);
    bar = new ("f3dltrbox", 0) cFE3DIcon(this, 0);
    bar->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
    bar->Unknown110 = -5;
    bar->func_002ACB20(t4Vector(0.0f, 422.0f, 0.0f, 1.0f));
    bar->func_002AD7E8(640.0f, 58.0f, 0.0f, 0.0f);
    bar->Unknown70 = 2;
    func_002763F0(bar);
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_0027F600__22cFE3DStateRiderProfile);
#ifdef SKIP_ASM
// Fills the first page: fifteen lines about the rider, each a label and the rider's own text.
void cFE3DStateRiderProfile::func_0027F600()
{
    cFE3DWGroup* group = Unknown4F0[0];
    char character = *D_0032B390.func_00164318(Unknown2E);
    cFE3DMenu* menu = new ("f3rdrBioMnu", 0) cFE3DMenu(this, group, 1, 2, 0);
    float scale = 0.8f;
    int first = 0;
    switch (D_0032B390.func_00164330(character)) {
    case 0:
        first = 0xBAC;
        break;
    case 1:
        first = 0xBBB;
        break;
    case 2:
        first = 0xBCA;
        break;
    case 3:
        first = 0xBD9;
        break;
    case 4:
        first = 0xBE8;
        break;
    case 5:
        first = 0xBF7;
        break;
    case 6:
        first = 0xC06;
        break;
    case 7:
        first = 0xC15;
        break;
    case 8:
        first = 0xC24;
        break;
    case 9:
        first = 0xC33;
        break;
    case 10:
        first = 0xC42;
        break;
    case 11:
        first = 0xC51;
        break;
    }
    {
        cFE3DWTextEntry* entry = new ("f3drdrBioTXTNTRY", 0) cFE3DWTextEntry(this, group, D_00337C58->Unknown60);
        cFE3DWSingleLineText* text = new ("f3drdrBioTxt", 0) cFE3DWSingleLineText(this, group, D_00337C58->Unknown60);
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B15E8(0x24A);
        text->func_002B15E8(first);
        entry->Unknown11C = 5;
        entry->func_002B32A8(text);
        entry->Unknown130 = 6;
        entry->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
        text->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
        text->func_002B4A80(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A80(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A90(0);
        text->func_002B4A90(0);
        menu->unknownSlot40(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3drdrBioTXTNTRY", 0) cFE3DWTextEntry(this, group, D_00337C58->Unknown60);
        cFE3DWSingleLineText* text = new ("f3drdrBioTxt", 0) cFE3DWSingleLineText(this, group, D_00337C58->Unknown60);
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B15E8(0x24B);
        text->func_002B15E8(first + 1);
        entry->Unknown11C = 5;
        entry->func_002B32A8(text);
        entry->Unknown130 = 6;
        entry->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
        text->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
        text->func_002B4A80(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A80(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A90(0);
        text->func_002B4A90(0);
        menu->unknownSlot40(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3drdrBioTXTNTRY", 0) cFE3DWTextEntry(this, group, D_00337C58->Unknown60);
        cFE3DWSingleLineText* text = new ("f3drdrBioTxt", 0) cFE3DWSingleLineText(this, group, D_00337C58->Unknown60);
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B15E8(0x24C);
        text->func_002B15E8(first + 2);
        entry->Unknown11C = 5;
        entry->func_002B32A8(text);
        entry->Unknown130 = 6;
        entry->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
        text->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
        text->func_002B4A80(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A80(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A90(0);
        text->func_002B4A90(0);
        menu->unknownSlot40(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3drdrBioTXTNTRY", 0) cFE3DWTextEntry(this, group, D_00337C58->Unknown60);
        cFE3DWSingleLineText* text = new ("f3drdrBioTxt", 0) cFE3DWSingleLineText(this, group, D_00337C58->Unknown60);
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B15E8(0x24D);
        text->func_002B15E8(first + 3);
        entry->Unknown11C = 5;
        entry->func_002B32A8(text);
        entry->Unknown130 = 6;
        entry->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
        text->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
        text->func_002B4A80(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A80(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A90(0);
        text->func_002B4A90(0);
        menu->unknownSlot40(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3drdrBioTXTNTRY", 0) cFE3DWTextEntry(this, group, D_00337C58->Unknown60);
        cFE3DWSingleLineText* text = new ("f3drdrBioTxt", 0) cFE3DWSingleLineText(this, group, D_00337C58->Unknown60);
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B15E8(0x24E);
        text->func_002B15E8(first + 4);
        entry->Unknown11C = 5;
        entry->func_002B32A8(text);
        entry->Unknown130 = 6;
        entry->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
        text->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
        text->func_002B4A80(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A80(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A90(0);
        text->func_002B4A90(0);
        menu->unknownSlot40(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3drdrBioTXTNTRY", 0) cFE3DWTextEntry(this, group, D_00337C58->Unknown60);
        cFE3DWSingleLineText* text = new ("f3drdrBioTxt", 0) cFE3DWSingleLineText(this, group, D_00337C58->Unknown60);
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B15E8(0x24F);
        text->func_002B15E8(first + 5);
        entry->Unknown11C = 5;
        entry->func_002B32A8(text);
        entry->Unknown130 = 6;
        entry->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
        text->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
        text->func_002B4A80(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A80(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A90(0);
        text->func_002B4A90(0);
        menu->unknownSlot40(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3drdrBioTXTNTRY", 0) cFE3DWTextEntry(this, group, D_00337C58->Unknown60);
        cFE3DWSingleLineText* text = new ("f3drdrBioTxt", 0) cFE3DWSingleLineText(this, group, D_00337C58->Unknown60);
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B15E8(0x250);
        text->func_002B15E8(first + 6);
        entry->Unknown11C = 5;
        entry->func_002B32A8(text);
        entry->Unknown130 = 6;
        entry->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
        text->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
        text->func_002B4A80(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A80(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A90(0);
        text->func_002B4A90(0);
        menu->unknownSlot40(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3drdrBioTXTNTRY", 0) cFE3DWTextEntry(this, group, D_00337C58->Unknown60);
        cFE3DWSingleLineText* text = new ("f3drdrBioTxt", 0) cFE3DWSingleLineText(this, group, D_00337C58->Unknown60);
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B15E8(0x251);
        text->func_002B15E8(first + 7);
        entry->Unknown11C = 5;
        entry->func_002B32A8(text);
        entry->Unknown130 = 6;
        entry->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
        text->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
        text->func_002B4A80(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A80(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A90(0);
        text->func_002B4A90(0);
        menu->unknownSlot40(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3drdrBioTXTNTRY", 0) cFE3DWTextEntry(this, group, D_00337C58->Unknown60);
        cFE3DWSingleLineText* text = new ("f3drdrBioTxt", 0) cFE3DWSingleLineText(this, group, D_00337C58->Unknown60);
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B15E8(0x252);
        text->func_002B15E8(first + 8);
        entry->Unknown11C = 5;
        entry->func_002B32A8(text);
        entry->Unknown130 = 6;
        entry->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
        text->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
        text->func_002B4A80(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A80(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A90(0);
        text->func_002B4A90(0);
        menu->unknownSlot40(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3drdrBioTXTNTRY", 0) cFE3DWTextEntry(this, group, D_00337C58->Unknown60);
        cFE3DWSingleLineText* text = new ("f3drdrBioTxt", 0) cFE3DWSingleLineText(this, group, D_00337C58->Unknown60);
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B15E8(0x253);
        text->func_002B15E8(first + 9);
        entry->Unknown11C = 5;
        entry->func_002B32A8(text);
        entry->Unknown130 = 6;
        entry->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
        text->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
        text->func_002B4A80(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A80(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A90(0);
        text->func_002B4A90(0);
        menu->unknownSlot40(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3drdrBioTXTNTRY", 0) cFE3DWTextEntry(this, group, D_00337C58->Unknown60);
        cFE3DWSingleLineText* text = new ("f3drdrBioTxt", 0) cFE3DWSingleLineText(this, group, D_00337C58->Unknown60);
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B15E8(0x254);
        text->func_002B15E8(first + 10);
        entry->Unknown11C = 5;
        entry->func_002B32A8(text);
        entry->Unknown130 = 6;
        entry->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
        text->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
        text->func_002B4A80(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A80(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A90(0);
        text->func_002B4A90(0);
        menu->unknownSlot40(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3drdrBioTXTNTRY", 0) cFE3DWTextEntry(this, group, D_00337C58->Unknown60);
        cFE3DWSingleLineText* text = new ("f3drdrBioTxt", 0) cFE3DWSingleLineText(this, group, D_00337C58->Unknown60);
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B15E8(0x255);
        text->func_002B15E8(first + 11);
        entry->Unknown11C = 5;
        entry->func_002B32A8(text);
        entry->Unknown130 = 6;
        entry->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
        text->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
        text->func_002B4A80(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A80(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A90(0);
        text->func_002B4A90(0);
        menu->unknownSlot40(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3drdrBioTXTNTRY", 0) cFE3DWTextEntry(this, group, D_00337C58->Unknown60);
        cFE3DWSingleLineText* text = new ("f3drdrBioTxt", 0) cFE3DWSingleLineText(this, group, D_00337C58->Unknown60);
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B15E8(0x256);
        text->func_002B15E8(first + 12);
        entry->Unknown11C = 5;
        entry->func_002B32A8(text);
        entry->Unknown130 = 6;
        entry->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
        text->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
        text->func_002B4A80(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A80(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A90(0);
        text->func_002B4A90(0);
        menu->unknownSlot40(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3drdrBioTXTNTRY", 0) cFE3DWTextEntry(this, group, D_00337C58->Unknown60);
        cFE3DWSingleLineText* text = new ("f3drdrBioTxt", 0) cFE3DWSingleLineText(this, group, D_00337C58->Unknown60);
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B15E8(0x257);
        text->func_002B15E8(first + 13);
        entry->Unknown11C = 5;
        entry->func_002B32A8(text);
        entry->Unknown130 = 6;
        entry->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
        text->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
        text->func_002B4A80(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A80(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A90(0);
        text->func_002B4A90(0);
        menu->unknownSlot40(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3drdrBioTXTNTRY", 0) cFE3DWTextEntry(this, group, D_00337C58->Unknown60);
        cFE3DWSingleLineText* text = new ("f3drdrBioTxt", 0) cFE3DWSingleLineText(this, group, D_00337C58->Unknown60);
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B15E8(0x258);
        text->func_002B15E8(first + 14);
        entry->Unknown11C = 5;
        entry->func_002B32A8(text);
        entry->Unknown130 = 6;
        entry->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
        text->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
        text->func_002B4A80(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A80(scale);
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A90(0);
        text->func_002B4A90(0);
        menu->unknownSlot40(entry);
    }
    menu->func_0026F7B0(1);
    menu->func_002ACB20(t4Vector(350.0f, 111.0f, 0.0f, 1.0f));
    menu->func_0026F780(2);
    menu->func_0026F6F0(4.0f);
    group->func_002762E0(menu);
    group->unknownSlot3(1);
}
#endif

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF8D0);

INCLUDE_ASM("fe/fe3dstates_character", func_00282D30__22cFE3DStateRiderProfile);
#ifdef SKIP_ASM
// Fills the third page: the best times and scores on each track, and the list of ranks.
void cFE3DStateRiderProfile::func_00282D30()
{
    cFE3DWGroup* group = Unknown4F0[2];
    char character = *D_0032B390.func_00164318(Unknown2E);
    int tracks[10] = { 0, 1, 2, 3, 4, 8, 5, 11, 7, 6 };
    cFE3DMenu* times = new ("f3rdrraceMnu", 0) cFE3DMenu(this, group, 1, 2, 0);
    cFE3DMenu* scores = new ("f3rdrShowoffMnu", 0) cFE3DMenu(this, group, 1, 2, 0);
    int rider = D_0032B390.func_00164330(character);
    for (int i = 0; i < 10; i++) {
        int track = tracks[i];
        cFE3DWTextEntry* entry = new ("f3drdrBstTXTNTRY", 0) cFE3DWTextEntry(this, times, D_00337C58->Unknown60);
        cFE3DTextIcon* time = new ("f3drdrBstRCVal", 0) cFE3DTextIcon(this, times, D_00337C58->Unknown60);
        cFE3DWSingleLineText* name = new ("f3buftxt", 0) cFE3DWSingleLineText(this, times, D_00337C58->Unknown60);
        name->func_002B15E8(D_0032B390.func_0016B650(track));
        name->func_002B4A80(0.8f);
        name->func_002B4A90(0);
        name->unknownSlot33(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
        name->unknownSlot34(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        entry->func_002B3300(name);
        entry->func_002B32A8(time);
        entry->Unknown11C = 5;
        entry->Unknown130 = 6;
        time->Unknown11C = 6;
        time->Unknown130 = 6;
        time->Unknown120 = t4Vector(70.0f, 0.0f, 0.0f, 0.0f);
        static_cast<cFE3DWSingleLineText*>(time->Unknown110)->func_002B4A90(0);
        if (track == 6 || track == 7) {
            if (track == 6) {
                name->unknownSlot31(D_0032B390.func_00163BB8(3, track));
            } else {
                name->unknownSlot31(D_0032B390.func_00163BB8(1, track));
            }
            if (name->Unknown0A8) {
                static_cast<cFE3DWSingleLineText*>(time->Unknown110)->func_002B15E8(0xDDD);
            } else {
                time->setText("---");
            }
            time->func_0028E020(0x38, 20.0f, 15.0f);
            time->Unknown114->unknownSlot4(0);
        } else {
            switch (D_0032B390.func_00163E28(4, track)) {
            case 0:
                time->func_0028E020(0x3A, 20.0f, 15.0f);
                break;
            case 1:
                time->func_0028E020(0x39, 20.0f, 15.0f);
                break;
            case 2:
                time->func_0028E020(0x38, 20.0f, 15.0f);
                break;
            default:
                time->func_0028E020(0x38, 20.0f, 15.0f);
                time->Unknown114->unknownSlot4(0);
                break;
            }
            if (D_0032B390.Options.Unknown00F8[rider].UnknownFC[track] <= 0) {
                func_0017CCB8(Unknown58[track], "---");
            } else {
                func_001A6BA0(D_0032B390.Options.Unknown00F8[rider].UnknownFC[track], Unknown58[track]);
            }
            time->setText(Unknown58[track]);
            name->unknownSlot31(1);
        }
        static_cast<cFE3DWSingleLineText*>(time->Unknown110)->func_002B4A80(0.8f);
        time->Unknown110->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
        if (!(track == 6 || track == 7)) {
            cFE3DTextIcon* score = new ("f3drdrBstShowVal", 0) cFE3DTextIcon(this, scores, D_00337C58->Unknown60);
            switch (D_0032B390.func_00163E28(5, track)) {
            case 0:
                score->func_0028E020(0x3A, 20.0f, 15.0f);
                break;
            case 1:
                score->func_0028E020(0x39, 20.0f, 15.0f);
                break;
            case 2:
                score->func_0028E020(0x38, 20.0f, 15.0f);
                break;
            default:
                score->func_0028E020(0x3A, 20.0f, 15.0f);
                score->Unknown114->unknownSlot4(0);
                break;
            }
            score->Unknown11C = 6;
            score->Unknown130 = 6;
            score->Unknown120 = t4Vector(70.0f, 0.0f, 0.0f, 0.0f);
            static_cast<cFE3DWSingleLineText*>(score->Unknown110)->func_002B4A90(0);
            if (D_0032B390.Options.Unknown00F8[rider].Unknown130[track] <= 0) {
                strcpy(Unknown364[track], "---");
            } else {
                sprintf(Unknown364[track], "%d", D_0032B390.Options.Unknown00F8[rider].Unknown130[track]);
            }
            score->setText(Unknown364[track]);
            static_cast<cFE3DWSingleLineText*>(score->Unknown110)->func_002B4A80(0.8f);
            score->Unknown110->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
            scores->unknownSlot40(score);
        }
        times->unknownSlot40(entry);
    }
    times->func_0026F7B0(1);
    times->func_002ACB20(t4Vector(320.0f, 150.0f, 0.0f, 1.0f));
    times->func_0026F780(2);
    times->func_0026F6F0(6.0f);
    group->func_002762E0(times);
    scores->func_0026F7B0(1);
    scores->func_002ACB20(t4Vector(470.0f, 150.0f, 0.0f, 1.0f));
    scores->func_0026F780(2);
    scores->func_0026F6F0(6.0f);
    group->func_002762E0(scores);
    cFE3DWSingleLineText* title = new ("f3colmntitle", 0) cFE3DWSingleLineText(this, group, D_00337C58->Unknown60);
    title->func_002B15E8(0xC70);
    title->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
    title->func_002B4A90(0);
    title->func_002ACB20(t4Vector(320.0f, 110.0f, 0.0f, 1.0f));
    title->func_002B4A80(0.8f);
    group->func_002762E0(title);
    title = new ("f3colmntitle", 0) cFE3DWSingleLineText(this, group, D_00337C58->Unknown60);
    title->func_002B15E8(0xC72);
    title->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
    title->func_002B4A90(0);
    title->func_002ACB20(t4Vector(320.0f, 125.0f, 0.0f, 1.0f));
    title->func_002B4A80(0.8f);
    group->func_002762E0(title);
    title = new ("f3colmntitle", 0) cFE3DWSingleLineText(this, group, D_00337C58->Unknown60);
    title->func_002B15E8(0xC73);
    title->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
    title->func_002B4A90(0);
    title->func_002ACB20(t4Vector(390.0f, 125.0f, 0.0f, 1.0f));
    title->func_002B4A80(0.8f);
    group->func_002762E0(title);
    title = new ("f3colmntitle", 0) cFE3DWSingleLineText(this, group, D_00337C58->Unknown60);
    title->func_002B15E8(0xC71);
    title->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
    title->func_002B4A90(0);
    title->func_002ACB20(t4Vector(470.0f, 110.0f, 0.0f, 1.0f));
    title->func_002B4A80(0.8f);
    group->func_002762E0(title);
    title = new ("f3colmntitle", 0) cFE3DWSingleLineText(this, group, D_00337C58->Unknown60);
    title->func_002B15E8(0xC74);
    title->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
    title->func_002B4A90(0);
    title->func_002ACB20(t4Vector(470.0f, 125.0f, 0.0f, 1.0f));
    title->func_002B4A80(0.8f);
    group->func_002762E0(title);
    title = new ("f3colmntitle", 0) cFE3DWSingleLineText(this, group, D_00337C58->Unknown60);
    title->func_002B15E8(0xC73);
    title->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
    title->func_002B4A90(0);
    title->func_002ACB20(t4Vector(540.0f, 125.0f, 0.0f, 1.0f));
    title->func_002B4A80(0.8f);
    group->func_002762E0(title);
    t4Vector offset(120.0f, 20.0f, 0.0f, 0.0f);
    cFE3DWList* list = new ("f3wlstWCrank", 0) cFE3DWList(this, group, 2, 0, 0, 1);
    list->func_0026F7B0(1);
    list->func_002B6818(1);
    list->func_0026F780(1);
    list->func_0026F6E0(0);
    list->Unknown170 = offset;
    list->func_0026F6F0(7.0f);
    list->unknownSlot30(1);
    tVec4F colour(1.0f, 0.5f, 0.5f, 0.5f);
    for (int i = 0; i < 10; i++) {
        cFE3DWSingleLineText* item = new ("f3snglntxtRANK", 0) cFE3DWSingleLineText(this, list, D_00337C58->Unknown5C);
        item->unknownSlot32(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
        item->unknownSlot33(colour);
        item->unknownSlot9(colour);
        int id;
        if (i == 0) {
            id = 0x17;
        }
        if (i == 1) {
            id = 0x18;
        }
        if (i == 2) {
            id = 0x19;
        }
        if (i == 3) {
            id = 0x1A;
        }
        if (i == 4) {
            id = 0x1B;
        }
        if (i == 5) {
            id = 0x1C;
        }
        if (i == 6) {
            id = 0x1D;
        }
        if (i == 7) {
            id = 0x1E;
        }
        if (i == 8) {
            id = 0x1F;
        }
        if (i == 9) {
            id = 0x20;
        }
        item->ID = i;
        item->func_002B4A90(0);
        item->func_002B4A80(0.7f);
        item->Unknown70 = 1;
        item->func_002B15E8(id);
        list->unknownSlot40(item);
    }
    cFE3DIcon* bar = new ("f3diconSLDR", 0) cFE3DIcon(this, list);
    bar->Unknown110 = -5;
    bar->unknownSlot9(tVec4F(0.7f, 1.5625f, 1.2499f, 0.2687f));
    bar->func_002AD7E8(180.0f, 30.0f, 0.0f, 0.0f);
    bar->Unknown70 = -2;
    group->func_002762E0(bar);
    Unknown508 = bar;
    list->func_002ACB20(t4Vector(45.0f, 100.0f, 0.0f, 1.0f));
    group->func_002762E0(list);
    Unknown504 = list;
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_00284C70__22cFE3DStateRiderProfile);
#ifdef SKIP_ASM
// Fills the first page with the rider's biography: the strings of a range of IDs.
void cFE3DStateRiderProfile::func_00284C70()
{
    cFE3DWGroup* group = Unknown4F0[4];
    char character = *D_0032B390.func_00164318(Unknown2E);
    cFE3DScrollingText* text = new ("f3rdrbiotxt", 0)
            cFE3DScrollingText(this, group, D_00337C58->Unknown60);
    int index = D_0032B390.func_00164330(character);
    // The IDs of the heading and the last line, for each rider.
    int ranges[12][2] = {
        { 0x351, 0x3A3 }, { 0x3AA, 0x437 }, { 0x444, 0x4A1 }, { 0x4AA, 0x50F }, { 0x512, 0x571 }, { 0x578, 0x5DA },
        { 0x5E1, 0x646 }, { 0x64A, 0x6AD }, { 0x6B5, 0x73A }, { 0x741, 0x793 }, { 0x799, 0x802 }, { 0x80A, 0x859 },
    };
    int first = ranges[index][0];
    int last = ranges[index][1];
    text->func_002B2710(first + 1);
    text->func_002B2700(last);
    text->func_002B2728(0);
    text->unknownSlot38(t4Vector(350.0f, 260.0f, 0.0f, 1.0f));
    text->func_002ACB20(t4Vector(205.0f, 120.0f, 0.0f, 1.0f));
    text->unknownSlot32(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
    text->unknownSlot33(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
    text->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
    text->func_002B26B0(1);
    text->func_002B2738(0.8f);
    text->func_002B26D8(8.0f);
    text->func_002B26B8(0);
    text->unknownSlot39();
    group->func_002762E0(text);
    group->unknownSlot3(1);
}
#endif

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF918);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF930);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF940);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF950);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF958);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF970);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF978);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF988);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF998);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF9A8);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF9B8);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AF9C8);

INCLUDE_ASM("fe/fe3dstates_character", func_00284F60__22cFE3DStateRiderProfile);
#ifdef SKIP_ASM
void cFE3DStateRiderProfile::func_00284F60()
{
    cFE3DWGroup* group = Unknown4F0[1];
    char character = *D_0032B390.func_00164318(Unknown2E);
    cFE3DScrollingText* text = new ("f3rdrbiotxt", 0)
            cFE3DScrollingText(this, group, D_00337C58->Unknown60);
    int index = D_0032B390.func_00164330(character);
    int first = 0;
    int last = 0;
    switch (index) {
    case 0:
        first = 0x259;
        last = 0x267;
        break;
    case 1:
        first = 0x268;
        last = 0x27E;
        break;
    case 2:
        first = 0x27F;
        last = 0x291;
        break;
    case 3:
        first = 0x292;
        last = 0x2A8;
        break;
    case 4:
        first = 0x2A9;
        last = 0x2BC;
        break;
    case 5:
        first = 0x2BD;
        last = 0x2D4;
        break;
    case 6:
        first = 0x2D5;
        last = 0x2E9;
        break;
    case 7:
        first = 0x2EA;
        last = 0x2FF;
        break;
    case 8:
        first = 0x300;
        last = 0x313;
        break;
    case 9:
        first = 0x314;
        last = 0x322;
        break;
    case 10:
        first = 0x323;
        last = 0x33C;
        break;
    case 11:
        first = 0x33D;
        last = 0x350;
        break;
    }
    first++;
    text->func_002B2710(first);
    text->func_002B2700(last);
    text->func_002B2728(0);
    text->unknownSlot38(t4Vector(350.0f, 260.0f, 0.0f, 1.0f));
    text->func_002ACB20(t4Vector(205.0f, 120.0f, 0.0f, 1.0f));
    text->unknownSlot32(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
    text->unknownSlot33(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
    text->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
    text->func_002B26B0(1);
    text->func_002B2738(0.8f);
    text->func_002B26D8(8.0f);
    text->func_002B26B8(0);
    text->unknownSlot39();
    group->func_002762E0(text);
    group->unknownSlot3(1);
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_00285230__22cFE3DStateRiderProfile);
#ifdef SKIP_ASM
// 98.9%, see doc/problematic_functions.md
// Fills the fourth page: the rider's bests with the track of each, and the favourite track.
void cFE3DStateRiderProfile::func_00285230()
{
    char character = *D_0032B390.func_00164318(Unknown2E);
    cFE3DWGroup* group = Unknown4F0[3];
    tRiderBests bests = D_0032B390.Options.Unknown00F8[D_0032B390.func_00164330(character)].Unknown60;
    {
        t4Vector place(80.0f, 0.0f, 0.0f, 0.0f);
        int line = 0;
        cFE3DMenu* menu = new ("f3rdrShortBioMnu", 0) cFE3DMenu(this, group, 1, 2, 0);
        {
            cFE3DWTextEntry* entry = new ("f3drdrBstTXTNTRY", 0) cFE3DWTextEntry(this, menu, D_00337C58->Unknown60);
            cFE3DWTextEntry* value = new ("f3drdrBstvalues", 0) cFE3DWTextEntry(this, entry, D_00337C58->Unknown60);
            cFE3DWSingleLineText* venue = new ("f3drdrBstvenue", 0) cFE3DWSingleLineText(this, value, D_00337C58->Unknown60);
            entry->Unknown118 = 15.0f;
            entry->Unknown11C = 5;
            entry->func_002B32A8(value);
            entry->Unknown130 = 6;
            value->Unknown11C = 6;
            value->Unknown130 = 6;
            value->Unknown120 = place;
            value->func_002B32A8(venue);
            entry->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
            value->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
            venue->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
            static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B15E8(0xC60);
            if (bests.Unknown00[0].Value <= 0) {
                func_0017CCB8(D_003D3098[line], "-");
                venue->func_002B1638("---");
            } else {
                func_0017CE70(D_003D3098[line], "%d", bests.Unknown00[0].Value);
                venue->func_002B1638(D_00332F28[bests.Unknown00[0].Track].Unknown04);
            }
            value->setText(D_003D3098[line++]);
            static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A90(0);
            static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A80(0.8f);
            static_cast<cFE3DWSingleLineText*>(value->Unknown110)->func_002B4A90(0);
            venue->func_002B4A80(0.8f);
            static_cast<cFE3DWSingleLineText*>(value->Unknown110)->func_002B4A80(0.8f);
            venue->func_002B4A90(0);
            menu->unknownSlot40(entry);
        }
        {
            cFE3DWTextEntry* entry = new ("f3drdrBstTXTNTRY", 0) cFE3DWTextEntry(this, menu, D_00337C58->Unknown60);
            cFE3DWTextEntry* value = new ("f3drdrBstvalues", 0) cFE3DWTextEntry(this, entry, D_00337C58->Unknown60);
            cFE3DWSingleLineText* venue = new ("f3drdrBstvenue", 0) cFE3DWSingleLineText(this, value, D_00337C58->Unknown60);
            entry->Unknown11C = 5;
            entry->func_002B32A8(value);
            entry->Unknown130 = 6;
            entry->Unknown118 = 15.0f;
            value->Unknown11C = 6;
            value->Unknown130 = 6;
            value->Unknown120 = place;
            value->func_002B32A8(venue);
            entry->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
            value->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
            venue->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
            static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B15E8(0xC61);
            if (bests.Unknown00[1].Value <= 0) {
                func_0017CCB8(D_003D3098[line], "-");
                venue->func_002B1638("---");
            } else {
                func_0017CE70(D_003D3098[line], "%d", bests.Unknown00[1].Value);
                venue->func_002B1638(D_00332F28[bests.Unknown00[1].Track].Unknown04);
            }
            value->setText(D_003D3098[line++]);
            static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A90(0);
            static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A80(0.8f);
            static_cast<cFE3DWSingleLineText*>(value->Unknown110)->func_002B4A90(0);
            static_cast<cFE3DWSingleLineText*>(value->Unknown110)->func_002B4A80(0.8f);
            venue->func_002B4A90(0);
            venue->func_002B4A80(0.8f);
            menu->unknownSlot40(entry);
        }
        {
            cFE3DWTextEntry* entry = new ("f3drdrBstTXTNTRY", 0) cFE3DWTextEntry(this, menu, D_00337C58->Unknown60);
            cFE3DWTextEntry* value = new ("f3drdrBstvalues", 0) cFE3DWTextEntry(this, entry, D_00337C58->Unknown60);
            cFE3DWSingleLineText* venue = new ("f3drdrBstvenue", 0) cFE3DWSingleLineText(this, value, D_00337C58->Unknown60);
            entry->Unknown11C = 5;
            entry->func_002B32A8(value);
            entry->Unknown130 = 6;
            entry->Unknown118 = 15.0f;
            value->Unknown11C = 6;
            value->Unknown130 = 6;
            value->Unknown120 = place;
            value->func_002B32A8(venue);
            entry->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
            value->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
            venue->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
            static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B15E8(0xC62);
            if (bests.Unknown00[2].Value <= 0) {
                func_0017CCB8(D_003D3098[line], "-");
                venue->func_002B1638("---");
            } else {
                func_0017CE70(D_003D3098[line], "%d", bests.Unknown00[2].Value);
                venue->func_002B1638(D_00332F28[bests.Unknown00[2].Track].Unknown04);
            }
            value->setText(D_003D3098[line++]);
            static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A90(0);
            static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A80(0.8f);
            static_cast<cFE3DWSingleLineText*>(value->Unknown110)->func_002B4A90(0);
            static_cast<cFE3DWSingleLineText*>(value->Unknown110)->func_002B4A80(0.8f);
            venue->func_002B4A90(0);
            venue->func_002B4A80(0.8f);
            menu->unknownSlot40(entry);
        }
        {
            cFE3DWTextEntry* entry = new ("f3drdrBstTXTNTRY", 0) cFE3DWTextEntry(this, menu, D_00337C58->Unknown60);
            cFE3DWTextEntry* value = new ("f3drdrBstvalues", 0) cFE3DWTextEntry(this, entry, D_00337C58->Unknown60);
            cFE3DWSingleLineText* venue = new ("f3drdrBstvenue", 0) cFE3DWSingleLineText(this, value, D_00337C58->Unknown60);
            entry->Unknown11C = 5;
            entry->func_002B32A8(value);
            entry->Unknown130 = 6;
            entry->Unknown118 = 15.0f;
            value->Unknown11C = 6;
            value->Unknown130 = 6;
            value->Unknown120 = place;
            value->func_002B32A8(venue);
            entry->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
            value->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
            venue->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
            static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B15E8(0xC68);
            if (bests.Unknown6C[0].Value <= 0) {
                func_0017CCB8(D_003D3098[line], "-");
                venue->func_002B1638("---");
            } else {
                func_0017CE70(D_003D3098[line], "%d", bests.Unknown6C[0].Value);
                venue->func_002B1638(D_00332F28[bests.Unknown6C[0].Track].Unknown04);
            }
            value->setText(D_003D3098[line++]);
            static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A90(0);
            static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A80(0.8f);
            static_cast<cFE3DWSingleLineText*>(value->Unknown110)->func_002B4A90(0);
            static_cast<cFE3DWSingleLineText*>(value->Unknown110)->func_002B4A80(0.8f);
            venue->func_002B4A90(0);
            venue->func_002B4A80(0.8f);
            menu->unknownSlot40(entry);
        }
        {
            cFE3DWTextEntry* entry = new ("f3drdrBstTXTNTRY", 0) cFE3DWTextEntry(this, menu, D_00337C58->Unknown60);
            cFE3DWTextEntry* value = new ("f3drdrBstvalues", 0) cFE3DWTextEntry(this, entry, D_00337C58->Unknown60);
            cFE3DWSingleLineText* venue = new ("f3drdrBstvenue", 0) cFE3DWSingleLineText(this, value, D_00337C58->Unknown60);
            entry->Unknown11C = 5;
            entry->func_002B32A8(value);
            entry->Unknown130 = 6;
            entry->Unknown118 = 15.0f;
            value->Unknown11C = 6;
            value->Unknown130 = 6;
            value->Unknown120 = place;
            value->func_002B32A8(venue);
            entry->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
            value->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
            venue->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
            static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B15E8(0xC69);
            if (bests.Unknown6C[1].Value <= 0) {
                func_0017CCB8(D_003D3098[line], "-");
                venue->func_002B1638("---");
            } else {
                func_0017CE70(D_003D3098[line], "%d", bests.Unknown6C[1].Value);
                venue->func_002B1638(D_00332F28[bests.Unknown6C[1].Track].Unknown04);
            }
            value->setText(D_003D3098[line++]);
            static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A90(0);
            static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A80(0.8f);
            static_cast<cFE3DWSingleLineText*>(value->Unknown110)->func_002B4A90(0);
            static_cast<cFE3DWSingleLineText*>(value->Unknown110)->func_002B4A80(0.8f);
            venue->func_002B4A90(0);
            venue->func_002B4A80(0.8f);
            menu->unknownSlot40(entry);
        }
        {
            cFE3DWTextEntry* entry = new ("f3drdrBstTXTNTRY", 0) cFE3DWTextEntry(this, menu, D_00337C58->Unknown60);
            cFE3DWTextEntry* value = new ("f3drdrBstvalues", 0) cFE3DWTextEntry(this, entry, D_00337C58->Unknown60);
            cFE3DWSingleLineText* venue = new ("f3drdrBstvenue", 0) cFE3DWSingleLineText(this, value, D_00337C58->Unknown60);
            entry->Unknown11C = 5;
            entry->func_002B32A8(value);
            entry->Unknown130 = 6;
            entry->Unknown118 = 15.0f;
            value->Unknown11C = 6;
            value->Unknown130 = 6;
            value->Unknown120 = place;
            value->func_002B32A8(venue);
            entry->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
            value->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
            venue->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
            static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B15E8(0xC6A);
            if (bests.Unknown6C[2].Value <= 0) {
                func_0017CCB8(D_003D3098[line], "-");
                venue->func_002B1638("---");
            } else {
                func_0017CE70(D_003D3098[line], "%d", bests.Unknown6C[2].Value);
                venue->func_002B1638(D_00332F28[bests.Unknown6C[2].Track].Unknown04);
            }
            value->setText(D_003D3098[line++]);
            static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A90(0);
            static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A80(0.8f);
            static_cast<cFE3DWSingleLineText*>(value->Unknown110)->func_002B4A90(0);
            static_cast<cFE3DWSingleLineText*>(value->Unknown110)->func_002B4A80(0.8f);
            venue->func_002B4A90(0);
            venue->func_002B4A80(0.8f);
            menu->unknownSlot40(entry);
        }
        {
            cFE3DWTextEntry* entry = new ("f3drdrBstTXTNTRY", 0) cFE3DWTextEntry(this, menu, D_00337C58->Unknown60);
            cFE3DWTextEntry* value = new ("f3drdrBstvalues", 0) cFE3DWTextEntry(this, entry, D_00337C58->Unknown60);
            cFE3DWSingleLineText* venue = new ("f3drdrBstvenue", 0) cFE3DWSingleLineText(this, value, D_00337C58->Unknown60);
            entry->Unknown11C = 5;
            entry->func_002B32A8(value);
            entry->Unknown130 = 6;
            entry->Unknown118 = 15.0f;
            value->Unknown11C = 6;
            value->Unknown130 = 6;
            value->Unknown120 = place;
            value->func_002B32A8(venue);
            entry->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
            value->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
            venue->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
            static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B15E8(0xC6B);
            if (bests.Unknown6C[3].Value <= 0) {
                func_0017CCB8(D_003D3098[line], "-");
                venue->func_002B1638("---");
            } else {
                func_0017CE70(D_003D3098[line], "%d", bests.Unknown6C[3].Value);
                venue->func_002B1638(D_00332F28[bests.Unknown6C[3].Track].Unknown04);
            }
            value->setText(D_003D3098[line++]);
            static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A90(0);
            static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A80(0.8f);
            static_cast<cFE3DWSingleLineText*>(value->Unknown110)->func_002B4A90(0);
            static_cast<cFE3DWSingleLineText*>(value->Unknown110)->func_002B4A80(0.8f);
            venue->func_002B4A90(0);
            venue->func_002B4A80(0.8f);
            menu->unknownSlot40(entry);
        }
        {
            cFE3DWTextEntry* entry = new ("f3drdrBstTXTNTRY", 0) cFE3DWTextEntry(this, menu, D_00337C58->Unknown60);
            cFE3DWTextEntry* value = new ("f3drdrBstvalues", 0) cFE3DWTextEntry(this, entry, D_00337C58->Unknown60);
            cFE3DWSingleLineText* venue = new ("f3drdrBstvenue", 0) cFE3DWSingleLineText(this, value, D_00337C58->Unknown60);
            entry->Unknown11C = 5;
            entry->func_002B32A8(value);
            entry->Unknown130 = 6;
            entry->Unknown118 = 15.0f;
            value->Unknown11C = 6;
            value->Unknown130 = 6;
            value->Unknown120 = place;
            value->func_002B32A8(venue);
            entry->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
            value->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
            venue->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
            static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B15E8(0xC6C);
            if (bests.Unknown6C[4].Value <= 0) {
                func_0017CCB8(D_003D3098[line], "-");
                venue->func_002B1638("---");
            } else {
                func_0017CE70(D_003D3098[line], "%d", bests.Unknown6C[4].Value);
                venue->func_002B1638(D_00332F28[bests.Unknown6C[4].Track].Unknown04);
            }
            value->setText(D_003D3098[line++]);
            static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A90(0);
            static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A80(0.8f);
            static_cast<cFE3DWSingleLineText*>(value->Unknown110)->func_002B4A90(0);
            static_cast<cFE3DWSingleLineText*>(value->Unknown110)->func_002B4A80(0.8f);
            venue->func_002B4A90(0);
            venue->func_002B4A80(0.8f);
            menu->unknownSlot40(entry);
        }
        {
            cFE3DWTextEntry* entry = new ("f3drdrBstTXTNTRY", 0) cFE3DWTextEntry(this, menu, D_00337C58->Unknown60);
            cFE3DWTextEntry* value = new ("f3drdrBstvalues", 0) cFE3DWTextEntry(this, entry, D_00337C58->Unknown60);
            cFE3DWSingleLineText* venue = new ("f3drdrBstvenue", 0) cFE3DWSingleLineText(this, value, D_00337C58->Unknown60);
            entry->Unknown11C = 5;
            entry->func_002B32A8(value);
            entry->Unknown130 = 6;
            entry->Unknown118 = 15.0f;
            value->Unknown11C = 6;
            value->Unknown130 = 6;
            value->Unknown120 = place;
            value->func_002B32A8(venue);
            entry->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
            value->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
            venue->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
            static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B15E8(0xDB2);
            if (bests.Unknown6C[5].Value <= 0) {
                func_0017CCB8(D_003D3098[line], "-");
                venue->func_002B1638("---");
            } else {
                func_0017CE70(D_003D3098[line], "%d", bests.Unknown6C[5].Value);
                venue->func_002B1638(D_00332F28[bests.Unknown6C[5].Track].Unknown04);
            }
            value->setText(D_003D3098[line++]);
            static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A90(0);
            static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A80(0.8f);
            static_cast<cFE3DWSingleLineText*>(value->Unknown110)->func_002B4A90(0);
            static_cast<cFE3DWSingleLineText*>(value->Unknown110)->func_002B4A80(0.8f);
            venue->func_002B4A90(0);
            venue->func_002B4A80(0.8f);
            menu->unknownSlot40(entry);
        }
        {
            cFE3DWTextEntry* entry = new ("f3drdrBstTXTNTRY", 0) cFE3DWTextEntry(this, menu, D_00337C58->Unknown60);
            cFE3DWTextEntry* value = new ("f3drdrBstvalues", 0) cFE3DWTextEntry(this, entry, D_00337C58->Unknown60);
            cFE3DWSingleLineText* venue = new ("f3drdrBstvenue", 0) cFE3DWSingleLineText(this, value, D_00337C58->Unknown60);
            entry->Unknown11C = 5;
            entry->func_002B32A8(value);
            entry->Unknown130 = 6;
            entry->Unknown118 = 15.0f;
            value->Unknown11C = 6;
            value->Unknown130 = 6;
            value->Unknown120 = place;
            value->func_002B32A8(venue);
            entry->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
            value->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
            venue->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
            static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B15E8(0xC63);
            if (bests.Unknown00[3].Value <= 0) {
                func_0017CCB8(D_003D3098[line], "-");
                venue->func_002B1638("---");
            } else {
                func_0017CE70(D_003D3098[line], "%d", bests.Unknown00[3].Value);
                venue->func_002B1638(D_00332F28[bests.Unknown00[3].Track].Unknown04);
            }
            value->setText(D_003D3098[line++]);
            static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A90(0);
            static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A80(0.8f);
            static_cast<cFE3DWSingleLineText*>(value->Unknown110)->func_002B4A90(0);
            static_cast<cFE3DWSingleLineText*>(value->Unknown110)->func_002B4A80(0.8f);
            venue->func_002B4A90(0);
            venue->func_002B4A80(0.8f);
            menu->unknownSlot40(entry);
        }
        {
            cFE3DWTextEntry* entry = new ("f3drdrBstTXTNTRY", 0) cFE3DWTextEntry(this, menu, D_00337C58->Unknown60);
            cFE3DWTextEntry* value = new ("f3drdrBstvalues", 0) cFE3DWTextEntry(this, entry, D_00337C58->Unknown60);
            cFE3DWSingleLineText* venue = new ("f3drdrBstvenue", 0) cFE3DWSingleLineText(this, value, D_00337C58->Unknown60);
            entry->Unknown11C = 5;
            entry->func_002B32A8(value);
            entry->Unknown130 = 6;
            entry->Unknown118 = 15.0f;
            value->Unknown11C = 6;
            value->Unknown130 = 6;
            value->Unknown120 = place;
            value->func_002B32A8(venue);
            entry->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
            value->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
            venue->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
            static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B15E8(0xC64);
            if (bests.Unknown20[0].Value <= 0.0f) {
                func_0017CCB8(D_003D3098[line], "-");
                venue->func_002B1638("---");
            } else {
                func_001A6BA0(static_cast<int>(bests.Unknown20[0].Value * 100.0f), D_003D3098[line]);
                venue->func_002B1638(D_00332F28[bests.Unknown20[0].Track].Unknown04);
            }
            value->setText(D_003D3098[line++]);
            static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A90(0);
            static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A80(0.8f);
            static_cast<cFE3DWSingleLineText*>(value->Unknown110)->func_002B4A90(0);
            static_cast<cFE3DWSingleLineText*>(value->Unknown110)->func_002B4A80(0.8f);
            venue->func_002B4A90(0);
            venue->func_002B4A80(0.8f);
            menu->unknownSlot40(entry);
        }
        {
            cFE3DWTextEntry* entry = new ("f3drdrBstTXTNTRY", 0) cFE3DWTextEntry(this, menu, D_00337C58->Unknown60);
            cFE3DWTextEntry* value = new ("f3drdrBstvalues", 0) cFE3DWTextEntry(this, entry, D_00337C58->Unknown60);
            cFE3DWSingleLineText* venue = new ("f3drdrBstvenue", 0) cFE3DWSingleLineText(this, value, D_00337C58->Unknown60);
            entry->Unknown11C = 5;
            entry->func_002B32A8(value);
            entry->Unknown130 = 6;
            entry->Unknown118 = 15.0f;
            value->Unknown11C = 6;
            value->Unknown130 = 6;
            value->Unknown120 = place;
            value->func_002B32A8(venue);
            entry->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
            value->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
            venue->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
            static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B15E8(0xC65);
            if (bests.Unknown20[1].Value <= 0.0f) {
                func_0017CCB8(D_003D3098[line], "-");
                venue->func_002B1638("---");
            } else {
                func_001A6BA0(static_cast<int>(bests.Unknown20[1].Value * 100.0f), D_003D3098[line]);
                venue->func_002B1638(D_00332F28[bests.Unknown20[1].Track].Unknown04);
            }
            value->setText(D_003D3098[line++]);
            static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A90(0);
            static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A80(0.8f);
            static_cast<cFE3DWSingleLineText*>(value->Unknown110)->func_002B4A90(0);
            static_cast<cFE3DWSingleLineText*>(value->Unknown110)->func_002B4A80(0.8f);
            venue->func_002B4A90(0);
            venue->func_002B4A80(0.8f);
            menu->unknownSlot40(entry);
        }
        {
            cFE3DWTextEntry* entry = new ("f3drdrBstTXTNTRY", 0) cFE3DWTextEntry(this, menu, D_00337C58->Unknown60);
            cFE3DWTextEntry* value = new ("f3drdrBstvalues", 0) cFE3DWTextEntry(this, entry, D_00337C58->Unknown60);
            cFE3DWSingleLineText* venue = new ("f3drdrBstvenue", 0) cFE3DWSingleLineText(this, value, D_00337C58->Unknown60);
            entry->Unknown11C = 5;
            entry->func_002B32A8(value);
            entry->Unknown130 = 6;
            entry->Unknown118 = 15.0f;
            value->Unknown11C = 6;
            value->Unknown130 = 6;
            value->Unknown120 = place;
            value->func_002B32A8(venue);
            entry->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
            value->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
            venue->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
            static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B15E8(0xC66);
            if (bests.Unknown20[2].Value <= 0.0f) {
                func_0017CCB8(D_003D3098[line], "-");
                venue->func_002B1638("---");
            } else {
                func_001A6BA0(static_cast<int>(bests.Unknown20[2].Value * 100.0f), D_003D3098[line]);
                venue->func_002B1638(D_00332F28[bests.Unknown20[2].Track].Unknown04);
            }
            value->setText(D_003D3098[line++]);
            static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A90(0);
            static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A80(0.8f);
            static_cast<cFE3DWSingleLineText*>(value->Unknown110)->func_002B4A90(0);
            static_cast<cFE3DWSingleLineText*>(value->Unknown110)->func_002B4A80(0.8f);
            venue->func_002B4A90(0);
            venue->func_002B4A80(0.8f);
            menu->unknownSlot40(entry);
        }
        cFE3DWTextEntry* entry = new ("f3drdrBstTXTNTRY", 0) cFE3DWTextEntry(this, menu, D_00337C58->Unknown60);
        cFE3DWSingleLineText* venue = new ("f3drdrBstfavvenue", 0) cFE3DWSingleLineText(this, entry, D_00337C58->Unknown60);
        entry->Unknown11C = 5;
        entry->func_002B32A8(venue);
        entry->Unknown118 = 15.0f;
        entry->Unknown130 = 6;
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B15E8(0xC67);
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A90(0);
        entry->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A80(0.8f);
        venue->func_002B4A90(0);
        venue->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
        venue->func_002B4A80(0.8f);
        unsigned int most = 0;
        int favourite = 13;
        for (int i = 0; i < 13; i++) {
            if (bests.Unknown38[i] > most) {
                most = bests.Unknown38[i];
                favourite = i;
            }
        }
        if (favourite != 13) {
            sprintf(D_003D33B8, "%s (%d)", D_00332F28[favourite].Unknown04, most);
            venue->func_002B1638(D_003D33B8);
        } else {
            venue->func_002B1638("---");
        }
        menu->unknownSlot40(entry);
        menu->func_0026F7B0(1);
        menu->func_002ACB20(t4Vector(390.0f, 135.0f, 0.0f, 1.0f));
        menu->func_0026F780(2);
        menu->func_0026F6F0(3.0f);
        group->func_002762E0(menu);
    }
    cFE3DWSingleLineText* title = new ("f3colmntitle", 0) cFE3DWSingleLineText(this, group, D_00337C58->Unknown60);
    title->func_002B15E8(0xC6D);
    title->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
    title->func_002B4A90(0);
    title->func_002ACB20(t4Vector(375.0f, 110.0f, 0.0f, 1.0f));
    title->func_002B4A80(0.8f);
    group->func_002762E0(title);
    title = new ("f3colmntitle", 0) cFE3DWSingleLineText(this, group, D_00337C58->Unknown60);
    title->func_002B15E8(0xC6E);
    title->unknownSlot9(tVec4F(1.0f, 0.0f, 0.0f, 0.0f));
    title->func_002B4A90(0);
    title->func_002ACB20(t4Vector(500.0f, 110.0f, 0.0f, 1.0f));
    title->func_002B4A80(0.8f);
    group->func_002762E0(title);
    group->unknownSlot3(1);
}
#endif

INCLUDE_RODATA("fe/fe3dstates_character", D_003AFAC0);

INCLUDE_ASM("fe/fe3dstates_character", func_00276460__22cFE3DStateRiderProfile);
#ifdef SKIP_ASM
void cFE3DStateRiderProfile::func_00276460()
{
    func_00274208(105.0f, 0xDA6, 0xC);
    func_002718F0(0xC);
    Unknown18 = 0;
    func_0027E918();
    static const int ids[] = { 0xE14, 0xE7C, 0xE17, 0xE86, 0xE15 };
    cFE3DMenu* menu = Unknown3C;
    for (int i = 0; i < 5; i++) {
        cFE3DWSingleLineText* item = new ("f3wsngltxt", 0)
            cFE3DWSingleLineText(this, menu, D_00337C58->Unknown5C);
        item->func_002B4A80(D_003AE520);
        item->func_002B15E8(ids[i]);
        item->ID = i;
        menu->unknownSlot40(item);
        Unknown4F0[i] = new ("f3rdrPrflGrp", 0) cFE3DWGroup(this);
        Unknown4F0[i]->func_002ACC00(4);
        func_002763F0(Unknown4F0[i]);
    }
    func_0027F600();
    func_00284F60();
    func_00282D30();
    func_00285230();
    func_00284C70();
    for (int i = 0; i < 5; i++) {
        Unknown4F0[i]->unknownSlot39();
        Unknown4F0[i]->unknownSlot4(0);
    }
    Unknown4F0[0]->unknownSlot4(1);
    Unknown38->Unknown70 = 4;
    Unknown40->Unknown70 = 8;
    Unknown44->Unknown70 = 8;
    Unknown4C->func_002AD7E8(420.0f, 40.0f, 0.0f, 0.0f);
    func_002742E8();
}
#endif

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
#ifdef SKIP_ASM
cFE3DState* cFE3DStateRiderProfile::func_002764A0()
{
    func_00271848(4);
    cFE3DStateVideo* next = new ("f3rdrRNKVideo", 0) cFE3DStateVideo;
    int rider = D_0032B390.func_00164330(*D_0032B390.func_00164318(Unknown2E));
    char path[0x100];
    sprintf(path, "data/video/rr_%s.mpc", riderRecord(rider).Prefix);
    next->func_002ABB58(path);
    return next;
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_00274DF0__22cFE3DStateRiderProfileP10cFE3DState);
#ifdef SKIP_ASM
// 97.4%, see doc/problematic_functions.md
void cFE3DStateRiderProfile::func_00274DF0(cFE3DState* other)
{
    D_00337C58->Unknown734->UnknownA4->func_00271420();
    char character = *D_0032B390.func_00164318(Unknown2E);
    if (Unknown54 == 0) {
        int file;
        switch (D_0032B390.func_00164330(character)) {
        case 0:
            file = 0x11;
            break;
        case 1:
            file = 0x14;
            break;
        case 2:
            file = 0x13;
            break;
        case 3:
            file = 0x15;
            break;
        case 4:
            file = 0x16;
            break;
        case 5:
            file = 0x17;
            break;
        case 6:
            file = 0x12;
            break;
        case 7:
            file = 0x10;
            break;
        case 8:
            file = 0x18;
            break;
        case 9:
            file = 0x19;
            break;
        case 10:
            file = 0x1A;
            break;
        case 11:
            file = 0x1B;
            break;
        }
        static_cast<cUnknown1F8C98*>(D_00337C58->Unknown728)->func_001F9C18(file, 0);
    }
    int selected = D_0032B390.func_00164840(character);
    Unknown504->unknownSlot43(selected);
    Unknown504->Unknown140->unknownSlot29(1);
    t4Vector position = Unknown504->Unknown140->Unknown80;
    t4Vector cell = Unknown504->Unknown170;
    t4Vector size;
    Unknown504->Unknown140->unknownSlot37(&size);
    Unknown508->func_002ACB20(
        t4Vector(0.0f, position.Vector.Y + (size.Vector.Y - cell.Vector.Y) * 0.5f - 2.0f, 0.0f, 1.0f));
    cFE3DState::func_00274DF0(other);
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_002759A0__22cFE3DStateRiderProfileP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateRiderProfile::func_002759A0(cFE3DWidget* widget)
{
    if (Unknown3C->Unknown140->ID == 2) {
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
#ifdef SKIP_ASM
void cFE3DStateRiderProfile::func_002758C0(cFE3DWidget* previous, cFE3DWidget* next)
{
    cFE3DState::func_002758C0(previous, next);
    for (int i = 0; i < 5; i++) {
        Unknown4F0[i]->unknownSlot4(0);
        Unknown4F0[i]->unknownSlot3(0);
    }
    if (next->ID == 2) {
        func_002718F0(0xC);
        if (Unknown504->Unknown140->ID == 0) {
            static_cast<cFE3DWidget*>(func_00271848(4))->unknownSlot31(1);
        } else {
            static_cast<cFE3DWidget*>(func_00271848(4))->unknownSlot31(0);
        }
    } else {
        func_002718F0(8);
    }
    switch (next->ID) {
    case 0:
        func_002B0F68(Unknown4C, 0xCBF);
        Unknown4EC->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        Unknown4EC->Unknown110 = 0x7C;
        Unknown4F0[0]->unknownSlot4(1);
        Unknown4F0[0]->unknownSlot3(1);
        break;
    case 2:
        func_002B0F68(Unknown4C, 0xCC1);
        Unknown4EC->unknownSlot9(tVec4F(1.0f, 0.5f, 0.5f, 0.5f));
        Unknown4EC->Unknown110 = 0x7D;
        Unknown4F0[2]->unknownSlot4(1);
        Unknown4F0[2]->unknownSlot3(1);
        break;
    case 4:
        func_002B0F68(Unknown4C, 0xCC3);
        Unknown4EC->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        Unknown4EC->Unknown110 = 0x7F;
        Unknown4F0[4]->unknownSlot4(1);
        Unknown4F0[4]->unknownSlot3(1);
        break;
    case 1:
        func_002B0F68(Unknown4C, 0xCC0);
        Unknown4EC->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        Unknown4EC->Unknown110 = 0x7D;
        Unknown4F0[1]->unknownSlot4(1);
        Unknown4F0[1]->unknownSlot3(1);
        break;
    case 3:
        func_002B0F68(Unknown4C, 0xCC2);
        Unknown4EC->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        Unknown4EC->Unknown110 = 0x7E;
        Unknown4F0[3]->unknownSlot4(1);
        Unknown4F0[3]->unknownSlot3(1);
        break;
    }
    Unknown4C->unknownSlot39();
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_00276460__18cFE3DStateHintBook);
#ifdef SKIP_ASM
void cFE3DStateHintBook::func_00276460()
{
    func_00274208(105.0f, 0xE19, 0x200A);
    static const int ids[] = { 0xE02 };
    cFE3DMenu* menu = Unknown3C;
    for (int i = 0; i < static_cast<int>(sizeof(ids) / sizeof(ids[0])); i++) {
        cFE3DWSingleLineText* item = new ("f3wsngltxt", 0)
            cFE3DWSingleLineText(this, menu, D_00337C58->Unknown5C);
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
    for (int i = 0; i < 4; i++) {
        Unknown68[i] = 0;
        Unknown78[i] = 0;
    }
    Unknown58[0] = 0x25;
    Unknown58[1] = 0x27;
    Unknown58[2] = 0x28;
    Unknown58[3] = 0x29;
}
#endif

INCLUDE_RODATA("fe/fe3dstates_character", D_003AFB58);

INCLUDE_ASM("fe/fe3dstates_character", func_00276460__21cFE3DStateCustomBoard);
#ifdef SKIP_ASM
// 93.4%, see doc/problematic_functions.md
void cFE3DStateCustomBoard::func_00276460()
{
    int player = Unknown2E;
    cFE3D* scene = D_00337C58->Unknown734;
    D_0032B390.func_00164318(player);
    cFE3DCharacter* character = scene->getCharacter(player);
    func_00274208(105.0f, 0xB5, 0x200A);
    cFE3DMenu* menu = Unknown3C;
    for (int i = 0; i < 12; i++) {
        cFE3DWSingleLineText* item = new ("f3wsngltxt", 0)
            cFE3DWSingleLineText(this, menu, D_00337C58->Unknown5C);
        item->ID = i;
        item->func_002B4A80(D_003AE520);
        menu->unknownSlot40(item);
        item->func_002B1638(riderBoard(character->func_00267E48(), i).Unknown00);
        item->unknownSlot31(character->func_00267C70(player, i));
    }
    Unknown8C = new ("f3BoardattribGrp", 0) cFE3DWGroup(this, Unknown44);
    static_cast<cFE3DWGroup*>(Unknown44)->func_002762E0(Unknown8C);
    cFE3DWGroup* group = static_cast<cFE3DWGroup*>(Unknown8C);
    for (int i = 0; i < 4; i++) {
        float y = i * 15.0f + 45.0f;
        cFE3DWTextEntry* entry = new ("f3wtxtentry", 0) cFE3DWTextEntry(this, group, D_00337C58->Unknown60);
        cFE3DProgressBar* bar = new ("f3bar", 0) cFE3DProgressBar(this, entry);
        entry->func_002B32A8(bar);
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A80(0.7f);
        entry->func_002ACB20(t4Vector(170.0f, y, 0.0f, 1.0f));
        entry->Unknown11C = 1;
        entry->Unknown130 = 2;
        entry->Unknown110->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B4A90(1);
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B15E8(Unknown58[i]);
        entry->Unknown70 = 4;
        entry->Unknown118 = 8.0f;
        bar->func_002B3818(0x1F);
        bar->func_002B3810(0x1E);
        bar->func_002B3808(0x1D);
        bar->func_002B37E8(100.0f, 1.0f);
        bar->func_002AD7E8(250.0f, 10.0f, 0.0f, 0.0f);
        bar->func_002B3970(100.0f);
        bar->func_002B3950(0.0f);
        bar->func_002B38A8(tVec4F(1.0f, 1.0f, 0.0f, 0.0f));
        entry->unknownSlot39();
        cFE3DWBufferedSingleLineText* value = new ("f3wsngltxt", 0)
            cFE3DWBufferedSingleLineText(this, group, D_00337C58->Unknown60);
        value->func_002B1638("10/100");
        value->func_002B4A80(0.7f);
        value->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        value->Unknown70 = 4;
        value->func_002B4A90(1);
        value->func_002ACB20(t4Vector(
            450.0f, y - D_00337C58->Unknown60->MaxCharHeight * value->func_002B4A88() * 0.5f, 0.0f, 1.0f));
        Unknown68[i] = bar;
        Unknown78[i] = value;
        group->func_002762E0(entry);
        group->func_002762E0(value);
    }
    func_002755E8(D_00348024);
    Unknown88 = new ("f3boadType", 0) cFE3DWSingleLineText(this, Unknown44, D_00337C58->Unknown60);
    Unknown88->func_002B4A80(D_003AE540);
    Unknown88->Unknown70 = 8;
    Unknown88->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
    Unknown88->func_002B4A90(1);
    Unknown88->func_002ACB20(t4Vector(D_003AE538, 18.0f, 0.0f, 1.0f));
    static_cast<cFE3DWGroup*>(Unknown44)->func_002762E0(Unknown88);
    func_002742E8();
    Unknown20 = 0;
    char current = character->func_00267E38();
    Unknown54 = current;
    Unknown3C->unknownSlot43(current);
    func_0028D668(Unknown3C->Unknown140);
}
#endif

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
    scene->getCharacter(player)->func_00267C20(Unknown54);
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
    scene->getCharacter(index)->func_00266190(*value);
    cFE3DState::func_00275888(widget);
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_0028D668__21cFE3DStateCustomBoardP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateCustomBoard::func_0028D668(cFE3DWidget* widget)
{
    int player = Unknown2E;
    int board = widget->ID;
    int character = *D_0032B390.func_00164318(player);
    cFE3D* scene = D_00337C58->Unknown734;
    scene->getCharacter(player)->func_00267C20(board);
    if (widget->Unknown0A8) {
        tRiderStat stats[4];
        D_0032B390.func_001646B0(character, board, stats);
        for (int i = 0; i < 4; i++) {
            Unknown68[i]->func_002B3860(stats[i].Total * 5.0f);
            Unknown68[i]->func_002B3970(stats[i].Total);
            Unknown68[i]->func_002B3950(stats[i].Unknown04);
            Unknown68[i]->func_002B37E8(stats[i].Total, 1.0f);
            Unknown68[i]->func_002B3960(static_cast<float>(stats[i].Unknown04) + static_cast<float>(stats[i].BoardBonus));
            char text[16];
            sprintf(text, "%d/%d", stats[i].Unknown04 + stats[i].BoardBonus, stats[i].Total);
            Unknown78[i]->func_002B1638(text);
        }
        Unknown8C->unknownSlot4(1);
        func_002B0FB8(Unknown4C, D_003AF5C8);
    } else {
        Unknown8C->unknownSlot4(0);
        int entry = board - 2;
        int names[] = { 0xCB4, 0xCB5, 0xCB6, 0xCB7, 0xCB8, 0xCB9, 0xCBA, 0xCBB, 0xCBC, 0xCBD };
        func_002B0F68(Unknown4C, names[entry]);
    }
    Unknown4C->unknownSlot39();
    int index = D_0032B390.func_00164330(character);
    int kind;
    switch (riderBoard(index, board).Unknown08) {
    case 0:
    default:
        kind = 0x13;
        break;
    case 1:
        kind = 0x14;
        break;
    case 2:
        kind = 0x12;
        break;
    }
    Unknown88->func_002B15E8(kind);
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_00276460__20cFE3DStateCustomBody);
#ifdef SKIP_ASM
void cFE3DStateCustomBody::func_00276460()
{
    int player = Unknown2E;
    cFE3D* scene = D_00337C58->Unknown734;
    D_0032B390.func_00164318(player);
    cFE3DCharacter* character = scene->getCharacter(player);
    func_00274208(105.0f, 0xB6, 0x200A);
    cFE3DMenu* menu = Unknown3C;
    for (int i = 0; i < 7; i++) {
        cFE3DWSingleLineText* item = new ("f3wsngltxt", 0)
            cFE3DWSingleLineText(this, menu, D_00337C58->Unknown5C);
        item->func_002B4A80(D_003AE520);
        item->ID = i;
        menu->unknownSlot40(item);
        item->func_002B1638(characterOutfit(character->func_00267E48(), i).Name);
        item->unknownSlot31(character->func_00267CC0(player, i));
    }
    func_002742E8();
    Unknown20 = 0;
    char current = character->Unknown159;
    Unknown54 = current;
    Unknown3C->unknownSlot43(current);
}
#endif

INCLUDE_ASM("fe/fe3dstates_character", func_00274DF0__20cFE3DStateCustomBodyP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateCustomBody::func_00274DF0(cFE3DState* other)
{
    int player = Unknown2E;
    cFE3D* scene = D_00337C58->Unknown734;
    D_0032B390.func_00164318(player);
    cFE3DCharacter* character = scene->getCharacter(player);
    Unknown3C->unknownSlot43(character->func_00267E30());
    func_0028DE90(Unknown3C->Unknown140);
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
    scene->getCharacter(player)->func_00267C48(Unknown54);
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
        scene->getCharacter(player)->func_00267C48(next->ID);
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
    scene->getCharacter(index)->func_00266190(*value);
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

INCLUDE_ASM("fe/fe3dstates_character", _GLOBAL_$I$__25cFE3DStateCharacterSelect);

INCLUDE_ASM("fe/fe3dstates_character", func_0028E000);

INCLUDE_ASM("fe/fe3dstates_character", func_0028E008);

INCLUDE_ASM("fe/fe3dstates_character", func_0028E010);

INCLUDE_ASM("fe/fe3dstates_character", func_0028E018);

INCLUDE_ASM("fe/fe3dstates_character", func_0028E020__13cFE3DTextIconiff);

INCLUDE_ASM("fe/fe3dstates_character", func_0028E028);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AFB78);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AFBA0);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AFE70);

INCLUDE_RODATA("fe/fe3dstates_character", D_003AFF50);

INCLUDE_RODATA("fe/fe3dstates_character", D_003B002C);

INCLUDE_RODATA("fe/fe3dstates_character", D_003B0030);

INCLUDE_RODATA("fe/fe3dstates_character", _vt$22cFE3DStateRiderProfile);

INCLUDE_RODATA("fe/fe3dstates_character", _vt$19cFE3DStateTrickBook);

INCLUDE_RODATA("fe/fe3dstates_character", _vt$25cFE3DStateCharacterAccept);

INCLUDE_RODATA("fe/fe3dstates_character", _vt$25cFE3DStateCharacterModify);

INCLUDE_RODATA("fe/fe3dstates_character", _vt$25cFE3DStateCharacterSelect);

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

INCLUDE_ASM("fe/fe3dstates_character", __tf25cFE3DStateCharacterSelect);

INCLUDE_ASM("fe/fe3dstates_character", func_0028E638);

INCLUDE_ASM("fe/fe3dstates_character", func_0028E640);

INCLUDE_ASM("fe/fe3dstates_character", func_0028E690);

INCLUDE_ASM("fe/fe3dstates_character", func_0028E6E0);

INCLUDE_ASM("fe/fe3dstates_character", func_0028E730);

INCLUDE_ASM("fe/fe3dstates_character", func_0028E790);

INCLUDE_ASM("fe/fe3dstates_character", func_0028E7F0);

INCLUDE_ASM("fe/fe3dstates_character", func_0028E8B8);

INCLUDE_ASM("fe/fe3dstates_character", func_0028E990);

INCLUDE_ASM("fe/fe3dstates_character", func_0028E9C8);

INCLUDE_ASM("fe/fe3dstates_character", func_0028E9F8);

INCLUDE_ASM("fe/fe3dstates_character", func_0028EA70);

INCLUDE_ASM("fe/fe3dstates_character", func_0028EAE8);

INCLUDE_ASM("fe/fe3dstates_character", func_0028EAF0);

INCLUDE_ASM("fe/fe3dstates_character", func_0028EB40);

INCLUDE_ASM("fe/fe3dstates_character", func_0028EB90);

INCLUDE_ASM("fe/fe3dstates_character", func_0028EB98);

INCLUDE_ASM("fe/fe3dstates_character", func_0028EBA0);

INCLUDE_ASM("fe/fe3dstates_character", func_0028EBA8);

INCLUDE_ASM("fe/fe3dstates_character", func_0028EBB0);

INCLUDE_ASM("fe/fe3dstates_character", func_0028EBB8);

INCLUDE_ASM("fe/fe3dstates_character", func_0028EBC0);

INCLUDE_ASM("fe/fe3dstates_character", func_0028EBC8);

INCLUDE_ASM("fe/fe3dstates_character", func_0028EBD0);

INCLUDE_ASM("fe/fe3dstates_character", func_0028EBD8);

INCLUDE_ASM("fe/fe3dstates_character", func_0028EBE0);

INCLUDE_ASM("fe/fe3dstates_character", func_0028EC08);

INCLUDE_ASM("fe/fe3dstates_character", func_0028EC48);

INCLUDE_ASM("fe/fe3dstates_character", func_0028ED30);

INCLUDE_ASM("fe/fe3dstates_character", func_0028ED80);

INCLUDE_ASM("fe/fe3dstates_character", func_0028EDC0);

INCLUDE_ASM("fe/fe3dstates_character", func_0028EE10);

INCLUDE_ASM("fe/fe3dstates_character", func_0028EE40);

INCLUDE_ASM("fe/fe3dstates_character", func_0028EE90);

INCLUDE_ASM("fe/fe3dstates_character", func_0028EEC0);

INCLUDE_ASM("fe/fe3dstates_character", func_0028EF10);

INCLUDE_ASM("fe/fe3dstates_character", func_0028EF40);

INCLUDE_ASM("fe/fe3dstates_character", func_0028EF90);

INCLUDE_ASM("fe/fe3dstates_character", func_0028EFC0);

INCLUDE_ASM("fe/fe3dstates_character", func_0028F010);

INCLUDE_ASM("fe/fe3dstates_character", func_0028F048);

INCLUDE_ASM("fe/fe3dstates_character", func_0028F098);

INCLUDE_ASM("fe/fe3dstates_character", func_0028F0C8);

INCLUDE_ASM("fe/fe3dstates_character", func_0028F118);

INCLUDE_ASM("fe/fe3dstates_character", func_0028F148);

INCLUDE_ASM("fe/fe3dstates_character", func_0028F198);

INCLUDE_ASM("fe/fe3dstates_character", func_0028F1D0);

INCLUDE_ASM("fe/fe3dstates_character", func_0028F220);
