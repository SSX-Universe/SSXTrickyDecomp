#include "common.h"
#include "_Unknown/tu_002307F0.h"
#include "ai/ai.h"
#include "bx/appman.h"
#include "bx/bxutil.h"
#include "main/gamedata.h"
#include "main/lessonman.h"
#include "realmem.h"
#include "sound/fileparser.h"
#include "stdio.h"
#include "string.h"

#ifdef SKIP_ASM
int func_00231548(cBXAudio* audio);
int func_00231800(cBXAudio* audio);
int func_00231AF8(cBXAudio* audio);
int func_002315E0(cBXAudio* audio, int id);
int func_00234698(cBoarder* rider);
int func_00234730(cBoarder* rider);
int func_00234C38(cBXAudio* audio, cBoarder* rider, cBoarder* opponent);
void func_00235090(cBXAudio* audio, cBoarder* rider);
#endif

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

INCLUDE_ASM("_Unknown/tu_002307F0", func_00230A00__FP8cBXAudioPCc);
#ifdef SKIP_ASM
// Reads the narrator's lines from its script: the section `name`, then the one of the language.
// 96.2%, see doc/problematic_functions.md
void func_00230A00(cBXAudio* audio, const char* name)
{
    cCircBuffer* buffer = new ("NarrSpeechBreakpoints", 0) cCircBuffer;
    buffer->ArraySize = 10;
    buffer->Head = 0;
    buffer->Tail = 0;
    buffer->Array = new ("CircFIFOBuff", 0) int[10];
    audio->Unknown7DBC = buffer;
    audio->Unknown7DC0 = new ("NarrSpeechSamples", 0) tAudioUnknown7C[15];
    audio->Unknown7DC4 = 0;
    func_002CC938(audio->Unknown7DC0, 15 * sizeof(tAudioUnknown7C));
    FileParser parser(D_0034399C, 0x10);
    for (int pass = 0; pass < 2; pass++) {
        const char* suffixes[5] = {"_ENG", "_ENG", "_GER", "_FRE", "_JAP"};
        char localName[0x40];
        const char* section = 0;
        parser.mCursor = parser.mStart;
        switch (pass) {
        case 0:
            section = name;
            break;
        case 1:
            sprintf(localName, "%s%s", name, suffixes[D_00337C58->Unknown58]);
            section = localName;
            break;
        }
        if (parser.FindSection(section)) {
            while (!parser.IsEOF()) {
                tAudioUnknown7C* line = &audio->Unknown7DC0[audio->Unknown7DC4++];
                int count = 0;
                char* id = parser.GetName();
                sscanf(id, "%d", &line->Unknown00);
                char value[0x400];
                parser.AssignString(id, value);
                int length = func_002FD260(value) + 1;
                char token[0x40];
                int used = 0;
                for (int i = 0; i < length; i++) {
                    char c = value[i];
                    if (c == ' ' || c == '\t') {
                        continue;
                    }
                    if (c == ',' || c == 0) {
                        if (used == 1 && (token[0] == 'b' || token[0] == 'B')) {
                            line->Unknown04[count] = -1;
                        } else {
                            token[used] = 0;
                            sscanf(token, "%d", &line->Unknown04[count]);
                        }
                        count++;
                        used = 0;
                    } else {
                        token[used++] = c;
                    }
                }
                line->Unknown04[count] = 0;
            }
        }
    }
}
#endif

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
        const int language = func_002309A8(audio);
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

