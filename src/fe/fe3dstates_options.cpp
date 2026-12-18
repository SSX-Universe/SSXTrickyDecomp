// Descriptive file name (the real one isn't known).
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "fe3dstates_options.h"
#endif
#include "fe/fe3dstates_options.h"
#include "realmem.h"
#include "main/gamedata.h"

INCLUDE_ASM("fe/fe3dstates_options", __17cFE3DStateOptions);

INCLUDE_ASM("fe/fe3dstates_options", func_0029E988__17cFE3DStateOptions);
#ifdef SKIP_ASM
void cFE3DStateOptions::func_0029E988()
{
    tFE3DStateOptionsSettings* settings = &Unknown54;
    cList* items = &Unknown80[0].Unknown0->List;
    settings->Unknown18 = static_cast<cFE3DMenu*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(0))->Unknown114)->Unknown140->func_002ABEC0();
    settings->Unknown1C = static_cast<cFE3DMenu*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(1))->Unknown114)->Unknown140->func_002ABEC0();
    settings->Levels[0] = static_cast<cFE3DProgressBar*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(2))->Unknown114)->Unknown160;
    settings->Levels[1] = static_cast<cFE3DProgressBar*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(3))->Unknown114)->Unknown160;
    settings->Levels[2] = static_cast<cFE3DProgressBar*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(4))->Unknown114)->Unknown160;
    settings->Levels[3] = static_cast<cFE3DProgressBar*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(5))->Unknown114)->Unknown160;
    settings->Levels[4] = static_cast<cFE3DProgressBar*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(6))->Unknown114)->Unknown160;
    settings->Unknown14 = static_cast<cFE3DMenu*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(7))->Unknown114)->Unknown140->func_002ABEC0();
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", func_0029EA90__17cFE3DStateOptions);
#ifdef SKIP_ASM
void cFE3DStateOptions::func_0029EA90()
{
    tFE3DStateOptionsSettings* settings = &Unknown54;
    cList* items = &Unknown80[0].Unknown0->List;
    static_cast<cFE3DMenu*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(0))->Unknown114)->unknownSlot43(settings->Unknown18);
    static_cast<cFE3DMenu*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(1))->Unknown114)->unknownSlot43(settings->Unknown1C);
    static_cast<cFE3DProgressBar*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(2))->Unknown114)->func_002B3950(settings->Levels[0]);
    static_cast<cFE3DProgressBar*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(3))->Unknown114)->func_002B3950(settings->Levels[1]);
    static_cast<cFE3DProgressBar*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(4))->Unknown114)->func_002B3950(settings->Levels[2]);
    static_cast<cFE3DProgressBar*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(5))->Unknown114)->func_002B3950(settings->Levels[3]);
    static_cast<cFE3DProgressBar*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(6))->Unknown114)->func_002B3950(settings->Levels[4]);
    static_cast<cFE3DMenu*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(7))->Unknown114)->unknownSlot43(settings->Unknown14);
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", func_0029EBC0__17cFE3DStateOptions);
#ifdef SKIP_ASM
void cFE3DStateOptions::func_0029EBC0()
{
    tFE3DStateOptionsSettings* settings = &Unknown54;
    cList* items = &Unknown80[1].Unknown0->List;
    settings->Values[0] = static_cast<cFE3DMenu*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(0))->Unknown114)->Unknown140->func_002ABEC0();
    settings->Values[2] = static_cast<cFE3DMenu*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(2))->Unknown114)->Unknown140->func_002ABEC0();
    settings->Values[1] = static_cast<cFE3DMenu*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(1))->Unknown114)->Unknown140->func_002ABEC0();
    settings->Values[3] = static_cast<cFE3DMenu*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(3))->Unknown114)->Unknown140->func_002ABEC0();
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", func_0029EC70__17cFE3DStateOptions);
#ifdef SKIP_ASM
void cFE3DStateOptions::func_0029EC70()
{
    tFE3DStateOptionsSettings* settings = &Unknown54;
    cList* items = &Unknown80[1].Unknown0->List;
    static_cast<cFE3DMenu*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(0))->Unknown114)->unknownSlot43(settings->Values[0]);
    static_cast<cFE3DMenu*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(2))->Unknown114)->unknownSlot43(settings->Values[2]);
    static_cast<cFE3DMenu*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(1))->Unknown114)->unknownSlot43(settings->Values[1]);
    static_cast<cFE3DMenu*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(3))->Unknown114)->unknownSlot43(settings->Values[3]);
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", func_0029ED50__17cFE3DStateOptions);
#ifdef SKIP_ASM
void cFE3DStateOptions::func_0029ED50()
{
    tFE3DStateOptionsSettings* settings = &Unknown54;
    cList* items = &Unknown80[2].Unknown0->List;
    settings->Values[1] = static_cast<cFE3DMenu*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(0))->Unknown114)->Unknown140->func_002ABEC0();
    settings->Values[2] = static_cast<cFE3DMenu*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(1))->Unknown114)->Unknown140->func_002ABEC0();
    settings->Values[3] = static_cast<cFE3DMenu*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(2))->Unknown114)->Unknown140->func_002ABEC0();
    settings->Values[4] = static_cast<cFE3DMenu*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(3))->Unknown114)->Unknown140->func_002ABEC0();
    settings->Unknown14 = static_cast<cFE3DMenu*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(4))->Unknown114)->Unknown140->func_002ABEC0();
    settings->Levels[0] = static_cast<cFE3DProgressBar*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(5))->Unknown114)->Unknown160;
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", func_0029EE30__17cFE3DStateOptions);
#ifdef SKIP_ASM
void cFE3DStateOptions::func_0029EE30()
{
    tFE3DStateOptionsSettings* settings = &Unknown54;
    cList* items = &Unknown80[2].Unknown0->List;
    static_cast<cFE3DMenu*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(0))->Unknown114)->unknownSlot43(settings->Values[1]);
    static_cast<cFE3DMenu*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(1))->Unknown114)->unknownSlot43(settings->Values[2]);
    static_cast<cFE3DMenu*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(2))->Unknown114)->unknownSlot43(settings->Values[3]);
    static_cast<cFE3DMenu*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(3))->Unknown114)->unknownSlot43(settings->Values[4]);
    static_cast<cFE3DMenu*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(4))->Unknown114)->unknownSlot43(settings->Unknown14);
    static_cast<cFE3DProgressBar*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(5))->Unknown114)->func_002B3950(settings->Levels[0]);
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", func_0029EF50__17cFE3DStateOptions);
#ifdef SKIP_ASM
void cFE3DStateOptions::func_0029EF50()
{
    cList* items = &Unknown80[0].Unknown0->List;
    tFE3DSceneUnknownA4* object = D_00337C58->Unknown734->UnknownA4;
    static_cast<cFE3DMenu*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(0))->Unknown114)->unknownSlot43(object->unknownSlot37());
    static_cast<cFE3DMenu*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(1))->Unknown114)->unknownSlot43(object->unknownSlot39());
    static_cast<cFE3DProgressBar*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(2))->Unknown114)->func_002B3950(object->unknownSlot41());
    static_cast<cFE3DProgressBar*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(3))->Unknown114)->func_002B3950(object->unknownSlot45());
    static_cast<cFE3DProgressBar*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(4))->Unknown114)->func_002B3950(object->unknownSlot49());
    static_cast<cFE3DProgressBar*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(5))->Unknown114)->func_002B3950(object->unknownSlot43());
    static_cast<cFE3DProgressBar*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(6))->Unknown114)->func_002B3950(object->unknownSlot51());
    cFE3DMenu* menu = static_cast<cFE3DMenu*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(7))->Unknown114);
    if (object->unknownSlot53()) {
        menu->unknownSlot43(0);
    } else {
        menu->unknownSlot43(1);
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", func_0029F178__17cFE3DStateOptions);
// 99%, see doc/problematic_functions.md
#ifdef SKIP_ASM
void cFE3DStateOptions::func_0029F178()
{
    tAIUnknownTable* table = &D_0032B390;
    tAIUnknownOptions* options = &table->Options;
    cList* items = &Unknown80[0].Unknown0->List;
    tFE3DSceneUnknownA4* object = D_00337C58->Unknown734->UnknownA4;
    cFE3DMenu* menu0 = static_cast<cFE3DMenu*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(0))->Unknown114);
    switch (menu0->Unknown140->ID) {
    case 8:
        options->Unknown1668 = 0;
        object->unknownSlot38(0);
        break;
    case 9:
        options->Unknown1668 = 1;
        object->unknownSlot38(1);
        break;
    case 10:
        options->Unknown1668 = 2;
        object->unknownSlot38(2);
        break;
    case 11:
        options->Unknown1668 = 3;
        object->unknownSlot38(3);
        break;
    }
    cFE3DMenu* menu1 = static_cast<cFE3DMenu*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(1))->Unknown114);
    object->unknownSlot40(menu1->Unknown140->func_002ABEC0());
    cFE3DProgressBar* bar2 = static_cast<cFE3DProgressBar*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(2))->Unknown114);
    object->unknownSlot42(bar2->Unknown160);
    options->Unknown1650 = bar2->Unknown160;
    cFE3DProgressBar* bar3 = static_cast<cFE3DProgressBar*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(3))->Unknown114);
    object->unknownSlot46(bar3->Unknown160);
    options->Unknown1658 = bar3->Unknown160;
    cFE3DProgressBar* bar4 = static_cast<cFE3DProgressBar*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(4))->Unknown114);
    object->unknownSlot50(bar4->Unknown160);
    options->Unknown1660 = bar4->Unknown160;
    cFE3DProgressBar* bar5 = static_cast<cFE3DProgressBar*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(5))->Unknown114);
    object->unknownSlot44(bar5->Unknown160);
    options->Unknown1654 = bar5->Unknown160;
    cFE3DProgressBar* bar6 = static_cast<cFE3DProgressBar*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(6))->Unknown114);
    object->unknownSlot52(bar6->Unknown160);
    options->Unknown1664 = bar6->Unknown160;
    cFE3DMenu* menu7 = static_cast<cFE3DMenu*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(7))->Unknown114);
    if (menu7->Unknown140->ID == 0x12) {
        object->unknownSlot54(1);
        options->Unknown166C = 1;
    } else {
        object->unknownSlot54(0);
        options->Unknown166C = 0;
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", func_0029F430__17cFE3DStateOptions);
#ifdef SKIP_ASM
void cFE3DStateOptions::func_0029F430()
{
    tAIUnknownTable* table = &D_0032B390;
    tAIUnknownOptions* options = &table->Options;
    cList* items = &Unknown80[1].Unknown0->List;
    static_cast<cFE3DMenu*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(0))->Unknown114)->unknownSlot43(options->Unknown1670);
    static_cast<cFE3DMenu*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(1))->Unknown114)->unknownSlot43(options->Unknown1674);
    static_cast<cFE3DMenu*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(2))->Unknown114)->unknownSlot43(options->Unknown1684);
    static_cast<cFE3DMenu*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(3))->Unknown114)->unknownSlot43(options->Unknown1688);
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", func_0029F508__17cFE3DStateOptions);
// 97%, see doc/problematic_functions.md
#ifdef SKIP_ASM
void cFE3DStateOptions::func_0029F508()
{
    tAIUnknownTable* table = &D_0032B390;
    tAIUnknownOptions* options = &table->Options;
    cList* items = &Unknown80[1].Unknown0->List;
    if (static_cast<cFE3DMenu*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(0))->Unknown114)->Unknown140->ID == 5) {
        options->Unknown1670 = 1;
    } else {
        options->Unknown1670 = 0;
    }
    if (static_cast<cFE3DMenu*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(1))->Unknown114)->Unknown140->ID == 5) {
        options->Unknown1674 = 1;
    } else {
        options->Unknown1674 = 0;
    }
    if (static_cast<cFE3DMenu*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(2))->Unknown114)->Unknown140->ID == 7) {
        options->Unknown1684 = 1;
    } else {
        options->Unknown1684 = 0;
    }
    if (static_cast<cFE3DMenu*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(3))->Unknown114)->Unknown140->ID == 7) {
        options->Unknown1688 = 1;
    } else {
        options->Unknown1688 = 0;
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", func_0029F5F0__17cFE3DStateOptions);
// 94%, see doc/problematic_functions.md
#ifdef SKIP_ASM
void cFE3DStateOptions::func_0029F5F0()
{
    tAIUnknownTable* table = &D_0032B390;
    tAIUnknownOptions* options = &table->Options;
    cList* items = &Unknown80[2].Unknown0->List;
    static_cast<cFE3DMenu*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(0))->Unknown114)->unknownSlot43(options->Unknown1678);
    static_cast<cFE3DMenu*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(1))->Unknown114)->unknownSlot43(options->Unknown167C);
    static_cast<cFE3DMenu*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(2))->Unknown114)->unknownSlot43(options->Unknown169C == 0);
    static_cast<cFE3DMenu*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(3))->Unknown114)->unknownSlot43(options->Unknown16B4);
    static_cast<cFE3DMenu*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(4))->Unknown114)->unknownSlot43(options->Unknown16B0 - 2);
    static_cast<cFE3DProgressBar*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(5))->Unknown114)->func_002B3950(D_00337C58->func_0017B970());
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", func_0029F720);

