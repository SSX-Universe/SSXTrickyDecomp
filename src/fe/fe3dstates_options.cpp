// Descriptive file name (the real one isn't known).
#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#endif
#ifdef SKIP_ASM
#pragma implementation "fe3dstates_options.h"
#endif
#include "fe/fe3dstates_options.h"
#include "fe/fe3dtextentry.h"
#include "realmem.h"
#include "_Unknown/tu_00268940.h"
#include "_Unknown/tu_002B51D8.h"
#include "_Unknown/tu_001F8C98.h"
#include "render/ps2graphicsman.h"
#include "main/gamedata.h"
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "ui/overlaydefaults.h"
#endif

#ifdef SKIP_ASM
// Descriptive name: fills a list with its two choices.
inline void addListChoices(cFE3DState* state, cFE3DWList* list, int firstId, int firstTextId, int secondId, int secondTextId)
{
    cFE3DWSingleLineText* text = new ("f3wsngltxt", 0) cFE3DWSingleLineText(state, list, D_00337C58->Unknown60);
    text->ID = firstId;
    text->func_002B15E8(firstTextId);
    list->unknownSlot40(text);
    text = new ("f3wsngltxt", 0) cFE3DWSingleLineText(state, list, D_00337C58->Unknown60);
    text->ID = secondId;
    text->func_002B15E8(secondTextId);
    list->unknownSlot40(text);
    list->unknownSlot39();
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", __17cFE3DStateOptions);
#ifdef SKIP_ASM
cFE3DStateOptions::cFE3DStateOptions()
    : Unknown78(-1)
{
    Unknown18 = 0;
    for (int i = 0; i < 5; i++) {
        Unknown7C[i].Unknown4 = 0;
        Unknown7C[i].Unknown8 = 0;
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", func_0029E988__17cFE3DStateOptions);
#ifdef SKIP_ASM
void cFE3DStateOptions::func_0029E988()
{
    tFE3DStateOptionsSettings* settings = &Unknown54;
    cList* items = &Unknown7C[0].Unknown4->List;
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
    cList* items = &Unknown7C[0].Unknown4->List;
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
    cList* items = &Unknown7C[1].Unknown4->List;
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
    cList* items = &Unknown7C[1].Unknown4->List;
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
    cList* items = &Unknown7C[2].Unknown4->List;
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
// 96.4%, see doc/problematic_functions.md
void cFE3DStateOptions::func_0029EE30()
{
    tFE3DStateOptionsSettings* settings = &Unknown54;
    cList* items = &Unknown7C[2].Unknown4->List;
    static_cast<cFE3DMenu*>(getItem(items, 0))->unknownSlot43(settings->Values[1]);
    static_cast<cFE3DMenu*>(getItem(items, 1))->unknownSlot43(settings->Values[2]);
    static_cast<cFE3DMenu*>(getItem(items, 2))->unknownSlot43(settings->Values[3]);
    static_cast<cFE3DMenu*>(getItem(items, 3))->unknownSlot43(settings->Values[4]);
    static_cast<cFE3DMenu*>(getItem(items, 4))->unknownSlot43(settings->Unknown14);
    static_cast<cFE3DProgressBar*>(getItem(items, 5))->func_002B3950(settings->Levels[0]);
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", func_0029EF50__17cFE3DStateOptions);
#ifdef SKIP_ASM
void cFE3DStateOptions::func_0029EF50()
{
    cList* items = &Unknown7C[0].Unknown4->List;
    cFE3DSoundBase* object = D_00337C58->Unknown734->UnknownA4;
    static_cast<cFE3DMenu*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(0))->Unknown114)->unknownSlot43(object->func_00271398());
    static_cast<cFE3DMenu*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(1))->Unknown114)->unknownSlot43(object->func_00271388());
    static_cast<cFE3DProgressBar*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(2))->Unknown114)->func_002B3950(object->func_00271370());
    static_cast<cFE3DProgressBar*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(3))->Unknown114)->func_002B3950(object->func_00271340());
    static_cast<cFE3DProgressBar*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(4))->Unknown114)->func_002B3950(object->func_00271310());
    static_cast<cFE3DProgressBar*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(5))->Unknown114)->func_002B3950(object->func_00271358());
    static_cast<cFE3DProgressBar*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(6))->Unknown114)->func_002B3950(object->func_002712F8());
    cFE3DMenu* menu = static_cast<cFE3DMenu*>(static_cast<cFE3DStateOptionsItem*>(items->getByID(7))->Unknown114);
    if (object->func_002712E8()) {
        menu->unknownSlot43(0);
    } else {
        menu->unknownSlot43(1);
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", func_0029F178__17cFE3DStateOptions);
#ifdef SKIP_ASM
void cFE3DStateOptions::func_0029F178()
{
    tAIUnknownOptions* options = D_0032B390.getOptions();
    cList* items = &Unknown7C[0].Unknown4->List;
    cFE3DSoundBase* object = D_00337C58->Unknown734->UnknownA4;
    cFE3DMenu* menu = static_cast<cFE3DMenu*>(getItem(items, 0));
    switch (menu->Unknown140->ID) {
    case 8:
        options->Unknown1668 = 0;
        object->func_00271390(0);
        break;
    case 9:
        options->Unknown1668 = 1;
        object->func_00271390(1);
        break;
    case 10:
        options->Unknown1668 = 2;
        object->func_00271390(2);
        break;
    case 11:
        options->Unknown1668 = 3;
        object->func_00271390(3);
        break;
    }
    menu = static_cast<cFE3DMenu*>(getItem(items, 1));
    object->func_00271380(menu->Unknown140->func_002ABEC0());
    cFE3DProgressBar* bar = static_cast<cFE3DProgressBar*>(getItem(items, 2));
    object->func_00271368(bar->Unknown160);
    options->Unknown1650 = bar->Unknown160;
    bar = static_cast<cFE3DProgressBar*>(getItem(items, 3));
    object->func_00271338(bar->Unknown160);
    options->Unknown1658 = bar->Unknown160;
    bar = static_cast<cFE3DProgressBar*>(getItem(items, 4));
    object->func_00271308(bar->Unknown160);
    options->Unknown1660 = bar->Unknown160;
    bar = static_cast<cFE3DProgressBar*>(getItem(items, 5));
    object->func_00271350(bar->Unknown160);
    options->Unknown1654 = bar->Unknown160;
    bar = static_cast<cFE3DProgressBar*>(getItem(items, 6));
    object->func_002712F0(bar->Unknown160);
    options->Unknown1664 = bar->Unknown160;
    menu = static_cast<cFE3DMenu*>(getItem(items, 7));
    if (menu->Unknown140->ID == 0x12) {
        object->func_002712E0(1);
        options->Unknown166C = 1;
    } else {
        object->func_002712E0(0);
        options->Unknown166C = 0;
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", func_0029F430__17cFE3DStateOptions);
#ifdef SKIP_ASM
void cFE3DStateOptions::func_0029F430()
{
    tAIUnknownOptions* options = D_0032B390.getOptions();
    cList* items = &Unknown7C[1].Unknown4->List;
    static_cast<cFE3DMenu*>(getItem(items, 0))->unknownSlot43(options->Unknown1670);
    static_cast<cFE3DMenu*>(getItem(items, 1))->unknownSlot43(options->Unknown1674);
    static_cast<cFE3DMenu*>(getItem(items, 2))->unknownSlot43(options->Unknown1684[0]);
    static_cast<cFE3DMenu*>(getItem(items, 3))->unknownSlot43(options->Unknown1684[1]);
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", func_0029F508__17cFE3DStateOptions);
#ifdef SKIP_ASM
void cFE3DStateOptions::func_0029F508()
{
    tAIUnknownOptions* options = D_0032B390.getOptions();
    cList* items = &Unknown7C[1].Unknown4->List;
    cFE3DMenu* menu;
    menu = static_cast<cFE3DMenu*>(getItem(items, 0));
    if (menu->Unknown140->ID == 5) {
        options->Unknown1670 = 1;
    } else {
        options->Unknown1670 = 0;
    }
    menu = static_cast<cFE3DMenu*>(getItem(items, 1));
    if (menu->Unknown140->ID == 5) {
        options->Unknown1674 = 1;
    } else {
        options->Unknown1674 = 0;
    }
    menu = static_cast<cFE3DMenu*>(getItem(items, 2));
    if (menu->Unknown140->ID == 7) {
        options->Unknown1684[0] = 1;
    } else {
        options->Unknown1684[0] = 0;
    }
    menu = static_cast<cFE3DMenu*>(getItem(items, 3));
    if (menu->Unknown140->ID == 7) {
        options->Unknown1684[1] = 1;
    } else {
        options->Unknown1684[1] = 0;
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", func_0029F5F0__17cFE3DStateOptions);
#ifdef SKIP_ASM
// 94.4%, see doc/problematic_functions.md
void cFE3DStateOptions::func_0029F5F0()
{
    tAIUnknownOptions* options = D_0032B390.getOptions();
    cList* items = &Unknown7C[2].Unknown4->List;
    static_cast<cFE3DMenu*>(getItem(items, 0))->unknownSlot43(options->Unknown1678);
    static_cast<cFE3DMenu*>(getItem(items, 1))->unknownSlot43(options->Unknown167C);
    static_cast<cFE3DMenu*>(getItem(items, 2))->unknownSlot43(options->Unknown169C == 0);
    static_cast<cFE3DMenu*>(getItem(items, 3))->unknownSlot43(options->Unknown16B4);
    static_cast<cFE3DMenu*>(getItem(items, 4))->unknownSlot43(options->Unknown16B0 - 2);
    static_cast<cFE3DProgressBar*>(getItem(items, 5))->func_002B3950(D_00337C58->func_0017B970());
}
#endif

INCLUDE_RODATA("fe/fe3dstates_options", D_003B3F70);

INCLUDE_RODATA("fe/fe3dstates_options", D_003B3F80);

INCLUDE_ASM("fe/fe3dstates_options", func_0029F720__17cFE3DStateOptions);
#ifdef SKIP_ASM
void cFE3DStateOptions::func_0029F720()
{
    tAIUnknownOptions* options = D_0032B390.getOptions();
    cList* items = &Unknown7C[2].Unknown4->List;
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    cFE3DMenu* menu;
    menu = static_cast<cFE3DMenu*>(getItem(items, 0));
    if (menu->Unknown140->ID == 8) {
        options->Unknown1678 = 1;
    } else {
        options->Unknown1678 = 0;
    }
    menu = static_cast<cFE3DMenu*>(getItem(items, 1));
    switch (menu->Unknown140->ID) {
    case 9:
        options->Unknown167C = 0;
        setDisplayFormat(&D_0032B390, 0);
        options->Unknown1680 = 0;
        graphics->SetTVDisplayFormat(GM_FULLSCREEN);
        graphics->SetViewportWindow(0.0f, 0.0f, graphics->GetScreenWidth(), graphics->GetScreenHeight());
        break;
    case 10:
        options->Unknown167C = 1;
        setDisplayFormat(&D_0032B390, 1);
        options->Unknown1680 = 0;
        graphics->SetTVDisplayFormat(GM_WIDESCREEN);
        graphics->SetViewportWindow(0.0f, 0.0f, graphics->GetScreenWidth(), graphics->GetScreenHeight());
        break;
    case 11:
        options->Unknown167C = 1;
        setDisplayFormat(&D_0032B390, 2);
        options->Unknown1680 = 0;
        graphics->SetTVDisplayFormat(GM_ANIMORPHIC);
        graphics->SetViewportWindow(0.0f, 0.0f, graphics->GetScreenWidth(), graphics->GetScreenHeight());
        break;
    }
    menu = static_cast<cFE3DMenu*>(getItem(items, 2));
    if (menu->Unknown140->ID == 0xC) {
        options->Unknown169C = 1;
    } else {
        options->Unknown169C = 0;
    }
    menu = static_cast<cFE3DMenu*>(getItem(items, 3));
    if (menu->Unknown140->ID == 0xF) {
        options->Unknown16B4 = 1;
    } else {
        options->Unknown16B4 = 0;
    }
    menu = static_cast<cFE3DMenu*>(getItem(items, 4));
    switch (menu->Unknown140->ID) {
    case 16:
        options->Unknown16B0 = 2;
        break;
    case 17:
        options->Unknown16B0 = 3;
        break;
    case 18:
        options->Unknown16B0 = 4;
        break;
    case 19:
        options->Unknown16B0 = 5;
        break;
    case 20:
        options->Unknown16B0 = 6;
        break;
    }
    D_00337C58->func_0017B980(static_cast<cFE3DProgressBar*>(getItem(items, 5))->Unknown160);
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", func_0029FB40__17cFE3DStateOptions);
#ifdef SKIP_ASM
void cFE3DStateOptions::func_0029FB40()
{
    func_0029EF50();
    func_0029F430();
    func_0029F5F0();
}
#endif

INCLUDE_RODATA("fe/fe3dstates_options", D_003B3FD8);

INCLUDE_ASM("fe/fe3dstates_options", func_0029FB70__17cFE3DStateOptions);
#ifdef SKIP_ASM
void cFE3DStateOptions::func_0029FB70()
{
    cFE3DMenu* menu = Unknown7C[0].Unknown4;
    {
        cFE3DWTextEntry* entry = new ("f3wtxtentry", 0) cFE3DWTextEntry(this, menu, D_00337C58->Unknown60);
        cFE3DWList* item = new ("f3wlstSpeaker", 0) cFE3DWList(this, menu, 2, 0, 0, 1);
        setSideItemKeys(item);
        entry->Unknown11C = 5;
        entry->unknownSlot33(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        entry->unknownSlot32(tVec4F(1.0f, 0.953f, 0.729f, 0.106f));
        entry->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B15E8(0xE2);
        entry->ID = 0;
        entry->func_002B32A8(item);
        item->ID = 0;
        menu->unknownSlot40(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3wtxtentry", 0) cFE3DWTextEntry(this, menu, D_00337C58->Unknown60);
        cFE3DWList* item = new ("f3wlstPreset", 0) cFE3DWList(this, menu, 2, 0, 0, 1);
        setSideItemKeys(item);
        entry->Unknown11C = 5;
        entry->unknownSlot33(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        entry->unknownSlot32(tVec4F(1.0f, 0.953f, 0.729f, 0.106f));
        entry->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B15E8(0xD9);
        entry->ID = 1;
        entry->func_002B32A8(item);
        item->ID = 1;
        menu->unknownSlot40(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3wtxtentry", 0) cFE3DWTextEntry(this, menu, D_00337C58->Unknown60);
        cFE3DProgressBar* item = new ("f3pbarMaster", 0) cFE3DProgressBar(this, menu);
        setSideItemKeys(item);
        entry->Unknown11C = 5;
        entry->unknownSlot33(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        entry->unknownSlot32(tVec4F(1.0f, 0.953f, 0.729f, 0.106f));
        entry->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B15E8(0xC8);
        entry->ID = 2;
        entry->func_002B32A8(item);
        item->ID = 2;
        menu->unknownSlot40(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3wtxtentry", 0) cFE3DWTextEntry(this, menu, D_00337C58->Unknown60);
        cFE3DProgressBar* item = new ("f3pbarMCSpeech", 0) cFE3DProgressBar(this, menu);
        setSideItemKeys(item);
        entry->Unknown11C = 5;
        entry->unknownSlot33(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        entry->unknownSlot32(tVec4F(1.0f, 0.953f, 0.729f, 0.106f));
        entry->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B15E8(0xCA);
        entry->ID = 3;
        entry->func_002B32A8(item);
        item->ID = 3;
        menu->unknownSlot40(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3wtxtentry", 0) cFE3DWTextEntry(this, menu, D_00337C58->Unknown60);
        cFE3DProgressBar* item = new ("f3pbarCharSpeech", 0) cFE3DProgressBar(this, menu);
        setSideItemKeys(item);
        entry->Unknown11C = 5;
        entry->unknownSlot33(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        entry->unknownSlot32(tVec4F(1.0f, 0.953f, 0.729f, 0.106f));
        entry->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B15E8(0x82);
        entry->ID = 4;
        entry->func_002B32A8(item);
        item->ID = 4;
        menu->unknownSlot40(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3wtxtentry", 0) cFE3DWTextEntry(this, menu, D_00337C58->Unknown60);
        cFE3DProgressBar* item = new ("f3pbarMusic", 0) cFE3DProgressBar(this, menu);
        setSideItemKeys(item);
        entry->Unknown11C = 5;
        entry->unknownSlot33(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        entry->unknownSlot32(tVec4F(1.0f, 0.953f, 0.729f, 0.106f));
        entry->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B15E8(0xCF);
        entry->ID = 5;
        entry->func_002B32A8(item);
        item->ID = 5;
        menu->unknownSlot40(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3wtxtentry", 0) cFE3DWTextEntry(this, menu, D_00337C58->Unknown60);
        cFE3DProgressBar* item = new ("f3pbarSFX", 0) cFE3DProgressBar(this, menu);
        setSideItemKeys(item);
        entry->Unknown11C = 5;
        entry->unknownSlot33(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        entry->unknownSlot32(tVec4F(1.0f, 0.953f, 0.729f, 0.106f));
        entry->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B15E8(0xDF);
        entry->ID = 6;
        entry->func_002B32A8(item);
        item->ID = 6;
        menu->unknownSlot40(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3wtxtentry", 0) cFE3DWTextEntry(this, menu, D_00337C58->Unknown60);
        cFE3DWList* item = new ("f3wlstArcadeSFX", 0) cFE3DWList(this, menu, 2, 0, 0, 1);
        setSideItemKeys(item);
        entry->Unknown11C = 5;
        entry->unknownSlot33(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        entry->unknownSlot32(tVec4F(1.0f, 0.953f, 0.729f, 0.106f));
        entry->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B15E8(0x7B);
        entry->ID = 7;
        entry->func_002B32A8(item);
        item->ID = 7;
        menu->unknownSlot40(entry);
    }
    cFE3DWTextEntry* done = new ("f3optdone", 0) cFE3DWTextEntry(this, menu, D_00337C58->Unknown60);
    static_cast<cFE3DWSingleLineText*>(done->Unknown110)->func_002B15E8(0xDCD);
    done->unknownSlot33(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
    done->unknownSlot32(tVec4F(1.0f, 0.953f, 0.729f, 0.106f));
    done->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
    done->Unknown11C = 5;
    done->ID = 0xABCD1234;
    menu->unknownSlot40(done);
    cFE3DWList* list;
    cFE3DWSingleLineText* text;
    list = static_cast<cFE3DWList*>(getItem(&menu->List, 0));
    list->Unknown154 = 2;
    text = new ("f3wsngltxt", 0) cFE3DWSingleLineText(this, list, D_00337C58->Unknown60);
    text->ID = 8;
    text->func_002B15E8(0xCE);
    list->unknownSlot40(text);
    text = new ("f3wsngltxt", 0) cFE3DWSingleLineText(this, list, D_00337C58->Unknown60);
    text->ID = 9;
    text->func_002B15E8(0xE4);
    list->unknownSlot40(text);
    text = new ("f3wsngltxt", 0) cFE3DWSingleLineText(this, list, D_00337C58->Unknown60);
    text->ID = 10;
    text->func_002B15E8(0xE5);
    list->unknownSlot40(text);
    text = new ("f3wsngltxt", 0) cFE3DWSingleLineText(this, list, D_00337C58->Unknown60);
    text->ID = 11;
    text->func_002B15E8(0xB8);
    list->unknownSlot40(text);
    list = static_cast<cFE3DWList*>(getItem(&menu->List, 1));
    list->Unknown154 = 2;
    text = new ("f3wsngltxt", 0) cFE3DWSingleLineText(this, list, D_00337C58->Unknown60);
    text->ID = 12;
    text->func_002B15E8(0xE6);
    list->unknownSlot40(text);
    text = new ("f3wsngltxt", 0) cFE3DWSingleLineText(this, list, D_00337C58->Unknown60);
    text->ID = 13;
    text->func_002B15E8(0xD4);
    list->unknownSlot40(text);
    text = new ("f3wsngltxt", 0) cFE3DWSingleLineText(this, list, D_00337C58->Unknown60);
    text->ID = 14;
    text->func_002B15E8(0xD1);
    list->unknownSlot40(text);
    text = new ("f3wsngltxt", 0) cFE3DWSingleLineText(this, list, D_00337C58->Unknown60);
    text->ID = 15;
    text->func_002B15E8(0xE0);
    list->unknownSlot40(text);
    text = new ("f3wsngltxt", 0) cFE3DWSingleLineText(this, list, D_00337C58->Unknown60);
    text->ID = 16;
    text->func_002B15E8(0xD0);
    list->unknownSlot40(text);
    text = new ("f3wsngltxt", 0) cFE3DWSingleLineText(this, list, D_00337C58->Unknown60);
    text->ID = 17;
    text->func_002B15E8(0xD3);
    list->unknownSlot40(text);
    list = static_cast<cFE3DWList*>(getItem(&menu->List, 7));
    list->Unknown154 = 2;
    text = new ("f3wsngltxt", 0) cFE3DWSingleLineText(this, list, D_00337C58->Unknown60);
    text->ID = 18;
    text->func_002B15E8(0xD7);
    list->unknownSlot40(text);
    text = new ("f3wsngltxt", 0) cFE3DWSingleLineText(this, list, D_00337C58->Unknown60);
    text->ID = 19;
    text->func_002B15E8(0xD5);
    list->unknownSlot40(text);
    for (int i = 2; i < 7; i++) {
        cFE3DWidget* item = getItem(&menu->List, i);
        if (item->unknownSlot23()) {
            cFE3DProgressBar* bar = static_cast<cFE3DProgressBar*>(item);
            bar->Unknown150 = 1.0f;
            bar->Unknown164 = 1.0f / 11.0f;
            bar->unknownSlot30(0);
            bar->unknownSlot4(1);
            bar->func_002AD7E8(150.0f, 15.0f, 0.0f, 0.0f);
        }
    }
    func_0029EF50();
    menu->unknownSlot39();
}
#endif

INCLUDE_RODATA("fe/fe3dstates_options", D_003B4070);

INCLUDE_RODATA("fe/fe3dstates_options", D_003B4080);

INCLUDE_ASM("fe/fe3dstates_options", func_002A36E8__17cFE3DStateOptions);
#ifdef SKIP_ASM
void cFE3DStateOptions::func_002A36E8()
{
    cFE3DWGroup* page = Unknown7C[1].Unknown8;
    cFE3DMenu* menu = Unknown7C[1].Unknown4;
    if (!D_00348460) {
        D_003D35A8 = (640.0f - func_002759C8(0x3D)->ScaleX * 0.8f) * 0.5f;
        D_00348460 = 1;
    }
    for (int i = 0; i < 3; i++) {
        cFE3DIcon* icon = new ("f3CtrlIcon", 0) cFE3DIcon(this, 0);
        int picture = D_003483C8[i].Unknown0C;
        float width = func_002759C8(picture)->ScaleX * 0.8f;
        float height = func_002759C8(picture)->ScaleY * 0.8f;
        icon->Unknown110 = picture;
        icon->func_002AD7E8(width, height, 0.0f, 0.0f);
        icon->func_002ACB70(D_003D35A8 + D_003483C8[i].X, D_0034845C + D_003483C8[i].Y, 0.0f, 1.0f);
        page->func_002762E0(icon);
    }
    for (int group = 0; group < 3; group++) {
        tFE3DStateOptionsLayout* table;
        int count;
        // Retail tests for the second group twice and sets the same values both times.
        if (group == 1) {
            table = D_00348338;
            count = 9;
        }
        if (group == 0) {
            table = D_003482C8;
            count = 7;
        } else if (group == 1) {
            table = D_00348338;
            count = 9;
        } else if (group == 2) {
            table = D_00348258;
            count = 7;
        }
        UnknownC0[group] = new ("f3ctrlcfggrp", 0) cFE3DWGroup(this, page);
        for (int i = 0; i < count; i++) {
            cFE3DWSingleLineText* text = new ("f3ctrlcfgtxt", 0)
                cFE3DWSingleLineText(this, UnknownC0[group], D_00337C58->Unknown60);
            text->Unknown70 = 0;
            text->func_002B15E8(table[i].Unknown0C);
            text->func_002ACB70(table[i].X, table[i].Y, 0.0f, 1.0f);
            text->func_002B4A80(0.8f);
            UnknownC0[group]->func_002762E0(text);
        }
        UnknownC0[group]->unknownSlot4(0);
        UnknownC0[group]->func_002ACB70(D_003D35A8, D_0034845C, 0.0f, 1.0f);
        page->func_002762E0(UnknownC0[group]);
    }
    UnknownC0[2]->unknownSlot4(1);
    func_002A9488();
    {
        cFE3DWTextEntry* entry = new ("f3wtxtentry", 0) cFE3DWTextEntry(this, menu, D_00337C58->Unknown60);
        cFE3DWList* list = new ("f3wlst", 0) cFE3DWList(this, menu, 2, 0, 0, 1);
        list->func_0026F9B0(4, -1);
        list->func_0026F9B0(5, -1);
        list->func_0026F9B0(2, -1);
        list->Unknown154 = 2;
        entry->Unknown11C = 5;
        entry->unknownSlot33(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        entry->unknownSlot32(tVec4F(1.0f, 0.953f, 0.729f, 0.106f));
        entry->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B15E8(0xEB);
        entry->ID = 0;
        entry->func_002B32A8(list);
        list->ID = 0;
        menu->unknownSlot40(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3wtxtentry", 0) cFE3DWTextEntry(this, menu, D_00337C58->Unknown60);
        cFE3DWList* list = new ("f3wlst", 0) cFE3DWList(this, menu, 2, 0, 0, 1);
        list->func_0026F9B0(4, -1);
        list->func_0026F9B0(5, -1);
        list->func_0026F9B0(2, -1);
        list->Unknown154 = 2;
        entry->Unknown11C = 5;
        entry->unknownSlot33(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        entry->unknownSlot32(tVec4F(1.0f, 0.953f, 0.729f, 0.106f));
        entry->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B15E8(0xEC);
        entry->ID = 1;
        entry->func_002B32A8(list);
        list->ID = 1;
        menu->unknownSlot40(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3wtxtentry", 0) cFE3DWTextEntry(this, menu, D_00337C58->Unknown60);
        cFE3DWList* list = new ("f3wlst", 0) cFE3DWList(this, menu, 2, 0, 0, 1);
        list->func_0026F9B0(4, -1);
        list->func_0026F9B0(5, -1);
        list->func_0026F9B0(2, -1);
        list->Unknown154 = 2;
        entry->Unknown11C = 5;
        entry->unknownSlot33(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        entry->unknownSlot32(tVec4F(1.0f, 0.953f, 0.729f, 0.106f));
        entry->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B15E8(0xB2);
        entry->ID = 2;
        entry->func_002B32A8(list);
        list->ID = 2;
        menu->unknownSlot40(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3wtxtentry", 0) cFE3DWTextEntry(this, menu, D_00337C58->Unknown60);
        cFE3DWList* list = new ("f3wlst", 0) cFE3DWList(this, menu, 2, 0, 0, 1);
        list->func_0026F9B0(4, -1);
        list->func_0026F9B0(5, -1);
        list->func_0026F9B0(2, -1);
        list->Unknown154 = 2;
        entry->Unknown11C = 5;
        entry->unknownSlot33(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        entry->unknownSlot32(tVec4F(1.0f, 0.953f, 0.729f, 0.106f));
        entry->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B15E8(0xB3);
        entry->ID = 3;
        entry->func_002B32A8(list);
        list->ID = 3;
        menu->unknownSlot40(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3optdone", 0) cFE3DWTextEntry(this, menu, D_00337C58->Unknown60);
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B15E8(0xDCD);
        entry->unknownSlot33(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        entry->unknownSlot32(tVec4F(1.0f, 0.953f, 0.729f, 0.106f));
        entry->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        entry->Unknown11C = 5;
        entry->ID = 0xABCD1234;
        menu->unknownSlot40(entry);
    }
    for (int i = 0; i < 2; i++) {
        cFE3DWList* list = static_cast<cFE3DWList*>(getItem(&menu->List, i));
        addListChoices(this, list, 4, 0xD5, 5, 0xD7);
    }
    for (int i = 0; i < 2; i++) {
        cFE3DWList* list = static_cast<cFE3DWList*>(getItem(&menu->List, i + 2));
        addListChoices(this, list, 6, 0xB7, 7, 0xDA);
    }
    menu->unknownSlot39();
}
#endif

INCLUDE_RODATA("fe/fe3dstates_options", D_003B40C0);

INCLUDE_ASM("fe/fe3dstates_options", func_002A53D0__17cFE3DStateOptions);
#ifdef SKIP_ASM
void cFE3DStateOptions::func_002A53D0()
{
    cFE3DMenu* menu = Unknown7C[2].Unknown4;
    {
        cFE3DWTextEntry* entry = new ("f3wtxtentry", 0) cFE3DWTextEntry(this, menu, D_00337C58->Unknown60);
        cFE3DWList* item = new ("f3wlst", 0) cFE3DWList(this, menu, 2, 0, 0, 1);
        setItemKeys(item);
        entry->Unknown11C = 5;
        entry->unknownSlot33(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        entry->unknownSlot32(tVec4F(1.0f, 0.953f, 0.729f, 0.106f));
        entry->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B15E8(0xE3);
        entry->ID = 0;
        entry->func_002B32A8(item);
        item->ID = 0;
        menu->unknownSlot40(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3wtxtentry", 0) cFE3DWTextEntry(this, menu, D_00337C58->Unknown60);
        cFE3DWList* item = new ("f3wlst", 0) cFE3DWList(this, menu, 2, 0, 0, 1);
        setItemKeys(item);
        entry->Unknown11C = 5;
        entry->unknownSlot33(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        entry->unknownSlot32(tVec4F(1.0f, 0.953f, 0.729f, 0.106f));
        entry->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B15E8(0xED);
        entry->ID = 1;
        entry->func_002B32A8(item);
        item->ID = 1;
        menu->unknownSlot40(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3wtxtentry", 0) cFE3DWTextEntry(this, menu, D_00337C58->Unknown60);
        cFE3DWList* item = new ("f3wlst", 0) cFE3DWList(this, menu, 2, 0, 0, 1);
        setItemKeys(item);
        entry->Unknown11C = 5;
        entry->unknownSlot33(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        entry->unknownSlot32(tVec4F(1.0f, 0.953f, 0.729f, 0.106f));
        entry->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B15E8(0x7C);
        entry->ID = 2;
        entry->func_002B32A8(item);
        item->ID = 2;
        menu->unknownSlot40(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3wtxtentry", 0) cFE3DWTextEntry(this, menu, D_00337C58->Unknown60);
        cFE3DWList* item = new ("f3wlst", 0) cFE3DWList(this, menu, 2, 0, 0, 1);
        setItemKeys(item);
        entry->Unknown11C = 5;
        entry->unknownSlot33(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        entry->unknownSlot32(tVec4F(1.0f, 0.953f, 0.729f, 0.106f));
        entry->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B15E8(0xDC);
        entry->ID = 3;
        entry->func_002B32A8(item);
        item->ID = 3;
        menu->unknownSlot40(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3wtxtentry", 0) cFE3DWTextEntry(this, menu, D_00337C58->Unknown60);
        cFE3DWList* item = new ("f3wlst", 0) cFE3DWList(this, menu, 2, 0, 0, 1);
        setItemKeys(item);
        entry->Unknown11C = 5;
        entry->unknownSlot33(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        entry->unknownSlot32(tVec4F(1.0f, 0.953f, 0.729f, 0.106f));
        entry->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B15E8(0xC9);
        entry->ID = 4;
        entry->func_002B32A8(item);
        item->ID = 4;
        menu->unknownSlot40(entry);
    }
    {
        cFE3DWTextEntry* entry = new ("f3wtxtentry", 0) cFE3DWTextEntry(this, menu, D_00337C58->Unknown60);
        cFE3DProgressBar* item = new ("f3pbar", 0) cFE3DProgressBar(this, menu);
        setItemKeys(item);
        entry->Unknown11C = 5;
        entry->unknownSlot33(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        entry->unknownSlot32(tVec4F(1.0f, 0.953f, 0.729f, 0.106f));
        entry->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        static_cast<cFE3DWSingleLineText*>(entry->Unknown110)->func_002B15E8(0x80);
        entry->ID = 5;
        entry->func_002B32A8(item);
        item->ID = 5;
        menu->unknownSlot40(entry);
    }
    cFE3DWTextEntry* done = new ("f3optdone", 0) cFE3DWTextEntry(this, menu, D_00337C58->Unknown60);
    static_cast<cFE3DWSingleLineText*>(done->Unknown110)->func_002B15E8(0xDCD);
    done->unknownSlot33(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
    done->unknownSlot32(tVec4F(1.0f, 0.953f, 0.729f, 0.106f));
    done->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
    done->Unknown11C = 5;
    done->ID = 0xABCD1234;
    menu->unknownSlot40(done);
    cFE3DWList* list;
    cFE3DWSingleLineText* text;
    list = static_cast<cFE3DWList*>(getItem(&menu->List, 0));
    list->Unknown154 = 2;
    text = new ("f3wtsnglxt", 0) cFE3DWSingleLineText(this, list, D_00337C58->Unknown60);
    text->ID = 7;
    text->func_002B15E8(0xBC);
    list->unknownSlot40(text);
    list = static_cast<cFE3DWList*>(getItem(&menu->List, 0));
    list->Unknown154 = 2;
    text = new ("f3wtsnglxt", 0) cFE3DWSingleLineText(this, list, D_00337C58->Unknown60);
    text->ID = 8;
    text->func_002B15E8(0xCD);
    list->unknownSlot40(text);
    list = static_cast<cFE3DWList*>(getItem(&menu->List, 1));
    list->Unknown154 = 2;
    text = new ("f3wtsnglxt", 0) cFE3DWSingleLineText(this, list, D_00337C58->Unknown60);
    text->ID = 9;
    text->func_002B15E8(0xD5);
    list->unknownSlot40(text);
    list = static_cast<cFE3DWList*>(getItem(&menu->List, 1));
    list->Unknown154 = 2;
    text = new ("f3wtsnglxt", 0) cFE3DWSingleLineText(this, list, D_00337C58->Unknown60);
    text->ID = 10;
    text->func_002B15E8(0xDE0);
    list->unknownSlot40(text);
    list = static_cast<cFE3DWList*>(getItem(&menu->List, 1));
    list->Unknown154 = 2;
    text = new ("f3wtsnglxt", 0) cFE3DWSingleLineText(this, list, D_00337C58->Unknown60);
    text->ID = 11;
    text->func_002B15E8(0xDE1);
    list->unknownSlot40(text);
    list = static_cast<cFE3DWList*>(getItem(&menu->List, 3));
    list->Unknown154 = 2;
    text = new ("f3wtsnglxt", 0) cFE3DWSingleLineText(this, list, D_00337C58->Unknown60);
    text->ID = 14;
    text->func_002B15E8(0xD2);
    list->unknownSlot40(text);
    list = static_cast<cFE3DWList*>(getItem(&menu->List, 3));
    list->Unknown154 = 2;
    text = new ("f3wtsnglxt", 0) cFE3DWSingleLineText(this, list, D_00337C58->Unknown60);
    text->ID = 15;
    text->func_002B15E8(0x78);
    list->unknownSlot40(text);
    list = static_cast<cFE3DWList*>(getItem(&menu->List, 2));
    list->Unknown154 = 2;
    text = new ("f3wtsnglxt", 0) cFE3DWSingleLineText(this, list, D_00337C58->Unknown60);
    text->ID = 12;
    text->func_002B15E8(0xD7);
    list->unknownSlot40(text);
    list = static_cast<cFE3DWList*>(getItem(&menu->List, 2));
    list->Unknown154 = 2;
    text = new ("f3wtsnglxt", 0) cFE3DWSingleLineText(this, list, D_00337C58->Unknown60);
    text->ID = 13;
    text->func_002B15E8(0xD5);
    list->unknownSlot40(text);
    list = static_cast<cFE3DWList*>(getItem(&menu->List, 4));
    list->Unknown154 = 2;
    text = new ("f3wsngltxt", 0) cFE3DWSingleLineText(this, list, D_00337C58->Unknown60);
    text->ID = 16;
    text->func_002B1638("2");
    list->unknownSlot40(text);
    text = new ("f3wsngltxt", 0) cFE3DWSingleLineText(this, list, D_00337C58->Unknown60);
    text->ID = 17;
    text->func_002B1638("3");
    list->unknownSlot40(text);
    text = new ("f3wsngltxt", 0) cFE3DWSingleLineText(this, list, D_00337C58->Unknown60);
    text->ID = 18;
    text->func_002B1638("4");
    list->unknownSlot40(text);
    text = new ("f3wsngltxt", 0) cFE3DWSingleLineText(this, list, D_00337C58->Unknown60);
    text->ID = 19;
    text->func_002B1638("5");
    list->unknownSlot40(text);
    text = new ("f3wsngltxt", 0) cFE3DWSingleLineText(this, list, D_00337C58->Unknown60);
    text->ID = 20;
    text->func_002B1638("6");
    list->unknownSlot40(text);
    getItem(&menu->List, 0)->unknownSlot39();
    getItem(&menu->List, 1)->unknownSlot39();
    getItem(&menu->List, 2)->unknownSlot39();
    getItem(&menu->List, 3)->unknownSlot39();
    getItem(&menu->List, 4)->unknownSlot39();
    cFE3DProgressBar* bar = static_cast<cFE3DProgressBar*>(getItem(&menu->List, 5));
    bar->unknownSlot30(0);
    bar->func_002AD7E8(bar->Unknown100.Vector.X, 15.0f, 0.0f, 0.0f);
    bar->Unknown150 = 1.0f;
    bar->Unknown154 = 0.0f;
    bar->Unknown164 = 0.02f;
    bar->func_002B3950(D_00337C58->func_0017B970());
    menu->unknownSlot39();
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", func_002A7FD8__17cFE3DStateOptions);
#ifdef SKIP_ASM
// 92.1%, see doc/problematic_functions.md
void cFE3DStateOptions::func_002A7FD8()
{
    cFE3DMenu* menu = Unknown7C[3].Unknown4;
    menu->Unknown154 = 0;
    cFE3DWSingleLineText* item = new ("f3wsngltxt", 0) cFE3DWSingleLineText(this, menu, D_00337C58->Unknown60);
    item->ID = 0;
    item->func_002B15E8(0xDE);
    item->unknownSlot33(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
    item->unknownSlot32(tVec4F(1.0f, 0.953f, 0.729f, 0.106f));
    item->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
    menu->unknownSlot40(item);
    item = new ("f3wsngltxt", 0) cFE3DWSingleLineText(this, menu, D_00337C58->Unknown60);
    item->ID = 1;
    item->func_002B15E8(0xC6);
    item->unknownSlot33(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
    item->unknownSlot32(tVec4F(1.0f, 0.953f, 0.729f, 0.106f));
    item->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
    menu->unknownSlot40(item);
    item = new ("f3wsngltxt", 0) cFE3DWSingleLineText(this, menu, D_00337C58->Unknown60);
    item->ID = 2;
    item->func_002B15E8(0xC7);
    item->unknownSlot33(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
    item->unknownSlot32(tVec4F(1.0f, 0.953f, 0.729f, 0.106f));
    item->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
    menu->unknownSlot40(item);
    menu->unknownSlot39();
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", func_002A8380__17cFE3DStateOptions);
#ifdef SKIP_ASM
void cFE3DStateOptions::func_002A8380()
{
    cFE3DMenu* menu = Unknown7C[4].Unknown4;
    cFE3DScrollingText* text = new ("f3crdts", 0)
        cFE3DScrollingText(this, menu, D_00337C58->Unknown60);
    text->func_002B2710(0x85F);
    text->func_002B2700(0xBAA);
    text->unknownSlot32(tVec4F(1.0f, 0.953f, 0.729f, 0.106f));
    text->unknownSlot33(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
    text->unknownSlot38(t4Vector(0.0f, 300.0f, 0.0f, 0.0f));
    menu->unknownSlot40(text);
    menu->unknownSlot39();
    menu->Unknown110[2] = -1;
    Unknown7C[4].Unknown8->unknownSlot3(0);
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", func_002A8520__17cFE3DStateOptions);
#ifdef SKIP_ASM
void cFE3DStateOptions::func_002A8520()
{
    cFE3DIcon* icon = new ("f3stopsmlar", 0) cFE3DIcon(this, 0);
    icon->func_002ADF18();
    icon->unknownSlot38(t4Vector(9.0f, 9.0f, 0.0f, 0.0f));
    icon->Unknown70 = 1;
    icon->unknownSlot4(0);
    UnknownB8 = icon;
    func_002763F0(icon);
    icon = new ("f3stopsmlar", 0) cFE3DIcon(this, 0);
    icon->func_002ADF30();
    icon->unknownSlot38(t4Vector(9.0f, 9.0f, 0.0f, 0.0f));
    icon->Unknown70 = 1;
    icon->unknownSlot4(0);
    UnknownBC = icon;
    func_002763F0(icon);
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", func_00276460__17cFE3DStateOptions);
#ifdef SKIP_ASM
void cFE3DStateOptions::func_00276460()
{
    func_00274278(450.0f, 0xDA5, 0xA);
    func_002763E0()->unknownSlot9(tVec4F(0.88f, 0.1f, 0.1f, 0.1f));
    func_002A8520();
    cFE3DMenu* menu = static_cast<cFE3DMenu*>(func_002763D8());
    Unknown7C[0].Unknown0 = 0xE18;
    Unknown7C[1].Unknown0 = 0xB0;
    Unknown7C[2].Unknown0 = 0xBA;
    Unknown7C[3].Unknown0 = 0xCC;
    Unknown7C[4].Unknown0 = 0xB4;
    menu->Unknown110[4] = -1;
    menu->Unknown110[5] = -1;
    for (int i = 0; i < 5; i++) {
        cFE3DWSingleLineText* item = new ("f3stopname", 0)
            cFE3DWSingleLineText(this, menu, D_00337C58->Unknown5C);
        item->func_002B4A80(D_003AE520);
        item->func_002B15E8(Unknown7C[i].Unknown0);
        item->unknownSlot32(tVec4F(1.0f, 0.953f, 0.729f, 0.106f));
        item->unknownSlot33(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        item->unknownSlot9(tVec4F(1.0f, 1.0f, 1.0f, 1.0f));
        item->ID = i;
        menu->unknownSlot40(item);

        cFE3DWGroup* group = new ("f3stopwgrp", 0) cFE3DWGroup(this, 0);
        cFE3DWSingleLineText* title = new ("controller options title", 0x10)
            cFE3DWSingleLineText(this, group, D_00337C58->Unknown5C);
        title->func_002B15E8(Unknown7C[i].Unknown0);
        t4Vector size;
        title->unknownSlot37(&size);
        title->func_002ACB70(320.0f - size.Vector.X * 0.5f, 60.0f, 0.0f, 1.0f);
        group->func_002762E0(title);
        group->Unknown70 = 1;
        group->ID = i;
        Unknown7C[i].Unknown8 = group;
        group->unknownSlot4(0);
        Unknown7C[i].Unknown4 = new ("f3stopmnu", 0) cFE3DMenu(this, group, 1, 2, 0);
        Unknown7C[i].Unknown4->Unknown110[4] = -1;
        Unknown7C[i].Unknown4->Unknown110[5] = -1;
        if (i == 3) {
            Unknown7C[3].Unknown4->Unknown154 = 0;
        }
        Unknown7C[i].Unknown4->Unknown158 = 1;
        group->func_002762E0(Unknown7C[i].Unknown4);
        group->unknownSlot3(1);
        static_cast<cFE3DWGroup*>(func_002763E0())->func_002762E0(group);
    }
    func_0029FB70();
    func_002A36E8();
    func_002A53D0();
    func_002A7FD8();
    func_002A8380();
    for (int i = 0; i < 5; i++) {
        t4Vector low;
        t4Vector high;
        t4Vector size;
        t4Vector boxSize;
        Unknown7C[i].Unknown4->unknownSlot37(&size);
        func_002763D0()->unknownSlot36(&low, &high);
        float y = high.Vector.Y;
        y -= low.Vector.Y;
        func_002763E0()->unknownSlot37(&boxSize);
        y -= 70.0f;
        float height = 450.0f - static_cast<cFE3DDialog*>(func_002763E0())->Unknown154;
        if (Unknown7C[i].Unknown4) {
            float x = 320.0f;
            y += (height - size.Vector.Y) * 0.5f;
            Unknown7C[i].Unknown4->func_0026F6F0(6.0f);
            if (i == 3) {
                x -= size.Vector.X * 0.5f;
            } else if (i == 4) {
                y = 105.0f;
            } else if (i == 1) {
                y = 290.0f;
                Unknown7C[1].Unknown4->func_0026F6F0(2.0f);
            }
            Unknown7C[i].Unknown4->unknownSlot13(t4Vector(x, y, 0.0f, 0.0f));
            Unknown7C[i].Unknown4->unknownSlot39();
        }
        Unknown7C[i].Unknown8->unknownSlot4(0);
    }
    func_002742E8();
    Unknown20 = 0;
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", func_002717E8__17cFE3DStateOptions);
#ifdef SKIP_ASM
void cFE3DStateOptions::func_002717E8()
{
    cFE3DState::func_002717E8();
    for (int i = 0; i < 5; i++) {
        Unknown7C[i].Unknown4 = 0;
        Unknown7C[i].Unknown8 = 0;
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", func_00274DF0__17cFE3DStateOptionsP10cFE3DState);
#ifdef SKIP_ASM
void cFE3DStateOptions::func_00274DF0(cFE3DState* other)
{
    if (D_00337C58->Unknown734->Unknown06 == 0) {
        cFE3DState::func_00274DF0(other);
        if (Unknown78 != -1) {
            Unknown7C[Unknown78].Unknown8->unknownSlot4(1);
        }
        func_0029FB40();
        if (other->func_00276430() == 0xD) {
            func_00274BE0();
        } else {
            func_00262608(&D_00337C58->Unknown734->Unknown70);
        }
        func_002A9350(Unknown7C[1].Unknown4->Unknown140);
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", func_002A9350__17cFE3DStateOptionsP9cListNode);
#ifdef SKIP_ASM
void cFE3DStateOptions::func_002A9350(cListNode* selection)
{
    cFE3DStateOptionsItem* item = 0;
    int value = selection->ID;
    cFE3DMenu* menu = Unknown7C[1].Unknown4;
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
            node->func_002ACB20(t4Vector(baseX + table[i].X, baseY + table[i].Y, 0.0f, 1.0f));
            int flags = table[i].Flags;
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

INCLUDE_ASM("fe/fe3dstates_options", func_002A9720__17cFE3DStateOptionsP11cFE3DWidgetT1);
#ifdef SKIP_ASM
void cFE3DStateOptions::func_002A9720(cFE3DWidget* previous, cFE3DWidget* next)
{
    cFE3DSoundBase* object = D_00337C58->Unknown734->UnknownA4;
    switch (next->ID) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        break;
    case 8:
    case 9:
    case 10:
    case 11:
        object->func_00271390(next->func_002ABEC0());
        object->func_00271478(0x10);
        break;
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
        object->func_00271380(next->func_002ABEC0());
        func_0029EF50();
        object->func_00271478(0x11);
        break;
    case 18:
    case 19:
        object->func_002712E0(next->ID == 0x12);
        object->func_00271478(0x17);
        break;
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", func_002A9848__17cFE3DStateOptionsP11cFE3DWidgetT1);
#ifdef SKIP_ASM
void cFE3DStateOptions::func_002A9848(cFE3DWidget* previous, cFE3DWidget* next)
{
    switch (next->ID) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        break;
    case 5:
        if (next->Unknown0F0->ID == 0) {
            D_00337C58->Unknown734->Unknown74[0]->func_0026D1C0(1);
            D_00337C58->Unknown734->Unknown74[0]->func_0026D1C8();
            D_00337C58->Unknown734->Unknown74[0]->func_0026D1C0(0);
        } else {
            D_00337C58->Unknown734->Unknown74[1]->func_0026D1C0(1);
            D_00337C58->Unknown734->Unknown74[1]->func_0026D1C8();
            D_00337C58->Unknown734->Unknown74[1]->func_0026D1C0(0);
        }
        break;
    case 6:
        UnknownC0[0]->unknownSlot4(1);
        UnknownC0[1]->unknownSlot4(0);
        break;
    case 7:
        UnknownC0[0]->unknownSlot4(0);
        UnknownC0[1]->unknownSlot4(1);
        break;
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", func_002A99A0__17cFE3DStateOptionsP11cFE3DWidgetT1);
#ifdef SKIP_ASM
void cFE3DStateOptions::func_002A99A0(cFE3DWidget* previous, cFE3DWidget* next)
{
    switch (next->ID) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        break;
    case 7:
        D_0032B390.Options.Unknown1678 = 1;
        break;
    case 8:
        D_0032B390.Options.Unknown1678 = 0;
        break;
    case 9: {
        cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
        D_0032B390.Options.Unknown167C = 0;
        graphics->SetTVDisplayFormat(GM_FULLSCREEN);
        graphics->SetViewportWindow(0.0f, 0.0f, graphics->GetScreenWidth(), graphics->GetScreenHeight());
        break;
    }
    case 10: {
        cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
        D_0032B390.Options.Unknown167C = 1;
        graphics->SetTVDisplayFormat(GM_WIDESCREEN);
        graphics->SetViewportWindow(0.0f, 0.0f, graphics->GetScreenWidth(), graphics->GetScreenHeight());
        break;
    }
    case 11: {
        cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
        D_0032B390.Options.Unknown167C = 2;
        graphics->SetTVDisplayFormat(GM_ANIMORPHIC);
        graphics->SetViewportWindow(0.0f, 0.0f, graphics->GetScreenWidth(), graphics->GetScreenHeight());
        break;
    }
    case 12:
        D_0032B390.Options.Unknown169C = 1;
        break;
    case 13:
        D_0032B390.Options.Unknown169C = 0;
        break;
    case 14:
        D_0032B390.Options.Unknown16B4 = 0;
        break;
    case 15:
        D_0032B390.Options.Unknown16B4 = 1;
        break;
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
        D_0032B390.Options.Unknown16B0 = next->ID - 14;
        break;
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", func_002A9C50__17cFE3DStateOptionsP11cFE3DWidgetT1);
#ifdef SKIP_ASM
void cFE3DStateOptions::func_002A9C50(cFE3DWidget* previous, cFE3DWidget* next)
{
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", func_002764A0__17cFE3DStateOptions);
#ifdef SKIP_ASM
cFE3DState* cFE3DStateOptions::func_002764A0()
{
    if (Unknown78 != 3) {
        return 0;
    }
    int second = 0;
    int first = 0;
    switch (Unknown7C[3].Unknown4->Unknown140->ID) {
    case 0:
        second = 1; // and the first too
    case 1:
        first = 1;
        break;
    case 2:
        first = 0;
        break;
    }
    return new ("cFEStateMCOverlay", 0x10) cFEStateMCOverlay(first, second);
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", func_002758C0__17cFE3DStateOptionsP11cFE3DWidgetT1);
#ifdef SKIP_ASM
void cFE3DStateOptions::func_002758C0(cFE3DWidget* previous, cFE3DWidget* next)
{
    cFE3DState::func_002758C0(previous, next);
    if (previous && previous->unknownSlot22() && static_cast<cFE3DStateOptionsItem*>(previous)->Unknown114) {
        if (static_cast<cFE3DStateOptionsItem*>(previous)->Unknown114->unknownSlot17()) {
            cFE3DMenu* menu = static_cast<cFE3DMenu*>(static_cast<cFE3DStateOptionsItem*>(previous)->Unknown114);
            setMenuArrows(menu, 0, 0);
            UnknownB8->unknownSlot4(0);
            UnknownBC->unknownSlot4(0);
        } else if (static_cast<cFE3DStateOptionsItem*>(previous)->Unknown114->unknownSlot23()) {
            cFE3DProgressBar* bar = static_cast<cFE3DProgressBar*>(static_cast<cFE3DStateOptionsItem*>(previous)->Unknown114);
            setBarArrows(bar, 0, 0);
            UnknownB8->unknownSlot4(0);
            UnknownBC->unknownSlot4(0);
        }
    }
    if (next && next->unknownSlot22() && static_cast<cFE3DStateOptionsItem*>(next)->Unknown114) {
        if (static_cast<cFE3DStateOptionsItem*>(next)->Unknown114->unknownSlot17()) {
            cFE3DMenu* menu = static_cast<cFE3DMenu*>(static_cast<cFE3DStateOptionsItem*>(next)->Unknown114);
            setMenuArrows(menu, UnknownB8, UnknownBC);
            menu->func_0026D8C8();
        } else if (static_cast<cFE3DStateOptionsItem*>(next)->Unknown114->unknownSlot23()) {
            cFE3DProgressBar* bar = static_cast<cFE3DProgressBar*>(static_cast<cFE3DStateOptionsItem*>(next)->Unknown114);
            setBarArrows(bar, UnknownB8, UnknownBC);
            bar->func_002AE3C0();
        }
    }
    func_002AA998(next);
    if (next->ID == 0xABCD1234) {
        static_cast<cFE3DWidget*>(func_00271848(2))->unknownSlot31(1);
    } else {
        if (Unknown78 == -1 || Unknown78 == 3) {
            static_cast<cFE3DWidget*>(func_00271848(2))->unknownSlot31(1);
        } else {
            static_cast<cFE3DWidget*>(func_00271848(2))->unknownSlot31(0);
        }
        if (Unknown78 == -1) {
            return;
        }
        if (!previous || next->unknownSlot22()) {
            if (Unknown78 == 1) {
                func_002A9350(next);
            }
            return;
        }
        switch (Unknown78) {
        case 0:
            func_002A9720(previous, next);
            break;
        case 1:
            func_002A9848(previous, next);
            break;
        case 2:
            func_002A99A0(previous, next);
            break;
        case 3:
            func_002A9C50(previous, next);
            break;
        case 4:
            break;
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", func_002763B0__17cFE3DStateOptionsPCi);
#ifdef SKIP_ASM
void cFE3DStateOptions::func_002763B0(const int* message)
{
    switch (Unknown78) {
    case 0: {
        cFE3DSoundBase* object = D_00337C58->Unknown734->UnknownA4;
        switch (message[0]) {
        case 2:
            object->func_00271368(getMessageFloat(message));
            object->func_00271478(0x12);
            break;
        case 3:
            object->func_00271338(getMessageFloat(message));
            object->func_00271478(0x13);
            break;
        case 4:
            object->func_00271308(getMessageFloat(message));
            object->func_00271478(0x15);
            break;
        case 6:
            object->func_002712F0(getMessageFloat(message));
            object->func_00271478(0x16);
            break;
        case 5:
            object->func_00271350(getMessageFloat(message));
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

INCLUDE_ASM("fe/fe3dstates_options", func_002759A0__17cFE3DStateOptionsP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateOptions::func_002759A0(cFE3DWidget* widget)
{
    if (Unknown78 == -1) {
        Unknown78 = widget->ID;
        cFE3DMenu* menu = Unknown7C[Unknown78].Unknown4;
        func_00275468(menu);
        switch (Unknown78) {
        case 0:
            func_002627B0(&D_00337C58->Unknown734->Unknown70);
            func_0029E988();
            break;
        case 1: {
            func_00262670(&D_00337C58->Unknown734->Unknown70);
            func_0029EBC0();
            cListNode* selection = menu->Unknown140;
            if (selection->ID == 0xABCD1234) {
                selection = menu->List.getByID(2);
            }
            func_002A9350(selection);
            break;
        }
        case 2:
            func_002626F0(&D_00337C58->Unknown734->Unknown70);
            func_0029ED50();
            break;
        case 4:
            Unknown7C[4].Unknown8->unknownSlot3(1);
            func_002626B0(&D_00337C58->Unknown734->Unknown70);
            static_cast<cFE3DWidget*>(func_00271848(2))->unknownSlot31(0);
            break;
        case 3:
            func_00262770(&D_00337C58->Unknown734->Unknown70);
            break;
        }
        Unknown3C->unknownSlot4(0);
        Unknown7C[Unknown78].Unknown8->unknownSlot4(1);
    } else if (Unknown78 == 3) {
        func_002749F0();
        func_00274BE0();
    } else if (widget->ID == 0xABCD1234) {
        switch (Unknown78) {
        case 0:
            func_0029F178();
            break;
        case 1:
            func_0029F508();
            break;
        case 2:
            func_0029F720();
            break;
        case 4:
            return;
        }
        if (widget != func_002763D8()) {
            if (widget->Unknown0F0 && widget->Unknown0F0->unknownSlot17()) {
                cFE3DMenu* menu = static_cast<cFE3DMenu*>(widget->Unknown0F0);
                menu->Unknown148 = 0;
                menu->Unknown14C = 0;
                UnknownB8->unknownSlot4(0);
                UnknownBC->unknownSlot4(0);
            } else if (widget->unknownSlot22() && static_cast<cFE3DStateOptionsItem*>(widget)->Unknown110->unknownSlot23()) {
                cFE3DProgressBar* bar = static_cast<cFE3DProgressBar*>(static_cast<cFE3DStateOptionsItem*>(widget)->Unknown110);
                bar->Unknown188 = 0;
                bar->Unknown18C = 0;
                UnknownB8->unknownSlot4(0);
                UnknownBC->unknownSlot4(0);
            }
        }
        if (Unknown78 != -1) {
            func_002763D8()->unknownSlot4(1);
            Unknown7C[Unknown78].Unknown8->unknownSlot4(0);
        }
        Unknown78 = -1;
        func_00275468(func_002763D8());
    }
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", func_00275888__17cFE3DStateOptionsP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DStateOptions::func_00275888(cFE3DWidget* widget)
{
    switch (Unknown78) {
    case -1:
        cFE3DState::func_00275888(widget);
        return;
    case 0:
        func_0029EA90();
        func_0029F178();
        break;
    case 1:
        func_0029EC70();
        func_0029F508();
        break;
    case 2:
        func_0029EE30();
        func_0029F720();
        break;
    case 4:
        Unknown7C[4].Unknown8->unknownSlot3(0);
        static_cast<cFE3DWidget*>(func_00271848(2))->unknownSlot31(0);
        break;
    case 3:
        break;
    }
    if (widget != func_002763D8()) {
        if (widget->Unknown0F0 && widget->Unknown0F0->unknownSlot17()) {
            cFE3DMenu* menu = static_cast<cFE3DMenu*>(widget->Unknown0F0);
            menu->Unknown148 = 0;
            menu->Unknown14C = 0;
            UnknownB8->unknownSlot4(0);
            UnknownBC->unknownSlot4(0);
        } else if (widget->unknownSlot22() && static_cast<cFE3DStateOptionsItem*>(widget)->Unknown114 && static_cast<cFE3DStateOptionsItem*>(widget)->Unknown114->unknownSlot23()) {
            cFE3DProgressBar* bar = static_cast<cFE3DProgressBar*>(static_cast<cFE3DStateOptionsItem*>(widget)->Unknown114);
            bar->Unknown188 = 0;
            bar->Unknown18C = 0;
            UnknownB8->unknownSlot4(0);
            UnknownBC->unknownSlot4(0);
        }
    }
    if (Unknown78 != -1) {
        func_002763D8()->unknownSlot4(1);
        Unknown7C[Unknown78].Unknown8->unknownSlot4(0);
        D_00337C58->Unknown734->UnknownA4->func_002714B8(0x24);
    }
    Unknown78 = -1;
    func_00275468(func_002763D8());
}
#endif

INCLUDE_ASM("fe/fe3dstates_options", func_00274F18__17cFE3DStateOptions);
#ifdef SKIP_ASM
void cFE3DStateOptions::func_00274F18()
{
    cFE3DState::func_00274F18();
    for (int i = 0; i < 5; i++) {
        cFE3DWidget* widget = static_cast<cFE3DWidget*>(Unknown7C[i].Unknown8->List.getByIndex(0));
        t4Vector size;
        widget->unknownSlot37(&size);
        widget->func_002ACB20(t4Vector((640.0f - size.Vector.X) * 0.5f, widget->Unknown80.Vector.Y, 0.0f, 1.0f));
    }
    func_002A9488();
    cFE3DMenu* menu = Unknown7C[3].Unknown4;
    t4Vector low;
    t4Vector high;
    menu->unknownSlot36(&low, &high);
    menu->func_002ACB20(t4Vector((640.0f - (high.Vector.X - low.Vector.X)) * 0.5f, menu->Unknown80.Vector.Y, 0.0f, 1.0f));
}
#endif

INCLUDE_RODATA("fe/fe3dstates_options", D_003B42C8);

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

INCLUDE_ASM("fe/fe3dstates_options", _GLOBAL_$I$__17cFE3DStateOptions);

INCLUDE_ASM("fe/fe3dstates_options", _$_17cFE3DStateOptions);

INCLUDE_RODATA("fe/fe3dstates_options", _vt$17cFE3DStateOptions);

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

// The unit's .data, at the end of the file (doc/data_sections.md).
int D_003481D0[5] = { 3287, 3297, 3302, 3310, 3314 };
int D_003481E8[20] = {
    3288, 3289, 3290, 3291, 3293, 3294, 3295, 3296, 3288, 3288, 3288, 3288, 3289, 3289, 3289, 3289, 3289, 3289, 3296,
    3296,
};
int D_00348238[8] = { 3298, 3299, 3300, 3301, 3298, 3298, 3300, 3300 };
tFE3DStateOptionsLayout D_00348258[7] = {
    { 118.0f, 125.0f, 0, 3212 },
    { 75.0f, 145.0f, 32, 3211 },
    { 40.0f, -20.0f, 8, 3213 },
    { 160.0f, -20.0f, 0, 3213 },
    { 210.0f, 64.0f, 0, 3216 },
    { 210.0f, 88.0f, 0, 3217 },
    { 210.0f, 107.0f, 0, 3210 },
};
tFE3DStateOptionsLayout D_003482C8[7] = {
    { 210.0f, 24.0f, 0, 3554 },
    { -10.0f, 10.0f, 8, 3196 },
    { -10.0f, 26.0f, 8, 3197 },
    { -10.0f, 48.0f, 8, 3198 },
    { -10.0f, 64.0f, 8, 3199 },
    { -45.0f, 91.0f, 8, 3208 },
    { -36.0f, 127.0f, 8, 3209 },
};
tFE3DStateOptionsLayout D_00348338[9] = {
    { 210.0f, 24.0f, 0, 3214 },
    { -10.0f, 10.0f, 8, 3196 },
    { -10.0f, 26.0f, 8, 3197 },
    { -10.0f, 48.0f, 8, 3198 },
    { -10.0f, 64.0f, 8, 3199 },
    { -45.0f, 85.0f, 8, 3200 },
    { -45.0f, 101.0f, 8, 3201 },
    { -36.0f, 120.0f, 8, 3202 },
    { -36.0f, 136.0f, 8, 3203 },
};
tFE3DStateOptionsLayout D_003483C8[3] = {
    { 0.0f, 0.0f, 0, 61 },
    { -25.0f, 122.0f, 0, 38 },
    { -35.0f, 80.0f, 0, 39 },
};
int D_003483F8[22] = {
    3303, 3304, 3305, 3306, 3307, 3308, 3309, 3303, 3303, 3304, 3304, 3304, 3305, 3305, 3306, 3306, 3307, 3307, 3307,
    3307, 3307,
};
int D_00348450[3] = { 3311, 3312, 3313 };
float D_0034845C = 115.0f;
int D_00348460 = 0;
float D_00348464 = 30.0f;