INCLUDE_ASM("_Unknown/tu_002307F0", func_002310C8__FP8cBXAudioP8cBoarderi);
#ifdef SKIP_ASM
// Tells whom a rider likes or dislikes, or that there is nobody.
void func_002310C8(cBXAudio* audio, cBoarder* rider, int kind)
{
    if (D_0032B390.Roster.Unknown320 == 4 && D_0032B390.func_001635B0() == 0) {
        int track = func_00230910() | 0x400;
        const int speaker = func_002307F0(static_cast<unsigned char>(rider->Unknown464->Unknown64));
        const int language = func_002309A8(audio);
        int others = 0;
        switch (kind) {
        case 0:
            others = 0x2000;
            break;
        case 1:
            for (int i = 0; i < 12; i++) {
                if (func_00167E00(D_003352B4, rider->Unknown464->Unknown38, i) == 2) {
                    others |= func_00230880(i);
                }
            }
            break;
        case 2:
            for (int i = 0; i < 12; i++) {
                if (func_00167E00(D_003352B4, rider->Unknown464->Unknown38, i) == 1) {
                    others |= func_00230880(i);
                }
            }
            break;
        }
        func_0022FF28(track, others, speaker, language);
        func_00228BD8(audio, 0, 0, 0, 1, 0.0f);
    }
}
#endif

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
#ifdef SKIP_ASM
// What is worth saying about the results of the rider with character id.
// 98.5%, see doc/problematic_functions.md
int func_002315E0(cBXAudio* audio, int id)
{
    int result = 0;
    tAIUnknownTable* table = &D_0032B390;
    tAIUnknownRoster* roster = &table->Roster;
    tAudioUnknown498* results = reinterpret_cast<tAudioUnknown498*>(table->Unknown3264);
    for (int i = 0; i < roster->Count; i++) {
        if (roster->Entries[i].Unknown65 == id) {
            tAudioUnknownBC* rider = &results->Unknown30[i];
            int low = 0;
            int high = 0;
            int first = 0;
            int second = 0;
            if (roster->Unknown31C == 0) {
                low = 30000;
                high = 90000;
                first = 5;
                second = 10;
            }
            if (roster->Unknown31C == 1) {
                low = 25000;
                high = 75000;
                first = 4;
                second = 8;
            }
            if (roster->Unknown31C == 3) {
                low = 27000;
                high = 81000;
                first = 4;
                second = 9;
            }
            if (roster->Unknown31C == 11) {
                low = 34500;
                high = 103500;
                first = 5;
                second = 11;
            }
            if (roster->Unknown31C == 6) {
                low = 7715;
                high = 23145;
                first = 1;
                second = 2;
            }
            if (roster->Unknown31C == 8) {
                low = 32000;
                high = 96000;
                first = 5;
                second = 10;
            }
            if (roster->Unknown31C == 2) {
                low = 38500;
                high = 115500;
                first = 6;
                second = 12;
            }
            if (roster->Unknown31C == 5) {
                low = 21000;
                high = 63000;
                first = 3;
                second = 7;
            }
            if (roster->Unknown31C == 9) {
                low = 7715;
                high = 23145;
                first = 1;
                second = 2;
            }
            if (roster->Unknown31C == 4) {
                low = 32000;
                high = 96000;
                first = 5;
                second = 10;
            }
            if (roster->Unknown31C == 7) {
                low = 7715;
                high = 23145;
                first = 1;
                second = 2;
            }
            if (rider->Unknown6C <= low) {
                result |= 0x10C;
            }
            if (rider->Unknown6C >= high) {
                result |= 0x230;
            }
            if (rider->Unknown18 >= first) {
                result |= 0x240;
            }
            if (rider->Unknown1C >= second) {
                result |= 0x280;
            }
            if (rider->Unknown48 == 0) {
                result |= 0x101;
            }
            if (rider->Unknown48 >= 2) {
                result |= 0x202;
            }
            if (result == 0) {
                result |= 0x300;
            }
        }
    }
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00231800__FP8cBXAudio);
#ifdef SKIP_ASM
// Introduces the first player's rider and its place.
// 97.1%, see doc/problematic_functions.md
int func_00231800(cBXAudio* audio)
{
    if (audio->Unknown7DCC & 1) {
        return 0;
    }
    if (audio->ReplayMode()) {
        return 0;
    }
    int place = -1;
    int id = -1;
    tAIUnknownTable* table = &D_0032B390;
    tAIUnknownRoster* roster = &table->Roster;
    tAudioUnknown498* results = reinterpret_cast<tAudioUnknown498*>(table->Unknown3264);
    for (int i = 0; i < roster->Count; i++) {
        int current = roster->Entries[results->Unknown00[i]].Unknown65;
        if (current >= 0) {
            place = i;
            id = current;
            break;
        }
    }
    int position = 0;
    if (place != 0 && place == roster->Count - 1) {
        position = 0x20;
    } else {
        switch (place) {
        case 0:
            position = 1;
            break;
        case 1:
            position = 2;
            break;
        case 2:
            position = 4;
            break;
        case 3:
            position = 8;
            break;
        case 4:
            position = 0x10;
            break;
        }
    }
    int known = 1;
    int character;
    for (int i = 0; (character = D_0032ECA0[i].Unknown0) >= 0; i++) {
        if (character == id) {
            known = 2;
            break;
        }
    }
    known |= 4;
    const int language = func_002309A8(audio);
    const int record = func_002315E0(audio, id);
    func_0022FFB0(position, known, language, record, 1);
    if (D_0032B390.Roster.Unknown320 == 4 && D_0032B390.func_001635B0() == 2) {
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
        func_002300C8(medal, 2, language, record, 1);
    }
    func_00228BD8(audio, 0, 0, 0, 0, 0.0f);
    audio->Unknown7DCC |= 1;
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00231AF8__FP8cBXAudio);
#ifdef SKIP_ASM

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
    if (roster->Count >= 2) {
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
    const int language = func_002309A8(audio);
    int record = func_002315E0(audio, id) & 0x3C0;
    audio->func_00228D10(0);
    func_00230500(medal, 3, language, record, 0x11, 1);
    func_00228BD8(audio, 0, 0, 0, 0, 0.0f);
    audio->Unknown7DCC |= 1;
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00231C50__FP8cBXAudio);
#ifdef SKIP_ASM
// Sums up the race once it is over.
// 91.7%, see doc/problematic_functions.md
void func_00231C50(cBXAudio* audio)
{
    if (audio->Unknown7DCC & 0x10) {
        return;
    }
    audio->Unknown7DCC |= 0x10;
    if (func_00231548(audio)) {
        func_00230610(2);
        func_00228BD8(audio, 0, 0, 0, 0, 0.0f);
    }
    const int language = func_002309A8(audio);
    int kind = 2;
    tAIUnknownTable* table = &D_0032B390;
    tAIUnknownRoster* roster = &table->Roster;
    tAudioUnknown498* results = reinterpret_cast<tAudioUnknown498*>(table->Unknown3264);
    if (roster->Unknown320 == 4) {
        int id = -1;
        int found = 0;
        for (int i = 0; i < D_0032B390.Roster.Count; i++) {
            int current = roster->Entries[results->Unknown00[i]].Unknown65;
            if (current >= 0) {
                if (id <= -1) {
                    id = current;
                }
                if (i < D_0032B390.Roster.Count / 2) {
                    found = 1;
                    break;
                }
            }
        }
        if (found) {
            int round = D_0032B390.func_001635B0();
            int next = 1;
            switch (round) {
            case 0:
                next = 3;
                break;
            case 1:
                next = 9;
                break;
            case 2:
                next = 4;
                break;
            }
            func_00230240(0xB, next, language, kind);
            func_00228BD8(audio, 0, 0, 0, 0, 0.0f);
            int best = 0;
            int player = 0;
            for (int i = 0; i < D_0032B390.Roster.Count; i++) {
                if (D_0032B390.Roster.Entries[i].Unknown65 >= 0) {
                    player += D_0032B390.Roster.Entries[i].Unknown65 < id;
                }
            }
            int count = round != 2 ? D_0032B390.Roster.Count / 2 : D_0032B390.Roster.Count;
            int most = 2;
            for (int i = 0; i < count; i++) {
                int entry = results->Unknown00[i];
                int value = results->Unknown30[entry].UnknownB4[player];
                if (value >= most) {
                    most = value;
                    best = func_002307F0(D_0032B390.Roster.Entries[entry].Unknown38);
                }
            }
            if (best) {
                if (!audio->func_00228958(0)) {
                    func_00230610(2);
                    func_00228BD8(audio, 0, 0, 0, 0, 0.0f);
                }
                func_00230168(best, language);
                func_00228BD8(audio, 0, 0, 0, 0, 0.0f);
            }
        }
    } else if (roster->Unknown320 == 5) {
        if (func_0016BAA8(results->Unknown30[0].Unknown7C, roster->Unknown31C) != 3) {
            func_00230240(0x11, 4, language, kind);
            func_00228BD8(audio, 0, 0, 0, 0, 0.0f);
        }
    }
    func_00228BD8(audio, 0, 0, 0, 0, 0.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00231FF8__FP8cBXAudio);
#ifdef SKIP_ASM
// Tells the crowd's favour before the race: how many of the others like or dislike the first player's rider.
// 97.0%, see doc/problematic_functions.md
void func_00231FF8(cBXAudio* audio)
{
    func_00228BD8(audio, 0, 0, 0, 0, 0.0f);
    tAIUnknownTable* table = &D_0032B390;
    tAIUnknownRoster* roster = &table->Roster;
    if ((roster->Unknown320 == 4 || roster->Unknown320 == 2) && table->func_00164288() < 2) {
        if (!audio->func_00228958(0)) {
            func_00230610(2);
            func_00228BD8(audio, 0, 0, 0, 0, 0.0f);
        }
        const int language = func_002309A8(audio);
        int id = static_cast<signed char>(*table->func_00164318(0));
        int entry = -1;
        for (int i = 0; i < roster->Count; i++) {
            if (roster->Entries[i].Unknown65 == id) {
                entry = i;
                break;
            }
        }
        int friends = 0;
        int enemies = 0;
        for (int i = 0; i < roster->Count; i++) {
            if (roster->Entries[i].Unknown65 == -1) {
                float feeling = static_cast<signed char>(roster->Entries[i].Unknown1F[1 + entry * 4]);
                if (feeling > 80.0f) {
                    friends++;
                } else if (feeling <= 20.0f) {
                    enemies++;
                }
            }
        }
        int mood = 0;
        if (friends >= 2) {
            if (enemies >= 2) {
                mood = 0x10;
            }
            mood |= 4;
        } else if (friends == 0) {
            mood = 2;
        }
        if (enemies >= 2) {
            mood |= 1;
        } else if (enemies == 0) {
            mood |= 8;
        }
        func_002306C0(mood, language);
        func_00228BD8(audio, 0, 0, 0, 0, 0.0f);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00232240__FP8cBXAudioi);
#ifdef SKIP_ASM
void func_00232240(cBXAudio* audio, int seconds)
{
    if (!func_00231548(audio)) {
        const int language = func_002309A8(audio);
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

INCLUDE_ASM("_Unknown/tu_002307F0", func_00232330__FP8cBXAudio);
#ifdef SKIP_ASM
// 90.0%, see doc/problematic_functions.md
void func_00232330(cBXAudio* audio)
{
    if (func_00231548(audio)) {
        func_00230610(2);
        func_00228BD8(audio, 0, 0, 0, 0, 0.0f);
    }
    const int language = func_002309A8(audio);
    int count = D_003353F8;
    for (int i = 0; i < count; i++) {
        if (D_00335400[i].Unknown4 < 0) {
            continue;
        }
        if (D_00335400[i].Unknown4 < 3) {
            int track = 0;
            switch (D_00335400[i].Unknown8) {
            case 0:
                track = 0x10;
                break;
            case 1:
                track = 2;
                break;
            case 2:
                track = 8;
                break;
            case 3:
                track = 4;
                break;
            case 4:
                track = 1;
                break;
            case 5:
                track = 0x40;
                break;
            case 6:
                track = 0x80;
                break;
            case 7:
                track = 0x200;
                break;
            case 8:
                track = 0x20;
                break;
            case 11:
                track = 0x100;
                break;
            }
            func_002302C8(track, language);
        }
    }
    func_00228BD8(audio, 0, 0, 0, 0, 0.0f);
}
#endif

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

INCLUDE_ASM("_Unknown/tu_002307F0", func_00233220__FP8cBXAudioP8cBoarderii);
#ifdef SKIP_ASM
void func_00233220(cBXAudio* audio, cBoarder* rider, int kind, int value)
{
    if (rider && rider->Unknown418 < 0 && D_0032DE8C != 6 && D_0032DE8C != 1 && rider == audio->GetFocusRider(-1) &&
        !audio->ReplayMode() && func_00235D58(audio, 3)) {
        int event = 0;
        switch (kind) {
        case 12:
            switch (value) {
            case 2:
                event |= 8;
                break;
            case 3:
                event |= 0x10;
                break;
            case 5:
                event |= 0x20;
                break;
            }
            break;
        case 11:
            event |= 4;
            break;
        case 16:
            event |= 1;
            break;
        case 4:
            event |= 0x40;
            break;
        case 0:
        case 1:
        case 2:
        case 3:
            break;
        }
        if (event) {
            func_0022F0D8(event);
        }
        if (kind == 14 || kind == 15) {
            int amount = 0;
            switch (value) {
            case 0:
                break;
            case 1:
                amount = 1;
                break;
            case 2:
                amount = 2;
                break;
            case 3:
                amount = 4;
                break;
            default:
                amount |= 8;
                break;
            }
            func_0022EC90(amount);
        }
    }
}
#endif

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
#ifdef SKIP_ASM
// Announces the event and the track.
// 95.9%, see doc/problematic_functions.md
void func_002334B0(cBXAudio* audio)
{
    if (!func_00235D58(audio, 5)) {
        return;
    }
    tAIUnknownTable* table = &D_0032B390;
    tAIUnknownRoster* roster = &table->Roster;
    if (roster->Unknown320 != 6 && !audio->ReplayMode()) {
        int round;
        int event;
        int track;
        int kind;
        switch (roster->Unknown320) {
        case 2:
            event = 2;
            kind = 1;
            break;
        case 7:
            event = 2;
            kind = 1;
            break;
        case 3:
            event = 2;
            kind = 2;
            break;
        case 4:
            event = 4;
            kind = 1;
            break;
        case 5:
            event = 4;
            kind = 2;
            break;
        case 6:
        default:
            event = 0;
            kind = 0;
            break;
        }
        event |= 1;
        switch (D_0032B390.Roster.Unknown31C) {
        case 0:
            track = 0x400;
            break;
        case 1:
            track = 1;
            break;
        case 2:
            track = 2;
            break;
        case 3:
            track = 4;
            break;
        case 4:
            track = 8;
            break;
        case 8:
            track = 0x10;
            break;
        case 5:
            track = 0x20;
            break;
        case 6:
            track = 0x40;
            break;
        case 7:
            track = 0x80;
            break;
        case 11:
            track = 0x800;
            break;
        case 9:
        case 10:
        default:
            track = 0;
            break;
        }
        func_00233138(&round, D_0032B390.func_001635B0(), D_0032B390.Roster.Unknown31C,
                      D_0032B390.Roster.Unknown320);
        func_0022EFA0(event, track, kind);
        if (round & 2) {
            func_0022EA30(event, track, kind);
        } else {
            func_0022E9B8(event, kind, round);
        }
    }
}
#endif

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
        !(rider->Unknown150.Vector.Z < 30.0f * 44.704f) &&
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

INCLUDE_ASM("_Unknown/tu_002307F0", func_002340B8__FP8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
// 80.8%, see doc/problematic_functions.md
void func_002340B8(cBXAudio* audio, cBoarder* rider)
{
    if (!audio->ReplayMode() && rider->Unknown41C == 1) {
        audio->OPTS_Open();
        audio->mBank[audio->mInst] = 0;
        audio->mPatch[audio->mInst] = 0x73;
        audio->OPTS_VolControl(audio->GetCurrAppliedVolumePtr(4));
        audio->SFX_End();
        func_0022EE88(2);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002307F0", func_00234308__FP8cBXAudioP8cBoarder);
#ifdef SKIP_ASM
// 80.1%, see doc/problematic_functions.md
void func_00234308(cBXAudio* audio, cBoarder* rider)
{
    if (!audio->ReplayMode() && rider->Unknown41C == 1) {
        audio->OPTS_Open();
        audio->mBank[audio->mInst] = 0;
        audio->mPatch[audio->mInst] = 0x72;
        audio->OPTS_VolControl(audio->GetCurrAppliedVolumePtr(4));
        audio->SFX_End();
        func_0022EED8(1);
    }
}
#endif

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

INCLUDE_ASM("_Unknown/tu_002307F0", func_002347C8__FP8cBXAudioP8cBoarderT1);
#ifdef SKIP_ASM
// Two riders near each other meet: one of them talks to the other.
// 97.5%, see doc/problematic_functions.md
void func_002347C8(cBXAudio* audio, cBoarder* rider, cBoarder* opponent)
{
    if (D_00337C58->Unknown730->Unknown1C->Tick - audio->Unknown7DDC < 600) {
        return;
    }
    if (rider->Unknown418 >= 0 || opponent->Unknown418 >= 0) {
        return;
    }
    cBoarder* focus = audio->GetFocusRider(-1);
    if ((rider->Unknown41C == 1 || opponent->Unknown41C == 1 || rider == focus || opponent == focus) &&
        audio->func_00228958(1)) {
        int view = audio->CameraInRange(static_cast<const t4Vector&>(rider->Unknown140), D_00343998);
        if (view >= 0 && view == audio->CameraInRange(static_cast<const t4Vector&>(opponent->Unknown140), D_00343998)) {
            int riderTalks = 0;
            int opponentTalks = 0;
            if (rider->Unknown41C == 1 || rider == focus ||
                func_00167E00(D_003352B4, rider->Unknown464->Unknown38, opponent->Unknown464->Unknown38) == 1 ||
                (rider->Slots[opponent->Unknown460].Unknown00 > 60.0f &&
                 rider->Slots[opponent->Unknown460].Unknown0C > 0)) {
                riderTalks = 1;
            }
            if (opponent->Unknown41C == 1 || opponent == focus ||
                func_00167E00(D_003352B4, opponent->Unknown464->Unknown38, rider->Unknown464->Unknown38) == 1 ||
                opponent->Slots[rider->Unknown460].Unknown00 > 60.0f) {
                opponentTalks = 1;
            }
            if (opponentTalks || riderTalks) {
                int riderFirst = 1;
                if (opponentTalks && riderTalks) {
                    riderFirst = BXrand() & 1;
                } else if (opponentTalks) {
                    riderFirst = 0;
                }
                float sine;
                float cosine;
                func_00250C10(opponent->Unknown370, &sine, &cosine);
                t3Vector direction(cosine, sine, 0.0f);
                float speed = Dot(direction, rider->Unknown150) - Dot(direction, opponent->Unknown150);
                if (speed > 15.0f * 44.704f && speed < 40.0f * 44.704f) {
                    if (riderFirst) {
                        int close = func_00234C38(audio, rider, opponent);
                        int speaker = func_00234698(rider);
                        int listener = func_00234730(opponent);
                        if (close) {
                            func_0022F390(speaker, listener);
                        } else {
                            func_0022F3F0(speaker, listener);
                        }
                        func_00228BD8(audio, 1, &rider->Unknown140, 0, static_cast<unsigned char>(rider->Unknown464->Unknown64), 0.0f);
                    } else {
                        int close = func_00234C38(audio, opponent, rider);
                        int speaker = func_00234698(opponent);
                        int listener = func_00234730(rider);
                        if (close) {
                            func_0022F450(speaker, listener);
                        } else {
                            func_0022F4B0(speaker, listener);
                        }
                        func_00228BD8(audio, 1, &opponent->Unknown140, 0, static_cast<unsigned char>(opponent->Unknown464->Unknown64), 0.0f);
                    }
                }
            }
        }
    }
}
#endif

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

INCLUDE_ASM("_Unknown/tu_002307F0", func_00234D00__FP8cBXAudioP8cBoarderT1ii);
#ifdef SKIP_ASM
// One rider knocks the other down.
void func_00234D00(cBXAudio* audio, cBoarder* rider, cBoarder* opponent, int hard, int quiet)
{
    if (rider->Unknown418 >= 0 || opponent->Unknown418 >= 0) {
        return;
    }
    func_00234BB8(audio, static_cast<unsigned char>(opponent->Unknown464->Unknown64));
    if (!audio->func_00228958(1)) {
        return;
    }
    int opponentHeard = audio->CameraInRange(static_cast<const t4Vector&>(opponent->Unknown140), D_00343998) >= 0;
    int riderHeard = audio->CameraInRange(static_cast<const t4Vector&>(rider->Unknown140), D_00343998) >= 0;
    if (!opponentHeard && !riderHeard) {
        return;
    }
    if (quiet && opponentHeard) {
        func_00235090(audio, opponent);
        return;
    }
    int opponentTalks = 0;
    if (opponentHeard && riderHeard) {
        opponentTalks = BXrand() & 1;
    } else if (riderHeard) {
        opponentTalks = 0;
    }
    cBoarder* focus = audio->GetFocusRider(-1);
    if (rider->Unknown41C != 1 && opponent->Unknown41C != 1 && rider != focus && opponent != focus) {
        if (opponentTalks) {
            func_00235090(audio, opponent);
        } else {
            func_00235090(audio, rider);
        }
        return;
    }
    int speaker;
    int line = 0x40;
    const t4vect* position;
    int channel;
    if (!opponentTalks) {
        int close = func_00234C38(audio, rider, opponent);
        position = &rider->Unknown140;
        speaker = func_00234698(rider);
        channel = static_cast<unsigned char>(rider->Unknown464->Unknown64);
        if (!close) {
            if (hard) {
                line |= 2;
            } else {
                line |= 0x10;
            }
        } else {
            if (hard) {
                line |= 1;
            } else {
                line |= 0x20;
            }
        }
    }
    if (opponentTalks || line == 0) {
        int close = func_00234C38(audio, opponent, rider);
        position = &opponent->Unknown140;
        channel = 12;
        speaker = func_00234698(opponent);
        if (close) {
            line |= 4;
        } else {
            line |= 8;
        }
    }
    func_0022FA30(speaker, line);
    func_00228BD8(audio, 1, position, 0, channel, 0.0f);
}
#endif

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