INCLUDE_ASM("fe/fe3dstates_options", func_0029FB40__17cFE3DStateOptions);
#ifdef SKIP_ASM
void cFE3DStateOptions::func_0029FB40()
{
    func_0029EF50();
    func_0029F430();
    func_0029F5F0();
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", func_0029FB70);

INCLUDE_ASM("fe/fe3dstates_options", func_002A36E8);

INCLUDE_ASM("fe/fe3dstates_options", func_002A53D0);

INCLUDE_ASM("fe/fe3dstates_options", func_002A7FD8);

INCLUDE_ASM("fe/fe3dstates_options", func_002A8380);

INCLUDE_ASM("fe/fe3dstates_options", func_002A8520);

INCLUDE_ASM("fe/fe3dstates_options", func_002A8A30);

INCLUDE_ASM("fe/fe3dstates_options", func_002717E8__17cFE3DStateOptions);
#ifdef SKIP_ASM
// 84.6%, see doc/problematic_functions.md
void cFE3DStateOptions::func_002717E8()
{
    cFE3DState::func_002717E8();
    tFE3DStateOptionsEntry* entry = Unknown80;
    do {
        entry->Unknown4 = 0;
        entry->Unknown0 = 0;
        entry++;
    } while (entry < &Unknown80[5]);
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", func_00274DF0__17cFE3DStateOptionsP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateOptions::func_00274DF0(cFE3DState* other)
{
    if (D_00337C58->Unknown734->Unknown06 == 0) {
        cFE3DState::func_00274DF0(other);
        if (Unknown78 != -1) {
            Unknown80[Unknown78].Unknown4->unknownSlot4(1);
        }
        func_0029FB40();
        if (other->func_00276430() == 0xD) {
            func_00274BE0();
        } else {
            func_00262608(&D_00337C58->Unknown734->Unknown70);
        }
        func_002A9350(Unknown80[1].Unknown0->Unknown140);
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", func_002A9350__17cFE3DStateOptionsP9cListNode);
#ifdef SKIP_ASM
void cFE3DStateOptions::func_002A9350(cListNode* selection)
{
    cFE3DStateOptionsItem* item = 0;
    int value = selection->ID;
    cFE3DMenu* menu = Unknown80[1].Unknown0;
    if (value == 0xABCD1234) {
        return;
    }
    if (value < 8) {
        if (value >= 4) {
            value = menu->Unknown140->ID;
        }
    }
    switch (value) {
    case 0:
    case 2:
        item = static_cast<cFE3DStateOptionsItem*>(menu->List.getByID(2));
        break;
    case 1:
    case 3:
        item = static_cast<cFE3DStateOptionsItem*>(menu->List.getByID(3));
        break;
    }
    if (static_cast<cFE3DMenu*>(item->Unknown114)->Unknown140->ID == 6) {
        UnknownC0[0]->unknownSlot4(1);
        UnknownC0[1]->unknownSlot4(0);
    } else {
        UnknownC0[0]->unknownSlot4(0);
        UnknownC0[1]->unknownSlot4(1);
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", func_002A9488__17cFE3DStateOptions);
#ifdef SKIP_ASM
// 81.6%, see doc/problematic_functions.md
void cFE3DStateOptions::func_002A9488()
{
    for (int group = 0; group < 3; group++) {
        int count;
        tFE3DStateOptionsLayout* table;
        if (group == 0) {
            count = 7;
            table = D_003482C8;
        } else if (group == 1) {
            count = 9;
            table = D_00348338;
        } else if (group == 2) {
            count = 7;
            table = D_00348258;
        }
        float baseX = UnknownC0[group]->Unknown80.Vector.X;
        float baseY = UnknownC0[group]->Unknown80.Vector.Y;
        for (int i = 0; i < count; i++) {
            cFE3DWidget* node = static_cast<cFE3DWidget*>(UnknownC0[group]->List.getByIndex(i));
            node->unknownSlot39();
            tFE3DStateOptionsLayout* row = &table[i];
            node->func_002ACB20(t4Vector(baseX + row->X, baseY + row->Y, 0.0f, 1.0f));
            int flags = row->Flags;
            if (flags & 0x68) {
                t4Vector size;
                node->unknownSlot37(&size);
                if (flags & 8) {
                    node->unknownSlot13(t4Vector(-size.Vector.X, 0.0f, 0.0f, 0.0f));
                } else if (flags & 0x20) {
                    node->unknownSlot13(t4Vector(-size.Vector.X * 0.5f, 0.0f, 0.0f, 0.0f));
                }
                if (flags & 4) {
                    node->unknownSlot13(t4Vector(0.0f, -size.Vector.Y, 0.0f, 0.0f));
                } else if (flags & 0x40) {
                    node->unknownSlot13(t4Vector(0.0f, -size.Vector.Y * 0.5f, 0.0f, 0.0f));
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", func_002A9720);

INCLUDE_ASM("fe/fe3dstates_options", func_002A9848);

INCLUDE_ASM("fe/fe3dstates_options", func_002A99A0);

void func_002A9C50()
{
}

INCLUDE_ASM("fe/fe3dstates_options", func_002764A0__17cFE3DStateOptions);
#ifdef SKIP_ASM
// 89.4%, see doc/problematic_functions.md
cFE3DState* cFE3DStateOptions::func_002764A0()
{
    if (Unknown78 != 3) {
        return 0;
    }
    int second;
    int first;
    switch (Unknown80[3].Unknown0->Unknown140->ID) {
    case 0:
        first = 1;
        second = 1;
        break;
    case 1:
        first = 1;
        second = 0;
        break;
    case 2:
        first = 0;
        second = 0;
        break;
    }
    return new ("cFEStateMCOverlay", 0x10) cFEStateMCOverlay(first, second);
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", func_002A9D38);

INCLUDE_ASM("fe/fe3dstates_options", func_002763B0__17cFE3DStateOptionsPCi);
#ifdef SKIP_ASM
void cFE3DStateOptions::func_002763B0(const int* message)
{
    switch (Unknown78) {
    case 0: {
        tFE3DSceneUnknownA4* object = D_00337C58->Unknown734->UnknownA4;
        switch (message[0]) {
        case 2:
            object->unknownSlot42(getMessageFloat(message));
            object->unknownSlot9(0x12);
            break;
        case 3:
            object->unknownSlot46(getMessageFloat(message));
            object->unknownSlot9(0x13);
            break;
        case 4:
            object->unknownSlot50(getMessageFloat(message));
            object->unknownSlot9(0x15);
            break;
        case 5:
            object->unknownSlot52(getMessageFloat(message));
            object->unknownSlot9(0x16);
            break;
        case 6:
            object->unknownSlot44(getMessageFloat(message));
            break;
        }
        break;
    }
    case 2:
        if (message[0] == 5) {
            D_00337C58->func_0017B980(getMessageFloat(message));
        }
        break;
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", func_002AA1F8);

INCLUDE_ASM("fe/fe3dstates_options", func_00275888__17cFE3DStateOptionsP11cFE3DWidget);

INCLUDE_ASM("fe/fe3dstates_options", func_00274F18__17cFE3DStateOptions);
#ifdef SKIP_ASM
// 93.4%, see doc/problematic_functions.md
void cFE3DStateOptions::func_00274F18()
{
    cFE3DState::func_00274F18();
    for (int i = 0; i < 5; i++) {
        cFE3DWidget* widget = static_cast<cFE3DWidget*>(Unknown80[i].Unknown4->List.getByIndex(0));
        t4Vector size;
        widget->unknownSlot37(&size);
        widget->func_002ACB20(t4Vector((640.0f - size.Vector.X) * 0.5f, widget->Unknown80.Vector.Y, 0.0f, 1.0f));
    }
    func_002A9488();
    cFE3DMenu* menu = Unknown80[3].Unknown0;
    t3Vector low;
    t3Vector high;
    menu->unknownSlot36(&low, &high);
    menu->func_002ACB20(t4Vector((640.0f - (high.Vector.X - low.Vector.X)) * 0.5f, menu->Unknown80.Vector.Y, 0.0f, 1.0f));
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", func_002AA998__17cFE3DStateOptionsP9cListNode);
#ifdef SKIP_ASM
void cFE3DStateOptions::func_002AA998(cListNode* widget)
{
    int id = widget->ID;
    if (id == 0xABCD1234) {
        func_002B0F68(Unknown4C, 0xDCE);
        Unknown4C->unknownSlot39();
    } else {
        switch (Unknown78) {
        case -1:
            func_002B0F68(Unknown4C, D_003481D0[id]);
            break;
        case 0:
            func_002B0F68(Unknown4C, D_003481E8[id]);
            break;
        case 1:
            func_002B0F68(Unknown4C, D_00348238[id]);
            break;
        case 2:
            func_002B0F68(Unknown4C, D_003483F8[id]);
            break;
        case 3:
            func_002B0F68(Unknown4C, D_00348450[id]);
            break;
        case 4:
            func_002B0FB8(Unknown4C, D_003B42C8);
            break;
        }
        Unknown4C->unknownSlot39();
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", func_002AAAB0);

INCLUDE_ASM("fe/fe3dstates_options", _$_17cFE3DStateOptions);

INCLUDE_ASM("fe/fe3dstates_options", __tf17cFE3DStateOptions);

INCLUDE_ASM("fe/fe3dstates_options", func_002AABC0);

INCLUDE_ASM("fe/fe3dstates_options", func_002AABC8);

INCLUDE_ASM("fe/fe3dstates_options", func_002AABD0);

INCLUDE_ASM("fe/fe3dstates_options", func_002AABE8);

INCLUDE_ASM("fe/fe3dstates_options", func_002AAC38);

INCLUDE_ASM("fe/fe3dstates_options", func_002AAC40);

INCLUDE_ASM("fe/fe3dstates_options", func_002AAC90);

INCLUDE_ASM("fe/fe3dstates_options", func_002AACE0);

INCLUDE_ASM("fe/fe3dstates_options", func_002AAD30);

INCLUDE_ASM("fe/fe3dstates_options", func_002AAD90);

INCLUDE_ASM("fe/fe3dstates_options", func_002AADF0);

INCLUDE_ASM("fe/fe3dstates_options", func_002AAEB8);

INCLUDE_ASM("fe/fe3dstates_options", func_002AAF90);

INCLUDE_ASM("fe/fe3dstates_options", func_002AAFC8);

INCLUDE_ASM("fe/fe3dstates_options", func_002AAFF8);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB070);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB0E8);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB0F0);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB140);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB190);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB198);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB1A0);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB1A8);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB1B0);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB1B8);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB1C0);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB1C8);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB1D0);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB1D8);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB1E0);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB208);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB248);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB330);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB380);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB3C0);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB410);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB440);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB490);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB4C0);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB510);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB540);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB590);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB5C0);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB610);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB648);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB698);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB6C8);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB718);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB748);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB798);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB7D0);

INCLUDE_ASM("fe/fe3dstates_options", func_002AB820);
