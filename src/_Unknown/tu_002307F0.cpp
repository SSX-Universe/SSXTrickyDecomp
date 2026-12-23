#include "common.h"
#include "_Unknown/tu_002307F0.h"
#include "ai/ai.h"
#include "bx/appman.h"
#include "bx/bxutil.h"
#include "main/gamedata.h"
#include "realmem.h"

INCLUDE_ASM("_Unknown/tu_002307F0", func_002307F0__Fi);
#ifdef SKIP_ASM
int func_002307F0(int value)
{
    switch (value) {
    case 0:
        return 0x10;
    case 1:
        return 0x100;
    case 2:
        return 0x40;
    case 3:
        return 1;
    case 4:
        return 0x800;
    case 5:
        return 4;
    case 6:
        return 0x20;
    case 7:
        return 2;
    case 8:
        return 0x400;
    case 9:
        return 8;
    case 10:
        return 0x80;
    case 11:
        return 0x200;
    default:
        return 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00230880__Fi);
#ifdef SKIP_ASM
int func_00230880(int value)
{
    switch (value) {
    case 0:
        return 0x10;
    case 1:
        return 0x100;
    case 2:
        return 0x40;
    case 3:
        return 1;
    case 4:
        return 0x800;
    case 5:
        return 4;
    case 6:
        return 0x20;
    case 7:
        return 2;
    case 8:
        return 0x400;
    case 9:
        return 8;
    case 10:
        return 0x80;
    case 11:
        return 0x200;
    default:
        return 0x2000;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00230910__Fv);
#ifdef SKIP_ASM
// The current track as a speech parameter.
int func_00230910()
{
    switch (D_0032DE88) {
    case 0:
        return 0x10;
    case 1:
        return 2;
    case 2:
        return 8;
    case 3:
        return 4;
    case 4:
        return 1;
    case 8:
        return 0x20;
    case 5:
        return 0x40;
    case 6:
        return 0x80;
    case 7:
        return 0x200;
    case 11:
        return 0x100;
    case 9:
    case 10:
    default:
        return 0x10;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00230998__Fi);
#ifdef SKIP_ASM
// Remembers the handle of the sentence that was queued.
void func_00230998(int handle)
{
    D_00343050->Unknown7DC8 = handle;
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_002309A8__FP8cBXAudio);
#ifdef SKIP_ASM
// The language as a speech parameter.
int func_002309A8(cBXAudio* audio)
{
    switch (D_00337C58->Unknown58) {
    case 0:
    case 1:
        return 1;
    case 4:
        return 4;
    case 2:
        return 2;
    case 3:
        return 8;
    default:
        return 1;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00230A00);

INCLUDE_ASM("_Unknown/tu_002307F0", func_00230D78__FP8cBXAudio);
#ifdef SKIP_ASM
void func_00230D78(cBXAudio* audio)
{
    if (audio->Unknown7DBC) {
        delete audio->Unknown7DBC;
        audio->Unknown7DBC = 0;
    }
    if (audio->Unknown7DC0) {
        delete[] audio->Unknown7DC0;
        audio->Unknown7DC0 = 0;
    }
    audio->Unknown7DC4 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00230DD0__FP8cBXAudioi);
#ifdef SKIP_ASM
// Speaks a numbered sentence: each thousand is another kind.
void func_00230DD0(cBXAudio* audio, int line)
{
    if (line >= 1000) {
        int language = func_002309A8(audio);
        if (line < 2000) {
            func_0022FDA8(line - 1000, language);
        } else if (line < 3000) {
            func_0022FE68(line - 2000, language);
        } else if (line < 4000) {
            func_0022FE08(line - 3000, language);
        } else if (line < 5000) {
            func_0022FEC8(line - 4000, language);
        } else if (line < 6000) {
            int which = 1 << (line - 5001);
            func_00230610(which);
        } else if (line < 7000) {
            func_00230660(line - 6000, language);
        }
        func_00228BD8(audio, 0, 0, func_00230998, 1, 0.0f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00230EE0__FP8cBXAudioi);
#ifdef SKIP_ASM
// Speaks the sentences of line id.
void func_00230EE0(cBXAudio* audio, int id)
{
    tAudioUnknown7C* line = 0;
    for (int i = 0; i < audio->Unknown7DC4; i++) {
        if (audio->Unknown7DC0[i].Unknown00 == id) {
            line = &audio->Unknown7DC0[i];
        }
    }
    if (line) {
        audio->Unknown7DC8 = -1;
        int sentence;
        for (int i = 0; (sentence = line->Unknown04[i]) != 0; i++) {
            if (sentence == -1) {
                Push(audio->Unknown7DBC, audio->Unknown7DC8);
            } else {
                func_00230DD0(audio, sentence);
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00230FF8__FP8cBXAudio);
#ifdef SKIP_ASM
// Drops the queued handles that are finished and returns how many, or 1 when none was queued.
int func_00230FF8(cBXAudio* audio)
{
    if (!audio->Unknown7DBC || Empty(audio->Unknown7DBC)) {
        return 1;
    }
    int count = 0;
    while ((!Empty(audio->Unknown7DBC) && func_0022A0C8(audio, audio->Unknown7DBC->Array[audio->Unknown7DBC->Tail])) ||
           Peek(audio->Unknown7DBC) < 0) {
        Pop(audio->Unknown7DBC);
        count++;
    }
    return count;
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_002310C8);

INCLUDE_ASM("_Unknown/tu_002307F0", func_002312B0__FP8cBXAudio);
#ifdef SKIP_ASM
int func_002312B0(cBXAudio* audio)
{
    int handle = func_0022A278(audio, func_00228E10(audio, 0));
    if (handle < 0) {
        return 0;
    }
    cBankMonitorInstance* instance = audio->BANKMONITOR_GetHandle(handle, static_cast<eMonitorType>(3));
    if (!instance) {
        return 1;
    }
    return reinterpret_cast<int>(instance->mPtr) == 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00231318__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_00231318()
{
    int handle = func_0022A278(this, func_00228E10(this, 0));
    if (handle >= 0) {
        cBankMonitorInstance* instance = BANKMONITOR_GetHandle(handle, static_cast<eMonitorType>(3));
        if (instance && reinterpret_cast<int>(instance->mPtr) == 1) {
            func_00228D10(0);
            if (Unknown7DBC) {
                Unknown7DBC->Tail = Unknown7DBC->Head;
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00231398__8cBXAudioi);
#ifdef SKIP_ASM
void cBXAudio::func_00231398(int value)
{
    if (!ReplayMode()) {
        int event = 0;
        switch (value) {
        case 0:
            if (!(Unknown7DCC & 2)) {
                Unknown7DCC |= 2;
                event |= 1;
            }
            break;
        case 1:
            if (!(Unknown7DCC & 4)) {
                Unknown7DCC |= 4;
                event |= 2;
            }
            break;
        case 2:
            if (!(Unknown7DCC & 8)) {
                Unknown7DCC |= 8;
                event |= 2;
            }
            break;
        case 3:
            event |= 4;
            break;
        case 4:
            event |= 8;
            break;
        case 5:
            event |= 0x10;
            break;
        case 6:
            event |= 0x20;
            break;
        case 7:
            event |= 0x40;
            break;
        }
        int which = 1;
        func_00230388(event, func_002309A8(this), which);
        func_00228BD8(this, 0, 0, 0, 0, 0.0f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_002314E0__FP8cBXAudioi);
#ifdef SKIP_ASM
void func_002314E0(cBXAudio* audio, int index)
{
    int which = D_003A2750[index];
    func_00230400(which, func_002309A8(audio));
    func_00228BD8(audio, 0, 0, 0, 0, 0.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00231548__FP8cBXAudio);
#ifdef SKIP_ASM
int func_00231800(cBXAudio* audio);
int func_00231AF8(cBXAudio* audio);

// Introduces the riders once, before a race or a show-off.
int func_00231548(cBXAudio* audio)
{
    if (audio->Unknown7DCC & 1) {
        return 0;
    }
    if (audio->ReplayMode()) {
        return 0;
    }
    switch (D_0032DE8C) {
    case 2:
    case 4:
        return func_00231800(audio);
    case 3:
    case 5:
        return func_00231AF8(audio);
    case 6:
    case 7:
    default:
        return 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_002315E0__FP8cBXAudioi);

INCLUDE_ASM("_Unknown/tu_002307F0", func_00231800__FP8cBXAudio);

INCLUDE_ASM("_Unknown/tu_002307F0", func_00231AF8__FP8cBXAudio);
#ifdef SKIP_ASM
int func_002315E0(cBXAudio* audio, int id);

// 97.0%, see doc/problematic_functions.md
int func_00231AF8(cBXAudio* audio)
{
    if (audio->Unknown7DCC & 1) {
        return 0;
    }
    if (audio->ReplayMode()) {
        return 0;
    }
    tAIUnknownTable* table = &D_0032B390;
    tAIUnknownRoster* roster = &table->Roster;
    if (roster->Count < 2) {
        return 0;
    }
    int id = roster->Entries[0].Unknown65;
    int place = func_0016BAA8(*reinterpret_cast<int*>(&table->Unknown3264[0xAC]), roster->Unknown31C);
    int medal = 0;
    switch (place) {
    case 0:
        medal = 8;
        break;
    case 1:
        medal = 4;
        break;
    case 2:
        medal = 2;
        break;
    default:
        medal = 1;
        break;
    }
    int language = func_002309A8(audio);
    int record = func_002315E0(audio, id) & 0x3C0;
    audio->func_00228D10(0);
    func_00230500(medal, 3, language, record, 0x11, 1);
    func_00228BD8(audio, 0, 0, 0, 0, 0.0f);
    audio->Unknown7DCC |= 1;
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00231C50);

INCLUDE_ASM("_Unknown/tu_002307F0", func_00231FF8);

INCLUDE_ASM("_Unknown/tu_002307F0", func_00232240__FP8cBXAudioi);
#ifdef SKIP_ASM
// 99.4%, see doc/problematic_functions.md
void func_00232240(cBXAudio* audio, int seconds)
{
    if (!func_00231548(audio)) {
        int language = func_002309A8(audio);
        int event = 1;
        int which = 1;
        switch (D_0032DE8C) {
        case 2:
        case 4:
            event |= 0x10;
            if (seconds < 10) {
                which = 5;
            }
            break;
        case 3:
            event |= 2;
        case 5:
            event |= 8;
            if (seconds < 5) {
                which = 3;
            }
            break;
        case 6:
        case 7:
            break;
        }
        func_002301C8(event, which, language);
        func_00228BD8(audio, 0, 0, 0, 0, 0.0f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00232330);

INCLUDE_ASM("_Unknown/tu_002307F0", func_00232498);

INCLUDE_ASM("_Unknown/tu_002307F0", func_00233138__FPiiii);
#ifdef SKIP_ASM
void func_00233138(int* mask, int round, int place, int mode)
{
    switch (mode) {
    case 2:
    case 4:
        switch (round) {
        case 0:
            *mask = 2;
            break;
        case 1:
            *mask = 4;
            break;
        case 2:
            if (place == 5) {
                *mask = 0x10;
            } else {
                *mask = 8;
            }
            break;
        default:
            *mask = 0;
            break;
        }
        if (mode == 4) {
            *mask |= 0x200;
        }
        break;
    case 3:
    case 5:
        if (place == 6) {
            *mask = 0x40;
        } else {
            *mask = 0x20;
        }
        if (mode == 5) {
            *mask |= 0x400;
        }
        break;
    case 6:
        *mask = 2;
        break;
    case 7:
    default:
        *mask = 0;
        break;
    }
    *mask |= 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00233220);

INCLUDE_ASM("_Unknown/tu_002307F0", func_002333E0__FP8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void func_002333E0(cBXAudio* audio, cBoarder* rider)
{
    if (rider->Unknown418 < 0 &&
        func_00235D58(audio, 4) &&
        D_0032DE8C != 6 &&
        !audio->ReplayMode()) {
        func_0022E8C0();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00233448__FP8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void func_00233448(cBXAudio* audio, cBoarder* rider)
{
    if (rider->Unknown418 < 0 &&
        func_00235D58(audio, 0x17) &&
        D_0032DE8C != 6 &&
        !audio->ReplayMode()) {
        func_0022F0A0();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_002334B0__FP8cBXAudio);

INCLUDE_ASM("_Unknown/tu_002307F0", func_002336B8__8cBXAudioP8cBoarderT1);
#ifdef SKIP_ASM
void cBXAudio::func_002336B8(cBoarder* rider, cBoarder* opponent)
{
    if (rider->Unknown418 < 0 &&
        !ReplayMode() &&
        D_0032DE8C != 6 &&
        func_00235D58(this, 0x11) &&
        opponent->Unknown41C == 1) {
        func_0022F128();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00233740__FP8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void func_00233740(cBXAudio* audio, cBoarder* rider)
{
    if (rider->Unknown418 < 0 &&
        !audio->ReplayMode() &&
        D_0032DE8C != 6 &&
        func_00235D58(audio, 0x12) &&
        rider == audio->GetFocusRider(-1)) {
        func_0022F2F8();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_002337C8__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
// 82.5%, see doc/problematic_functions.md
void cBXAudio::func_002337C8(cBoarder* rider)
{
    if (rider->Unknown418 < 0 &&
        !ReplayMode() &&
        D_0032DE8C != 6 &&
        func_00235D58(this, 0x13) &&
        rider == GetFocusRider(-1) &&
        rider->Unknown5820.Unknown88 < 6) {
        func_0022F068();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00233858__FP8cBXAudioP8cBoarderT1);
#ifdef SKIP_ASM
void func_00233858(cBXAudio* audio, cBoarder* rider, cBoarder* opponent)
{
    if (opponent->Unknown418 < 0 &&
        !audio->ReplayMode() &&
        D_0032DE8C != 6 &&
        func_00235D58(audio, 0x14) &&
        rider == audio->GetFocusRider(-1)) {
        int relation = func_00167E00(D_003352B4, rider->Unknown464->Unknown38, opponent->Unknown464->Unknown38);
        int mood = 0;
        switch (relation) {
        case 0:
            mood = 1;
            break;
        case 2:
            mood = 2;
            break;
        case 1:
            mood = 4;
            break;
        }
        func_0022F160(mood);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00233950__FP8cBXAudioP8cBoarderi);
#ifdef SKIP_ASM
// 98.0%, see doc/problematic_functions.md
void func_00233950(cBXAudio* audio, cBoarder* rider, int which)
{
    if (rider->Unknown418 < 0 &&
        !audio->ReplayMode() &&
        D_0032DE8C != 6 &&
        func_00235D58(audio, 0x15) &&
        !(rider->Unknown150.Vector.Z < 1341.12f) &&
        rider == audio->GetFocusRider(-1)) {
        func_0022EC40(which == 1 ? 2 : 1);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00233A18__FP8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void func_00233A18(cBXAudio* audio, cBoarder* rider)
{
    if (rider->Unknown418 < 0 &&
        !audio->ReplayMode() &&
        D_0032DE8C != 6 &&
        rider == audio->GetFocusRider(-1) &&
        audio->Unknown6E50 &&
        func_00235D58(audio, 0x16)) {
        func_0022F200();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00233AB0__FPiii);
#ifdef SKIP_ASM
// The bit mask for the count + 1'th trick of kind `kind`.
void func_00233AB0(int* mask, int count, int kind)
{
    count++;
    switch (kind) {
    case 0:
        *mask = 1;
        if (count == 6) {
            *mask = 0x101;
        }
        *mask |= 0x400000;
        break;
    case 1:
        *mask = 2;
        if (count == 1) {
            *mask = 0x22;
        }
        *mask |= 0x400000;
        break;
    case 2:
        *mask = 0x400004;
        break;
    case 3:
        *mask = 8;
        break;
    case 4:
        *mask = 0x2000;
        break;
    case 5:
        *mask = 0x4010;
        if (count == 1) {
            *mask = 0x4090;
        }
        break;
    default:
        *mask = 0;
        break;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00233B70__FP8cBoarder);
#ifdef SKIP_ASM
int func_00233B70(cBoarder* rider)
{
    int size;
    if (rider->Unknown464->Unknown74 >= 5) {
        size = 9;
    } else if (rider->Unknown464->Unknown74 >= 2) {
        size = 0xA;
    } else {
        size = 0xC;
    }
    return size;
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00233BA0__FP8cBXAudioP8cBoarderii);
#ifdef SKIP_ASM
// 96.3%, see doc/problematic_functions.md
void func_00233BA0(cBXAudio* audio, cBoarder* rider, int count, int kind)
{
    if (rider->Unknown418 < 0 &&
        func_00235D58(audio, 6) &&
        D_0032DE8C != 6 &&
        !audio->ReplayMode() &&
        D_00337C58->Unknown730->Unknown1C->Unknown88 >= 2 &&
        rider == audio->GetFocusRider(-1)) {
        int player = 0;
        if (reinterpret_cast<cBoarder*>(D_00337C58->Unknown730->Views[0].Unknown14) == rider) {
            player = 1;
        } else if (reinterpret_cast<cBoarder*>(D_00337C58->Unknown730->Views[1].Unknown14) == rider) {
            player = 2;
        }
        int trick;
        func_00233AB0(&trick, count, kind);
        func_0022EF28(player, trick, func_00233B70(rider));
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00233CB8__FP8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
// 80.1%, see doc/problematic_functions.md
void func_00233CB8(cBXAudio* audio, cBoarder* rider)
{
    if (rider->Unknown418 < 0 &&
        func_00235D58(audio, 7) &&
        D_0032DE8C != 6 &&
        !audio->ReplayMode() &&
        rider == audio->GetFocusRider(-1)) {
        func_0022EB30();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00233D38__FP8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void func_00233D38(cBXAudio* audio, cBoarder* rider)
{
    if (rider->Unknown418 < 0 && !audio->ReplayMode()) {
        tAIUnknownTable* table = &D_0032B390;
        tAIUnknownRoster* roster = &table->Roster;
        if (roster->Unknown320 != 6 && rider == audio->GetFocusRider(-1)) {
            if (func_00235D58(audio, 8)) {
                func_0022EBB8(func_00233B70(rider));
            }
            if (func_00235D58(audio, 0x10) && (roster->Unknown320 == 5 || roster->Unknown320 == 3)) {
                func_0022F270(2);
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00233E10__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::func_00233E10(cBoarder* rider)
{
    if (rider->Unknown418 < 0 &&
        func_00235D58(this, 9) &&
        D_0032DE8C != 6 &&
        !ReplayMode()) {
        func_0022EE38(1);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00233E78__FP8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void func_00233E78(cBXAudio* audio, cBoarder* rider)
{
    if (rider->Unknown418 < 0 &&
        func_00235D58(audio, 0xA) &&
        D_0032DE8C != 6 &&
        !audio->ReplayMode()) {
        func_0022ECE0(2);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00233EE0__8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void cBXAudio::func_00233EE0(cBoarder* rider)
{
    if (rider->Unknown418 < 0 && !ReplayMode()) {
        tAIUnknownTable* table = &D_0032B390;
        tAIUnknownRoster* roster = &table->Roster;
        if (roster->Unknown320 != 6 && rider->Unknown41C == 1) {
            Unknown6E6C[rider->Unknown38]++;
            if (rider == GetFocusRider(-1) && func_00235D58(this, 0xB) && roster->Unknown320 >= 2 &&
                roster->Unknown320 < 6) {
                func_0022ED30(1, (1 << (Unknown6E6C[rider->Unknown38] + 1)) | 1);
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00233FF0__FP8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void func_00233FF0(cBXAudio* audio, cBoarder* rider)
{
    if (rider->Unknown418 < 0 &&
        func_00235D58(audio, 0xC) &&
        D_0032DE8C != 6 &&
        !audio->ReplayMode()) {
        func_0022EDC8();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00234058__FP8cBXAudio);
#ifdef SKIP_ASM
void func_00234058(cBXAudio* audio)
{
    if (func_00235D58(audio, 0xD) &&
        D_0032DE8C != 6 &&
        !audio->ReplayMode()) {
        func_0022EE00();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_002340B8);

INCLUDE_ASM("_Unknown/tu_002307F0", func_00234308);

INCLUDE_ASM("_Unknown/tu_002307F0", func_00234558__FP8cBXAudioP8cBoarderi);
#ifdef SKIP_ASM
void func_00234558(cBXAudio* audio, cBoarder* rider, int which)
{
    if (!audio->ReplayMode() &&
        rider->Unknown418 < 0 &&
        rider->Unknown41C == 1 &&
        D_0032DE8C != 6 &&
        func_00235D58(audio, 0xE)) {
        int parameter = 0;
        switch (which) {
        case 1:
            parameter = 2;
            break;
        case 0:
        default:
            parameter |= 1;
            break;
        }
        func_0022F1B0(parameter);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00234610__FP8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void func_00234610(cBXAudio* audio, cBoarder* rider)
{
    if (!audio->ReplayMode() &&
        rider->Unknown418 < 0 &&
        rider->Unknown41C == 1 &&
        D_0032DE8C != 6 &&
        func_00235D58(audio, 0xF)) {
        func_0022F238();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00234698__FP8cBoarder);
#ifdef SKIP_ASM
// The rider's character as the speaker of a sentence.
int func_00234698(cBoarder* rider)
{
    switch (static_cast<unsigned char>(rider->Unknown464->Unknown64)) {
    case 0:
        return 0x40;
    case 1:
        return 0x10;
    case 2:
        return 0x20;
    case 3:
        return 1;
    case 4:
        return 2;
    case 5:
        return 8;
    case 6:
        return 0x400;
    case 7:
        return 4;
    case 8:
        return 0x100;
    case 9:
        return 0x800;
    case 10:
        return 0x80;
    case 11:
        return 0x200;
    default:
        return 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00234730__FP8cBoarder);
#ifdef SKIP_ASM
// The rider's character as the one spoken to.
int func_00234730(cBoarder* rider)
{
    switch (static_cast<unsigned char>(rider->Unknown464->Unknown64)) {
    case 0:
        return 0x40;
    case 1:
        return 0x10;
    case 2:
        return 0x20;
    case 3:
        return 1;
    case 4:
        return 2;
    case 5:
        return 8;
    case 6:
        return 0x400;
    case 7:
        return 4;
    case 8:
        return 0x100;
    case 9:
        return 0x800;
    case 10:
        return 0x80;
    case 11:
        return 0x200;
    default:
        return 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_002347C8);

INCLUDE_ASM("_Unknown/tu_002307F0", func_00234BB8__FP8cBXAudioi);
#ifdef SKIP_ASM
// Stops the riders' channel if `speaker` is the one speaking; whether the channel is free.
int func_00234BB8(cBXAudio* audio, int speaker)
{
    int handle = func_0022A278(audio, func_00228E10(audio, 1));
    if (handle < 0) {
        return 1;
    }
    cBankMonitorInstance* instance = audio->BANKMONITOR_GetHandle(handle, static_cast<eMonitorType>(3));
    if (instance && reinterpret_cast<int>(instance->mPtr) == speaker) {
        audio->func_00228D10(1);
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00234C38__FP8cBXAudioP8cBoarderT1);
#ifdef SKIP_ASM
// 98.0%, see doc/problematic_functions.md
int func_00234C38(cBXAudio* audio, cBoarder* rider, cBoarder* opponent)
{
    int relation = func_00167E00(D_003352B4, rider->Unknown464->Unknown38, opponent->Unknown464->Unknown38);
    int result = 0;
    switch (relation) {
    case 0:
    case 1:
        if ((rider->Unknown118 && rider->Unknown120 == opponent->Unknown460) ||
            rider->Slots[opponent->Unknown460].Unknown00 > 60.0f) {
            result = 1;
        }
        break;
    case 2:
        result = 1;
        break;
    }
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00234D00);

INCLUDE_ASM("_Unknown/tu_002307F0", func_00234F68__FP8cBXAudioP8cBoarderT1);
#ifdef SKIP_ASM
// One rider talks to another.
void func_00234F68(cBXAudio* audio, cBoarder* rider, cBoarder* opponent)
{
    if (rider->Unknown418 < 0 && opponent->Unknown418 < 0 && audio->func_00228958(1)) {
        cBoarder* focus = audio->GetFocusRider(-1);
        if (rider->Unknown41C == 1 || opponent->Unknown41C == 1 || rider == focus || opponent == focus) {
            int view = audio->CameraInRange(static_cast<const t4Vector&>(rider->Unknown140), D_00343998);
            if (view >= 0 && view == audio->CameraInRange(static_cast<const t4Vector&>(opponent->Unknown140), D_00343998)) {
                func_0022F330(func_00234698(rider), func_00234730(opponent));
                func_00228BD8(audio, 1, &rider->Unknown140, 0, static_cast<unsigned char>(rider->Unknown464->Unknown64), 0.0f);
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00235090__FP8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void func_00235090(cBXAudio* audio, cBoarder* rider)
{
    if (rider->Unknown418 < 0) {
        func_00234BB8(audio, static_cast<unsigned char>(rider->Unknown464->Unknown64));
        func_00234BB8(audio, 12);
        if (audio->func_00228958(1) && audio->CameraInRange(static_cast<const t4Vector&>(rider->Unknown140), D_00343998) >= 0) {
            int speaker = func_00234698(rider);
            int which = 0x40;
            if (BXrand() & 1) {
                func_0022F620(speaker, which);
            } else {
                func_0022F680(speaker, which);
            }
            func_00228BD8(audio, 1, &rider->Unknown140, 0, 13, 0.0f);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00235170__FP8cBXAudioP8cBoarderi);
#ifdef SKIP_ASM
// 98.6%, see doc/problematic_functions.md
void func_00235170(cBXAudio* audio, cBoarder* rider, int which)
{
    if (rider->Unknown418 < 0 && !(rider->Unknown57B0.Unknown44 < 3.0f) &&
        (rider->Unknown41C == 1 || audio->GetFocusRider(-1) == rider) && rider->Unknown418 < 0 && audio->func_00228958(1)) {
        int speaker = func_00234698(rider);
        if (audio->CameraInRange(static_cast<const t4Vector&>(rider->Unknown140), D_00343998) >= 0) {
            switch (which) {
            case 0:
                func_0022F730(speaker);
                break;
            case 1:
                func_0022F6E0(speaker);
                break;
            }
            func_00228BD8(audio, 1, &rider->Unknown140, 0, static_cast<unsigned char>(rider->Unknown464->Unknown64), 0.0f);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00235298__FP8cBXAudioP8cBoarderf);
#ifdef SKIP_ASM
// 95.3%, see doc/problematic_functions.md
void func_00235298(cBXAudio* audio, cBoarder* rider, float amount)
{
    if (rider->Unknown418 < 0 && (rider->Unknown41C == 1 || audio->GetFocusRider(-1) == rider) && audio->func_00228958(1)) {
        int speaker = func_00234698(rider);
        if (audio->CameraInRange(static_cast<const t4Vector&>(rider->Unknown140), D_00343998) >= 0) {
            if (amount >= 0.65f) {
                func_0022F7D0(speaker);
            } else {
                func_0022F780(speaker);
            }
            func_00228BD8(audio, 1, &rider->Unknown140, 0, static_cast<unsigned char>(rider->Unknown464->Unknown64), 0.0f);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00235398__FP8cBXAudioP8cBoarderi);
#ifdef SKIP_ASM
void func_00235398(cBXAudio* audio, cBoarder* rider, int which)
{
    if (rider->Unknown418 < 0) {
        func_00234BB8(audio, static_cast<unsigned char>(rider->Unknown464->Unknown64));
        if (audio->func_00228958(1) && audio->CameraInRange(static_cast<const t4Vector&>(rider->Unknown140), D_00343998) >= 0) {
            if (which) {
                func_0022F5D0(func_00234698(rider));
                func_00228BD8(audio, 1, &rider->Unknown140, 0, 13, 0.0f);
            } else {
                func_00235090(audio, rider);
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00235468__FP8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
void func_00235468(cBXAudio* audio, cBoarder* rider)
{
    if (rider->Unknown418 < 0 && (rider->Unknown41C == 1 || audio->GetFocusRider(-1) == rider) && audio->func_00228958(1)) {
        int speaker = func_00234698(rider);
        if (audio->CameraInRange(static_cast<const t4Vector&>(rider->Unknown140), D_00343998) >= 0) {
            func_0022F820(speaker);
            func_00228BD8(audio, 1, &rider->Unknown140, 0, static_cast<unsigned char>(rider->Unknown464->Unknown64), 0.0f);
        }
    }
}
#endif

void func_00235528()
{
}

INCLUDE_ASM("_Unknown/tu_002307F0", func_00235530__Fi);
#ifdef SKIP_ASM
// Queues the handle of a tutorial sentence.
void func_00235530(int handle)
{
    Push(D_00343050->Unknown7DD4, handle);
    func_00228BB0(D_00343050, 1, 0);
    D_00343050->Unknown7DD8 = 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_002355C8__8cBXAudio);
#ifdef SKIP_ASM
void cBXAudio::func_002355C8()
{
    if (!Unknown6E64) {
        Unknown6E64 = 1;
        cCircBuffer* buffer = new ("CharScriptSampleHandles", 0x10) cCircBuffer;
        buffer->ArraySize = 20;
        buffer->Head = 0;
        buffer->Tail = 0;
        buffer->Array = new ("CircFIFOBuff", 0) int[20];
        Unknown7DD4 = buffer;
        func_00228D10(1);
    }
}
#endif
